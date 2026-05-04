
/**
 * @file bpu_hw_io.c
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
#ifdef __linux__
#include <linux/types.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/reset.h>
#include <linux/mailbox_client.h>
#include <linux/mailbox_controller.h>
#else
#include "ipc_os.h"
#include "of_fdt.h"
#include "mbox_os.h"
#include "hobot_diag.h"
#include "ipc_os.h"
#include "bpu.h"
#endif
#include "../../bpu_core.h"
#include "../../bpu_ctrl.h"
#include "../../bpu_core_hp.h"
#include "bpu_hw_io.h"
#include "hb_ipc_interface.h"
#include "utils/mempool.h"
#include "message/bpu_message.pb-c.h"

/* Use for diagnose report payload code */
#define DIAG_ID	209
#define WDT_CHECK_ENABLE	1
#ifdef __QNX__
#define J6_BPU_IPC_INSTANCE		(32)
#define upper_32_bits(n) ((u32)(((n) >> 16) >> 16))

#ifdef CONFIG_PCIE_HOBOT_EP_AI
bool hobot_fun_ai_mode_available(void);
#endif

/**
 * lower_32_bits - return bits 0-31 of a number
 * @n: the number we're accessing
 */
#define lower_32_bits(n) (u32)(n)

typedef enum {
	ACTION_ADD = 0,
	ACTION_DEL,
	ACTION_TRIGGER,
} bpu_comm_task_action_t;

enum info_type_t {
	INIT_INFO = 0x1,
	INIT_NUM,
};
#endif

typedef enum {
	BPU_ERR = 0x10,
	BPU_WDT,
} hb_bpu_status_t;

typedef enum {
	BPU_CTRL_INVAL = 0,
	BPU_FW_TEST,
	BPU_FW_DEBUG,
	BPU_FW_VM_RESET,
	BPU_FW_CANCEL_TASK,
	BPU_TIME_SYNC,
	BPU_FW_DEBUG_TASK,
	BPU_EXCEPTION_EVENT,
} hb_bpu_ctrl_t;

/*Use for bpu IPC */
#define J6_BPU_IPC_ON                (1)
#define J6_BPU_DEF_IPC_SETTING       (1)
#define J6_BPU_IPC_INSTANCE          (32)
#define J6_BPU_IPC_CHAN              (0)
#define J6_BPU_IPC_CTRL_SIZE         (0x80)/**< num_chans = 1, num_bufs = 2*/
#define J6_BPU_HEART_LOST            (0x55aa)

#define INFO_CORE_NUM   (4)
#define VM_NUM          (2)
#define HW_PRIO_NUM		(3)
typedef struct bpu_info_t {
	uint16_t core_num;
	uint8_t ratio[INFO_CORE_NUM];
	uint8_t vm_ratio[INFO_CORE_NUM][VM_NUM];
	uint64_t buffered_time[INFO_CORE_NUM][HW_PRIO_NUM];
	uint64_t fw_buffered_time[INFO_CORE_NUM][HW_PRIO_NUM];
} bpu_info_t;

typedef union {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	bpu_info_t	bpu;
} id_info_data_t;

typedef struct bpu_id_info {
	uint32_t version;
	uint32_t type;
	uint32_t id;
	id_info_data_t data;
} bpu_id_info_t;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
mem_pool_t *g_msg_pool;

static int32_t bpu_core_hw_enable(bpu_core_hw_inst_t *core);
static int32_t bpu_core_hw_disable(bpu_core_hw_inst_t *core);
static int32_t bpu_core_message_init_info_send(const bpu_core_hw_inst_t *core);
#ifdef __linux__
static int32_t bpu_core_enable_spu_log(const bpu_core_hw_inst_t *core);
#endif
static int32_t bpu_core_enable_spu_trace(const bpu_core_hw_inst_t *core);
static int32_t bpu_core_message_get(bpu_core_hw_inst_t *core, void *data, uint32_t len);
static int32_t bpu_core_message_ctrl_send(const bpu_core_hw_inst_t *core,
		uint32_t cmd, uint64_t args);
static int32_t bpu_core_hw_debug(const bpu_core_hw_inst_t *core,
    bpu_core_fw_debug_t *tmp_debug, void *buf, uint32_t len);
static void bpu_core_fusa_deinit(struct bpu *host, struct device *stl_dev);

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

#ifdef __linux__
typedef enum {
	ACTION_ADD = 0,
	ACTION_DEL,
	ACTION_TRIGGER,
} bpu_comm_task_action_t;

enum info_type_t {
	INIT_INFO = 0x1,
	INIT_NUM,
};
#endif

typedef struct bpu_init_info {
	uint64_t id_info_addr;
	uint32_t id_info_size;
	uint64_t heap_range_addr;
	uint64_t heap_range_paddr;
	uint32_t heap_range_size;
	uint64_t log_range_addr;
	uint32_t log_range_size;
	uint64_t trace_range_addr;
	uint32_t trace_range_size;
} bpu_init_info_t;

typedef struct bpu_hw_monitor {
	struct ipc_instance_cfg *bpu_ipc_info;
	osal_thread_t m_task;
	void *id_info_mem_base;
	uint64_t id_info_map_base;
	uint32_t id_info_size;
	struct bpu_core_mem heap_mem;
	struct bpu_task *record_task_ptr[BPU_MAX_ID_NUM];
	bpu_id_info_t *bpu_fw_info;
	uint64_t wdt_update_time;
	uint32_t test_cmd;
	int32_t test_status;
	osal_complete_t test_comp;
	osal_complete_t cancel_comp;
	osal_complete_t debug_comp;
	osal_complete_t task_debug_comp;
} bpu_hw_monitor_t;

