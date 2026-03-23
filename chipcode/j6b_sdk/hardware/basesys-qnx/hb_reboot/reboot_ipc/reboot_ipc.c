/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: reboot_ipc.c
 * @NO{S15E05C01}
 * @ASIL{B}
 */

#include <osal.h>
#include <mbox_os.h>
#include <hb_shutdown.h>
#include <osal_log_ctx.h>
#include "reboot_ipc.h"

/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
/* coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int main(void)
{
	struct platform_device *pdev = NULL;
	int32_t ret = 0;

	pdev = qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	if (pdev == NULL) {
		osal_pr_err("reboot-ipc: mailbox0 init error\n");
		return -EFAULT;
	}

	pdev = qnx_drv_register_device("ipc_instance12", NULL, hb_ipc_probe);
	if (pdev == NULL) {
		osal_pr_err("reboot-ipc: ipc_instance12 init error\n");
		return -EFAULT;
	}

	pdev = qnx_drv_register_device(NULL, "hobot,qga-msgfwd", reboot_ipc_qga_probe);
	if (pdev == NULL) {
		osal_pr_err("reboot-ipc: qga_msgfwd_probe error\n");
		return -EFAULT;
	}

	ret = hb_shutdown_init();
	if (ret != 0) {
		osal_pr_err("reboot-ipc: hb_shutdown_init error\n");
		return -EFAULT;
	}

	syscon_reboot_reason_debugfs_init();

	osal_pr_info("reboot-ipc init done.\n");

	while (true) {
		osal_msleep(10000);
	}

	/* coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01 */
	return 0;
}
