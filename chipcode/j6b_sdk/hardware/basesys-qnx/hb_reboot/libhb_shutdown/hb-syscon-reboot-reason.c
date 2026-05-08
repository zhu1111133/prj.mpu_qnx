/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: hb-syscon-reboot-reason.c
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
#include <linux/panic_notifier.h>
#include <linux/arm-smccc.h>
#include <linux/debugfs.h>
#else
#include <stdio.h>
#include <errno.h>
#include <sys/mman.h>
#include <osal.h>
#include <hb_shutdown.h>

#include "smccc-call.h"

#define le16_to_cpu(val) (val)
#define le32_to_cpu(val) (val)
#define le64_to_cpu(val) (val)
#endif

#define REBOOT_REASON_MAJOR_VERSION(ver) (((ver) >> 24U) & 0xffU)
#define REBOOT_REASON_MINOR_VERSION(ver) (((ver) >> 16U) & 0xffU)
#define REBOOT_REASON_PATCH_VERSION(ver) (((ver) >> 0U) & 0xffU)

#define REBOOT_REASON_VERSION_MATCH(_major, _minor, _version) \
    (((_major) == REBOOT_REASON_MAJOR_VERSION(_version)) && \
    	((_minor) >= REBOOT_REASON_MINOR_VERSION(_version)))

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
 * @struct syscon_reboot_reason
 * @brief Define the descriptor of reboot reason
 * @NO{S15E07C01}
 */
struct syscon_reboot_reason {
	uint32_t panic_magic;	/**< A magic value that is written to the reboot reason register in case of a kernel panic. */
	uint32_t reboot_magic;	/**< A magic value that is written to the reboot reason register in case of a kernel reboot. */
	uint32_t fid;	/**< Function id of smc call */
	uint32_t g_cmd;	/**< call id of smc call to get reboot reason */
	uint32_t s_cmd;	/**< call id of smc call to set reboot reason */
	uint32_t v_cmd;	/**< call id of smc call to get reboot reason driver version */
#ifdef __KERNEL__
	struct notifier_block panic_blk;	/**< A notifier block that is used to register for kernel panic events */
	struct notifier_block reboot_blk;	/**< A notifier block that is used to register for system reboot events */
#endif
	uint8_t reason_name[16]; /**< Name of current reboot reason */
};

static struct syscon_reboot_reason *g_syscon_rbr = NULL;

