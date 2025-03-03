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
#define LOG_NDEBUG 0
#define GPIO_PATH_NAME_LEN 40
/**
 * create device node according pdev->name
 */

osal_list_head_t g_gpio_list;


int32_t register_gpio_dev(struct gpio_attr *gpio_attr)
{
	gpio_qnx_t* pdev = &gpio_attr->cdev->qnx_dev;
	int32_t  device_id;
	int32_t  ret;
	char path_and_name[GPIO_PATH_NAME_LEN] = {'\0'};

	if (pdev == NULL) {
		GPIO_ALOGE("NULL pointer\n");
		return -EXIT_FAILURE;
	}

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
	iofunc_attr_init(&pdev->hdr, S_IFCHR | 0666, NULL, NULL);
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
	snprintf(path_and_name, sizeof(path_and_name), "/dev/%s", pdev->name);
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
	pdev->id = device_id;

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

int32_t unregister_gpio_dev(struct gpio_attr *gpio_attr)
{
	int32_t  ret1;
	int32_t  ret2;
	gpio_qnx_t* pdev = &gpio_attr->cdev->qnx_dev;

	if (pdev == NULL) {
		GPIO_ALOGE("NULL pointer\n");
		return -EXIT_FAILURE;
	}
	dispatch_context_free(pdev->ctp);
	ret1 = resmgr_detach(pdev->dpp, pdev->id, 0);
	if (ret1 == -1) {
		GPIO_ALOGE("Failed to remove pathname from the pathname space.\n");
	}
	ret2 = dispatch_destroy(pdev->dpp);
	if (ret2 == -1) {
		GPIO_ALOGE("Dispatch wasn't destroyed, bad dispatch handle %p.\n", pdev->dpp);
	}
	return ret1 | ret2;
}

// int32_t request_gpio_resource(gpio_qnx_t* dev)
// {
// 	int32_t ret = -EXIT_FAILURE;
// 	uint32_t i = 0;
// 	j6_gpio_cdev_t *j6_gpio_cdev = NULL;

// 	if (dev == NULL) {
// 		GPIO_ALOGE("NULL pointer\n");
// 		return -EFAULT;
// 	}
// 	j6_gpio_cdev = container_of(dev, j6_gpio_cdev_t, qnx_dev);
// 	if (NULL == j6_gpio_cdev) {
// 		GPIO_ALOGE("NULL pointer\n");
// 		return -EFAULT;
// 	}

// 	for (i = 0; i < ARRAY_SIZE(j6_gpio_cdev->gpio_res->base); i++) {
// 		ret = query_gpio_hwinfo(dev, dev->name, i);
// 		if (ret == EOK) {
// 			j6_gpio_cdev->gpio_res->base[i] = dev->regbase;
// 			j6_gpio_cdev->gpio_res->size[i] = dev->regsize;
// 			j6_gpio_cdev->gpio_res->irq[i] = dev->irq;
// 		} else {
// 			GPIO_ALOGE("query_gpio_hwinfo fail\n");
// 			return ret;
// 		}
// 	}
// 	for (i = 0; i < ARRAY_SIZE(j6_gpio_cdev->gpio_res->bank_lock); i++) {
// 		pthread_spin_init(&j6_gpio_cdev->gpio_res->bank_lock[i], PTHREAD_PROCESS_SHARED);
// 	}
// 	return ret;
// }

// int32_t release_gpio_resource(gpio_qnx_t *qnx_dev)
// {
// 	uint32_t i = 0;
// 	int32_t ret = 0;
// 	j6_gpio_cdev_t *j6_gpio_cdev = NULL;
// 	gpio_res_t  *j6_gpio_res = NULL;

// 	j6_gpio_cdev = container_of(qnx_dev, j6_gpio_cdev_t, qnx_dev);
// 	j6_gpio_res = j6_gpio_cdev->gpio_res;
// 	for (i = 0; i < ARRAY_SIZE(j6_gpio_res->base); i++) {
// 		if (j6_gpio_res->base[i]) {
// 			ret = munmap_device_io(j6_gpio_res->base[i], j6_gpio_res->size[i]);
// 		}
// 		if (ret < 0) {
// 			GPIO_ALOGE("munmap_device_io error, errno: %d\n", errno);
// 		}
// 	}

// 	for (i = 0; i < ARRAY_SIZE(j6_gpio_cdev->gpio_res->bank_lock); i++) {
// 		ret = pthread_spin_destroy(&j6_gpio_cdev->gpio_res->bank_lock[i]);
// 		if (ret != 0) {
// 			GPIO_ALOGE("pthread_spin_destroy error\n");
// 		}
// 	}
// 	return ret;
// }



int32_t gpio_init(void)
{
	int32_t ret;
	struct platform_device *pdev = NULL;
	osal_list_head_init(&g_gpio_list);
	struct dentry *dentry = NULL;

	pdev = qnx_drv_register_device("gpio", "snps,dw-apb-gpio", gpio_probe);
	if (pdev == NULL) {
		osal_pr_err("Can not find gpio device\n");
	}
	pdev = qnx_drv_register_device("gpio", "ti,tca9539", pca953x_probe);
	if (pdev == NULL) {
		osal_pr_err("Can not find gpio ti,tca9539\n");
	}
	pdev = qnx_drv_register_device("gpio", "ti,tca6408", pca953x_probe);
	if (pdev == NULL) {
		osal_pr_err("Can not find gpio ti,tca6408\n");
	}
	ret = gpio_debugfs_init(dentry);
	if (ret) {
		GPIO_ALOGE("gpio_debugfs_init failed\n");
	}

	return 0;
}

