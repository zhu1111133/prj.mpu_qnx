/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_videosys_dev: " fmt

#include "osal.h"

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
#else /* qnx */
#include "linux_compat/io.h"
#include <reset.h>
#include <sys/resource.h>
// #include "of_fdt.h"
// #include "ion.h"
#include "ion_client.h"
#endif

#include "videosys_hw_common_api.h"
#include "hobot_videosys_dev.h"

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
#include "hobot_videosys_stl.h"
#endif

#define MODULE_NAME "video subsys"
#define VIDOESYS_PD_DELAY_TIME 500
#define VIDEOSYS_RST_NAME_MAX  16
/**
 * Purpose: point to videosys device struct, for extern interface
 * Range: hobot_videosys_dev.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct videosys_dev *g_videosys_dev;


//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int32_t videosys_ip_reset(struct videosys_dev *pdev, u32 hw_idx, uint32_t modules)
{
	int32_t ret = 0;

	switch (modules) {
	case VIDEOSYS_MODULE_VPU:
		ret = reset_control_reset(pdev->vpu_rst[hw_idx]);
		osal_pr_info("%s vpu_rst%d ret = %d\n", __func__, hw_idx, ret);
		break;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	case VIDEOSYS_MODULE_JPU:
		ret = reset_control_reset(pdev->jpu_rst[hw_idx]);
		osal_pr_info("%s jpu_rst%d ret = %d\n", __func__, hw_idx, ret);
		break;
#endif
	default:
		(void)osal_pr_err("%s:%d: wrong reset module(%d) hwidx(%d)\n",
				__func__, __LINE__, modules, hw_idx);
		ret = -1;
		break;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
s32 videosys_set_module_reset(u32 hw_idx, u32 modules)
{
	int32_t ret = 0;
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
	ret = videosys_ip_reset(g_videosys_dev, hw_idx, modules);
	if (ret < 0) {
		osal_sema_up(&g_videosys_dev->rst_sem);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevModRstErr, (u8)ERR_SEQ_1, 0, __LINE__);
		(void)osal_pr_err("%s:%d: videosys_ip_reset(1) failed(%d)!\n", __func__, __LINE__, ret);
		return ret;
	}
	osal_sema_up(&g_videosys_dev->rst_sem);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(videosys_set_module_reset);/*PRQA S 0307*/ /*Linux Macro*/


#ifdef __linux__
static int32_t videosys_suspend(struct device *dev)
{
	int32_t ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static int32_t videosys_resume(struct device *dev)
{
	int32_t ret = 0;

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

static int32_t videosys_runtime_suspend(struct device *dev)
{
	int32_t ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static int32_t videosys_runtime_resume(struct device *dev)
{
	int32_t ret = 0;

	dev_info(dev, "%s\n", __func__);

	return ret;
}

static const struct dev_pm_ops videosys_pm_ops = {
	.suspend		= videosys_suspend,
	.resume			= videosys_resume,
	.runtime_suspend	= videosys_runtime_suspend,
	.runtime_resume		= videosys_runtime_resume,
};
#endif

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t videosys_init_resource(struct platform_device *pdev,
				struct videosys_dev *videosys) {
	int32_t i, ret = 0;
	struct device *dev;
	char rst_name[VIDEOSYS_RST_NAME_MAX];
#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	struct device_node *dnode;
#endif

	dev = &pdev->dev;
#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	dnode = dev->of_node;

	ret = of_property_read_u32(dnode, "parity-decoder",
				&videosys->feature_support.parity_decoder_enable);
	if (ret != 0) {
		dev_err(dev, "videosys failed to get parity-decoder.\n");
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevInitResErr, (u8)ERR_SEQ_0, 0, __LINE__);
		return ret;
	}

	ret = of_property_read_u32(dnode, "fault-injection",
				&videosys->feature_support.fault_injection_en);
	if (ret != 0) {
		dev_err(dev, "videosys failed to get fault-injection.\n");
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevInitResErr, (u8)ERR_SEQ_1, 0, __LINE__);
		return ret;
	}
#endif

#ifdef __linux__
	(void)pm_runtime_use_autosuspend(&pdev->dev);
	(void)pm_runtime_set_autosuspend_delay(&pdev->dev, VIDOESYS_PD_DELAY_TIME);
	(void)pm_runtime_set_active(&pdev->dev);
	(void)pm_runtime_enable(&pdev->dev);
#endif

	(void)snprintf(rst_name, sizeof(rst_name), "vpu_rst");
	for (i = 0; i < MAX_NUM_VPU_RST; i++) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		if (i > 0) {
			(void)snprintf(rst_name, sizeof(rst_name), "vpu_rst%d", i);
		}
#endif
		videosys->vpu_rst[i] = devm_reset_control_get(&pdev->dev, rst_name);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (IS_ERR(videosys->vpu_rst[i])) {
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			dev_err(dev, "videosys failed to get %s\n", rst_name);
			return -EINVAL;
		}
	}

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	(void)snprintf(rst_name, sizeof(rst_name), "jpu_rst");
	for (i = 0; i < MAX_NUM_JPU_RST; i++) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		if (i > 0) {
			(void)snprintf(rst_name, sizeof(rst_name), "jpu_rst%d", i);
		}
#endif
		videosys->jpu_rst[i] = devm_reset_control_get(&pdev->dev, rst_name);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (IS_ERR(videosys->jpu_rst[i])) {
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			dev_err(dev, "videosys failed to get %s\n", rst_name);
			return -EINVAL;
		}
	}
