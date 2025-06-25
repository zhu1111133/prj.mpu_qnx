/***​
 *                     COPYRIGHT NOTICE​
 *            Copyright (C) 2022 -2023, Horizon Robotics Co., Ltd.​
 *                   All rights reserved.​
 ***/

#ifdef __linux__
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/highmem.h>
#include <linux/init.h>
#include <linux/types.h>
#include <linux/of.h>
#include <asm/page.h>
#include <linux/vmalloc.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/memblock.h>
#include <linux/uaccess.h>
#include <linux/io.h>
#endif
#include "hsm_drv.h"
#include "optee_version.h"

#define HSM_LOG_PROC "version_hsm"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t *g_hsm_info = NULL;
static uint8_t g_buf[HSM_BANNER_SIZE] = { 0 };

static int32_t log_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%s\n", g_buf);
	return 0;
}

static int32_t log_open(struct inode *node, struct file *f)
{
	return single_open(f, log_show, pde_data(node));
}

static int32_t log_release(struct inode *node, struct file *f)
{
	return single_release(node, f);
}

// coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops log_proc_ops = {
	.proc_open = log_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = log_release,
};

/**
 * @NO{S21E06C01}
 * @ASIL{QM}
 * @brief driver hsm 
 *
 * @param[in] void
 *
 * @retval =0: success
 * @retval <0: probe failed
 */
static int32_t hsm_drv_init(void)
{
	int32_t ret = 0;
	size_t buf_len = 0;
	uint32_t i = 0;
	// coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	g_hsm_info = (uint8_t *)osal_iomap((HSM_OPENINFO_BASE+4032U), HSM_BANNER_SIZE);
	if (NULL == g_hsm_info) {
		osal_pr_err("hsm drv memory ioremap failed !\n");
		return -EINVAL;
	}

	buf_len = (sizeof(g_buf) - 4U);
	for (i = 0; i < buf_len;) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		((uint32_t *)g_buf)[i>>2] = readl(g_hsm_info+i);
		i += 4U;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	g_buf[buf_len] = '\0';
	if (proc_create_data(HSM_LOG_PROC, 0, NULL, &log_proc_ops, g_hsm_info) == NULL) {
		osal_pr_err("failed to creat proc %s", HSM_LOG_PROC);
		osal_iounmap(g_hsm_info);
		return -ENOMEM;
	}

    return ret;
}

#ifdef __linux__
/**
 * @NO{S21E06C01}
 * @ASIL{QM}
 * @brief release resources and exit
 *
 * @param[in] void
 *
 * @retval =0: success
 * @retval <0: probe failed
 */
static void hsm_drv_exit(void)
{
	remove_proc_entry(HSM_LOG_PROC, NULL);
	if (g_hsm_info != NULL) {
		osal_iounmap(g_hsm_info);
	}
}
#endif

/**
 * @NO{S21E06C01}
 * @ASIL{QM}
 * @brief driver hsm 
 *
 * @param[in] void
 *
 * @retval =0: success
 * @retval <0: probe failed
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int __init security_drv_init(void)
{
	int32_t ret = 0;

	ret = hsm_drv_init();
    if (ret) {
        osal_pr_err("hsm_drv_init failed !\n");
        return -EINVAL;
    }

	ret = optee_version_init();
    if (ret) {
        osal_pr_err("optee version init failed !\n");
        return ret;
    }

	osal_pr_info("security_drv_init successfully !\n");

    return ret;
}

#ifdef __linux__
/**
 * @NO{S21E06C01}
 * @ASIL{QM}
 * @brief release resources and exit
 *
 * @param[in] void
 *
 * @retval =0: success
 * @retval <0: probe failed
 */
static void __exit security_drv_exit(void)
{
	hsm_drv_exit();
	optee_version_exit();
}

module_init(security_drv_init);
module_exit(security_drv_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("yx@horizon.cc");
MODULE_DESCRIPTION("Driver for the HobotRobotics security Driver");
MODULE_VERSION("V0.1");
#endif
#ifdef __QNX__
int main(int argc, char **argv)
{
    security_drv_init();
    while(1) {
        osal_msleep(1000 * 10);
    }
}
#endif
