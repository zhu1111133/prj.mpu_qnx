/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/
#include "vio_node_api.h" //Temporary modification for mcu

#ifdef HOBOT_MCU_CAMSYS
#include "stdint.h"
#include "runtime_initialization_settings.h"
#endif

#include "system_types.h"
#include "system_control.h"
#include "acamera.h"
#include "acamera_control_config.h"
#include "acamera_frame_consumer.h"
#include "system_chardev.h"
#include "isp.h"
#include "isp_drv.h"
#include "acamera_cmd_queues_config.h"
#include "isp_supply_driver.h"
#include "isp_vpf_driver.h"
#include "isp_debug.h"

#include "init.h"

// The settings for each firmware context were pre-generated and
// saved in this header file. They are given as a reference and should be changed
// according to the customer needs.
extern acamera_settings settings[ISP_IP_MAX][FIRMWARE_CONTEXT_NUMBER];


#if ISP_HAS_STREAM_CONNECTION
#include "acamera_connection.h"
#endif
#include "system_interrupts.h"
#if FW_HAS_CONTROL_CHANNEL
#include "acamera_ctrl_channel.h"
#endif

#ifdef ISP_STL
#include "isp_stl_init.h"
#include "isp_stl_diag.h"
#endif

#define ISP_CONNECTION_PERIOD_MS 30

// The ISP pipeline can have several outputs such as Full Resolution, DownScaler1, DownScaler2, etc.
// It is possible to set the firmware up for returning metadata on each output frame from
// the specific channel. This callback must be set in acamera_settings structure and passed to the firmware in
// acamera_init api function.
// The pointer to the context can be used to differentiate contexts.

#if ISP_HAS_STREAM_CONNECTION
static int connection_thread(void *foo)
{
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)foo;

#ifdef __QNX__
	isp_fw_ctx_t *p_fw_ctx = isp_drv_get_fw_ctx();
	//delete after verified
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
#endif
	LOG(LOG_INFO, "[hw%d]Connection_thread start", p_hw_ctx->hw_id);
	acamera_connection_init(p_hw_ctx->hw_id);
#ifdef __linux__
	while ( !osal_thread_should_stop(&p_hw_ctx->isp_fw_process_thread) ) {
#elif defined(__QNX__)
	while ( !osal_thread_should_stop(&p_fw_ctx->isp_fw_connections_thread) ) {
#endif
		acamera_connection_process(p_hw_ctx->hw_id);
#if ISP_HAS_CONNECTION_BUFFER
		system_timer_usleep(ISP_CONNECTION_PERIOD_MS * 1000);
#endif
	}
	// tmp modify
#ifdef __linux__
	acamera_connection_destroy();
#endif
	// acamera_connection_destroy();
	LOG_PR_INFO("[hw%d]Connection_thread stop", p_hw_ctx->hw_id);
	return HB_SUCCESS;
}
#endif


static int isp_fw_process(void *data)
{
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)data;

	int32_t ret = HB_RET_SUCCESS;

	while ( !osal_thread_should_stop(&p_hw_ctx->isp_fw_process_thread) || ret ) {
		system_semaphore_wait(p_hw_ctx->isp_sync_semaphore, 1);

		ret = acamera_process_event(p_hw_ctx->hw_id);
	}
	LOG(LOG_INFO, "[hw%d]isp_fw_process stop", p_hw_ctx->hw_id);
	return HB_SUCCESS;
}

/* code review E1: internal logic function, no need error return */
static void isp_cdma_init(uint32_t hw_id)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "p_hw_ctx = %pK, is null!\n", p_hw_ctx);
		return;
	}

