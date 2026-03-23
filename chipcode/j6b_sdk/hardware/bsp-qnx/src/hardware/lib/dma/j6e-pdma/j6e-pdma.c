/*
 * Copyright (c) 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>
#include <atomic.h>
#include <fcntl.h>
#include <sys/rsrcdbmgr.h>
#include <sys/mman.h>
#include <sys/slog2.h>
#include <hw/dma.h>
#include <aarch64/inline.h>
#include <pthread.h>
#include <inttypes.h>
#include "j6e-pdma.h"
#include "slogf.h"

/**
 * @file        src/lib/dma/j6e-pdma/j6e-pdma.c
 * @addtogroup  dmac
 * @{
 */
static struct j6e_pdmac_com dmac_dev = {0};
static PDMA_Channel pdma0chan[XDMA_CHANNEL_NUM];
static struct j6e_pdmac_chan chan_entry[XDMA_CHANNEL_NUM] = {0};
static int dwc_dma_xfer_abort(void* handle);
static int dwc_dma_alloc_buffer(void* handle, dma_addr_t* addr, unsigned size, unsigned flags);
static void dwc_dma_free_buffer(void* handle, dma_addr_t *addr);
static void* dma_hardware_ist(void* param);
static int n_users_in_process = 0;
static pthread_mutex_t procs_init_mutex = PTHREAD_MUTEX_INITIALIZER;

static struct j6e_pdmac_chan* get_chan_ptr(uint64_t const chn_num)
{
	return &chan_entry[chn_num];
}

/**
 * DMA channel interrupt request handler.
 *
 * @param area channel descriptor address.
 *
 * @return NULL.
 */
static void* dma_hardware_ist(void* const param)
{
	uint32_t status;
	int save_error = EOK;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct j6e_pdmac_com *const p_dev_pdma = param;
	int const id = InterruptAttachThread(DMA_INTERRUPT, _NTO_INTR_FLAGS_NO_UNMASK);
	if (id == -1) {
		save_error = errno;
		dwc_dma_slogf(SLOG2_ERROR, "InterruptAttachThread failure:%s", strerror(save_error));
		//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
		abort();
	}
	while (1) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		int const rc = InterruptWait((int)(_NTO_INTR_WAIT_FLAGS_UNMASK | _NTO_INTR_WAIT_FLAGS_FAST), NULL);
		if (rc == -1) {
			save_error = errno;
			dwc_dma_slogf(SLOG2_ERROR, "InterruptWait return failed:%s",strerror(save_error));
		}
		if (p_dev_pdma->release_flag == RELEASED) {
			dwc_dma_slogf(SLOG2_INFO, "pdma dev released");
			break;
		}
		for (uint32_t i = 0u; i < XDMA_CHANNEL_NUM; i++) {
			struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(i);
			if (chan_ptr->chan_xfer_ptr == NULL) continue;
			status = j6e_pdma_chan_irq_read(chan_ptr);
			if (status == 0u) continue;
			j6e_pdma_chan_irq_clear(chan_ptr, status);
			struct hobot_xfer_chan_param* chn_xfer_ptr = chan_ptr->chan_xfer_ptr;
			if(chn_xfer_ptr->event_flag == EVENT_INVALID) continue;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if ((chn_xfer_ptr->event.sigev_notify & SIGEV_FLAG_UPDATEABLE) != 0) {
				chn_xfer_ptr->event.sigev_value.sival_int = (int)status;
			}
			MsgDeliverEvent(0, & chn_xfer_ptr->event);
			chn_xfer_ptr->error_status =((uint64_t)status);
		}
	}
	InterruptDetach(id);
	return (NULL);
}

/**
 * Deallocate channel resources.
 *
 * @param chan_ptr Pointer to the SDMA library Channel control structure.
 */
