/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_videosys_dev: " fmt

#if 0
#include <linux/io.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>
#endif

// #include "of_fdt.h"
//#include "ion.h"
#include "osal.h"
#include "videosys_hw_common_api.h"
#include "hobot_videosys_dev.h"
#include "ion_client.h"
#include <reset.h>

#if defined(CONFIG_HOBOT_VIDEOSYS_STL) || defined(CONFIG_HOBOT_VIDEOSYS_STL_MODULE)
#include "hobot_videosys_stl.h"
#endif

#include <sys/resource.h>
#define VIDEOSYS_MAX_ULIMIT_FD		10000


#define MODULE_NAME "video subsys"
#define VIDOESYS_PD_DELAY_TIME 500
/**
 * Purpose: point to videosys device struct, for extern interface
 * Range: hobot_videosys_dev.c
 * Attention: NA
 */
static struct videosys_dev *g_videosys_dev;

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int32_t videosys_reset_submodule(struct videosys_dev *pdev, uint32_t modules)
{
	int32_t ret = 0;

	switch (modules) {
	case VIDEOSYS_MODULE_VPU:
		ret = reset_control_reset(pdev->vpu_rst);
		osal_pr_info("%s vpu_rst ret = %d\n", __func__, ret);
		break;
	case VIDEOSYS_MODULE_JPU:
		ret = reset_control_reset(pdev->jpu_rst);
		osal_pr_info("%s jpu_rst ret = %d\n", __func__, ret);
		break;
	default:
		(void)osal_pr_err("%s:%d: wrong reset module(%d)\n", __func__, __LINE__, modules);
		ret = -1;
		break;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t videosys_set_module_reset(uint32_t modules)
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
	ret = videosys_reset_submodule(g_videosys_dev, modules);
	if (ret < 0) {
		osal_sema_up(&g_videosys_dev->rst_sem);
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevModRstErr, (u8)ERR_SEQ_1, 0, __LINE__);
		(void)osal_pr_err("%s:%d: videosys_reset_submodule(1) failed(%d)!\n", __func__, __LINE__, ret);
		return ret;
	}
	osal_sema_up(&g_videosys_dev->rst_sem);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(videosys_set_module_reset);/*PRQA S 0307*/ /*Linux Macro*/

#ifdef __QNX__
#define CLIENT_SEMA_TIMEOUT	(1000)
#define CLIENT_EXIT_TIMEOUT	(1000)
struct videosys_client {
	uint32_t module_id;
	int32_t tgid;
	osal_list_head_t node;
};

int32_t videosys_complete_module_exit(uint32_t modules)
{
	int32_t ret = 0;

	if ((g_videosys_dev == NULL) ||
		(modules >= VIDEOSYS_MODULE_MAX)) {
		(void)osal_pr_err("%s:%d: Invalid param: module(%d)\n", __func__, __LINE__, modules);
		return -EINVAL;
	}

	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	// Not need to wake up the client_exit_wait_q
	if (g_videosys_dev->state < (uint32_t)VIDEOSYS_STATE_PRE_EXIT) {
		osal_sema_up(&g_videosys_dev->client_sem);
		return 0;
	}
	osal_wake_up(&g_videosys_dev->client_exit_wait_q[modules]);

	osal_sema_up(&g_videosys_dev->client_sem);
	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(videosys_complete_module_exit);/*PRQA S 0307*/ /*Linux Macro*/

//coverity[HIS_metric_violation:SUPPRESS]
static int32_t videosys_wait_all_client_exit(void)
{
	int32_t ret;
	uint32_t i = 0U;
	if (g_videosys_dev == NULL) {
		(void)osal_pr_err("%s:%d: g_videosys_dev is NULL!\n", __func__, __LINE__);
		return -EFAULT;
	}

	for (i = 0U; i < VIDEOSYS_MODULE_MAX; i++) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret = (int32_t)osal_wait_event_interruptible_timeout /* PRQA S ALL */
				(g_videosys_dev->client_exit_wait_q[i], 
				(g_videosys_dev->client_count[i] == 0U), CLIENT_EXIT_TIMEOUT);
		if (ret <= 0) {
			g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_BUSY;
			osal_pr_info("%s: remain client_count[%d] = %d.\n",
					__func__, i, g_videosys_dev->client_count[i]);
			return -EBUSY;
		}
	}

	(void)osal_pr_info("%s: done.\n", __func__);
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t videosys_register_client(uint32_t modules, int32_t tgid)
{
	int32_t ret = 0;

	if ((g_videosys_dev == NULL) ||
		(modules >= VIDEOSYS_MODULE_MAX)) {
		(void)osal_pr_err("%s:%d: Invalid param: module(%d)\n", __func__, __LINE__, modules);
		return -EINVAL;
	}
	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	if (g_videosys_dev->state >= (uint32_t)VIDEOSYS_STATE_PRE_EXIT) {
		osal_sema_up(&g_videosys_dev->client_sem);
		(void)osal_pr_err("%s:%d: Should not register new client, videosys state(%d).\n",
				__func__, __LINE__, g_videosys_dev->state);
		return -EFAULT;
	}
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct videosys_client *client = (struct videosys_client *)osal_kzalloc(sizeof(*client), 0);
	if (client == NULL) {
		osal_sema_up(&g_videosys_dev->client_sem);
		(void)osal_pr_err("%s:%d: Fail to create client.\n", __func__, __LINE__);
		return -ENOMEM;
	}

	client->module_id = modules;
	client->tgid = tgid;
	(void)osal_list_add(&client->node, &g_videosys_dev->client_list);
	g_videosys_dev->client_count[modules]++;
	g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_BUSY;

	osal_sema_up(&g_videosys_dev->client_sem);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(videosys_register_client);/*PRQA S 0307*/ /*Linux Macro*/


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t videosys_unregister_client(uint32_t modules, int32_t tgid)
{
	int32_t ret = 0;
	struct videosys_client *temp, *next;

	if ((g_videosys_dev == NULL) ||
		(modules >= VIDEOSYS_MODULE_MAX)) {
		(void)osal_pr_err("%s:%d: Invalid param: module(%d)\n", __func__, __LINE__, modules);
		return -EINVAL;
	}

	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(temp, next, &g_videosys_dev->client_list, /* PRQA S 3673,0497,2810,1020,3432,0306,1021,3418 */
		node) {
		if ((temp->module_id == modules) && (temp->tgid == tgid)) {
			osal_list_del(&temp->node);
			osal_kfree(temp);
			g_videosys_dev->client_count[modules]--;
			g_videosys_dev->total_client_count--;
			break;
		}
	}
	if (g_videosys_dev->total_client_count == 0U) {
		g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_READY;
	}

	osal_sema_up(&g_videosys_dev->client_sem);

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(videosys_unregister_client);/*PRQA S 0307*/ /*Linux Macro*/


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static int32_t videosys_force_remove_client(void)
{
	int32_t ret = 0;
	struct videosys_client *temp, *next;

	if (g_videosys_dev == NULL) {
		(void)osal_pr_err("%s:%d: g_videosys_dev is NULL!\n", __func__, __LINE__);
		return -EFAULT;
	}

	ret = osal_sema_down_timeout(&g_videosys_dev->client_sem, CLIENT_SEMA_TIMEOUT);
	if (ret < 0) {
		(void)osal_pr_err("%s:%d: Fail to wait semaphore(ret=%d).\n", __func__, __LINE__, ret);
		return -EFAULT;
	}

	// Not need to kill client process
	if (g_videosys_dev->state == (uint32_t)VIDEOSYS_STATE_READY) {
		g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_PRE_EXIT;
		osal_sema_up(&g_videosys_dev->client_sem);
		return 0;
	}
	// Mask the state to refuse new client process
	g_videosys_dev->state = (uint32_t)VIDEOSYS_STATE_PRE_EXIT;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(temp, next, &g_videosys_dev->client_list, /* PRQA S 3673,0497,2810,1020,3432,0306,1021,3418 */
		node) {
		(void)osal_pr_info("%s:%d: Kill process(tgid=%d).\n", __func__, __LINE__, temp->tgid);
		kill(temp->tgid, SIGTERM);
		osal_msleep(10);
		kill(temp->tgid, SIGKILL);
	}
	
	// osal_msleep(1000);
	// //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	// //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	// //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	// //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	// //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	// osal_list_for_each_entry_safe(temp, next, &g_videosys_dev->client_list, /* PRQA S 3673,0497,2810,1020,3432,0306,1021,3418 */
	// 	node) {
	// 	osal_list_del(&temp->node);
	// 	osal_kfree(temp);
	// }

	osal_sema_up(&g_videosys_dev->client_sem);

	return ret;
}


#endif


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

#if 0
static const struct dev_pm_ops videosys_pm_ops = {
	.suspend		= videosys_suspend,
	.resume			= videosys_resume,
	.runtime_suspend	= videosys_runtime_suspend,
	.runtime_resume		= videosys_runtime_resume,
};
#endif

//coverity[HIS_metric_violation:SUPPRESS]
static int32_t videosys_init_resource(struct platform_device *pdev,
				struct videosys_dev *videosys) {
	int32_t ret = 0;
	struct device *dev;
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

#ifdef VIDEOSYS_SUPPORT_PM
	(void)pm_runtime_use_autosuspend(&pdev->dev);
	(void)pm_runtime_set_autosuspend_delay(&pdev->dev, VIDOESYS_PD_DELAY_TIME);
	(void)pm_runtime_set_active(&pdev->dev);
	(void)pm_runtime_enable(&pdev->dev);
#endif

#if 0
	videosys->regmaps = syscon_ipc_node_to_regmap(pdev->dev.of_node, 0);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL(videosys->regmaps)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		osal_pr_err("videosys failed to get regmap %ld\n", PTR_ERR(videosys->regmaps));
		return -EINVAL;
	}
	osal_pr_info("init regmap-reg :%p\n", videosys->regmaps);
#endif
	videosys->vpu_rst = devm_reset_control_get(&pdev->dev, "vpu_rst");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL(videosys->vpu_rst)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		dev_err(dev, "videosys failed to get vpu_rst\n");
		return -EINVAL;
	}
	videosys->jpu_rst = devm_reset_control_get(&pdev->dev, "jpu_rst");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL(videosys->jpu_rst)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		dev_err(dev, "videosys failed to get jpu_rst\n");
		return -EINVAL;
	}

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

static int32_t videosys_probe(struct platform_device *pdev)
{
	int32_t ret;
	uint32_t i;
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

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	videosys = (struct videosys_dev *)osal_kzalloc(sizeof(*videosys), 0);
	if (videosys == NULL) {
		dev_err(dev, "Failed to allocate videosys dev!\n");
		ret = -ENOMEM;
		videosys_send_diag_error_event((u16)EventIdSwVideosysDevProbeErr, (u8)ERR_SEQ_1, 0, __LINE__);
		return ret;
	}

	ret = videosys_init_resource(pdev, videosys);
	if (ret < 0) {
		osal_kfree(videosys);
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
	osal_sema_init(&videosys->client_sem, 1);
	osal_list_head_init(&videosys->client_list);
	for (i = 0U; i < VIDEOSYS_MODULE_MAX; i++) {
		videosys->client_count[i] = 0U;
		osal_waitqueue_init(&videosys->client_exit_wait_q[i]);
	}
	videosys->total_client_count = 0U;
	videosys->state = (uint32_t)VIDEOSYS_STATE_READY;
#endif

	g_videosys_dev = videosys;
	videosys_set_module_reset(VIDEOSYS_MODULE_JPU);
	videosys_set_module_reset(VIDEOSYS_MODULE_VPU);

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
	if (g_videosys_dev != NULL) {
		osal_kfree(g_videosys_dev);
		g_videosys_dev = NULL;
	}

#ifdef VIDEOSYS_SUPPORT_PM
	(void)pm_runtime_disable(&pdev->dev);
	(void)pm_runtime_set_suspended(&pdev->dev);
#endif

	dev_info(&pdev->dev, "%s success\n", __func__);

	return ret;
}

#if 0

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
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
struct ion_device *hb_ion_dev;

enum {
	VIDEOSYS_SUBMODULE_VPU,
	VIDEOSYS_SUBMODULE_JPU,
	VIDEOSYS_SUBMODULE_MAX
};
static struct platform_device *videosys_resource_pdev[VIDEOSYS_SUBMODULE_MAX];

extern int32_t vpu_probe(struct platform_device *pdev);
extern int32_t jpu_probe(struct platform_device *pdev);
extern int32_t vpu_remove(struct platform_device *pdev);
extern int32_t jpu_remove(struct platform_device *pdev);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void videosys_setting_ulimit(int32_t val)
{
	struct rlimit old, new;
	pid_t hb_pid = getpid();
	prlimit(hb_pid, RLIMIT_NOFILE, NULL, &old);
	(void)osal_pr_info("(%d) old ulimit -n:%ld\n", hb_pid, old.rlim_cur);
	new.rlim_cur = new.rlim_max = (rlim_t)val;
	prlimit(hb_pid, RLIMIT_NOFILE, &new, NULL);
	prlimit(hb_pid, RLIMIT_NOFILE, NULL, &old);
	(void)osal_pr_info("(%d) new ulimit -n:%ld\n", hb_pid, old.rlim_cur);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t hobot_videosys_module_init(void)
{
	int32_t ret = 0;
	struct platform_device *pdev;
	(void)osal_pr_info("%s start.\n", __func__);

	videosys_setting_ulimit(VIDEOSYS_MAX_ULIMIT_FD);

	// probe videosys and reset hw.
	pdev = qnx_drv_register_device("videosys", "hobot,j5-video-subsys", videosys_probe);
	if (pdev == NULL) {
		(void)osal_pr_err("%s: platform_driver_register failed\n", __func__);
		return -1;
	}

	// probe submodule and manage submodule resource.
	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev == NULL) {
		osal_pr_err("%s: hb_ion_dev is null.\n", __func__);
		return -1;
	}

	return ret;
}

extern bool videosys_runing;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void cleanup_submodule_handler(int sig)
{
	int32_t ret;
	if (sig != SIGTERM) {
		return ;
	}

	// Signal kill to all client process firstly.
	videosys_force_remove_client();

	// Make sure that all client process exit finish.
	ret = videosys_wait_all_client_exit();
	if (ret < 0) {
		(void)osal_pr_info("%s: Some client processes have not exited, skip cleanup.\n", __func__);
		return ;
	}

	// Then cleanup the driver resource.
	if (videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU] != NULL) {
		(void)osal_pr_info("%s: remove VIDEOSYS_SUBMODULE_VPU.\n", __func__);
		vpu_remove(videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU]);
		qnx_drv_release_device(videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU]);
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU] = NULL;
	}

	if (videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU] != NULL) {
		(void)osal_pr_info("%s: remove VIDEOSYS_SUBMODULE_JPU.\n", __func__);
		jpu_remove(videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU]);
		qnx_drv_release_device(videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU]);
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU] = NULL;
	}

	if (hb_ion_dev != NULL) {
		osal_free(hb_ion_dev);
		hb_ion_dev = NULL;
	}

	videosys_runing = false;
}