#ifdef __QNX__
int32_t bpu_ipc_probe(void)
{

	qnx_drv_register_device("mailbox2", NULL, hb_pl320_probe);

	qnx_drv_register_device("ipc_instance32", NULL, hb_ipc_probe);

	return 0;
}
#endif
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
static int32_t bpu_ipc_init(bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	struct mbox_client tx_client = {0};
	struct mbox_chan *tx;
	uint32_t tmp_data[6] = {0};
	int32_t ret;
	bpu_mb_header_t *header = (bpu_mb_header_t *)tmp_data;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = core->host;
	tx_client.dev = host_core->dev;
	tx_client.tx_block = false;

	tx = mbox_request_channel(&tx_client, 0);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	if (IS_ERR(tx)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core->host, "no bpu ipc channel find %ld\n", PTR_ERR(tx));
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(tx);
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	header->type = (uint32_t)TYPE_RBUF_INFO;
	header->size = 20;
	tmp_data[1] = upper_32_bits(core->task_map_base[1] + core->task_range_size);
	tmp_data[2] = lower_32_bits(core->task_map_base[1] + core->task_range_size);
	tmp_data[3] = upper_32_bits(core->task_map_base[0] + core->task_range_size);
	tmp_data[4] = lower_32_bits(core->task_map_base[0] + core->task_range_size);
#ifdef __linux__
	tmp_data[5] = (uint32_t)PAGE_SIZE;
#else
	tmp_data[5] = (uint32_t)BPU_PAGE_SIZE;
#endif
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

#ifdef __QNX__
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_ipc_get_instance_num(struct bpu_core *core)
{
	int32_t ipc_instance_num;
	int ret;

	/* Use core->reserved[1] to store ipc instance */
	ret = of_property_read_s32(core->dev->of_node, "ipc_instance", &ipc_instance_num);
	if (ret != 0) {
		ipc_instance_num = J6_BPU_IPC_INSTANCE;
	}

	return ipc_instance_num;
}
#endif

#ifdef J6_BPU_IPC_ON
/**
 * @NO{S04E02C03I}
 * @brief recv callback function for bpu ipc
 *
 * @param[in] userdata: bpu core insatnce struct pointer
 * @param[in] instance: ipc instance
 * @param[in] chan_id: ipc channel id
 * @param[in] buf: recv buffer
 * @param[in] size: recv buffer size
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_ipc_recv_callback(uint8_t *userdata, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
	int32_t ret;
	bpu_core_hw_inst_t *core = (bpu_core_hw_inst_t *)userdata;

	if (core == NULL) {
		bpu_pr_err("core is null\n");
		return;
	}

	ret = bpu_core_message_get(core, buf, (uint32_t)size);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	if (ret != 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core->host, "bpu core %d recv ipc msg failed !!!\n", core->index);
	}

	//release remote ipc acquire buf
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_dev_err(core->host, "bpu core %d release remote ipc buf failed !!!\n", core->index);
	}
}
#endif


static int32_t bpu_core_hw_read_task(const bpu_core_hw_inst_t *core,
		uint32_t *tmp_id, uint32_t *err);
static int32_t bpu_core_message_task_send(const bpu_core_hw_inst_t *core,
		struct bpu_task *task);

/**
 * @brief read bpu hardware register
 *
 * @param[in] core: bpu core insatnce struct pointer
 * @param[in] offset: reg offset
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
uint32_t bpu_core_reg_read(const bpu_core_hw_inst_t *core, uint32_t offset)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
	return readl((uint8_t *)core->base + offset);
}

/**
 * @brief write bpu hardware register
 *
 * @param[in] core: bpu core insatnce struct pointer
 * @param[in] offset: reg offset
 * @param[in] val: value write to the register
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* break E1, no return logic inside the function */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_core_reg_write(const bpu_core_hw_inst_t *core,
		uint32_t offset, uint32_t val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
	writel(val, (uint8_t *)core->base + offset);
}
#ifdef __linux__
/**
 * @brief read bpu hardware register with doubule check
 *
 * @param[in] core: bpu core insatnce struct pointer
 * @param[in] offset: reg offset
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_core_safe_reg_read(const bpu_core_hw_inst_t *core, uint32_t offset)
{
	uint32_t val1, val2, val3;

	val1 = bpu_core_reg_read(core, offset);
	val2 = bpu_core_reg_read(core, offset);

	if (val1 == val2) {
		return val1;
	}

	val3 = bpu_core_reg_read(core, offset);
	if (val1 == val3) {
		return val1;
	}

	if (val2 == val3) {
		return val2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_dev_err((struct bpu_core *)core->host,
			"BPU Core safe reg[0x%x] read failed!!\n", offset);

	return val1;
}


/**
 * @brief write bpu hardware register with double check
 *
 * @param[in] core: bpu core insatnce struct pointer
 * @param[in] offset: reg offset
 * @param[in] val: value write to the register
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* compare write and expected value to guarant write success */
static __maybe_unused int32_t bpu_core_safe_reg_write(const bpu_core_hw_inst_t *core,
		uint32_t offset, uint32_t val)
{
	uint32_t tmp_val;

	bpu_core_reg_write(core, offset, val);
	tmp_val = bpu_core_safe_reg_read(core, offset);

	if (tmp_val == val) {
		return 0;
	}

	/* may be report error to dignose*/
	return -EINVAL;
}
#endif
/**
 * @brief bpu hw_io monitor thread function
 *
 * @param[in] data: bpu core insatnce struct pointer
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
static int bpu_hw_io_monitor_thread(void *data)
{
	uint64_t tmp_time_point;
	int32_t loop_time;
	osal_thread_t *thd = NULL;
	struct bpu_core *host_core;
	uint64_t flags;
	int32_t ret;

#ifdef WDT_CHECK_ENABLE
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_core_hw_inst_t *core = (bpu_core_hw_inst_t *)data;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	bpu_hw_monitor_t * tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
	if (tmp_monitor != NULL)
		thd = &tmp_monitor->m_task;
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;

	 /* send data to fw use bpu_ipc_info to report monitor start */
	while (!osal_thread_should_stop(thd)) {
		loop_time = 200;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
		if (tmp_monitor != NULL)
			thd = &tmp_monitor->m_task;
		else {
			bpu_pr_err("%s tmp_monitor get failed\n", __func__);
			break;
		}
		tmp_time_point = bpu_get_time_point();
		 /* pending timeout read data from ipc and parse for next step */
#ifdef WDT_CHECK_ENABLE
		osal_spin_lock_irqsave(&host_core->spin_lock, &flags);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		if ((tmp_time_point > tmp_monitor->wdt_update_time + (2 * SECTONS))
				&& (tmp_time_point > bpu_core_last_done_time(host_core) + 500 * (SECTONS / SECTOMS))) {
			osal_spin_unlock_irqrestore(&host_core->spin_lock, &flags);
			ret = bpu_core_message_ctrl_send(core, (uint32_t)BPU_FW_TEST, 1);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			if ((osal_complete_wait_uninterruptible_timeout(&tmp_monitor->test_comp, 100) == 0u) || (ret < 0)) {
				osal_pr_info("core(%d) BPU FW may be hung [%lld, %lld!!]\n", host_core->index, tmp_time_point, tmp_monitor->wdt_update_time);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
				bpu_extra_ops_report(core, J6_BPU_HEART_LOST, (uint64_t)(((uint64_t)((uint64_t)(DIAG_ID) << 16u)) | ((uint64_t)(__LINE__))), 2u);
				bpu_sched_recover_core(core->host);
			}
		} else {
			osal_spin_unlock_irqrestore(&host_core->spin_lock, &flags);
			 /* For timestamp sync */
			(void)bpu_core_message_ctrl_send(core, (uint32_t)BPU_TIME_SYNC, 0);
		}
#endif
		while ((loop_time > 0) && (!osal_thread_should_stop(thd))) {
			osal_msleep(5);
			loop_time--;
		}
	}

	return 0;
}

