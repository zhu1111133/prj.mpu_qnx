/*************************************************************************
 *
 * Copyright(C) 2023-2023, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/
#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/miscdevice.h>
#include <linux/arm-smccc.h>
#include <linux/compiler.h>
#include <linux/uaccess.h>
#include <linux/io.h>
#include <linux/delay.h>
#include <linux/kthread.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#endif
#include "optee_version.h"
#ifdef __QNX__
#include "osal_log_ctx.h"
#endif

static char optee_version_str[128];
static struct proc_dir_entry *g_optee_version = NULL;

static void optee_get_os_revision(void)
{
	union {
		struct arm_smccc_res smccc;
		struct optee_smc_call_get_os_revision_result result;
	} res = {
		.result = {
			.build_id = 0
		}
	};

	arm_smccc_smc(OPTEE_SMC_CALL_GET_OS_REVISION, 0, 0, 0, 0, 0, 0, 0, &res.smccc);

	if (res.result.build_id)
		snprintf(optee_version_str, sizeof(optee_version_str), "optee revision %lu.%lu (%08lx)", res.result.major,
			res.result.minor, res.result.build_id);
	else
		snprintf(optee_version_str, sizeof(optee_version_str), "optee revision %lu.%lu", res.result.major, res.result.minor);
}

static int optee_version_show(struct seq_file *m, void *v) {
    seq_printf(m, "%s\n", optee_version_str);
    return 0;
}

static int optee_version_open(struct inode *node, struct file *f) {
    return single_open(f, optee_version_show, NULL);
}

// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops optee_version_fops = {
    .proc_open = optee_version_open,
    .proc_read = seq_read,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

#ifdef __QNX__
static int QNX_priv_enable()
{
	int ret;
	ret = procmgr_ability(0, PROCMGR_AID_MEM_PHYS |PROCMGR_AID_IO | PROCMGR_AOP_ALLOW |
			PROCMGR_ADN_ROOT | PROCMGR_AID_EOL);
	if(ret != EOK) {
		osal_pr_err("res not ok, res %d\n", ret);
		return ret;
	}
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	ret = ThreadCtl(_NTO_TCTL_IO_PRIV , 0);
	if(ret != EOK) {
		osal_pr_err("res not ok, errno %d\n", errno);
		return ret;
	}
	return ret;
}
#endif

int optee_version_init(void)
{
#ifdef __QNX__
	if (QNX_priv_enable()) {
        osal_pr_err("QNX_priv_enable failed!\n");
        return -EINVAL;
	}
#endif
    optee_get_os_revision();

    g_optee_version = proc_create(OPTEE_VERSION, (umode_t)0444, NULL, &optee_version_fops);
    if (g_optee_version == NULL) {
        osal_pr_err("Failed to create optee_version proc entry\n");
        return -ENOMEM;
    }

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void optee_version_exit(void)
{
    proc_remove(g_optee_version);
}
