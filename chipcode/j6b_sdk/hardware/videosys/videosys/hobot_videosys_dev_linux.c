/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_videosys_dev: " fmt
#ifdef __linux__
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>
#include <linux/reset.h>
#endif

#include "osal.h"
#include "videosys_hw_common_api.h"
#include "hobot_videosys_dev.h"
#include "hobot_videosys_hw_reg.h"

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
#include "hobot_videosys_stl.h"
#endif


#define MODULE_NAME "video subsys"
#define VIDOESYS_PD_DELAY_TIME 500
/**
 * Purpose: point to videosys device struct, for extern interface
 * Range: hobot_videosys_dev.c
 * Attention: NA
 */
static struct videosys_dev *g_videosys_dev;

static int32_t videosys_ip_reset(struct videosys_dev *videosys_dev, uint32_t modules)
{
	int32_t ret = 0;

	switch (modules) {
	case (uint32_t)VIDEO_RST:
		ret = reset_control_reset(videosys_dev->vpu_rst);
		osal_pr_info("%s vpu_rst ret = %d\n", __func__, ret);
		break;
	case (uint32_t)MJPEG_RST:
		ret = reset_control_reset(videosys_dev->jpu_rst);
		osal_pr_info("%s jpu_rst ret = %d\n", __func__, ret);
		break;
	default:
		(void)osal_pr_err("%s:%d: wrong reset module(%d)\n", __func__, __LINE__, modules);
		ret = -1;
		break;
	}

	return ret;
}

s32 videosys_set_module_reset(u32 modules)
{
	s32 ret = 0;
	uint32_t timeout = 10000U;	// ms

	if (g_videosys_dev == NULL) {
		(void)osal_pr_err("%s:%d: g_videosys_dev is NULL!\n", __func__, __LINE__);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevModRstErr, (u8)ERR_SEQ_0, 0, __LINE__);
		return -EFAULT;
	}

	ret = osal_sema_down_timeout(&g_videosys_dev->rst_sem, timeout);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}
	ret = videosys_ip_reset(g_videosys_dev, modules);
	if (ret < 0) {
		osal_sema_up(&g_videosys_dev->rst_sem);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevModRstErr, (u8)ERR_SEQ_1, 0, __LINE__);
		(void)osal_pr_err("%s:%d: videosys_module_reset(1) failed(%d)!\n", __func__, __LINE__, ret);
		return ret;
	}
	osal_sema_up(&g_videosys_dev->rst_sem);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(videosys_set_module_reset);/*PRQA S 0307*/ /*Linux Macro*/

static s32 videosys_suspend(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static s32 videosys_resume(struct device *dev)
{
	s32 ret = 0;

#if defined(CONFIG_HOBOT_FUSA_DIAG)
	ret = diagnose_report_wakeup_status((uint16_t)ModuleDiag_videosys, (uint8_t)MODULE_WAKEUP_BEGIN);
	if (ret != 0) {
		dev_err(dev, "%s: %d  diagnose_report_startup_status fail! ret=%d\n", __func__, __LINE__, ret);
	}
#endif

	dev_info(dev, "%s\n", __func__);

#if defined(CONFIG_HOBOT_FUSA_DIAG)
	ret = diagnose_report_wakeup_status((uint16_t)ModuleDiag_videosys, (uint8_t)MODULE_WAKEUP_END);
	if (ret != 0) {
		dev_err(dev, "%s: %d  diagnose_report_startup_status fail! ret=%d\n", __func__, __LINE__, ret);
	}
#endif

	return ret;
}

static s32 videosys_runtime_suspend(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static s32 videosys_runtime_resume(struct device *dev)
{
	s32 ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static const struct dev_pm_ops videosys_pm_ops = {
	.suspend		= videosys_suspend,
	.resume			= videosys_resume,
	.runtime_suspend	= videosys_runtime_suspend,
	.runtime_resume		= videosys_runtime_resume,
};

#ifdef CONFIG_OF
static const struct of_device_id videosys_match[] = {
	{
		.compatible = "hobot,j5-video-subsys",
	},
	{},
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
MODULE_DEVICE_TABLE(of, videosys_match);/*PRQA S 0605*/ /*Linux Macro*/

static struct platform_driver videosys_driver = {
	.probe		= videosys_probe,
	.remove 	= videosys_remove,
	.driver = {
		.name	= MODULE_NAME,
		.owner	= THIS_MODULE,
		.pm = &videosys_pm_ops,
		.of_match_table = videosys_match,
#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
		.fault_injection_store = videosys_fault_injection_store,
		.fault_injection_show = videosys_fault_injection_show,
#endif
	}
};

#else
static struct platform_device_id videosys_driver_ids[] = {
	{
		.name		= MODULE_NAME,
		.driver_data	= 0,
	},
	{},
};
MODULE_DEVICE_TABLE(platform, videosys_driver_ids);

static struct platform_driver videosys_driver = {
	.probe		= videosys_probe,
	.remove		= __devexit_p(videosys_remove),
	.id_table	= videosys_driver_ids,
	.driver	  = {
		.name	= MODULE_NAME,
		.owner	= THIS_MODULE,
	}
};
#endif

static int32_t __init videosys_init(void)
{
	int32_t ret = platform_driver_register(&videosys_driver);
	if (ret != 0) {
		(void)osal_pr_err("%s:%d: platform_driver_register failed: %d\n",
			__func__, __LINE__, ret);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevParamCheckErr, (u8)ERR_SEQ_0, 0, __LINE__);

		return ret;
	}

	(void)osal_pr_info("%s platform_driver_register sucess %d\n", __func__, ret);
	return ret;
}

late_initcall(videosys_init);/*PRQA S 0605, 0307*/ /*Linux Macro*/

static void __exit videosys_exit(void)
{
	platform_driver_unregister(&videosys_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
module_exit(videosys_exit);/*PRQA S 0605*/ /*Linux Macro*/


MODULE_AUTHOR("Zhu Lei<lei.zhu@horizon.com>");
MODULE_DESCRIPTION("J5 Video driver");
MODULE_LICENSE("GPL v2");

