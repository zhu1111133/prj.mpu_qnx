#include <stdio.h>

#include <ipc_os.h>
#include <hb_ipc_interface.h>

int32_t hb_pl320_probe(struct platform_device *pdev);

#define HBVSPI_IPC_BUF_DATA_SIZE		0x10000


void hb_vspi_ipc_cb(uint8_t *flash, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
}

static struct ipc_pool_info ipc_cfg_pool = {
	.num_bufs = 1,
	.buf_size = HBVSPI_IPC_BUF_DATA_SIZE,
};
static struct ipc_channel_info ipc_cfg_channel = {
	.num_pools = 1,
	.pools = &ipc_cfg_pool,
	.recv_callback = hb_vspi_ipc_cb,
	.userdata = NULL,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ipc_instance_cfg ipc_cfg_instance = {
	.timeout = 2000,		/* ms, no effect when async */
	.trans_flags = 0,		/* async */
	.mbox_chan_idx = 5,
	.custom_cfg = {
		.data_local_addr = 0,
		.data_remote_addr = 0,
		.data_size = 0,
		.ctrl_local_addr = 0,
		.ctrl_remote_addr = 0,
		.ctrl_size = 0,
		.num_chans = 1,
		.chans = &ipc_cfg_channel,
	},
};

int main(void)
{
	ipc_info("IPCF: main init...\n");

	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);

	ipc_info("IPCF: mailbox init: OK\n");

	qnx_drv_register_device("ipc_instance5", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance6", NULL, hb_ipc_probe);

	ipc_info("IPCF: ipc init: OK\n");

	hb_ipc_open_instance(5, &ipc_cfg_instance);

	return 0;
}