#endif

	for (i = 0; i < MAX_NUM_VPU_RST; i++) {
		videosys_ip_reset(videosys, (uint32_t)i, VIDEOSYS_MODULE_VPU);
	}
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	for (i = 0; i < MAX_NUM_JPU_RST; i++) {
		videosys_ip_reset(videosys, (uint32_t)i, VIDEOSYS_MODULE_JPU);
	}
#endif
	return ret;
}

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
static int32_t videosys_fault_injection_show(struct device *dev, char *buf, size_t size)
{
	struct videosys_dev *videosys = (struct videosys_dev *)dev->driver_data;
	uint32_t test_status = 0u;
	uint32_t test_type;
	int32_t count = 0;

	test_type = videosys->inject_test_status & OFFSET_OF_PARITY_TYPE;
	test_status = videosys->inject_test_status & INJECTION_TEST_SUCCESS;
	test_status |= videosys->inject_test_status & INJECTION_TEST_FAIL;
	if (test_type == OFFSET_OF_PARITY_TYPE) {
		if (test_status == INJECTION_TEST_SUCCESS) {
			count = snprintf(buf, size, "%s: test_type = 0x%x ,status = %d\n",
				"parity injection test success", test_type, test_status);
		} else if (test_status == INJECTION_TEST_FAIL) {
			count = snprintf(buf, size, "%s: test_type = 0x%x ,status = %d\n",
				"parity injection test fail", test_type, test_status);
		} else {
			count = snprintf(buf, size, "%s: test_type = 0x%x ,status = %d\n",
				"parity injection test unknow status", test_type, test_status);
		}
	} else {
		if (test_status == INJECTION_TEST_SUCCESS) {
			count = snprintf(buf, size, "%s: test_type = 0x%x ,status = %d\n",
				"set error test success", test_type, test_status);
		} else if (test_status == INJECTION_TEST_FAIL) {
			count = snprintf(buf, size, "%s: test_type = 0x%x ,status = %d\n",
				"set error test fail", test_type, test_status);
		} else {
			count = snprintf(buf, size, "%s: test_type = 0x%x ,status = %d\n",
				"set error test unknow status", test_type, test_status);
		}
	}

	return count;
}