/**
 * @NO{S15E07C01}
 * @ASIL{B}
 * @brief This is a static function that sets reboot reason
 *
 * @param[in] *syscon_rbr: A pointer to a syscon_reboot_reason struct
 * @param[in] magic: Magic of reboot reason
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_reboot_reason_set(struct syscon_reboot_reason *syscon_rbr,
					uint32_t magic)
{
	struct arm_smccc_res res;

	// osal_pr_info("%s: reason:0x%x\n", __func__, magic);

#ifndef __KERNEL__
	qnx_privilege_enable();
#endif
	arm_smccc_smc(syscon_rbr->fid, (uintptr_t)syscon_rbr->s_cmd,
			(uintptr_t)magic, 0, 0, 0, 0,
			SMC_CLIENT_ID_LINUX_DEFAULT, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %d\n", __func__,
			(int32_t) res.a0);
	}

	return;
}

/**
 * @NO{S15E07C01}
 * @ASIL{B}
 * @brief This is a static function that gets reboot reason
 *
 * @param[in] *syscon_rbr: A pointer to a syscon_reboot_reason struct
 * @param[out] *reason: A pointer that save reboot reason
 * @param[out] *timestamp: A pointer that save reboot timestamp
 * @param[out] *reason_name: A pointer that save reboot reason name
 * @retval 0: Success
 * @retval !=0: Error code on failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_reboot_reason_get(struct syscon_reboot_reason *syscon_rbr,
					uint32_t *reason, uint64_t *timestamp)
{
	struct arm_smccc_res res;
	phys_addr_t addr;

#ifdef __KERNEL__
	addr = virt_to_phys(syscon_rbr->reason_name);
#else
	int ret = 0;

	ret = mem_offset64(syscon_rbr->reason_name, NOFD, 1, (off64_t *)&addr, NULL);
	if (ret != 0) {
		osal_pr_err("get reason_name paddr error. ret:%d\n", ret);
		return ret;
	}

	qnx_privilege_enable();
#endif

	arm_smccc_smc(syscon_rbr->fid, (uintptr_t)syscon_rbr->g_cmd,
			addr, 0, 0, 0, 0,
			SMC_CLIENT_ID_LINUX_DEFAULT, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %ld\n", __func__,
			res.a0);

		return (int32_t)res.a0;
	}

	*reason = (uint32_t)le32_to_cpu(res.a1);
	*timestamp = le64_to_cpu(res.a2);

	return 0;
}

#ifdef __KERNEL__
/**
 * @NO{S15E07C01}
 * @ASIL{B}
 * @brief This is a static function that serves as a panic handler to save reset reason for a panic event.
 *
 * @param[in] *this: A pointer to a notifier_block struct, which is used to register the function with the kernel.
 * @param[in] event: An unsigned long integer representing the type of event that occurred.
 * @param[in] *ptr: A void pointer that can be used to pass additional data to the function.
 * @retval 0: Success
 * @retval negative: Error code on failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t reboot_reason_panic_handler(struct notifier_block *this,
				unsigned long event, void *ptr)
{
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
	struct syscon_reboot_reason *syscon_rbr =
		container_of(this, struct syscon_reboot_reason, panic_blk);

	hb_reboot_reason_set(syscon_rbr, syscon_rbr->panic_magic);

	return NOTIFY_DONE;
}

/**
 * @NO{S15E07C01}
 * @ASIL{B}
 * @brief This is a static function that serves as a reboot handler to save reset reason for a reboot event.
 *
 * @param[in] *this: A pointer to a notifier_block struct, which is used to register the function with the kernel.
 * @param[in] event: An unsigned long integer representing the type of event that occurred.
 * @param[in] *ptr: A void pointer that can be used to pass additional data to the function.
 * @retval 0: Success
 * @retval negative: Error code on failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t reboot_reason_reboot_handler(struct notifier_block *this,
				unsigned long event, void *ptr)
{
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
	/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
	struct syscon_reboot_reason *syscon_rbr =
		container_of(this, struct syscon_reboot_reason, reboot_blk);

	hb_reboot_reason_set(syscon_rbr, syscon_rbr->reboot_magic);

	return NOTIFY_DONE;
}
#else

/**
 * @NO{S15E07C01I0001}
 * @ASIL{B}
 * @brief set reboot reason
 *
 * @param[in] reason: the reboot reason id
 *
 * @retval 0: Success
 * @retval !0: Error code on failure
 *
 * @data_read g_syscon_rbr
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t shutdown_reason_set(uint32_t reason)
{
	struct syscon_reboot_reason *syscon_rbr = g_syscon_rbr;

	if (syscon_rbr == NULL) {
		osal_pr_err("syscon_reboot_reason is NULL\n");
		return -EINVAL;
	}

	switch (reason) {
	case (int)SHUTDOWN_REASON_REBOOT:
		osal_pr_info("%s: reason: reboot\n", __func__);
		hb_reboot_reason_set(syscon_rbr, syscon_rbr->reboot_magic);
		break;
	case (int)SHUTDOWN_REASON_PANIC:
		osal_pr_info("%s: reason: panic\n", __func__);
		hb_reboot_reason_set(syscon_rbr, syscon_rbr->panic_magic);
		break;
	default:
		osal_pr_err("shutdown reason is invalid\n");
		break;
	}

	return 0;
}

/**
 * @NO{S15E07C01I0002}
 * @ASIL{B}
 * @brief get reboot reason
 *
 * @param[out] reason: the reboot reason id
 * @param[out] timestamp: the reboot time
 *
 * @retval 0: Success
 * @retval !0: Error code on failure
 *
 * @data_read g_syscon_rbr
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
/* coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02 */
int32_t shutdown_reason_get(uint32_t *reason, uint64_t *timestamp)
{
	int32_t ret = 0;
	struct syscon_reboot_reason *syscon_rbr = g_syscon_rbr;

	if (reason == NULL || timestamp == NULL) {
		osal_pr_err("Parameter is NULL\n");
		return -EINVAL;
	}

	if (syscon_rbr == NULL) {
		osal_pr_err("syscon_reboot_reason is NULL\n");
		return -EINVAL;
	}

	ret = hb_reboot_reason_get(syscon_rbr, reason, timestamp);
	return ret;
}
#endif

static int32_t reboot_reason_drv_version_get(struct syscon_reboot_reason *syscon_rbr, uint32_t *version)
{
	struct arm_smccc_res res = {0};

#ifndef __KERNEL__
	qnx_privilege_enable();
#endif
	arm_smccc_smc(syscon_rbr->fid, (uintptr_t)syscon_rbr->v_cmd, \
			0, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0UL) {
		osal_pr_err("%s: return failed with status %d\n", __func__,
			(int32_t) res.a0);

		return (int32_t)res.a0;
	}

	*version = (uint32_t)le32_to_cpu(res.a1);

	return 0;
}

