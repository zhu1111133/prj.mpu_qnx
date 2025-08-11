/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_deserial_dev_qnx.c
 *
 * @NO{S10E02C11}
 * @ASIL{B}
 */

#include "hobot_deserial_ops.h"

static int32_t deserial_device_unblock(struct deserial_device_s *des)
{
	struct deserial_user_s *p_user;
	if (des == NULL)
		return -ENODEV;
	p_user = &des->muser;
	osal_mutex_lock(&p_user->ops_mutex);
	deserial_op_cancel(des);
	osal_mutex_unlock(&p_user->ops_mutex);

	return 0;
}

int deserial_fop_unblock(struct inode *pinode, struct file *pfile)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct deserial_device_s *des = (struct deserial_device_s *)pfile->private_data;
	ret = deserial_device_unblock(des);
	return ret;
}

/**
 * @NO{S10E02C11}
 * @ASIL{B}
 * @brief camera deserial driver init thread
 *
 * @param[in] arg: thread data
 *
 * @return (void *)0:Success, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_01
int hobot_deserial_init(void)
{
	int32_t ret;
	ret = hobot_deserial_module_init();
	if (ret < 0) {
		des_err(NULL, "%s failed\n", __func__);
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void hobot_deserial_exit(void)
{
	hobot_deserial_module_exit();
}