/**
 * @brief get available entry index from tmu
 *
 * @param[in] core: bpu core insatnce struct pointer
 *
 * @return entry index
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_tmu_get_avail_entry_index(const bpu_core_hw_inst_t *core)
{
	return bpu_core_reg_read(core, REG_BPU_SYS_REG_TMU_GET_AVAILABLE_BY_HOST(0));
}

/**
 * @brief put bpu task to hardware core by tmu
 *
 * @param[in] core: bpu core insatnce struct pointer
 * @param[in] prio: bpu task priority
 * @param[in] index: entry index
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_tmu_put_task(const bpu_core_hw_inst_t *core, uint8_t prio, uint32_t index)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_core_hp_time_update(core->host);

	if (prio == 0u) {
		bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_PUT_P0_TASK_BY_HOST(0), index);
	} else if (prio == 1u) {
		bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_PUT_P1_TASK_BY_HOST(0), index);
	} else {
		bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_PUT_P2_TASK_BY_HOST(0), index);
	}
}

/**
 * @brief set bpu task info to hardware core by tmu
 *
 * @param[in] core: bpu core insatnce struct pointer
 * @param[in] task_index: entry index
 * @param[in] task: bpu task struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_tmu_set_task_info(const bpu_core_hw_inst_t *core, uint32_t task_index, struct bpu_task *task)
{
	uint32_t tmp_reg_val = 0;
	struct user_bpu_task *task_info = &task->info;

	tmp_reg_val |= (uint32_t)(task_info->model_id & 0xffffu);
	tmp_reg_val |= (uint32_t)((task->hw_id & 0xfffu) << 16u);
	tmp_reg_val |= (uint32_t)0x1 << 28u;

    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD0(0, task_index), tmp_reg_val);
}

/**
 * @brief set bpu task extra info to hardware core by tmu
 *
 * @param[in] core: bpu core insatnce struct pointer
 * @param[in] task_index: entry index
 * @param[in] user_id: bpu user id
 * @param[in] extra_data_addr: extra data address
 * @param[in] extra_data_size: extra data size
 * @param[in] bind_data_addr: bind addr address
 * @param[in] bind_data_size: bind data size
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_tmu_set_task_extra_descripter(const bpu_core_hw_inst_t *core,
		uint32_t task_index, uint64_t user_id,
		uint64_t extra_data_addr, uint32_t extra_data_size,
		uint64_t bind_data_addr, uint32_t bind_data_size)
{
    if (core == NULL) {
        return;
    }

    if(task_index <= 0u || task_index > 63u){
        return;
    }

    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD1(0, task_index), bpu_lower32(user_id));
    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD2(0, task_index), bind_data_size);
    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD3(0, task_index), bpu_upper32(bind_data_addr));
    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD4(0, task_index), bpu_lower32(bind_data_addr));
    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD5(0, task_index), extra_data_size);
    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD6(0, task_index), bpu_upper32(extra_data_addr));
    bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_DESCRIPTOR_TASKN_WORD7(0, task_index), bpu_lower32(extra_data_addr));
}

/**
 * @brief init bpu fusa
 *
 * @param[in] host: bpu struct pointer
 * @param[in] stl_dev: bpu stl device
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
static int32_t bpu_core_fusa_init(struct bpu *host, struct device *stl_dev)
{
	int32_t ret = 0;

	if (host->extra_ops != NULL) {
		if (host->extra_ops->init != NULL) {
			ret = host->extra_ops->init(stl_dev);
			if (ret < 0) {
				return ret;
			}
		}
	}

	return ret;
}
#ifdef __QNX__
EXPORT_SYMBOL(bpu_core_fusa_init);
#endif
/**
 * @brief init bpu hardware core
 *
 * @param[in] core: bpu core instance struct pointer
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
static int32_t bpu_core_hw_init(bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	int32_t ret;
	uint32_t i;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;

	ret = bpu_core_hp_enable(host_core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core hp enable failed\n");
		return ret;
	}

#ifndef CONFIG_PCIE_HOBOT_EP_AI
	if (host_core->host != NULL) {
		ret = bpu_core_fusa_init(host_core->host, host_core->stl_dev);
		if (ret < 0) {
			dev_err(host_core->dev, "bpu core init fusa failed when reset\n");
		}
	}
#endif

	for (i = 0; i < BPU_PRIO_NUM; i++) {
		if (core->task_map_base[i] == 0u) {
			if (core->is_sim > 0u) {
				core->task_map_base[i] = core->task_phy_base[i] - 0x80000000;
			} else {
				//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
				ret = bpu_core_hp_iommu_map(host_core, core->task_phy_base[i], core->task_range_size + (uint32_t)MISC_RANGE_SIZE,
						(dma_addr_t *)&core->task_map_base[i],
						//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
						IOMMU_READ | IOMMU_WRITE);
				if (ret < 0) {
#ifndef CONFIG_PCIE_HOBOT_EP_AI
					if (host_core->host != NULL) {
						bpu_core_fusa_deinit(host_core->host, host_core->stl_dev);
					}
#endif
					(void)bpu_core_hp_disable(host_core);
					bpu_dev_err(host_core, "bpu core iomap task mem failed\n");
					return ret;
				}
			}
		}
	}

	bpu_ipc_init(core);
	return 0;
}

static void bpu_core_hw_deinit(bpu_core_hw_inst_t *core)
{
	uint32_t i;
	struct bpu_core *host_core;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;

#ifndef CONFIG_PCIE_HOBOT_EP_AI
	if (host_core->host != NULL) {
		bpu_core_fusa_deinit(host_core->host, host_core->stl_dev);
	}
#endif

	(void)bpu_core_hp_disable(host_core);

	for (i = 0; i < BPU_PRIO_NUM; i++) {
		if (core->task_map_base[i] != 0u) {
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
			bpu_core_hp_iommu_unmap(host_core, core->task_map_base[i], core->task_range_size + (uint32_t)MISC_RANGE_SIZE);
			core->task_map_base[i] = 0;
		}
	}
}

/**
 * @NO{S04E02C03I}
 * @brief bpu hardware reset
 *
 * @param[in] core: bpu core instance struct pointer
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
static int32_t bpu_core_hw_rst(bpu_core_hw_inst_t *core)
{
	int32_t ret;
	struct bpu_core *host_core;
	struct device *dev;

	if (core == NULL) {
		bpu_pr_err("Reset invalid bpu core!\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;
	dev = host_core->dev;

	ret = bpu_core_hw_disable(core);
	if (ret < 0) {
		dev_err(dev, "bpu core disable failed\n");
	}

	ret = bpu_core_hw_enable(core);
	if (ret < 0) {
		dev_err(dev, "bpu core enable failed\n");
	}

	return 0;
}

/**
 * @brief enable bpu core monitor
 *
 * @param[in] core: bpu core instance struct pointer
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_monitor_enable(bpu_core_hw_inst_t *core)
{
	int32_t i;
	struct bpu_core *host_core;
	bpu_hw_monitor_t *tmp_monitor;
	uint32_t ipc_instance_num;
	osal_thread_attr_t attr;
	int32_t ret;
#if J6_BPU_IPC_ON
	//pools must be sorted in ascending order by buffer size
	struct ipc_pool_info ipcf_cfg_buf_pool[] = {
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
	struct ipc_channel_info ipcf_cfg_channel_info[] = {
		{
			.num_pools	 	= 1,					/**< number of pools*/
			.pools 			= ipcf_cfg_buf_pool,	/**< pointer to pools*/
			.recv_callback  = bpu_ipc_recv_callback,/**< receive callback function*/
			.userdata 		= NULL,					/**< user data of callback function*/
		}
	};

	//ipcf_cfg_instances[0] is default setting
	struct ipc_instance_cfg ipcf_cfg_instances[4] = {
		//BPU CORE default setting
		{
			.timeout = 5000,
			.trans_flags = 0,
			.mbox_chan_idx = 32,/** FIXME HW mailbox channel index !!!!can not inconflict with other bpu core !!!*/
			.custom_cfg = {
				/** TODO  bpu share memery addr should Confirm with haisheng.jia */
				.data_local_addr = 0x34100000,/**< address of data local share memory*/
				.data_remote_addr = 0x34200000,/**< address of data remote share memory*/
				.data_size = 0x1000,/**< size of data share memory, remote size is equal to local size*/
				.ctrl_local_addr = 0x34101000,/**< ctrl address of local share memory*/
				.ctrl_remote_addr = 0x34201000,/**< ctrl address of remote share memory*/
				.ctrl_size = 0xa00,/**< size of ctrl share memory, remote size is equal to local size*/
				.num_chans = 1,/** number of channel	*/
				.chans = ipcf_cfg_channel_info,/** pointer to channels	*/
			},
		},
	};
#endif
	if (core->reserved[0] == 0u) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		host_core = (struct bpu_core *)core->host;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		tmp_monitor = osal_malloc(sizeof(bpu_hw_monitor_t));
		if (tmp_monitor == NULL) {
			return -ENOMEM;
		}
		memset(tmp_monitor, 0, sizeof(bpu_hw_monitor_t));
		if (core->id_info_mem == NULL) {
			osal_free(tmp_monitor);
			bpu_dev_err(host_core, "no valid memory for bpu id infomation sync\n");
			return -ENOMEM;
		}
		tmp_monitor->id_info_mem_base = core->id_info_mem->addr;
		tmp_monitor->id_info_size = (uint32_t)core->id_info_mem->size;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		tmp_monitor->bpu_fw_info = (bpu_id_info_t *)tmp_monitor->id_info_mem_base;
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		tmp_monitor->bpu_fw_info->data.bpu.ratio[core->index] = 0;
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		tmp_monitor->bpu_fw_info->data.bpu.vm_ratio[core->index][0]= 0;
		for (i = 0; i < HW_PRIO_NUM; i++) {
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			tmp_monitor->bpu_fw_info->data.bpu.buffered_time[core->index][i] = 0ULL;
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			tmp_monitor->bpu_fw_info->data.bpu.fw_buffered_time[core->index][i] = 0ULL;
		}
		if (tmp_monitor->id_info_map_base == 0u) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			ret = bpu_core_hp_iommu_map(host_core, core->id_info_mem->phy_addr,
					tmp_monitor->id_info_size, (dma_addr_t *)&tmp_monitor->id_info_map_base,
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
					IOMMU_READ | IOMMU_WRITE);
			if (ret < 0) {
				osal_free(tmp_monitor);
				bpu_dev_err(host_core, "bpu core map id info mem failed\n");
				return ret;
			}
		}

		if (core->mem_heap_size > 0u) {
			ret = bpu_core_mem_alloc(host_core, core->mem_heap_size, &tmp_monitor->heap_mem);
			if (ret < 0) {
				bpu_core_hp_iommu_unmap(host_core, tmp_monitor->id_info_map_base, tmp_monitor->id_info_size);
				osal_free(tmp_monitor);
				bpu_dev_err(host_core, "bpu core hw io create mem heap failed[0x%x]\n", core->mem_heap_size);
				return ret;
			}
		}

		if (core->log_mem != NULL) {
			if (core->log_mem->addr != NULL) {
				ret = bpu_core_mem_alloc(host_core, core->log_mem->size, core->log_mem);
				if (ret < 0) {
					bpu_dev_err(host_core, "bpu core hw io map log mem failed\n");
				}
			}
		}

		if (core->trace_mem != NULL) {
			if (core->trace_mem->addr != NULL) {
				ret = bpu_core_mem_alloc(host_core, core->trace_mem->size, core->trace_mem);
				if (ret < 0) {
					bpu_dev_err(host_core, "bpu core hw io map trace mem failed\n");
				}
			}
		}
#if J6_BPU_IPC_ON
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		tmp_monitor->bpu_ipc_info = osal_malloc(sizeof(struct ipc_instance_cfg));
		if (tmp_monitor->bpu_ipc_info == NULL) {
			if (core->trace_mem != NULL) {
				if (core->trace_mem->addr != NULL) {
					(void)bpu_core_mem_free(host_core, core->trace_mem);
				}
			}
			if (core->log_mem != NULL) {
				if (core->log_mem->addr != NULL) {
					(void)bpu_core_mem_free(host_core, core->log_mem);
				}
			}
			bpu_core_hp_iommu_unmap(host_core, tmp_monitor->id_info_map_base,
					tmp_monitor->id_info_size);
			(void)bpu_core_mem_free(host_core, &tmp_monitor->heap_mem);
			osal_free(tmp_monitor);
			bpu_dev_err(host_core, "bpu core alloc ipc info failed \n");
			return -ENOMEM;
		}
		memset(tmp_monitor->bpu_ipc_info, 0, sizeof(struct ipc_instance_cfg));

