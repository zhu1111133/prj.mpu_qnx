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
#include "reboot_ipc.h"

int main(void)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	if (!pdev) {
		osal_pr_err("reboot-ipc: mailbox0 init error\n");
		return -EFAULT;
	}

	pdev = qnx_drv_register_device("ipc_instance12", NULL, hb_ipc_probe);
	if (!pdev) {
		osal_pr_err("reboot-ipc: ipc_instance12 init error\n");
		return -EFAULT;
	}

	pdev = qnx_drv_register_device(NULL, "hobot,qga-msgfwd", reboot_ipc_qga_probe);
	if (!pdev) {
		osal_pr_err("reboot-ipc: qga_msgfwd_probe error\n");
		return -EFAULT;
	}

	pdev = qnx_drv_register_device(NULL, "j6x,syscon-reboot-reason", hb_reboot_reason_probe);
	if (!pdev) {
		osal_pr_err("reboot-ipc: hb_reboot_reason_probe error\n");
		return -EFAULT;
	}

	syscon_reboot_reason_debugfs_init();

	osal_pr_info("reboot-ipc init done.\n");

	while (true) {
		osal_msleep(10000);	
	}

	return 0;
}