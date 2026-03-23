/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdlib.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <sys/mman.h>
#include "gpio_resmgr.h"
#include "hb_powman.h"
#include <stdatomic.h>

#define LOG_NDEBUG 0
#define GPIO_PATH_NAME_LEN 40
/**
 * create device node according pdev->name
 */

osal_list_head_t g_gpio_list;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
atomic_int g_gpio_suspend = ATOMIC_VAR_INIT(0);

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t register_gpio_dev(gpio_attr_t *gpio_attr)
{
	gpio_qnx_t* pdev = &gpio_attr->cdev->qnx_dev;
	int32_t  device_id;
	int32_t  ret;
	char path_and_name[GPIO_PATH_NAME_LEN] = {'\0'};

	if (pdev == NULL) {
		GPIO_ALOGE("NULL pointer\n");
		return -EXIT_FAILURE;
	}

//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (-1 == ThreadCtl(_NTO_TCTL_IO, 0)) {
		GPIO_ALOGE("ThreadCtl failed: %s.\n", strerror(errno));
		return -EIO;
	}

	/*
	 * Single_instance
	 * Ensure that the driver is not already running
	 * Request a minor number of 0
	 * If we get it, we're the first instantiation.
	 * and also the attached name will be registered under
	 * /dev/name/local/...
	 */
	if (name_attach(NULL, pdev->name, 0) == NULL) {
		GPIO_ALOGE("device '%s' attach error!\n", pdev->name);
		return -EIO;
	}

	/*
	 * Set the mode to 0666 (R/W)
	 * Note leading 0 for octal -------v
	 */
	iofunc_attr_init(&pdev->hdr, (unsigned int)S_IFCHR | 0666U, NULL, NULL);
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_05
	IOFUNC_NOTIFY_INIT(pdev->notify);

	/*
	 * Set up the resource manager attributes structure, we'll
	 * use this as a way of passing information to resmgr_attach().
	 * For now, we just use defaults.
	 */
	memset(&pdev->rattr, 0, sizeof (pdev->rattr));
	pdev->rattr.msg_max_size = MAX_MSG_SIZE;  // max size of a message

	/*
	 * allocate and initialize a dispatch structure for use by
	 * our main loop dispatch layer:select,pulse,message handler
	 */
	pdev->dpp = dispatch_create();
	if (pdev->dpp == NULL) {
		GPIO_ALOGE("couldn't dispatch_create: %s.\n", strerror(errno));
		return -EXIT_FAILURE;
	}
	/*
	 * Call resmgr_attach to register our prefix(path and file) with the
	 * process manager, and also to let it know about our
	 * connect and I/O functions.
	 * On error, returns -1 and errno is set.
	 */
	(void)snprintf(path_and_name, sizeof(path_and_name), "/dev/%s", pdev->name);
	device_id = resmgr_attach(pdev->dpp, &pdev->rattr, path_and_name,
		_FTYPE_ANY, 0, &pdev->co_funcs, &pdev->io_funcs, gpio_attr);
	if (device_id == -1) {
		GPIO_ALOGE("couldn't attach pathname, error: %s\n", strerror(errno));
		ret = dispatch_destroy(pdev->dpp);
		if (ret == -1) {
			GPIO_ALOGE("Dispatch wasn't destroyed, bad dispatch handle %p.\n", pdev->dpp);
		}
		return -EINVAL;
	}
	pdev->id = (unsigned int)device_id;

	pdev->ctp = dispatch_context_alloc(pdev->dpp);
	if (pdev->ctp == NULL) {
		GPIO_ALOGE("Dev %s register failed!\n", pdev->name);
		ret = resmgr_detach(pdev->dpp, device_id, 0);
		if (ret == -1) {
			GPIO_ALOGE("Failed to remove pathname from the pathname space.\n");
		}
		ret = dispatch_destroy(pdev->dpp);
		if (ret == -1) {
			GPIO_ALOGE("Dispatch wasn't destroyed, bad dispatch handle %p.\n", pdev->dpp);
		}
		return -EXIT_FAILURE;
	}
	GPIO_ALOGI("Dev %s registered @ %s with id %d\n", pdev->name,
				path_and_name, pdev->id);
	return EOK;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t unregister_gpio_dev(gpio_attr_t *gpio_attr)
{
	int32_t  ret1;
	int32_t  ret2;
	gpio_qnx_t* pdev = &gpio_attr->cdev->qnx_dev;

	if (pdev == NULL) {
		GPIO_ALOGE("NULL pointer\n");
		return -EXIT_FAILURE;
	}
	dispatch_context_free(pdev->ctp);
	ret1 = resmgr_detach(pdev->dpp, (int)pdev->id, 0);
	if (ret1 == -1) {
		GPIO_ALOGE("Failed to remove pathname from the pathname space.\n");
	}
	ret2 = dispatch_destroy(pdev->dpp);
	if (ret2 == -1) {
		GPIO_ALOGE("Dispatch wasn't destroyed, bad dispatch handle %p.\n", pdev->dpp);
	}
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return (int)((unsigned int)ret1 | (unsigned int)ret2);
}

static int32_t gpio_suspend(struct device *dev)
{
    HB_PM_PRINTF(HB_POWMAN_LOG_INFO, "suspend for %s %d\n", dev->name, getpid());
	atomic_store(&g_gpio_suspend, 1);

    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t gpio_resume(struct device *dev)
{
    HB_PM_PRINTF(HB_POWMAN_LOG_INFO, "resume for %s %d\n", dev->name, getpid());

    return 0;
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
struct hb_powman_pm_ops pm_ops = {
   .suspend = gpio_suspend,
   .resume = gpio_resume,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
int32_t gpio_init(void)
{
	int32_t ret;
	struct platform_device *pdev = NULL;
	osal_list_head_init(&g_gpio_list);
	struct dentry *dentryp = NULL;

	pdev = qnx_drv_register_device("gpio", "snps,dw-apb-gpio", gpio_probe);
	if (pdev == NULL) {
		osal_pr_err("Can not find gpio device, gpio init failed\n");
		return -1;
	}
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_05
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	hb_powman_register(&pdev->dev, "gpio_hbpowman", HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 10 , &pm_ops);

	pdev = qnx_drv_register_device("gpio", "ti,tca9539", pca953x_probe);
	if (pdev == NULL) {
		osal_pr_info("Can not find gpio ti,tca9539\n");
	}
	pdev = qnx_drv_register_device("gpio", "ti,tca6408", pca953x_probe);
	if (pdev == NULL) {
		osal_pr_info("Can not find gpio ti,tca6408\n");
	}
	ret = gpio_debugfs_init(dentryp);
	if (ret) {
		GPIO_ALOGE("gpio_debugfs_init failed\n");
	}

	return 0;
}