#if defined(ISP_HAS_MCFE_FSM)
	void *backup_viraddr = p_hw_ctx->isp_addr.cdma_base_vir;
	int i;

	// Initialize CDMA address.
	LOG(LOG_NOTICE, "[hw%d]Copying default register space to CDMA spaces...", p_hw_ctx->hw_id);
	if (p_hw_ctx->isp_addr.regs_base_phy == 0 || p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32 == 0) {
		LOG(LOG_CRIT, "[hw%d]Error,cdma phy address NULL address base. (ISP=%x, cdma phy = %llx,CDMA iova=%x)", p_hw_ctx->hw_id,
		    p_hw_ctx->isp_addr.regs_base_phy, p_hw_ctx->isp_addr.cdma_base_phy_u64, (uint32_t)p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32);
	}

	for (i = 0; i < (ACAMERA_CMD_QUEUES_SIZE / sizeof(uint32_t)); i++) {
		system_isp_write_32(phy_addr_isp(hw_id) + ACAMERA_CMD_QUEUES_BASE_ADDR + i * sizeof(uint32_t), 0);
	}

	system_memcpy_phy2vir(backup_viraddr, phy_addr_isp(hw_id), LEN_ADDR_ISP);

	// Copy from CDMA base address to CDMA slot addresses, and assign isp_base for contexts.
	for (i = 0; i < FIRMWARE_CONTEXT_NUMBER; i++) {
		settings[hw_id][i].isp_base_u64 = p_hw_ctx->isp_addr.cdma_base_phy_u64 + LEN_ADDR_ISP + i * (LEN_ADDR_ISP + LEN_ADDR_META);
		settings[hw_id][i].isp_base = p_hw_ctx->isp_addr.cdma_base_phy_iommu_u32 + LEN_ADDR_ISP + i * (LEN_ADDR_ISP + LEN_ADDR_META);
		settings[hw_id][i].virt_isp_base = p_hw_ctx->isp_addr.cdma_slot_start_vir + i * (LEN_ADDR_ISP + LEN_ADDR_META);
		settings[hw_id][i].ion_share_id = p_hw_ctx->isp_addr.cdma_buffer.vgroup_info.info[0].share_id[0];
		system_memcpy(settings[hw_id][i].virt_isp_base, backup_viraddr, LEN_ADDR_ISP);

		LOG_PR_INFO("[hw%d][slot%d]isp_base_u64=0x%llx, isp_base=%#x, virt=0x%pK, [ec90, ecc0]:%#x-%#x\n",
		    hw_id,
		    i,
		    settings[hw_id][i].isp_base_u64,
		    settings[hw_id][i].isp_base,
		    settings[hw_id][i].virt_isp_base,
		    system_isp_read_32(settings[hw_id][i].isp_base + 0XEC90),
		    system_isp_read_32(settings[hw_id][i].isp_base + 0XECC0));
	}
#endif
	// Otherwise, do nothing if MFCE fsm is not present
}

