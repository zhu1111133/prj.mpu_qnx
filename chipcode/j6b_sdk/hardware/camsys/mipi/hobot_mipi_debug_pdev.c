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
 * @file hobot_mipi_debug_pdev.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#define osdev_pre	"[DEBUG][PHY]"



#include "hobot_mipi_phy.h"
#include "hobot_mipi_phy_ops.h"
#include "hobot_mipi_csi.h"
#include "hobot_mipi_debug.h"

/**
 * @var g_dpdevs
 * the struct array of debug devices.
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
struct mipi_dpdev_s g_dpdevs;

static int32_t hobot_mipi_phy_regs_show(struct seq_file *s, void *unused)
{
	seq_printf(s, "%s for reg control %pK\n",
			MIPI_PHY_DNAME, unused);
	return 0;
}

static int32_t hobot_mipi_phy_regs_open(struct inode *inodeptr, struct file *fileptr)
{
	return single_open(fileptr, hobot_mipi_phy_regs_show, inodeptr->i_private);
}

static mipi_ioc_ret_t hobot_mipi_phy_regs_ioctl(struct file *fileptr, uint32_t cmd, mipi_ioc_arg_t arg)
{
	int32_t ret = -ENODEV;

	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->ioctl != NULL))
		ret = g_dpdevs.ops->ioctl(cmd, arg);

	return ret;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
const struct file_operations hobot_mipi_phy_regs_fops = {
	.owner		= THIS_MODULE,
	.open		= hobot_mipi_phy_regs_open,
	.read		= seq_read,
	.llseek		= seq_lseek,
	.release	= single_release,
	.unlocked_ioctl = hobot_mipi_phy_regs_ioctl,
	.compat_ioctl = hobot_mipi_phy_regs_ioctl,
};

/* sysfs show for mipi phy devices' param/ */
static ssize_t mipi_phy_param_show(struct device *dev,/* PRQA S 3673 */ /* linux cb func */
		struct device_attribute *attr, char *buf)
{
	int32_t ret = -ENODEV;
	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->sys != NULL))
		ret = g_dpdevs.ops->sys(MIPI_PHY_SYS_PARAM, MIPI_SYS_SHOW,
			attr->attr.name, buf, PAGE_SIZE);
	return ret;
}

/* sysfs store for mipi phy devices' param/ */
static ssize_t mipi_phy_param_store(struct device *dev,/* PRQA S 3673 */ /* linux cb func */
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = -ENODEV;
	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->sys != NULL))
		ret = g_dpdevs.ops->sys(MIPI_PHY_SYS_PARAM, MIPI_SYS_STORE,
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			attr->attr.name, (char *)buf, count);
	return ret;
}

/* sysfs for mipi phy devices' param */
/* PRQA S ALL ++ */ /* linux macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dbg_value, (S_IWUSR | S_IRUGO), mipi_phy_param_show, mipi_phy_param_store);
/* PRQA S ALL -- */

static struct attribute *param_attr[] = {
	&dev_attr_dbg_value.attr,
	NULL,
};

static const struct attribute_group param_attr_group = {
	.name = __stringify(param),
	.attrs = param_attr,
};

/* sysfs show for mipi phy devices' status/info */
static ssize_t mipi_phy_status_info_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int32_t ret = -ENODEV;
	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->sys != NULL))
		ret = g_dpdevs.ops->sys(MIPI_PHY_SYS_STATUS_INFO, MIPI_SYS_SHOW,
			attr->attr.name, buf, PAGE_SIZE);
	return ret;
}

/* sysfs show for mipi phy devices' status/host */
static ssize_t mipi_phy_status_host_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int32_t ret = -ENODEV;
	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->sys != NULL))
		ret = g_dpdevs.ops->sys(MIPI_PHY_SYS_STATUS_HOST, MIPI_SYS_SHOW,
			attr->attr.name, buf, PAGE_SIZE);
	return ret;
}

/* sysfs show for mipi phy devices' status/regs */
static ssize_t mipi_phy_status_regs_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int32_t ret = -ENODEV;
	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->sys != NULL))
		ret = g_dpdevs.ops->sys(MIPI_PHY_SYS_STATUS_REGS, MIPI_SYS_SHOW,
			attr->attr.name, buf, PAGE_SIZE);
	return ret;
}

/* sysfs attr for mipi phy devices' status */
/* PRQA S ALL ++ */ /* linux macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(info, S_IRUGO, mipi_phy_status_info_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(host, S_IRUGO, mipi_phy_status_host_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(regs, S_IRUGO, mipi_phy_status_regs_show, NULL);
/* PRQA S ALL -- */

static struct attribute *status_attr[] = {
	&dev_attr_info.attr,
	&dev_attr_host.attr,
	&dev_attr_regs.attr,
	NULL,
};

static const struct attribute_group status_attr_group = {
	.name = __stringify(status),
	.attrs = status_attr,
};

#ifndef CONFIG_FAULT_INJECTION_ATTR
/* sysfs show for mipi phy devices' fault_injection */
static ssize_t mipi_phy_fault_injection_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int32_t ret = -ENODEV;
	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->sys != NULL))
		ret = g_dpdevs.ops->sys(MIPI_PHY_SYS_FAULT_INJECT, MIPI_SYS_SHOW,
			attr->attr.name, buf, PAGE_SIZE);
	return ret;
}

/* sysfs store for mipi phy devices' fault_injection */
static ssize_t mipi_phy_fault_injection_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = -ENODEV;
	if ((g_dpdevs.ops != NULL) && (g_dpdevs.ops->sys != NULL))
		ret = g_dpdevs.ops->sys(MIPI_PHY_SYS_FAULT_INJECT, MIPI_SYS_STORE,
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
			attr->attr.name, (char *)buf, count);
	return ret;
}

/* sysfs for mipi phy devices' fault_injection */
/* PRQA S ALL ++ */ /* linux macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(fault_injection, (S_IWUSR | S_IRUGO), mipi_phy_fault_injection_show, mipi_phy_fault_injection_store);
/* PRQA S ALL -- */

static struct attribute *fault_injection_attr[] = {
	&dev_attr_fault_injection.attr,
	NULL,
};

static const struct attribute_group fault_injection_attr_group = {
	.name = __stringify(fault_inject),
	.attrs = fault_injection_attr,
};
#endif

/* sysfs attr groups */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
const struct attribute_group *phy_attr_groups[] = {
	&param_attr_group,
	&status_attr_group,
#ifndef CONFIG_FAULT_INJECTION_ATTR
	&fault_injection_attr_group,
#endif
	NULL,
};
