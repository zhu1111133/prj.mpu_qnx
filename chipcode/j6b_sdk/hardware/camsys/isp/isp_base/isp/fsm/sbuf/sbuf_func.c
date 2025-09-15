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

#include "sbuf_mgr.h"
#include "isp_drv.h"
#include "module_ctrl.h"
#include "isp_vpf_driver.h"
#include "isp_frameid.h"
#include "system_chardev.h"
#include "system_types.h"
#ifdef __QNX__
#include "qnx_cdev.h"
#endif

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_SBUF
#else
#define CUR_MOD_NAME LOG_MODULE_SBUF
#endif

#define IOC_WAKE_UP_CTRL _IO('T', 0)
#define IOC_CALIB_TOTAL_SIZE _IOWR('T', 1, uint32_t)
#define IOC_ISP_VERSION _IOWR('T', 2, struct vio_version_info)
#define IOC_ISP_COMBINE _IOWR('T', 3, isp_combine_t)
#define IOC_ISP_SYNC_AE_INFO _IOWR('T', 4, isp_combine_perfor_t)
#define IOC_ISP_SYNC_AWB_INFO _IOWR('T', 5, isp_combine_perfor_t)
#define IOC_ISP_SYNC_IRIDIX_INFO _IOWR('T', 6, isp_combine_perfor_t)
#define IOC_ISP_MAP_SHARED _IOWR('T', 7, uint64_t)

struct sbuf_context {
	struct sbuf_mgr sbuf_mgr;

	osal_mutex_t fops_lock;
	struct class *class;
	int dev_minor_id;
	char dev_name[SBUF_DEV_NAME_LEN];

#ifdef __linux__
	struct cdev ctrl_dev;
#elif defined(__QNX__)
	struct qnx_cdev ctrl_dev;
#endif
	dev_t devno;
	struct device *dev;
	int dev_opened;
	uint8_t dev_inited;

	uint32_t slot_id;
	uint32_t hw_id;
	uint8_t algo_stop;
	sbuf_fsm_t *p_fsm;

	osal_mutex_t idx_set_lock;
	struct sbuf_idx_set idx_set;
	osal_waitqueue_t idx_set_wait_queue;
};

static struct sbuf_context sbuf_contexts[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];
static int g_sbuf_channel_major;
static uint32_t g_sbuf_channel_num;
static struct class *g_sbuf_channel_class;

static uint32_t get_cur_calibration_total_size(sbuf_fsm_ptr_t p_fsm)
{
	uint32_t result = 0;
	uint32_t idx = 0;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	LOG(LOG_DEBUG, "[hw%d][slot%d]CALIBRATION_TOTAL_SIZE: %d.", hw_id, slot_id, CALIBRATION_TOTAL_SIZE);

	for (idx = 0; idx < CALIBRATION_TOTAL_SIZE; idx++) {
		result += calib_mgr_lut_size(ACAMERA_FSM2CM_PTR(p_fsm), idx);
		if (result == 0)
			LOG(LOG_ERR, "[hw%d][slot%d]Error: LUT %d has 0 size.", hw_id, slot_id, idx);
		result += sizeof(LookupTable);
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d]Total size for all IQ LUTs is %d bytes", hw_id, slot_id, result);
	return result;
}

static int sbuf_calibration_init(struct sbuf_context *p_ctx)
{
	int rc = 0;
	uint32_t cnt = 0;
	uint32_t cali_total_size = 0;

	if (!p_ctx) {
		LOG(LOG_ERR, "Error: sbuf contex pointer is NULL.");
		return -1;
	}

	LOG(LOG_NOTICE, "[hw%d][slot%d]sbuf_calibration_init. %pK %pK ", p_ctx->hw_id, p_ctx->slot_id, p_ctx, p_ctx->p_fsm);

	// Get total calibration size, including LUTs.
	cali_total_size = get_cur_calibration_total_size(p_ctx->p_fsm);

	if (cali_total_size > SBUF_MAX_CALIBRATION_DATA_SIZE) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Error: Not enough memory for calibration data, total_size: %d, max_size: %d.", p_ctx->hw_id, p_ctx->slot_id,
		    cali_total_size, SBUF_MAX_CALIBRATION_DATA_SIZE);
		return -1;
	}

	// We can update the sbuf-calibration if no sbuf item used by UF.
	while (sbuf_mgr_item_count_in_using(&p_ctx->sbuf_mgr) != 0) {
		LOG(LOG_DEBUG, "[hw%d][slot%d]Wait for UF to finish using.", p_ctx->hw_id, p_ctx->slot_id);
		// Sleep 3 ms.
		system_timer_usleep(1 * 1000);

		cnt++;

		if (cnt >= 5) {
			LOG(LOG_CRIT, "[hw%d][slot%d]Timeout waiting for calibration to be ready to update.", p_ctx->hw_id, p_ctx->slot_id);
			break;
		}
	}

	rc = update_cur_calibration_to_sbuf(p_ctx->p_fsm, &p_ctx->sbuf_mgr);

	p_ctx->p_fsm->is_paused = 0;

	return rc;
}

void sbuf_stop(sbuf_fsm_ptr_t p_fsm)
{
	uint32_t slot_id = ACAMERA_FSM2ICTX_PTR(p_fsm)->slot_id;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	struct sbuf_context *p_ctx = &(sbuf_contexts[hw_id][slot_id]);

	if (p_ctx->slot_id != slot_id) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Error: slot_id does not match, fsm p_ctx->slot_id: %d.", hw_id, slot_id, p_ctx->slot_id);
		return;
	}

	p_ctx->p_fsm->is_paused = 1;

	if (NULL != p_ctx->sbuf_mgr.sbuf_base) {
		p_ctx->sbuf_mgr.sbuf_base->kf_info.cali_info.is_fetched = 1;
	}
}

static int sbuf_ctx_init(struct sbuf_context *p_ctx)
{
	int rc;

	rc = sbuf_mgr_init(&p_ctx->sbuf_mgr, p_ctx->hw_id, p_ctx->slot_id);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Init failed, error: sbuf_mgr init failed, ret: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
	}

	return rc;
}

/**
 *   @brief     Send/release the ae buffer to user-app.
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Function will be called when this FSM received isphw_stats_ready_ae event from histogram_fsm.
 */
void sbuf_update_ae_idx(sbuf_fsm_t *p_fsm)
{
	int rc = 0;
	struct sbuf_item sbuf;
#if defined(ISP_HAS_IRIDIX8_MANUAL_FSM)
	struct sbuf_item sbuf_iridix;
#endif
	struct sbuf_context *p_ctx = NULL;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid slot_id, max is: %d", hw_id, slot_id, context_number - 1);
		return;
	}

	p_ctx = &(sbuf_contexts[hw_id][slot_id]);

	if (!p_ctx->dev_opened) {
		LOG(LOG_DEBUG, "[hw%d][slot%d]Device is not opened, skip.", hw_id, slot_id);
		return;
	}

	system_memset(&sbuf, 0, sizeof(sbuf));
	sbuf.buf_status = SBUF_STATUS_DATA_DONE;
	sbuf.buf_type = SBUF_TYPE_AE;

	if (sbuf_get_item(hw_id, slot_id, &sbuf)) {
		LOG(LOG_INFO, "[hw%d][slot%d]Failed to get sbuf for ae done buffer", hw_id, slot_id);
		return;
	}

#if defined(ISP_HAS_IRIDIX8_MANUAL_FSM)
	/* NOTE: Iridix */
	system_memset(&sbuf_iridix, 0, sizeof(sbuf_iridix));
	sbuf_iridix.buf_status = SBUF_STATUS_DATA_DONE;
	sbuf_iridix.buf_type = SBUF_TYPE_IRIDIX;

	if (sbuf_get_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf_iridix)) {
		LOG(LOG_INFO, "[hw%d][slot%d]Failed to get sbuf for Iridix done buffer.", hw_id, slot_id);

		// We need to return AE sbuf to sbuf_manager when error is happened.
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;
		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf);

		return;
	}
#endif

	rc = osal_mutex_lock_interruptible(&p_ctx->idx_set_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: access lock failed, rc: %d.", hw_id, slot_id, rc);
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;
		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf);
#if defined(ISP_HAS_IRIDIX8_MANUAL_FSM)
		sbuf_iridix.buf_status = SBUF_STATUS_DATA_EMPTY;
		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf_iridix);
#endif
		return;
	}

	sbuf_ae_t *p_sbuf_ae;
	p_sbuf_ae = (sbuf_ae_t *)sbuf.buf_base;
	p_ctx->idx_set.ae_idx = sbuf.buf_idx;
	p_ctx->idx_set.ae_idx_valid = 1;

#if defined(ISP_HAS_IRIDIX8_MANUAL_FSM)
	sbuf_iridix_t *p_sbuf_iridix;
	p_sbuf_iridix = (sbuf_iridix_t *)sbuf_iridix.buf_base;
	p_sbuf_iridix->timestamps = p_sbuf_ae->timestamps;
	p_sbuf_iridix->frameid = p_sbuf_ae->frameid;
	p_ctx->idx_set.iridix_idx = sbuf_iridix.buf_idx;
	p_ctx->idx_set.iridix_idx_valid = 1;
#endif

	osal_mutex_unlock(&p_ctx->idx_set_lock);

	osal_wake_up_interruptible(&p_ctx->idx_set_wait_queue);
}

void sbuf_update_awb_idx(sbuf_fsm_t *p_fsm)
{
	int rc = 0;
	struct sbuf_item sbuf;
	struct sbuf_context *p_ctx = NULL;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid slot_id, max is: %d", hw_id, slot_id, context_number - 1);
		return;
	}

	p_ctx = &(sbuf_contexts[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id][slot_id]);
	if (!p_ctx->dev_opened) {
		LOG(LOG_DEBUG, "[hw%d][slot%d]Device is not opened, skip.", hw_id, slot_id);
		return;
	}

	system_memset(&sbuf, 0, sizeof(sbuf));
	sbuf.buf_status = SBUF_STATUS_DATA_DONE;
	sbuf.buf_type = SBUF_TYPE_AWB;

	if (sbuf_get_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf)) {
		LOG(LOG_INFO, "[hw%d][slot%d]Failed to get sbuf for AWB done buffer.", hw_id, slot_id);
		return;
	}

	rc = osal_mutex_lock_interruptible(&p_ctx->idx_set_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: access lock failed, rc: %d.", hw_id, slot_id, rc);
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;
		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf);
		return;
	}

	p_ctx->idx_set.awb_idx = sbuf.buf_idx;
	p_ctx->idx_set.awb_idx_valid = 1;

	osal_mutex_unlock(&p_ctx->idx_set_lock);

	osal_wake_up_interruptible(&p_ctx->idx_set_wait_queue);
}