int32_t isp_fw_init_func(uint32_t hw_id)
{
	int result = 0;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	osal_thread_attr_t thread_attr;
	osal_threadfn_t *thread_fn = NULL;
	int ret = 0;

	LOG(LOG_NOTICE, "[hw%d]isp_fw_init start", hw_id);
	// The firmware supports multicontext.
	// It means that the customer can use the same firmware for controlling
	// several instances of different sensors/ISP. To initialize a context,
	// the structure acamera_settings must be filled properly.
	// The total number of initialized contexts must not exceed FIRMWARE_CONTEXT_NUMBER.
	// All contexts are enumerated from 0 till ctx_number - 1.

// V4L2 builds do not need internal frame consumer
#if !V4L2_INTERFACE_BUILD
	// Register frame consumer module. Sets up callback to the frame streamer to
	// get notification on a new raw or output frame ready to be fetched
	result = frame_consumer_initialize(hw_id);
#endif

	if (result == 0) {
		p_fw_ctx = isp_drv_get_fw_ctx();
		p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
		if ((p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) ||
				(p_fw_ctx == (isp_fw_ctx_t *)HB_NULL)) {
			LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK or p_fw_ctx = %pK is null!\n", hw_id, p_hw_ctx, p_fw_ctx);
			return HB_FAILURE;
		}

		// Needed to be able to access CDMA registers:
		bsp_init(hw_id);
		isp_cdma_init(hw_id);

		result = acamera_init(hw_id, settings[hw_id], FIRMWARE_SENSOR_NUMBER, p_hw_ctx->isp_sync_semaphore);
		if (result != HB_SUCCESS) {
			return result;
		}
		result = system_interrupts_half_button_thread_init(hw_id);
		if (result != HB_SUCCESS) {
			return result;
		}
		LOG(LOG_INFO, "[hw%d]Isp_fw_init::acamera_init() result %d", hw_id, result);
	}

	if (result == 0) {
		#ifndef HOBOT_MCU_CAMSYS
			#if ISP_HAS_STREAM_CONNECTION
			if (0 != osal_sema_down_timeout(&p_fw_ctx->fw_sem, SOFT_SEM_TIMER_OUT_MS)) {
				LOG(LOG_ERR, "[hw_id%d]get hw_sem is timeout!\n", hw_id);
				return HB_FAILURE;
			}

			if (osal_thread_id(&p_fw_ctx->isp_fw_connections_thread) == 0) {
				memset(&thread_attr, 0, sizeof(thread_attr));
				snprintf(thread_attr.name, sizeof(thread_attr.name), "isp_connection");
				ret = osal_thread_init(&p_fw_ctx->isp_fw_connections_thread, &thread_attr, connection_thread, p_hw_ctx);
				if (HB_SUCCESS != ret) {
					LOG(LOG_ERR, "[hw%d]Failed to init %s thread.", hw_id, thread_attr.name);
				} else {
					LOG(LOG_DEBUG, "[hw%d]%s thread init.", hw_id, thread_attr.name);
				}

				ret = osal_thread_start(&p_fw_ctx->isp_fw_connections_thread);
				if (HB_SUCCESS != ret) {
					LOG(LOG_ERR, "[hw%d]Failed to start %s thread.", hw_id, thread_attr.name);
				} else {
					LOG(LOG_DEBUG, "[hw%d]%s thread start.", hw_id, thread_attr.name);
				}
			}

			osal_sema_up(&p_fw_ctx->fw_sem);
			#endif

			memset(&thread_attr, 0, sizeof(thread_attr));
			thread_attr.priority = ISP_PROCESS_SCHED_PRIORITY;
			thread_attr.sched_policy = OSAL_SCHED_FIFO;

			(void)snprintf(thread_attr.name, sizeof(thread_attr.name), "isp_hw%d_process", hw_id);
			if (ISP_IP_MAX > hw_id ) {
				thread_fn = isp_fw_process;
			} else {
				LOG(LOG_ERR, "wrong hw id = %d\n", hw_id);
				thread_fn = NULL;
			}

			if ((osal_thread_id(&p_hw_ctx->isp_fw_process_thread) == 0) && (thread_fn != NULL)) {
				ret = osal_thread_init(&p_hw_ctx->isp_fw_process_thread, &thread_attr, thread_fn, p_hw_ctx);
				if (HB_SUCCESS != ret) {
					LOG(LOG_ERR, "[hw%d]Failed to init %s thread.", hw_id, thread_attr.name);
				} else {
					LOG(LOG_DEBUG, "[hw%d]%s thread init.", hw_id, thread_attr.name);
				}
				ret = osal_thread_start(&p_hw_ctx->isp_fw_process_thread);
				if (HB_SUCCESS != ret) {
					LOG(LOG_ERR, "[hw%d]Failed to start %s thread.", hw_id, thread_attr.name);
				} else {
					LOG(LOG_DEBUG, "[hw%d]%s thread start.", hw_id, thread_attr.name);
				}
			}
		#else
			#if ISP_HAS_STREAM_CONNECTION
			snprintf(p_fw_ctx->isp_fw_connections_thread.attr.name, sizeof(char) * MAX_THREAD_NAME_LEN,
				"isp_hw%d_connection", hw_id);
			ret = osal_thread_init(&p_fw_ctx->isp_fw_connections_thread,
				&p_fw_ctx->isp_fw_connections_thread.attr, connection_thread, (HB_VOID *)p_hw_ctx);

			if (HB_SUCCESS != ret) {
				LOG( LOG_ERR, "hw id = %d, Failed to start isp_connection thread.", hw_id);
			}
			osal_thread_start(&p_fw_ctx->isp_fw_connections_thread);
			#endif

			snprintf(p_hw_ctx->isp_fw_process_thread.attr.name, sizeof(char) * MAX_THREAD_NAME_LEN,
				"isp_hw%d_process%d", hw_id);
			ret = osal_thread_init(&p_hw_ctx->isp_fw_process_thread,
				&p_hw_ctx->isp_fw_process_thread.attr, isp_fw_process, (HB_VOID *)p_hw_ctx);
			if (HB_SUCCESS != ret) {
				LOG( LOG_ERR, "hw id = %d, Failed to start isp_fw_process thread.", hw_id);
			}
			osal_thread_start(&p_hw_ctx->isp_fw_process_thread);
		#endif
	}

	LOG(LOG_INFO, "[hw%d]isp_fw_init_thread exit", hw_id);
	return result;
}

