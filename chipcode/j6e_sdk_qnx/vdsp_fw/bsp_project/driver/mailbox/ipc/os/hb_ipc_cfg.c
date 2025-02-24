/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include "ipc_os.h"
#if defined (IPC_FREERTOS)
#include "ipc_os.h"
#include "bpu_ipc.h"
#include "hb_bpu.h"
#include "bpu_base.h"
#include "bpu_misc.h"
#include "hb_bpu_comm.h"
#elif defined (IPC_XOS)
#include "hb_ipcfhal_interface.h"
#include "ipcf_hal_data.h"
#endif

#if defined (IPC_XOS)
//ipcfhal channel num
#define CHANNEL_NUM	 				(1U)
#endif

#if defined (IPC_XOS)
struct json_info {
	char name[64];/**< channel name */
	int32_t instance;
	int32_t chan_id;
	uint32_t pkg_size_max;/**< per package max size*/
	int32_t fifo_size;/**< channel fifo size */
	int32_t fifo_type;/**< channel fifo type */
	char dev_path[128];/**< device path*/
	char dev_name[128];/**< device name*/
};

/*ipc reserved ddr, only read*/
struct ipc_res_ddr ipc_vdsp_ddr_reserved = {
	.start = 0xB5600000lu,
	.end = 0xB6000000lu,
};

/*mbox channel information, only read*/
struct mbox_chan_dev g_mcdev[INS_ENABLE_NUM] = {
	{
		/*0 used in cpu ipc uio user0 and kernel user0*/
		.send_mbox_id = 6,
		.recv_mbox_id = 22,
		.local_id = 6,
		.remote_id = 22,
		.local_ack_link_mode = 0,
		.irq = 0,
	},
	{
		/*1 used in cpu ipc uio user1 and kernel user1*/
		.send_mbox_id = 7,
		.recv_mbox_id = 23,
		.local_id = 7,
		.remote_id = 23,
		.local_ack_link_mode = 0,
		.irq = 1,
	},
	{
		/*2 used in cpu ipcf hal*/
		.send_mbox_id = 8,
		.recv_mbox_id = 24,
		.local_id = 8,
		.remote_id = 24,
		.local_ack_link_mode = 0,
		.irq = 2,
	},
	{
		/*3 used in cpu ipc kernel*/
		.send_mbox_id = 9,
		.recv_mbox_id = 25,
		.local_id = 9,
		.remote_id = 25,
		.local_ack_link_mode = 0,
		.irq = 3,
	},
	{
		/*4 used in cpu ipc kernel*/
		.send_mbox_id = 10,
		.recv_mbox_id = 26,
		.local_id = 10,
		.remote_id = 26,
		.local_ack_link_mode = 0,
		.irq = 4,
	},
	{
		/*5 used in vdsp & vdsp ipc*/
		.send_mbox_id = 11,
		.recv_mbox_id = 12,
		.local_id = 11,
		.remote_id = 12,
		.local_ack_link_mode = 0,
		.irq = 5,
	},
	{
		/*6 used vdsp & vdsp ipc*/
		.send_mbox_id = 12,
		.recv_mbox_id = 11,
		.local_id = 12,
		.remote_id = 11,
		.local_ack_link_mode = 0,
		.irq = 6,
	},
};