void sbuf_update_af_idx(sbuf_fsm_t *p_fsm)
{
	int rc = 0;
	struct sbuf_item sbuf;
	struct sbuf_context *p_ctx = NULL;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid slot_id, max is: %d", hw_id, slot_id, context_number - 1);
		return;
	}

	p_ctx = &(sbuf_contexts[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id][slot_id]);

	if (!p_ctx->dev_opened) {
		LOG(LOG_DEBUG, "[hw%d][slot%d]Device is not opened, skip.", hw_id, slot_id);
		return;
	}

	system_memset(&sbuf, 0, sizeof(sbuf));
	sbuf.buf_status = SBUF_STATUS_DATA_DONE;
	sbuf.buf_type = SBUF_TYPE_AF;

	if (sbuf_get_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf)) {
		LOG(LOG_INFO, "[hw%d][slot%d]Failed to get sbuf for af done buffer.", hw_id, slot_id);
		return;
	}

	rc = osal_mutex_lock_interruptible(&p_ctx->idx_set_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: access lock failed, rc: %d.", hw_id, slot_id, rc);
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;
		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf);
		return;
	}

	p_ctx->idx_set.af_idx = sbuf.buf_idx;
	p_ctx->idx_set.af_idx_valid = 1;

	osal_mutex_unlock(&p_ctx->idx_set_lock);

	osal_wake_up_interruptible(&p_ctx->idx_set_wait_queue);
}

/**
 *   @brief     Send/release the antifog buffer to user-app.
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Function will be called when this FSM received isphw_stats_ready_antifog event from histogram_fsm.
 */
void sbuf_update_antifog_idx( sbuf_fsm_t *p_fsm )
{
	int rc = 0;
	struct sbuf_item sbuf;
	struct sbuf_context *p_ctx = NULL;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID( p_fsm );
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	uint32_t context_number = FIRMWARE_CONTEXT_NUMBER;

	if ( slot_id >= context_number ) {
		LOG( LOG_CRIT, "Fatal error: Invalid FW context ID: %d, max is: %d", slot_id, context_number - 1 );
		return;
	}

	p_ctx = &(sbuf_contexts[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id][slot_id]);

	if ( !p_ctx->dev_opened ) {
		LOG( LOG_DEBUG, "Device is not opened, skip, ctx_id: %d.", slot_id );
		return;
	}

	system_memset( &sbuf, 0, sizeof( sbuf ) );
	sbuf.buf_status = SBUF_STATUS_DATA_DONE;
	sbuf.buf_type = SBUF_TYPE_ANTIFOG;

	if ( sbuf_get_item(hw_id, p_ctx->slot_id, &sbuf ) ) {
		LOG( LOG_INFO, "Failed to get sbuf for antifog done buffer, ctx_id: %d.", p_ctx->slot_id );
		return;
	}

	rc = osal_mutex_lock_interruptible( &p_ctx->idx_set_lock );
	if ( rc ) {
		LOG( LOG_ERR, "Error: access lock failed, rc: %d.", rc );
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;
		sbuf_set_item(hw_id, p_ctx->slot_id, &sbuf );

		return;
	}
	p_ctx->idx_set.antifog_idx = sbuf.buf_idx;
	p_ctx->idx_set.antifog_idx_valid = 1;

	osal_mutex_unlock( &p_ctx->idx_set_lock );

	osal_wake_up_interruptible( &p_ctx->idx_set_wait_queue );
}
void sbuf_update_gamma_idx(sbuf_fsm_t *p_fsm)
{
	int rc = 0;
	struct sbuf_item sbuf;
	struct sbuf_context *p_ctx = NULL;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid slot_id, max is: %d", hw_id, slot_id, context_number - 1);
		return;
	}

	p_ctx = &(sbuf_contexts[hw_id][slot_id]);

	if (!p_ctx->dev_opened) {
		LOG(LOG_DEBUG, "[hw%d][slot%d]Device is not opened, skip.", hw_id, slot_id);
		return;
	}

	system_memset(&sbuf, 0, sizeof(sbuf));
	sbuf.buf_status = SBUF_STATUS_DATA_DONE;
	sbuf.buf_type = SBUF_TYPE_GAMMA;

	if (sbuf_get_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf)) {
		LOG(LOG_INFO, "[hw%d][slot%d]Failed to get sbuf for gamma done buffer.", hw_id, slot_id);
		return;
	}

	rc = osal_mutex_lock_interruptible(&p_ctx->idx_set_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: access lock failed, rc: %d.", hw_id, slot_id, rc);
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;
		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &sbuf);
		return;
	}

	p_ctx->idx_set.gamma_idx = sbuf.buf_idx;
	p_ctx->idx_set.gamma_idx_valid = 1;

	osal_mutex_unlock(&p_ctx->idx_set_lock);

	osal_wake_up_interruptible(&p_ctx->idx_set_wait_queue);
}

static uint32_t sbuf_is_ready_to_send_data(struct sbuf_context *p_ctx)
{
	uint32_t rc = 1;

	if (NULL == p_ctx->sbuf_mgr.sbuf_base) {
		LOG(LOG_NOTICE, "[hw%d][slot%d]p_ctx->sbuf_mgr.sbuf_base = %pK\n", p_ctx->hw_id, p_ctx->slot_id, p_ctx->sbuf_mgr.sbuf_base);
		rc = 0;

		return rc;
	}

	// If UF didn't fetched calibration data yet, we need to wait before send stats data.
	if (!p_ctx->sbuf_mgr.sbuf_base->kf_info.cali_info.is_fetched) {
		rc = 0;
	}

	return rc;
}

static uint32_t sbuf_is_paused(struct sbuf_context *p_ctx)
{
	return p_ctx->p_fsm->is_paused;
}

static void sbuf_recycle_idx_set(struct sbuf_context *p_ctx, struct sbuf_idx_set *p_idx_set)
{
	struct sbuf_item item;

	if (p_idx_set->ae_idx_valid) {
		item.buf_idx = p_idx_set->ae_idx;
		item.buf_type = SBUF_TYPE_AE;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
	}

	if (p_idx_set->awb_idx_valid) {
		item.buf_idx = p_idx_set->awb_idx;
		item.buf_type = SBUF_TYPE_AWB;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
	}

	if (p_idx_set->af_idx_valid) {
		item.buf_idx = p_idx_set->af_idx;
		item.buf_type = SBUF_TYPE_AF;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
	}

	if ( p_idx_set->antifog_idx_valid ) {
		item.buf_idx = p_idx_set->antifog_idx;
		item.buf_type = SBUF_TYPE_ANTIFOG;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item );
	}
	if (p_idx_set->gamma_idx_valid) {
		item.buf_idx = p_idx_set->gamma_idx;
		item.buf_type = SBUF_TYPE_GAMMA;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
	}

	if (p_idx_set->iridix_idx_valid) {
		item.buf_idx = p_idx_set->iridix_idx;
		item.buf_type = SBUF_TYPE_IRIDIX;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
	}
}

static void sbuf_mgr_get_latest_idx_set(struct sbuf_context *p_ctx, struct sbuf_idx_set *p_idx_set)
{
	int rc;
	uint32_t wait = 0;

	// Set all items to invalid by default.
	system_memset(p_idx_set, 0, sizeof(*p_idx_set));

	rc = osal_mutex_lock_interruptible(&p_ctx->idx_set_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: access lock failed, rc: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
		return;
	}

	if (is_idx_set_has_valid_item(&p_ctx->idx_set)) {
		*p_idx_set = p_ctx->idx_set;

		// Reset the valid flag to prepare next read.
		system_memset(&p_ctx->idx_set, 0, sizeof(p_ctx->idx_set));
	} else {
		wait = 1;
	}

	osal_mutex_unlock(&p_ctx->idx_set_lock);

	if (wait) {
#ifdef __linux__
		long time_out_in_jiffies = 30; /* Jiffies is dependant on HW, in x86 Ubuntu, it's 4 ms, 30 is 120ms. */
#endif
#ifdef __QNX__
		long time_out_in_jiffies = 2;
#endif

		/* Wait for the event */
		LOG(LOG_DEBUG, "[hw%d][slot%d]Wait for data, timeout_in_jiffies: %ld, HZ: %d.", p_ctx->hw_id, p_ctx->slot_id, time_out_in_jiffies, HZ);
		rc = osal_wait_event_interruptible_timeout(p_ctx->idx_set_wait_queue, p_ctx->algo_stop || is_idx_set_has_valid_item(&p_ctx->idx_set), time_out_in_jiffies);
		LOG(LOG_DEBUG, "[hw%d][slot%d]After timeout, rc: %d, is_idx_set_has_valid_item: %d.", p_ctx->hw_id, p_ctx->slot_id,
		    rc, is_idx_set_has_valid_item(&p_ctx->idx_set));

		rc = osal_mutex_lock_interruptible(&p_ctx->idx_set_lock);
		if (rc) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error: 2nd access lock failed, rc: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
			return;
		}

		*p_idx_set = p_ctx->idx_set;

		// Reset to invalid flag to prepare for next read since we already send to user space.
		system_memset(&p_ctx->idx_set, 0, sizeof(p_ctx->idx_set));
		osal_mutex_unlock(&p_ctx->idx_set_lock);
	}
}

/**
 *   @brief     Process all data from user-app.
 *
 *   @param     p_fsm   Pointer to FSM private data
 *   @return
 *   @warning
 *   @details   Called from sbuf_fops_write. Sets the corresponding/dependent fsms and raise events.
 */
static void sbuf_mgr_apply_new_param(struct sbuf_context *p_ctx, struct sbuf_idx_set *p_idx_set)
{
	void *metadata = NULL;
	struct sbuf_item item;
	uint32_t flow_id = 0;
	uint32_t frame_id = 0;
	uint64_t timestamps = 0;
	int32_t ret = 0;
	int32_t ret0 = 0;
	int32_t ret1 = 0;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_ctx->p_fsm);