int32_t isp_fw_deinit_func(uint32_t hw_id)
{
	LOG(LOG_NOTICE, "[hw%d]isp_fw_deinit_func start", hw_id);
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;

	p_fw_ctx = isp_drv_get_fw_ctx();
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) ||
			(p_fw_ctx == (isp_fw_ctx_t *)HB_NULL)) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK or p_fw_ctx = %pK is null!\n", hw_id, p_hw_ctx, p_fw_ctx);
		return HB_FAILURE;
	}

#if ISP_HAS_STREAM_CONNECTION
	if (0 != osal_sema_down_timeout(&p_fw_ctx->fw_sem, SOFT_SEM_TIMER_OUT_MS)) {
		LOG(LOG_ERR, "[hw_id%d]get hw_sem is timeout!\n", hw_id);
		return HB_FAILURE;
	}
	if (osal_thread_id(&p_fw_ctx->isp_fw_connections_thread) > 0) {
		// blocks until isp_fw_connections_thread terminates
		osal_thread_destory(&p_fw_ctx->isp_fw_connections_thread );
#ifdef __QNX__
		// tmp modify
		acamera_connection_destroy();
#endif
	}
	memset(&p_fw_ctx->isp_fw_connections_thread, 0, sizeof(osal_thread_t));
	osal_sema_up(&p_fw_ctx->fw_sem);
#endif

	if (osal_thread_id(&p_hw_ctx->isp_fw_process_thread) > 0) {
		// blocks until isp_fw_process_thread terminates
		osal_thread_destory( &p_hw_ctx->isp_fw_process_thread );
	}
	memset(&p_hw_ctx->isp_fw_process_thread, 0, sizeof(osal_thread_t));
	bsp_interrupts_destroy(hw_id);

	// This api function will free all resources allocated by the firmware.
	acamera_deinit(hw_id);

// V4L2 device and instance deinitialization
#if V4L2_INTERFACE_BUILD
	// Destroy V4L2 instances and unregister device
	isp_v4l2_destroy_instance();
	v4l2_device_unregister(&v4l2_dev);
#else
	frame_consumer_deinitialize(hw_id);
#endif

	bsp_destroy(hw_id);

	LOG(LOG_NOTICE, "[hw%d]isp_fw_deinit_func end", hw_id);
	return 0;
}

struct isp_interface_ops isp_cops = {
	.ipi_lost_fe_state = isp_ipi_lost_fe_state,
	.cim_trans_raw_frameid = isp_cim_trans_raw_frameid,
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	.isp_switch_crossbar = isp_switch_crossbar,
#endif
};

DECLARE_VIO_CALLBACK_OPS(isp_interface, 0, &isp_cops);

static DEVICE_ATTR(isp_hblank, 0664, isp_show_blanking, isp_set_blanking);
static DEVICE_ATTR(v3a, S_IRUGO | S_IWUSR, isp_v3a_show, isp_v3a_store);

static DEVICE_ATTR(isp_cim_crc, 0664, NULL, isp_set_cim_crc);

VPF_LOADING_SHOW_MACRO(isp, isp_hw_ctx_t, loading);
VPF_LOADING_STORE_MACRO(isp, isp_hw_ctx_t, loading);
static DEVICE_ATTR(loading, 0660, isp_loading_show, isp_loading_store);/*PRQA S 4501,0636*/


static struct attribute *debug_attributes[] = {
	&dev_attr_v3a.attr,
	&dev_attr_isp_hblank.attr,
	&dev_attr_isp_cim_crc.attr,
	&dev_attr_loading.attr,
	NULL,
};

static struct attribute_group isp_attr_group = {
	.attrs	= debug_attributes,
};

int32_t isp_platform_probe(struct platform_device *pdev)
{
	int32_t rc = 0;
	uint32_t idx;
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	struct resource *mem_res;
	struct device_node *dnode;
	uint32_t hw_id = 0;
	struct vbuf_group_info *vgroup_info;
	uint32_t i;

	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "p_fw_ctx is = %pK null!\n", p_fw_ctx);

		return HB_FAILURE;
	}

#ifdef __linux
#ifdef CONFIG_OF
	dnode = pdev->dev.of_node;
	rc = of_property_read_u32(dnode, "id", &hw_id);
	if (rc < 0) {
		LOG(LOG_ERR, "id read is fail(%d)", rc);
		return rc;
	}
#endif
#elif defined(__QNX__)
	dnode = pdev->dev.of_node;
	rc = of_property_read_u32(dnode, "id", &hw_id);
	if (rc < 0) {
		LOG(LOG_ERR, "id read is fail(%d)", rc);
		return rc;
	}