#if J6_BPU_DEF_IPC_SETTING
		ipcf_cfg_instances[0].custom_cfg.chans->userdata = (uint8_t *)core;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		ipcf_cfg_instances[0].custom_cfg.data_local_addr = (u64)core->task_base[0]
									+ core->task_range_size;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		ipcf_cfg_instances[0].custom_cfg.data_remote_addr = (u64)core->task_base[1]
									+ core->task_range_size;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		ipcf_cfg_instances[0].custom_cfg.data_size = (uint32_t)MISC_RANGE_SIZE - J6_BPU_IPC_CTRL_SIZE;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		ipcf_cfg_instances[0].custom_cfg.ctrl_local_addr = (u64)core->task_base[0]
									+ core->task_range_size
									+ MISC_RANGE_SIZE
									- J6_BPU_IPC_CTRL_SIZE;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		ipcf_cfg_instances[0].custom_cfg.ctrl_remote_addr = (u64)core->task_base[1]
									+ core->task_range_size
									+ MISC_RANGE_SIZE
									- J6_BPU_IPC_CTRL_SIZE;
		ipcf_cfg_instances[0].custom_cfg.ctrl_size = J6_BPU_IPC_CTRL_SIZE;
#else
		// TODO get ipc cfg info from dtb or local arry, To distinguish between different core
		ipcf_cfg_instances[host_core.index].custom_cfg.chans->userdata = (uint8_t *)core;
		ipcf_cfg_instances[host_core.index].trans_flags = 0;

#endif

#ifdef __linux__
		/* Use core->reserved[1] to store ipc instance */
		ret = of_property_read_s32(host_core->dev->of_node, "ipc_instance", &ipc_instance_num);
		if (ret != 0) {
			ipc_instance_num = J6_BPU_IPC_INSTANCE;
		}
		core->reserved[1] = ipc_instance_num;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ipcf_cfg_instances[0].mbox_chan_idx = ipc_instance_num;
#else
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ipc_instance_num = (uint64_t)bpu_ipc_get_instance_num(host_core);
		core->reserved[1] = ipc_instance_num;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ipcf_cfg_instances[0].mbox_chan_idx = ipc_instance_num;
#endif

#if J6_BPU_DEF_IPC_SETTING
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ret = hb_ipc_open_instance(ipc_instance_num, &ipcf_cfg_instances[0]);
#else
		ret = hb_ipc_open_instance(ipc_instance_num, &ipcf_cfg_instances[host_core.index]);
#endif
		if (ret < 0) {
			osal_free(tmp_monitor->bpu_ipc_info);
			tmp_monitor->bpu_ipc_info = NULL;
			if (core->trace_mem != NULL) {
				if (core->trace_mem->addr != NULL) {
					(void)bpu_core_mem_free(host_core, core->trace_mem);
				}
			}
			if (core->log_mem != NULL) {
				if (core->log_mem->addr != NULL) {
					(void)bpu_core_mem_free(host_core, core->log_mem);
				}
			}
			bpu_core_hp_iommu_unmap(host_core, tmp_monitor->id_info_map_base,
					tmp_monitor->id_info_size);
			(void)bpu_core_mem_free(host_core, &tmp_monitor->heap_mem);
			osal_free(tmp_monitor);
			bpu_dev_err(host_core, "bpu core create bpu fw connnetion failed\n");
			return ret;
		}
#endif

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
		core->reserved[0] = (uint64_t)tmp_monitor;
		tmp_monitor->wdt_update_time = bpu_get_time_point();
		tmp_monitor->test_status = 0;
		tmp_monitor->test_cmd = 0;
		osal_complete_init(&tmp_monitor->test_comp);
		osal_complete_init(&tmp_monitor->cancel_comp);
		osal_complete_init(&tmp_monitor->debug_comp);
		osal_complete_init(&tmp_monitor->task_debug_comp);

		memset(&attr, 0, sizeof(attr));
		(void)snprintf(attr.name, sizeof(attr.name) - 1u, "bpu_hw_io_%um", core->index);
		ret = osal_thread_init(&tmp_monitor->m_task, &attr, bpu_hw_io_monitor_thread, core);
		if (ret < 0) {
			bpu_dev_err(host_core, "bpu core create %s thread failed\n", attr.name);
		} else {
			ret = osal_thread_start(&tmp_monitor->m_task);
			if (ret < 0) {
				bpu_dev_err(host_core, "bpu core start %s thread failed\n", attr.name);
			}
		}

		if (ret < 0) {
#ifdef J6_BPU_IPC_ON
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			(void)hb_ipc_close_instance(ipc_instance_num);
			osal_free(tmp_monitor->bpu_ipc_info);
#endif
			if (core->trace_mem != NULL) {
				if (core->trace_mem->addr != NULL) {
					(void)bpu_core_mem_free(host_core, core->trace_mem);
				}
			}
			if (core->log_mem != NULL) {
				if (core->log_mem->addr != NULL) {
					(void)bpu_core_mem_free(host_core, core->log_mem);
				}
			}
			(void)bpu_core_mem_free(host_core, &tmp_monitor->heap_mem);
			bpu_core_hp_iommu_unmap(host_core, tmp_monitor->id_info_map_base,
					tmp_monitor->id_info_size);
			bpu_dev_err(host_core, "bpu core hw io create monitor failed\n");
			osal_free(tmp_monitor);
			core->reserved[0] = 0u;
			return -ENOMEM;
		}
	}

	return 0;
}

/**
 * @brief disable bpu monitor thread
 *
 * @param[in] core: bpu core instance struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_monitor_thread_disable(bpu_core_hw_inst_t *core)
{
	bpu_hw_monitor_t *tmp_monitor;

	if (core->reserved[0] != 0u) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
		tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		(void)osal_thread_destory(&tmp_monitor->m_task);

#ifdef J6_BPU_IPC_ON
		if (tmp_monitor->bpu_ipc_info != NULL) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
			(void)hb_ipc_close_instance((uint32_t)core->reserved[1]);
			osal_free(tmp_monitor->bpu_ipc_info);
			tmp_monitor->bpu_ipc_info = NULL;
		}
#endif
	}
}

/**
 * @brief release bpu monitor resources
 *
 * @param[in] core: bpu core instance struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_core_monitor_resource_release(bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	bpu_hw_monitor_t *tmp_monitor;

	if (core->reserved[0] != 0u) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		host_core = (struct bpu_core *)core->host;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
		tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];

		if (core->trace_mem->addr != NULL) {
			(void)bpu_core_mem_free(host_core, core->trace_mem);
		}
		if (core->spu_trace_mem->addr != NULL) {
			(void)bpu_core_mem_free(host_core, core->spu_trace_mem);
		}
#ifdef __linux__
		if (core->spu_log_mem->addr != NULL) {
			(void)bpu_core_mem_free(host_core, core->spu_log_mem);
		}
#endif
		(void)bpu_core_mem_free(host_core, core->log_mem);
		(void)bpu_core_mem_free(host_core, &tmp_monitor->heap_mem);
		if (tmp_monitor->id_info_map_base != 0u) {
			bpu_core_hp_iommu_unmap(host_core, tmp_monitor->id_info_map_base,
					tmp_monitor->id_info_size);
			tmp_monitor->id_info_map_base = 0;
		}
		osal_free(tmp_monitor);
		core->reserved[0] = 0;
	}
}

/**
 * @brief disable bpu core monitor
 *
 * @param[in] core: bpu core instance struct pointer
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_monitor_disable(bpu_core_hw_inst_t *core)
{
	bpu_core_monitor_thread_disable(core);

	bpu_core_monitor_resource_release(core);

	return 0;
}

/**
 * @brief clear tmu queue
 *
 * @param[in] core: bpu core instance struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_clear_tmu_queue(bpu_core_hw_inst_t *core)
{
	uint32_t irq_status;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	do {
		irq_status = bpu_core_reg_read(core, REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST0(0));
		if ((irq_status & 0x3000000u) != 0u) {
			bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST0(0), irq_status);
		}
	} while ((irq_status & 0x3000000u) != 0u);
}

/**
 * @brief init bpu core clock
 *
 * @param[in] core: bpu core struct pointer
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
static int32_t bpu_core_clock_init(struct bpu_core *core)
{
	int32_t ret = 0;

	ret = bpu_core_clk_off(core);
	if (ret < 0) {
		bpu_dev_err(core, "bpu core clk disable failed\n");
		return ret;
	}

	ret = bpu_core_clk_on(core);
	if (ret < 0) {
		bpu_dev_err(core, "bpu core clk enable failed\n");
		return ret;
	}

	return ret;
}

/**
 * @NO{S04E02C03I}
 * @brief enable bpu hardware core
 *
 * @param[in] core: bpu core instance struct pointer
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t bpu_core_hw_enable(bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	int32_t ret;

	if (core == NULL) {
		bpu_pr_err("try enable invalid bpu core\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;

	if (core->task_base[0] == NULL) {
		ret = bpu_core_hw_io_resource_alloc(host_core);
		if (ret < 0) {
			bpu_dev_err(host_core, "bpu core memory not prepare\n");
			return -ENOMEM;
		}
	}

	ret = bpu_core_power_on(host_core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core power enable failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = bpu_core_clock_init(host_core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core clk init failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_power_off;
	}

	ret = bpu_core_hw_init(core);
	if (ret != 0) {
		bpu_dev_err(host_core, "bpu core hw init failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_clk_off;
	}

	host_core->hw_enabled = 1;
	ret = bpu_core_monitor_enable(core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core monitor enable failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_hp_dis;
	}

	bpu_core_clear_tmu_queue(core);
	osal_mdelay(10);//TODO
	ret = bpu_core_message_init_info_send(core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core init info init failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_monitor_dis;
	}
#ifdef __linux__
	ret = bpu_core_enable_spu_log(core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core enable spu log failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_monitor_dis;
	}
#endif

	ret = bpu_core_enable_spu_trace(core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core enable spu trace failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_monitor_dis;
	}

	osal_mdelay(1);//TODO

	return 0;

err_monitor_dis:
	(void)bpu_core_monitor_disable(core);
err_bpu_hp_dis:
	(void)bpu_core_hw_deinit(core);
err_bpu_clk_off:
	host_core->hw_enabled = 0;
	(void)bpu_core_clk_off(host_core);
err_bpu_power_off:
	(void)bpu_core_power_off(host_core);
err_exit:

	return -1;
}


/**
 * @brief release bpu fusa device
 *
 * @param[in] host: bpu struct pointer
 * @param[in] stl_dev: bpu fuas device pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_fusa_deinit(struct bpu *host, struct device *stl_dev)
{
	struct bpu_extra_ops *host_extra_ops = host->extra_ops;

	if (host_extra_ops != NULL) {
		if (host_extra_ops->deinit != NULL) {
			host_extra_ops->deinit(stl_dev);
		}
	}
}
#ifdef __QNX__
EXPORT_SYMBOL(bpu_core_fusa_deinit);
#endif
/**
 * @NO{S04E02C03I}
 * @brief disable bpu hardware core
 *
 * @param[in] core: bpu core instance struct pointer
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
static int32_t bpu_core_hw_disable(bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	int32_t ret;

	if (core == NULL) {
		bpu_pr_err("Disable invalid bpu core!\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;

	if (core->task_base[0] == NULL) {
		bpu_dev_err(host_core, "bpu core already disabled\n");
		return 0;
	}

	ret = bpu_core_message_ctrl_send(core, (uint32_t)BPU_FW_VM_RESET, 0);
	if (ret < 0) {
		bpu_dev_err(host_core, "reset fw status when disable failed\n");
	}

	/* wait bpu enters wfi mode  */
	osal_mdelay(1);

	host_core->hw_enabled = 1;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIE
	bpu_core_monitor_thread_disable(core);