/*ipc device information, only read*/
struct ipc_platform_device g_ipc_plat_dev[INS_ENABLE_NUM] = {
	{
		.instance = 0,
		.data_local_addr = 0xb5680000,
		.data_remote_addr = 0xb5600000,
		.data_size = 0x80000,
		.ctrl_local_addr = 0xb5e04600,
		.ctrl_remote_addr = 0xb5e03c00,
		.ctrl_size = 0xa00,
		.mcdev = &g_mcdev[0]
	},
	{
		.instance = 1,
		.data_local_addr = 0xb5780000,
		.data_remote_addr = 0xb5700000,
		.data_size = 0x80000,
		.ctrl_local_addr = 0xb5e05a00,
		.ctrl_remote_addr = 0xb5e05000,
		.ctrl_size = 0xa00,
		.mcdev = &g_mcdev[1]
	},
	{
		.instance = 2,
		.data_local_addr = 0xb5880000,
		.data_remote_addr = 0xb5800000,
		.data_size = 0x80000,
		.ctrl_local_addr = 0xb5e06e00,
		.ctrl_remote_addr = 0xb5e06400,
		.ctrl_size = 0xa00,
		.mcdev = &g_mcdev[2]
	},
	{
		.instance = 3,
		.data_local_addr = 0xb5980000,
		.data_remote_addr = 0xb5900000,
		.data_size = 0x80000,
		.ctrl_local_addr = 0xb5e08200,
		.ctrl_remote_addr = 0xb5e07800,
		.ctrl_size = 0xa00,
		.mcdev = &g_mcdev[3]
	},
	{
		.instance = 4,
		.data_local_addr = 0xb5a80000,
		.data_remote_addr = 0xb5a00000,
		.data_size = 0x80000,
		.ctrl_local_addr = 0xb5e09600,
		.ctrl_remote_addr = 0xb5e08c00,
		.ctrl_size = 0xa00,
		.mcdev = &g_mcdev[4]
	},
	{
		.instance = 5,
		.data_local_addr = 0xb5b80000,
		.data_remote_addr = 0xb5b00000,
		.data_size = 0x80000,
		.ctrl_local_addr = 0xb5e0aa00,
		.ctrl_remote_addr = 0xb5e0a000,
		.ctrl_size = 0xa00,
		.mcdev = &g_mcdev[5]
	},
	{
		.instance = 6,
		.data_local_addr = 0xb5b00000,
		.data_remote_addr = 0xb5b80000,
		.data_size = 0x80000,
		.ctrl_local_addr = 0xb5e0a000,
		.ctrl_remote_addr = 0xb5e0aa00,
		.ctrl_size = 0xa00,
		.mcdev = &g_mcdev[6]
	},
};


