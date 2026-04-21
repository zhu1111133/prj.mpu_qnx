
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 */

/**
 * @file hobot_deserial_dev_qnx.c
 *
 * @NO{S10E02C11}
 * @ASIL{B}
 */

#include "osal.h"
#include "hobot_sensor_ops.h"
#include "camera_dev.h"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t sensor_device_unblock(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user;
	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	osal_mutex_lock(&p_user->ops_mutex);
	sensor_ev_cancel(sen);
	osal_mutex_unlock(&p_user->ops_mutex);

	return 0;
}

int sensor_fop_unblock(struct inode *pinode, struct file *pfile)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct sensor_device_s *sen = (struct sensor_device_s *)pfile->private_data;
	ret = sensor_device_unblock(sen);
	return ret;
}

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief hobot sensor driver init thread
 *
 * @param[in] arg: thread data
 *
 * @return (void *)0
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int hobot_sensor_init(void)
{
	int32_t ret;
	ret = hobot_sensor_module_init();
	if (ret < 0)
		sen_info(NULL, "sensor init error %d\n", ret);
	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void hobot_sensor_exit(void)
{
	hobot_sensor_module_exit();
}


