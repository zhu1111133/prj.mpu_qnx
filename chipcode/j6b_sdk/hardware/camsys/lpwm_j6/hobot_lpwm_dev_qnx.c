/****************************************************************
 ****                    COPYRIGHT NOTICE                    ****
 ****            Copyright      2023 Horizon Robotics, Inc.  ****
 ****                    All rights reserved.                ****
 ****************************************************************/


#include "hobot_lpwm_dev.h"
#include "hobot_lpwm_ops.h"
#include "qnx_cdev.h"
#include <drvr/hwinfo.h>
#include <hw/sysinfo.h>
#include <sys/neutrino.h>

/**
 * @file hobot_lpwm_dev_qnx.c
 *
 * @NO{S10E05C01}
 * @ASIL{B}
 */

#define SYSFS_PATH  "/sys/devices/platform/soc/lpwm"
int lpwm_chip_cdev_create(struct hobot_lpwm_ins *lpwm)
{
	int ret = LPWM_RET_OK;
	struct lpwm_chip_cdev *lpwm_cdev = NULL;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	lpwm_cdev = (struct lpwm_chip_cdev *)
		osal_kmalloc(sizeof(struct lpwm_chip_cdev), 0);
	if (NULL == lpwm_cdev) {
		vio_err("[lpwm%d]%s Kmalloc for lpwm_cdev fail\n", lpwm->dev_idx, __func__);
		return -ENOMEM;
	}
	memset(lpwm_cdev, 0, sizeof(struct lpwm_chip_cdev));

	lpwm_cdev->lpwm = lpwm;
	//lpwm_cdev->dev = lpwm->osctx.chip.dev;
	(void)snprintf(lpwm_cdev->name, sizeof(lpwm_cdev->name),
		 "%s%d", LPWM_NAME, lpwm->dev_idx);

	ret = qnx_drv_register_ops_unlocked(&lpwm_cdev->chip_cdev, lpwm_cdev->name, 0, &lpwm_cdev_ops);
	if (ret < 0) {
		vio_err("register drv ops failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_02 SYSSW_V_11.5_02
		goto err_unregister;
	}
	lpwm->lpwm_cdev = lpwm_cdev;

	return ret;
err_unregister:
	qnx_drv_unregister(&lpwm_cdev->chip_cdev);
	osal_kfree(lpwm_cdev);
	lpwm_cdev = NULL;
	return ret;
}

static struct attribute *debug_attributes[] = {
	&dev_attr_lpwm_interrupt.attr,
	&dev_attr_lpwm_config_info.attr,
	&dev_attr_trigger_source.attr,
	NULL,
};
static struct attribute_group lpwm_attr_group = {
	.attrs	= debug_attributes,
};
int32_t lpwm_sysfs_create(struct platform_device *pdev, struct hobot_lpwm_ins *lpwm)
{
	int ret;
	struct kobject *kobj;
	kobj = &pdev->dev.kobj;
	kobj->dev = &pdev->dev;
	ret = snprintf(kobj->sfs.path, sizeof(kobj->sfs.path), "%s%d", SYSFS_PATH,lpwm->dev_idx);
	if (ret < 0)
		return -ENOMEM;
	ret = sysfs_create_group(&pdev->dev.kobj, &lpwm_attr_group);
	if (ret < 0)
		return -ENOMEM;
	return LPWM_RET_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_01
int32_t lpwm_sysfs_remove(struct platform_device *pdev)
{
	sysfs_remove_group(&pdev->dev.kobj, &lpwm_attr_group);
	return LPWM_RET_OK;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief hobot lpwm driver init function
 * @retval <0: Failed
 * @retval 0: Success
 * @data_read None
 * @data_updated glpwm_chip: Global struct init
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],	## violation reason SYSSW_V_8.4_02
int hobot_lpwm_init(void)
{
	struct platform_device *pdev;

	pdev = qnx_drv_register_device(NULL, "hobot,hobot-lpwm", hobot_lpwm_probe);
	if (pdev == NULL) {
		vio_err("%s failed\n", __func__);
		return -ENODEV;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void hobot_lpwm_exit(void)
{
	uint32_t i;
	struct hobot_lpwm_ins *lpwm;
	for (i = 0; i < LPWM_INUM; i++)
	{
		if (lpwm_ins_ptr(i) == NULL)
			continue;
		lpwm = lpwm_ins_ptr(i);
		vio_info("[lpwm%d]%s Remove\n", lpwm->dev_idx, __func__);
		pwmchip_remove(&lpwm->chip);
		osal_free((void *)lpwm);
		lpwm = (struct hobot_lpwm_ins *)NULL;
	}
}