/*ipcfhal device information, only read*/
struct ipcfhal_platform_device g_ipcfhal_plat_dev[IPCFHAL_INS_NUM] = {
	{
		.num_chans = 8,
		.num_bufs = 8,
		.buf_size = 0x1000,
		.ipc_dev = &g_ipc_plat_dev[0],
	},
	{
		.num_chans = 8,
		.num_bufs = 8,
		.buf_size = 0x1000,
		.ipc_dev = &g_ipc_plat_dev[1],
	},
	{
		.num_chans = 8,
		.num_bufs = 8,
		.buf_size = 0x1000,
		.ipc_dev = &g_ipc_plat_dev[2],
	},
	{
		.num_chans = 8,
		.num_bufs = 8,
		.buf_size = 0x1000,
		.ipc_dev = &g_ipc_plat_dev[3],
	},
	{
		.num_chans = 8,
		.num_bufs = 8,
		.buf_size = 0x1000,
		.ipc_dev = &g_ipc_plat_dev[4],
	},
	{
		.num_chans = 8,
		.num_bufs = 8,
		.buf_size = 0x1000,
		.ipc_dev = &g_ipc_plat_dev[5],
	},
	{
		.num_chans = 8,
		.num_bufs = 8,
		.buf_size = 0x1000,
		.ipc_dev = &g_ipc_plat_dev[6],
	},
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct json_info g_json_info[] = {
	{
		.name = "cpu-vdsp-ins0ch0",
		.instance = 0,
		.chan_id = 0,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins0ch1",
		.instance = 0,
		.chan_id = 1,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins0ch2",
		.instance = 0,
		.chan_id = 2,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins0ch3",
		.instance = 0,
		.chan_id = 3,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins0ch4",
		.instance = 0,
		.chan_id = 4,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins0ch5",
		.instance = 0,
		.chan_id = 5,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins0ch6",
		.instance = 0,
		.chan_id = 6,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins0ch7",
		.instance = 0,
		.chan_id = 7,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch0",
		.instance = 1,
		.chan_id = 0,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch1",
		.instance = 1,
		.chan_id = 1,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch2",
		.instance = 1,
		.chan_id = 2,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch3",
		.instance = 1,
		.chan_id = 3,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch4",
		.instance = 1,
		.chan_id = 4,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch5",
		.instance = 1,
		.chan_id = 5,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch6",
		.instance = 1,
		.chan_id = 6,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins1ch7",
		.instance = 1,
		.chan_id = 7,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch0",
		.instance = 2,
		.chan_id = 0,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch1",
		.instance = 2,
		.chan_id = 1,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch2",
		.instance = 2,
		.chan_id = 2,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch3",
		.instance = 2,
		.chan_id = 3,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch4",
		.instance = 2,
		.chan_id = 4,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch5",
		.instance = 2,
		.chan_id = 5,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch6",
		.instance = 2,
		.chan_id = 6,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins2ch7",
		.instance = 2,
		.chan_id = 7,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins5ch0",
		.instance = 5,
		.chan_id = 0,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "cpu-vdsp-ins6ch0",
		.instance = 6,
		.chan_id = 0,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
};
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t ipcf_get_channel_info(const char *name, ipcfhal_chan_t *channel)
{
	uint32_t i;

	for (i = 0U; i < sizeof(g_json_info) / sizeof(g_json_info[0]); i++) {
		if(strcmp(name, g_json_info[i].name) == 0) {
			break;
		}
	}

	if (i >= sizeof(g_json_info) / sizeof(g_json_info[0])) {
		return -EINVAL;
	}

	memcpy(channel->name, g_json_info[i].name, sizeof(g_json_info[i].name));
	channel->instance = g_json_info[i].instance;
	channel->id = g_json_info[i].chan_id;
	channel->ipcf_hal.pkg_size_max = g_json_info[i].pkg_size_max;
	channel->fifo_size = g_json_info[i].fifo_size;
	channel->fifo_type = g_json_info[i].fifo_type;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	strncpy((void *)channel->ipcf_dev.dev_path, (void *)g_json_info[i].dev_path, strlen(g_json_info[i].dev_path));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	strncpy((void *)channel->ipcf_dev.dev_name, (void *)g_json_info[i].dev_name, strlen(g_json_info[i].dev_name));

	return 0;
}
#elif defined(IPC_FREERTOS)
extern int32_t bpu_comm_message_data(hb_bpu_ext_core_t ext_core,
		hb_bpu_vm_t vm_id, void *data, uint32_t len);
void data_chan_rx_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf,
	uint64_t size)
{
	hb_bpu_ext_core_t ext_core;
	hb_bpu_vm_t vm_id;
	int32_t i;

	bpu_timesync_check();
	if (instance == (int32_t)EXT_CPU_INS) {
		ext_core = EXT_CPU;
		vm_id = BPU_VM0;
		(void)bpu_comm_message_data(ext_core, vm_id, buf, size);
	}
	(void)hb_ipc_release_buf(instance, chan_id, buf);
}


/* Pools must be sorted in ascending order by buffer size */
static struct ipc_pool_info ipcf_shm_cfg_buf_pools0[] = {
	{
		.num_bufs = 2,
		.buf_size = 32,
	},
};

static struct ipc_channel_info ipcf_shm_cfg_channels0[] = {
	{
		.num_pools = 1,
		.pools = ipcf_shm_cfg_buf_pools0,
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = ipcf_shm_cfg_buf_pools0,
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
};



/* Pools must be sorted in ascending order by buffer size */
static struct ipc_pool_info ipcf_shm_cfg_buf_pools1[] = {
	{
		.num_bufs = 5,
		.buf_size = 1024,
	},

	{
		.num_bufs = 5,
		.buf_size = 2048,
	},

