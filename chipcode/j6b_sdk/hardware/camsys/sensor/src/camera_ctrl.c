/*   Copyright (C) 2018 Horizon Inc.
 *
 *    This program is free software; you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation; either version 2 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 */

/**
 * @file camera_ctrl.c
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#define osdev_pre	"[CTRL]"

#include "camera_dev.h"
#include "camera_ctrl.h"
#include "camera_subdev.h"
#include "hobot_sensor_ops.h"

static camera_ctrlmod_s *camera_ctrl;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static sensor_ctrl_info_t sensor_info[CAMERA_TOTAL_NUMBER];
static sensor_ctrl_info_t sensor_info_b[CAMERA_TOTAL_NUMBER];
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct sensor_version_info_s camera_ctrl_ver = {
	SENSOR_CTRL_VER_MAJOR, SENSOR_CTRL_VER_MINOR,
};

static osal_waitqueue_t sensor_update[CAMERA_TOTAL_NUMBER];
static volatile uint64_t update_flag[CAMERA_TOTAL_NUMBER];

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
void set_sensor_aexp_info(uint32_t chn, void *ptr)
{
	struct sensor_device_s *sen = sensor_dev_get(chn);
	struct os_dev *dev = (sen != NULL) ? &sen->osdev : NULL;

	if ((ptr != NULL) && (chn < CAMERA_TOTAL_NUMBER)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		sensor_priv_t *data = (sensor_priv_t *)ptr;
		sensor_ctrl_info_t *ae_data = &sensor_info[chn];
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (osal_test_bit((int32_t)CTRL_BUF_SELECT_FLAG, &update_flag[chn]) != CTRL_BUF_PING) {
			ae_data = &sensor_info_b[chn];
		}

		ae_data->gain_num = data->gain_num;
		memcpy(ae_data->gain_buf, data->gain_buf, sizeof(ae_data->gain_buf));
		ae_data->dgain_num = data->dgain_num;
		memcpy(ae_data->dgain_buf, data->dgain_buf, sizeof(ae_data->dgain_buf));
		ae_data->en_dgain = data->en_dgain;
		ae_data->line_num = data->line_num;
		memcpy(ae_data->line_buf, data->line_buf, sizeof(ae_data->line_buf));
		ae_data->rgain = data->rgain;
		ae_data->bgain = data->bgain;
		ae_data->grgain = data->grgain;
		ae_data->gbgain = data->gbgain;
		ae_data->color_temper = data->temper;
		ae_data->mode = data->mode;
		ae_data->port = chn;
		if (ae_data->id != 0U) {
			sen_debug(dev,"%s ctrl %d over write\n", __func__, ae_data->id);
			sensor_frame_2a_record(sen, (uint32_t)SENSOR_F2AS_UPDATE_WARN);
		}
		ae_data->id = data->id;
	}
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera sensor control wait updata and wakeup
 *
 * @param[in] chn: sensor port index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int sensor_ctrl_completion_wait(struct sensor_device_s *sen)
{
	struct os_dev *dev = NULL;
	struct sensor_param_s *pa;
	int32_t td = 0;
	uint32_t chn;
	int ret = 0;
	int32_t ctrl_timeout_ms;

	if (sen == NULL) {
		sen_err(dev, "ctrl wait sen NULL error\n");
		return -1;
	}
	chn = sen->port;
	dev = &sen->osdev;
	pa = &sen->param;
	ctrl_timeout_ms = pa->ctrl_timeout_ms;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10_4_04
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	td = osal_wait_event_interruptible_timeout(sensor_update[chn],
		osal_test_bit((int32_t)CTRL_FS_FLAG, &update_flag[chn]), ctrl_timeout_ms);/*PRQA S 2996,4434,4460*/
	if (td == 0) {
		sen_debug(dev, "ctrl wait trigger %dms timeout\n", ctrl_timeout_ms);
		ret = -1;
	} else if (td < 0) {
		sen_debug(dev, "ctrl wait trigger signal wake %d\n", td);
		ret = td;
	} else {
		osal_clear_bit((int32_t)CTRL_FS_FLAG, &update_flag[chn]);
		osal_clear_bit((int32_t)CTRL_DATA_FLAG, &update_flag[chn]);
	}

	return ret;
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera sensor control done and sync result
 *
 * @param[in] res: sensor ctrl result struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int sensor_ctrl_set_result(sensor_ctrl_result_t *res)
{
	struct sensor_device_s *sen;
	struct os_dev *dev;
	int32_t check;

	if (res == NULL)
		return -1;
	sen = sensor_dev_get(res->port);
	if (sen == NULL)
		return -1;
	dev = &sen->osdev;

	if (res->result == 0) {
		check = sensor_frame_2a_check(sen, res->id);
		sensor_frame_2a_record(sen, (uint32_t)SENSOR_F2AS_DONE);
		if (check < 0) {
			sen_warn(dev, "%s ops 0x%x ctrl %d frame out warn\n",
				__func__, res->ops, res->id);
			sensor_frame_2a_record(sen, (uint32_t)SENSOR_F2AS_DONE_WARN);
		} else {
			sen_debug(dev, "%s ops 0x%x ctrl %d\n",
				__func__, res->ops, res->id);
		}
	} else {
		sen_warn(dev, "%s ops 0x%x ctrl %d result %d\n",
			__func__, res->ops, res->id, res->result);
	}

	return 0;
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera sensor control wakeup the thread waited
 *
 * @param[in] chn: sensor port index
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
void sensor_ctrl_wakeup(uint32_t chn)
{
	struct sensor_device_s *sen;
	struct os_dev *dev;

	sen = sensor_dev_get(chn);
	if (sen == NULL)
		return;
	dev = &sen->osdev;

	if (osal_test_bit((int32_t)CTRL_DATA_FLAG, &update_flag[chn])) {
		osal_set_bit((int32_t)CTRL_FS_FLAG, &update_flag[chn]);
	} else if ((sensor_info[chn].gain_num != 0U) || (sensor_info[chn].line_num != 0U)) {
		sen_debug(dev, "%s wakup %d without data\n",
			__func__, sensor_frame_count_get(sen, SENSOR_FTYPE_FS));
	} else {
		//no jobs
	}
	osal_wake_up(&sensor_update[chn]);
}

void sensor_ctrl_wakeup_flag(uint32_t chn)
{
	osal_set_bit((int32_t)CTRL_DATA_FLAG, &update_flag[chn]);
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera ctrl driver file operation: open
 *
 * @param[in] pinode: file node point
 * @param[in] pfile: file point
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int camera_ctrl_fop_open(struct inode *pinode, struct file *pfile)
{
	if (camera_ctrl == NULL) {
		sen_err(NULL, "[%s:%d] camera_fop_open failed, because param is NULL\n", __func__, __LINE__);
		return -EFAULT;
	}

	if (camera_ctrl->user_num == 0u) {
		memset(&sensor_info, 0, sizeof(sensor_info));
		memset(&sensor_info_b, 0, sizeof(sensor_info_b));
	}

	camera_ctrl->user_num++;
	pfile->private_data = camera_ctrl;
	sen_debug(NULL, "camera_fop_open success %d\n", __LINE__);/*PRQA S 0685,1294*/
	return 0;
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera ctrl driver file operation: release
 *
 * @param[in] pinode: file node point
 * @param[in] pfile: file point
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int camera_ctrl_fop_release(struct inode *pinode, struct file *pfile)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	camera_ctrlmod_s *camera_cdev = (camera_ctrlmod_s *)pfile->private_data;

	if (camera_cdev == NULL) {
		sen_err(NULL, "[%s:%d] camera_fop_release failed, because param is NULL\n", __func__, __LINE__);
		return -EFAULT;
	}

	camera_cdev->user_num--;
	// pfile->private_data = NULL;
	sen_debug(NULL, "camera_fop_release success %d\n", __LINE__);/*PRQA S 0685,1294*/
	return 0;
}


/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera ctrl driver file operation: ioctl
 *
 * @param[in] pfile: file point
 * @param[in] cmd: ioctl cmd
 * @param[in] arg: ioctl arg
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
// coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static long camera_ctrl_fop_ioctl(struct file *pfile, unsigned int cmd,
			unsigned long arg)
{
	int ret = 0;
	uint32_t chn = 0;
	uint32_t trigger_ok = 1U;
	sensor_ctrl_result_t res;
	struct os_dev *dev = NULL;
	struct sensor_device_s *sen;

	switch(cmd) {
		case SENSOR_CTRL_INFO_SYNC:/*PRQA S 0591*/
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			if (osal_copy_from_app((void *)&chn, (void __user *)arg, sizeof(uint32_t))) {
				sen_err(dev, "copy chn is err\n");
				ret = -EIO;
			} else {
				sen = sensor_dev_get(chn);
				dev = (sen != NULL) ? &sen->osdev : NULL;
				/* set ctrl_mode to user */
				sensor_ctrl_mode_set(sen, (uint32_t)SENSOR_CTRLM_USER);
				ret = sensor_ctrl_completion_wait(sen);
				if (ret == 0) {
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
					//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
					if (osal_test_bit((int32_t)CTRL_BUF_SELECT_FLAG, &update_flag[chn]) == CTRL_BUF_PING) {
						//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
						if (osal_copy_to_app((void __user *)arg, (void *)(&sensor_info[chn]),
								sizeof(sensor_ctrl_info_t))) {
							sen_err(dev, "copy info is err\n");
							ret = -EIO;
						}
						trigger_ok = sensor_info[chn].id;
						if (trigger_ok == 0U)
							sen_debug(dev, "%s ctrl info duplicate\n", __func__);
						else
							sensor_info[chn].id = 0U;
						osal_set_bit((int32_t)CTRL_BUF_SELECT_FLAG, &update_flag[chn]);
					} else {
						//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
						if (osal_copy_to_app((void __user *)arg, (void *)(&sensor_info_b[chn]),
								sizeof(sensor_ctrl_info_t))) {
							sen_err(dev, "copy info_b is err\n");
							ret = -EIO;
						}
						trigger_ok = sensor_info_b[chn].id;
						if (trigger_ok == 0U)
							sen_debug(dev, "%s ctrl info duplicate\n", __func__);
						else
							sensor_info_b[chn].id = 0U;
						osal_clear_bit((int32_t)CTRL_BUF_SELECT_FLAG, &update_flag[chn]);
					}
					if  (ret == 0) {
						sensor_frame_2a_record(sen, (uint32_t)SENSOR_F2AS_TRIGGER);
						if (trigger_ok != 0U)
							sensor_frame_2a_record(sen, (uint32_t)SENSOR_F2AS_TRIGGER_WARN);
					}
				}
			}
			break;
		case SENSOR_CTRL_RESULT:
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			if (osal_copy_from_app((void *)&res, (void __user *)arg, sizeof(sensor_ctrl_result_t))) {
				sen_err(dev, "copy result is err\n");
				ret = -EIO;
			} else {
				ret = sensor_ctrl_set_result(&res);
			}
			break;
		case SENSOR_CTRL_GET_VERSION:
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			if (osal_copy_to_app((void __user *)arg, (void *)&camera_ctrl_ver, sizeof(camera_ctrl_ver))) {
				sen_err(dev, "sensor iq version to user error\n");
				ret = -EIO;
			}
			break;
		default:
			sen_err(dev, "ioctl cmd is err\n");
			ret = -EINVAL;
			break;
	}

	return ret;
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera ctrl device register and init
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int camera_ctrl_init(void)
{
	int ret = 0;
	uint32_t i = 0u;

	static const struct file_operations camera_ctrl_fops = {
		.owner = THIS_MODULE,
		.open = camera_ctrl_fop_open,
		.release = camera_ctrl_fop_release,
		.unlocked_ioctl = camera_ctrl_fop_ioctl,
		.compat_ioctl = camera_ctrl_fop_ioctl,
	};

	for (i = 0u; i < CAMERA_TOTAL_NUMBER; i++) {
		update_flag[i] = 0u;
		osal_waitqueue_init(&sensor_update[i]);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_03
	camera_ctrl = (camera_ctrlmod_s *)osal_kmalloc(sizeof(camera_ctrlmod_s), OSAL_KMALLOC_ATOMIC);
	if (camera_ctrl == NULL) {
		sen_err(NULL, "[%s:%d] kmalloc failed\n", __func__, __LINE__);
		return -ENOMEM;
	}
	memset(camera_ctrl, 0, sizeof(camera_ctrlmod_s));
	(void)snprintf(camera_ctrl->name, CTRL_DEVNAME_LEN, "sensor_ctrl");
	camera_ctrl->camera_chardev.name = camera_ctrl->name;
	camera_ctrl->camera_chardev.minor = MISC_DYNAMIC_MINOR;
	camera_ctrl->camera_chardev.fops = &camera_ctrl_fops;

	ret = misc_register(&camera_ctrl->camera_chardev);
	if (ret) {
		sen_err(NULL, "register failed, err %d\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto register_err;
	}
	camera_ctrl->dev_minor_id = camera_ctrl->camera_chardev.minor;
	sen_debug(NULL, "%s v%u.%u register success\n",
		camera_ctrl->name,
		camera_ctrl_ver.major, camera_ctrl_ver.minor);/*PRQA S 0685,1294*/
	return ret;

register_err:
	osal_kfree(camera_ctrl);
	return ret;
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera ctrl device deregister and exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_ctrl_exit(void)
{
	misc_deregister(&camera_ctrl->camera_chardev);
	osal_kfree(camera_ctrl);
	camera_ctrl = NULL;
	sen_debug(NULL, "camera_ctrl_exit success\n");/*PRQA S 0685,1294*/
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera ctrl driver exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_ctrldev_exit(void)
{
	camera_ctrl_exit();
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief camera ctrl driver init
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int camera_ctrldev_init(void)
{
	int ret = 0;

	ret = camera_ctrl_init();
	if (ret < 0) {
		sen_err(NULL, "[%s:%d] camera_ctrl_init is failed\n", __func__, __LINE__);
	}

	return ret;
}

MODULE_AUTHOR("Horizon Inc.");
MODULE_DESCRIPTION("camera_ctrl dev of J5");
MODULE_LICENSE("GPL");

