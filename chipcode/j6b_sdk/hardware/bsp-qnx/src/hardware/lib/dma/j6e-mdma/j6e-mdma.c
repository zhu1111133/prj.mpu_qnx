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
#include <hw/inout.h>
#include <drvr/hwinfo.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <aarch64/inline.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>
#define DMA_ADDR_T_DEFINED

#include "slogf.h"
#include "hobot_diag.h"
#include "hobot_diag_id.h"

#include "j6e-mdma.h"

/**
 * @file        src/lib/dma/j6e-mdma/j6e-mdma.c
 * @addtogroup  dmac
 * @{
 */

/** DMAC device info structure type */
typedef struct dwc_device_info_s {
	void*                              volatile dmac_regs_base;
} dwc_dev_t;

static dwc_dev_t *dwc_dev = NULL;

/** DMA channel info structure type */
typedef struct chn_data_s {
	dma_lli_t*                         llp_buffer;     /* Address of llp array, used for scatter/gather.*/
	paddr_t                            llp_array_phy;  /* Physical address of llp array, used for scatter/gather */
	struct smmu_object*                sop;            /* SMMU object */
	uint64_t                           error_status;   /* Channel error status */
	uint32_t                           chn_irq;        /* Channel IRQ number */
	int                                chn_int_id;     /* Value returned by InterruptAttach() method */
	dma_attach_flags                   attach_flags;   /* Channel attache flags */
	uint32_t                           chn_number;     /* Channel number */
	uint32_t                           llp_cnt;        /* Number of llp used */
	int                                tpmfd;          /* Typed memory file descriptor */
	int                                release_flag;   /*to release IST*/
	struct sigevent                    event;          /* Channel event structure pointer */
} chn_info_t;

static int   dwc_dma_xfer_abort(void* handle);
static int   dwc_dma_alloc_buffer(void* handle, dma_addr_t* addr, unsigned size, unsigned flags);
static void  dwc_dma_free_buffer(void* handle, dma_addr_t *addr);
static void* dma_hardware_ist(void* param);
static int n_users_in_process = 0;
static pthread_mutex_t procs_init_mutex = PTHREAD_MUTEX_INITIALIZER;

static inline uint32_t did2mid(uint32_t did){
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return ModuleId_Mdma2 + did;
}

/**
 * Converts read/write data bus transfer size from number of bits to the value
 * required by SSIZE/DSIZE bit-field in the llpa_ATTR register.
 *
 * @param num_of_bits r/w data bus transfer size, e.g. 8, 16, 32, ....
 *
 * @return SSIZE/DSIZE value or > 6 in case of unsupported value.
 */
static inline uint64_t get_rw_size(const uint32_t num_of_bits)
{
	uint64_t i;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i <= 6; i++) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		if (num_of_bits == (1u << (i + 3))) {
			return (i);
		}
	}
	return (i);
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
	// Attach this thread to the interrupt source.
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	chn_info_t* const chn_info_ptr = param;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const didx = chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const cidx = chn_info_ptr->chn_number % DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	dwc_dmac_t* const dmac = dwc_dev->dmac_regs_base + (DWC_DMAC_SIZE * didx);
	uint64_t const intr_chnl = CHAN_INT_COMPLETE;
	uint64_t status;
	int save_error = EOK;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	chn_info_ptr->chn_int_id = InterruptAttachThread((int)(XDMA_FIRST_INTERRUPT + didx * 3 + cidx), _NTO_INTR_FLAGS_EXCLUSIVE | _NTO_INTR_FLAGS_NO_UNMASK);
	if (chn_info_ptr->chn_int_id == -1) {
		save_error = errno;
		dwc_dma_slogf(SLOG2_ERROR, "InterruptAttachThread failure:%s", strerror(save_error));
		//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
		abort();
	}
	while (1) {
		// Wait for the interrupt to assert.
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		int const rc = InterruptWait((int)(_NTO_INTR_WAIT_FLAGS_UNMASK | _NTO_INTR_WAIT_FLAGS_FAST), NULL);
		if (rc == -1) {
			save_error = errno;
			dwc_dma_slogf(SLOG2_ERROR, "InterruptWait return failed:%s", strerror(save_error));
		}
		if (chn_info_ptr->release_flag == RELEASED) {
			dwc_dma_slogf(SLOG2_INFO, "IST return\n");
			break;
		}
		status = dmac->ch[cidx].int_stat;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (!status) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
			diag_send_event_software(did2mid(didx), EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if ((status & intr_chnl) == 0) {
			save_error = ENODEV;
			dwc_dma_slogf(SLOG2_ERROR, "channel int not correct %lx ", status);
		}
		/* clear the interrupt */
		dmac->ch[cidx].int_clr = status;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((chn_info_ptr->event.sigev_notify & SIGEV_FLAG_UPDATEABLE) != 0) {
			chn_info_ptr->event.sigev_value.sival_int = save_error;
		}
		MsgDeliverEvent(0, & chn_info_ptr->event);
		chn_info_ptr->error_status = status;
	}
	InterruptDetach(chn_info_ptr->chn_int_id);
	dwc_dma_slogf(SLOG2_DEBUG2,"chan %d 's int %d detached\n", chn_info_ptr->chn_number, chn_info_ptr->chn_int_id);
	return (NULL);
}