#if defined(ISP_HAS_AE_MANUAL_FSM)
	/* AE */
	if (p_idx_set->ae_idx_valid && (p_idx_set->ae_idx < SBUF_STATS_ARRAY_SIZE)) {
		sbuf_ae_t *p_sbuf_ae;
		algo_ae_param_t ae_p;

		p_sbuf_ae = (sbuf_ae_t *)&(p_ctx->sbuf_mgr.sbuf_base->ae_sbuf[p_idx_set->ae_idx]);
		/* Apply only when user-FW has new result. */
		if (p_sbuf_ae->changed_flag) {
			if (get_context_param(acamera_isp_ctx_ptr, SYSTEM_MANUAL_EXPOSURE_PARAM) == 0)
				ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
					->AE_fsm.new_exposure_log2 = p_sbuf_ae->ae_exposure;

			if (get_context_param(acamera_isp_ctx_ptr, SYSTEM_MANUAL_EXPOSURE_RATIO_PARAM) == 0)
				ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
					->AE_fsm.new_exposure_ratio = p_sbuf_ae->ae_exposure_ratio;

			memcpy(ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AE_fsm.ae_reserved, p_sbuf_ae->ae_reserved, sizeof(uint32_t) * 7);
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AE_fsm.m1 = p_sbuf_ae->m1;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AE_fsm.ae_ctrl_flag = p_sbuf_ae->ae_ctrl_flag;
			/* record ae param */
			ae_p.exposure_log2 = p_sbuf_ae->ae_exposure;
			ae_p.m1 = p_sbuf_ae->m1;
			isp_algo_ae_param_record_update(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &ae_p);

			/* Propagate parameter for new IQ total gain calculation */
			override_context_param(acamera_isp_ctx_ptr, STATUS_INFO_LDR_GAIN_LOG2_ID_PARAM, p_sbuf_ae->ldr_gain_log2);
			override_context_param(acamera_isp_ctx_ptr, STATUS_INFO_AE_HIST_MEAN_PARAM, p_sbuf_ae->ae_hist_mean);
			override_context_param( acamera_isp_ctx_ptr, STATUS_INFO_AE_HIST_MEDIAN_PARAM, p_sbuf_ae->ae_hist_median );
			override_context_param( acamera_isp_ctx_ptr, STATUS_INFO_AE_HYSTERESIS_WEIGHT_PARAM, p_sbuf_ae->ae_hysteresis_weight );
			p_sbuf_ae->changed_flag = 0;
		}

		if (get_metadata_2a_flag() != 0) {
			// set data to metadata
			ret0 = isp_get_stats_done_timestamps(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &timestamps, &frame_id);
			ret1 = isp_get_isp_flow_id(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &flow_id);
			if (ret1 == 0) {
				metadata = vio_get_metadata(flow_id, frame_id + 1);
				if ((metadata != NULL) && (ret0 == 0)) {
					ret = vio_fill_metadata(flow_id, metadata, (void*)(&p_sbuf_ae->ae_exposure), (uint32_t)sizeof(struct isp_item_ae_param_s),
							ISP_MODULE, ISP_ITEM_AE_PARAM_IDX);
					if (ret != 0) {
						LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] set framed %d ae metadatra info.\n",
								acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, flow_id, frame_id);
					}
				}
			}
		}

		/* Set this sbuf back to sbuf_mgr. */
		item.buf_idx = p_idx_set->ae_idx;
		item.buf_type = SBUF_TYPE_AE;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);

		fsm_raise_event(&(ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AE_fsm), event_id_split_ae_data_ready);
	}
#endif

#if defined(ISP_HAS_AWB_MANUAL_FSM)
	/* AWB */
	if (p_idx_set->awb_idx_valid && (p_idx_set->awb_idx < SBUF_STATS_ARRAY_SIZE)) {
		sbuf_awb_t *p_sbuf_awb;
		algo_awb_param_t awb_p;

		p_sbuf_awb = (sbuf_awb_t *)&(p_ctx->sbuf_mgr.sbuf_base->awb_sbuf[p_idx_set->awb_idx]);
		/* Apply only when user-FW has new result. */
		if (p_sbuf_awb->changed_flag) {
			// Context parameters are different between user and kernel
			if (get_context_param(acamera_isp_ctx_ptr, SYSTEM_MANUAL_AWB_PARAM) == 0) {
				set_context_param(acamera_isp_ctx_ptr, SYSTEM_AWB_RED_GAIN_PARAM, p_sbuf_awb->awb_red_gain);
				set_context_param(acamera_isp_ctx_ptr, SYSTEM_AWB_BLUE_GAIN_PARAM, p_sbuf_awb->awb_blue_gain);
			}
			set_context_param(acamera_isp_ctx_ptr, SYSTEM_AWB_CCT_PARAM, p_sbuf_awb->temperature_detected);

			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
				->AWB_fsm.light_source_candidate = p_sbuf_awb->light_source_candidate;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
				->AWB_fsm.p_high = p_sbuf_awb->p_high;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AWB_fsm.awb_ctrl_flag = p_sbuf_awb->awb_ctrl_flag;
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AWB_fsm.ir_ratio_out_id = p_sbuf_awb->ir_ratio_out_id;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AWB_fsm.ir_ratio_sw_flag = p_sbuf_awb->ir_ratio_sw_flag;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AWB_fsm.ir_ratio_ctrl = p_sbuf_awb->ir_ratio_ctrl;
#endif
			/* record awb param */
			awb_p.rg_coef = p_sbuf_awb->awb_red_gain;
			awb_p.bg_coef = p_sbuf_awb->awb_blue_gain;
			awb_p.temperature = p_sbuf_awb->temperature_detected;
			isp_algo_awb_param_record_update(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &awb_p);
			LOG(LOG_DEBUG, "[hw%d][slot%d]new AWB param: awb_red_gain: %u, awb_blue_gain: %u, temperature: %d, light_source: %u, p_high: %u",
			    p_ctx->hw_id, p_ctx->slot_id,
			    p_sbuf_awb->awb_red_gain,
			    p_sbuf_awb->awb_blue_gain,
			    p_sbuf_awb->temperature_detected,
			    p_sbuf_awb->light_source_candidate,
			    p_sbuf_awb->p_high);
			p_sbuf_awb->changed_flag = 0;
		}

		if (get_metadata_2a_flag() != 0) {
			// set data to metadata
			ret0 = isp_get_stats_done_timestamps(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &timestamps, &frame_id);
			ret1 = isp_get_isp_flow_id(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &flow_id);
			if (ret1 == 0) {
				metadata = vio_get_metadata(flow_id, frame_id + 1);
				if ((metadata != NULL) && (ret0 == 0)) {
					ret = vio_fill_metadata(flow_id, metadata, (void*)(&p_sbuf_awb->awb_red_gain), (uint32_t)sizeof(struct isp_item_awb_param_s),
							ISP_MODULE, ISP_ITEM_AWB_PARAM_IDX);
					if (ret != 0) {
						LOG(LOG_ERR, "[hw%d][slot%d][S%d] set frame_id %d awb metadatra info.\n",
								acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, flow_id, frame_id);
					}
				}
			}
		}

		/* Set this sbuf back to sbuf_mgr. */
		item.buf_idx = p_idx_set->awb_idx;
		item.buf_type = SBUF_TYPE_AWB;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
		//fsm_raise_event( &(ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->AE_fsm), event_id_split_awb_data_ready );
	}
#endif

#if defined( ISP_HAS_IRIDIX8_MANUAL_FSM ) || defined( ISP_HAS_GAMMA_MANUAL_FSM )
	/* Antifog */
	if ( p_idx_set->antifog_idx_valid && ( p_idx_set->antifog_idx < SBUF_STATS_ARRAY_SIZE ) ) {
		/* Set this sbuf back to sbuf_mgr. */
		item.buf_idx = p_idx_set->antifog_idx;
		item.buf_type = SBUF_TYPE_ANTIFOG;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item );
	}
#endif
#if defined(ISP_HAS_GAMMA_MANUAL_FSM)
	/* Gamma */
	if (p_idx_set->gamma_idx_valid && (p_idx_set->gamma_idx < SBUF_STATS_ARRAY_SIZE)) {
		sbuf_gamma_t *p_sbuf_gamma;
		algo_gamma_param_t gamma_p;

		p_sbuf_gamma = (sbuf_gamma_t *)&(p_ctx->sbuf_mgr.sbuf_base->gamma_sbuf[p_idx_set->gamma_idx]);
		/* Apply only when user-FW has new result. */
		if (p_sbuf_gamma->changed_flag) {
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
				->gamma_manual_fsm.gamma_gain = p_sbuf_gamma->gamma_gain;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
				->gamma_manual_fsm.gamma_offset = p_sbuf_gamma->gamma_offset;
			fsm_raise_event(&(ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->gamma_manual_fsm), event_id_gamma_output_ready);
			/* record awb param */
			gamma_p.gain = p_sbuf_gamma->gamma_gain;
			gamma_p.offset = p_sbuf_gamma->gamma_offset;
			isp_algo_gamma_param_record_update(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &gamma_p);

			p_sbuf_gamma->changed_flag = 0;
			LOG(LOG_DEBUG, "[hw%d][slot%d]new gamma param: gamma_gain: %u, gamma_offset: %u.", p_ctx->hw_id, p_ctx->slot_id,
			    p_sbuf_gamma->gamma_gain, p_sbuf_gamma->gamma_offset);
		}

		if (get_metadata_2a_flag() != 0) {
			// set data to metadata
			ret0 = isp_get_stats_done_timestamps(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &timestamps, &frame_id);
			ret1 = isp_get_isp_flow_id(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &flow_id);
			metadata = vio_get_metadata(flow_id, frame_id + 1);
			if (ret1 == 0) {
				if ((metadata != NULL) && (ret0 == 0)) {
					ret = vio_fill_metadata(flow_id, metadata, (void*)(&p_sbuf_gamma->gamma_gain), (uint32_t)sizeof(struct isp_item_gamma_param_s),
							ISP_MODULE, ISP_ITEM_GAMMA_PARAM_IDX);
					if (ret != 0) {
						LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] set frame_id %d gamma metadatra info.\n",
								acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, flow_id, frame_id);
					}
				}
			}
		}

		/* Set this sbuf back to sbuf_mgr. */
		item.buf_idx = p_idx_set->gamma_idx;
		item.buf_type = SBUF_TYPE_GAMMA;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
	}
#endif

