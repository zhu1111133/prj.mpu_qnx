/** 
 * @file: interlock.c
 * @
 * @NO{S08E01C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */


#include "interlock.h"
#include "acamera_frontend_config.h"
#include "acamera.h"
#include "isp_drv.h"
#include "acamera_faults_cfg_config.h"
#include "module_mcfe_hwif_buffer_access.h"
#include "isp_buffer.h"
#include "module_ctrl.h"

/**
 * @NO{S08E01C04U}
 * @ASIL{B}
 * @brief Interlock flip register
 *
 * @param[in] *p_hw_ctx
 * @param[in] slot_id
 * @param[in] *p_frameid
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS]
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t inter_lock_flip(isp_hw_ctx_t *p_hw_ctx, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint16_t available_data, ack_data;
	uint32_t hw_id = p_hw_ctx->hw_id;
	uint32_t buf0_status = ISP_BUFFER_STATUS_FILLED;
	uint32_t buf1_status = ISP_BUFFER_STATUS_FILLED;
	uint32_t buf0_idx, buf1_idx;

	int32_t iterations = 4; //200us
	uint8_t status;
	struct vio_node *vnode;
	struct vio_subdev *vdev;
	struct vio_frame *vframe;
	struct vio_framemgr *framemgr;
	uint64_t flags = 0;
	uint32_t ctx_id;
	uint32_t isp_pipe;
	int32_t ret;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is %pK ", hw_id, slot_id, p_isp_ctx);
		return HB_FAILURE;
	}
	p_isp_ctx->interlock_before_cnt++;

	osal_mutex_lock(&p_isp_ctx->interlock_mutex);
	if (slot_id < MODULE_MCFE_INPUT_PORT_MAX) {
		(void)isp_drv_get_local_sensor_raw_buffer_status(p_hw_ctx->hw_id, slot_id, &buf0_status,
								 &buf1_status, &buf0_idx, &buf1_idx);

		if ((ISP_BUFFER_STATUS_FILLED != buf0_status) && (ISP_BUFFER_STATUS_FILLED != buf1_status)) {
			LOG(LOG_ERR, "[hw%d][slot%d]buf0_status = %d, buf1_status = %d, buf0_idx = %d, buf1_idx = %d",
				    hw_id, slot_id, buf0_status, buf1_status, buf0_idx, buf1_idx);
			osal_mutex_unlock(&p_isp_ctx->interlock_mutex);
			return HB_FAILURE;
		}
	}

	available_data = acamera_frontend_mcfe_slot_cfg_available_read(phy_addr_isp(p_hw_ctx->hw_id));
	ack_data = acamera_frontend_mcfe_slot_cfg_available_ack_read(phy_addr_isp(p_hw_ctx->hw_id));

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]interlock flip available=%#x, ack=%#x, sched_stats=%#x",
			hw_id, slot_id, p_isp_ctx->flow_id, available_data, ack_data,
			ISP_SCHED_STATUS_MASK & system_isp_read_32(phy_addr_isp(p_hw_ctx->hw_id) + ISP_SCHED_STATUS_ADDR));

	if ((available_data & BIT(slot_id)) == (ack_data & BIT(slot_id))) {
		if (0u == (available_data & BIT(slot_id))) {
			available_data |= (uint16_t)(BIT(slot_id));
		} else {
			available_data &= (uint16_t)(~BIT(slot_id));
		}

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]trigger...new_available =%#x, ack =%#x, sched_stats = %#x", hw_id,
		    slot_id, p_isp_ctx->flow_id, available_data, ack_data,
		    ISP_SCHED_STATUS_MASK & system_isp_read_32(phy_addr_isp(p_hw_ctx->hw_id) + ISP_SCHED_STATUS_ADDR));

		#ifdef ISP_DEBUG
		osal_time_get_real(&p_isp_ctx->trigger_start_tv);
		#endif

		acamera_frontend_mcfe_slot_cfg_available_write(phy_addr_isp(p_hw_ctx->hw_id), available_data);
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d]available_data =%#x, ack_data =%#x ", hw_id, slot_id,
		    available_data, ack_data);
		osal_mutex_unlock(&p_isp_ctx->interlock_mutex);
		return MCFE_ERR_GENERAL;
	}

	if (slot_id >= MODULE_MCFE_INPUT_PORT_MAX) {
		osal_mutex_unlock(&p_isp_ctx->interlock_mutex);
		return MCFE_ERR_NONE;
	}

	while (iterations != 0) {
		status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), slot_id);
		if(status != 3u) {
			(void)isp_drv_get_local_sensor_raw_buffer_status(p_hw_ctx->hw_id, slot_id, &buf0_status,
								 &buf1_status, &buf0_idx, &buf1_idx);
			LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]%s status=%d buf0(%u) buf1(%u)",
					hw_id, slot_id, p_isp_ctx->flow_id, __func__, status, buf0_status, buf1_status);
			break;
		}
		osal_udelay(50);
		iterations--;
	}
	if (iterations == 0) {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]%s status=%d buf0(%d) buf1(%d)",
					hw_id, slot_id, p_isp_ctx->flow_id, __func__, status, buf0_status, buf1_status);
	}
	osal_mutex_unlock(&p_isp_ctx->interlock_mutex);

	isp_pipe = p_hw_ctx->hw_id * ISP_IP_SLOTS + slot_id;
	ret = isp_get_ctx_id(isp_pipe, &ctx_id);
	if (ret != HB_SUCCESS) {
		LOG(LOG_ERR, "[hw%d][slot%d]get ctx failed", hw_id, slot_id);
		return MCFE_ERR_GENERAL;
	}
	vnode = &p_hw_ctx->vnode[ctx_id];
	vdev = vnode->ich_subdev[0];
	framemgr = &vdev->framemgr;

	vio_e_barrier_irqs(framemgr, flags);
	vframe = peek_frame(framemgr, FS_REQUEST);
	if (vframe == NULL) {
		vio_x_barrier_irqr(framemgr, flags);
		LOG(LOG_ERR, "[hw%d][slot%d]peek ich frame failed", p_hw_ctx->hw_id, slot_id);
		return MCFE_ERR_GENERAL;
	}
	trans_frame(framemgr, vframe, FS_USED);
	vio_x_barrier_irqr(framemgr, flags);
	p_isp_ctx->interlock_after_cnt++;
	return MCFE_ERR_NONE;
}


/** 
 * @NO{S08E01C04I}
 * @ASIL{B}
 * @brief Interlock manual trigger action
 *
 * @param[in] *p_hw_ctx
 * @param[in] slot_id
 * @param[in] frameid
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t interlock_manual_trigger(isp_hw_ctx_t *p_hw_ctx, uint32_t slot_id)
{
	int32_t rc;
	uint8_t slot_status;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t hw_id = p_hw_ctx->hw_id;

	p_isp_ctx = isp_drv_get_ctx(p_hw_ctx->hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);
		return HB_FAILURE;
	}

	rc = inter_lock_flip(p_hw_ctx, slot_id);
	if (MCFE_ERR_NONE != rc) {
		return rc;
	}

	if (HB_TRUE == p_isp_ctx->is_remote) {
		slot_status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(p_hw_ctx->hw_id), slot_id);
		if (ISP_SLOT_STATUS_8 == slot_status) {
			acamera_frontend_mcfe_slot_mode_write(phy_addr_isp(p_hw_ctx->hw_id), slot_id, 6);
			LOG(LOG_WARNING, "[hw%d][slot%d]slot_id status cleaning...", hw_id, slot_id);
		}

		wmb();

		//msleep(1);
		acamera_frontend_mcfe_slot_mode_write(phy_addr_isp(p_hw_ctx->hw_id), slot_id, 4);
		wmb();
		slot_status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(p_hw_ctx->hw_id), slot_id);

		if (ISP_SLOT_STATUS_8 == slot_status) {
			LOG(LOG_ERR, "[hw%d][slot%d]slot_status error", hw_id, slot_id);
			return rc;
		}

		rc = module_mcfe_slot_trigger_manual(p_hw_ctx->hw_id, slot_id);
		if (MCFE_ERR_NONE != rc) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to trigger manual.", hw_id, slot_id);
			return rc;
		}
	}

	return MCFE_ERR_NONE;
}


/** 
 * @NO{S08E01C04I}
 * @ASIL{B}
 * @brief Interlock check manual sched status
 *
 * @param[in] hw_id
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t interlock_check_manual_sched(uint32_t hw_id)
{
	if (ISP_SCHED_ERROR_VALUE == acamera_frontend_mcfe_scheduler_status_read(phy_addr_isp(hw_id))) {
		uint16_t available, ack_value;

		LOG(LOG_WARNING, "[hw%d][%x]:%#x", hw_id, ISP_SCHED_STATUS_ADDR,
		    system_isp_read_32(phy_addr_isp(hw_id) + ISP_SCHED_STATUS_ADDR));

		LOG(LOG_WARNING, "[hw%d][%x]:%#x", hw_id, ACAMERA_FRONTEND_MCFE_SLOT_STATUS_REG_ADDR,
		    system_isp_read_32(phy_addr_isp(hw_id) + (uint32_t)ACAMERA_FRONTEND_MCFE_SLOT_STATUS_REG_ADDR));

		LOG(LOG_WARNING, "[hw%d][%x]:%#x", hw_id, ACAMERA_FRONTEND_MCFE_SLOT_STATUS_444_ADDR,
		    system_isp_read_32(phy_addr_isp(hw_id) + (uint32_t)ACAMERA_FRONTEND_MCFE_SLOT_STATUS_444_ADDR));

		LOG(LOG_WARNING, "[hw%d][%x]:%#x", hw_id, ACAMERA_FRONTEND_MCFE_SLOT_STATUS_448_ADDR,
		    system_isp_read_32(phy_addr_isp(hw_id) + (uint32_t)ACAMERA_FRONTEND_MCFE_SLOT_STATUS_448_ADDR));

		LOG(LOG_WARNING, "[hw%d][%x]:%#x", hw_id, ACAMERA_FRONTEND_MCFE_SLOT_STATUS_44c_ADDR,
		    system_isp_read_32(phy_addr_isp(hw_id) + (uint32_t)ACAMERA_FRONTEND_MCFE_SLOT_STATUS_44c_ADDR));

		available = acamera_frontend_mcfe_slot_cfg_available_read(phy_addr_isp(hw_id));
		ack_value = acamera_frontend_mcfe_slot_cfg_available_ack_read(phy_addr_isp(hw_id));
		LOG(LOG_WARNING, "[hw%d]available =%#x, ack_value =%#x", hw_id, available, ack_value);
	}

	return HB_SUCCESS;
}

