#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

#include <ipc_os.h>
#include <of_fdt.h>
#include <mbox_os.h>
#include <osal_log_ctx.h>
#include "ipc_hal.h"

int32_t hb_ipcfhal_probe(struct platform_device *pdev);

#define TEST_BUF_SIZE (32)

/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
int32_t main(int32_t argc, char *argv[])
{
	shm_info("IPCF: main init...\n");

	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	qnx_drv_register_device("mailbox1", NULL, hb_pl320_probe);

	qnx_drv_register_device("ipc_instance0", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance1", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance2", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance3", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance4", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance6", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance7", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance8", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance9", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance10", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance22", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance23", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance24", NULL, hb_ipc_probe);

	qnx_drv_register_device("ipcfhal_cfg", NULL, hb_ipcfhal_probe);

	shm_info("IPCF: main init: OK\n");

	return 0;
}
