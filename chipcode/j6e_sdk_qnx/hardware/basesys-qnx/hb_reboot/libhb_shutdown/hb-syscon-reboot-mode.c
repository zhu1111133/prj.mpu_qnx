/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: hb-syscon-reboot-mode.c
 * @
 * @NO{S15E07C01}
 * @ASIL{B}
 */

#ifdef __KERNEL__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/reboot.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon.h>
#include <linux/reboot-mode.h>
#else
#include <stdio.h>
#include <errno.h>
#include <osal.h>

#include <hb_shutdown.h>
#include "smccc-call.h"

#define le16_to_cpu(val) (val)
#define le32_to_cpu(val) (val)
#define le64_to_cpu(val) (val)
#endif

#define REBOOT_MODE_MAJOR_VERSION(ver) (((ver) >> 24U) & 0xffU)
#define REBOOT_MODE_MINOR_VERSION(ver) (((ver) >> 16U) & 0xffU)
#define REBOOT_MODE_PATCH_VERSION(ver) (((ver) >> 0U) & 0xffU)

#define REBOOT_MODE_VERSION_MATCH(_major, _minor, _version) \
    (((_major) == REBOOT_MODE_MAJOR_VERSION(_version)) && \
    	((_minor) >= REBOOT_MODE_MINOR_VERSION(_version)))

#define SMC_CLIENT_ID_LINUX_DEFAULT (0xdead0000U)

#define READ_OFPROP_U32(_node, _name, _dst)				\
		ret = of_property_read_u32(_node, _name, _dst);		\
		if (ret != 0) {						\
			osal_pr_err("%s: failed to get " _name " %d\n", __func__, ret); \
			return ret;					\
		}

#define READ_OFPROP_U32_INDEX(_node, _name, _idx, _dst)				\
	ret = of_property_read_u32_index(_node, _name, _idx, _dst);		\
	if (ret != 0) {						\
		osal_pr_err("%s: failed to get " _name " %d\n", __func__, ret); \
		return ret;					\
	}
/**
 * @struct hb_syscon_reboot_mode
 * @brief Define the descriptor of reboot mode
 * @NO{S15E07C01}
 */
struct hb_syscon_reboot_mode {
#ifdef __KERNEL__
	struct reboot_mode_driver reboot;	/**< struct of reboot mode driver */
#endif
	uint32_t fid;	/**< Function id of smc call */
	uint32_t g_cmd;	/**< call id of smc call to get reboot mode */
	uint32_t s_cmd;	/**< call id of smc call to set reboot mode */
	uint32_t v_cmd;	/**< call id of smc call to get reboot mode driver version */
	uint32_t osoff_magic;	/**< magic of osoff */
	uint32_t osreboot_magic;/**< magic of os reboot */
	uint32_t sysoff_magic;	/**< magic of system off */
	uint32_t sysreboot_magic; /**< magic of system reboot */
	bool osoff_flag;	/**< flag of osoff */
#ifdef __KERNEL__
	struct notifier_block reboot_blk;
#endif
};

struct hb_syscon_reboot_mode *g_hb_syscon_rbm = NULL;

