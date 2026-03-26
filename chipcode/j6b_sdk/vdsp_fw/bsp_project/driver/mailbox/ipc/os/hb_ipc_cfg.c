/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include "ipc_os.h"
#include "hb_ipcfhal_interface.h"
#include "ipcf_hal_data.h"

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MBOX_BASE_ID		(0)
#define MBOX_ID_OFFSET		(16)
#define MBOX_IRQ_OFFSET		(20)
#define BPU_SEND_MBOX_ID	(3)
#define BPU_RECV_MBOX_ID	(19)
#define BPU_LOCAL_INT_ID	(3)
#define BPU_REMOTE_INT_ID	(19)
#define BPU_VDSP_MBOX_IRQ	(3 + MBOX_IRQ_OFFSET)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define MBOX_BASE_ID		(2)
#define MBOX_ID_OFFSET		(8)
#define MBOX_IRQ_OFFSET		(20)
#else
#define MBOX_BASE_ID		(6)
#define MBOX_ID_OFFSET		(16)
#define MBOX_IRQ_OFFSET		(0)
#define BPU_SEND_MBOX_ID	(19)
#define BPU_RECV_MBOX_ID	(25)
#define BPU_LOCAL_INT_ID	(9)
#define BPU_REMOTE_INT_ID	(3)
#define BPU_VDSP_MBOX_IRQ	(3 + MBOX_IRQ_OFFSET)
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define SHM_DATA_BASE_ADDR	(0xB4100000lu)
#define SHM_DATA_SIZE		(0x80000lu)
#define SHM_CTRL_BASE_ADDR	(0xB4000000lu)
#define SHM_CTRL_SIZE		(0xA00lu)
#define SHM_RESERVED_ADDR	(SHM_CTRL_BASE_ADDR)
#define SHM_RESERVED_SIZE	(0x400000lu)
#else
#define SHM_DATA_BASE_ADDR	(0xB5600000lu)
#define SHM_DATA_SIZE		(0x80000lu)
#define SHM_CTRL_BASE_ADDR	((SHM_DATA_BASE_ADDR) + 0x803C00lu)
#define SHM_CTRL_SIZE		(0xA00lu)
#define SHM_RESERVED_ADDR	(SHM_DATA_BASE_ADDR)
#define SHM_RESERVED_SIZE	(0xA00000lu)
#endif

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
	.start = SHM_RESERVED_ADDR,
	.end = SHM_RESERVED_ADDR + SHM_RESERVED_SIZE,
};

/*mbox channel information, only read*/
struct mbox_chan_dev g_mcdev[INS_ENABLE_NUM] = {
	{
		/*0 used in cpu ipc uio user0 and kernel user0*/
		.send_mbox_id = 0 + MBOX_BASE_ID,
		.recv_mbox_id = 0 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_id = 0 + MBOX_BASE_ID,
		.remote_id = 0 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_ack_link_mode = 0,
		.irq = 0 + MBOX_IRQ_OFFSET,
	},
	{
		/*1 used in cpu ipc uio user1 and kernel user1*/
		.send_mbox_id = 1 + MBOX_BASE_ID,
		.recv_mbox_id = 1 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_id = 1 + MBOX_BASE_ID,
		.remote_id = 1 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_ack_link_mode = 0,
		.irq = 1 + MBOX_IRQ_OFFSET,
	},
	{
		/*2 used in cpu ipcf hal*/
		.send_mbox_id = 2 + MBOX_BASE_ID,
		.recv_mbox_id = 2 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_id = 2 + MBOX_BASE_ID,
		.remote_id = 2 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_ack_link_mode = 0,
		.irq = 2 + MBOX_IRQ_OFFSET,
	},
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	{
		/*3 used in bpu ipcf hal*/
		.send_mbox_id = BPU_SEND_MBOX_ID,
		.recv_mbox_id = BPU_RECV_MBOX_ID,
		.local_id = BPU_LOCAL_INT_ID,
		.remote_id = BPU_REMOTE_INT_ID,
		.local_ack_link_mode = 0,
		.irq = BPU_VDSP_MBOX_IRQ,
	},
	{
		/*4 used in cpu ipc kernel*/
		.send_mbox_id = 4 + MBOX_BASE_ID,
		.recv_mbox_id = 4 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_id = 4 + MBOX_BASE_ID,
		.remote_id = 4 + MBOX_BASE_ID + MBOX_ID_OFFSET,
		.local_ack_link_mode = 0,
		.irq = 4 + MBOX_IRQ_OFFSET,
	},
	{
		/*5 used in vdsp & vdsp ipc*/
		.send_mbox_id = 5 + MBOX_BASE_ID,
		.recv_mbox_id = 6 + MBOX_BASE_ID,
		.local_id = 5 + MBOX_BASE_ID,
		.remote_id = 6 + MBOX_BASE_ID,
		.local_ack_link_mode = 0,
		.irq = 5 + MBOX_IRQ_OFFSET,
	},
	{
		/*6 used vdsp & vdsp ipc*/
		.send_mbox_id = 6 + MBOX_BASE_ID,
		.recv_mbox_id = 5 + MBOX_BASE_ID,
		.local_id = 6 + MBOX_BASE_ID,
		.remote_id = 5 + MBOX_BASE_ID,
		.local_ack_link_mode = 0,
		.irq = 6 + MBOX_IRQ_OFFSET,
	},
#endif
};