static int32_t videosys_fault_injection_store(struct device *dev,
		const char *buf, size_t count)
{
	int error_code;
	int ret;
	struct videosys_dev *videosys = (struct videosys_dev *)dev->driver_data;
	int raw_val_of_rback;

	ret = sscanf(buf, "%d", &error_code);
	if (ret != 1) {
		(void)osal_pr_err("%s: %d translated the string failed.\n", __func__, ret);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevParamCheckErr, (u8)ERR_SEQ_0, 0, __LINE__);
		return count;
	}

	switch (error_code) {
		case PARITY_INJECT_TEST:
			dev_info(dev, "error code = %d, begin to parity inject test\n", error_code);
			videosys->test_type = PARITY_INJECT_TEST;
			videosys_fusa_parity_injection_test(videosys);
			break;
		case SET_ERR_TEST:
			dev_info(dev, "error code = %d, begin to set err test\n", error_code);
			videosys->test_type = SET_ERR_TEST;
			videosys_fusa_err_set_test(videosys);
			break;
		case PARITY_ERRLEVEL_TEST:
			dev_info(dev, "error code = 0x%x, begin to test parity injection error level\n", error_code);
			videosys->test_type = PARITY_ERRLEVEL_TEST;
			videosys_fusa_parity_injection_test(videosys);
			videosys->test_type = 0;
			break;
		case RBACK_ERRLEVEL_TEST:
			dev_info(dev, "error code = 0x%x, begin to test read back error send and error level\n", error_code);
			videosys->test_type = RBACK_ERRLEVEL_TEST;
			raw_val_of_rback = videosys_hw_reg_read(videosys->base_reg, RBACK_ERRLEVEL_REGISTER_OFFSET);
			videosys_fusa_rback_compare(RBACK_TEST_VALUE,
					videosys->base_reg + RBACK_ERRLEVEL_REGISTER_OFFSET, RW);/*PRQA S 0497*/ /*Void Calculation*/
			videosys->test_type = 0;
			videosys_hw_reg_write(videosys->base_reg,
					RBACK_ERRLEVEL_REGISTER_OFFSET, (uint32_t)raw_val_of_rback);
			break;
		case PARITY_FAULT_TEST:
			dev_info(dev, "error code = 0x%x, begin to test parity fault inject test\n", error_code);
			videosys->test_type = PARITY_FAULT_TEST;
			videosys_fusa_parity_fault_injection_test(videosys);
			videosys->test_type = 0;
			break;
		case VIDEOSYS_STL_INIT_TEST:
			dev_info(dev, "error code = 0x%x, begin to test videosys stl init\n", error_code);
			ret = videosys_fusa_setup_ops(videosys);
			if (ret == 0 && videosys->hobot_videosys_stl_ops->stl_init != NULL) {
				if (videosys->hobot_videosys_stl_ops->stl_init((void *)videosys) == 0) {
					dev_info(dev, "test videosys stl init success\n");
				}
			}
			break;
		case VIDEOSYS_STL_DEINIT_TEST:
			dev_info(dev, "error code = 0x%x, begin to test videosys stl deinit\n", error_code);
			ret = videosys_fusa_setup_ops(videosys);
			if (ret == 0 && videosys->hobot_videosys_stl_ops->stl_deinit != NULL) {
				if (videosys->hobot_videosys_stl_ops->stl_deinit((void *)videosys) == 0) {
					dev_info(dev, "test videosys stl deinit success\n");
				}
			}
			break;
		case VIDEOSYS_DIAG_ERR_SEND_TEST:
			dev_info(dev, "error code = 0x%x, begin to test videosys diagnose error send\n", error_code);
			videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_0, 0, __LINE__);
			break;
		default:
			dev_err(dev, "error code mismatch\n");
			break;
	}

	return count;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t videosys_probe(struct platform_device *pdev)
{
	int32_t ret;
	struct videosys_dev *videosys;
	struct device *dev;

	if (pdev == NULL) {
		(void)osal_pr_err("%s:%d: pdev is NULL!\n", __func__, __LINE__);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_0, 0, __LINE__);
		return -ENODEV;
	}

	dev = &pdev->dev;

