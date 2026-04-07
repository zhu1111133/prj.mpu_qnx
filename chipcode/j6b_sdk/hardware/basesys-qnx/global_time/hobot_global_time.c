/*
 * Copyright (C) 2018-2020 Horizon Robotics Co., Ltd.
 *
 * hobot_global_time.c
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 */

#include "osal.h"
#include "qnx_cdev.h"
#include "hobot_global_time.h"
#include "osal_log_ctx.h"

#define TIME_SYNC_NUM 3

static int shm_fd;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct qnx_cdev global_time_cdev;

struct hb_systime {
	uint32_t globaltime;
	uint32_t phc_index;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],   ## violation reason SYSSW_V_8.7_02
} *g_systime;

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
long simple_strtol(const char *cp, char **endp, unsigned int base);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void __iomem *hw_ts_sel_reg = NULL;
static void __iomem *gmac_index_sel_reg = NULL;

/*set CIM hw ts type to be rtc or gmac*/
static void hb_set_hwts_src(int32_t index){
    uint32_t val;
    if((int32_t)GLOBAL_TIME_RTC == index)
    {
        /*select RTC to be hw timestamp src of CIM*/
        val = readl(hw_ts_sel_reg);
        val &= ~0x1U;
        writel(val, hw_ts_sel_reg);
    }
    else if ((int32_t)GLOBAL_TIME_PHC == index)
    {
        /*select gmac phc to be hw timestamp src of CIM*/
        val = readl(hw_ts_sel_reg);
        val |= 0x1U;
        writel(val, hw_ts_sel_reg);
    }
    else
    {
        ; /*do nothing*/
    }
}

/*set gmac index. range:0~1*/
static void hb_set_gmac_index(int32_t index){
    uint32_t val;
    if(index > 1)/*gmac:0~1*/
    {
        return;
    }
    val = readl(gmac_index_sel_reg);
    val &= ~0x1U;
    val |= ((uint32_t)index & 0x1U);
    writel(val, gmac_index_sel_reg);
}
#endif

static int32_t hobot_get_global_time_type(uint32_t *global_time_type)
{
	if (g_systime == NULL)
		return -1;
	*global_time_type = g_systime->globaltime;

	return 0;
}

static int32_t hobot_get_phc_index(uint32_t *phc_index)
{
	if (g_systime == NULL)
		return -1;
	*phc_index = g_systime->phc_index;

	return 0;
}

static ssize_t hb_globaltime_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_systime *systime = (struct hb_systime *)dev_get_drvdata(dev);
	return sprintf(buf, "%d\n", systime->globaltime);
}

static ssize_t hb_globaltime_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_systime *systime = (struct hb_systime *)dev_get_drvdata(dev);

	if (count > (size_t)0) {
		int32_t val = (int32_t)simple_strtol(buf, NULL, 10);
		if (val >= (int32_t)0 && val < (int32_t)GLOBAL_TIME_NUM) {
			systime->globaltime = (uint32_t)val;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			if ((int32_t)GLOBAL_TIME_PHC == val || (int32_t)GLOBAL_TIME_RTC == val){
			    hb_set_hwts_src(val);
			}
#endif
			osal_pr_info("set globaltime:%d\n", val);
		} else {
			osal_pr_err("globaltime value invalid\n");
		}
	}
	return (ssize_t)count;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(globaltime, S_IRUGO | S_IWUSR, hb_globaltime_show,
			hb_globaltime_store);

static ssize_t hb_phcindex_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_systime *systime = (struct hb_systime *)dev_get_drvdata(dev);
	return sprintf(buf, "%d\n", systime->phc_index);
}

static ssize_t hb_phcindex_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_systime *systime = (struct hb_systime *)dev_get_drvdata(dev);

	if (count > (size_t)0) {
		int32_t val = (int32_t)simple_strtol(buf, NULL, 10);
		if (val >= (int32_t)0) {
			systime->phc_index = (uint32_t)val;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			hb_set_gmac_index(val);
#endif
			osal_pr_info("set phc index:%d\n", val);
		} else {
			osal_pr_err("phc index value invalid\n");
		}
	}
	return (ssize_t)count;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static DEVICE_ATTR(phcindex, S_IRUGO | S_IWUSR, hb_phcindex_show,
			hb_phcindex_store);

static struct attribute *hb_globaltime_dev_attrs[] = {
	&dev_attr_globaltime.attr,
	&dev_attr_phcindex.attr,
	NULL,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct attribute_group hb_globaltime_dev_attgrp = {
	.name = NULL,
	.attrs = hb_globaltime_dev_attrs,
};

static int32_t hobot_global_time_open(struct inode *inodep, struct file *filp)
{
	return 0;
}

static int32_t hobot_global_time_close(struct inode *inodep, struct file *filp)
{
    return 0;
}

static long hobot_global_time_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	int32_t ret;
	uint32_t global_time_type = 0;
	uint32_t phc_index = 0;
	uint64_t share_handle;