	{
		.num_bufs = 5,
		.buf_size = 4096,
	},
};

static struct ipc_channel_info ipcf_shm_cfg_channels1[] = {
	{
		.num_pools = 1,
		.pools = ipcf_shm_cfg_buf_pools1,
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
	{
		.num_pools = 1,
		.pools = ipcf_shm_cfg_buf_pools1,
		.recv_callback = data_chan_rx_cb,
		.userdata = NULL,
	},
};


/* ipc shm configuration */
struct ipc_instance_cfg g_custom_cfg_instances[INS_ENABLE_NUM] = {
	{
		.timeout = 10000,
		.trans_flags = SYNC_TRANS | SPIN_WAIT,
		.mbox_chan_idx = 0,
		.custom_cfg = {
			.data_local_addr = 0x00000000,
			.data_remote_addr = 0x00000000,
			.data_size = 0x180,
			.ctrl_local_addr = 0x00000000,
			.ctrl_remote_addr = 0x00000000,
			.ctrl_size = 0x80,
			.num_chans = 2,
			.chans = ipcf_shm_cfg_channels0,
		},
	},
	{
		.timeout = 10000,
		.trans_flags = 0,
		.mbox_chan_idx = 1,
		.custom_cfg = {
			.data_local_addr = 0x00000000,
			.data_remote_addr = 0x00000000,
			.data_size = 0x1f80,
			.ctrl_local_addr = 0x00000000,
			.ctrl_remote_addr = 0x00000000,
			.ctrl_size = 0x80,
			.num_chans = 1,
			.chans = ipcf_shm_cfg_channels1,
		},
	},
	{
		.timeout = 10000,
		.trans_flags = SYNC_TRANS | SPIN_WAIT,
		.mbox_chan_idx = 2,
		.custom_cfg = {
			.data_local_addr = 0x00000000,
			.data_remote_addr = 0x00000000,
			.data_size = 0x180,
			.ctrl_local_addr = 0x00000000,
			.ctrl_remote_addr = 0x00000000,
			.ctrl_size = 0x80,
			.num_chans = 1,
			.chans = ipcf_shm_cfg_channels1,
		},
	},
};

/*mbox channel information*/
struct mbox_chan_dev g_mcdev[INS_ENABLE_NUM] = {
	{
		.send_mbox_id = 10,
		.recv_mbox_id = 11,
		.local_id = 10,
		.remote_id = 11,
		.local_ack_link_mode = 0,
		.irq = MSG_INT_APM_HYP,
	},
	{
		.send_mbox_id = 4,
		.recv_mbox_id = 0,
		.local_id = 4,
		.remote_id = 0,
		.local_ack_link_mode = 0,
		.irq = VM0_MSGIF_IRQn,
	},
	{
		.send_mbox_id = 11,
		.recv_mbox_id = 10,
		.local_id = 11,
		.remote_id = 10,
		.local_ack_link_mode = 0,
		.irq = VM1_MSGIF_IRQn,
	},
};

/*ipc device information, only read*/
struct ipc_platform_device g_ipc_plat_dev[INS_ENABLE_NUM] = {
	{
		.instance = 0,
		.data_local_addr = 0x00000001,
		.data_remote_addr = 0x00000001,
		.data_size = 0x180,
		.ctrl_local_addr = 0x00000001,
		.ctrl_remote_addr = 0x00000001,
		.ctrl_size = 0x80,
		.mcdev = &g_mcdev[0]
	},
	{
		.instance = 1,
		.data_local_addr = 0x00000001,
		.data_remote_addr = 0x00000001,
		.data_size = 0x1f80,
		.ctrl_local_addr = 0x00000001,
		.ctrl_remote_addr = 0x00000001,
		.ctrl_size = 0x80,
		.mcdev = &g_mcdev[1]
	},
	{
		.instance = 2,
		.data_local_addr = 0x00000001,
		.data_remote_addr = 0x0000001,
		.data_size = 0x180,
		.ctrl_local_addr = 0x00000001,
		.ctrl_remote_addr = 0x00000001,
		.ctrl_size = 0x80,
		.mcdev = &g_mcdev[2]
	},
};
#endif