#else
	(void)bpu_core_monitor_disable(core);
#endif

	/* diable core hp and release resources */
	bpu_core_hw_deinit(core);

#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIE
	bpu_core_monitor_resource_release(core);
#endif
	host_core->hw_enabled = 0;

	/*
	 * Write reg to prevent bpu access ddr when disable, which may
	 * occur fusa noc error.
	 */
	ret = bpu_core_clk_off(host_core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core clk disable failed\n");
	}

	/* bpu_iso_set */

	ret = bpu_core_power_off(host_core);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core power disable failed\n");
	}

	bpu_core_hw_io_resource_free(host_core);

	return ret;
}

/**
 * @brief confirm bpu core priority
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] priority: priority number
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
static uint8_t bpu_confirm_prio(const bpu_core_hw_inst_t *core, uint32_t priority)
{
	if (priority >= BPU_PRIO_NUM) {
		priority = BPU_PRIO_NUM - 1u;
	}

	return (uint8_t)priority;
}

/**
 * @brief prio delay time
 *
 * @return delay time
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint16_t caculate_delay_time(void)
{
	return 3u;
}

/**
 * @NO{S04E02C03I}
 * @brief write bpu task to hardware core
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] task: bpu task struct pointer
 * @param[in] offpos: write offset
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_hw_write_task(const bpu_core_hw_inst_t *core,
		struct bpu_task *task, uint32_t offpos)
{
	struct bpu_core *host_core;
	bpu_hw_monitor_t *tmp_monitor;
	uint8_t tmp_hw_prio, tmp_vm_ratio;
	uint32_t to_write_index, avail_num;
	int32_t ret;
	struct user_bpu_task *task_info;
	uint64_t task_id;
	uint32_t slice_size;

	if (core == NULL) {
		bpu_pr_err("Write invalid bpu core!\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];

	if ((core->task_base[1] == NULL) || (core->task_base[0] == NULL) ||
		(tmp_monitor == NULL)) {
		bpu_dev_err(host_core, "bpu core not enable\n");
		return -ENODEV;
	}

	if ((task == NULL) || (task->task_data == NULL)) {
		bpu_dev_err(host_core, "bpu core write invalid task\n");
		return -EINVAL;
	}
	task_info = &task->info;
	task_id = task_info->id;
	slice_size = task_info->slice_size;

	if (task_info->type == (uint32_t)BYPASS_TASK_TYEP) {
		ret = bpu_core_message_task_send(core, task);
		if (ret <= 0) {
			return 0;
		}

		tmp_monitor->record_task_ptr[task_id] = task;
		return 1;
	}

	/* Check if resource could be used by the vm, if not, delay trigger and recheck */
	{
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		tmp_vm_ratio = tmp_monitor->bpu_fw_info->data.bpu.vm_ratio[core->index][0];
		if ((tmp_vm_ratio > core->vm_thres) && (tmp_vm_ratio <= 100u)) {
			bpu_core_delay_trig(host_core, caculate_delay_time());
			return 0;
		}
	}

	osal_pr_debug("!!task%llu, model%llu, user_id %llu, len = 0x%x, slice size 0x%x\n",
					task_id, task_info->model_id, task_info->user_id,
					task_info->length, slice_size);
	if ((slice_size > BPU_TASK_SIZE) && (task_info->task_mem == 0u)) {
		bpu_dev_err(host_core, "write task has invalid task length(%d) > (%d)\n",
						slice_size, BPU_TASK_SIZE);
		return -EINVAL;
	}

	if ((slice_size == 0u) && ((task_info->task_mem == 0u) || (task_info->task_mem_size == 0u))) {
		bpu_dev_err(host_core, "No valid bpu task data\n");
		return -EINVAL;
	}

	avail_num = bpu_core_reg_read(core, REG_BPU_SYS_REG_TMU_AVAIL_ENTRY(0)) & REG_BPU_SYS_REG_TMU_AVAIL_ENTRY_MASK;
	if (avail_num < 2u) {
		return -EBUSY;
	}

	to_write_index = bpu_tmu_get_avail_entry_index(core);
	tmp_hw_prio = bpu_confirm_prio(core, task_info->priority);
	bpu_tmu_set_task_info(core, to_write_index, task);

	if (slice_size > 0u) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		(void)memcpy((void *)(core->task_base[tmp_hw_prio] + to_write_index * BPU_TASK_SIZE),
				(const void *)task->task_data, (uint64_t)slice_size);
		bpu_tmu_set_task_info(core, to_write_index, task);
		bpu_tmu_set_task_extra_descripter(core, to_write_index, task_info->user_id,
				core->task_map_base[tmp_hw_prio] + to_write_index * (uint64_t)BPU_TASK_SIZE,
				slice_size, task_info->bind_mem, task_info->bind_mem_size);
	} else {
		bpu_tmu_set_task_info(core, to_write_index, task);
		bpu_tmu_set_task_extra_descripter(core, to_write_index, task_info->user_id,
				task_info->task_mem, task_info->task_mem_size,
				task_info->bind_mem, task_info->bind_mem_size);
	}

	task->index = to_write_index;
	bpu_tmu_put_task(core, tmp_hw_prio, to_write_index);

	return 1;
}

