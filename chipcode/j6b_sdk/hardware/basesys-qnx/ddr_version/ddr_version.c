/*************************************************************************
 *
 * Copyright(C) 2023-2023, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/poll.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <of_fdt.h>
#include <osal.h>
#include "qnx_cdev.h"
#include "ddr_version.h"
#include <osal_log_ctx.h>
#include "ddr_version_utils_qnx.h"

#include "sysfs.h"

static struct ddr_version_info *ddrc_v = NULL;
static struct ddr_version_info *ddrp_v = NULL;

#define arm_smccc_smc(...) __arm_smccc_smc(__VA_ARGS__, NULL)

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int ddr_version_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%s %s %s\n", ddrc_v->sw_version, ddrc_v->build_time, ddrc_v->commit_info);
	seq_printf(m, "%s %s %s\n", ddrp_v->sw_version, ddrp_v->build_time, ddrp_v->commit_info);
	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int ddr_version_open(struct inode *inode, struct file *file)
{
	return single_open(file, ddr_version_show, NULL);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops ddr_version_fops = {
	.proc_open = ddr_version_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int ddr_version_init(void)
{
	int32_t ret;
	struct arm_smccc_res res;
	phys_addr_t ddrc_phys_addr;
	phys_addr_t ddrp_phys_addr;
	struct proc_dir_entry *ddr_debug_proc_version = NULL;
	static struct proc_dir_entry *ddr_debug_proc_dir = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ddrc_v = ddr_version_kzalloc_pmc(sizeof(*ddrc_v), (uint32_t) GFP_KERNEL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS] ## violation reason SYSSW_V_11.9_01
	if (!ddrc_v) {
		pr_err("ddrc_v kzalloc failed\n");
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto failed;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ddrc_phys_addr = virt_to_phys((uint64_t) ddrc_v);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ddrp_v = ddr_version_kzalloc_pmc(sizeof(*ddrp_v), (uint32_t) GFP_KERNEL);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS] ## violation reason SYSSW_V_11.9_01
	if (!ddrp_v) {
		pr_err("ddrp_v kzalloc failed\n");
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto failed;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ddrp_phys_addr = virt_to_phys((uint64_t) ddrp_v);


	ret = ddr_version_priv_enable();
	if (ret) {
		pr_err("ddr version enter prv failed!\n");
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto failed;
	}
	arm_smccc_smc(HB_DDR_VERSION_CONTROL, HB_DDR_CMD_VERSION_GET, ddrc_phys_addr,
			ddrp_phys_addr, 0x0, 0x0, 0x0, 0x0, &res);
	if (res.a0) {
		pr_err("%s: ddr version get failed, res %ld\n", __func__, res.a0);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = res.a0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto failed;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ddrc_v->sw_version[sizeof(ddrc_v->sw_version) - 1] = '\0';
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ddrc_v->build_time[sizeof(ddrc_v->build_time) - 1] = '\0';
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ddrc_v->commit_info[sizeof(ddrc_v->commit_info) - 1] = '\0';
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ddrp_v->sw_version[sizeof(ddrp_v->sw_version) - 1] = '\0';
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ddrp_v->build_time[sizeof(ddrp_v->build_time) - 1] = '\0';
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ddrp_v->commit_info[sizeof(ddrp_v->commit_info) - 1] = '\0';

	ddr_debug_proc_dir = proc_mkdir("ddr_version", NULL);
	if(NULL == ddr_debug_proc_dir) {
		pr_err("create ddr version debug proc dir failed !\n");
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto failed;
	}

	ddr_debug_proc_version = proc_create("version", (umode_t)00444, \
						ddr_debug_proc_dir, \
						&ddr_version_fops);
	if(NULL == ddr_debug_proc_version) {
		pr_err("create ddr verison file failed !\n");
		proc_remove(ddr_debug_proc_dir);
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS] ## violation reason SYSSW_V_2.2_01
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto failed;
	}

	return 0;
failed:
	kfree(ddrc_v);
	kfree(ddrp_v);
	return ret;
}

int main(int argc, char **argv)
{
	int ret = 0;

	ret = ddr_version_init();
	if (ret) {
		pr_err("ddr version init failed!\n");
		return -EINVAL;
	}


	while(1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