	switch (cmd) {
	case GLOBALTIME_IOC_GET_TIME_TYPE:
	    ret = hobot_get_global_time_type(&global_time_type);
	    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_to_user((void __user *)args, (void *)&global_time_type, sizeof(global_time_type)))
			ret = -EFAULT;
	    break;

	case GLOBALTIME_IOC_GET_PHC_INDEX:
	    ret = hobot_get_phc_index(&phc_index);
	    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_to_user((void __user *)args, (void *)&phc_index, sizeof(phc_index)))
			ret = -EFAULT;
	    break;

	case GLOBALTIME_IOC_MAP_SHARED:
	    ret = shm_create_handle(shm_fd, filp->peer_pid, O_RDWR, &share_handle, 0);
	    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (copy_to_user((void __user *)args, (void *)&share_handle, sizeof(share_handle)))
			ret = -EFAULT;
	    break;

	default:
	    osal_pr_err("Error ioctl cmd %d\n", cmd);
		return -EFAULT;
	}

	return ret;
}

static long hobot_global_time_unlocked_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	return hobot_global_time_ioctl(filp, cmd, args);
}

/* global_time file operations */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = hobot_global_time_open,
	.release = hobot_global_time_close,
	.unlocked_ioctl = hobot_global_time_unlocked_ioctl,
	.compat_ioctl = hobot_global_time_ioctl,
};

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t hb_globaltime_probe(struct platform_device *pdev)
{
	struct hb_systime *systime;
	uint32_t globaltime;
	uint32_t phc_index;
	int32_t ret;
	struct device_node *np = pdev->dev.of_node;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	struct resource *res;
#endif

	osal_pr_info("Probe globaltime\n");
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	shm_fd = shm_open(SHM_ANON, O_RDWR | O_CREAT | O_TRUNC, 0600);
	if(shm_fd < 0) {
		osal_pr_err("shm_open failed\n");
		return -EBADF;
	}
	ftruncate(shm_fd, (off_t)sizeof(*systime));
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	g_systime = systime = (struct hb_systime *)mmap(NULL, sizeof(*systime), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
	if (systime == NULL) {
		osal_pr_err("Failed to alloc systime\n");
		return -ENOMEM;
	}
	dev_set_drvdata(&pdev->dev, systime);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		osal_pr_err("Failed to get io resource\n");
		ret = -ENOMEM;;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	hw_ts_sel_reg = (void *)mmap_device_io(res->end - res->start, (uint64_t)res->start);
	if (IS_ERR(hw_ts_sel_reg)) {
		ret = (int32_t)PTR_ERR(hw_ts_sel_reg);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
	if (res == NULL) {
		osal_pr_err("Failed to get io resource\n");
		ret = -ENOMEM;;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
	gmac_index_sel_reg = (void *)mmap_device_io(res->end - res->start, (uint64_t)res->start);
	if (IS_ERR(gmac_index_sel_reg)) {
		ret = (int32_t)PTR_ERR(gmac_index_sel_reg);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}
#endif

	ret = of_property_read_u32(np, "globaltime", &globaltime);
	if (ret != 0) {
		osal_pr_err("Failed to parse globaltime\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}
	if (globaltime >= (uint32_t)GLOBAL_TIME_NUM) {
		osal_pr_err("Globaltime invalid\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}
	systime->globaltime = globaltime;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	hb_set_hwts_src((int32_t)globaltime);
#endif
	ret = of_property_read_u32(np, "phc-index", &phc_index);
	if (ret != 0) {
		osal_pr_err("Failed to parse phc index\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}
	systime->phc_index = phc_index;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	hb_set_gmac_index((int32_t)phc_index);
#endif

	ret = sysfs_create_group(&pdev->dev.kobj, &hb_globaltime_dev_attgrp);
	if (ret != 0) {
		osal_pr_err("Failed to register attributes\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	ret =  qnx_drv_register_ops(&global_time_cdev, "global_time", 0, &fops);
	if (ret) {
		osal_pr_err("Failed to register char device global_time\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fail;
	}

	return 0;
fail:
	close(shm_fd);;
	return ret;
}

#if 0
static int32_t hb_globaltime_remove(struct platform_device *pdev)
{
	sysfs_remove_group(&pdev->dev.kobj, &hb_globaltime_dev_attgrp);
	return 0;
}
#endif

int main(int argc, char **argv)
{
	char path[128];
	struct platform_device *pdev = NULL;

	//coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
	snprintf(path, sizeof(path), "/sys/devices/platform/soc/soc:globaltime/");
	pdev = qnx_drv_register_device_sysfs(NULL, "hobot,globaltime", hb_globaltime_probe, path);
	if (pdev != NULL) {
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		osal_pr_err("Can not find globaltime device\n");
        return -1;
	}

	while(1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