/**
 * @NO{S04E02C03I}
 * @brief read bpu task from hardware core
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] tmp_id: bpu task id
 * @param[out] err: err number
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
static int32_t bpu_core_hw_read_task(const bpu_core_hw_inst_t *core,
		uint32_t *tmp_id, uint32_t *err)
{
	bpu_hw_monitor_t *tmp_monitor;
	uint32_t irq_status;
	uint16_t task_id;

	if (core == NULL) {
		bpu_pr_err("Read invalid bpu core!\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];

#ifdef CONFIG_PCIE_HOBOT_EP_AI
	if (hobot_fun_ai_mode_available()) {
		bpu_pac_raise_irq(core->index);
		return 0;
	}
#endif

	irq_status = bpu_core_reg_read(core, REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST0(0));
	if (irq_status == 0u) {
#ifdef __QNX__
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		(void)diag_send_event_software(ModuleId_Bpu0, EventId_IrqMismatch, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
#endif
		return 0;
	}

	task_id = (uint16_t)((irq_status & 0x0fff0000u) >> 16u);

	*tmp_id = task_id;

	if ((irq_status & BPU_SYS_REG_TMU_DONE_INT_STATUS_BIT) > 0u) {
		*err = 0;
	}

	if ((irq_status & BPU_SYS_REG_TMU_TERMINATE_INT_STATUS_BIT) > 0u) {
		*err = 1;
	}
	if ((tmp_monitor != NULL) && (task_id < BPU_MAX_ID_NUM)) {
		tmp_monitor->record_task_ptr[task_id] = NULL;
	}

	/* to clear interrupt queue status */
	bpu_core_reg_write(core, REG_BPU_SYS_REG_TMU_TASK_INTERRUPT_TO_HOST0(0),
			irq_status | BPU_SYS_REG_TMU_TERMINATE_INT_STATUS_BIT | BPU_SYS_REG_TMU_DONE_INT_STATUS_BIT);

	return 1;
}

/**
 * @NO{S04E02C03I}
 * @brief cancel bpu task from hardware core
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] task: bpu task struct pointer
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
static int32_t bpu_core_hw_cancel_task(const bpu_core_hw_inst_t *core,
		struct bpu_task *task)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *host_core = core->host;
	struct user_bpu_task *task_info = &task->info;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	bpu_hw_monitor_t *tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
	int32_t ret;

	if (tmp_monitor == NULL) {
		return -ENODEV;
	}

	osal_complete_reinit(&tmp_monitor->cancel_comp);
	ret = bpu_core_message_ctrl_send(core, (uint32_t)BPU_FW_CANCEL_TASK, task_info->id);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core cancel task hw id(%lu) failed\n", task_info->id);
		return ret;
	}
	(void)osal_complete_wait_uninterruptible_timeout(&tmp_monitor->cancel_comp, HZ / 100);
	osal_msleep(5);

	return 0;
}

/**
 * @NO{S04E02C03I}
 * @brief trigger bpu task debug from hardware core
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] task: bpu task struct pointer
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
static int32_t bpu_core_hw_triger_task_debug(const bpu_core_hw_inst_t *core,
		struct bpu_task *task)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *host_core = core->host;
	struct user_bpu_task *task_info = &task->info;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	bpu_hw_monitor_t *tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
	int32_t ret;

	if (tmp_monitor == NULL) {
		return -ENODEV;
	}

	osal_complete_reinit(&tmp_monitor->task_debug_comp);
	ret = bpu_core_message_ctrl_send(core, (uint32_t)BPU_FW_DEBUG_TASK, task_info->id);
	if (ret < 0) {
		bpu_dev_err(host_core, "bpu core trigger task debug hw id(%lu) failed\n", task_info->id);
		return ret;
	}
	(void)osal_complete_wait_uninterruptible_timeout(&tmp_monitor->task_debug_comp, HZ / 100);

	return 0;
}

/**
 * @brief send bpu message by ipc
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] data: bpu message task
 * @param[in] type: bpu message type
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t bpu_core_message_send(const bpu_core_hw_inst_t *core,
		void *data, Bpu__Message__Type type)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *host_core = core->host;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	bpu_hw_monitor_t *tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
	Bpu__Message bpu_msg = BPU__MESSAGE__INIT;
	void *ipc_buf = NULL;
	uint32_t len, len2;
	uint32_t ipc_instance_num;
	int32_t check_times = 1;
	int32_t ret;

	if (tmp_monitor == NULL) {
		return -ENOMEM;
	}

	ipc_instance_num = (uint32_t)core->reserved[1];

	bpu_msg.type = type;
	switch (type) {
	case BPU__MESSAGE__TYPE__TYPE_TASK:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_msg.task = (Bpu__Message__Task *)data;
		break;
	case BPU__MESSAGE__TYPE__TYPE_INFO_SET:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_msg.info = (Bpu__Message__Info *)data;
		check_times = 50;
		break;
	case BPU__MESSAGE__TYPE__TYPE_CTRL:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_msg.ctrl = (Bpu__Message__Ctrl *)data;
		break;
	case BPU__MESSAGE__TYPE__TYPE_STATUS:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		bpu_msg.status = (Bpu__Message__Status *)data;
		break;
	default:
		return -EINVAL;
	}

	do {
#if J6_BPU_IPC_ON
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		ret = hb_ipc_is_remote_ready(ipc_instance_num);
		if (ret == 0) {
			break;
		}
#endif
		check_times--;
		if (check_times > 0) {
			osal_mdelay(100);
		}
	} while (check_times > 0);
	if (ret != 0) {
		bpu_dev_err(host_core, "bpu core not connect to bpu fw, send msg failed\n");
		return ret;
	}

	len = (uint32_t)bpu__message__get_packed_size(&bpu_msg);
	if (len == 0u) {
		return 0;
	}

#ifdef J6_BPU_IPC_ON
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	ret = hb_ipc_acquire_buf(ipc_instance_num, J6_BPU_IPC_CHAN, len, (uint8_t **)&ipc_buf);
	if (ret != 0) {
		bpu_dev_err(host_core,"Remote ipc is not ready\n");
		bpu_dev_err(host_core, "bpu core hw io alloc ipc buff failed\n");
		return (-1);
	}
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	len2 = (uint32_t)bpu__message__pack(&bpu_msg, ipc_buf);
	if (len != len2) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		(void)hb_ipc_release_buf(ipc_instance_num, J6_BPU_IPC_CHAN, ipc_buf);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	bpu_core_hp_time_update(host_core);
	/* senf buffer data to IPC */
#ifdef J6_BPU_IPC_ON
	//send buf to risc
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ret = hb_ipc_send(ipc_instance_num, J6_BPU_IPC_CHAN,  ipc_buf, len);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		if (hb_ipc_release_buf(ipc_instance_num, J6_BPU_IPC_CHAN, ipc_buf) < 0) {
			bpu_dev_err(host_core, "bpu core %d ipc release buf failed(%d)\n", core->index, ret);
		}
		bpu_dev_err(host_core, "bpu core %d hw io send message data failed(%d, %d)\n",
				core->index, len, ret);
		return ret;
	}

#endif

	return 0;
}

