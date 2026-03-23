/*
 * drivers/staging/android/ion/hobot_ion.c
 *
 * Copyright (C) 2020 horizon
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
/**
 * @file hobot_ion.c
 *
 * @NO{S21E04C01U}
 * @ASIL{B}
 */

#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <devctl.h>
#include <fcntl.h>
#include <hw/dma.h>
//#include <soc.h>
#include <pthread.h>

#define DMA_ADDR_T_DEFINED

#include <osal.h>

#include "ion_dma.h"
#include "hb_mem_log.h"

#define J6_DMA_PULSE_PRIORITY 21
#define J6_DMA_XFER_EVENT 1
#define HOBOT_MDMA_WIDTH_MASK	0xEU	//0x10 - 1

struct dma_info_t {
	dma_functions_t     dma_funcs;
	void                *ch_handle;
	int                 chid;
	int                 coid;
	struct sigevent     dmaevent;
	int                 testcases;
	char                *init_opts;
	char                *attach_opts;
	bool                verbose;
	dma_driver_info_t   devinfo;
	dma_channel_info_t  chinfo;
	//soc_dma_t           soc;
	uint32_t			init_flag;
};

struct dma_trans_info_t {
	int                 ch;
	unsigned            prio;
	unsigned            sfrags;
	unsigned            dfrags;
	dma_addr_t          *saddrs;
	dma_addr_t          *daddrs;
	unsigned            len;
	int                 unit_size;
	unsigned            flags;
};

static struct dma_info_t g_dma_info = {0, };
static pthread_mutex_t g_mdma_mutex = PTHREAD_MUTEX_INITIALIZER;