static void chan_free_resources(struct hobot_xfer_chan_param* const chn_info_ptr)
{
	rsrc_request_t req = { 0 };
	if (chn_info_ptr->chn_number >= XDMA_CHANNEL_NUM) {
		dwc_dma_slogf(SLOG2_ERROR, "Invalid channel number");
		return;
	}
	if (chn_info_ptr->llp_buffer != NULL) {
		dma_addr_t addr;
		addr.vaddr = (void*)chn_info_ptr->llp_buffer;
		addr.paddr = (off64_t)chn_info_ptr->llp_array_phy;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		addr.len = sizeof(struct hobot_pdma_lli ) * MAX_DESCRIPTORS;
		dwc_dma_free_buffer((void*)chn_info_ptr, &addr);
	}
	if (chn_info_ptr->sop != NULL) {
		struct smmu_map_entry entry;
		entry.phys = (uintptr64_t)chn_info_ptr->llp_array_phy;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		entry.len = sizeof(struct hobot_pdma_lli) * MAX_DESCRIPTORS;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		smmu_mapping_add(chn_info_ptr->sop, SMF_NONE, 0, 1, &entry, 0);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		smmu_device_add_mmio(NULL, DWC_PDMA_BASE + (chn_info_ptr->chn_number / 2) * PDMA_OFFSET_PER_CHAN, PDMA_CHC_SIZE);
	}
	{
		req.length = 1;
		req.start = chn_info_ptr->chn_number;
		req.end = chn_info_ptr->chn_number;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		req.flags = RSRCDBMGR_DMA_CHANNEL | RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_NAME;
		req.name = "dwc-pdma";
		if (rsrcdbmgr_detach(&req, 1) != EOK) {
			dwc_dma_slogf(SLOG2_ERROR, "%s: rsrcdbmgr_detach failed with status %s", __func__, strerror(errno));
		}
	}
	//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS],  ## violation reason SYSSW_V_18.1_01
	if (chan_entry[chn_info_ptr->chn_number].regs_base != NULL) {
		//coverity[misra_c_2012_rule_18_1_violation:SUPPRESS],  ## violation reason SYSSW_V_18.1_01
		munmap(chan_entry[chn_info_ptr->chn_number].regs_base, CHAN_REG_LEN);
	}
	if (chn_info_ptr->tpmfd > -1) {
		close(chn_info_ptr->tpmfd);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(chn_info_ptr);
}

/**
 * Fill dma_driver_info_t structure.
 *
 * @param info Driver information structure address.
 *
 * @return Always returns 0.
 */
static int dwc_dma_driver_info(dma_driver_info_t* info)
{
	info->dma_version_major = DMALIB_VERSION_MAJOR;
	info->dma_version_minor = DMALIB_VERSION_MINOR;
	info->dma_rev = DMALIB_REVISION;
	info->lib_rev = 0;
	info->description = SEM_XDMA_DESCRIPTION_STR;
	info->num_channels = XDMA_CHANNEL_NUM;
	info->max_priority = XDMA_CHANNEL_NUM - 1U;
	return (0);
}

/**
 * Fill dma_channel_info_t structure.
 *
 * @param channel Channel number.
 * @param info    Channel information structure address.
 *
 * @return Always returns 0.
 */
static int dwc_dma_channel_info(const unsigned channel, dma_channel_info_t* info)
{
	info->max_xfer_size = 0xfff + 1;               // j6e-pdma configuration
	info->max_src_fragments = MAX_DESCRIPTORS;
	info->max_dst_fragments = MAX_DESCRIPTORS;
	info->max_src_segments = 0;
	info->max_dst_segments = 0;
	/* Supports 1,2,4 bytes unit sizes */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	info->xfer_unit_sizes = 0x1|0x2|0x4;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	info->caps = DMA_CAP_EVENT_ON_COMPLETE |
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				 DMA_CAP_EVENT_PER_SEGMENT |
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				 DMA_CAP_DEVICE_TO_MEMORY |
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				 DMA_CAP_MEMORY_TO_DEVICE;
	info->mem_lower_limit = XDMA_LOWER_LIMIT;
	info->mem_upper_limit = XDMA_UPPER_LIMIT;
	info->mem_nocross_boundary = 0;
	return (0);
}

/**
 * Parse channel options from passed string
 *
 * @param chn_info_ptr Channel handler.
 * @param options      Pointer to a string to parse options.
 * @return  0 on success or -1 on error.
 */
static int parse_channel_options(struct hobot_xfer_chan_param* const chn_info_ptr, const char* const options)
{
	int      opt = 0;
	char*    value = NULL;
	char*    temp_ptr = NULL;
	char*    temp_ptr_head = NULL;
	char*    channel_create_opts[] = {
		"typed_mem",              /* Typed memory required */
		NULL
	};
	chn_info_ptr->tpmfd = NOFD;
	if (options != NULL) {
		temp_ptr = strdup(options);
		temp_ptr_head = temp_ptr;
	}
	while ((temp_ptr != NULL) && (*temp_ptr != '\0')) {
		opt = getsubopt(&temp_ptr, channel_create_opts, &value);
		if (opt == -1) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(temp_ptr_head);
			return (-1);
		}
		switch (opt) {
		case 0:
			if ((value == NULL) || (*value == '\0')) {
				dwc_dma_slogf(SLOG2_ERROR, "%s: Missing argument for option %s", __func__, value);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(temp_ptr_head);
				return (-1);
			}
			chn_info_ptr->tpmfd = posix_typed_mem_open(value, O_RDWR, POSIX_TYPED_MEM_ALLOCATE_CONTIG);
			if (chn_info_ptr->tpmfd == -1) {
				dwc_dma_slogf(SLOG2_ERROR, "%s: Typed memory [%s] open failed", __func__, value);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(temp_ptr_head);
				return (-1);
			}
			break;
		default:
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(temp_ptr_head);
			dwc_dma_slogf(SLOG2_ERROR, "%s: Unsupport channel option ", __func__);
			return (-1);
		}
	}
	if (temp_ptr_head != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(temp_ptr_head);
	}
	return (0);
}

/**
 * Query chnannel
 *
 * @param void* handle,query from
 * @param dma_channel_query_t* chninfo   save to.
 * @return             none.
 */
static void dwc_dma_query_channel(void* const handle, dma_channel_query_t* const chninfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct hobot_xfer_chan_param* const cinfo = handle;
	chninfo->chan_idx = cinfo->chn_number;
	chninfo->irq = cinfo->chn_irq;
}

/**
 * check if the channel is used
 * @param channel the channle allocated from db resource mamanger
 * @return Return false means used by others,you can't use it; true means you can use it
 */
static bool is_channel_usable(const uint64_t channel)
{
	uint64_t const cidx = channel;
	struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(cidx);
	return (!j6e_pdma_chan_is_hw_enable(chan_ptr));
}

/**
 * find a usable channel,each dmac has 4 channel
 * @param channel, user app passed in, maybe null
 * @param flags, user app passed in DMA CHANNEL FLAGS
 * @return Return the unused channel, start from 0 to 2 * dw_dmac_num - 1; INVALID_CHAN_NUM  means no channel available
 */