/**
 * @brief send bpu task message by ipc
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] task: bpu task struct pointer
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_message_task_send(const bpu_core_hw_inst_t *core,
		struct bpu_task *task)
{
	Bpu__Message__Task msg_task = BPU__MESSAGE__TASK__INIT;
	struct user_bpu_task *task_info = &task->info;

	msg_task.id = (uint32_t)task_info->id;
	msg_task.model_id = (uint32_t)task_info->model_id;
	msg_task.type = task_info->type;
	if ((task_info->slice_size % 4u) > 0u) {
		osal_pr_info("task data may need to modify to integral multiple uint32\n");
	}
	msg_task.action = (uint32_t)ACTION_ADD;
	msg_task.n_datas = (uint64_t)task_info->slice_size / 4u;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	msg_task.datas = (uint32_t *)task->task_data;

	return bpu_core_message_send(core, &msg_task, BPU__MESSAGE__TYPE__TYPE_TASK);
}

/**
 * @brief send bpu ctrl message
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] cmd: bpu cmd
 * @param[in] args: params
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
static int32_t bpu_core_message_ctrl_send(const bpu_core_hw_inst_t *core,
		uint32_t cmd, uint64_t args)
{
	Bpu__Message__Ctrl msg_ctrl = BPU__MESSAGE__CTRL__INIT;

	msg_ctrl.cmd = cmd;
	msg_ctrl.arg = args;

	return bpu_core_message_send(core, &msg_ctrl, BPU__MESSAGE__TYPE__TYPE_CTRL);
}

/**
 * @brief send bpu init message
 *
 * @param[in] core: bpu core instance struct pointer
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_message_init_info_send(const bpu_core_hw_inst_t *core)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	bpu_hw_monitor_t *tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
	struct bpu_core_mem *heap_mem = &tmp_monitor->heap_mem;
	Bpu__Message__Info init_info = BPU__MESSAGE__INFO__INIT;
	bpu_init_info_t init_info_data;
	struct bpu_core_mem *log_mem = core->log_mem;
	struct bpu_core_mem *trace_mem = core->trace_mem;

	init_info.info_type = (uint32_t)INIT_INFO;

	init_info_data.id_info_addr = tmp_monitor->id_info_map_base;
	init_info_data.id_info_size = tmp_monitor->id_info_size;
	init_info_data.heap_range_addr = heap_mem->os_iova_addr;
	init_info_data.heap_range_paddr = heap_mem->device_iova_addr;
	init_info_data.heap_range_size = (uint32_t)heap_mem->size;
	init_info_data.log_range_addr = log_mem->os_iova_addr;
	init_info_data.log_range_size = (uint32_t)log_mem->size;
	init_info_data.trace_range_addr = trace_mem->os_iova_addr;
	init_info_data.trace_range_size = (uint32_t)trace_mem->size;

	init_info.n_datas = sizeof(bpu_init_info_t) / 4u;
	init_info.datas = (uint32_t *)&init_info_data;

	return bpu_core_message_send(core, &init_info, BPU__MESSAGE__TYPE__TYPE_INFO_SET);
}
#ifdef __linux__
/**
 * @brief send bpu spu log info
 *
 * @param[in] core: bpu core instance struct pointer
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
static int32_t bpu_core_enable_spu_log(const bpu_core_hw_inst_t *core)
{
	int32_t ret = 0;
	struct bpu_core *host_core;
	bpu_core_fw_debug_t fw_debug;
	struct bpu_core_mem *spu_log_mem;

	if (core == NULL) {
		return 0;
	}

	spu_log_mem = core->spu_log_mem;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;
	if (spu_log_mem->addr != NULL) {
		ret = bpu_core_mem_alloc(host_core, spu_log_mem->size, spu_log_mem);
		if (ret < 0) {
			bpu_dev_err(host_core, "bpu core hw io map spu log mem failed\n");
			return ret;
		}

		fw_debug.spu_log.type = (uint32_t)DEBUG_SPU_LOG;
		fw_debug.spu_log.size = (uint32_t)spu_log_mem->size;
		fw_debug.spu_log.base = spu_log_mem->os_iova_addr;

		return bpu_core_hw_debug(core, &fw_debug, NULL, 0);
	}

	return 0;
}
#endif

static int32_t bpu_core_enable_spu_trace(const bpu_core_hw_inst_t *core)
{
	int32_t ret = 0;
	struct bpu_core *host_core;
	bpu_core_fw_debug_t fw_debug;
	struct bpu_core_mem *spu_trace_mem;

	if (core == NULL) {
		return 0;
	}

	spu_trace_mem = core->spu_trace_mem;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;
	if (spu_trace_mem->addr != NULL) {
		ret = bpu_core_mem_alloc(host_core, spu_trace_mem->size, spu_trace_mem);
		if (ret < 0) {
			bpu_dev_err(host_core, "bpu core hw io map spu log mem failed\n");
			return ret;
		}

		fw_debug.spu_trace.type = (uint32_t)DEBUG_SPU_TRACE;
		fw_debug.spu_trace.size = (uint32_t)spu_trace_mem->size;
		fw_debug.spu_trace.base = spu_trace_mem->os_iova_addr;

		return bpu_core_hw_debug(core, &fw_debug, NULL, 0);
	}

	return 0;
}

/**
 * @brief get bpu messages
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] data: message
 * @param[in] len: message length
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t bpu_core_message_get(bpu_core_hw_inst_t *core, void *data, uint32_t len)
{
	bpu_hw_monitor_t *tmp_monitor;
	struct bpu_core *host_core;
	Bpu__Message *msg = NULL;
	uint64_t flags;

	if (core == NULL) {
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = core->host;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];

	if ((data == NULL) || (len == 0u) || (tmp_monitor == NULL)) {
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	msg = bpu__message__unpack(NULL, len, data);
	if (msg != NULL) {
		switch (msg->type) {
			case BPU__MESSAGE__TYPE__TYPE_STATUS: {
				if (msg->status->st_type == (uint32_t)BPU_WDT) {
					osal_spin_lock_irqsave(&host_core->spin_lock, &flags);
					tmp_monitor->wdt_update_time = bpu_get_time_point();
					osal_spin_unlock_irqrestore(&host_core->spin_lock, &flags);
				}
				if (msg->status->st_type == (uint32_t)BPU_ERR) {
					osal_pr_info("get bpu fw err = 0x%x\n", msg->status->status);
					bpu_extra_ops_report(core, 0, msg->status->status, 2);
				}
				break;
			}
			case BPU__MESSAGE__TYPE__TYPE_INFO_SET_ACK: {
				if (msg->info_ack->info_type == (uint32_t)INIT_INFO) {
					if (msg->info_ack->status != 0u) {
						bpu_core_message_init_info_send(core);
					} else {
						osal_pr_info("**************Set init info success\n");
					}
				}
				break;
			}
			case BPU__MESSAGE__TYPE__TYPE_TASK:
				/* code */
				break;
			case BPU__MESSAGE__TYPE__TYPE_TASK_ACK: {
				bpu_core_task_report(host_core, tmp_monitor->record_task_ptr[msg->task_ack->id]);
				bpu_task_bypass_clear(tmp_monitor->record_task_ptr[msg->task_ack->id]);
				tmp_monitor->record_task_ptr[msg->task_ack->id] = NULL;
				break;
			}
			case BPU__MESSAGE__TYPE__TYPE_CTRL_ACK: {
				if (msg->ctrl_ack->cmd == (uint32_t)BPU_FW_CANCEL_TASK) {
					if ((tmp_monitor->record_task_ptr[msg->ctrl_ack->status] != NULL) && (msg->ctrl_ack->status != 0u)) {
					}
					osal_complete(&tmp_monitor->cancel_comp);
				}
				if (msg->ctrl_ack->cmd == (uint32_t)BPU_FW_TEST) {
					tmp_monitor->test_status = (int32_t)msg->ctrl_ack->status;
					osal_complete(&tmp_monitor->test_comp);
				}
				if (msg->ctrl_ack->cmd == (uint32_t)BPU_FW_DEBUG) {
					osal_complete(&tmp_monitor->debug_comp);
				}
				if (msg->ctrl_ack->cmd == (uint32_t)BPU_FW_DEBUG_TASK) {
					osal_complete(&tmp_monitor->task_debug_comp);
				}
				/* code */
				break;
			}
			case BPU__MESSAGE__TYPE__TYPE_CTRL: {
				if (msg->ctrl->cmd == (uint32_t)BPU_FW_DEBUG_TASK) {
					osal_spin_lock_irqsave(&host_core->spin_lock, &flags);
					bpu_core_task_event_to_user(host_core, msg->ctrl->arg, TASK_USER_DEFINE);
					osal_spin_unlock_irqrestore(&host_core->spin_lock, &flags);
				}
				break;
			}
			default:
				//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS] ## violation reason SYSSW_V_16.4_01
				break;
		}
	}

	bpu__message__free_unpacked(msg, NULL);

	return 0;
}