#if defined(ISP_HAS_IRIDIX8_MANUAL_FSM)
	/* Iridix */
	if (p_idx_set->iridix_idx_valid && (p_idx_set->iridix_idx < SBUF_STATS_ARRAY_SIZE)) {
		sbuf_iridix_t *p_sbuf_iridix;
		algo_iridix_param_t iridix_p;

		p_sbuf_iridix = (sbuf_iridix_t *)&(p_ctx->sbuf_mgr.sbuf_base->iridix_sbuf[p_idx_set->iridix_idx]);
		/* Apply only when user-FW has new result. */
		if (p_sbuf_iridix->changed_flag) {
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
				->iridix_fsm.strength_target = p_sbuf_iridix->strength_target;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
				->iridix_fsm.dark_enh = p_sbuf_iridix->dark_enh;
			set_context_param(acamera_isp_ctx_ptr, SYSTEM_IRIDIX_DIGITAL_GAIN_PARAM, p_sbuf_iridix->digital_gain);
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)
				->iridix_fsm.iridix_contrast = p_sbuf_iridix->contrast;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->iridix_fsm.bright_pr = p_sbuf_iridix->bright_pr;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->iridix_fsm.svariance = p_sbuf_iridix->svariance;
			ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->iridix_fsm.iridix_ctrl_flag = p_sbuf_iridix->iridix_ctrl_flag;
			memcpy(ACAMERA_FSM2FSMGR_PTR(p_ctx->p_fsm)->iridix_fsm.iridix_reserved, p_sbuf_iridix->iridix_reserved, sizeof(uint32_t) * 6);
			/* record awb param */
			iridix_p.strength = p_sbuf_iridix->strength_target;
			iridix_p.dark_enh = p_sbuf_iridix->dark_enh;
			iridix_p.iridix_dg = p_sbuf_iridix->digital_gain;
			iridix_p.contrast = p_sbuf_iridix->contrast;
			isp_algo_iridix_param_record_update(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &iridix_p);

			override_context_param(acamera_isp_ctx_ptr, STATUS_INFO_IRIDIX_CONTRAST_PARAM, p_sbuf_iridix->contrast);
			ACAMERA_FSM2FSMGR_PTR( p_ctx->p_fsm )
				->iridix_fsm.strength_oscillation_compensation = p_sbuf_iridix->strength_oscillation_compensation;
		}
		p_sbuf_iridix->changed_flag = 0;

		if (get_metadata_2a_flag() != 0) {
			// set data to metadata
			ret0 = isp_get_stats_done_timestamps(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &timestamps, &frame_id);
			ret1 = isp_get_isp_flow_id(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, &flow_id);
			metadata = vio_get_metadata(flow_id, frame_id + 1);
			if (ret1 == 0) {
				if ((metadata != NULL) && (ret0 == 0)) {
					struct isp_item_iridix_param_s iridix_param;
					iridix_param.strength_target = p_sbuf_iridix->strength_target;
					iridix_param.dark_enh = p_sbuf_iridix->dark_enh;
					iridix_param.digital_gain = p_sbuf_iridix->digital_gain;
					iridix_param.contrast = p_sbuf_iridix->contrast;
					iridix_param.strength_oscillation_compensation = p_sbuf_iridix->strength_oscillation_compensation;
					iridix_param.bright_pr = p_sbuf_iridix->bright_pr;
					iridix_param.svariance = p_sbuf_iridix->svariance;
					ret = vio_fill_metadata(flow_id, metadata, (void*)(&iridix_param), (uint32_t)sizeof(struct isp_item_iridix_param_s),
							ISP_MODULE, ISP_ITEM_IRIDIX_PARAM_IDX);
					if (ret != 0) {
						LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] set framed %d iridix metadatra info.\n",
								acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, flow_id, frame_id);
					}
				}
			}
		}

		/* Set this sbuf back to sbuf_mgr. */
		item.buf_idx = p_idx_set->iridix_idx;
		item.buf_type = SBUF_TYPE_IRIDIX;
		item.buf_status = SBUF_STATUS_DATA_EMPTY;

		sbuf_set_item(p_ctx->hw_id, p_ctx->slot_id, &item);
	}
#endif
}

void sbuf_update_kf_info(struct sbuf_context *p_ctx)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_ctx->p_fsm);
	struct sbuf_mgr *p_sbuf_mgr = &p_ctx->sbuf_mgr;

	if (NULL == p_ctx->sbuf_mgr.sbuf_base) {
		LOG(LOG_NOTICE, "[hw%d][slot%d]p_ctx->sbuf_mgr.sbuf_base = %pK\n", p_ctx->hw_id, p_ctx->slot_id, p_ctx->sbuf_mgr.sbuf_base);
		return;
	}
	// Update sensor_info
	acamera_cmd_sensor_info *sensor_info = &p_sbuf_mgr->sbuf_base->kf_info.sbuf_sensor_info.sensor_info;
	WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_SENSOR_INFO, CMD_DIRECTION_GET, NULL, (uint32_t *)sensor_info);

	// Update sbuf_cmos_info
	int32_t *max_exposure_log2 = &p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.max_exposure_log2;
	WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_CMOS_MAX_EXPOSURE_LOG2, CMD_DIRECTION_GET, NULL, (uint32_t *)max_exposure_log2);

	int32_t *again_log2 = &p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.again_log2;
	WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_CMOS_ANALOG_GAIN, CMD_DIRECTION_GET, NULL, (uint32_t *)again_log2);

	int32_t *dgain_log2 = &p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.dgain_log2;
	WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_CMOS_DIGITAL_GAIN, CMD_DIRECTION_GET, NULL, (uint32_t *)dgain_log2);

	int32_t *isp_dgain_log2 = &p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.isp_dgain_log2;
	WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_CMOS_ISP_DIGITAL_GAIN, CMD_DIRECTION_GET, NULL, (uint32_t *)isp_dgain_log2);
	
	int32_t *iridix_dgain_log2 = &p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.iridix_dgain_log2;
	WRAP_GENERAL_CMD(acamera_isp_ctx_ptr, CMD_ID_CMOS_IRIDIX_DIGITAL_GAIN, CMD_DIRECTION_GET, NULL, (uint32_t *)iridix_dgain_log2);

	LOG(LOG_DEBUG, "[hw%d][slot%d]set sbuf_cmos_info max_exposure_log2: %d, again_log2: %d, dgain_log2: %d, isp_dgain_log2: %d, iridix_dgain_log2: %d.",
	    p_ctx->hw_id, p_ctx->slot_id,
	    p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.max_exposure_log2,
	    p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.again_log2,
	    p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.dgain_log2,
	    p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.isp_dgain_log2,
	    p_sbuf_mgr->sbuf_base->kf_info.sbuf_cmos_info.iridix_dgain_log2);
}

void sbuf_update_kf_algo_param(struct sbuf_context *p_ctx)
{
	struct sbuf_mgr *p_sbuf_mgr = &p_ctx->sbuf_mgr;
	int32_t ret = 0;
	uint32_t hw_id = p_ctx->hw_id;
	uint32_t slot_id = p_ctx->slot_id;

	if (NULL == p_ctx->sbuf_mgr.sbuf_base) {
		LOG(LOG_NOTICE, "[hw%d][slot%d]p_ctx->sbuf_mgr.sbuf_base = %pK\n", hw_id, slot_id, p_ctx->sbuf_mgr.sbuf_base);
		return;
	}
	// update algo param
	algo_register_param_t *algo_param = &p_sbuf_mgr->sbuf_base->kf_info.algo_param;
	ret = isp_algo_param_acquire(hw_id, slot_id, algo_param);
	if (ret) {
		LOG(LOG_NOTICE, "[hw%d][slot%d]algo param is not enable!\n", hw_id, slot_id);
	}
}

static void sbuf_get_combine_info(struct sbuf_context *p_ctx, isp_combine_t *combine_info)
{
	uint32_t hw_id = p_ctx->hw_id;
	uint32_t slot_id = p_ctx->slot_id;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);

	combine_info->isp_channel_mode = acamera_isp_ctx_ptr->isp_combine.isp_channel_mode;
	combine_info->bind_channel.bind_hw_id = acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_hw_id;
	combine_info->bind_channel.bind_slot_id = acamera_isp_ctx_ptr->isp_combine.bind_channel.bind_slot_id;
}

static void sbuf_set_perfor_info(struct sbuf_context *p_ctx, uint32_t id, isp_combine_perfor_t *perfor_info)
{
	uint32_t hw_id = p_ctx->hw_id;
	uint32_t slot_id = p_ctx->slot_id;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);

	if (id == (uint32_t)ISP_COMBINE_PERFOR_AE) {
		system_memcpy((void *)&acamera_isp_ctx_ptr->ae_info, (void *)perfor_info ,sizeof(isp_combine_perfor_t));
	} else if (id == (uint32_t)ISP_COMBINE_PERFOR_AWB) {
		system_memcpy((void *)&acamera_isp_ctx_ptr->awb_info, (void *)perfor_info ,sizeof(isp_combine_perfor_t));
	} else if (id == (uint32_t)ISP_COMBINE_PERFOR_IRIDIX) {
		system_memcpy((void *)&acamera_isp_ctx_ptr->iridix_info, (void *)perfor_info ,sizeof(isp_combine_perfor_t));
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d]isp_combine perfor id is not right!\n", hw_id, slot_id);
	}
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief Get a sbuf item from sbuf_mgr to use
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] *item
 * @retval Return 0 when succeed, other values failed.
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int sbuf_get_item(uint32_t hw_id, uint32_t slot_id, struct sbuf_item *item)
{
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: Invalid param, slot_id, max is: %d.", hw_id, slot_id, context_number - 1);
		return -EINVAL;
	}

	return sbuf_bfmgr_get_item(&(sbuf_contexts[hw_id][slot_id].sbuf_mgr), item);
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief Set a sbuf item from sbuf_mgr to use
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] *item
 * @retval Return 0 when succeed, other values failed.
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int sbuf_set_item(uint32_t hw_id, uint32_t slot_id, struct sbuf_item *item)
{
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: Invalid param, slot_id, max is: %d.", hw_id, slot_id, context_number - 1);
		return -EINVAL;
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d] E", hw_id, slot_id);
	return sbuf_bfmgr_set_item(&(sbuf_contexts[hw_id][slot_id].sbuf_mgr), item);
}