#endif

#ifdef __linux__
	hw_id = vio_get_alias_id(hw_id);
#endif
	(HB_VOID) system_memset((HB_VOID *)&p_fw_ctx->hw_ctx[hw_id], 0x00, sizeof(isp_hw_ctx_t));

	osal_atomic_set(&p_fw_ctx->hw_ctx[hw_id].isp_open_cnt, 0);
	for (i = 0u; i < ISP_SOC_SLOTS_MAX; i++) {
		p_fw_ctx->attach.logic_attach[i].hw_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.logic_attach[i].slot_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.logic_attach[i].ctx_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.logic_attach[i].flow_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.logic_attach[i].isp_pipe = ISP_INVAILD_VALUE;

		p_fw_ctx->attach.pipe_attach[i].hw_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].slot_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].ctx_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].flow_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.pipe_attach[i].isp_pipe = ISP_INVAILD_VALUE;
	}

	for (i = 0u; i < ISP_IP_SLOTS; i++) {
		p_fw_ctx->attach.ctx_attach[hw_id][i].hw_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].slot_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].ctx_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].flow_id = ISP_INVAILD_VALUE;
		p_fw_ctx->attach.ctx_attach[hw_id][i].isp_pipe = ISP_INVAILD_VALUE;
	}

	rc = snprintf(p_fw_ctx->hw_ctx[hw_id].isp_hw_name, ISP_NAME_LEN, ISP_NAME_FORMAT, hw_id);
	if (rc > ISP_NAME_LEN) {
		LOG(LOG_ERR, "[hw%d]Error: snprintf is failed, ret: %d.", hw_id, rc);
		return HB_FAILURE;
	}

	// Initialize MEMs
	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		LOG(LOG_ERR, "[hw%d]Failed to get io memory region(%pK)", hw_id, mem_res);
		return -EBUSY;
	}

	#ifdef ISP_STL
	#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
	p_fw_ctx->hw_ctx[hw_id].isp_addr.phy_addr_ipe = mem_res->start - CPE_TOP_OFFSET;
	#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	p_fw_ctx->hw_ctx[hw_id].isp_addr.phy_addr_ipe = mem_res->start + CPE_WARP_OFFSET;
	p_fw_ctx->hw_ctx[hw_id].isp_addr.phy_addr_top = mem_res->start - CPE_TOP_OFFSET;
	#endif
	#endif
	p_fw_ctx->hw_ctx[hw_id].isp_addr.regs_base_phy = mem_res->start;
	p_fw_ctx->hw_ctx[hw_id].isp_addr.regs_end = mem_res->end;

	p_fw_ctx->hw_ctx[hw_id].isp_addr.reg_base_vir = osal_iomap(mem_res->start,
								     resource_size(mem_res));
	if (IS_ERR_OR_NULL(p_fw_ctx->hw_ctx[hw_id].isp_addr.reg_base_vir)) {
		LOG(LOG_ERR, "[hw%d]Failed to remap io region, reg_base_vir = %pK is err",
		    hw_id, p_fw_ctx->hw_ctx[hw_id].isp_addr.reg_base_vir);
		return -ENOMEM;
	}
	p_fw_ctx->hw_ctx[hw_id].pdev = pdev;
	p_fw_ctx->hw_ctx[hw_id].hw_id = hw_id;

	// Initialize IRQs
	for (i = 0; i < MAX_ISP_IRQ_CNT; i++) {
		p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i] = platform_get_irq(pdev, i);
		if (p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i] < 0) {
			LOG(LOG_ERR, "[hw%d]Failed to get irq_num[%d]:%d",
			    hw_id, i, p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i]);
			return -EBUSY;
		}

		LOG(LOG_WARNING, "[hw%d]irq_num[%d]:%d", hw_id, i, p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i]);
	}

	p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_flags = (IRQF_TRIGGER_HIGH & IRQF_TRIGGER_MASK) | IRQF_NO_THREAD;
	p_fw_ctx->hw_ctx[hw_id].ctx_attach = p_fw_ctx->attach.ctx_attach[hw_id];

	system_semaphore_init(&p_fw_ctx->hw_ctx[hw_id].isp_sync_semaphore, 1);

