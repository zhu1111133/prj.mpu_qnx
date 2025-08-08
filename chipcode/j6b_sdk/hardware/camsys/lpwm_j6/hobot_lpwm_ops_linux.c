/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <linux/pwm.h>
#include "hobot_lpwm_dev.h"
#include "hobot_lpwm_ops.h"
#include "hobot_lpwm_ops_linux.h"

/* LPWM global pwm device struct */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason 8_9_violation
static struct pwm_device *gpwm_dev[LPWM_ID_MAX];

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Get the pointer of lpwm instance by pwm_chip
 * @param[in] *chip: The pointer of pwm_chip
 * @retval 0: Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static inline struct hobot_lpwm_ins *to_hobot_lpwm_ins(const struct pwm_chip *chip)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	return container_of(chip, struct hobot_lpwm_ins, osctx.chip);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Request a lpwm channel
 * @param[in] *chip: The pointer of pwm chip
 * @param[in] *pwm: The pointer of pwm device
 * @retval -EINVAL: The param in is null
 * @retval -EBUSY: Cannot request lpwm when it has been occupied
 * @retval -ENOENT: The device cannot be found by id
 * @data_read glpwm_chip: The global struct to get the address of reg to config
 * @data_updated glpwm_chip: Config the attr in this struct
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_lpwm_request(struct pwm_chip *chip, struct pwm_device *pwm)
{
	struct hobot_lpwm_ins *lpwm = to_hobot_lpwm_ins(chip);
	if (NULL == lpwm) {
		vio_err("%s lpwm null\n", __func__);
		return -EFAULT;
	}
	return lpwm_channel_request(lpwm, pwm->hwpwm, BACKLIGHT);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Free a lpwm channel
 * @param[in] *chip: The pointer of pwm chip
 * @param[in] *pwm: The pointer of pwm device
 * @retval None
 * @data_read glpwm_chip: The global struct to get the address of reg to config
 * @data_updated glpwm_chip: Memset the attr in this struct
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
void hobot_lpwm_free(struct pwm_chip *chip, struct pwm_device *pwm)
{
	struct hobot_lpwm_ins *lpwm = to_hobot_lpwm_ins(chip);
	if (NULL == lpwm) {
		vio_err("%s lpwm null\n", __func__);
		return ;
	}

	if (lpwm->utype != BACKLIGHT) {
		vio_err("[lpwm%d]%s Camsys/Backlight cannot handle the same device \
			 current utype: %d\n", lpwm->dev_idx, __func__, lpwm->utype);
		return ;
	}

	lpwm_channel_free(lpwm, pwm->hwpwm, BACKLIGHT);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Dynamic change duty_time, period of lpwm
 * @param[in] *chip: The pointer of pwm chip
 * @param[in] *pwm: The pointer of pwm device
 * @param[in] *state: The state apply to lpwm
 * @retval -ERANGE: The param out of range
 * @retval -EINVAL: The param in is null
 * @data_read glpwm_chip: The global struct to get the address of reg to config
 * @data_updated glpwm_chip: Updated the attr in the instance
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_lpwm_apply(struct pwm_chip *chip, struct pwm_device *pwm,
				const struct pwm_state *state)
{
	int32_t ret = LPWM_RET_OK;
	uint32_t period, duty, c_id;
	uint64_t period_t, duty_t;
	struct hobot_lpwm_ins *lpwm = to_hobot_lpwm_ins(chip);

	if (lpwm->utype != BACKLIGHT) {
		vio_err("[lpwm%d]%s Camsys/Backlight cannot handle the same device \
			 current utype: %d\n", lpwm->dev_idx, __func__, lpwm->utype);
		return -EFAULT;
	}

	c_id = pwm->hwpwm;

	period_t = state->period;
	duty_t = state->duty_cycle;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	lpwm_check_utype(lpwm, BACKLIGHT);

	period = (uint32_t)div64_u64(period_t, (uint32_t)LPWM_CLK_MUL_FACTOR);
	duty = (uint32_t)div64_u64(duty_t, (uint32_t)LPWM_CLK_MUL_FACTOR);

	if (((uint32_t)(period_t % LPWM_CLK_MUL_FACTOR) >= LPWM_CLK_MUL_FACTOR/2U) &&
		((period + 1U) < LPWM_PERIOD_MAX)){
		period += 1U;
	}

	if (((uint32_t)(duty_t % LPWM_CLK_MUL_FACTOR) >= LPWM_CLK_MUL_FACTOR/2U) &&
		((duty + 1U) < LPWM_HIGH_MAX)){
		duty += 1U;
	}

	if (period == 0U || period > LPWM_PERIOD_MAX) {
		vio_err("[lpwm%d]%s Channel-%d apply fail, period_ns should in (0, 1,000,000,000]ns\n", lpwm->dev_idx, __func__, c_id);
		return -ERANGE;
	}

	if (duty > period || duty > LPWM_HIGH_MAX) {
		vio_err("[lpwm%d]%s Channel-%d apply fail, duty_ns should in [0, 4,095,000|period]ns\n", lpwm->dev_idx, __func__, c_id);
		return -ERANGE;
	}

	/* offset should be set to zero */
	lpwm_offset_config_single(lpwm->base, c_id, 0);
	lpwm_cfg1_config_single(lpwm->base, c_id, period, duty);

	osal_mutex_lock(&lpwm->con_lock);
	lpwm->lpwm_attr[c_id].offset = 0;
	lpwm->lpwm_attr[c_id].period = period;
	lpwm->lpwm_attr[c_id].duty_time = duty;
	osal_mutex_unlock(&lpwm->con_lock);

	if (state->enabled) {
		lpwm_channel_enable_single(lpwm->base, c_id, 1);
		lpwm_sw_trigger(lpwm->base);
	} else {
		lpwm_channel_enable_single(lpwm->base, c_id, 0);
	}

	return ret;
}

/*lpwm chr dev ops*/
static inline struct lpwm_chip_cdev *to_lpwm_chip_cdev(const struct cdev *_cdev)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	return container_of(_cdev, struct lpwm_chip_cdev, chip_cdev);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Lpwm char dev open 
 * @param[in] *pinode: The pointer of inode
 * @param[in] *pfile: The pointer of file
 * @retval 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int lpwm_chip_open(struct inode *pinode, struct file *pfile)
{
	struct lpwm_chip_cdev *lpwm_cdev_p = NULL;

	lpwm_cdev_p = to_lpwm_chip_cdev(pinode->i_cdev);
	pfile->private_data = lpwm_cdev_p;
	vio_info("[lpwm%d]%s Char dev open.\n", lpwm_cdev_p->lpwm->dev_idx, __func__);

	return LPWM_RET_OK;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Lpwm char dev release 
 * @param[in] *pinode: The pointer of inode
 * @param[in] *pfile: The pointer of file
 * @retval 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
int lpwm_chip_release(struct inode *pinode, struct file *pfile)
{
	struct lpwm_chip_cdev *lpwm_cdev_p = NULL;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	lpwm_cdev_p = (struct lpwm_chip_cdev *)pfile->private_data;
	pfile->private_data = NULL;
	vio_info("[lpwm%d]%s Char dev release.\n", lpwm_cdev_p->lpwm->dev_idx, __func__);

	return LPWM_RET_OK;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Lpwm char dev ioctl
 * @param[in] *pfile: The pointer of file
 * @param[in] cmd: The control cmd
 * @param[in] args: The pointer of user data
 * @retval 0:Success <0:Failure
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
long lpwm_chip_ioctl(struct file *pfile, unsigned int cmd, unsigned long args)
{
	int ret = LPWM_RET_OK;
//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	void __user *user_ptr = (void __user *)args;
	struct lpwm_chip_cdev *lpwm_cdev_p = NULL;
	struct hobot_lpwm_ins *lpwm = NULL;
	uint64_t (* get_timestamp_func)(uint32_t) = NULL;
	uint64_t frame_s, frame_e;
	uint32_t channel_id, c_id;
	struct vio_video_ctx vctx = {0};
	vin_attr_ex_t vin_attr = {0};
	struct hobot_lpwm_cdev_config cdev_config = {0};
	struct hobot_lpwm_cdev_chg_config cdev_chg_config = {0};
	struct pwm_device *test_device = NULL;
	char pwm_info[24] = {0};
	struct pwm_state state = {0};
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	lpwm_cdev_p = (struct lpwm_chip_cdev *)pfile->private_data;
	if (NULL != lpwm_cdev_p) {
		lpwm = lpwm_cdev_p->lpwm;
	} else {
		vio_err("%s Ioctl get struct failed\n", __func__);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_violation
	get_timestamp_func = ((struct cim_interface_ops *)
			(lpwm->cim_cops->cops))->cim_get_lpwm_timestamps;

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_INIT_ENABLE:
	{
		if (osal_copy_from_app(&cdev_config, user_ptr, sizeof(cdev_config))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}

		vctx.file = (void *)&cdev_config.channel_id;
		ret = lpwm_init(&vctx, (void *)&cdev_config.config);
		if (ret < 0) {
			vio_err("[lpwm%d]%s Init enable failed\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}
		vio_info("[lpwm%d]%s Request init start done\n", lpwm->dev_idx, __func__);
	}
	break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_DEINIT_DISABLE:
	{
		if (osal_copy_from_app(&channel_id, user_ptr, sizeof(uint32_t))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}
		vctx.file = (void *)&channel_id;

		ret = lpwm_close(&vctx);
		if (ret < 0) {
			vio_err("[lpwm%d]%s Close disable failed\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}
		vio_info("[lpwm%d]%s Free deinit stop done\n", lpwm->dev_idx, __func__);
	}
	break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_GET_STATE:
	{
		if (osal_copy_from_app(&cdev_config, user_ptr, sizeof(cdev_config))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}

		vctx.file = (void *)&cdev_config.channel_id;
		ret = lpwm_get_attr(&vctx, (void *)&cdev_config.config);
		if (ret < 0) {
			vio_err("[lpwm%d]%s Get state failed\n", lpwm->dev_idx, __func__);
		}

		if (osal_copy_to_app(user_ptr, &cdev_config, sizeof(cdev_config))) {
			vio_err("[lpwm%d]%s Copy to user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}
		vio_info("[lpwm%d]%s Get state done\n", lpwm->dev_idx, __func__);
		
	}
	break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_CHANGE_CONFIG:
	{
		if (osal_copy_from_app(&cdev_chg_config, user_ptr, sizeof(cdev_chg_config))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}

		memcpy(&vin_attr.dynamic_fps_attr, &cdev_chg_config.config, sizeof(lpwm_dynamic_fps_t));
		vctx.file = (void *)&cdev_chg_config.channel_id;
		ret = lpwm_change_attr(&vctx, (void *)&vin_attr);
		if (ret < 0) {
			vio_err("[lpwm%d]%s Change config failed\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}
		vio_info("[lpwm%d]%s Change config done\n", lpwm->dev_idx, __func__);
	}
	break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_RST:
	{
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
		channel_id = LPWM_TO_CHANNELID(lpwm->dev_idx, 0U);
		vctx.file = (void *)&channel_id;

		ret = lpwm_reset(&vctx);
		if (ret < 0) {
			vio_err("[lpwm%d]%s Reset failed\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}
		vio_info("[lpwm%d]%s Reset success\n", lpwm->dev_idx, __func__);
	}
	break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_PWM_REQUEST:
	{
		if (osal_copy_from_app(&channel_id, user_ptr, sizeof(uint32_t))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}
		if (channel_id >= LPWM_ID_MAX) {
			vio_err("[lpwm%d]%s Request id exceed 16\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}

		snprintf(pwm_info, sizeof(pwm_info), "lpwm_test_%d", channel_id);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		test_device = pwm_request(channel_id, pwm_info);
		if (IS_ERR(test_device)) {
			vio_err("[lpwm%d]%s PWM request fail\n", lpwm->dev_idx, __func__);
			return -ENODEV;
		}

		gpwm_dev[channel_id] = test_device;
	}
	break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_PWM_FREE:
	{
		if (osal_copy_from_app(&channel_id, user_ptr, sizeof(uint32_t))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}
		if (channel_id >= LPWM_ID_MAX) {
			vio_err("[lpwm%d]%s Request id exceed 16\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}
		if (NULL == gpwm_dev[channel_id]) {
			vio_err("[lpwm%d]%s gpwm_dev null\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}
		pwm_free(gpwm_dev[channel_id]);
		gpwm_dev[channel_id] = NULL;
	}
	break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_PWM_APPLY:
	{
		if (osal_copy_from_app(&cdev_config, user_ptr, sizeof(cdev_config))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}
		c_id = COR_ID(cdev_config.channel_id);

		state.duty_cycle = cdev_config.config.lpwm_chn_attr[c_id].duty_time;
		state.period = cdev_config.config.lpwm_chn_attr[c_id].period;
		if (cdev_config.config.lpwm_chn_attr[c_id].offset)
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			state.enabled = true;
		else
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			state.enabled = false;

		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		if (NULL == gpwm_dev[cdev_config.channel_id]) {
			vio_err("[lpwm%d]%s gpwm_dev null\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}

		ret = pwm_apply_state(gpwm_dev[cdev_config.channel_id], &state);
		if (ret < 0) {
			vio_err("[lpwm%d]%s apply state failed\n", lpwm->dev_idx, __func__);
			return -EINVAL;
		}
		vio_info("[lpwm%d]%s Apply state done\n", lpwm->dev_idx, __func__);
	}
	break;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_03
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_03
	case LPWM_CDEV_SIGNAL_CHECK:
	{
		if (osal_copy_from_app(&channel_id, user_ptr, sizeof(uint32_t))) {
			vio_err("[lpwm%d]%s Copy from user fail\n", lpwm->dev_idx, __func__);
			return -EFAULT;
		}
		frame_s = get_timestamp_func(channel_id);
		msleep(40u);
		frame_e = get_timestamp_func(channel_id);
		if (frame_s != frame_e && frame_s != 0U && frame_e != 0U)
			ret = LPWM_RET_OK;
		else
			ret = -EFAULT;
	}
	break;
	default:
	{
		vio_err("[lpwm%d]%s Recognize cmd error\n", lpwm->dev_idx, __func__);
		ret = -EINVAL;
	}
	break;
	}

	return ret;
}
