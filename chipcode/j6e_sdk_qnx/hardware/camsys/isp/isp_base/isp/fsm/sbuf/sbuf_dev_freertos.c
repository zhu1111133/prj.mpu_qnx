
#include "sbuf_func.h"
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

	osal_mutex_lock(&p_ctx->fops_lock);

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

	osal_mutex_lock(&p_ctx->fops_lock);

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
		osal_wake_up(&p_ctx->idx_set_wait_queue);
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

int32_t sbuf_dev_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t rc;
	dev_t devno;

	system_memset(&sbuf_contexts[hw_id][slot_id], 0, sizeof(struct sbuf_context));
	rc = snprintf(sbuf_contexts[hw_id][slot_id].dev_name, SBUF_DEV_NAME_LEN, SBUF_DEV_FORMAT, hw_id, slot_id);
	if (rc > SBUF_DEV_NAME_LEN) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: snprintf is failed, ret: %d.", hw_id, slot_id, rc);
	}
    return rc;
}


void sbuf_dev_deinit(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid FW context ID max is: %d.", hw_id, slot_id, context_number - 1);
		return;
	}

}