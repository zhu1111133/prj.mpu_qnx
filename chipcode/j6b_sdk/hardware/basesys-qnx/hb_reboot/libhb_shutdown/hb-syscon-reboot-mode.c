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

#define DTS_MODE_NAME_LEN 32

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
			osal_pr_err("%s: failed to get %s, %d\n", __func__, _name, ret); \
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
	uint32_t main_magic;/**< magic of os reboot */
	uint32_t wholeoff_magic;	/**< magic of system off */
	uint32_t whole_magic; /**< magic of system reboot */
	bool osoff_flag;	/**< flag of osoff */
#ifdef __KERNEL__
	struct notifier_block reboot_blk;
#endif
};

/**
 * @global_var reboot mode syscon global information
 * @NO{S15E07C01}
 */
static struct hb_syscon_reboot_mode *g_hb_syscon_rbm = NULL;

#ifndef __KERNEL__

/**
 * @struct reboot_mode_info
 * @brief Define the reboot mode name, index and magic information
 * @NO{S15E07C01}
 */
struct reboot_mode_info {
	char *mode_name; /**< reboot mode name */
	uint32_t mode_id; /**< reboot mode index */
	uint32_t magic; /**< reboot mode magic */
};

/**
 * @global_var reboot mode index, reboot name and reboot magic information
 * @NO{S15E07C01}
 */
static struct reboot_mode_info reboot_mode_arr[] = {
	{"normal", (uint32_t)SHUTDOWN_MODE_NORMAL, 0},
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{"main", (uint32_t)SHUTDOWN_MODE_OS_REBOOT, 0},
#endif
	{"osoff", (uint32_t)SHUTDOWN_MODE_OS_OFF, 0},
	{"whole", (uint32_t)SHUTDOWN_MODE_SYS_REBOOT, 0},
	{"wholeoff", (uint32_t)SHUTDOWN_MODE_SYS_OFF, 0},
	{"recovery", (uint32_t)SHUTDOWN_MODE_RECOVERY, 0},
	{"bootloader", (uint32_t)SHUTDOWN_MODE_BOOTLOADER, 0},
	{"usb-download", (uint32_t)SHUTDOWN_MODE_USB_DOWNLOAD, 0},
	{"uart-download", (uint32_t)SHUTDOWN_MODE_UART_DOWNLOAD, 0},
	{"flash", (uint32_t)SHUTDOWN_MODE_FLASH, 0},
	{"usb-download-sec", (uint32_t)SHUTDOWN_MODE_USB_DOWNLOAD_SEC, 0},
	{"uart-download-sec", (uint32_t)SHUTDOWN_MODE_UART_DOWNLOAD_SEC, 0},
	{"flash-sec", (uint32_t)SHUTDOWN_MODE_FLASH_SEC, 0},
};

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Reboot mode index get by name
 *
 * @param[in] name: reboot mode name
 * @param[out] mode: reboot mode index
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read reboot_mode_arr
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t shutdown_mode_get_byname(char *name, uint32_t *mode)
{
	int32_t ret = -EINVAL;
	uint32_t i = 0;
	struct reboot_mode_info *mode_info = NULL;
	uint32_t mode_info_max = (uint32_t)ARRAY_SIZE(reboot_mode_arr);

	for (i = 0; i < mode_info_max; i++) {
		mode_info = &reboot_mode_arr[i];
		if (strcmp(name, mode_info->mode_name) == 0) {
			*mode = mode_info->mode_id;
			ret = 0;
		}
	}

	return ret;
}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Reboot mode magic get by mode_id
 *
 * @param[in] mode_id: reboot mode index
 *
 * @return the reboot mode magic
 *
 * @data_read reboot_mode_arr
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t shutdown_mode_magic_get(uint32_t mode_id)
{
	uint32_t i = 0;
	struct reboot_mode_info *mode_info = NULL;
	uint32_t mode_info_max = (uint32_t)ARRAY_SIZE(reboot_mode_arr);

	for (i = 0; i < mode_info_max; i++) {
		mode_info = &reboot_mode_arr[i];
		if (mode_id == mode_info->mode_id) {
			return mode_info->magic;
		}
	}

	return 0;
}