static int32_t reboot_reason_dev_version_get(struct platform_device *pdev, uint32_t *major_version, uint32_t *minor_version, uint32_t *patch_version)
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
 * @brief This is a static function that check reboot reason driver version is match or not
 *
 * @param[in] *pdev: A pointer to a platform_device struct
 * @param[in] *syscon_rbr: A pointer to a syscon_reboot_reason struct
 * @retval 0: Success
 * @retval negative: Error code on failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t reboot_reason_version_check(struct platform_device *pdev,
		struct syscon_reboot_reason *syscon_rbr)
{
	uint32_t version = 0;
	uint32_t major_version = 0;
	uint32_t minor_version = 0;
	uint32_t patch_version = 0;
	int32_t ret = 0;

	ret = reboot_reason_drv_version_get(syscon_rbr, &version);
	if (ret != 0) {
		osal_pr_err("%s: failed to get reboot reason driver version\n", __func__);
		return ret;
	}

	ret = reboot_reason_dev_version_get(pdev, &major_version, &minor_version, &patch_version);
	if (ret != 0) {
		osal_pr_err("%s: failed to get device version\n", __func__);
		return ret;
	}

	if (!REBOOT_REASON_VERSION_MATCH(major_version, minor_version, version)) {
		osal_pr_err("reboot reason version is not matched, device version:"
			"%d.%d.%d, driver version:%d.%d.%d\n",
			major_version, minor_version, patch_version,
			REBOOT_REASON_MAJOR_VERSION(version),
			REBOOT_REASON_MINOR_VERSION(version),
			REBOOT_REASON_PATCH_VERSION(version));
		return -1;
	}

	return 0;
}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief This is a static function that show reboot reason
 *
 * @param[in] *s: A pointer to a seq_file struct
 * @param[in] *data: A pointer to data
 * @retval 0: Success
 * @retval negative: Error code on failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int reboot_reason_show(struct seq_file *s, void *data)
{
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct syscon_reboot_reason *syscon_rbr = s->private;
	uint32_t reason = 0U;
	uint64_t timestamp = 0U;

	hb_reboot_reason_get(syscon_rbr, &reason, &timestamp);

	seq_printf(s, "%llu 0x%08x %s\n", timestamp, reason, syscon_rbr->reason_name);

	return 0;
}

/* coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01 */
static int reboot_reason_open(struct inode *inode, struct file *file)
{
	return single_open(file, reboot_reason_show, inode->i_private);
}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief This is a static function that write reboot reason
 *
 * @param[in] file: pointer to a file struct
 * @param[in] buf: buffer to data
 * @param[in] len: the buffer length
 * @param[in] ppos: the file pointer position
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
/* coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01 */
static ssize_t reboot_reason_write(struct file *file,
		const char __user *buf, size_t len, loff_t *ppos)
{

	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct seq_file *s = file->private_data;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct syscon_reboot_reason *syscon_rbr = s->private;
	int32_t ret;
	uint32_t magic;

	ret = kstrtouint(buf, 16U, &magic);
	if (ret != 0) {
		osal_pr_err("prase magic failed\n");
		return -EINVAL;
	}
	if (magic != syscon_rbr->panic_magic && magic != syscon_rbr->reboot_magic) {
		osal_pr_err("invalid magic id: 0x%x\n", magic);
		return -EINVAL;
	}
	hb_reboot_reason_set(syscon_rbr, magic);

	return (ssize_t)len;
}

/* coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01 */
/* coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02 */
static const struct file_operations reboot_reason_fops = {
	.owner		= THIS_MODULE,
	.open		= reboot_reason_open,
	.read		= seq_read,
	.llseek		= seq_lseek,
	.release	= single_release,
	.write		= reboot_reason_write,
};

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief get the reboot reason magic
 *
 * @param[in] pdev: the platform device
 * @param[out] syscon_rbr: reboot reason structure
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
static int32_t syscon_reboot_reason_magic_probe(struct platform_device *pdev, struct syscon_reboot_reason *syscon_rbr)
{
	int32_t ret;
	struct device_node *dev_node = pdev->dev.of_node;
	uint32_t *panic_magic = &syscon_rbr->panic_magic;
	uint32_t *reboot_magic = &syscon_rbr->reboot_magic;

	READ_OFPROP_U32(dev_node, "panic_magic", panic_magic);
	READ_OFPROP_U32(dev_node, "reboot_magic", reboot_magic);

	return 0;

}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief get the reboot reason command
 *
 * @param[in] pdev: the platform device
 * @param[out] syscon_rbr: reboot reason structure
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
static int32_t syscon_reboot_reason_cmd_probe(struct platform_device *pdev, struct syscon_reboot_reason *syscon_rbr)
{
	int32_t ret;
	struct device_node *dev_node = pdev->dev.of_node;
	uint32_t *fid = &syscon_rbr->fid;
	uint32_t *g_cmd = &syscon_rbr->g_cmd;
	uint32_t *s_cmd = &syscon_rbr->s_cmd;
	uint32_t *v_cmd = &syscon_rbr->v_cmd;

	READ_OFPROP_U32(dev_node, "fid", fid);
	READ_OFPROP_U32(dev_node, "g_cmd", g_cmd);
	READ_OFPROP_U32(dev_node, "s_cmd", s_cmd);
	READ_OFPROP_U32(dev_node, "v_cmd", v_cmd);

	return 0;
}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief get the reboot reason information
 *
 * @param[in] pdev: the platform device
 * @param[out] syscon_rbr: reboot reason structure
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
static int32_t syscon_reboot_reason_info_probe(struct platform_device *pdev, struct syscon_reboot_reason *syscon_rbr)
{
	int32_t ret;

	ret = syscon_reboot_reason_magic_probe(pdev, syscon_rbr);
	if (ret != 0) {
		osal_pr_err("%s: failed to get reboot reason magic\n", __func__);
		return ret;
	}

	ret = syscon_reboot_reason_cmd_probe(pdev, syscon_rbr);
	if (ret != 0) {
		osal_pr_err("%s: failed to get reboot reason cmd\n", __func__);
	}

	return ret;
}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief reboot reason debugfs init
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
int32_t syscon_reboot_reason_debugfs_init(void)
{
	struct dentry *rootdir;
	struct syscon_reboot_reason *syscon_rbr = g_syscon_rbr;

	if (syscon_rbr == NULL) {
		osal_pr_err("Pls call hb_reboot_reason_probe first\n");
		return -EINVAL;
	}

	rootdir = debugfs_create_dir("reboot_reason", NULL);
	debugfs_create_file("reboot_reason", 0444, rootdir, syscon_rbr,
			    &reboot_reason_fops);
	return 0;
}

/**
 * @NO{S15E07C01U}
 * @ASIL{B}
 * @brief This function is a probe function for the syscon_reboot_reason device driver.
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
static int32_t syscon_reboot_reason_probe(struct platform_device *pdev)
{
	struct syscon_reboot_reason *syscon_rbr;
	int32_t ret;
#ifdef __KERNEL__
	struct dentry *rootdir;
#endif

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	syscon_rbr = osal_kzalloc_pmc(sizeof(*syscon_rbr), OSAL_KMALLOC_KERNEL);
	if (syscon_rbr == NULL)
		return -ENOMEM;

	memset(syscon_rbr, 0, sizeof(*syscon_rbr));

#ifdef __KERNEL__
	syscon_rbr->panic_blk.notifier_call = reboot_reason_panic_handler;
	atomic_notifier_chain_register(&panic_notifier_list,
				&syscon_rbr->panic_blk);

	syscon_rbr->reboot_blk.notifier_call = reboot_reason_reboot_handler;
	register_reboot_notifier(&syscon_rbr->reboot_blk);
#endif

	ret = syscon_reboot_reason_info_probe(pdev, syscon_rbr);
	if (ret != 0) {
		osal_pr_err("%s: failed to get reboot reason info\n", __func__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		osal_kfree_pmc(syscon_rbr);
		return ret;
	}

	if (reboot_reason_version_check(pdev, syscon_rbr) != 0) {
		osal_pr_err("reboot reason driver version check failed\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		osal_kfree_pmc(syscon_rbr);
		return -1;
	}

	g_syscon_rbr = syscon_rbr;

#ifdef __KERNEL__
	rootdir = debugfs_create_dir("reboot_reason", NULL);
	debugfs_create_file("reboot_reason", 0444, rootdir, syscon_rbr,
			    &reboot_reason_fops);
#endif

	return 0;
}

#ifdef __KERNEL__
static const struct of_device_id syscon_reboot_reason_of_match[] = {
	{ .compatible = "j6x,syscon-reboot-reason" },
	{}
};
MODULE_DEVICE_TABLE(of, syscon_reboot_reason_of_match);

static struct platform_driver syscon_reboot_reason_driver = {
	.probe = syscon_reboot_reason_probe,
	.driver = {
		.name = "j6x,syscon-reboot-reason",
		.of_match_table = syscon_reboot_reason_of_match,
	},
};
module_platform_driver(syscon_reboot_reason_driver);

MODULE_AUTHOR("Xin Zhu <xin01.zhu@horizon.cc>");
MODULE_DESCRIPTION("SYSCON reboot reason driver");
MODULE_LICENSE("GPL v2");
#else
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hb_reboot_reason_probe(struct platform_device *pdev)
{
	return syscon_reboot_reason_probe(pdev);
}
#endif