#ifdef __QNX__
static int sbuf_mmap_share(struct sbuf_context *p_ctx , uint64_t *share_handle, int32_t pid)
{
	int rc = 0;
	struct sbuf_mgr *p_sbuf_mgr = &p_ctx->sbuf_mgr;

	if (!is_sbuf_inited(p_sbuf_mgr)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: sbuf is not initialized, can't map.", p_ctx->hw_id, p_ctx->slot_id);
		return -ENOMEM;
	}

	rc = shm_create_handle(p_sbuf_mgr->shm_fd, pid, O_RDWR, &p_sbuf_mgr->handle, 0);
	if (rc != 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: shm_create_handle error, share_fd %d, pid %d .", 
			p_ctx->hw_id, p_ctx->slot_id, p_sbuf_mgr->shm_fd, pid);
		return rc;
	}
	*share_handle = p_sbuf_mgr->handle;

	/* We initialize the kf_info values here so that it can be seen in user-FW. */
	sbuf_update_kf_info(p_ctx);
	sbuf_update_kf_algo_param(p_ctx);

	return rc;
	// LOG(LOG_INFO, "[hw%d][slot%d]mmap of %ld bytes OK.", p_ctx->hw_id, p_ctx->slot_id, user_buf_len);
}
#endif

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Open sbuf device node
 *
 * @param[in] *inode
 * @param[in] *f
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int sbuf_fops_open(struct inode *inode, struct file *f)
{
	int rc;
	uint32_t i, j;
	struct sbuf_context *p_ctx = NULL;
	int minor = iminor(inode);
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	LOG(LOG_INFO, "Client is opening..., minor: %d.", minor);

	for (j = 0; j < ISP_IP_MAX; j++) {
		for (i = 0; i < context_number; i++) {
			if (sbuf_contexts[j][i].dev_minor_id == minor) {
				p_ctx = &sbuf_contexts[j][i];
				break;
			}
		}
		if (i < FIRMWARE_SENSOR_NUMBER)
			break;
	}
	if (!p_ctx) {
		LOG(LOG_CRIT, "Fatal error, sbuf contexts is crashed, contents dump:");
		for (j = 0; j < ISP_IP_MAX; j++) {
			for (i = 0; i < context_number; i++) {
				p_ctx = &sbuf_contexts[j][i];
				LOG(LOG_CRIT, "%d): slot_id: %d, minor_id: %d, name: %s, p_fsm: %pK.",
				    i, p_ctx->slot_id, p_ctx->dev_minor_id, p_ctx->dev_name, p_ctx->p_fsm);
			}
		}
		return -ERESTARTSYS;
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d]name: '%s' is found for opening.", p_ctx->hw_id, p_ctx->slot_id, p_ctx->dev_name);

	rc = osal_mutex_lock_interruptible(&p_ctx->fops_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Access lock failed, rc: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
		return rc;
	}

	if (p_ctx->dev_opened) {
		// LOG(LOG_ERR, "[hw%d][slot%d]Open failed, already opened.", p_ctx->hw_id, p_ctx->slot_id);
		LOG_PR_INFO("[hw%d][slot%d]Open duplicate, already opened.", p_ctx->hw_id, p_ctx->slot_id);
		rc = -EBUSY;
	} else {
		sbuf_mgr_init_sbuf(&p_ctx->sbuf_mgr);
		system_memset(&p_ctx->idx_set, 0, sizeof(p_ctx->idx_set));

		p_ctx->dev_opened = 1;
		p_ctx->algo_stop = 0;
		rc = 0;
		LOG(LOG_DEBUG, "[hw%d][slot%d]Open succeed.", p_ctx->hw_id, p_ctx->slot_id);

		LOG(LOG_DEBUG, "[hw%d][slot%d]Bf set, private_data: %pK.", p_ctx->hw_id, p_ctx->slot_id, f->private_data);
		f->private_data = p_ctx;
		LOG(LOG_DEBUG, "[hw%d][slot%d]Af set, private_data: %pK.", p_ctx->hw_id, p_ctx->slot_id, f->private_data);
	}

	osal_mutex_unlock(&p_ctx->fops_lock);

	return rc;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Close sbuf device node
 *
 * @param[in] *inode
 * @param[in] *f
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int sbuf_fops_release(struct inode *inode, struct file *f)
{
	int rc = 0;
	struct sbuf_context *p_ctx = (struct sbuf_context *)f->private_data;

	LOG(LOG_INFO, "[hw%d][slot%d]p_ctx: %pK, name: %s, minor_id: %d.", p_ctx->hw_id, p_ctx->slot_id, p_ctx, p_ctx->dev_name, p_ctx->dev_minor_id);

	rc = osal_mutex_lock_interruptible(&p_ctx->fops_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: lock failed.", p_ctx->hw_id, p_ctx->slot_id);
		return rc;
	}
#ifdef __linux__
	if ((p_ctx->dev_opened) && (NULL != p_ctx->sbuf_mgr.sbuf_base)) {
		p_ctx->dev_opened = 0;
		f->private_data = NULL;
		p_ctx->sbuf_mgr.sbuf_base->kf_info.cali_info.is_fetched = 0; // user-app will need this to
		// read calibrations next time it runs
		sbuf_mgr_reset(&p_ctx->sbuf_mgr);
		LOG(LOG_DEBUG, "sbuf closed p_ctx: %pK, name: %s, slot_id: %d, minor_id: %d.",
				p_ctx, p_ctx->dev_name, p_ctx->slot_id, p_ctx->dev_minor_id);
	} else {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: wrong state dev_opened: %d.", p_ctx->hw_id, p_ctx->slot_id, p_ctx->dev_opened);
		rc = -EINVAL;
	}
#elif defined(__QNX__)
	if (p_ctx->dev_opened) {
		p_ctx->dev_opened = 0;
		f->private_data = NULL;
		/* note  terminated SIGSEGV need to resolve  mummap p_ctx->sbuf_mgr.sbuf_base */
		// p_ctx->sbuf_mgr.sbuf_base->kf_info.cali_info.is_fetched = 0; // user-app will need this to
		// read calibrations next time it runs
		if (NULL != p_ctx->sbuf_mgr.sbuf_base) {
			sbuf_mgr_reset(&p_ctx->sbuf_mgr);
		}
		LOG(LOG_DEBUG, "sbuf closed p_ctx: %pK, name: %s, slot_id: %d, minor_id: %d.",
				p_ctx, p_ctx->dev_name, p_ctx->slot_id, p_ctx->dev_minor_id);
	} else {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: wrong state dev_opened: %d.", p_ctx->hw_id, p_ctx->slot_id, p_ctx->dev_opened);
		if (p_ctx->dev_opened)
			p_ctx->dev_opened = 0;
		rc = -EINVAL;
	}
#endif

	osal_mutex_unlock(&p_ctx->fops_lock);

	return 0;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Write data to sbuf device node
 *
 * @param[in] *file
 * @param[in] *buf
 * @param[in] count
 * @param[in] *ppos
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t sbuf_fops_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	int rc = 0;
	struct sbuf_context *p_ctx = (struct sbuf_context *)file->private_data;
	struct sbuf_idx_set idx_set = { 0 };
	uint32_t len_to_copy = sizeof(struct sbuf_idx_set);

	LOG(LOG_DEBUG, "[hw%d][slot%d]p_ctx: %pK, name: %s, minor_id: %d.", p_ctx->hw_id, p_ctx->slot_id, p_ctx, p_ctx->dev_name, p_ctx->dev_minor_id);

	if (count != len_to_copy) {
		LOG(LOG_ERR, "[hw%d][slot%d]Write size mismatch, size: %u, expected: %d.", p_ctx->hw_id, p_ctx->slot_id, (uint32_t)count, len_to_copy);
		return -EINVAL;
	}

	rc = osal_copy_from_app(&idx_set, buf, len_to_copy);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]osal_copy_from_app failed, not copied: %d, expected: %u.", p_ctx->hw_id, p_ctx->slot_id, rc, len_to_copy);
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d]write idx_set: %u(%u)-%u(%u)-%u(%u)-%u(%u)-%u(%u).",
	    p_ctx->hw_id, p_ctx->slot_id,
	    idx_set.ae_idx_valid, idx_set.ae_idx,
	    idx_set.awb_idx_valid, idx_set.awb_idx,
	    idx_set.af_idx_valid, idx_set.af_idx,
	    idx_set.gamma_idx_valid, idx_set.gamma_idx,
	    idx_set.iridix_idx_valid, idx_set.iridix_idx);

	sbuf_mgr_apply_new_param(p_ctx, &idx_set);

	return rc ? rc : len_to_copy;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Read data from sbuf device node
 *
 * @param[in] *file
 * @param[in] *buf
 * @param[in] count
 * @param[in] *ppos
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t sbuf_fops_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
	int rc;
	struct sbuf_context *p_ctx = (struct sbuf_context *)file->private_data;
	struct sbuf_idx_set idx_set;
	uint32_t len_to_copy = sizeof(struct sbuf_idx_set);

	LOG(LOG_DEBUG, "[hw%d][slot%d]p_ctx: %pK, name: %s, minor_id: %d.", p_ctx->hw_id,
	    p_ctx->slot_id, p_ctx, p_ctx->dev_name, p_ctx->dev_minor_id);

	if (count != len_to_copy) {
		LOG(LOG_ERR, "[hw%d][slot%d]Read size mismatch, size: %u, expected: %d.", p_ctx->hw_id, p_ctx->slot_id, (uint32_t)count, len_to_copy);
		return -EINVAL;
	}

	if (sbuf_is_paused(p_ctx)) {
		return -ENODATA;
	}

	if (!sbuf_is_ready_to_send_data(p_ctx)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Not ready to send data.", p_ctx->hw_id, p_ctx->slot_id);
		return -ENODATA;
	}

	/* Get latest sbuf index set, it will wait if no data available. */
	sbuf_mgr_get_latest_idx_set(p_ctx, &idx_set);

	// 2nd Check because sbuf_mgr_get_latest_idx_set() will wait for data available.
	if (!sbuf_is_ready_to_send_data(p_ctx)) {
		// Recycle items to sbuf_mgr.
		sbuf_recycle_idx_set(p_ctx, &idx_set);

		LOG(LOG_ERR, "[hw%d][slot%d]Not ready to send data.", p_ctx->hw_id, p_ctx->slot_id);
		return -ENODATA;
	}

	rc = osal_copy_to_app(buf, &idx_set, len_to_copy);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]osal_copy_to_app failed, rc: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
	}

	LOG(LOG_DEBUG, "[hw%d][slot%d]read idx_set: %u(%u)-%u(%u)-%u(%u)-%u(%u)-%u(%u).",
	    p_ctx->hw_id, p_ctx->slot_id,
	    idx_set.ae_idx_valid, idx_set.ae_idx,
	    idx_set.awb_idx_valid, idx_set.awb_idx,
	    idx_set.af_idx_valid, idx_set.af_idx,
	    idx_set.gamma_idx_valid, idx_set.gamma_idx,
	    idx_set.iridix_idx_valid, idx_set.iridix_idx);

	/* Each time when user-FW read the data, we should keep kf_info updated. */
	sbuf_update_kf_info(p_ctx);

	return rc ? rc : len_to_copy;
}

