/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: jiahua.zhang<jiahua.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */	
#include "diag_test.h"
#include <osal.h>
#include <regmap.h>
#include "../fchm/l2_fchm_driver.h"
#include "../diag/fchm_err_define/common.h"

extern const struct file_operations diag_test_fops;
extern struct kobj_attribute diag_attr;
extern osal_fifo_t test_fchm_kfifo;
extern void *test_kfifo_buffer;
extern struct workqueue_struct *clear_workqueue;
extern struct workqueue_struct *handle_workqueue;
extern struct work_struct handle_work;
extern struct work_struct clear_work;
extern void handle_work_handler(struct work_struct *work);
extern void clear_work_handler(struct work_struct *work);
extern int32_t diag_test_probe(struct platform_device *pdev);
struct hobot_diag_test_os {
	char name[32];
	struct qnx_cdev diag_cdev;
};
static struct hobot_diag_test_os osdiag_test;


static struct attribute *diag_test_attrs[] = {
    &diag_attr.attr,
    NULL,
};

static struct attribute_group diag_test_attr_group = {
    .attrs = diag_test_attrs,
};


int32_t diag_test_res_init(void) {
	int32_t ret;
    clear_workqueue = create_workqueue("clear_workqueue");
    handle_workqueue = create_workqueue("handle_workqueue");
    INIT_WORK(&clear_work, clear_work_handler);
    INIT_WORK(&handle_work, handle_work_handler);
#define TETS_FCHM_INFO_NUM 100
    test_kfifo_buffer = osal_kmalloc(TETS_FCHM_INFO_NUM * sizeof(struct fchm_info),
        OSAL_KMALLOC_KERNEL);
    if (test_kfifo_buffer == NULL) {
        osal_pr_err("test_kfifo_buffer allocate fail\n");
        return -1;
    }
    osal_fifo_init(&test_fchm_kfifo, test_kfifo_buffer, TETS_FCHM_INFO_NUM *
        sizeof(struct fchm_info));

    snprintf(osdiag_test.name, sizeof(osdiag_test.name), "diag_test_dev");
	ret = qnx_drv_register_ops(&osdiag_test.diag_cdev, osdiag_test.name, 0, &diag_test_fops);
	if (ret != 0) {
		osal_pr_err("Failed Register char device %s", osdiag_test.name);
	}
    return ret;
}



int32_t diag_test_qnx_probe(struct platform_device *pdev) {
    int32_t ret;

    ret = diag_test_probe(pdev);
    if (0 != ret) {
        osal_pr_err("diag_test_probe failed,ret:%d\n", ret);
        return ret;
    }

    ret = sysfs_create_group(&pdev->dev.kobj, &diag_test_attr_group);
	if (ret < 0) {
		osal_pr_err("cim sysfs create failed (%d)\n", ret);
		return ret;
	}

    return 0;
}

int32_t diag_test_qnx_init(void)
{
	struct platform_device *pdev = NULL;
	int32_t ret = 0;
    char path[128];

    ret = snprintf(path, sizeof(path), "/sys/class/diag_test_dev/diag_test_dev/");
	pdev = qnx_drv_register_device_sysfs(NULL, "hobot,diag_test", diag_test_qnx_probe, path);
	if (pdev != NULL) {
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
    } else {
		osal_pr_err("qnx_drv_register_device_sysfs failed\n");
        return -1;
	}
    return 0;
}