static uint32_t  request_usable_channel(const unsigned* const channel, const dma_attach_flags flags)
{
	rsrc_request_t req;
	int const first_chn = XDMA_FIRST_CHANNEL;
	int const last_chn = XDMA_LAST_CHANNEL;
	while (1) {
		/* Get channel from resource database manager. */
		memset(&req, 0, sizeof(rsrc_request_t));
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((flags & DMA_ATTACH_ANY_CHANNEL) != 0) {
			/* Get any channel from database  dmac*/
			req.start = first_chn;
			req.end = last_chn;
		}
		else if (channel != NULL) {
			/* Get specific channel from database */
			req.end = *channel;
			req.start = req.end;
		}
		else {
			dwc_dma_slogf(SLOG2_ERROR, "%s: Wrong input parameters. Specify channel or use DMA_ATTACH_ANY_CHANNEL flag.", __func__);
			break;
		}
		req.length = 1;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		req.flags = RSRCDBMGR_DMA_CHANNEL | RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_NAME;
		req.name = "dwc-pdma";
		if (rsrcdbmgr_attach(&req, 1) == -1) {
			dwc_dma_slogf(SLOG2_ERROR, "%s: rsrcdbmgr_attach(request: 0x%jx-0x%jx) failed: %s", __func__, req.start, req.end, strerror(errno));
			break;
		}
		if (is_channel_usable(req.start)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			return (req.start);
		}
	}
	return (INVALID_CHAN_NUM);
}