static int sbuf_fops_mmap(struct file *file, struct vm_area_struct *vma)
{
	unsigned long user_buf_len = vma->vm_end - vma->vm_start;
	int rc;
	struct sbuf_context *p_ctx = (struct sbuf_context *)file->private_data;
	struct sbuf_mgr *p_sbuf_mgr = &p_ctx->sbuf_mgr;

	LOG(LOG_DEBUG, "[hw%d][slot%d]p_ctx: %pK, name: %s, minor_id: %d.", p_ctx->hw_id, p_ctx->slot_id, p_ctx, p_ctx->dev_name, p_ctx->dev_minor_id);

	LOG(LOG_INFO, "[hw%d][slot%d]User app want to get %ld bytes.", p_ctx->hw_id, p_ctx->slot_id, user_buf_len);

	/*
	* The user_buf_len will be page aligned even if struct fw_sbuf is not
	* page aligned. In this case, the size may be unmatched, but the
	* delta should not exceed 1 page.
	*/
	if ((user_buf_len != sizeof(struct fw_sbuf)) &&
	    (user_buf_len - sizeof(struct fw_sbuf) >= PAGE_SIZE)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Not matched buf size, User app size: %ld, kernel sbuf size: %zu.", p_ctx->hw_id, p_ctx->slot_id,
		    user_buf_len,
		    sizeof(struct fw_sbuf));
		return -EINVAL;
	}

	if (!is_sbuf_inited(p_sbuf_mgr)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: sbuf is not initialized, can't map.", p_ctx->hw_id, p_ctx->slot_id);
		return -ENOMEM;
	}
	/* Remap the kernel buffer into the user app address space. */
	rc = remap_vmalloc_range(vma, (void *)p_sbuf_mgr->buf_used, vma->vm_pgoff);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]remap of sbuf failed, return: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
		return rc;
	}

	/* We initialize the kf_info values here so that it can be seen in user-FW. */
	sbuf_update_kf_info(p_ctx);
	sbuf_update_kf_algo_param(p_ctx);

	LOG(LOG_INFO, "[hw%d][slot%d]mmap of %ld bytes OK.", p_ctx->hw_id, p_ctx->slot_id, user_buf_len);
	return 0;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Sbuf device node ioctl
 *
 * @param[in] *file
 * @param[in] cmd
 * @param[in] arg
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static long sbuf_fops_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	long ret = 0;
	uint64_t ret_u64;
	struct sbuf_context *p_ctx = (struct sbuf_context *)file->private_data;

	switch (cmd) {
	case IOC_WAKE_UP_CTRL: {
		p_ctx->algo_stop = 1;
		osal_wake_up_interruptible(&p_ctx->idx_set_wait_queue);
		LOG(LOG_DEBUG, "[hw%d][slot%d]algo stop, wake up sbuf-thread.\n", p_ctx->hw_id, p_ctx->slot_id);
	} break;
	case IOC_CALIB_TOTAL_SIZE: {
		if (!arg) {
			LOG(LOG_ERR, "[hw%d][slot%d] arg is null.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		uint32_t calib_total_size = CALIBRATION_TOTAL_SIZE;
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&calib_total_size, sizeof(uint32_t));
		if (ret_u64 != 0u) {
			LOG(LOG_ERR, "[hw%d][slot%d]copy data is failed.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
	} break;
	case IOC_ISP_VERSION: {
		if (!arg) {
			LOG(LOG_ERR, "[hw%d][slot%d] arg is null.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		struct vio_version_info isp_version = {0};
		ret = isp_get_version(&isp_version);
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&isp_version,
				      sizeof(struct vio_version_info));
		if (ret_u64 != 0u) {
			LOG(LOG_ERR, "[hw%d][slot%d]copy data is failed.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
	} break;
	case IOC_ISP_COMBINE:{
		if (!arg) {
			LOG(LOG_ERR, "[hw%d][slot%d] arg is null.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		isp_combine_t isp_combine_info = {0};
		sbuf_get_combine_info(p_ctx, &isp_combine_info);
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&isp_combine_info,
				      sizeof(isp_combine_t));
		if (ret_u64 != 0u) {
			LOG(LOG_ERR, "[hw%d][slot%d]copy data is failed.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
	} break;
	case IOC_ISP_SYNC_AE_INFO:{
		if (!arg) {
			LOG(LOG_ERR, "[hw%d][slot%d] arg is null.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		isp_combine_perfor_t isp_ae_perfor_info = {0};
		ret_u64 = osal_copy_from_app((void *)&isp_ae_perfor_info, (void __user *)arg, sizeof(isp_combine_perfor_t));
		if (ret_u64 != 0u) {
			LOG(LOG_ERR, "[hw%d][slot%d]copy data is failed.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		sbuf_set_perfor_info(p_ctx, (uint32_t)ISP_COMBINE_PERFOR_AE, &isp_ae_perfor_info);
	} break;
	case IOC_ISP_SYNC_AWB_INFO:{
		if (!arg) {
			LOG(LOG_ERR, "[hw%d][slot%d] arg is null.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		isp_combine_perfor_t isp_awb_perfor_info = {0};
		ret_u64 = osal_copy_from_app((void *)&isp_awb_perfor_info, (void __user *)arg, sizeof(isp_combine_perfor_t));
		if (ret_u64 != 0u) {
			LOG(LOG_ERR, "[hw%d][slot%d]copy data is failed.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		sbuf_set_perfor_info(p_ctx, (uint32_t)ISP_COMBINE_PERFOR_AWB, &isp_awb_perfor_info);

	} break;
	case IOC_ISP_SYNC_IRIDIX_INFO:{
		if (!arg) {
			LOG(LOG_ERR, "[hw%d][slot%d] arg is null.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		isp_combine_perfor_t isp_iridix_perfor_info = {0};
		ret_u64 = osal_copy_from_app((void *)&isp_iridix_perfor_info, (void __user *)arg, sizeof(isp_combine_perfor_t));
		if (ret_u64 != 0u) {
			LOG(LOG_ERR, "[hw%d][slot%d]copy data is failed.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		sbuf_set_perfor_info(p_ctx, (uint32_t)ISP_COMBINE_PERFOR_IRIDIX, &isp_iridix_perfor_info);

	} break;
#ifdef __QNX__
	case IOC_ISP_MAP_SHARED: {
		if (!arg) {
			LOG(LOG_ERR, "[hw%d][slot%d] arg is null.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
		uint64_t share_handle;
		ret = sbuf_mmap_share(p_ctx, &share_handle, file->peer_pid);
		if (ret != 0) {
			return -EFAULT;
		}
		ret_u64 = osal_copy_to_app((void __user *)arg, (void *)&share_handle,
				      sizeof(share_handle));
		if (ret_u64 != 0u) {
			LOG(LOG_ERR, "[hw%d][slot%d]copy data is failed.", p_ctx->hw_id, p_ctx->slot_id);
			return -EFAULT;
		}
	} break;
#endif
	default:
		ret = -EFAULT;
		LOG(LOG_ERR, "[hw%d][slot%d] cmd[%d] is err.", p_ctx->hw_id, p_ctx->slot_id, cmd);
		break;
	}

	return ret;
}

struct file_operations sbuf_mgr_fops = {
	.owner = THIS_MODULE,
	.open = sbuf_fops_open,
	.release = sbuf_fops_release,
	.read = sbuf_fops_read,
	.write = sbuf_fops_write,
	.llseek = noop_llseek,
	.mmap = sbuf_fops_mmap,
	.unlocked_ioctl = sbuf_fops_ioctl,
	.compat_ioctl = sbuf_fops_ioctl,
};

#ifdef HOBOT_MCU_CAMSYS
int sbuf_mcu_open(uint32_t hw_id, uint32_t slot_id)
{
        int rc;
        uint32_t i, j;
        struct sbuf_context *p_ctx = NULL;
        int minor = iminor(inode);
        uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

        if (slot_id >= (uint32_t)ISP_SOC_SLOTS_MAX || hw_id >= FIRMWARE_SENSOR_NUMBER) {
                LOG(LOG_ERR, "isp slot_id %d is invaild !\n", slot_id);
                return -HB_VIO_ISP_ILLEGAL_PARAM;
        }

        p_ctx = &sbuf_contexts[hw_id][slot_id];

	rc = osal_mutex_lock_interruptible(&p_ctx->fops_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Access lock failed, rc: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
		return rc;
	}

        if (p_ctx->dev_opened) {
                LOG(LOG_ERR, "[hw%d][slot%d]Open failed, already opened.", p_ctx->hw_id, p_ctx->slot_id);
                rc = -EBUSY;
        } else {
                sbuf_mgr_init_sbuf(&p_ctx->sbuf_mgr);
                system_memset(&p_ctx->idx_set, 0, sizeof(p_ctx->idx_set));

                p_ctx->dev_opened = 1;
                p_ctx->algo_stop = 0;
                rc = 0;
                LOG(LOG_DEBUG, "[hw%d][slot%d]Open succeed.", p_ctx->hw_id, p_ctx->slot_id);
        }

        osal_mutex_unlock(&p_ctx->fops_lock);

        return rc;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Close sbuf device node
 *
 * @param[in] *inode
 * @param[in] *f
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int sbuf_mcu_release(uint32_t hw_id, uint32_t slot_id)
{
        int rc = 0;
        struct sbuf_context *p_ctx = NULL;

        if (slot_id >= (uint32_t)ISP_SOC_SLOTS_MAX || hw_id >= FIRMWARE_SENSOR_NUMBER) {
                LOG(LOG_ERR, "isp slot_id %d is invaild !\n", slot_id);
                return -HB_VIO_ISP_ILLEGAL_PARAM;
        }

        p_ctx = &sbuf_contexts[hw_id][slot_id];

	rc = osal_mutex_lock_interruptible(&p_ctx->fops_lock);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: lock failed.", p_ctx->hw_id, p_ctx->slot_id);
		return rc;
	}

        if (p_ctx->dev_opened) {
                p_ctx->dev_opened = 0;
                p_ctx->sbuf_mgr.sbuf_base->kf_info.cali_info.is_fetched = 0; // user-app will need this to
                // read calibrations next time it runs
                sbuf_mgr_reset(&p_ctx->sbuf_mgr);
                LOG(LOG_DEBUG, "sbuf closed p_ctx: %pK, name: %s, slot_id: %d, minor_id: %d.",
                                p_ctx, p_ctx->dev_name, p_ctx->slot_id, p_ctx->dev_minor_id);
        } else {
                LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: wrong state dev_opened: %d.", p_ctx->hw_id, p_ctx->slot_id, p_ctx->dev_opened);
                rc = -EINVAL;
        }

        osal_mutex_unlock(&p_ctx->fops_lock);

        return 0;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Write data to sbuf device node
 *
 * @param[in] *file
 * @param[in] *buf
 * @param[in] count
 * @param[in] *ppos
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int sbuf_mcu_write(uint32_t hw_id, uint32_t slot_id, void *data, size_t count)
{
        int rc = 0;
        struct sbuf_context *p_ctx = NULL;
        struct sbuf_idx_set *idx_set = NULL;

        if (slot_id >= (uint32_t)ISP_SOC_SLOTS_MAX || hw_id >= FIRMWARE_SENSOR_NUMBER || (data == (HB_VOID *)HB_NULL)) {
                LOG(LOG_ERR, "isp slot_id %d is invaild !\n", slot_id);
                return -HB_VIO_ISP_ILLEGAL_PARAM;
        }

        p_ctx = &sbuf_contexts[hw_id][slot_id];
        idx_set = (struct sbuf_idx_set *)data;

        LOG(LOG_DEBUG, "[hw%d][slot%d]write idx_set: %u(%u)-%u(%u)-%u(%u)-%u(%u)-%u(%u).",
            p_ctx->hw_id, p_ctx->slot_id,
            idx_set.ae_idx_valid, idx_set.ae_idx,
            idx_set.awb_idx_valid, idx_set.awb_idx,
            idx_set.af_idx_valid, idx_set.af_idx,
            idx_set.gamma_idx_valid, idx_set.gamma_idx,
            idx_set.iridix_idx_valid, idx_set.iridix_idx);

        sbuf_mgr_apply_new_param(p_ctx, &idx_set);

        return rc;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Read data from sbuf device node
 *
 * @param[in] *file
 * @param[in] *buf
 * @param[in] count
 * @param[in] *ppos
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int sbuf_mcu_read(uint32_t hw_id, uint32_t slot_id, void *data, size_t count)
{
        int rc;
        struct sbuf_idx_set idx_set;
        struct sbuf_context *p_ctx = NULL;

        if (slot_id >= (uint32_t)ISP_SOC_SLOTS_MAX || hw_id >= FIRMWARE_SENSOR_NUMBER || (data == (HB_VOID *)HB_NULL)) {
                LOG(LOG_ERR, "isp slot_id %d is invaild !\n", slot_id);
                return -HB_VIO_ISP_ILLEGAL_PARAM;
        }

        p_ctx = &sbuf_contexts[hw_id][slot_id];
        idx_set = (struct sbuf_idx_set *)data;

        if (sbuf_is_paused(p_ctx)) {
                return -ENODATA;
        }

        if (!sbuf_is_ready_to_send_data(p_ctx)) {
                LOG(LOG_ERR, "[hw%d][slot%d]Not ready to send data.", p_ctx->hw_id, p_ctx->slot_id);
                return -ENODATA;
        }

        /* Get latest sbuf index set, it will wait if no data available. */
        sbuf_mgr_get_latest_idx_set(p_ctx, &idx_set);

        // 2nd Check because sbuf_mgr_get_latest_idx_set() will wait for data available.
        if (!sbuf_is_ready_to_send_data(p_ctx)) {
                // Recycle items to sbuf_mgr.
                sbuf_recycle_idx_set(p_ctx, &idx_set);

                LOG(LOG_ERR, "[hw%d][slot%d]Not ready to send data.", p_ctx->hw_id, p_ctx->slot_id);
                return -ENODATA;
        }

        LOG(LOG_DEBUG, "[hw%d][slot%d]read idx_set: %u(%u)-%u(%u)-%u(%u)-%u(%u)-%u(%u).",
            p_ctx->hw_id, p_ctx->slot_id,
            idx_set.ae_idx_valid, idx_set.ae_idx,
            idx_set.awb_idx_valid, idx_set.awb_idx,
            idx_set.af_idx_valid, idx_set.af_idx,
            idx_set.gamma_idx_valid, idx_set.gamma_idx,
            idx_set.iridix_idx_valid, idx_set.iridix_idx);

        /* Each time when user-FW read the data, we should keep kf_info updated. */
        sbuf_update_kf_info(p_ctx);

        return rc;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Sbuf device node mmap ops
 *
 * @param[in] *file
 * @param[in] cmd
 * @param[in] arg
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int sbuf_mcu_mmap(uint32_t hw_id, uint32_t slot_id, void *data, size_t count)
{
        unsigned long user_buf_len = count;
        int rc;
        struct sbuf_context *p_ctx = NULL;
        struct sbuf_mgr *p_sbuf_mgr = NULL;

        if (slot_id >= (uint32_t)ISP_SOC_SLOTS_MAX || hw_id >= FIRMWARE_SENSOR_NUMBER || (data == (HB_VOID *)HB_NULL)) {
                LOG(LOG_ERR, "isp slot_id %d is invaild !\n", slot_id);
                return -HB_VIO_ISP_ILLEGAL_PARAM;
        }

        p_ctx = &sbuf_contexts[hw_id][slot_id];
        p_sbuf_mgr = &p_ctx->sbuf_mgr;

        LOG(LOG_DEBUG, "[hw%d][slot%d]p_ctx: %pK, name: %s, minor_id: %d.", p_ctx->hw_id, p_ctx->slot_id, p_ctx, p_ctx->dev_name, p_ctx->dev_minor_id);

        LOG(LOG_INFO, "[hw%d][slot%d]User app want to get %ld bytes.", p_ctx->hw_id, p_ctx->slot_id, user_buf_len);

        /*
        * The user_buf_len will be page aligned even if struct fw_sbuf is not
        * page aligned. In this case, the size may be unmatched, but the
        * delta should not exceed 1 page.
        */
        if ((user_buf_len != sizeof(struct fw_sbuf)) &&
            (user_buf_len - sizeof(struct fw_sbuf) >= PAGE_SIZE)) {
                LOG(LOG_ERR, "[hw%d][slot%d]Not matched buf size, User app size: %ld, kernel sbuf size: %zu.", p_ctx->hw_id, p_ctx->slot_id,
                    user_buf_len,
                    sizeof(struct fw_sbuf));
                return -EINVAL;
        }

        if (!is_sbuf_inited(p_sbuf_mgr)) {
                LOG(LOG_ERR, "[hw%d][slot%d]Error: sbuf is not initialized, can't map.", p_ctx->hw_id, p_ctx->slot_id);
                return -ENOMEM;
        }
        /* Remap the kernel buffer into the user app address space. */
        rc = remap_vmalloc_range(vma, (void *)p_sbuf_mgr->buf_used, vma->vm_pgoff);
        if (rc < 0) {
                LOG(LOG_ERR, "[hw%d][slot%d]remap of sbuf failed, return: %d.", p_ctx->hw_id, p_ctx->slot_id, rc);
                return rc;
        }

        /* We initialize the kf_info values here so that it can be seen in user-FW. */
        sbuf_update_kf_info(p_ctx);
        sbuf_update_kf_algo_param(p_ctx);

        LOG(LOG_INFO, "[hw%d][slot%d]mmap of %ld bytes OK.", p_ctx->hw_id, p_ctx->slot_id, user_buf_len);
        return 0;
}

/**
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief: Sbuf device node ioctl
 *
 * @param[in] *file
 * @param[in] cmd
 * @param[in] arg
 * @retval <0:Failure
 * @retval =0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
long sbuf_mcu_ioctl(uint32_t hw_id, uint32_t slot_id, unsigned int cmd, unsigned long *arg)
{
        long ret = 0;
        struct sbuf_context *p_ctx = NULL;

        if (slot_id >= (uint32_t)ISP_SOC_SLOTS_MAX || hw_id >= FIRMWARE_SENSOR_NUMBER) {
                LOG(LOG_ERR, "isp slot_id %d is invaild !\n", slot_id);
                return -HB_VIO_ISP_ILLEGAL_PARAM;
        }

        p_ctx = &sbuf_contexts[hw_id][slot_id];

        switch (cmd) {
        case IOC_WAKE_UP_CTRL: {
                p_ctx->algo_stop = 1;
                osal_wake_up_interruptible(&p_ctx->idx_set_wait_queue);
                LOG(LOG_DEBUG, "[hw%d][slot%d]algo stop, wake up sbuf-thread.\n", p_ctx->hw_id, p_ctx->slot_id);
        } break;
        case IOC_CALIB_TOTAL_SIZE: {
                if (!arg) {
                        ret = -1;
                }
                uint32_t calib_total_size = CALIBRATION_TOTAL_SIZE;
                arg = (void *)&calib_total_size;
        } break;
        case IOC_ISP_VERSION: {
                if (!arg) {
                        ret = -1;
                }
                struct vio_version_info isp_version;
                ret = isp_get_version(&isp_version);
                arg = (void *)&isp_version;
        } break;
        case IOC_ISP_COMBINE:{
                if (!arg) {
                        ret = -1;
                }
                isp_combine_t isp_combine_info;
                sbuf_get_combine_info(p_ctx, &isp_combine_info);
                arg = (void *)&isp_combine_info;
        } break;
        case IOC_ISP_SYNC_AE_INFO:{
                if (!arg) {
                        ret = -1;
                }
                isp_combine_perfor_t isp_ae_perfor_info;
                sbuf_set_perfor_info(p_ctx, (uint32_t)ISP_COMBINE_PERFOR_AE, (isp_combine_perfor_t *)arg)

        } break;
        case IOC_ISP_SYNC_AWB_INFO:{
                if (!arg) {
                        ret = -1;
                }
                isp_combine_perfor_t isp_ae_perfor_info;
                sbuf_set_perfor_info(p_ctx, (uint32_t)ISP_COMBINE_PERFOR_AWB, (isp_combine_perfor_t *)arg)

        } break;
        case IOC_ISP_SYNC_IRIDIX_INFO:{
                if (!arg) {
                        ret = -1;
                }
                isp_combine_perfor_t isp_ae_perfor_info;
                sbuf_set_perfor_info(p_ctx, (uint32_t)ISP_COMBINE_PERFOR_IRIDIX, (isp_combine_perfor_t *)arg)

        } break;
        default:
                ret = -1;
                LOG(LOG_ERR, "[hw%d][slot%d] cmd[%d] is err.", p_ctx->hw_id, p_ctx->slot_id, cmd);
                break;
        }

        return ret;
}
#endif

static int sbuf_register_chardev(struct sbuf_context *p_ctx)
{
	int rc = 0;
	//struct device *p_cdev = &g_sbuf_dev[p_ctx->slot_id].cdev;

	//p_ctx->dev_minor_id = p_cdev->;
	(HB_VOID) system_memcpy((HB_VOID *)&p_ctx->dev_name, (HB_VOID *)&sbuf_contexts[p_ctx->hw_id][p_ctx->slot_id].dev_name, SBUF_DEV_NAME_LEN);
	p_ctx->dev_opened = 0;

	return rc;
}

void sbuf_config(sbuf_fsm_ptr_t p_fsm)
{
	uint32_t slot_id = ACAMERA_FSM2ICTX_PTR(p_fsm)->slot_id;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	struct sbuf_context *p_ctx = NULL;
	int rc;

	LOG(LOG_INFO, "[hw%d][slot%d]sbuf_update_calibration_data", hw_id, slot_id);

	p_ctx = &(sbuf_contexts[hw_id][slot_id]);
	if (p_ctx->slot_id != slot_id) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Error: slot_id does not match, p_ctx slot_id: %d.", hw_id, slot_id, p_ctx->slot_id);
		return;
	}

	// Prepare calibration for user-driver
	sbuf_calibration_init(p_ctx);

	rc = sbuf_register_chardev(p_ctx);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Register failed, error: register sbuf device failed, ret: %d.", hw_id, slot_id, rc);
	}

	LOG(LOG_INFO, "[hw%d][slot%d]sbuf_update_calibration_data", hw_id, slot_id);
}

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
void sbuf_reload(sbuf_fsm_ptr_t p_fsm)
{
	uint32_t slot_id = ACAMERA_FSM2ICTX_PTR(p_fsm)->slot_id;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	struct sbuf_context *p_ctx = NULL;

	p_ctx = &(sbuf_contexts[hw_id][slot_id]);
	if (p_ctx->slot_id != slot_id) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Error: slot_id does not match, p_ctx slot_id: %d.", hw_id, slot_id, p_ctx->slot_id);
		return;
	}

	sbuf_calibration_init(p_ctx);
	LOG_PR_INFO("[hw%d][slot%d]sbuf_reload_calibration_data", hw_id, slot_id);
}
#endif

void sbuf_fsm_init(sbuf_fsm_t *p_fsm)
{ // TODO: need to make the function able to be called multiple times (misc_register...).
	int rc;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	struct sbuf_context *p_ctx;
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	LOG(LOG_INFO, "[hw%d][slot%d]init sbuf FSM.", hw_id, slot_id);

	LOG(LOG_DEBUG, "[hw%d][slot%d]struct kf_info %zu ", hw_id, slot_id,
	    sizeof(struct kf_info));
#if defined(ISP_HAS_AE_MANUAL_FSM)
	LOG(LOG_DEBUG, "[hw%d][slot%d]sbuf_ae_t %zu x %u ", hw_id, slot_id,
	    sizeof(sbuf_ae_t),
	    SBUF_STATS_ARRAY_SIZE);
#endif

#if defined(ISP_HAS_AWB_MANUAL_FSM)
	LOG(LOG_DEBUG, "[hw%d][slot%d]sbuf_awb_t %zu x %u ", hw_id, slot_id,
	    sizeof(sbuf_awb_t),
	    SBUF_STATS_ARRAY_SIZE);
#endif

#if defined(ISP_HAS_GAMMA_MANUAL_FSM)
	LOG(LOG_DEBUG, "[hw%d][slot%d]sbuf_gamma_t %zu x %u ", hw_id, slot_id,
	    sizeof(sbuf_gamma_t),
	    SBUF_STATS_ARRAY_SIZE);
#endif

#if defined(ISP_HAS_IRIDIX_HIST_FSM) || defined(ISP_HAS_IRIDIX8_MANUAL_FSM)
	LOG(LOG_DEBUG, "[hw%d][slot%d]sbuf_iridix_t %zu x %u ", hw_id, slot_id,
	    sizeof(sbuf_iridix_t),
	    SBUF_STATS_ARRAY_SIZE);
#endif

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid slot max is: %d.", hw_id, slot_id, context_number - 1);
		return;
	}

	p_ctx = &(sbuf_contexts[hw_id][slot_id]);
	system_memset((HB_VOID *)&p_ctx->sbuf_mgr, 0, sizeof(struct sbuf_mgr));
	system_memset((HB_VOID *)&p_ctx->idx_set, 0, sizeof(struct sbuf_idx_set));

	p_ctx->slot_id = slot_id;
	p_ctx->hw_id = hw_id;
	p_ctx->p_fsm = p_fsm;

	rc = sbuf_ctx_init(p_ctx);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Init failed, ret: %d.", hw_id, slot_id, rc);
		return;
	}

	osal_mutex_init(&p_ctx->fops_lock);
	osal_mutex_init(&p_ctx->idx_set_lock);
	osal_waitqueue_init(&p_ctx->idx_set_wait_queue);

	return;
}

void sbuf_update_fetched_for_reopen(sbuf_fsm_ptr_t p_fsm)
{
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	struct sbuf_context *p_ctx;
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid slot it max is: %d.", hw_id, slot_id, context_number - 1);
		return;
	}

	p_ctx = &(sbuf_contexts[hw_id][slot_id]);

	if (NULL == p_ctx->sbuf_mgr.sbuf_base) {
		LOG(LOG_CRIT, "[hw%d][slot%d]p_ctx->sbuf_mgr.sbuf_base = %pK\n", hw_id, slot_id, p_ctx->sbuf_mgr.sbuf_base);
		return;
	}

	// get algo init param
	isp_algo_param_acquire(hw_id, slot_id, &p_ctx->sbuf_mgr.sbuf_base->kf_info.algo_param);

	p_ctx->sbuf_mgr.sbuf_base->kf_info.cali_info.is_fetched = 0;
}

void sbuf_deinit(sbuf_fsm_ptr_t p_fsm)
{
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	struct sbuf_context *p_ctx;
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid slot it max is: %d.", hw_id, slot_id, context_number - 1);
		return;
	}

	p_ctx = &(sbuf_contexts[p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id][slot_id]);

	sbuf_mgr_free(&p_ctx->sbuf_mgr);
}
#ifdef __linux__
int32_t sbuf_dev_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t rc;
	dev_t devno;

	system_memset(&sbuf_contexts[hw_id][slot_id], 0, sizeof(struct sbuf_context));
	rc = snprintf(sbuf_contexts[hw_id][slot_id].dev_name, SBUF_DEV_NAME_LEN, SBUF_DEV_FORMAT, hw_id, slot_id);
	if (rc > SBUF_DEV_NAME_LEN) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: snprintf is failed, ret: %d.", hw_id, slot_id, rc);
	}

	// alloc cdev
	if (g_sbuf_channel_major == 0) {
		rc = alloc_chrdev_region(&devno, 0, ISP_IP_MAX * FIRMWARE_SENSOR_NUMBER, SBUF_CHANNEL_NAME);
		if (rc) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error: alloc_chrdev_region is failed, ret: %d.", hw_id, slot_id, rc);
			return rc;
		}
		g_sbuf_channel_major = MAJOR(devno);
	}

	devno = MKDEV(g_sbuf_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER)));
	sbuf_contexts[hw_id][slot_id].devno = devno;
	// init cdev
	cdev_init(&sbuf_contexts[hw_id][slot_id].ctrl_dev, &sbuf_mgr_fops);
	sbuf_contexts[hw_id][slot_id].ctrl_dev.owner = THIS_MODULE;

	// add cdev
	rc = cdev_add(&sbuf_contexts[hw_id][slot_id].ctrl_dev, devno, 1);
	if (rc) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: register ISP sbuf device failed, ret: %d.", hw_id, slot_id, rc);
		goto failed_add_cdev;
	}

	if (!g_sbuf_channel_class) {
		g_sbuf_channel_class = class_create(THIS_MODULE, SBUF_CHANNEL_NAME);
		if (IS_ERR(g_sbuf_channel_class)) {
			rc = PTR_ERR(g_sbuf_channel_class);
			LOG(LOG_ERR, "[hw%d][slot%d]Error: alloc class is failed, ret: %d.", hw_id, slot_id, rc);
			g_sbuf_channel_class = NULL;
			goto failed_create_dev;
		}
	}

	sbuf_contexts[hw_id][slot_id].dev = device_create(g_sbuf_channel_class, NULL, devno,
							  NULL, sbuf_contexts[hw_id][slot_id].dev_name);
	if (IS_ERR(sbuf_contexts[hw_id][slot_id].dev)) {
		rc = PTR_ERR(sbuf_contexts[hw_id][slot_id].dev);
		LOG(LOG_ERR, "[hw%d][slot%d]Error: register ISP sbuf device failed, ret: %d.", hw_id, slot_id, rc);
		sbuf_contexts[hw_id][slot_id].dev = NULL;
		goto failed_create_class;
	}

	sbuf_contexts[hw_id][slot_id].dev_minor_id = slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER);

	sbuf_contexts[hw_id][slot_id].dev_inited = 1;
	g_sbuf_channel_num++;

	LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_init sbuf_context(%s) init OK.", hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name);

	return 0;

failed_create_class:
	if (g_sbuf_channel_num == 0) {
		if (g_sbuf_channel_class) {
			class_destroy(g_sbuf_channel_class);
			g_sbuf_channel_class = NULL;
		}
	}
failed_create_dev:
	cdev_del(&sbuf_contexts[hw_id][slot_id].ctrl_dev);
failed_add_cdev:
	if (g_sbuf_channel_num == 0) {
		if (g_sbuf_channel_major) {
			unregister_chrdev_region(MKDEV(g_sbuf_channel_major, 0), FIRMWARE_SENSOR_NUMBER);
		}
	}
	LOG(LOG_ERR, "[hw%d][slot%d]sbuf_context(%s) init failed.", hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name);

	return rc;
}

void sbuf_dev_deinit(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid FW context ID max is: %d.", hw_id, slot_id, context_number - 1);
		return;
	}

	LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit sbuf_context(%s) status(%d) deinit start.",
		hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name, sbuf_contexts[hw_id][slot_id].dev_inited);
	if (sbuf_contexts[hw_id][slot_id].dev_inited) {
		device_destroy(g_sbuf_channel_class, MKDEV(g_sbuf_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER))));
		cdev_del(&sbuf_contexts[hw_id][slot_id].ctrl_dev);
		sbuf_contexts[hw_id][slot_id].dev_inited = 0;
		g_sbuf_channel_num--;
		LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit	unregister_chrdev_region.g_sbuf_channel_num = %d", hw_id, slot_id, g_sbuf_channel_num);
		if (g_sbuf_channel_num == 0) {
			if (g_sbuf_channel_major) {
				LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit	unregister_chrdev_region", hw_id, slot_id);
				unregister_chrdev_region(MKDEV(g_sbuf_channel_major, 0), FIRMWARE_SENSOR_NUMBER);
			}
			if (g_sbuf_channel_class) {
				LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit	class_destroy", hw_id, slot_id);
				class_destroy(g_sbuf_channel_class);
				g_sbuf_channel_class = NULL;
			}
		}
		LOG_PR_INFO("[hw%d][slot%d]Deinit dev: %s, devno: %d.",
		    hw_id, slot_id,
		    sbuf_contexts[hw_id][slot_id].dev_name,
		    sbuf_contexts[hw_id][slot_id].devno);
	} else {
		LOG(LOG_WARNING, "[hw%d][slot%d]dev not inited, do nothing.", hw_id, slot_id);
	}
}
#endif
#ifdef __QNX__
int32_t sbuf_dev_init(uint32_t hw_id, uint32_t slot_id)
{
        int32_t rc;
        dev_t devno;

        system_memset(&sbuf_contexts[hw_id][slot_id], 0, sizeof(struct sbuf_context));
        rc = snprintf(sbuf_contexts[hw_id][slot_id].dev_name, SBUF_DEV_NAME_LEN, SBUF_DEV_FORMAT, hw_id, slot_id);
        if (rc > SBUF_DEV_NAME_LEN) {
                LOG(LOG_ERR, "[hw%d][slot%d]Error: snprintf is failed, ret: %d.", hw_id, slot_id, rc);
        }

        devno = MKDEV(g_sbuf_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER)));

        sbuf_contexts[hw_id][slot_id].devno = devno;
        sbuf_contexts[hw_id][slot_id].dev_minor_id = slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER);

        sbuf_contexts[hw_id][slot_id].ctrl_dev.io_size = PAGE_SIZE;
        sbuf_contexts[hw_id][slot_id].ctrl_dev.pool_attr.hi_water = 6U;
        rc = qnx_drv_register_ops_unlocked(&sbuf_contexts[hw_id][slot_id].ctrl_dev, sbuf_contexts[hw_id][slot_id].dev_name, devno, &sbuf_mgr_fops);
        if (rc < 0) {
                LOG(LOG_ERR, "[hw%d][slot%d]Error: register ISP sbuf device failed, ret: %d.", hw_id, slot_id, rc);
                return rc;
        }

        sbuf_contexts[hw_id][slot_id].dev_inited = 1;
        g_sbuf_channel_num++;

        LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_init sbuf_context(%s) init OK.\n", hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name);

        return 0;
}

void sbuf_dev_deinit(uint32_t hw_id, uint32_t slot_id)
{
        uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

        if (slot_id >= context_number) {
                LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid FW context ID max is: %d.", hw_id, slot_id, context_number - 1);
                return;
        }

        LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit sbuf_context(%s) status(%d) deinit start.",
                hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name, sbuf_contexts[hw_id][slot_id].dev_inited);
        if (sbuf_contexts[hw_id][slot_id].dev_inited) {
                qnx_drv_unregister(&sbuf_contexts[hw_id][slot_id].ctrl_dev);
                sbuf_contexts[hw_id][slot_id].dev_inited = 0;
                g_sbuf_channel_num--;
                LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit      unregister_chrdev_region.g_sbuf_channel_num = %d", hw_id, slot_id, g_sbuf_channel_num);
                if (g_sbuf_channel_num == 0) {
                        /* release something */
                }
                LOG_PR_INFO("[hw%d][slot%d]Deinit dev: %s, devno: %d.",
                    hw_id, slot_id,
                    sbuf_contexts[hw_id][slot_id].dev_name,
                    sbuf_contexts[hw_id][slot_id].devno);
        } else {
                LOG(LOG_WARNING, "[hw%d][slot%d]dev not inited, do nothing.", hw_id, slot_id);
        }
}
#endif
