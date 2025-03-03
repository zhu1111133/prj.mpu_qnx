/**
 * @file bpu_hw_io_linux.c
 *
 * @NO{S04E02C03U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu-core: hw-io: " fmt

#include "bpu_core.h"
#include "bpu_ctrl.h"
#include "bpu_core_hp.h"
#include "bpu_hw_io.h"
#include "hb_ipc_interface.h"
#include "utils/mempool.h"
#include "message/bpu_message.pb-c.h"
#include "ipc_os.h"
#include "bpu_osdep.h"
#include "of_fdt.h"
#include "mbox_os.h"

/* Use for diagnose re port payload code */
#define DIAG_ID	209
#define J6_BPU_IPC_INSTANCE          (32)

#define upper_32_bits(n) ((u32)(((n) >> 16) >> 16))

extern int mbox_send_message(struct mbox_chan *chan, void *mssg);
extern struct mbox_chan *mbox_request_channel(struct mbox_client *cl, int index);
/**
 * lower_32_bits - return bits 0-31 of a number
 * @n: the number we're accessing
 */
#define lower_32_bits(n) (u32)(n)

typedef enum _bpu_mb_type {
	TYPE_INVALID	= 0x10,
	TYPE_MB_ACK,
	TYPE_CMD,
	TYPE_CMD_ACK,
	TYPE_STATUS,
	TYPE_DATA,
	TYPE_RBUF_INFO,
	TYPE_END,
	TYPE_NUM		= TYPE_END - TYPE_INVALID,
} bpu_mb_type;

typedef struct bpu_mb_header {
	uint32_t online: 1;
	uint32_t type: 5;
	uint32_t reserved: 10;
	uint32_t size: 16;
} bpu_mb_header_t;


int32_t bpu_ipc_probe(void)
{

	qnx_drv_register_device("mailbox2", NULL, hb_pl320_probe);

	qnx_drv_register_device("ipc_instance32", NULL, hb_ipc_probe);

	return 0;
}

/**
 * @brief init bpu ipc
 *
 * @param[in] core: bpu core insatnce struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_ipc_init(bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	struct mbox_client tx_client = {0};
	struct mbox_chan *tx;
	uint32_t tmp_data[6] = {0};
	int32_t ret;
	bpu_mb_header_t *header = (bpu_mb_header_t *)tmp_data;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = core->host;
	tx_client.dev = host_core->osdev.dev;
	tx_client.tx_block = false;

	tx = mbox_request_channel(&tx_client, 0);
	if (IS_ERR(tx)) {
		bpu_dev_err(core->host, "no bpu ipc channel find %d\n", PTR_ERR(tx));
		return PTR_ERR(tx);
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	header->type = (uint32_t)TYPE_RBUF_INFO;
	header->size = 20;
	tmp_data[1] = upper_32_bits(core->task_map_base[1] + core->task_range_size);
	tmp_data[2] = lower_32_bits(core->task_map_base[1] + core->task_range_size);
	tmp_data[3] = upper_32_bits(core->task_map_base[0] + core->task_range_size);
	tmp_data[4] = lower_32_bits(core->task_map_base[0] + core->task_range_size);
	tmp_data[5] = (uint32_t)BPU_PAGE_SIZE;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_core_hp_time_update(core->host);
	ret = mbox_send_message(tx, tmp_data);
	if (ret < 0){
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core->host, "bpu ipc send message failed (%d)\n",ret);
	}
	mbox_chan_txdone(tx, 0);
	osal_mdelay(150);
	mbox_free_channel(tx);

	return ret;
}


int32_t bpu_ipc_get_instance_num(struct bpu_core *core)
{
	int32_t ipc_instance_num;
	int ret;

	/* Use core->reserved[1] to store ipc instance */
	ret = of_property_read_s32(core->osdev.dev->of_node, "ipc_instance", &ipc_instance_num);
	if (ret != 0) {
		ipc_instance_num = J6_BPU_IPC_INSTANCE;
	}

	return ipc_instance_num;
}

