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


/**
 * @NO{S10E02C11}
 * @ASIL{B}
 * @brief camera deserial status info show of sysfs
 *
 * @param[in] dev: the deserial device struct
 * @param[in] attr: the sysfs attr struct
 * @param[out] buf: the buffer to show string store
 *
 * @return >=0:Success-string length, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t deserial_status_info_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct deserial_device_s *des = deserial_dev_by_device(dev);
	return deserial_device_status_info_show(des, buf);
}

/**
 * @NO{S10E02C11}
 * @ASIL{B}
 * @brief camera deserial status cfg show of sysfs
 *
 * @param[in] dev: the deserial device struct
 * @param[in] attr: the sysfs attr struct
 * @param[out] buf: the buffer to show string store
 *
 * @return >=0:Success-string length, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t deserial_status_cfg_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct deserial_device_s *des = deserial_dev_by_device(dev);
	return deserial_device_status_cfg_show(des, buf);
}

/**
 * @NO{S10E02C11}
 * @ASIL{B}
 * @brief camera deserial status regs show of sysfs
 *
 * @param[in] dev: the deserial device struct
 * @param[in] attr: the sysfs attr struct
 * @param[out] buf: the buffer to show string store
 *
 * @return >=0:Success-string length, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t deserial_status_regs_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct deserial_device_s *des = deserial_dev_by_device(dev);
	return deserial_device_status_regs_show(des, buf);
}

/**
 * @NO{S10E02C11}
 * @ASIL{B}
 * @brief camera deserial status user show of sysfs
 *
 * @param[in] dev: the deserial device struct
 * @param[in] attr: the sysfs attr struct
 * @param[out] buf: the buffer to show string store
 *
 * @return >=0:Success-string length, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t deserial_status_user_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct deserial_device_s *des = deserial_dev_by_device(dev);
	return deserial_device_status_user_show(des, buf);
}

/**
 * @NO{S10E02C11}
 * @ASIL{B}
 * @brief camera deserial param show of sysfs
 *
 * @param[in] dev: the deserial device struct
 * @param[in] attr: the sysfs attr struct
 * @param[out] buf: the buffer to show string store
 *
 * @return >=0:Success-string length, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t deserial_param_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct deserial_device_s *des = deserial_dev_by_device(dev);
	return deserial_device_param_show(des, attr->attr.name, buf);
}

/**
 * @NO{S10E02C11}
 * @ASIL{B}
 * @brief camera deserial param store of sysfs
 *
 * @param[in] dev: the deserial device struct
 * @param[in] attr: the sysfs attr struct
 * @param[in] buf: the buffer to store string
 * @param[in] count: the buffer string length
 *
 * @return >0:Success-the count, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t deserial_param_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	struct deserial_device_s *des = deserial_dev_by_device(dev);
	return deserial_device_param_store(des, attr->attr.name, buf, (int32_t)count);
}

	/* sysfs attr for deserial devices' status */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static DEVICE_ATTR(info, S_IRUGO, deserial_status_info_show, NULL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static DEVICE_ATTR(cfg, S_IRUGO, deserial_status_cfg_show, NULL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static DEVICE_ATTR(regs, S_IRUGO, deserial_status_regs_show, NULL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static DEVICE_ATTR(user, S_IRUGO, deserial_status_user_show, NULL);

	static struct attribute *status_attr[] = {
		&dev_attr_info.attr,
		&dev_attr_cfg.attr,
		&dev_attr_regs.attr,
		&dev_attr_user.attr,
		NULL,
	};

	static const struct attribute_group status_attr_group = {
		.name = __stringify(status),
		.attrs = status_attr,
	};

	/* sysfs for deserial devices' param */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static DEVICE_ATTR(op_timeout_ms, (S_IWUSR | S_IRUGO), deserial_param_show, deserial_param_store);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	static DEVICE_ATTR(op_retry_max, (S_IWUSR | S_IRUGO), deserial_param_show, deserial_param_store);

	static struct attribute *param_attr[] = {
		&dev_attr_op_timeout_ms.attr,
		&dev_attr_op_retry_max.attr,
		NULL,
	};

	static const struct attribute_group param_attr_group = {
		.name = __stringify(param),
		.attrs = param_attr,
	};

	/* sysfs attr groups */
	//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_01
	const struct attribute_group *deserial_attr_groups[] = {
		&param_attr_group,
		&status_attr_group,
		NULL,
	};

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