/* bpu preread 4 task in fifo, +2 for margin */
#define LAG_FC_NUM     (6)
/**
 * @NO{S04E02C03I}
 * @brief resolve bpu hardware core cmd
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] cmd: hardware core cmd
 * @param[in] args: cmd args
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bpu_core_hw_cmd(bpu_core_hw_inst_t *core, uint32_t cmd, uint64_t args)
{
	struct bpu_core *host_core;
	bpu_hw_monitor_t *tmp_monitor;
	uint64_t user_id;
	struct bpu_task *tmp_task;
	struct bpu_buf_time_info *tmp_buf_time;
	uint32_t tmp_busy = 0;
	int32_t i, ret = 0;

	if (core == NULL) {
		bpu_pr_err("Get Status from invalid bpu core!\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	host_core = (struct bpu_core *)core->host;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
	if (core->task_base[0] == NULL) {
		/* bpu power domain not enable, read reg will hung on j5*/
		return -ENODEV;
	}
	switch (cmd) {
	case (uint32_t)BPU_FW_VERSION:
		ret = 0;
		if ((tmp_monitor != NULL) && (tmp_monitor->bpu_fw_info != NULL)) {
			if ((tmp_monitor->bpu_fw_info->type == 0u) && (tmp_monitor->bpu_fw_info->id == 0u)) {
				ret = (int32_t)tmp_monitor->bpu_fw_info->version;
			}
		}
		break;
	case (uint32_t)BUSY_STATE:
		ret = (int32_t)tmp_busy;
		break;
	case (uint32_t)WORK_STATE:
		ret = 1;
		break;
	case (uint32_t)UPDATE_STATE:
		/* do nothing just update regs*/
		break;
	case (uint32_t)TYPE_STATE:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
		ret = (int32_t)(core->arch_magic >> 16u);
		break;
	case (uint32_t)TERMINATE_RUN:
		ret = 0;
		break;
	case (uint32_t)CANCEL_USER_TASK:
		user_id = args;
		if (tmp_monitor != NULL) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			for (i = 0; i < BPU_MAX_ID_NUM; i++) {
				if (tmp_monitor->record_task_ptr[i] != NULL) {
					tmp_task = tmp_monitor->record_task_ptr[i];
					if (tmp_task->user_id == user_id) {
						ret = bpu_core_hw_cancel_task(core, tmp_task);
						if (ret < 0) {
							bpu_dev_err(host_core, "To Cancel bpu task[%lu] failed when user exit]\n", tmp_task->user_id);
						}
					}
				}
			}
		}
		ret = 0;
		break;
	case (uint32_t)DEBUG_USER_TASK:
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
		tmp_task = (struct bpu_task *)args;
		if (tmp_task != NULL) {
			ret = bpu_core_hw_triger_task_debug(core, tmp_task);
			if (ret < 0) {
				dev_info(host_core->dev, "To Trigger bpu task[%lld] debug failed]\n", tmp_task->user_id);
			}
		}
		ret = 0;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case CORE_FW_RATIO:
		if ((tmp_monitor != NULL) && (tmp_monitor->bpu_fw_info != NULL)) {
			osal_pr_debug("core ratio = %d vm ratio = %d\n", tmp_monitor->bpu_fw_info->data.bpu.ratio[0], tmp_monitor->bpu_fw_info->data.bpu.vm_ratio[0][0]);
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case BUF_TIME_NT:
		if (args != 0u) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
			tmp_buf_time = (struct bpu_buf_time_info *)args;
			if ((tmp_monitor != NULL) && (tmp_monitor->bpu_fw_info != NULL)) {
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				tmp_monitor->bpu_fw_info->data.bpu.buffered_time[core->index][tmp_buf_time->prio] = tmp_buf_time->time;
			}
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case BUF_TIME_GT:
		if (args != 0u) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
			tmp_buf_time = (struct bpu_buf_time_info *)args;
			if ((tmp_monitor != NULL) && (tmp_monitor->bpu_fw_info != NULL)) {
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				tmp_buf_time->time = tmp_monitor->bpu_fw_info->data.bpu.fw_buffered_time[core->index][tmp_buf_time->prio];
			}
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case BPU_LOAD_FW:
		if (core->is_sim > 0u) {
			ret = 0;
			break;
		}
		ret = bpu_load_fw(core);
		if (ret < 0) {
			bpu_dev_err(host_core, "Load bpu firmware Failed\n");
		}
		osal_pr_debug("bpu_load_fw success\n");
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case BPU_TEST:
		if (args != 0u) {
			osal_complete_reinit(&tmp_monitor->test_comp);
			tmp_monitor->test_cmd = (uint32_t)args;
			ret = bpu_core_message_ctrl_send(core, (uint32_t)BPU_FW_TEST, args);
			if (ret < 0) {
#ifdef __linux__
				bpu_fw_dumpmem();
#endif
				return ret;
			}
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			if (osal_complete_wait_uninterruptible_timeout(&tmp_monitor->test_comp, 2 * HZ) == 0u) {
#ifdef __linux__
				bpu_fw_dumpmem();
#endif
				ret = -EBUSY;
			} else {
				ret = tmp_monitor->test_status;
			}
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case BPU_EXCEPTION: {
		ret = bpu_core_message_ctrl_send(core, (uint32_t)BPU_EXCEPTION_EVENT, args);
		break;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	case FW_HEARTBEAT_TIME: {
		uint64_t *tmp_timestamp;
		if (args != 0u) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
			tmp_timestamp = (uint64_t *)args;
			*tmp_timestamp = bpu_core_fw_heartbeat_timestamp((struct bpu_core *)host_core);
			ret = 1;
		}
		break;
	}
	default: {
		bpu_dev_err(host_core, "Invalid bpu state cmd[%d]\n", cmd);
		ret = -EINVAL;
		break;
	}
	}

	return ret;
}

/**
 * @NO{S04E02C03I}
 * @brief resolve bpu hardware core debug cmd
 *
 * @param[in] core: bpu core instance struct pointer
 * @param[in] cmd: hardware core cmd
 * @param[in] args: cmd args
 * @param[in] val: cmd args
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
static int32_t bpu_core_hw_debug(const bpu_core_hw_inst_t *core,
    bpu_core_fw_debug_t *tmp_debug, void *buf, uint32_t len)
{
    int32_t ret;
    uint32_t debug_mem_size;
    struct bpu_core_mem *bpu_core_debug_mem;
    bpu_core_fw_debug_t *fw_debug;
    struct bpu_core *host_core;
    bpu_hw_monitor_t *tmp_monitor;

    if (core == NULL || tmp_debug->type >= (uint32_t)DEUBG_TYPE_NUM) {
        return -EINVAL;
    }
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
    host_core = (struct bpu_core*)core->host;
    //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
    tmp_monitor = (bpu_hw_monitor_t *)core->reserved[0];
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
    bpu_core_debug_mem = (struct bpu_core_mem*)osal_kzalloc_pmc(sizeof(struct bpu_core_mem), OSAL_KMALLOC_KERNEL);
    if (bpu_core_debug_mem == NULL) {
        bpu_pr_err("alloc bpu core fw debug failed\n");
        return -ENOMEM;
    }

	debug_mem_size = (uint32_t)sizeof(bpu_core_fw_debug_t) + len;
    /* alloc debug memory */
    ret = bpu_core_mem_alloc(host_core, debug_mem_size, bpu_core_debug_mem);
    if (ret < 0) {
        osal_kfree_pmc(bpu_core_debug_mem);
        bpu_pr_err("alloc bpu core fw debug memory failed\n");
        return -ENOMEM;
    }

    /* fill debug memory */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
    fw_debug = (bpu_core_fw_debug_t*)bpu_core_debug_mem->addr;
    *fw_debug = *tmp_debug;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
    if (len != 0 && buf != NULL) {
        memcpy((void*)(fw_debug->str_write.buf), (void*)buf, len);
    }

    ret = bpu_core_message_ctrl_send(core, (uint32_t)BPU_FW_DEBUG, bpu_core_debug_mem->os_iova_addr);
    if (ret == 0) {
        if (osal_complete_wait_uninterruptible_timeout(&tmp_monitor->debug_comp, 2 * HZ) == 0) {
            bpu_pr_err("bpu fw debug timeout\n");
            ret = -EBUSY;
        }
    }

    bpu_core_mem_free(host_core, bpu_core_debug_mem);
	osal_kfree_pmc(bpu_core_debug_mem);

    return ret;
}

static bpu_hw_io_t hw_io = {
	.version = 0,
	.prio_num		= BPU_PRIO_NUM,
	.prio_offset	= PRIO_ID_SHIFT,
	.task_size		= BPU_TASK_SIZE,
	.task_capacity 	= TASK_MAX_DEPTH,
	.task_id_max	= HW_ID_MAX,
	.arch = ARCH_NASH,
	.ops = {
		.enable		= bpu_core_hw_enable,
		.disable	= bpu_core_hw_disable,
		.reset		= bpu_core_hw_rst,
		.set_clk	= NULL,
		.set_volt	= NULL,
		.write_task	= bpu_core_hw_write_task,
		.read_task	= bpu_core_hw_read_task,
		.cancel_task	= bpu_core_hw_cancel_task,
		.cmd		= bpu_core_hw_cmd,
		.debug		= bpu_core_hw_debug,
	},
};

/**
 * @NO{S04E02C03I}
 * @brief init bpu hardware io
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_msg_pool: global message poll
 * @data_updated g_msg_pool: global message poll
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef __linux__
static int __init bpu_hw_io_init(void)
#else
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int bpu_hw_io_init(void)
#endif
{
	int32_t ret;

	hw_io.version = BPU_HW_IO_VERSION;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	g_msg_pool = mem_pool_init(0x10000, false, 0x10);
	if (g_msg_pool == NULL) {
		bpu_pr_err("BPU Core driver alloc message pool failed\n");
		return -ENOMEM;
	}

	ret = bpu_hw_io_register(&hw_io);
	if (ret != 0) {
		bpu_pr_err("BPU Core driver register HW IO failed\n");
	}

	return ret;
}

/**
 * @NO{S04E02C03I}
 * @brief release bpu hardware io
 *
 * @data_read g_msg_pool: global message poll
 * @data_updated g_msg_pool: global message poll
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef __linux__
static void __exit bpu_hw_io_exit(void)
#else
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_hw_io_exit(void)
#endif
{
	hw_io.version = 0;
	bpu_hw_io_unregister(&hw_io);
	if (g_msg_pool != NULL) {
		(void)mem_pool_destroy(g_msg_pool);
		g_msg_pool = NULL;
	}
}

module_init(bpu_hw_io_init);
module_exit(bpu_hw_io_exit);
MODULE_DESCRIPTION("Hardware IO Driver for Horizon BPU Process Core");
MODULE_AUTHOR("Zhang Guoying<guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");