static void *vpu_probe_thread(void *arg)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("jpu", NULL, jpu_probe);
	if (pdev != NULL) {
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_JPU] = pdev;
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	}
	return NULL;
}

static void *jpu_probe_thread(void *arg)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("vpu", NULL, vpu_probe);
	if (pdev != NULL) {
		videosys_resource_pdev[VIDEOSYS_SUBMODULE_VPU] = pdev;
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	}
	return NULL;
}

int32_t hobot_videosys_register_submodule(void)
{
	int32_t ret;
	pthread_t tmp_tid;

	// 1. execute submodule probe
	ret = pthread_create(&tmp_tid, NULL, (void*(*)(void*))jpu_probe_thread, NULL);
	if (ret != 0) {
		osal_pr_err("Can not probe jpu.\n");
		return -1;
	}

	ret = pthread_create(&tmp_tid, NULL, (void*(*)(void*))vpu_probe_thread, NULL);
	if (ret != 0) {
		osal_pr_err("Can not probe vpu.\n");
		return -1;
	}

	// 2. register submodule cleanup
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = cleanup_submodule_handler;
	sa.sa_flags = 0;
	if (sigaction(SIGTERM, &sa, NULL) < 0) {
        perror("sigaction SIGTERM failed");
        return -1;
    }
	return 0;
}

MODULE_AUTHOR("Zhu Lei<lei.zhu@horizon.com>");
MODULE_DESCRIPTION("J5 Video driver");
MODULE_LICENSE("GPL v2");