/**
 * Prepare channel for data transfer.
 *
 * @param optstring Optional string with channel options.
 *                  Supported options :
 *                  mem - typed memory
 *
 * @param event     Event signaled on interrupt.
 * @param channel   Channel type variable address
 * @param prio      Channel priority in range
 * @param flags     Channel attache flags (DMA_ATTACH_EVENT_ON_COMPLETE, DMA_ATTACH_EVENT_PER_SEGMENT, DMA_ATTACH_ANY_CHANNEL are supported by this driver).
 * @return chn_infor_ptr on success ,or NULL on error
*/
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void *dwc_dma_channel_attach(const char* const optstring, const struct sigevent* const event, unsigned* const channel, const int prio,
									const dma_attach_flags flags)
{
	struct hobot_xfer_chan_param* chn_xfer_ptr = NULL;
	dma_addr_t  addr;
	int save_errno = EOK;
	do {
		if (channel == NULL) {
			save_errno = EFAULT;
			dwc_dma_slogf(SLOG2_ERROR, "channel NULL\n");
			break;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		chn_xfer_ptr = calloc(1, sizeof(struct hobot_xfer_chan_param));
		if (chn_xfer_ptr == NULL) {
			save_errno = errno;
			dwc_dma_slogf(SLOG2_ERROR, "%s: calloc(size: %zx) failed: %s", __func__, sizeof(struct hobot_xfer_chan_param), strerror(errno));
			break;
		}
		if (parse_channel_options(chn_xfer_ptr, optstring) != 0) {
			save_errno = EINVAL;
			dwc_dma_slogf(SLOG2_ERROR, "parse_channel_options error\n");
			chan_free_resources(chn_xfer_ptr);
			chn_xfer_ptr = NULL;
			break;
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		unsigned const tx_rx = *channel % 2;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		chan_entry[*channel].regs_base = mmap(NULL, CHAN_REG_LEN, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS, NOFD, (long int)(DWC_PDMA_BASE+(*channel/2+1)*PDMA_OFFSET_PER_CHAN+tx_rx*CHAN_REG_LEN));
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (chan_entry[*channel].regs_base == MAP_FAILED) {
			save_errno = errno;
			dwc_dma_slogf(SLOG2_ERROR, "*channel = %u,regs_base mmap failed.",*channel);
			chan_free_resources(chn_xfer_ptr);
			chn_xfer_ptr = NULL;
			break;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		chan_entry[*channel].direction = (pdma0chan[*channel].tx ? DMA_MEM_TO_DEV : DMA_DEV_TO_MEM);
		chan_entry[*channel].handshake = pdma0chan[*channel].handshake;
		chan_entry[*channel].tx = pdma0chan[*channel].tx;
		chan_entry[*channel].id = *channel;
		chan_entry[*channel].mode = LLI_MODE;
		chan_entry[*channel].chan_xfer_ptr = chn_xfer_ptr;
		chan_entry[*channel].hb_dmac = &dmac_dev;
		chan_entry[*channel].priority = (uint32_t)prio;
		chn_xfer_ptr->chn_number = request_usable_channel(channel, flags);
		if (chn_xfer_ptr->chn_number >= XDMA_CHANNEL_NUM) {
			save_errno = ECHRNG;
			dwc_dma_slogf(SLOG2_ERROR, "%s: can't find usable channel", __func__);
			chan_free_resources(chn_xfer_ptr);
			chn_xfer_ptr = NULL;
			break;
		}
		if (event != NULL) {
			chn_xfer_ptr->event = *event;
			chn_xfer_ptr->event_flag = EVENT_VALID;
		}
		else {
			chn_xfer_ptr->event_flag = EVENT_INVALID;
		}
		chn_xfer_ptr->attach_flags = flags;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
		//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
		if (dwc_dma_alloc_buffer((void*)chn_xfer_ptr, &addr, sizeof(struct hobot_pdma_lli) * MAX_DESCRIPTORS, DMA_BUF_FLAG_NOCACHE ) != 0) {
			save_errno = errno;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			dwc_dma_slogf(SLOG2_ERROR, "%s: mmap(llp_buffer, size: 0x%zx) failed", __func__, sizeof(struct hobot_pdma_lli) * MAX_DESCRIPTORS);
			chan_free_resources(chn_xfer_ptr);
			chn_xfer_ptr = NULL;
			break;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		chn_xfer_ptr->llp_buffer = addr.vaddr;
		chn_xfer_ptr->llp_array_phy = (paddr_t)addr.paddr;
		*channel = chn_xfer_ptr->chn_number;
		j6e_pdma_chan_abort(&chan_entry[*channel]);
		j6e_pdma_chan_irq_disable_all(&chan_entry[*channel]);
	} while (0);
	errno = save_errno;

	return ((void*)chn_xfer_ptr);
}

/**
 * Prepare channel for data transfer with smmu support
 *
 * @param optstring Optional string with channel options.
 * @param event     Event signaled on interrupt.
 * @param channel   Channel type variable address
 * @param prio      Channel priority in range
 * @param flags     Channel attache flags (DMA_ATTACH_EVENT_ON_COMPLETE, DMA_ATTACH_EVENT_PER_SEGMENT, DMA_ATTACH_ANY_CHANNEL are supported by this driver).
 * @param sop       SMMU object to register device and memory mappings against
 */
static void *dwc_dma_channel_attach_smmu(const char* const optstring, const struct sigevent* const event, unsigned* const channel, const int prio, const dma_attach_flags flags, struct smmu_object* const sop)
{
	int status = EOK;
	struct hobot_xfer_chan_param* handle = NULL;
	struct smmu_map_entry entry;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	handle = dwc_dma_channel_attach(optstring, event, channel, prio, flags);
	if (handle == NULL) {
		return (handle);
	}
	if (sop == NULL) {
		return (handle);
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	status = smmu_device_add_mmio(sop,DWC_PDMA_BASE + (handle->chn_number / 2) * PDMA_OFFSET_PER_CHAN, PDMA_CHC_SIZE);
	if (status == -1) {
		status = errno;
		chan_free_resources(handle);
		errno = status;
		return (NULL);
	}
	entry.phys = (uintptr64_t)handle->llp_array_phy;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	entry.len = sizeof(struct hobot_pdma_lli) * MAX_DESCRIPTORS;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (smmu_mapping_add(sop, SMF_READ | SMF_WRITE, 0, 1, &entry, 0) == -1) {
		status = errno;
		chan_free_resources(handle);
		errno = status;
		return (NULL);
	}
	handle->sop = sop;
	return (handle);
}

/**
 * Release resources allocated by dwc_dma_channel_attach() methods.
 *
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
 * @param handle Channel handle.
 */
static void dwc_dma_channel_release(void* const handle)
{
	// Disable channel
	dwc_dma_xfer_abort(handle);
	// Free channel resources
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	chan_free_resources(handle);
}

/**
 * Frees DMA transfer buffer.
 * @param handle Channel handle.
 * @param addr DMA buffer description structure.
 */
static void dwc_dma_free_buffer(void *const handle, dma_addr_t *addr)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_xfer_chan_param* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((addr->len != 0)&&(addr->vaddr != NULL)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
		if (chn_info_ptr && chn_info_ptr->sop) {
			struct smmu_map_entry entry;
			entry.phys = (uintptr64_t)addr->paddr;
			entry.len = addr->len;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			smmu_mapping_add(chn_info_ptr->sop, SMF_NONE, 0, 1, &entry, 0);
		}
		munmap(addr->vaddr, addr->len);
	}
	addr->vaddr = NULL;
	addr->paddr = 0;
	addr->len = 0;
}

/**
 * Allocates buffer for DMA transfer.
 * @param handle Channel handle. Optional, used only for allocation in posix typed memory object on 64-bit systems with more than 4 GB RAM.
 * @param addr   DMA buffer description structure address.
 * @param size   Requested buffer size.
 * @param flags  Additional flags: DMA_BUF_FLAG_NOCACHE | DMA_BUF_FLAG_SHARED.
 *
 * @return Zero on success or -1 on error.
 */
static int dwc_dma_alloc_buffer(void* const handle, dma_addr_t *addr, const unsigned size, const unsigned flags)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_xfer_chan_param* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int prot_flags = PROT_READ | PROT_WRITE;
	int map_flags = MAP_SHARED;
	int save_errno = EOK;
	if (chn_info_ptr == NULL) {
		errno = EFAULT;
		return (-1);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((flags & DMA_BUF_FLAG_NOCACHE) != 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		prot_flags |= PROT_NOCACHE;
	}
	if (chn_info_ptr->tpmfd == -1) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		map_flags |= MAP_ANON | MAP_PHYS;
	}
	/* Allocate a physically contiguous buffer */
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	addr->vaddr = mmap(NULL, size, prot_flags, map_flags, chn_info_ptr->tpmfd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (addr->vaddr == MAP_FAILED) {
		save_errno = errno;
		dwc_dma_slogf(SLOG2_ERROR, "%s: mmap failed %d(%s), %d!", __func__, errno, strerror(errno), chn_info_ptr->tpmfd);
		errno = save_errno;
		return (-1);
	}
	if (mem_offset64(addr->vaddr, NOFD, 1u, &addr->paddr, NULL) != 0) {
		save_errno = errno;
		dwc_dma_slogf(SLOG2_ERROR, "%s: mem_offset64 failed error = %d(%s)", __func__, errno, strerror(errno));
		munmap(addr->vaddr, size);
		errno = save_errno;
		return (-1);
	}
	addr->len = size;
	/* If the driver allocs the buffer before attaching to the channel
	 * then it will have to add the mapping to the smmu object itself
	 */
	if ((chn_info_ptr != NULL) && (chn_info_ptr->sop != NULL)) {
		struct smmu_map_entry entry;
		entry.phys = (uintptr64_t)addr->paddr;
		entry.len = addr->len;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (smmu_mapping_add(chn_info_ptr->sop, SMF_READ | SMF_WRITE, 0, 1, &entry, 0) == -1) {
			save_errno = errno;
			munmap(addr->vaddr, addr->len);
			errno = save_errno;
			return (-1);
		}
	}
	return (0);
}

/**
 * Fills DMA transfer descriptor.
 *
 * @param i             llp index.
 * @param llp_ptr       Pointer to llp memory.
 * @param chn_info_ptr  Pointer to channel info structure.
 * @param tinfo         Pointer to dma_transfer_t structure.
 * @param chan_ptr......channel ptr
 * @param last_llp      Set for last llp.
 * @param dir           direction
 * @return Returns number of bytes to be transfered.
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static uint32_t fill_llp_n(
	uint32_t const                      frag_idx,
	struct hobot_pdma_lli* const        llp_ptr,
	struct hobot_xfer_chan_param* const chn_xfer_ptr,
	const dma_transfer_t* const         tinfo,
	const struct j6e_pdmac_chan * const chan_ptr,
	unsigned const                      last_llp,
	uint32_t const                      dir,
	uint32_t 			    max_frags
	)
{
	uint32_t xfer_size, xfer_count;
	uint32_t buff_len;
	uint64_t const llp_ptr_phy = chn_xfer_ptr->llp_array_phy;
	uint64_t llp;
	uint32_t sof, dof;
	uint32_t frag_size = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const src_data_width = (uint16_t)(tinfo->xfer_unit_size *8 / BURST_SIZE);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const dst_data_width = (uint16_t)(tinfo->xfer_unit_size *8 / BURST_SIZE);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	sof = (tinfo->src_flags & DMA_ADDR_FLAG_NO_INCREMENT) ? 0u : 1u;   /* Source data width or no increment */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dof = (tinfo->dst_flags & DMA_ADDR_FLAG_NO_INCREMENT) ? 0u : 1u;   /* Destination data width or no increment */
	struct hobot_xfer_params * params = &chn_xfer_ptr->param[frag_idx];
	params->dir = dir;
	params->status |= HOBOT_DMAC_LLI_VALID;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((tinfo->mode_flags & DMA_MODE_FLAG_REPEAT) != 0) {
		params->status |= HOBOT_DMAC_LLI_BLKTFR;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (last_llp == SHADOWREG_OR_LLI_LAST && (tinfo->mode_flags & DMA_MODE_FLAG_REPEAT) == 0) {
		params->status |= HOBOT_DMAC_LLI_LAST;
	}
	if (dir == MEM_TO_DEV) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		params->dir = DMA_MEM_TO_DEV;
		buff_len = tinfo->src_addrs[0].len;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((tinfo->src_flags & DMA_ADDR_FLAG_SEGMENTED) != 0) {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			params->sar = (uint64_t)(tinfo->src_addrs[0].paddr + (off64_t)((off64_t)frag_idx * (off64_t)buff_len));
		}
		else {
			params->sar = (uint64_t)(tinfo->src_addrs[frag_idx].paddr);
			buff_len = tinfo->src_addrs[frag_idx].len;
		}
		params->dar = (uint64_t)tinfo->dst_addrs->paddr;
	}
	else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		params->dir = DMA_DEV_TO_MEM;
		buff_len = tinfo->dst_addrs[0].len;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((tinfo->dst_flags & DMA_ADDR_FLAG_SEGMENTED) != 0) {
			frag_size = buff_len / max_frags;
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			params->dar = (uint64_t)(tinfo->dst_addrs[0].paddr + (off64_t)((off64_t)frag_idx * (off64_t)frag_size));
		}
		else {
			params->dar = (uint64_t)(tinfo->dst_addrs[frag_idx].paddr);
			buff_len = tinfo->dst_addrs[frag_idx].len;
		}
		params->sar = (uint64_t)tinfo->src_addrs->paddr;

	}
	if (tinfo->xfer_bytes > buff_len) {
		/* Number of bytes to be transferred per request > destination buffer[i] size */
		xfer_size = buff_len;
		xfer_count = 1;
	}
	else {
		xfer_size = tinfo->xfer_bytes;              /*burst length in bytes */
		xfer_count = buff_len / xfer_size;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((tinfo->dst_flags & DMA_ADDR_FLAG_SEGMENTED) != 0) {
		chn_xfer_ptr->param[frag_idx].block_ts = frag_size;
	}
	else{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
		chn_xfer_ptr->param[frag_idx].block_ts = (((xfer_count * xfer_size) / (tinfo->xfer_unit_size) - 1) & 0xfffu) + 1;
	}


	/* llp reg */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	llp = ((uint64_t)(llp_ptr_phy + (frag_idx + 1) * sizeof(struct hobot_pdma_lli)));// refer to next

	llp_ptr->llp_lo = (uint32_t)(llp & 0xfffffffful); //lli struct llp is refer to next
	llp_ptr->llp_hi = (uint32_t)(llp >> 32);
	if (last_llp == SHADOWREG_OR_LLI_LAST) {
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((tinfo->mode_flags & DMA_MODE_FLAG_REPEAT) != 0) {
			/* refer to the first one */
			llp = llp_ptr_phy; //

			llp_ptr->llp_lo = (uint32_t)(llp & 0xfffffffful);//description refer to first address
			llp_ptr->llp_hi = (uint32_t)(llp >> 32);
		}
	}
	chn_xfer_ptr->param[frag_idx].bus_max_burst = BURST_SIZE;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((tinfo->dst_flags & DMA_ADDR_FLAG_MEMORY) != 0) {
		chn_xfer_ptr->param[frag_idx].dst_width = 1;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		chn_xfer_ptr->param[frag_idx].src_width = src_data_width / 8;//range 1-4,register 0b00:8bits,0b01:16bits,0b10:24bits,0b11:32bits
		chn_xfer_ptr->param[frag_idx].dst_inc = dof;
	}
	else {
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		chn_xfer_ptr->param[frag_idx].dst_width = dst_data_width / 8;
		chn_xfer_ptr->param[frag_idx].src_width = 1;
		chn_xfer_ptr->param[frag_idx].src_inc = sof;
	}
	j6e_pdma_set_lli(chan_ptr, params, llp_ptr);
	return (xfer_size * xfer_count);         /* Return number of bytes to be transferred */
}

/**Prepare DMA channel for transfer.
 * @param handle Channel handle.
 * @param tinfo  Transfer information structure address.
 *               tinfo->xfer_unit_size  - Transfer unit size in bits. Eg. for 16 bit access to register xfer_unit_size=16
 *               tinfo->xfer_size       - Total number of bytes to be transferred.
 *               Supported source and destination flags:
 *               DMA_ADDR_FLAG_DEVICE - Enables local bus (subsystem bus) between DW DMA channel and device registers.
 *                                      This option is recommended for DW DMA transfers triggered by peripheral
 *                                      hardware requests.
 *                                      Flag is restricted for device which generates hardware request for channel
 *                                      represented by handle parameter. It is not possible to use it for different
 *                                      channel. Eg. DW DMA channel triggered by HW request from GPT device cannot use
 *                                      local bus to write data to eg. ESAI device.
 *               DMA_ADDR_FLAG_NO_INCREMENT - Address is not incremented.
 *               DMA_ADDR_FLAG_DECREMENT - Address is decremented.
 *               DMA_ADDR_FLAG_SEGMENTED - Divides continuous buffer to segments. Number of segments is defined by
 *               src_fragments or dst_fragments. It is usable in case client application wants event on segment
 *               complete (DMA_ATTACH_EVENT_PER_SEGMENT flag used with channel_attach()).
 *               By default source/destination address is automatically incremented by xfer_unit_size/8 count.
 *               Supported mode flags:
 *               DMA_MODE_FLAG_REPEAT - Infinitely repeats DMA transfer (triggered by hardware request).
 *
 * @return Returns 0 on complete or -1 on error.
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int dwc_dma_setup_xfer(void* const handle, const dma_transfer_t* const tinfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_xfer_chan_param* chn_xfer_ptr = handle;
	struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(chn_xfer_ptr->chn_number);
	struct hobot_pdma_lli* llp_ptr;
	j6e_pdma_chan_irq_clear(chan_ptr, 0xffffffff);
	uint32_t buff_off = MAX_BLOCK_SIZE;
	uint32_t frag_idx;
	uint32_t dir;
	unsigned max_frags;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (((tinfo->src_flags & DMA_ADDR_FLAG_DECREMENT) != 0) || ((tinfo->dst_flags & DMA_ADDR_FLAG_DECREMENT) != 0)) {
		dwc_dma_slogf(SLOG2_ERROR, "%s: decrment address is not support", __func__);
		errno = EINVAL;
		return (-1);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (tinfo->src_fragments > MAX_DESCRIPTORS) {
		dwc_dma_slogf(SLOG2_ERROR, "%s: ERROR tinfo->src_fragments(%d) > MAX_DESCRIPTORS(%d): %s", __func__, tinfo->src_fragments, MAX_DESCRIPTORS, strerror(errno));
		errno = EINVAL;
		return (-1);
	}
	llp_ptr = chn_xfer_ptr->llp_buffer;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((tinfo->src_flags & DMA_ADDR_FLAG_DEVICE) && (tinfo->dst_flags & DMA_ADDR_FLAG_MEMORY)) {
		/* Scatter 1-n */
		dir = DEV_TO_MEM;
		max_frags = tinfo->dst_fragments;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	else if ((tinfo->src_flags & DMA_ADDR_FLAG_MEMORY) && (tinfo->dst_flags & DMA_ADDR_FLAG_DEVICE)) {
		dir = MEM_TO_DEV;
		max_frags = tinfo->src_fragments;
	}
	else {
		dwc_dma_slogf(SLOG2_ERROR, "%s: Parameter error. Only source or only destination buffer can be fragmented, not both! src_fragments = %d, dst_fragments = %d",
			 __func__, tinfo->src_fragments, tinfo->dst_fragments);
		errno = EINVAL;
		return (-1);
	}
	for (frag_idx = 0; frag_idx < max_frags; frag_idx++) { //initial per dma llp description
		buff_off = fill_llp_n(frag_idx, llp_ptr, chn_xfer_ptr, tinfo,
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					chan_ptr, (frag_idx == max_frags - 1), dir,max_frags);         /* True for last llp */
		llp_ptr++;
 	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if((buff_off / (tinfo->xfer_unit_size)) > MAX_BLOCK_SIZE) {
		errno = EINVAL;
		return (-1);
	}
	chn_xfer_ptr->llp_cnt = max_frags;
	chn_xfer_ptr->param[0].sar = (uint64_t)(tinfo->src_addrs->paddr);
	chn_xfer_ptr->param[0].dar = (uint64_t)(tinfo->dst_addrs->paddr);
	chn_xfer_ptr->param[0].dst_msize = BURST_SIZE;
	chn_xfer_ptr->param[0].src_msize = BURST_SIZE;
	chn_xfer_ptr->param[0].lli_vddr = chn_xfer_ptr->llp_buffer;
	chn_xfer_ptr->param[0].lli_paddr = chn_xfer_ptr->llp_array_phy;
	return j6e_pdma_chan_block_xfer_prepare(chan_ptr,chan_ptr->handshake,&chn_xfer_ptr->param[0]);
}

/**
 * Start transfer.
 *
 * @param handle Channel handle.
 *
 * @return Always returns 0.
 */
static int dwc_dma_xfer_start(void* const handle)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct hobot_xfer_chan_param* const chn_info_ptr = handle;
	uint32_t const cidx = chn_info_ptr->chn_number;
	struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(cidx);
	uint32_t irq_mask = 0u;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	irq_mask |= (uint32_t)(PDMA_INT_BLK_DONE);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	irq_mask |= (uint32_t)(PDMA_INT_ALL_BLK_DONE) | (uint32_t)(PDMA_INT_ALL_ERR_EN);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	irq_mask |= (uint32_t)(PDMA_INT_CH_SUSPEND);
	j6e_pdma_chan_irq_enable_mask(chan_ptr,irq_mask);
	j6e_pdma_chan_irq_clear(chan_ptr, 0xffffffff);
	j6e_pdma_chan_enable(chan_ptr);
	//j6e_pdma_chan_dump_reg(chan_ptr);
	return (0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int dwc_dma_set_channel_timeout(void* const handle, int32_t timeout)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct hobot_xfer_chan_param* const chn_info_ptr = handle;
	uint32_t const cidx = chn_info_ptr->chn_number;
	struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(cidx);

	j6e_pdma_chan_set_fifo_timeout(chan_ptr,timeout);

	return (0);
}

/**
 * Abort transfer.
 *
 * @param handle Channel handle.
 *
 * @return Always returns 0.
 */
static int dwc_dma_xfer_abort(void* const handle) {
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct hobot_xfer_chan_param* const chn_info_ptr = handle;
	uint32_t const cidx = chn_info_ptr->chn_number;
	struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(cidx);
	j6e_pdma_chan_disable(chan_ptr);
	return (0);
}

/**
 * Transfer complete function.
 * @param handle Channel handle.
 *
 * @return  returns 0 on success or -1 on error .
 */
static int dwc_dma_xfer_complete(void* const handle)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct hobot_xfer_chan_param* const chn_info_ptr = handle;
	uint32_t const cidx = chn_info_ptr->chn_number;
	struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(cidx);
	uint64_t const status = chn_info_ptr->error_status & INVALID_INT_STATUS_MASK;
	if (j6e_pdma_chan_is_hw_enable(chan_ptr)) {
		j6e_pdma_chan_abort(chan_ptr);
	}
	j6e_pdma_chan_disable(chan_ptr);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (status != 0) {
		errno = EINTR;
		return (-1);
	}
	return (0);
}

/**
 * parse_init_options function.
 * @param string  options,dmac common struct.
 * @return 0 success;-1 fail.
 */
static int32_t parse_init_options(const char * const options, struct j6e_pdmac_com * const p_dmac_dev)
{
	char *keylist[] = { "priority" };
	char *value;
	char*    temp_ptr = NULL;
	char*    temp_ptr_head = NULL;
	p_dmac_dev->ist_priority = IST_THREAD_DEFAULT_PRIORITY;
	int opt ;

	if (options != NULL) {
		temp_ptr = strdup(options);
		temp_ptr_head = temp_ptr;
	}
	while ((temp_ptr != NULL) && (*temp_ptr != '\0')) {
		opt = getsubopt(&temp_ptr, keylist, &value);
		if (opt == -1) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(temp_ptr_head);
			return (-1);
		}
		switch (opt) {
			case 0:
				if ((value != NULL) && (*value != '\0')) {
					//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
					//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
					//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
					//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
					p_dmac_dev->ist_priority = (int)strtoimax(value, NULL, 10);
				}
				break;
			default:
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(temp_ptr_head);
				dwc_dma_slogf(SLOG2_ERROR, "%s: Unsupport init option ", __func__);
				return (-1);
		}
	}
	if (temp_ptr_head != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(temp_ptr_head);
	}
	if ((p_dmac_dev->ist_priority > sched_get_priority_max( SCHED_RR )) || (p_dmac_dev->ist_priority <= 0)) {
		p_dmac_dev->ist_priority = sched_get_priority_max( SCHED_RR );
	}
	return (0);
}

/**
 * Init function.
 * @param options Driver input options.
 * @return -1 on error,0 success.
 */
static int dwc_dma_init(const char* const options)
{
	int ret = 0;
	int save_errno = EOK;
	pthread_mutex_lock(&procs_init_mutex);
	n_users_in_process++;
	// Only initialize once per process
	do {
		if (n_users_in_process == 1) {
			if ((dwc_dma_slog2_init())!= 0) {
				save_errno = errno;
				n_users_in_process--;
				ret = -1;
				break;
			}
			// Map in DMA controllers reg_base
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
			dmac_dev.regs_base = mmap(NULL, DWC_PDMA_OFFSET_CHAN, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS, NOFD, (long int)DWC_PDMA_BASE);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			if (dmac_dev.regs_base == MAP_FAILED) {
				save_errno = errno;
				dwc_dma_slogf(SLOG2_ERROR, "%s: map DMAC register failed(%s)", __func__, strerror(errno));
				n_users_in_process--;
				ret = -1;
				break;
			}
			if (parse_init_options(options,&dmac_dev) != 0) {
				save_errno = EINVAL;
				dwc_dma_slogf(SLOG2_ERROR, "parse_dmac_init_options errorn");
				munmap(dmac_dev.regs_base, DWC_PDMA_OFFSET_CHAN);
				dmac_dev.regs_base = NULL;
				n_users_in_process--;
				ret = -1;
				break;
			}
			pthread_t id = 0;
			pthread_attr_t attr;
			pthread_attr_init(&attr);
			struct sched_param param;
			pthread_attr_setschedpolicy(&attr, SCHED_RR);
			param.sched_priority = dmac_dev.ist_priority;
			pthread_attr_setschedparam(&attr, &param);
			sched_setparam(0, &param);
			pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
			if (pthread_create(&id, &attr, &dma_hardware_ist, &dmac_dev) != 0) {
				save_errno = errno;
				dwc_dma_slogf(SLOG2_ERROR, "creat ist thread failed");
				munmap(dmac_dev.regs_base, DWC_PDMA_OFFSET_CHAN);
				dmac_dev.regs_base = NULL;
				ret = -1;
				n_users_in_process--;
				break;
			}
			pthread_setname_np(id, "pdma_ist");
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_ENABLE, dmac_dev.regs_base + PDMA_CFG_REG);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_IRQ_ENABLE, dmac_dev.regs_base + PDMA_INT_MASK_1);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_IRQ_ENABLE, dmac_dev.regs_base + PDMA_INT_MASK_0);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_IRQ_ENABLE, dmac_dev.regs_base + PDMA_INT_MASK_2);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_IRQ_ENABLE, dmac_dev.regs_base + PDMA_INT_MASK_3);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_IRQ_ENABLE, dmac_dev.regs_base + PDMA_INT_MASK_1);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_IRQ_ENABLE, dmac_dev.regs_base + PDMA_INT_MASK_4);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			iowrite32(PDMAC_IRQ_ENABLE, dmac_dev.regs_base + PDMA_INT_MASK_5);
			for(uint32_t i = 0 ; i < XDMA_CHANNEL_NUM ; i++) {
				pdma0chan[i].handshake = i;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				pdma0chan[i].tx = i % 2;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				pdma0chan[i].dev_id= i / 2;
			}
		}
		ret = 0;
	} while (0);
	pthread_mutex_unlock(&procs_init_mutex);
	errno = save_errno;
	return (ret);
}