#ifdef __KERNEL__
/**
 * @NO{S15E07C01}
 * @ASIL{B}
 * @brief: This is a static function that sets reboot mode
 *
 * @param[in] *reboot: A pointer to a reboot_mode_driver struct
 * @param[in] magic: Magic of reboot mode
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_syscon_reboot_mode_write(struct reboot_mode_driver *reboot,
				    uint32_t magic)
{
	struct hb_syscon_reboot_mode *hb_syscon_rbm;
	struct arm_smccc_res res;

	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
	hb_syscon_rbm = container_of(reboot, struct hb_syscon_reboot_mode, reboot);

	if (hb_syscon_rbm->osoff_flag)
		return 0;

	qnx_privilege_enable();

	arm_smccc_smc(hb_syscon_rbm->fid, (uintptr_t)hb_syscon_rbm->s_cmd,
			(uintptr_t)magic, 0, 0, 0, 0,
			SMC_CLIENT_ID_LINUX_DEFAULT, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %ld\n", __func__,
			 res.a0);

		return (int32_t)res.a0;
	}

	return 0;
}
#endif

static int32_t reboot_mode_drv_version_get(struct hb_syscon_reboot_mode *hb_syscon_rbm, uint32_t *version)
{
	struct arm_smccc_res res;

	qnx_privilege_enable();

	arm_smccc_smc(hb_syscon_rbm->fid, (uintptr_t)hb_syscon_rbm->v_cmd, \
			0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %d\n", __func__,
			(int32_t) res.a0);
		return (int32_t)res.a0;
	}

	*version = le32_to_cpu(res.a1);

	return 0;
}

static int32_t reboot_mode_dev_version_get(struct platform_device *pdev, uint32_t *major_version, uint32_t *minor_version, uint32_t *patch_version)
{
	int32_t ret;
	struct device_node *dev_node = pdev->dev.of_node;

	READ_OFPROP_U32_INDEX(dev_node, "version", 0, major_version);
	READ_OFPROP_U32_INDEX(dev_node, "version", 1, minor_version);
	READ_OFPROP_U32_INDEX(dev_node, "version", 2, patch_version);

	return 0;
}
/**
 * @NO{S15E07C01}
 * @ASIL{B}
 * @brief: This is a static function that check reboot mode driver version is match or not
 *
 * @param[in] *pdev: A pointer to a platform_device struct
 * @param[in] *hb_syscon_rbm: A pointer to a hb_syscon_reboot_mode struct
 * @retval 0: Success
 * @retval negative: Error code on failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t reboot_mode_version_check(struct platform_device *pdev,
		struct hb_syscon_reboot_mode *hb_syscon_rbm)
{
	uint32_t version = 0;
	uint32_t major_version = 0;
	uint32_t minor_version = 0;
	uint32_t patch_version = 0;
	int32_t ret = 0;

	ret = reboot_mode_drv_version_get(hb_syscon_rbm, &version);
	if (ret != 0) {
		osal_pr_err("%s: failed to get reboot mode driver version\n", __func__);
		return ret;
	}

	ret = reboot_mode_dev_version_get(pdev, &major_version, &minor_version, &patch_version);
	if (ret != 0) {
		osal_pr_err("%s: failed to get reboot mode device version\n", __func__);
		return ret;
	}

	if (!REBOOT_MODE_VERSION_MATCH(major_version, minor_version, version)) {
		osal_pr_err("reboot mode version is not matched, device version:"
			"%d.%d.%d, driver version:%d.%d.%d\n",
			major_version, minor_version, patch_version,
			REBOOT_MODE_MAJOR_VERSION(version),
			REBOOT_MODE_MINOR_VERSION(version),
			REBOOT_MODE_PATCH_VERSION(version));
		return -1;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_syscon_reboot_mode_info_probe(struct platform_device *pdev, struct hb_syscon_reboot_mode *hb_syscon_rbm)
{
	int32_t ret;
	struct device_node *dev_node = pdev->dev.of_node;
	uint32_t *fid = &hb_syscon_rbm->fid;
	uint32_t *g_cmd = &hb_syscon_rbm->g_cmd;
	uint32_t *s_cmd = &hb_syscon_rbm->s_cmd;
	uint32_t *v_cmd = &hb_syscon_rbm->v_cmd;
	uint32_t *osoff_magic = &hb_syscon_rbm->osoff_magic;
	uint32_t *osreboot_magic = &hb_syscon_rbm->osreboot_magic;
	uint32_t *sysoff_magic = &hb_syscon_rbm->sysoff_magic;
	uint32_t *sysreboot_magic = &hb_syscon_rbm->sysreboot_magic;

	READ_OFPROP_U32(dev_node, "fid", fid);
	READ_OFPROP_U32(dev_node, "g_cmd", g_cmd);
	READ_OFPROP_U32(dev_node, "s_cmd", s_cmd);
	READ_OFPROP_U32(dev_node, "v_cmd", v_cmd);
	READ_OFPROP_U32(dev_node, "mode-osoff", osoff_magic);
	READ_OFPROP_U32(dev_node, "mode-main", osreboot_magic);
	READ_OFPROP_U32(dev_node, "mode-whole", sysreboot_magic);
	READ_OFPROP_U32(dev_node, "mode-wholeoff", sysoff_magic);

	return 0;
}

#ifdef __KERNEL__
static int32_t hb_syscon_reboot_mode_reboot_handler(struct notifier_block *this,
				unsigned long event, void *ptr)
{
	struct arm_smccc_res res;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
	struct hb_syscon_reboot_mode *hb_syscon_rbm =
		container_of(this, struct hb_syscon_reboot_mode, reboot_blk);

	if ((unsigned)SYS_POWER_OFF != event)
		return NOTIFY_DONE;

	qnx_privilege_enable();

	arm_smccc_smc(hb_syscon_rbm->fid, (uintptr_t)hb_syscon_rbm->s_cmd,
			(uintptr_t)hb_syscon_rbm->osoff_magic, 0, 0, 0, 0,
			SMC_CLIENT_ID_LINUX_DEFAULT, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %ld\n", __func__,
			 res.a0);

		return (int32_t)res.a0;
	}
	hb_syscon_rbm->osoff_flag = (bool)1;

	return 0;
}
#else
static int32_t hb_syscon_reboot_mode_reboot_handler(uint32_t magic)
{
	struct arm_smccc_res res;
	struct hb_syscon_reboot_mode *hb_syscon_rbm = g_hb_syscon_rbm;

	if (!hb_syscon_rbm) {
		osal_pr_err("hb_syscon_reboot_mode is NULL\n");
		return -EINVAL;
	}

	qnx_privilege_enable();

	arm_smccc_smc(hb_syscon_rbm->fid, (uintptr_t)hb_syscon_rbm->s_cmd,
			(uintptr_t)magic, 0, 0, 0, 0,
			SMC_CLIENT_ID_LINUX_DEFAULT, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %ld\n", __func__,
			 res.a0);

		return (int32_t)res.a0;
	}
	hb_syscon_rbm->osoff_flag = (bool)1;

	return 0;
}

int32_t shutdown_mode_set(uint32_t mode)
{
	uint32_t magic = 0;
	struct hb_syscon_reboot_mode *hb_syscon_rbm = g_hb_syscon_rbm;

	osal_pr_info("%s\n", __func__);

	if (!hb_syscon_rbm) {
		osal_pr_err("hb_syscon_reboot_mode is NULL\n");
		return -EINVAL;
	}

	switch (mode) {
	case SHUTDOWN_MODE_OS_REBOOT:
		magic = hb_syscon_rbm->osreboot_magic;
		osal_pr_info("%s, mode:osreboot magic:0x%x\n", __func__, magic);
		break;
	case SHUTDOWN_MODE_OS_OFF:
		magic = hb_syscon_rbm->osoff_magic;
		osal_pr_info("%s, mode:osoff magic:0x%x\n", __func__, magic);
		break;
	case SHUTDOWN_MODE_SYS_REBOOT:
		magic = hb_syscon_rbm->sysreboot_magic;
		osal_pr_info("%s, mode:sysreboot magic:0x%x\n", __func__, magic);
		break;
	case SHUTDOWN_MODE_SYS_OFF:
		magic = hb_syscon_rbm->sysoff_magic;
		osal_pr_info("%s, mode:sysoff magic:0x%x\n", __func__, magic);
		break;
	default:
		osal_pr_err("shutdown mode is invalid: %u\n", mode);
		return -EINVAL;
	}

	return hb_syscon_reboot_mode_reboot_handler(magic);
}
#endif

/**
 * @NO{S15E07C01}
 * @ASIL{B}
 * @brief: This function is a probe function for the hb_syscon_reboot_mode device driver.
 *
 * @param[in] *pdev: Pointer to the platform_device structure of the device being probed.
 * @retval 0: Success
 * @retval negative: Error code on failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_syscon_reboot_mode_probe(struct platform_device *pdev)
{
	int32_t ret;
	struct hb_syscon_reboot_mode *hb_syscon_rbm = NULL;
#ifdef __KERNEL__
	struct device *dev = &pdev->dev;
	struct reboot_mode_driver *rmode_drv = NULL;
#endif

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	hb_syscon_rbm = osal_malloc(sizeof(*hb_syscon_rbm));
	if (hb_syscon_rbm == NULL)
		return -ENOMEM;

	memset(hb_syscon_rbm, 0, sizeof(*hb_syscon_rbm));

#ifdef __KERNEL__
	rmode_drv = &hb_syscon_rbm->reboot;
	rmode_drv->dev = dev;
	rmode_drv->write = hb_syscon_reboot_mode_write;
	hb_syscon_rbm->osoff_flag = (bool)0;

	hb_syscon_rbm->reboot_blk.notifier_call = hb_syscon_reboot_mode_reboot_handler;
	register_reboot_notifier(&hb_syscon_rbm->reboot_blk);
#else
	hb_syscon_rbm->osoff_flag = (bool)0;
#endif

	ret = hb_syscon_reboot_mode_info_probe(pdev, hb_syscon_rbm);
	if (ret != 0) {
		osal_pr_err("failed to get reboot mode info\n");
		return ret;
	}

	if (reboot_mode_version_check(pdev, hb_syscon_rbm) != 0) {
		osal_pr_err("reboot mode driver version check failed\n");
		return -1;
	}

	g_hb_syscon_rbm = hb_syscon_rbm;

#ifdef __KERNEL__
	ret = devm_reboot_mode_register(dev, rmode_drv);
	if (ret != 0)
		dev_err(dev, "can't register reboot mode\n");
#endif

	return ret;
}

#ifdef __KERNEL__
static const struct of_device_id hb_syscon_reboot_mode_of_match[] = {
	{ .compatible = "j6x,syscon-reboot-mode" },
	{}
};
MODULE_DEVICE_TABLE(of, hb_syscon_reboot_mode_of_match);

static struct platform_driver hb_syscon_reboot_mode_driver = {
	.probe = hb_syscon_reboot_mode_probe,
	.driver = {
		.name = "j6x,syscon-reboot-mode",
		.of_match_table = hb_syscon_reboot_mode_of_match,
	},
};
module_platform_driver(hb_syscon_reboot_mode_driver);

MODULE_AUTHOR("Xin Zhu <xin01.zhu@horizon.cc>");
MODULE_DESCRIPTION("SYSCON reboot mode driver");
MODULE_LICENSE("GPL v2");
#else
int32_t hb_reboot_mode_probe(struct platform_device *pdev)
{
	return hb_syscon_reboot_mode_probe(pdev);
}
#endif

