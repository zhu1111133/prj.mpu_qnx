#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/shutdown.h>

#include <osal.h>
#include <hb_reboot_mode.h>
#include <hb_shutdown.h>
#include "psci.h"

#define SHUTDOWN_PRE_SCRIPT "/etc/init.d/pre_shutdown.sh"
#define SHUTDOWN_POST_SCRIPT "/etc/init.d/post_shutdown.sh"

extern int32_t hb_reboot_mode_probe(struct platform_device *pdev);
extern int32_t hb_reboot_reason_probe(struct platform_device *pdev);
extern void psci_sys_poweroff(void);
extern int psci_sys_reset(int reboot_mode);

int board_pre_shutdown(int type)
{
	int rc = 0;

	rc = system(SHUTDOWN_PRE_SCRIPT);
	if( rc == -1 ) {
		osal_pr_err("%s could not be run\n", SHUTDOWN_PRE_SCRIPT);
		return -EFAULT;
	}

	return EXIT_SUCCESS;
}

int board_post_shutdown(int type)
{
	int rc = 0;

	rc = system(SHUTDOWN_POST_SCRIPT);
	if( rc == -1 ) {
		osal_pr_err("%s could not be run\n", SHUTDOWN_POST_SCRIPT);
		return -EFAULT;
	}

	return EXIT_SUCCESS;
}

static int board_reboot_info_save(int type)
{
	if (type == SHUTDOWN_REBOOT) {
		shutdown_mode_set(SHUTDOWN_MODE_SYS_REBOOT);
	} else if (type == SHUTDOWN_SYSTEM) {
		shutdown_mode_set(SHUTDOWN_MODE_SYS_OFF);
	}

	return shutdown_reason_set(SHUTDOWN_REASON_REBOOT);
}

int32_t hb_shutdown_init(void)
{
	osal_pr_err("hb_shutdown_init called \n");
	struct platform_device *pdev = NULL;
	pdev = qnx_drv_register_device(NULL, "j6x,syscon-reboot-mode", hb_reboot_mode_probe);
	if (pdev == NULL) {
		osal_pr_err("j6x,syscon-reboot-mode probe error!\n");
		return -EFAULT;
	}
	pdev = qnx_drv_register_device(NULL, "j6x,syscon-reboot-reason", hb_reboot_reason_probe);
	if (pdev == NULL) {
		osal_pr_err("j6x,syscon-reboot-reason probe error!\n");
		return -EFAULT;
	}
	return 0;
}

void board_shutdown(int type)
{
	qnx_drv_register_device(NULL, "j6x,syscon-reboot-mode", hb_reboot_mode_probe);
	qnx_drv_register_device(NULL, "j6x,syscon-reboot-reason", hb_reboot_reason_probe);

	//board_reboot_info_save(type);

	board_post_shutdown(type);

	if (type == SHUTDOWN_REBOOT) {
		psci_sys_reset(REBOOT_COLD);
	} else if (type == SHUTDOWN_SYSTEM) {
		psci_sys_poweroff();
	}
}