/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Reboot mode id get by mode_magic
 *
 * @param[in] mode_magic: reboot mode magic
 *
 * @return the reboot mode index
 *
 * @data_read reboot_mode_arr
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t shutdown_mode_id_get(uint32_t mode_magic)
{
	uint32_t i = 0;
	struct reboot_mode_info *mode_info = NULL;
	uint32_t mode_info_max = (uint32_t)ARRAY_SIZE(reboot_mode_arr);

	for (i = 0; i < mode_info_max; i++) {
		mode_info = &reboot_mode_arr[i];
		if (mode_magic == mode_info->magic) {
			return mode_info->mode_id;
		}
	}

	return 0;
}
#endif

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

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Reboot mode driver version get from Rcore
 *
 * @param[in] hb_syscon_rbm: reboot mode syscon information
 * @param[out] version: reboot mode driver version
 *
 * @retval 0: Success
 * @retval !0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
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

	*version = (uint32_t)le32_to_cpu(res.a1);

	return 0;
}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Reboot mode driver version get from device-tree
 *
 * @param[in] pdev: the platform device pointer
 * @param[out] major_version: reboot mode driver major version
 * @param[out] minor_version: reboot mode driver minor version
 * @param[out] patch_version: reboot mode driver patch version
 *
 * @retval 0: Success
 * @retval !0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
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
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Function that check reboot mode driver version is match or not
 *
 * @param[in] pdev: the platform device pointer
 * @param[in] hb_syscon_rbm: reboot mode syscon information
 *
 * @retval 0: Success
 * @retval !0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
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

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Reboot mode syscon information get
 *
 * @param[in] pdev: the platform device pointer
 * @param[in] hb_syscon_rbm: reboot mode syscon information
 *
 * @retval 0: Success
 * @retval !0: Error code on failure
 *
 * @data_read None
 * @data_updated reboot_mode_arr
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_syscon_reboot_mode_info_probe(struct platform_device *pdev, struct hb_syscon_reboot_mode *hb_syscon_rbm)
{
	int32_t ret;
	struct device_node *dev_node = pdev->dev.of_node;
	uint32_t *fid = &hb_syscon_rbm->fid;
	uint32_t *g_cmd = &hb_syscon_rbm->g_cmd;
	uint32_t *s_cmd = &hb_syscon_rbm->s_cmd;
	uint32_t *v_cmd = &hb_syscon_rbm->v_cmd;
	uint32_t i = 0;
	struct reboot_mode_info *mode_info = NULL;
	uint32_t mode_info_max = (uint32_t)ARRAY_SIZE(reboot_mode_arr);
	char dts_mode_str[DTS_MODE_NAME_LEN] = {0};

	READ_OFPROP_U32(dev_node, "fid", fid);
	READ_OFPROP_U32(dev_node, "g_cmd", g_cmd);
	READ_OFPROP_U32(dev_node, "s_cmd", s_cmd);
	READ_OFPROP_U32(dev_node, "v_cmd", v_cmd);

	for (i = 0; i < mode_info_max; i++) {
		mode_info = &reboot_mode_arr[i];
		memset(dts_mode_str, 0, DTS_MODE_NAME_LEN);
		//coverity[cert_err33_c_violation:SUPPRESS]
		snprintf(dts_mode_str, DTS_MODE_NAME_LEN, "mode-%s", mode_info->mode_name);
		READ_OFPROP_U32(dev_node, dts_mode_str, (&(mode_info->magic)));
		// osal_pr_err("dts:%s, magic:0x%x\n", dts_mode_str, mode_info->magic);
	}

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
/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief Reboot mode set operation function
 *
 * @param[in] magic: the reboot magic value
 *
 * @retval 0: Success
 * @retval !0: Error code on failure
 *
 * @data_read g_hb_syscon_rbm
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_syscon_reboot_mode_reboot_handler(uint32_t magic)
{
	struct arm_smccc_res res;
	struct hb_syscon_reboot_mode *hb_syscon_rbm = g_hb_syscon_rbm;

	if (hb_syscon_rbm == NULL) {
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

/**
 * @NO{S15E07C01I0003}
 * @ASIL{B}
 * @brief Reboot mode set
 *
 * @param[in] mode: the reboot mode id
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t shutdown_mode_set(uint32_t mode)
{
	uint32_t magic = 0;

	osal_pr_info("%s: mode: %d\n", __func__, mode);

	magic = shutdown_mode_magic_get(mode);
	if (magic == 0U) {
		magic = shutdown_mode_magic_get((int)SHUTDOWN_MODE_NORMAL);
		osal_pr_warn("mode:%u is invalid, use normal mode\n", mode);
	}

	return hb_syscon_reboot_mode_reboot_handler(magic);
}

/**
 * @NO{S15E07C01I0003}
 * @ASIL{B}
 * @brief Reboot mode get
 *
 * @param[out] mode: the reboot mode id
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t shutdown_mode_get(uint32_t *mode)
{
	struct arm_smccc_res res;
	struct hb_syscon_reboot_mode *hb_syscon_rbm = g_hb_syscon_rbm;

	if (hb_syscon_rbm == NULL) {
		osal_pr_err("hb_syscon_reboot_mode is NULL\n");
		return -EINVAL;
	}

	qnx_privilege_enable();

	arm_smccc_smc(hb_syscon_rbm->fid, (uintptr_t)hb_syscon_rbm->g_cmd,
			0, 0, 0, 0, 0,
			SMC_CLIENT_ID_LINUX_DEFAULT, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %ld\n", __func__,
			 res.a0);

		return (int32_t)res.a0;
	}
	*mode = shutdown_mode_id_get((uint32_t)res.a1);

	return 0;
}
#endif

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief This function is a probe function for the hb_syscon_reboot_mode device driver.
 *
 * @param[in] *pdev: Pointer to the platform_device structure of the device being probed.
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated g_hb_syscon_rbm
 * @compatibility None
 *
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
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(hb_syscon_rbm);
		return ret;
	}

	if (reboot_mode_version_check(pdev, hb_syscon_rbm) != 0) {
		osal_pr_err("reboot mode driver version check failed\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(hb_syscon_rbm);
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hb_reboot_mode_probe(struct platform_device *pdev)
{
	return hb_syscon_reboot_mode_probe(pdev);
}
#endif