#ifdef __linux__
	rc = system_interrupts_init(hw_id);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]system_interrupts_init fail, ret = %d \n", hw_id, rc);
		return rc;
	}
#endif
	p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer.ion_cached = 0;
	p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer.ion_mmap = 1;
	vgroup_info = &p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer.vgroup_info;
	vgroup_info->bit_map = 1;
	vgroup_info->is_alloc = 1;
	vgroup_info->vbuf_type_mask = ISP_CDMA_BUFFER_TYPE;
	vgroup_info->info[0].planeSize[0] = ISP_CDMA_BUFFER_SIZE;
	vgroup_info->info[0].buf_attr.planecount = 1;

	rc = vio_ion_alloc(&p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]vio_ion_alloc fail, ret = %d \n", hw_id, rc);
		return rc;
	}
	p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_base_vir = vgroup_info->info[0].addr[0];

	if (IS_ERR_OR_NULL(p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_base_vir)) {
		LOG(LOG_ERR, "[hw%d]vio_isp_ion_alloc fail, cdma_base_vir is %pK \n",
		    hw_id, p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_base_vir);
		return HB_FAILURE;
	}

	osal_sema_init(&p_fw_ctx->hw_ctx[hw_id].hw_sem, 1);
	osal_sema_init(&p_fw_ctx->hw_ctx[hw_id].hw_recovery, 1);
	if (hw_id == ISP_HW0)
		osal_sema_init(&p_fw_ctx->fw_sem, 1);

	LOG(LOG_NOTICE, "[hw%d]system_cma_alloc: cdma_base_vir = %pK, paddr = %llx", hw_id,
	    p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_base_vir, vgroup_info->info[0].paddr[0]);

	rc = vio_iommu_map(&p_fw_ctx->hw_ctx[hw_id].pdev->dev, &p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]ion_iommu_map_ion_phys fail, ret = %d \n", hw_id, rc);
		return rc;
	}

	p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_base_phy_u64 = vgroup_info->info[0].paddr[0];
	p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_base_phy_iommu_u32 = p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer.iommu_paddr[0][0]; // (uint32_t)map_addr;
	p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_slot_start_vir = p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_base_vir + LEN_ADDR_ISP;

	rc = isp_proc_init(hw_id);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]isp_proc_init failed, rc = %d\n", hw_id, rc);
		goto exit_free_buff;
	}

	rc = system_chardev_register();
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]isp_proc_init failed, rc = %d\n", hw_id, rc);
		goto exit_free_proc;
	}

	rc = vio_register_callback_ops(&cb_isp_interface, ISP_MODULE, COPS_0);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]vio_register_callback_ops failed, rc = %d\n", hw_id, rc);
		goto exit_free_system_chardev;
	}
	isp_module_init_ops();

	for (idx = 0; idx < FIRMWARE_SENSOR_NUMBER; idx++) {
		rc = sbuf_dev_init(hw_id, idx);
		if (rc < 0) {
			LOG(LOG_ERR, "[hw%d]create sbuf_dev_init failed (%d)\n", hw_id, rc);
			goto exit_free_callback;
		}
	}

#if FW_HAS_CONTROL_CHANNEL
	for (idx = 0; idx < FIRMWARE_SENSOR_NUMBER; idx++) {
		rc = ctrl_channel_init(hw_id, idx);
		if (rc < 0) {
			LOG(LOG_ERR, "[hw%d]create ctrl_channel_init failed (%d)\n", hw_id, rc);
			goto exit_free_sbuf;
		}
	}
#endif

	p_fw_ctx->isp_ko_version.major = 1;
	p_fw_ctx->isp_ko_version.minor = 2;
	p_fw_ctx->hw_ctx[hw_id].isp_blanking = ISP_HBLANK_DEFAULT;
	hobot_isp_device_node_init(hw_id);

#ifdef __QNX__
	vio_reset_control(ISP_MODULE, hw_id, "isp_rst");
	rc = system_interrupts_init(hw_id);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]system_interrupts_init fail, ret = %d \n", hw_id, rc);
		return rc;
	}
#endif

#ifdef __linux__
	rc = sysfs_create_group(&p_fw_ctx->hw_ctx[hw_id].vps_device[0].osdev.dev.kobj, &isp_attr_group);
#elif defined(__QNX__)
	rc = sysfs_create_group(&p_fw_ctx->hw_ctx[hw_id].pdev->dev.kobj, &isp_attr_group);