/**
 * Fini function. For backward compatibility only.
 *
 * @return none.
 */
static void dwc_dma_fini(void)
{
	pthread_mutex_lock(&procs_init_mutex);
	if (n_users_in_process == 1) {
		dmac_dev.release_flag = RELEASED;
		if (dmac_dev.regs_base != NULL) {
			munmap(dmac_dev.regs_base, DWC_PDMA_OFFSET_CHAN);
			dmac_dev.regs_base = NULL;
		}
	}
	n_users_in_process--;
	pthread_mutex_unlock(&procs_init_mutex);
}

/**
 * Gets actual number of transfered bytes.
 *
 * There are two scenarios supported. First (most usual) scenario is when a channel completed a major loop and DONE bit is set.
 * In that case the llp_last_sda is set by DW DMA and contains address of the last destination address. We cannot
 * read destination address from llp register directly because llp is automatically reloaded. We can only calculate
 * bytes transfered to the destination so it is usable for receivers using DMA, eg. UART RX.
 *
 * Second scenario is when a channel is idle or completed a minor loop so DONE bit is not set. In that case we read
 * source or destination address directly from llp register and calculate transferred bytes.
 *
 * Total amount of transfered bytes is not calculated correctly when DMA_MODE_FLAG_REPEAT flag is set for a channel.
 * In that case an amount of transfered bytes is calculated only for last iteration from a begin to an address
 * stored in the llp_last_sda variable.
 *
 * @param handle Channel handle.
 *
 * @return Number of transfered bytes.
 */