static int32_t hobot_dmac_wait(dma_transfer_t *tinfo)
{
	uint32_t events_num = 1;
	int ret = 0;
	struct _pulse pulse;
	uint64_t to;

    for (unsigned i = 0; i < events_num; i++) {
		to = (uint64_t)events_num * (uint64_t)tinfo->xfer_bytes * (uint64_t)tinfo->xfer_unit_size * 10000UL;

		TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, NULL, &to, NULL);
		if (MsgReceive(g_dma_info.chid, &pulse, sizeof(pulse), NULL) == -1) {
			pr_err("xfer error: %s\n", strerror(errno));
			g_dma_info.dma_funcs.xfer_abort(g_dma_info.ch_handle);
			return -1;
		} else {
			/* xfer_complete is used by some DMA lib to clear INT flags */
			int status = g_dma_info.dma_funcs.xfer_complete(g_dma_info.ch_handle);
			if (status != EOK) {
				pr_err("DMA completed with an error: status=0x%x\n", status);
				return -1;
			}
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_ion_dma_init(void)
{
	int32_t ret;
	char *str = "mem=sysram";
	char buf[DMA_INIT_ATTACH_BUF_SIZE];
	unsigned chan = 0;

	pthread_mutex_lock(&g_mdma_mutex);
	if (g_dma_info.init_flag != 0U) {
		pthread_mutex_unlock(&g_mdma_mutex);
		return 0;
	}

	g_dma_info.chid = ChannelCreate(_NTO_CHF_UNBLOCK | _NTO_CHF_DISCONNECT);
	if (g_dma_info.chid == -1) {
		pr_err("%s: ChannelCreate failed\n", __FUNCTION__);
		pthread_mutex_unlock(&g_mdma_mutex);
		return -EFAULT;
	}
	g_dma_info.coid = ConnectAttach(0, 0, g_dma_info.chid, _NTO_SIDE_CHANNEL, 0);
	if (g_dma_info.coid == -1) {
		pr_err("%s: ConnectAttach failed\n", __FUNCTION__);
		ChannelDestroy(g_dma_info.chid);
		pthread_mutex_unlock(&g_mdma_mutex);
		return -EFAULT;
	}
	g_dma_info.dmaevent.sigev_notify = SIGEV_PULSE;
	g_dma_info.dmaevent.sigev_coid = g_dma_info.coid;
	g_dma_info.dmaevent.sigev_code = 1;
	g_dma_info.dmaevent.sigev_priority = 21;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = get_dmafuncs(&g_dma_info.dma_funcs, sizeof(dma_functions_t));
	if (ret == -1) {
		pr_err("%s: get_dmafuncs failed", __FUNCTION__);
		ConnectDetach(g_dma_info.coid);
		ChannelDestroy(g_dma_info.chid);
		pthread_mutex_unlock(&g_mdma_mutex);
		return -EPROCUNAVAIL;
	}

	// g_dma_info.dma_funcs.driver_info(&g_dma_info.devinfo);
	// g_dma_info.dma_funcs.channel_info(0, &g_dma_info.chinfo);

	buf[0] = '\0';
	//soc_dma_init_opts_get(&g_dma_info.soc, buf);
	g_dma_info.init_opts = strdup(buf);

	strcpy(buf, str);
	//soc_dma_attach_opts_get(&g_dma_info.soc, buf);
	g_dma_info.attach_opts = strdup(buf);

	ret = g_dma_info.dma_funcs.init(g_dma_info.init_opts);
	if (ret != 0) {
		pr_err("%s: dma init failed", __FUNCTION__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(g_dma_info.init_opts);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(g_dma_info.attach_opts);
		ConnectDetach(g_dma_info.coid);
		ChannelDestroy(g_dma_info.chid);
		pthread_mutex_unlock(&g_mdma_mutex);
		return -EPROCUNAVAIL;
	}

	g_dma_info.ch_handle = g_dma_info.dma_funcs.channel_attach(g_dma_info.attach_opts,
                                &g_dma_info.dmaevent, &chan, 0,
								(uint32_t)DMA_ATTACH_EVENT_ON_COMPLETE | (uint32_t)DMA_ATTACH_EVENT_PER_SEGMENT);
	if (g_dma_info.ch_handle == NULL) {
		pr_err("%s: dma channel_attach failed", __FUNCTION__);
		g_dma_info.dma_funcs.fini();
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(g_dma_info.init_opts);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(g_dma_info.attach_opts);
		ConnectDetach(g_dma_info.coid);
		ChannelDestroy(g_dma_info.chid);
		pthread_mutex_unlock(&g_mdma_mutex);
		return -EPROCUNAVAIL;
	}
	g_dma_info.init_flag = 1;
	pthread_mutex_unlock(&g_mdma_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hobot_ion_dma_deinit(void)
{
	pthread_mutex_lock(&g_mdma_mutex);
	if (g_dma_info.init_flag != 0U) {
		pthread_mutex_unlock(&g_mdma_mutex);
		return;
	}

	g_dma_info.dma_funcs.channel_release(g_dma_info.ch_handle);
	g_dma_info.dma_funcs.fini();

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(g_dma_info.init_opts);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(g_dma_info.attach_opts);

	// Cleanup
	ConnectDetach(g_dma_info.coid);
	ChannelDestroy(g_dma_info.chid);
	pthread_mutex_unlock(&g_mdma_mutex);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_ion_dma_transfer(uint64_t dst, uint64_t src, size_t len)
{
	int32_t ret;
	dma_transfer_t tinfo;
	dma_addr_t src_addr, dst_addr;

	//pr_err("%s ready to dma transfer, src:0x%lx, dst:0x%lx, size:0x%lx\n", __FUNCTION__, dst, src, len);

	if (dst == 0ULL) {
		(void)pr_err("%s: ION DMA transfer dst[0x%lx] error\n", __FUNCTION__, dst);
		return -EFAULT;
	}

	if ((dst & HOBOT_MDMA_WIDTH_MASK) != 0U) {
		(void)pr_err("%s: dst[0x%lx] is not align 0x10\n", __FUNCTION__, dst);
		return -EINVAL;
	}

	if ((src & HOBOT_MDMA_WIDTH_MASK) != 0U) {
		(void)pr_err("%s: src[0x%lx] is not align 0x10\n", __FUNCTION__, src);
		return -EINVAL;
	}

	if ((len & HOBOT_MDMA_WIDTH_MASK) != 0U) {
		(void)pr_err("%s: size[0x%lx] is not align 0x10\n", __FUNCTION__, len);
		return -EINVAL;
	}

	(void)hobot_ion_dma_init();

	memset(&tinfo, 0, sizeof(tinfo));
	memset(&src_addr, 0, sizeof(src_addr));
	memset(&dst_addr, 0, sizeof(dst_addr));
	tinfo.xfer_bytes = (uint32_t)len;
	tinfo.xfer_unit_size = 16;
	tinfo.src_flags = DMA_ADDR_FLAG_MEMORY;
	tinfo.dst_flags = DMA_ADDR_FLAG_MEMORY;

	src_addr.paddr = (off64_t)src;
	src_addr.len = (uint32_t)len;
	dst_addr.paddr = (off64_t)dst;
	dst_addr.len = (uint32_t)len;
	tinfo.src_addrs = &src_addr;
	tinfo.dst_addrs = &dst_addr;

	tinfo.src_fragments = 1;
	tinfo.dst_fragments = 1;
	if(tinfo.src_fragments > 1U) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		tinfo.src_flags |= DMA_ADDR_FLAG_SEGMENTED;
	}

	if(tinfo.dst_fragments > 1U) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		tinfo.dst_flags |= DMA_ADDR_FLAG_SEGMENTED;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	tinfo.mode_flags = 0;

	ret = g_dma_info.dma_funcs.setup_xfer(g_dma_info.ch_handle, &tinfo);
	if (ret != 0) {
		pr_err("%s: setup_xfer failed:%d(%s)\n", __FUNCTION__, ret, strerror(errno));
		return -EFAULT;
	}

	ret = g_dma_info.dma_funcs.xfer_start(g_dma_info.ch_handle);
	if (ret != 0) {
		pr_err("%s: xfer_start failed\n", __FUNCTION__);
		return -EFAULT;
	}

	ret = hobot_dmac_wait(&tinfo);
	if (ret != 0) {
		pr_err("%s: DMA xfer interrupt timeout\n", __FUNCTION__);
		ret = -ETIMEDOUT;
	}

	return ret;
}