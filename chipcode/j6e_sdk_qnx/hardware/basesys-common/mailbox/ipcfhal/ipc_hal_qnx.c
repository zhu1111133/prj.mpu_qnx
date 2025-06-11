#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

#include <ipc_os.h>
#include <of_fdt.h>
#include "ipc_hal.h"

// extern struct ipc_mbox_st g_ipc_mbox[];
// extern struct ipc_instance_st g_ipc_instance[];
// extern struct ipcfhal_cfg_st g_ipcfhal_cfg;

int32_t hb_pl320_probe(struct platform_device *pdev);
int32_t hb_ipcfhal_probe(struct platform_device *pdev);

#define TEST_BUF_SIZE (32)

int mul_chan_send_thread(void)
{
	uint8_t *thread_tx_buf = NULL;
	int32_t ret = 0;

	printf("IPC test ins 5 start\n");

	ret = hb_ipc_acquire_buf(5, 2, TEST_BUF_SIZE, &thread_tx_buf);
	if (ret < 0) {
		printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
		return ret;
	}

	ret = hb_ipc_send(5, 2, thread_tx_buf, TEST_BUF_SIZE);
	if (ret) {
		printf("ERROR: IPC test error:%d\n", ret);
	} else {
		printf("OK: IPC test success\n");
	}


	printf("IPC test ins 6 start\n");

	ret = hb_ipc_acquire_buf(6, 0, TEST_BUF_SIZE, &thread_tx_buf);
	if (ret < 0) {
		printf("ERROR: IPC hb_ipc_acquire_buf error:%d\n", ret);
		return ret;
	}

	ret = hb_ipc_send(6, 0, thread_tx_buf, TEST_BUF_SIZE);
	if (ret) {
		printf("ERROR: IPC test error:%d\n", ret);
	} else {
		printf("OK: IPC test success\n");
	}

	return ret;
}

int32_t main(int32_t argc, char *argv[])
{
	int32_t ret = 0;
	int32_t i, j;

	shm_info("IPCF: main init...\n");

#if 1
	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	qnx_drv_register_device("mailbox1", NULL, hb_pl320_probe);

	qnx_drv_register_device("ipc_instance0", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance1", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance2", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance3", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance4", NULL, hb_ipc_probe);
	// qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance6", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance7", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance8", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance9", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance10", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance22", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance23", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance24", NULL, hb_ipc_probe);

	qnx_drv_register_device("ipcfhal_cfg", NULL, hb_ipcfhal_probe);

	// mul_chan_send_thread();
#else
	for (i = 0; i < NUM_IPCM; i++) {
		if (!g_ipc_mbox[i].valid)
			continue;

		ret = hb_pl320_probe(&g_ipc_mbox[i]);
		if (ret) {
			shm_err("IPCF: hb_pl320_probe error:%d\n", ret);
			return ret;
		}
	}

	shm_info("IPCF: mailbox init: OK\n");

	for (i = 0; i < MAX_NUM_INSTANCE; i++) {
		if (!g_ipc_instance[i].valid)
			continue;

		ret = hb_ipc_probe(&g_ipc_instance[i]);
		if (ret) {
			shm_err("IPCF: hb_ipc_probe error:%d\n", ret);
			return ret;
		}
	}

	shm_info("IPCF: ipc init: OK\n");

	ret = hb_ipcfhal_probe(&g_ipcfhal_cfg);
	if (ret) {
		shm_err("IPCF: hb_ipcfhal_probe error:%d\n", ret);
		return ret;
	}
#endif

	shm_info("IPCF: main init: OK\n");

	return ret;
}