/**
 * Deallocate channel resources.
 *
 * @param chan_ptr Pointer to the SDMA library Channel control structure.
 */
static void chan_free_resources(chn_info_t* chn_info_ptr)
{
	rsrc_request_t req = { 0 };
	if (chn_info_ptr->chn_int_id != -1) {
		chn_info_ptr->release_flag = RELEASED;
		InterruptUnblock(chn_info_ptr->chn_int_id);
		dwc_dma_slogf(SLOG2_DEBUG2,"chan %d 's int %d InterruptUnblock\n", chn_info_ptr->chn_number, chn_info_ptr->chn_int_id);
	}
	if (chn_info_ptr->llp_buffer != NULL) {
		dma_addr_t addr;
		addr.vaddr = (void*)chn_info_ptr->llp_buffer;
		addr.paddr = (off64_t)chn_info_ptr->llp_array_phy;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		addr.len = sizeof(dma_lli_t) * MAX_DESCRIPTORS;
		dwc_dma_free_buffer((void*)chn_info_ptr, &addr);
	}
	if (chn_info_ptr->sop != NULL) {
		struct smmu_map_entry entry;
		entry.phys = (uintptr64_t)chn_info_ptr->llp_array_phy;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		entry.len = sizeof(dma_lli_t) * MAX_DESCRIPTORS;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		smmu_mapping_add(chn_info_ptr->sop, SMF_NONE, 0, 1, &entry, 0);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		smmu_device_add_mmio(NULL, DWC_DMA2_BASE + (chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB) * DWC_DMAC_SIZE, DWC_NUM_BYTE_REGISTERS);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (chn_info_ptr->chn_number < XDMA_CHANNEL_NUM) {
		req.length = 1;
		req.start = chn_info_ptr->chn_number;
		req.end = chn_info_ptr->chn_number;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		req.flags = RSRCDBMGR_DMA_CHANNEL | RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_NAME;
		req.name = "dwc-mdma";
		if (rsrcdbmgr_detach(&req, 1) != EOK) {
			dwc_dma_slogf(SLOG2_ERROR, "%s: rsrcdbmgr_detach failed with status %s", __func__, strerror(errno));
		}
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
static int dwc_dma_driver_info(dma_driver_info_t* const info)
{
	info->dma_version_major = DMALIB_VERSION_MAJOR;
	info->dma_version_minor = DMALIB_VERSION_MINOR;
	info->dma_rev = DMALIB_REVISION;
	info->lib_rev = 0;
	info->description = SEM_XDMA_DESCRIPTION_STR;
	info->num_channels = XDMA_CHANNEL_NUM;
	/* ccfg.CH_PRIOR  = [0, DMAX_NUM_CHANNELS-1] */
	info->max_priority = DW_DMAC_CHANNEL_NUMB - 1;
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
static int dwc_dma_channel_info(const unsigned channel, dma_channel_info_t* const info)
{
	info->max_xfer_size = MAX_BLOCK_SIZE * FIX_WIDTH_TO_BYTES;               // 0x3FFFFF(bit0-21) * 16 (128 fix width)
	info->max_src_fragments = MAX_DESCRIPTORS;
	info->max_dst_fragments = MAX_DESCRIPTORS;
	info->max_src_segments = 0;
	info->max_dst_segments = 0;
	/* Supports 128 byte unit sizes */
	info->xfer_unit_sizes = 0x80;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	info->caps = DMA_CAP_EVENT_ON_COMPLETE |
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				 DMA_CAP_EVENT_PER_SEGMENT |
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				 DMA_CAP_DEVICE_TO_MEMORY |
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				 DMA_CAP_MEMORY_TO_DEVICE |
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				 DMA_CAP_MEMORY_TO_MEMORY;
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
static int parse_channel_options(chn_info_t* const chn_info_ptr, const char* const options)
{
	int      opt = 0;
	char*    value = NULL;
	char*    temp_ptr = NULL;
	char*    temp_ptr_head = NULL;
	char*    channel_create_opts[] = {
		"mem",              /* Typed memory required */
		NULL
	};
	chn_info_ptr->tpmfd = NOFD;
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (options) {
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
	const chn_info_t* const cinfo = handle;
	chninfo->chan_idx = cinfo->chn_number;
	chninfo->irq = cinfo->chn_irq;
}

/**
 * check if the channel is used
 * @param channel the channle allocated from db resource mamanger
 * @return Return 0 means used by others,you can't use it; 1 means you can use it
 */
static int is_channel_usable(const uint64_t channel)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint64_t const didx = channel / DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint64_t const cidx = channel % DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	const dwc_dmac_t* const dmac = dwc_dev->dmac_regs_base + (DWC_DMAC_SIZE * didx);
	// What if the client crashed or didn't disable the channel before it exits?
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return (dmac->dmac_ch_en & (ENABLE_CH_EN << cidx)) ? 0 : 1;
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
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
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
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		req.flags = RSRCDBMGR_DMA_CHANNEL | RSRCDBMGR_FLAG_RANGE | RSRCDBMGR_FLAG_NAME;
		req.name = "dwc-mdma";
		if (rsrcdbmgr_attach(&req, 1) == -1) {
			dwc_dma_slogf(SLOG2_ERROR, "%s: rsrcdbmgr_attach(request: 0x%jx-0x%jx) failed: %s\n", __func__, req.start, req.end, strerror(errno));
			break;
		}
		if (is_channel_usable(req.start)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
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
static void *dwc_dma_channel_attach(const char* const optstring, const struct sigevent* const event, unsigned* const channel, int const prio,
									dma_attach_flags const flags)
{
	chn_info_t* chn_info_ptr = NULL;
	dma_addr_t  addr;
	int save_errno = EOK;
	int ret;
	do {
		if (channel == NULL) {
			save_errno = EFAULT;
			dwc_dma_slogf(SLOG2_ERROR, "channel or event NULL\n");
			break;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		chn_info_ptr = calloc(1, sizeof(chn_info_t));
		if (chn_info_ptr == NULL) {
			save_errno = errno;
			dwc_dma_slogf(SLOG2_ERROR, "%s: calloc(size: %zx) failed: %s", __func__, sizeof(chn_info_t), strerror(errno));
			break;
		}
		if (parse_channel_options(chn_info_ptr, optstring) != 0) {
			save_errno = EINVAL;
			dwc_dma_slogf(SLOG2_ERROR, "parse_channel_options error\n");
			chan_free_resources(chn_info_ptr);
			chn_info_ptr = NULL;
			break;
		}
		chn_info_ptr->chn_number = request_usable_channel(channel, flags);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (chn_info_ptr->chn_number >= XDMA_CHANNEL_NUM) {
			save_errno = ECHRNG;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			dwc_dma_slogf(SLOG2_ERROR, "%s: can't find usable channel", __func__);
			chan_free_resources(chn_info_ptr);
			chn_info_ptr = NULL;
			break;
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		chn_info_ptr->chn_irq = XDMA_FIRST_INTERRUPT + (chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB) * 3 + chn_info_ptr->chn_number % DW_DMAC_CHANNEL_NUMB;
		chn_info_ptr->chn_int_id = -1;
		chn_info_ptr->attach_flags = flags;
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
		//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
		ret = dwc_dma_alloc_buffer((void*)chn_info_ptr, &addr, sizeof(dma_lli_t) * MAX_DESCRIPTORS, DMA_BUF_FLAG_NOCACHE);
		if (ret != 0) {
			save_errno = errno;
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			dwc_dma_slogf(SLOG2_ERROR, "%s: mmap(llp_buffer, size: 0x%zx) failed", __func__, sizeof(dma_lli_t) * MAX_DESCRIPTORS);
			chan_free_resources(chn_info_ptr);
			chn_info_ptr = NULL;
			break;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		chn_info_ptr->llp_buffer = addr.vaddr;
		chn_info_ptr->llp_array_phy = (uint64_t)addr.paddr;
		if (event != NULL) {
			chn_info_ptr->event = *event;
			char thread_name[25] = {0};
			pthread_t id = 0;
			pthread_attr_t attr;
			pthread_attr_init(&attr);
			struct sched_param param;
			pthread_attr_setschedpolicy(&attr, SCHED_RR);
			param.sched_priority = IST_THREAD_PRIORITY;
			pthread_attr_setschedparam(&attr, &param);
			sched_setparam(0, &param );
			pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
			if (pthread_create(&id, &attr, &dma_hardware_ist, chn_info_ptr) != 0) {
				save_errno = errno;
				chan_free_resources(chn_info_ptr);
				chn_info_ptr = NULL;
				break;
			}
			//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
			sprintf(thread_name, "mdma_ist_%u", chn_info_ptr->chn_number);
			pthread_setname_np(id,thread_name);
		}
		*channel = chn_info_ptr->chn_number;
	} while (0);
	errno = save_errno;
	return ((void*)chn_info_ptr);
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
static void* dwc_dma_channel_attach_smmu(const char* const optstring, const struct sigevent* const event, unsigned* const channel, int const prio, dma_attach_flags const flags, struct smmu_object* const sop)
{
	int status = EOK;
	chn_info_t* handle = NULL;
	struct smmu_map_entry entry;
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	handle = dwc_dma_channel_attach(optstring, event, channel, prio, flags);
	if (handle == NULL) {
		return (handle);
	}
	if (sop == NULL) {
		return (handle);
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	status = smmu_device_add_mmio(sop, DWC_DMA2_BASE + (handle->chn_number / DW_DMAC_CHANNEL_NUMB) * DWC_DMAC_SIZE, DWC_NUM_BYTE_REGISTERS);
	if (status == -1) {
		status = errno;
		chan_free_resources(handle);
		errno = status;
		return (NULL);
	}
	entry.phys = (uintptr64_t)handle->llp_array_phy;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	entry.len = sizeof(dma_lli_t) * MAX_DESCRIPTORS;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (smmu_mapping_add (sop, SMF_READ | SMF_WRITE, 0, 1, &entry, 0) == -1) {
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
 * @param handle Channel handle.
 */
static void dwc_dma_channel_release(void* const handle)
{
	int ret;
	// Disable channel
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = dwc_dma_xfer_abort(handle);
	// Free channel resources
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	if (ret == 0) {
		chan_free_resources(handle);
	} else {
		dwc_dma_slogf(SLOG2_ERROR, "Fail to free chan resources due to dma abort failed\n");
	}
}

/**
 * Frees DMA transfer buffer.
 * @param handle Channel handle.
 * @param addr DMA buffer description structure.
 */
static void dwc_dma_free_buffer(void * const handle, dma_addr_t *addr)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	chn_info_t* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((addr->len != 0) && (addr->vaddr != NULL)) {
		if ((chn_info_ptr != NULL) && (chn_info_ptr->sop != NULL)) {
			struct smmu_map_entry entry;
			entry.phys = (uintptr64_t)addr->paddr;
			entry.len = addr->len;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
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
static int dwc_dma_alloc_buffer(void* const handle, dma_addr_t *addr, unsigned const size, unsigned const flags)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	chn_info_t* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int prot_flags = PROT_READ | PROT_WRITE;
	int map_flags = MAP_SHARED;
	int save_errno = EOK;
	if (chn_info_ptr == NULL) {
		errno = EFAULT;
		return(-1);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((flags & DMA_BUF_FLAG_NOCACHE) != 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		prot_flags |= PROT_NOCACHE;
	}
	if (chn_info_ptr->tpmfd == NOFD) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		map_flags = MAP_ANON | MAP_PHYS;
	}
	/* Allocate a physically contiguous buffer */
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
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
 * @param frag_idx             llp index.
 * @param llp_ptr       Pointer to llp memory.
 * @param chn_info_ptr  Pointer to channel info structure.
 * @param tinfo         Pointer to dma_transfer_t structure.
 * @param src_addr      Source address.
 * @param dst_addr      Destination address.
 * @param buff_len      Source and Destination buffer length.
 * @param last_llp      Set for last llp.
 *
 * @return Returns number of bytes to be transfered.
 */
static uint32_t fill_llp_n(
	uint32_t const              frag_idx,
	dma_lli_t* const            llp_ptr,
	const chn_info_t* const     chn_info_ptr,
	const dma_transfer_t* const tinfo,
	off64_t const               src_addr,
	off64_t const               dst_addr,
	uint32_t const              buff_len,
	unsigned const              last_llp)
{
	uint32_t sof;
	uint32_t dof;
	uint32_t xfer_size, xfer_count;
	const uint64_t llp_ptr_phy = chn_info_ptr->llp_array_phy;
	uint64_t ctl = 0;
	uint64_t attr;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const data_width = tinfo->xfer_unit_size * 8 / BURST_SIZE;
	uint64_t const data_width_encoded = get_rw_size(data_width);
	attr = (data_width_encoded << SRC_TR_WIDTH_SHIFT) | (data_width_encoded << DST_TR_WIDTH_SHIFT);
	if (tinfo->xfer_bytes > buff_len) {
		/* Number of bytes to be transferred per request > destination buffer[i] size */
		xfer_size = buff_len;
		xfer_count = 1;
	}
	else {
		xfer_size = tinfo->xfer_bytes;              /*burst length in bytes */
		xfer_count = buff_len / xfer_size;
	}
	/* Clear llp buffer */
	memset(llp_ptr, 0, sizeof(dma_lli_t));
	llp_ptr->sar = (uint64_t)src_addr;                      /* Set source address */
	llp_ptr->dsr = (uint64_t)dst_addr;                      /* Set destination address */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	llp_ptr->block_size = (xfer_count * xfer_size) / (tinfo->xfer_unit_size / PER_BURST_BYTES) / (DATA_WIDTH_BITS / 8) - 1;
	/* llp reg */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	llp_ptr->llp = ((uint64_t)(llp_ptr_phy + (frag_idx + 1) * sizeof(dma_lli_t))) & ADDR_64_ALIGN;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	sof = (tinfo->src_flags & DMA_ADDR_FLAG_NO_INCREMENT) ? 0ul : data_width;             /* Source data width or no increment */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	dof = (tinfo->dst_flags & DMA_ADDR_FLAG_NO_INCREMENT) ? 0ul : data_width;             /* Destination data width or no increment */
	/* ctl reg */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (sof > 0) {
		ctl &= ~(NO_CHANGE << SINC_SHIFT);
	}
	else {
		ctl |= NO_CHANGE << SINC_SHIFT;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (dof > 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ctl &= ~(NO_CHANGE << DINC_SHIFT);
	}
	else {
		ctl |= NO_CHANGE << DINC_SHIFT;
	}
	/* TR width */
	ctl |= attr;
	uint64_t const msize = 0;
	ctl |= (msize << SRC_MSIZE_SHIFT) | (msize << DST_MSIZE_SHIFT);
	ctl &= (~(SRC_WIDTH_MASK | DST_WIDTH_MASK));
	ctl |= (BITS128_VAL << SRC_TR_WIDTH_SHIFT) | (BITS128_VAL << DST_TR_WIDTH_SHIFT);     //must set width 128bits
	/* AR  port  bit-34-32 */
	/* AW  port  bit-37-35 */
	/* AR_LEN/EN  port bit-38-46 */
	ctl |= (1ul << AR_LEN_EN_SHIFT) | (AR_AW_LEN_VAL << AR_LEN_SHIFT);
	/* AW_LEN/EN  port bit 47-55 */
	ctl |= (1ul << AW_LEN_EN_SHIFT) | (AR_AW_LEN_VAL << AW_LEN_SHIFT);
	/* SRC/DST_STAT_EN bit-56-57 */
	/* IOC_BLK_TR_INT bit-58 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((chn_info_ptr->attach_flags & DMA_ATTACH_EVENT_PER_SEGMENT) != 0) {
		ctl |= BLOCK_INT_EN << BLOCK_INT_SHIFT;
	}
	//  ctl |= 1ul << 58;//enable complete interrupt.
	/* shadow_or_lli_last bit-62 */
	if (last_llp == SHADOWREG_OR_LLI_LAST) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if ((tinfo->mode_flags & DMA_MODE_FLAG_REPEAT) == 0) {
			ctl |= SHADOWREG_OR_LLI_LAST << SHADOWREG_OR_LLI_LAST_SHIFT;
		}
		else {
			/* refer to the first one */
			llp_ptr->llp = (llp_ptr_phy & ADDR_64_ALIGN);
		}
	}
	/* shadow_or_lli_valid bit-63 */
	ctl |= SHADOW_OR_LLI_VALID;
	ctl |= AWR_CACHE_VALUE << AW_CACHE_SHIFT; /* set */
	ctl |= AWR_CACHE_VALUE << AR_CACHE_SHIFT;
	llp_ptr->ctl = ctl;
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int dwc_dma_setup_xfer(void* const handle, const dma_transfer_t* const tinfo)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	chn_info_t* chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const didx = chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const cidx = chn_info_ptr->chn_number % DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	dwc_dmac_t* const dmac = dwc_dev->dmac_regs_base + (DWC_DMAC_SIZE * didx);
	dma_lli_t* llp_ptr;
	uint32_t  frag_idx;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const data_width = (uint16_t)(tinfo->xfer_unit_size * 8 / BURST_SIZE);
	uint32_t  buff_off;
	uint32_t  buff_n_len;
	unsigned  max_frags;
	off64_t  p_sar;
	off64_t  p_dar;
	uint64_t  ccfg = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (data_width != 128) {
		errno = EINVAL;
		return (-1);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((tinfo->src_flags & DMA_ADDR_FLAG_DECREMENT)
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		|| (tinfo->dst_flags & DMA_ADDR_FLAG_DECREMENT)) {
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
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((tinfo->xfer_bytes * 8) < 128) {
		errno = EINVAL;
		return (-1);
	}
	/* clear the channel regs */
	dmac->ch[cidx].sar_l = 0;
	dmac->ch[cidx].sar_h = 0;
	dmac->ch[cidx].dar_l = 0;
	dmac->ch[cidx].dar_h = 0;
	dmac->ch[cidx].blk_ts = 0;
	dmac->ch[cidx].ctl = 0;
	dmac->ch[cidx].cfg = 0;
	llp_ptr = chn_info_ptr->llp_buffer;
	p_sar = tinfo->src_addrs[0].paddr;
	p_dar = tinfo->dst_addrs[0].paddr;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (tinfo->src_fragments == 1) {
		max_frags = tinfo->dst_fragments;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	else if (tinfo->dst_fragments == 1) {
		max_frags = tinfo->src_fragments;
	}
	else {
		dwc_dma_slogf(SLOG2_ERROR, "%s: Parameter error. Only source or destination buffer can be fragmented, not both! src_fragments = %d, dst_fragments = %d",
			 __func__, tinfo->src_fragments, tinfo->dst_fragments);
		errno = EINVAL;
		return (-1);
	}
	for (frag_idx = 0; frag_idx < max_frags; frag_idx++) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (tinfo->dst_fragments == 1) {
			buff_n_len = tinfo->src_addrs[0].len;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if (tinfo->src_flags & DMA_ADDR_FLAG_SEGMENTED) {
				//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
				p_sar = tinfo->src_addrs[0].paddr + (off64_t)(frag_idx * buff_n_len);
			}
			else {
				p_sar = tinfo->src_addrs[frag_idx].paddr;
				buff_n_len = tinfo->src_addrs[frag_idx].len;
			}
		}
		else {
			buff_n_len = tinfo->dst_addrs[0].len;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if (tinfo->dst_flags & DMA_ADDR_FLAG_SEGMENTED) {
				//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
				p_dar = tinfo->dst_addrs[0].paddr + (off64_t)((off64_t)frag_idx * (off64_t)buff_n_len);
			}
			else {
				p_dar = tinfo->dst_addrs[frag_idx].paddr;
				buff_n_len = tinfo->dst_addrs[frag_idx].len;
			}
		}
		buff_off = fill_llp_n(frag_idx, llp_ptr, chn_info_ptr, tinfo,
							p_sar,
							p_dar,
							buff_n_len,
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
							(frag_idx == (max_frags - 1)));/* True for last llp */
		if (buff_off > MAX_BLOCK_SIZE * FIX_WIDTH_TO_BYTES) {
			dwc_dma_slogf(SLOG2_ERROR, "Parameter error,overflow block size.the size =%u\n",buff_off);
			errno = EINVAL;
			return (-1);
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if ((tinfo->src_flags & DMA_ADDR_FLAG_NO_INCREMENT) == 0) {
			p_sar += (off64_t)buff_off;
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if ((tinfo->dst_flags & DMA_ADDR_FLAG_NO_INCREMENT) == 0) {
			p_dar += (off64_t)buff_off;
		}
		llp_ptr++;
	}
	chn_info_ptr->llp_cnt = max_frags;
	ccfg |= (3ul << 0) | (3ul << 2);
	/* assign dma mux ports to the channel */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ccfg |= (uint64_t)(cidx * 2) << PORT_SEL_SRC_SHIFT;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ccfg |= (uint64_t)(cidx * 2 + 1) << PORT_SEL_DST_SHIFT;
	/* flow control and hs */
	ccfg |= HAND_SHAKE_HARD << HAND_SHAKE_SHIFT_SRC;
	ccfg |= HAND_SHAKE_HARD << HAND_SHAKE_SHIFT_DST;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if ((tinfo->src_flags & DMA_ADDR_FLAG_MEMORY) && (tinfo->dst_flags & DMA_ADDR_FLAG_MEMORY)) {
		ccfg |= (uint64_t)TRASFER_TYPE_M2M << TRASFER_TYPE_SHIFT;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	else if ((tinfo->src_flags & DMA_ADDR_FLAG_MEMORY) && (tinfo->dst_flags & DMA_ADDR_FLAG_DEVICE)) {
		ccfg |= (uint64_t)TRASFER_TYPE_M2D << TRASFER_TYPE_SHIFT;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	else if ((tinfo->src_flags & DMA_ADDR_FLAG_DEVICE) && (tinfo->dst_flags & DMA_ADDR_FLAG_DEVICE)) {
		ccfg |= (uint64_t)TRASFER_TYPE_D2D << TRASFER_TYPE_SHIFT;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	else if ((tinfo->src_flags & DMA_ADDR_FLAG_DEVICE) && (tinfo->dst_flags & DMA_ADDR_FLAG_MEMORY)) {
		ccfg |= (uint64_t)TRASFER_TYPE_D2M << TRASFER_TYPE_SHIFT;
	}
	else {
		dwc_dma_slogf(SLOG2_ERROR, "%s: invalid tc setting, src_flags:0x%x, dst_flags:0x%x", __func__, tinfo->src_flags, tinfo->dst_flags);
		errno = EINVAL;
		return (-1);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ccfg |= (uint64_t)cidx << RPIO_SHIFT;     //priority
	ccfg |= SRC_OSR_MASK;      //outstanding limit src
	ccfg |= DST_OSR_MASK;      //outsttanding limit dst
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dmac->ch[cidx].cfg = ccfg;
	dmac->ch[cidx].int_clr = MASK_ALL_BITS;
	uint64_t intr = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((chn_info_ptr->attach_flags & DMA_ATTACH_EVENT_PER_SEGMENT) != 0) {
		intr |= 1ul << 0;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((chn_info_ptr->attach_flags & DMA_ATTACH_EVENT_ON_COMPLETE) != 0) {
		intr |= 1ul << 1;
	}
	dmac->ch[cidx].int_sig_en = intr;
	dmac->ch[cidx].int_stat_en = intr;
	dmac->ch[cidx].llp = ((uint64_t)(chn_info_ptr->llp_array_phy) >> 6) << 6;
	dmac->ch[cidx].int_stat_en &= (~CH_INT_STATUS_MASK);
	dmac->ch[cidx].int_stat_en |= CH_INT_STATUS_EN;
	dmac->ch[cidx].int_sig_en &= (~CH_INT_SIGNAL_MASK);
	dmac->ch[cidx].int_sig_en |= CH_INT_SIGNAL_EN;
	//must set width 128;
	dmac->ch[cidx].ctl &= (~(SRC_WIDTH_MASK | DST_WIDTH_MASK));
	dmac->ch[cidx].ctl |= (BITS128_VAL << SRC_TR_WIDTH_SHIFT) | (BITS128_VAL << DST_TR_WIDTH_SHIFT);     //must set width 128BITS
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (didx != 0) {
		dmac->ch[cidx].ctl |= AXI_MASTER2;//FOR speed
	}
	dmac->ch[cidx].ctl |= AWR_CACHE_VALUE << AW_CACHE_SHIFT;
	dmac->ch[cidx].ctl |= AWR_CACHE_VALUE << AR_CACHE_SHIFT;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	dmac->ch[cidx].blk_ts = tinfo->xfer_bytes / (tinfo->xfer_unit_size / PER_BURST_BYTES) / (data_width / 8) - 1;
	__sync_synchronize();
	return (0);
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
	const chn_info_t* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const didx = chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const cidx = chn_info_ptr->chn_number % DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	dwc_dmac_t* const dmac = dwc_dev->dmac_regs_base + (DWC_DMAC_SIZE * didx);
	__sync_synchronize();
	dmac->dmac_cfg |= ENABLE_DMAC_INT;     //enable dmc and global interrupt
	dmac->dmac_ch_en = (ENABLE_CH_EN | ENABLE_CH_EN_WRITE) << cidx;     //writing
	return (0);
}

/**
 * Sleep us
 *
 * @param us time to sleep
 * @retval  0  Success.
 * @retval  -1 In case of any other error.
 */
static inline int dwc_dma_sleep_us(unsigned us)
{
    struct timespec req;

    const unsigned sec_u = us / 1000000U;
    const unsigned rem_u = us % 1000000U;

    const uint64_t nsec_u64 = (uint64_t)rem_u * 1000ULL;

    req.tv_sec  = (time_t)sec_u;
    req.tv_nsec = (long)nsec_u64;

    while (nanosleep(&req, &req) == -1) {
        if (errno == EINTR) {
            return -1;
        }

        if (errno != EAGAIN) {
            return -1;
        }
    }

    return 0;
}

/**
 * Abort transfer.
 *
 * @param handle Channel handle.
 *
 * @return  Execution status.
 * @retval  0  Success.
 * @retval  -1 In case of any other error.
 */
static int dwc_dma_xfer_abort(void* const handle)
{
	int i = 0 ;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const chn_info_t* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const didx = chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const cidx = chn_info_ptr->chn_number % DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	dwc_dmac_t* const dmac = dwc_dev->dmac_regs_base + (DWC_DMAC_SIZE * didx);
	dmac->dmac_ch_en = (DISABLE_CH | ENABLE_CH_EN_WRITE) << cidx;     //writing to disable

	for (i = 0; i < 100; i++) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if ((dmac->dmac_ch_en & (ENABLE_CH_EN << cidx)) == 0) {
			return (0);
		}

		if (dwc_dma_sleep_us(10) != 0) {
			dwc_dma_slogf(SLOG2_WARNING, "dwc_dma_xfer_abort interrupted by signal\n");
			errno = EINTR;
			return (-1);
 		}
	}

	dwc_dma_slogf(SLOG2_ERROR, "dwc_dma_xfer_abort tiemout\n");
	errno = ETIMEDOUT;
	return (-1);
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
	const chn_info_t* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const didx = chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const cidx = chn_info_ptr->chn_number % DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	dwc_dmac_t* const dmac = dwc_dev->dmac_regs_base + (DWC_DMAC_SIZE * didx);
	uint32_t const status = (uint32_t)(chn_info_ptr->error_status & INVALID_INT_STATUS_MASK);
	dmac->dmac_ch_en = (DISABLE_CH | ENABLE_CH_EN_WRITE) << cidx;     //writing to disable
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (status != 0) {
		errno = EINTR;
		return (-1);
	}
	return (0);
}

/**
 * Init function.
 *
 * @param options Driver input options.
 *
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
			(void)diag_report_probe_sta((u16)ModuleId_Mdma2, MODULE_STATE_BEGIN);
			if ((dwc_dma_slog2_init() )!= 0) {
				save_errno = errno;
				n_users_in_process--;
				ret = -1;
				break;
			}
			if (dwc_dev != NULL) {
				save_errno = EEXIST;
				n_users_in_process--;
				ret = -1;
				break;
			}
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			dwc_dev = calloc(sizeof(dwc_dev_t), 1);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			if (dwc_dev == NULL) {
				dwc_dma_slogf(SLOG2_ERROR, "%s: calloc failed(%s)", __func__, strerror(errno));
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				save_errno = ENOMEM;
				n_users_in_process--;
				ret = -1;
				break;
			}
			// Map in all 2 DMA controllers
			//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			dwc_dev->dmac_regs_base = mmap(NULL, DWC_DMAC_SIZE * XDMA_DMAC_AP_NUM, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS, NOFD, (long int)DWC_DMA2_BASE);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			if (dwc_dev->dmac_regs_base == MAP_FAILED) {
				save_errno = errno;
				dwc_dma_slogf(SLOG2_ERROR, "%s: map DMAC register failed(%s)", __func__, strerror(errno));
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(dwc_dev);
				dwc_dev = NULL;
				n_users_in_process--;
				ret = -1;
				break;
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
		(void)diag_report_probe_sta((u16)ModuleId_Mdma2, MODULE_STATE_END);
		if (dwc_dev != NULL) {
			munmap(dwc_dev->dmac_regs_base, DWC_DMAC_SIZE * XDMA_DMAC_AP_NUM);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(dwc_dev);
			dwc_dev = NULL;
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
	const chn_info_t* const chn_info_ptr = handle;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const didx = chn_info_ptr->chn_number / DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const cidx = chn_info_ptr->chn_number % DW_DMAC_CHANNEL_NUMB;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	const dwc_dmac_t* const dmac = dwc_dev->dmac_regs_base + (DWC_DMAC_SIZE * didx);
	/* Read llp register for local access */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	unsigned const cur_blocks = (unsigned)(dmac->ch[cidx].status & TRANSFER_SIZE_MASK);
	const dma_lli_t* llp_ptr = chn_info_ptr->llp_buffer;
	uint64_t const llp_reg = dmac->ch[cidx].llp & ADDR_64_ALIGN;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	uint32_t const block_completed = (uint32_t)((llp_reg - (uint64_t)chn_info_ptr->llp_array_phy) / sizeof(dma_lli_t) - 1);
	uint32_t tr_blocks = 0;
	uint32_t total_blocks = 0;
	uint32_t i;
	for (i = 0; i < block_completed; i++) {
		tr_blocks += llp_ptr->block_size;
		llp_ptr++;
	}
	total_blocks = tr_blocks;
	tr_blocks += cur_blocks;
	for (i = block_completed; i < chn_info_ptr->llp_cnt; i++) {
		total_blocks += llp_ptr->block_size;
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int get_dmafuncs(dma_functions_t* funcs, int const tabsize)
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