#endif
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]create device file failed, rc = %d\n", hw_id, rc);
		goto exit_free_sbuf;
	}

#ifdef ISP_STL
	osal_raw_spin_init(&p_fw_ctx->hw_ctx[hw_id].spinlock_inject);

	rc = aid_safety_config_init(hw_id);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]aid_safety_config_init fail, rc = %d\n", hw_id, rc);
		goto exit_free_control_channel;
	}

	rc = isp_stl_diagnose_register(hw_id);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]create isp_stl_diagnose_register failed (%d)\n", hw_id, rc);
		goto exit_aid_safety_config_deinit;
	}
#endif

	platform_set_drvdata(pdev, (void *)&p_fw_ctx->hw_ctx[hw_id]);
	LOG(LOG_NOTICE, "[hw%d]isp_platform_probe done: pdev = %pK\n", hw_id, pdev);
	return rc;

#ifdef ISP_STL
exit_aid_safety_config_deinit:
	aid_safety_config_deinit(hw_id);

exit_free_control_channel:
#if FW_HAS_CONTROL_CHANNEL
	for (idx = 0; idx < FIRMWARE_SENSOR_NUMBER; idx++) {
		ctrl_channel_deinit(hw_id, idx);
	}
#endif
#endif

exit_free_sbuf:
	for (idx = 0; idx < FIRMWARE_SENSOR_NUMBER; idx++) {
		sbuf_dev_deinit(hw_id, idx);
	}

exit_free_callback:
	vio_unregister_callback_ops(ISP_MODULE, COPS_0);

exit_free_system_chardev:
	system_chardev_unregister();

exit_free_proc:
	isp_proc_deinit(hw_id);

exit_free_buff:
#ifdef __linux__
	vio_iommu_unmap(&pdev->dev, &p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer);
#endif
	if (p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer.ion_alloced != 0u)
		vio_ion_free(&p_fw_ctx->hw_ctx[hw_id].isp_addr.cdma_buffer);

	return rc;
}

/**
 * @brief      Kernel module exit clean up
 */
int32_t fw_module_remove(struct platform_device *pdev)
{
	uint32_t idx;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	if (pdev == NULL) {
		LOG(LOG_ERR, "pdev = NULL\n");
		return -EFAULT;
	}

	p_hw_ctx = (isp_hw_ctx_t *)platform_get_drvdata(pdev);
	LOG_PR_INFO("[hw%d]Isp module remove", p_hw_ctx->hw_id);
#if defined(HOBOT_MCU_CAMSYS)
	p_hw_ctx = isp_drv_get_hw_ctx(pdev->id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null!\n", pdev->id, p_hw_ctx);
		return HB_FAILURE;
	}
#endif

#ifdef __linux__
	sysfs_remove_group(&p_hw_ctx->vps_device[0].osdev.dev.kobj, &isp_attr_group);
	vio_unregister_callback_ops(ISP_MODULE, COPS_0);
#endif
	isp_proc_deinit(p_hw_ctx->hw_id);

	system_semaphore_destroy(p_hw_ctx->isp_sync_semaphore);
	// deinit load calibration
	system_chardev_unregister();

	system_interrupts_deinit(p_hw_ctx->hw_id);
#if FW_HAS_CONTROL_CHANNEL
	for (idx = 0; idx < FIRMWARE_SENSOR_NUMBER; idx++) {
		ctrl_channel_deinit(p_hw_ctx->hw_id, idx);
	}
#endif
#ifdef __linux__
	vio_iommu_unmap(&pdev->dev, &p_hw_ctx->isp_addr.cdma_buffer);
#endif

	if (p_hw_ctx->isp_addr.cdma_buffer.ion_alloced != 0u)
		vio_ion_free(&p_hw_ctx->isp_addr.cdma_buffer);

	for (idx = 0; idx < FIRMWARE_SENSOR_NUMBER; idx++) {
		sbuf_dev_deinit(p_hw_ctx->hw_id, idx);
	}

	vio_unregister_device_node(&p_hw_ctx->vps_device[0]);
	vio_unregister_device_node(&p_hw_ctx->vps_device[1]);

#ifdef ISP_STL
	aid_safety_config_deinit(p_hw_ctx->hw_id);
	isp_stl_diagnose_unregister(p_hw_ctx->hw_id);
#endif
	isp_module_deinit_ops();
	p_hw_ctx->pdev = HB_NULL;

	return HB_SUCCESS;
}