/*ipc device information, only read*/
struct ipc_platform_device g_ipc_plat_dev[INS_ENABLE_NUM] = {
	{
		.instance = 0,
		.data_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE,
		.data_remote_addr = SHM_DATA_BASE_ADDR,
		.data_size = SHM_DATA_SIZE,
		.ctrl_local_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE,
		.ctrl_remote_addr = SHM_CTRL_BASE_ADDR,
		.ctrl_size = SHM_CTRL_SIZE,
		.mcdev = &g_mcdev[0]
	},
	{
		.instance = 1,
		.data_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 3lu,
		.data_remote_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 2lu,
		.data_size = SHM_DATA_SIZE,
		.ctrl_local_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 3lu,
		.ctrl_remote_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 2lu,
		.ctrl_size = SHM_CTRL_SIZE,
		.mcdev = &g_mcdev[1]
	},
	{
		.instance = 2,
		.data_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 5lu,
		.data_remote_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 4lu,
		.data_size = SHM_DATA_SIZE,
		.ctrl_local_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 5lu,
		.ctrl_remote_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 4lu,
		.ctrl_size = SHM_CTRL_SIZE,
		.mcdev = &g_mcdev[2]
	},
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	{
		.instance = 3,
		.data_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 7lu,
		.data_remote_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 6lu,
		.data_size = SHM_DATA_SIZE / 2,
		.ctrl_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 7lu + SHM_DATA_SIZE / 2,
		.ctrl_remote_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 6lu + SHM_DATA_SIZE / 2,
		.ctrl_size = SHM_CTRL_SIZE,
		.mcdev = &g_mcdev[3]
	},
	{
		.instance = 4,
		.data_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 9lu,
		.data_remote_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 8lu,
		.data_size = SHM_DATA_SIZE,
		.ctrl_local_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 9lu,
		.ctrl_remote_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 8lu,
		.ctrl_size = SHM_CTRL_SIZE,
		.mcdev = &g_mcdev[4]
	},
	{
		.instance = 5,
		.data_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 11lu,
		.data_remote_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 13lu,
		.data_size = SHM_DATA_SIZE,
		.ctrl_local_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 11lu,
		.ctrl_remote_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 13lu,
		.ctrl_size = SHM_CTRL_SIZE,
		.mcdev = &g_mcdev[5]
	},
	{
		.instance = 6,
		.data_local_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 13lu,
		.data_remote_addr = SHM_DATA_BASE_ADDR + SHM_DATA_SIZE * 11lu,
		.data_size = SHM_DATA_SIZE,
		.ctrl_local_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 13lu,
		.ctrl_remote_addr = SHM_CTRL_BASE_ADDR + SHM_CTRL_SIZE * 11lu,
		.ctrl_size = SHM_CTRL_SIZE,
		.mcdev = &g_mcdev[6]
	},
#endif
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
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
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
#endif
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
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	{
		.name = "bpu-vdsp-ins3ch0",
		.instance = 3,
		.chan_id = 0,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "bpu-vdsp-ins3ch1",
		.instance = 3,
		.chan_id = 1,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "bpu-vdsp-ins3ch2",
		.instance = 3,
		.chan_id = 2,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "bpu-vdsp-ins3ch3",
		.instance = 3,
		.chan_id = 3,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "bpu-vdsp-ins3ch4",
		.instance = 3,
		.chan_id = 4,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "bpu-vdsp-ins3ch5",
		.instance = 3,
		.chan_id = 5,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "bpu-vdsp-ins3ch6",
		.instance = 3,
		.chan_id = 6,
		.pkg_size_max = 4096,
		.fifo_size = 64000,
		.fifo_type = 0,
		.dev_path = "/dev/ipcdrv",
		.dev_name = "ipcdrv"
	},
	{
		.name = "bpu-vdsp-ins3ch7",
		.instance = 3,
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
#endif
};
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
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