static unsigned dwc_dma_bytes_left(void* const handle)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const struct hobot_xfer_chan_param* const chn_info_ptr = handle;
	const struct j6e_pdmac_chan* const chan_ptr = get_chan_ptr(chn_info_ptr->chn_number);
	/* Read llp register for local access */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	unsigned const cur_blocks = j6e_dmac_chan_ioread32(chan_ptr,PDMA_CHX_STATUS0) & TRANSFER_SIZE_MASK;
	const struct hobot_pdma_lli* llp_ptr = chn_info_ptr->llp_buffer;
	//coverity[misra_c_2012_rule_13_2_violation:SUPPRESS], ## violation reason SYSSW_V_13.2_01
	const uint64_t llp_reg = ((uint64_t)(j6e_dmac_chan_ioread32(chan_ptr, PDMA_CHX_LLP_HI)) << 32) | (uint64_t)j6e_dmac_chan_ioread32(chan_ptr, PDMA_CHX_LLP_LO);
	uint32_t const block_completed = (uint32_t)((llp_reg - (uint64_t)chn_info_ptr->llp_array_phy) / sizeof(struct hobot_pdma_lli));
	uint32_t tr_blocks = 0;
	uint32_t total_blocks = 0;
	uint32_t i;
 	for (i = 0; i < block_completed; i++) {
		tr_blocks += llp_ptr->rx_bytes;
		llp_ptr++;
	}
	total_blocks = tr_blocks;
	tr_blocks += cur_blocks;
	for (i = block_completed; i < chn_info_ptr->llp_cnt; i++) {
		total_blocks += llp_ptr->rx_bytes;
		llp_ptr++;
	}
	return (total_blocks - tr_blocks);
}

/**
 * Initialize function pointer table.
 *
 * @param functable Function pointer table address.
 * @param tabsize   Function pointer table size.
 *
 * @return Always returns 0.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int get_dmafuncs(dma_functions_t *funcs, int const tabsize)
{
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, driver_info, dwc_dma_driver_info, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, channel_info, dwc_dma_channel_info, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, channel_attach, dwc_dma_channel_attach, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, channel_release, dwc_dma_channel_release, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, alloc_buffer, dwc_dma_alloc_buffer, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, free_buffer, dwc_dma_free_buffer, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, setup_xfer, dwc_dma_setup_xfer, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, xfer_start, dwc_dma_xfer_start, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, xfer_abort, dwc_dma_xfer_abort, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, xfer_complete, dwc_dma_xfer_complete, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, init, dwc_dma_init, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, fini, dwc_dma_fini, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, bytes_left, dwc_dma_bytes_left, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, query_channel, dwc_dma_query_channel, tabsize);
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	DMA_ADD_FUNC(funcs, channel_attach_smmu, dwc_dma_channel_attach_smmu, tabsize);
	return (0);
}
/** @} */ /* End of dwc */
