/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "hobot_lpwm_dev.h"
#include "hobot_lpwm_ops.h"

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Stream on/off of lpwm channel
 * @param[in] *lpwm: The pointer of lpwm instance
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] enable: On(>0)/off(0)
 * @retval None
 * @data_read None
 * @data_updated glpwm_chip: The enable_cnt of global struct is updated
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void lpwm_single_channel_stream(struct hobot_lpwm_ins *lpwm, uint32_t c_id, uint32_t enable)
{
	uint32_t trmode;

	osal_mutex_lock(&lpwm->con_lock);
	trmode = lpwm->lpwm_attr[0].trigger_mode;
	osal_mutex_unlock(&lpwm->con_lock);

	if (enable) {
		if (osal_atomic_read(&lpwm->enable_cnt[c_id]) == 0) {
			lpwm_channel_enable_single(lpwm->base, c_id, 1);

			if (trmode == 0u && osal_timer_active(&lpwm->swtrigger_timer) == 0) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason 20_7_01
				osal_timer_start(&lpwm->swtrigger_timer, ms_to_ktime(1)); //, HRTIMER_MODE_REL);
			}
		}
		osal_atomic_inc(&lpwm->enable_cnt[c_id]);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		vio_dbg("[lpwm%d]%s Channel-%d enable, remaining count %d\n",
			   lpwm->dev_idx, __func__, c_id, osal_atomic_read(&lpwm->enable_cnt[c_id]));
	} else {
		if (osal_atomic_read(&lpwm->enable_cnt[c_id]) < 1) {
			vio_err("[lpwm%d]%s Channel-%d has not been enable\n", lpwm->dev_idx, __func__, c_id);
			return ;
		}
		if (osal_atomic_dec_return(&lpwm->enable_cnt[c_id]) == 0) {
			lpwm_channel_enable_single(lpwm->base, c_id, 0);
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		vio_dbg("[lpwm%d]%s Channel-%d disable, remaining count %d\n",
			   lpwm->dev_idx, __func__, c_id, osal_atomic_read(&lpwm->enable_cnt[c_id]));
	}

	return ;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Request a lpwm channel
 * @param[in] *lpwm: The pointer of lpwm instance
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] type: The type of user to request
 * @retval -ENOENT: The instance has not been probed
 * @retval -EBUSY: The instance has been requested
 * @retval 0: Success
 * @data_read None
 * @data_updated glpwm_chip: The utype and rcount of global struct is updated
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int32_t lpwm_channel_request(struct hobot_lpwm_ins *lpwm, uint32_t c_id, chip_type_t type)
{
	int32_t flag = 0;
	int32_t ret = LPWM_RET_OK;
	uint32_t i;

	if ((lpwm->utype != INIT_STATE) && (lpwm->utype != type)) {
		vio_err("[lpwm%d]%s Camsys/Backlight cannot request the same device \
			 current utype: %d\n", lpwm->dev_idx, __func__, lpwm->utype);
		return -EBUSY;
	}

	for (i = 0; i < LPWM_CNUM; i++) {
		if (osal_atomic_read(&lpwm->rcount[i])) {
			flag = 1;
			break;
		}
	}
	if (0 == flag) {
		if (type == BACKLIGHT) {
			/* Default trigger mode in backlight is SW PPS */
			lpwm_trigger_mode_config(lpwm->base, 0);
			osal_mutex_lock(&lpwm->con_lock);
			for (i = 0; i < LPWM_CNUM; i++) {
				lpwm->lpwm_attr[i].trigger_mode = 0;
			}
			osal_mutex_unlock(&lpwm->con_lock);
		}
		lpwm->utype = type;
	}

	osal_atomic_inc(&lpwm->rcount[c_id]);

	if (type == BACKLIGHT) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],	## violation reason 8_6_violation
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		vio_dbg("[lpwm%d]%s Requested by backlight, current cnt: %d.\n", lpwm->dev_idx, __func__,
			   osal_atomic_read(&lpwm->rcount[c_id]));
	} else if (type == CAMSYS) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],	## violation reason 8_6_violation
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		vio_dbg("[lpwm%d]%s Requested by camsys, current cnt: %d.\n", lpwm->dev_idx, __func__, 
			   osal_atomic_read(&lpwm->rcount[c_id]));
	} else  {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],	## violation reason 8_6_violation
		vio_dbg("[lpwm%d]%s Channel-%d type is INIT_STATE !\n", lpwm->dev_idx, __func__, c_id);
	}

	return ret;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Free a lpwm channel
 * @param[in] *lpwm: The pointer of lpwm instance
 * @param[in] c_id: The id of lpwm channel
 * @param[in] type: The type of user to free
 * range: [0, 3];
 * @retval -ENOENT: The instance has not been probed
 * @retval 0: Success
 * @data_read None
 * @data_updated glpwm_chip: The rcount and utype of global struct is updated
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int32_t lpwm_channel_free(struct hobot_lpwm_ins *lpwm, uint32_t c_id, chip_type_t type)
{
	int32_t flag = 0;
	int32_t ret = LPWM_RET_OK;
	uint32_t i;

	if (osal_atomic_read(&lpwm->rcount[c_id]) == 0) {
		vio_err("[lpwm%d]%s Channel-%d has not been requested!\n", lpwm->dev_idx, __func__, c_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason 15_1_violation
		goto err_out;
	}

	osal_atomic_dec(&lpwm->rcount[c_id]);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],	## violation reason 8_6_violation
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	vio_dbg("[lpwm%d]%s Channel free, remaining cnt: %d.\n", lpwm->dev_idx, __func__,
		   osal_atomic_read(&lpwm->rcount[c_id]));

	for (i = 0; i < LPWM_CNUM; i++) {
		if (osal_atomic_read(&lpwm->rcount[i])) {
			flag = 1;
			break;
		}
	}
	if (0 == flag) {
		lpwm->utype = INIT_STATE;
		if (osal_timer_active(&lpwm->swtrigger_timer))
			osal_timer_stop(&lpwm->swtrigger_timer);
		// memset(&lpwm->lpwm_attr, 0, sizeof(lpwm_chn_attr_t) * LPWM_CNUM);
	}

err_out:
	return ret;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Check the dynamic param range which will set to lpwm
 * @param[in] *lpwm: The pointer of lpwm instance
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] *config: The pointer of dynamic lpwm attr
 * @retval -EINVAL: The attr to config out of range
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t lpwm_dynamic_param_check(struct hobot_lpwm_ins *lpwm, uint32_t c_id,
					lpwm_dynamic_fps_t *config, uint32_t sy_on)
{
	if (config->offset >= LPWM_OFFSET_MAX) {
		vio_err("[lpwm%d]%s Offset value %u set to core-%d should be in [0, 1000000) us\n",
			 lpwm->dev_idx, __func__, config->offset, c_id);
		return -EINVAL;
	}

	if ((config->duty_time > config->period) ||
	    (config->duty_time > LPWM_HIGH_MAX)) {
		vio_err("[lpwm%d]%s Duty_time value %u set to core-%d should not exceed 0xFFF and period\n",
			 lpwm->dev_idx, __func__, config->duty_time, c_id);
		return -EINVAL;
	}

	if ((config->period > LPWM_PERIOD_MAX) ||
	    (config->period < LPWM_PERIOD_MIN)) {
		vio_err("[lpwm%d]%s Period value %u set to core-%d should be in [2, 1000000) us\n",
			 lpwm->dev_idx, __func__, config->period, c_id);
		return -EINVAL;
	}

	if ((sy_on != 0u) && config->period <= config->offset) {
		vio_err("[lpwm%d]%s Offset %u set to core-%d should not larger chan period %u\n",
			 lpwm->dev_idx, __func__, config->offset, c_id, config->period);
		return -EINVAL;
	}

	if (config->trigger_source >= LPWM_TRIG_SOURCE_MAX) {
		vio_err("[lpwm%d]%s Trigger source should be:\n" \
		"0 -- AON RTC PPS; 1 -- SGT 0\n" \
		"2 -- SGT 1;       3 -- SGT 2\n" \
		"4 -- SGT 3;       5 -- PAD 0\n" \
		"6 -- PAD 1;       7 -- PAD 2\n" \
		"8 -- PAD 3;       9 -- PCIE ETH\n" \
		"10-- MCU ETH\n", lpwm->dev_idx, __func__);
		return -EINVAL;
	}

	return LPWM_RET_OK;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Check the param range which will set to lpwm
 * @param[in] i_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] *config: The pointer of lpwm attr
 * @retval -EINVAL: The attr to config out of range
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t lpwm_param_check(struct hobot_lpwm_ins *lpwm, uint32_t c_id,
				lpwm_chn_attr_t* config)
{
	lpwm_dynamic_fps_t dynamic_attr;
	uint32_t sy_on = config->threshold > 0u ? 1u : 0u;

	if (config->threshold > LPWM_THRESHOLD_MAX) {
		vio_err("[lpwm%d]%s Threshold value %u set to core-%d should not exceed 0xFFFF us\n",
			 lpwm->dev_idx, __func__, config->threshold, c_id);
		return -EINVAL;
	}

	if (config->adjust_step > LPWM_STEP_MAX) {
		vio_err("[lpwm%d]%s Adjust_step value %u set to core-%d should not exceed 15\n",
			 lpwm->dev_idx, __func__, config->adjust_step, c_id);
		return -EINVAL;
	}

	dynamic_attr.duty_time = config->duty_time;
	dynamic_attr.offset = config->offset;
	dynamic_attr.period = config->period;
	dynamic_attr.trigger_mode = config->trigger_mode;
	dynamic_attr.trigger_source = config->trigger_source;

	return lpwm_dynamic_param_check(lpwm, c_id, &dynamic_attr, sy_on);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Config threshold of lpwm channel
 * @param[in] *lpwm: The pointer of lpwm instance
 * @param[in] c_id: The id of lpwm channel
 * range: [0, 3];
 * @param[in] *config: The pointer of lpwm attr
 * @retval -EINVAL: The attr to config out of range
 * @data_read None
 * @data_updated glpwm_chip: The lpwm_attr of global struct is updated
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t lpwm_single_channel_config(struct hobot_lpwm_ins *lpwm, uint32_t c_id, lpwm_chn_attr_t* config)
{
	int32_t ret = LPWM_RET_OK;
	uint32_t i;

	if (osal_atomic_read(&lpwm->rcount[c_id]) > 1) {
		vio_warn("[lpwm%d]%s Second config core-%d is invalid\n", lpwm->dev_idx, __func__, c_id);
		return LPWM_RET_OK;
	}

	ret = lpwm_param_check(lpwm, c_id, config);
	if (ret < 0)
		return ret;

	/*
	 * 1. Cfg static ctrl regs
	 * 2. Cfg dynamic ctrl regs
	 */
	lpwm_cfg2_config_single(lpwm->base, c_id, config->threshold, config->adjust_step);
	lpwm_trigger_mode_config(lpwm->base, config->trigger_mode);
	lpwm_trigger_source_config(lpwm->base, config->trigger_source);

	lpwm_offset_config_single(lpwm->base, c_id, config->offset);
	lpwm_cfg1_config_single(lpwm->base, c_id, config->period, config->duty_time);

	osal_mutex_lock(&lpwm->con_lock);
	for (i = 0; i < LPWM_CNUM; i++) {
		lpwm->lpwm_attr[i].trigger_mode = config->trigger_mode > 0u ? 1u : 0u;
		lpwm->lpwm_attr[i].trigger_source = config->trigger_source;
	}
	lpwm->lpwm_attr[c_id].offset = config->offset & LPWM_OFFSET_MAX;
	lpwm->lpwm_attr[c_id].duty_time = config->duty_time & LPWM_HIGH_MAX;
	lpwm->lpwm_attr[c_id].period = config->period & LPWM_PERIOD_MAX;
	lpwm->lpwm_attr[c_id].threshold = config->threshold & LPWM_THRESHOLD_MAX;
	lpwm->lpwm_attr[c_id].adjust_step = config->adjust_step & LPWM_STEP_MAX;
	lpwm->lpwm_attr[c_id].enable = config->enable;
	osal_mutex_unlock(&lpwm->con_lock);

	return ret;
}

/*vin node common ops*/
/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Do nothing
 * @param[in] *vctx
 * @retval 0
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int32_t lpwm_open(struct vio_video_ctx *vctx)
{
	int32_t ret = LPWM_RET_OK;

	return ret;
}

/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Disable a lpwm and abandon it
 * @param[in] *vctx: [0, 15]
 * @retval -EINVAL: The vctx or the arg wrong
 * @retval -ENOENT: The device cannot be found by id
 * @retval -EPERM: The device is occupied by backlight, or has not been requested
		   Cannot close lpwm when it has not been enabled
 * @data_read glpwm_chip: The global struct to get the address of every reg to config
 * @data_updated glpwm_chip: Memset the attr in this struct
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t lpwm_close(struct vio_video_ctx *vctx)
{
	uint32_t lpwm_channel_id, i_id, c_id;
	struct hobot_lpwm_ins *lpwm = NULL;

	if (NULL == vctx || NULL == vctx->file) {
		vio_err("[lpwm]%s Config param null\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	lpwm_channel_id = *(uint32_t *)vctx->file;
	i_id = INS_ID(lpwm_channel_id);
	c_id = COR_ID(lpwm_channel_id);

	lpwm_check_and_return(lpwm, i_id, c_id);
	if (NULL == lpwm) {
		vio_err("%s Instance %d has not been probed\n", __func__, i_id);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	lpwm_check_utype(lpwm, CAMSYS);

	lpwm_single_channel_stream(lpwm, c_id, LPWM_STREAM_OFF);

	return lpwm_channel_free(lpwm, c_id, CAMSYS);
}

/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Request one channel of lpwm, config the attr to reg, and enable it
 * @param[in] *vctx: [0, 15]
 * @param[in] arg: The pointer of the attr of lpwm to config
 * @retval -EINVAL: The vctx or the arg wrong
 * @retval -EBUSY: Cannot request lpwm when it has been occupied
 * @retval -ENOENT: The device cannot be found by id
 * @data_read glpwm_chip: The global struct to get the address of every reg to config
 * @data_updated glpwm_chip: Updated the attr in the instance
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t lpwm_init(struct vio_video_ctx *vctx, void *attr)
{
	uint32_t lpwm_channel_id, i_id, c_id;
	int32_t ret = LPWM_RET_OK;
	lpwm_chn_attr_t *config = NULL;
	struct hobot_lpwm_ins *lpwm = NULL;

	if (NULL == vctx || NULL == attr || NULL == vctx->file) {
		vio_err("[lpwm]%s Config param null\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	lpwm_channel_id = *(uint32_t *)vctx->file;
	i_id = INS_ID(lpwm_channel_id);
	c_id = COR_ID(lpwm_channel_id);

	lpwm_check_and_return(lpwm, i_id, c_id);
	if (NULL == lpwm) {
		vio_err("%s Instance %d has not been probed\n", __func__, i_id);
		return -EINVAL;
	}

	if (0 == lpwm->valid_chn[c_id]) {
		vio_err("[lpwm%d]%s LPWM-%d doesn't support channel %d\n", lpwm->dev_idx, __func__, i_id, c_id);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	config = &(((lpwm_attr_t *)attr)->lpwm_chn_attr[c_id]);

	ret = lpwm_channel_request(lpwm, c_id, CAMSYS);
	if (ret < 0)
		return ret;

	ret = lpwm_single_channel_config(lpwm, c_id, config);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason 15_1_violation
		goto err;

	lpwm_single_channel_stream(lpwm, c_id, LPWM_STREAM_ON);

	return ret;
err:
	lpwm_channel_free(lpwm, c_id, CAMSYS);
	return ret;
}

/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Get the attr of lpwm core
 * @param[in] *vctx: [0, 15]
 * @param[in] arg: The pointer of the attr of lpwm to get
 * @retval -EINVAL: The vctx or the arg wrong
 * @retval -ENOENT: The device cannot be found by id
 * @retval -EPERM: The device is occupied by backlight, or has not been requested
 * @data_read glpwm_chip: The global struct to get the attr of lpwm core
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t lpwm_get_attr(struct vio_video_ctx *vctx, void *attr)
{
	uint32_t lpwm_channel_id, i_id, c_id;
	int32_t ret = LPWM_RET_OK;
	lpwm_chn_attr_t *config = NULL;
	struct hobot_lpwm_ins *lpwm = NULL;

	if (NULL == vctx || NULL == attr || NULL == vctx->file) {
		vio_err("[lpwm]%s Config param null\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	lpwm_channel_id = *(uint32_t *)vctx->file;
	i_id = INS_ID(lpwm_channel_id);
	c_id = COR_ID(lpwm_channel_id);

	lpwm_check_and_return(lpwm, i_id, c_id);
	if (NULL == lpwm) {
		vio_err("%s Instance %d has not been probed\n", __func__, i_id);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	config = &(((lpwm_attr_t *)attr)->lpwm_chn_attr[c_id]);
	osal_mutex_lock(&lpwm->con_lock);
	memcpy(config, &lpwm->lpwm_attr[c_id], sizeof(lpwm_chn_attr_t));
	osal_mutex_unlock(&lpwm->con_lock);
	return ret;
}

/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Dynamic change trigger_source, offset, period or duty_time of lpwm,
 * 	   it will work in next period and offset in next pps. it is noteworthy 
 * 	   that trigger_source work in whole instance, others just in one channel.
 * @param[in] *vctx: [0, 15]
 * @param[in] arg: The pointer of the attr of lpwm to config
 * @retval -EINVAL: The channel id cannot exceed 15
 * @retval -ENOENT: The device cannot be found by id
 * @retval -EPERM: The device is occupied by backlight, or has not been requested
 * @data_read glpwm_chip: The global struct to get the address of every reg to config
 * @data_updated glpwm_chip: Updated the attr in the instance
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t lpwm_change_attr(struct vio_video_ctx *vctx, void *attr)
{
	uint32_t i, lpwm_channel_id, i_id, c_id, sy_on;
	int32_t ret = LPWM_RET_OK;
	struct hobot_lpwm_ins *lpwm = NULL;
	lpwm_dynamic_fps_t *dynamic_attr = NULL;

	if (NULL == vctx || NULL == attr) {
		vio_err("[lpwm]%s Config param null\n", __func__);
		return -EINVAL;
	}


	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	dynamic_attr = &((vin_attr_ex_t *)attr)->dynamic_fps_attr;
	lpwm_channel_id = dynamic_attr->lpwn_chn;
	i_id = INS_ID(lpwm_channel_id);
	c_id = COR_ID(lpwm_channel_id);

	lpwm_check_and_return(lpwm, i_id, c_id);
	if ( NULL == lpwm) {
		vio_err("%s Instance %d has not been probed\n", __func__, i_id);
		return -EINVAL;
	}

	if (vctx->id == VNODE_ID_CAP || (lpwm->lpwm_attr[c_id].enable == 0u)) {
		return ret;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	lpwm_check_utype(lpwm, CAMSYS);

	if (dynamic_attr->duty_time == 0U)
		dynamic_attr->duty_time = lpwm->lpwm_attr[c_id].duty_time;

	if (dynamic_attr->offset == 0U)
		dynamic_attr->offset = lpwm->lpwm_attr[c_id].offset;

	if (dynamic_attr->period == 0U)
		dynamic_attr->period = lpwm->lpwm_attr[c_id].period;

	sy_on = lpwm->lpwm_attr[c_id].threshold > 0U ? 1U : 0U;
	ret = lpwm_dynamic_param_check(lpwm, c_id, dynamic_attr, sy_on);
	if (ret < 0) {
		return ret;
	}

	if (osal_atomic_read(&lpwm->enable_cnt[c_id]) > 0) {
		lpwm_offset_config_single(lpwm->base, c_id, dynamic_attr->offset);
		lpwm_cfg1_config_single(lpwm->base, c_id, dynamic_attr->period, dynamic_attr->duty_time);

		osal_mutex_lock(&lpwm->con_lock);
		lpwm->lpwm_attr[c_id].offset = dynamic_attr->offset & LPWM_OFFSET_MAX;
		lpwm->lpwm_attr[c_id].duty_time = dynamic_attr->duty_time & LPWM_HIGH_MAX;
		lpwm->lpwm_attr[c_id].period = dynamic_attr->period & LPWM_PERIOD_MAX;
		osal_mutex_unlock(&lpwm->con_lock);
	} else {
		lpwm_trigger_source_config(lpwm->base, dynamic_attr->trigger_source);
		lpwm_trigger_mode_config(lpwm->base, dynamic_attr->trigger_mode);
		lpwm_offset_config_single(lpwm->base, c_id, dynamic_attr->offset);
		lpwm_cfg1_config_single(lpwm->base, c_id, dynamic_attr->period, dynamic_attr->duty_time);

		osal_mutex_lock(&lpwm->con_lock);
		for (i = 0; i < LPWM_CNUM; i++) {
			lpwm->lpwm_attr[i].trigger_mode = dynamic_attr->trigger_mode > 0u ? 1u : 0u;
			lpwm->lpwm_attr[i].trigger_source = dynamic_attr->trigger_source;
		}
		lpwm->lpwm_attr[c_id].offset = dynamic_attr->offset & LPWM_OFFSET_MAX;
		lpwm->lpwm_attr[c_id].duty_time = dynamic_attr->duty_time & LPWM_HIGH_MAX;
		lpwm->lpwm_attr[c_id].period = dynamic_attr->period & LPWM_PERIOD_MAX;
		osal_mutex_unlock(&lpwm->con_lock);
	}
	return LPWM_RET_OK;
}

/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Do nothing
 * @param[in] *vctx
 * @retval 0
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int32_t lpwm_start(struct vio_video_ctx *vctx)
{
	int32_t ret = LPWM_RET_OK;

	return ret;
}

/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Do nothing
 * @param[in] *vctx
 * @retval 0
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int32_t lpwm_stop(struct vio_video_ctx *vctx)
{
	int32_t ret = LPWM_RET_OK;

	return ret;
}

/**
 * @NO{S10E05C01I}
 * @ASIL{B}
 * @brief Reset the lpwm hw and memset attr, whether or not it is running
 * @param[in] *vctx [0, 15]
 * @retval -ENOENT: The device cannot be found by id
 * @retval -EPERM: The device is occupied by backlight, or has not been requested
 * @data_read glpwm_chip: The global struct to get the address of RST
 * @data_updated glpwm_chip: Memset the attr of the instance 
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t lpwm_reset(struct vio_video_ctx *vctx)
{
	uint32_t lpwm_channel_id, i_id, c_id;
	struct hobot_lpwm_ins *lpwm = NULL;

	if ( NULL == vctx || NULL == vctx->file) {
		vio_err("[lpwm]%s Config param null\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	lpwm_channel_id = *(uint32_t *)vctx->file;
	i_id = INS_ID(lpwm_channel_id);
	c_id = COR_ID(lpwm_channel_id);

	lpwm_check_and_return(lpwm, i_id, c_id);
	if (NULL == lpwm) {
		vio_err("%s Instance %d has not been probed\n", __func__, i_id);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	lpwm_check_utype(lpwm, CAMSYS);

	lpwm_ins_reset(lpwm->base);
	memset(&lpwm->lpwm_attr, 0, sizeof(lpwm_chn_attr_t) * LPWM_CNUM);
	return LPWM_RET_OK;
}