#if defined(CONFIG_HOBOT_FUSA_DIAG)
	ret = diagnose_report_startup_status((uint16_t)ModuleDiag_videosys, (uint8_t)MODULE_STARTUP_BEGIN);
	if (ret != 0) {
		dev_err(dev, "%s: %d  diagnose_report_startup_status fail! ret=%d\n", __func__, __LINE__, ret);
	}
#endif

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	videosys = (struct videosys_dev *)devm_kzalloc(dev, sizeof(struct videosys_dev), GFP_KERNEL);
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	videosys = (struct videosys_dev *)osal_kzalloc(sizeof(*videosys), 0);
#endif
	if (videosys == NULL) {
		dev_err(dev, "Failed to allocate videosys dev!\n");
		ret = -ENOMEM;
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_1, 0, __LINE__);
		return ret;
	}

	ret = videosys_init_resource(pdev, videosys);
	if (ret < 0) {
#ifdef __QNX__
		osal_kfree(videosys);
#endif
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_2, 0, __LINE__);
		return ret;
	}

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	ret = videosys_fusa_setup_ops(videosys);
	if (ret < 0) {
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_3, 0, __LINE__);
		return -ENODEV;
	}

	if(videosys->hobot_videosys_stl_ops->stl_init == NULL) {
		dev_err(dev, "Video sys stl_init is NULL!\n");
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_4, 0, __LINE__);
		return -EINVAL;
	}

	if(videosys->hobot_videosys_stl_ops->stl_init((void *)videosys) != 0) {
		dev_err(dev, "Failed to init video sys stl!\n");
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_5, 0, __LINE__);
		return -EINVAL;
	}
#endif

	platform_set_drvdata(pdev, (void *)videosys);
	osal_sema_init(&videosys->rst_sem, 1);
#ifdef __QNX__
	videosys_prepare_for_clients(videosys);
#endif

	g_videosys_dev = videosys;
	dev_info(&pdev->dev, "%s sucess\n", __func__);

#if defined(CONFIG_HOBOT_FUSA_DIAG)
	ret = diagnose_report_startup_status((uint16_t)ModuleDiag_videosys, (uint8_t)MODULE_STARTUP_END);
	if (ret != 0) {
		dev_err(dev, "%s: %d  diagnose_report_startup_status fail! ret=%d\n", __func__, __LINE__, ret);
	}
#endif

	return 0;
}

static int32_t videosys_remove(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct videosys_dev *videosys;

	if (pdev == NULL) {
		(void)osal_pr_err("%s:%d: pdev is NULL!\n", __func__, __LINE__);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevAddrErr, (u8)ERR_SEQ_0, 0, __LINE__);
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	videosys = (struct videosys_dev *)platform_get_drvdata(pdev);

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
	if(videosys->hobot_videosys_stl_ops->stl_deinit != NULL) {
		if(videosys->hobot_videosys_stl_ops->stl_deinit((void *)videosys) != 0) {
			dev_err(&pdev->dev, "Failed to deinit video sys stl!\n");
		}
	}
#endif

#ifdef __linux__
	(void)pm_runtime_disable(&pdev->dev);
	(void)pm_runtime_set_suspended(&pdev->dev);
#endif

#ifdef __QNX__
	if (g_videosys_dev != NULL) {
		osal_kfree(g_videosys_dev);
		g_videosys_dev = NULL;
	}
#endif
	dev_info(&pdev->dev, "%s success\n", __func__);

	return ret;
}

#ifdef __linux__

#ifdef CONFIG_OF
static const struct of_device_id videosys_match[] = {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	{ .compatible = "hobot,video_sys", }, {},
#else
	{ .compatible = "hobot,j5-video-subsys", }, {},
#endif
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
#endif	/* end of CONFIG_OF */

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
MODULE_DESCRIPTION("J6 Video driver");
MODULE_LICENSE("GPL v2");

#endif	/* end of __linux__ */