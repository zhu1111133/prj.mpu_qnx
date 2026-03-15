/**
 * @file bpu_core.h
 *
 * @NO{S04E02C02U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_CORE_H__
#define __BPU_CORE_H__

#include "osal.h"
#ifdef __QNX__
#include <ion_client.h>
#include <hb_mem_mgr.h>
#include <reset.h>
#else
#include <linux/interrupt.h>
#include "../ion/ion.h"
#include "../smmu/hobot_ion_iommu.h"
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
#include <linux/devfreq.h>
#endif
#ifdef CONFIG_HOBOT_XJ3
#include <linux/pm_qos.h>
#endif
#endif
#include "bpu.h"
#include "bpu_prio.h"

#ifdef CONFIG_HOBOT_J5
#include <linux/hwspinlock.h>
#define HWLOCK_BPU_ID_BASE      (10)
#endif
#ifdef __linux__
#ifdef SOC_J6
#include <linux/scmi_protocol.h>
#endif
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#include "hb_powman.h"
#endif

#define DONE_FC_ID_DEPTH	(8)
#define MISC_RANGE_SIZE		(0x10000u)

/**
 * @enum bpu_core_status_cmd
 * @NO{S04E02C02}
 *
 * @var BUSY_STATE
 * get if bpu busy, 1:busy; 0:free
 * @var WORK_STATE
 * get bpu work or not_work(dead or hung)
 * @var UPDATE_STATE
 * To update some val for state check
 * @var TYPE_STATE
 * To get bpu core type(as pe type)
 */
enum bpu_core_status_cmd {
	/* get if bpu busy, 1:busy; 0:free*/
	BUSY_STATE = 0,
	/*
	 * get bpu work or not_work(dead or hung)
	 * return 1: working; 0: not work
	 */
	WORK_STATE,
	/* To update some val for state check */
	UPDATE_STATE,
	/* To get bpu core type(as pe type)*/
	TYPE_STATE,
	/* Make bpu hw process terminated */
	TERMINATE_RUN,
	CANCEL_USER_TASK,
	CORE_FW_RATIO,
	BUF_TIME_NT,
	BUF_TIME_GT,
	BPU_LOAD_FW,
	BPU_TEST,
	BPU_FW_VERSION,
	DEBUG_USER_TASK,
	BPU_EXCEPTION,
	STATUS_CMD_MAX,
	FW_HEARTBEAT_TIME,
};

struct bpu_buf_time_info {
	uint8_t prio;
	uint64_t time;
};

enum core_pe_type {
    CORE_TYPE_UNKNOWN,
    CORE_TYPE_4PE,
    CORE_TYPE_1PE,
    CORE_TYPE_2PE,
    CORE_TYPE_ANY,
    CORE_TYPE_INVALID,
};

#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
/**
 * @struct bpu_core_dvfs
 * Define the struct to store information for linux dvfs
 * @NO{S04E02C02}
 *
 * @var bpu_core_dvfs::devfreq
 * store linux devfreq struct pointer
 * @var bpu_core_dvfs::cooling
 * store linux thermal cooling device struct pointer
 * @var bpu_core_dvfs::profile
 * store linux devfreq profile struct pointer
 * @var bpu_core_dvfs::rate
 * store now work clock rate
 * @var bpu_core_dvfs::volt
 * store now work power work voltage
 * @var bpu_core_dvfs::level_num
 * store work freq level number
 */
struct bpu_core_dvfs {
	struct device *dev;
	struct devfreq *freq;
	struct thermal_cooling_device *cooling;
	struct devfreq_dev_profile profile;
	uint64_t rate;
	uint64_t volt;
	uint32_t level_num;

#ifdef SOC_J6
	struct scmi_protocol_handle *ph; /**< SCMI perf protocol handle. */
	const struct scmi_perf_proto_ops *
		perf_ops; /**< Represents the various operations provided by SCMI Performance Protocol. */
	int32_t domain_id; /**< Domain id of dmc freq. */
	struct scmi_device *sdev; /**< Pointer to the scmi device. */
#endif
};
#endif

struct bpu_clocks {
	struct clk *clks[6];
	char *names[6];
};

#define BUFCNT_NUM		(16u)
struct bpu_core_bufcnt_info {
	uint16_t index;
	uint64_t user_id;
	uint64_t id_info_offset;
};

/**
 * @enum hb_bpu_core_lock_flag_t
 * Describe lock flags for bpu core lock
 */
typedef enum {
	BPU_CORE_LOCK_DEFAULT 					= 0x0000, /**< Default lock */
	BPU_CORE_LOCK_NO_BLOCK 					= 0x0001, /**< Do not block when other process hold the lock */
	BPU_CORE_LOCK_ALLOW_OTHER_PROCESS_TASK	= 0x0002, /**< Allow other process without the core lock to submit task */
} hb_bpu_core_lock_flag_t;

/**
 * @struct bpu_core
 * Define the struct for bpu core
 * In bpu driver, a struct bpu_core represents unique BPU core, the
 * bpu core operations need use struct bpu_core
 * @NO{S04E02C02}
 *
 * @var bpu_core::node
 * node for bpu framework record list
 * @var bpu::devt
 * bpu core device no
 * @var bpu::c_dev
 * bpu core device cdev
 * @var bpu::name
 * bpu core device name
 * @var bpu_core::dev
 * for store bpu core linux device
 * @var bpu_core::host
 * bind bpu framework
 * @var bpu_core::inst
 * to store resources related with bpu hardware info
 * @var bpu_core::hw_io
 * the bpu hw io information and operations
 * @var bpu_core::hw_io_spin_lock
 * lock to protect use hw io
 * @var bpu_core::hyper
 * the bpu core hypervisor device
 * @var bpu_core::hyper_idx
 * the bpu core hypervisor device index
 * @var bpu_core::open_counter
 * record bpu core dev file open numberfor misc device node
 * @var bpu_core::hw_id_counter
 * for hw id creater which in bpu_task
 * @var bpu_core::pend_flag
 * use for bpu core pending
 * @var bpu_core::prio_sched
 * bind the bpu software prioity policy
 * @var bpu_core::irq
 * for interrupt
 * @var bpu_core::done_hw_ids
 * use to store bpu last done ids
 * @var bpu_core::regulator/clk/rst
 * power related for linux ctrl
 * @var bpu_core::buffered_time
 * to store the hw buffered tasks estimate time
 * @var bpu_core::fifo_created
 * for indicate if fifos in bpu core created
 * @var bpu_core::run_task_fifo
 * record bpu task which running by bpu core
 * @val bpu_core::done_task_fifo
 * record bpu task which has been done by bpu core
 * @val bpu_core::m_lock
 * lock to protect bpu core
 * @val bpu_core::spin_lock
 * lock to protect bpu core
 * @val bpu_core::user_list
 * to store bpu use which direct use the bpu core
 * @val bpu_core::index
 * the bpu core index in bpu framework
 * @val bpu_core::power_delay
 * for bpu core power operation delay time
 * @val bpu_core::dvfs
 * for linxu dvfs mechanism
 * @val bpu_core::running_task_num
 * record the core running task number
 * @val bpu_core::no_task_comp
 * for not task running on bpu core
 * @val bpu_core::power_level
 *  > 0; auto change by governor; <=0: manual levle, 0 is highest
 * @val bpu_core::hotplug
 * if hotplug = 1, powered off core's task will sched to other core
 * @val bpu_core::hw_enabled
 * identify if bpu core hardware enabled
 * @val bpu_core::tasklet
 * for interrupt bottom-half
 * @val bpu_core::last_done_point
 * for statistics
 * @val bpu_core::p_start_point
 * for statistics
 * @val bpu_core::p_run_time
 * to record bpu core tasks process time in statistical period
 * @val bpu_core::ratio
 * record bpu core running ratio
 * @val bpu_core::reserved
 * for reserved function
 */
struct bpu_core {
	osal_list_head_t list;
#ifdef __linux__
	dev_t devt;
	struct cdev c_dev;
	char *name;
#endif
	struct device *dev;
#ifdef __QNX__
	struct qnx_osdev osdev;
#endif
	struct bpu *host;
	bpu_core_hw_inst_t inst;
	bpu_hw_io_t *hw_io;
	void *hyper;
	int16_t hyper_idx;
	struct device *stl_dev;
	int32_t index;
	uint8_t use_iommu;
	uint64_t reserved[8];

	osal_spinlock_t hw_io_spin_lock;
	osal_atomic_t open_counter;

	osal_atomic_t hw_id_counter[MAX_HW_FIFO_NUM];

	osal_atomic_t pend_flag;

	struct bpu_prio *prio_sched;

	uint32_t irq;

	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	osal_fifo_t done_hw_ids;
	uint8_t done_hw_ids_data[DONE_FC_ID_DEPTH * sizeof(uint64_t)]; 
	struct regulator *regu;
	struct bpu_clocks clks;
	struct reset_control *rst;

	uint64_t buffered_time[MAX_HW_FIFO_NUM];
	uint32_t fifo_created;
	struct bpu_task *run_task_buf;
	osal_list_head_t run_task_list[MAX_HW_FIFO_NUM];

	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	osal_fifo_t done_task_fifo;

	osal_mutex_t m_lock;
	osal_spinlock_t spin_lock;

	osal_list_head_t user_list;

	uint32_t power_delay;

#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
	struct bpu_core_dvfs *dvfs;
#else
	void *dvfs;
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	struct hb_powman *powman;
#endif
	struct proc_dir_entry *log_msg_proc;
	struct proc_dir_entry *spu_log_msg_proc;
	struct proc_dir_entry *trace_msg_proc;
	struct proc_dir_entry *spu_trace_msg_proc;
	struct bpu_core_mem log_mem;
	struct bpu_core_mem spu_log_mem;
	struct bpu_core_mem trace_mem;
	struct bpu_core_mem spu_trace_mem;
#ifdef CONFIG_HOBOT_XJ3
	struct pm_qos_request pm_qos_req;
#endif
#ifdef CONFIG_HOBOT_J5
	struct hwspinlock *hwlock;
#endif
	int32_t running_task_num;
	osal_complete_t no_task_comp;
	int32_t power_level;

	uint16_t hotplug;
	uint16_t hw_enabled;

	struct tasklet_struct tasklet;
	ktime_t last_done_point;
	ktime_t p_start_point;

	uint64_t p_run_time;
	uint32_t ratio;

	uint64_t last_err_point;

	struct bpu_core_debug debug;

	struct bpu_core_bufcnt_info bufcnt_infos[BUFCNT_NUM];

	osal_waitqueue_t exclusive_waitqueue;
	osal_mutex_t exclusive_config_lock;
	osal_complete_t exclusive_complete;
	uint64_t execusive_user_id;
	uint64_t execusive_lock_flags;
};

static inline int32_t BPU_CORE_PRIO_NUM(struct bpu_core *core)
{
	int32_t prio_num;
	uint64_t in_flags;

	if (core == NULL) {
		return 0;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &in_flags);
	if (core->hw_io == NULL) {
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);
		return 0;
	}

	prio_num = (int32_t)core->hw_io->prio_num;
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);

	return prio_num;
}

static inline uint32_t BPU_CORE_TASK_ID_MAX(struct bpu_core *core)
{
	uint32_t task_id_max;
	uint64_t in_flags;

	if (core == NULL) {
		return 0xFFFFFFFFu;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &in_flags);
	if (core->hw_io == NULL) {
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);
		return 0xFFFFFFFFu;
	}

	task_id_max = core->hw_io->task_id_max;
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);

	return task_id_max;
}


static inline uint32_t BPU_CORE_TASK_PRIO_ID(struct bpu_core *core, uint32_t prio, uint32_t id)
{
	uint32_t result, id_mask, prio_mask;
	uint64_t in_flags;
	uint32_t prio_offset;

	if (core == NULL) {
		return 0;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &in_flags);
	if (core->hw_io == NULL) {
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);
		return 0;
	}

	prio_offset = (uint32_t)core->hw_io->prio_offset;
	id_mask = ((uint32_t)0x1 << prio_offset) - 1u;
	prio_mask = ((uint32_t)0xFFFF ^ id_mask) >> prio_offset;
	result = (id & id_mask) | ((prio & prio_mask) << prio_offset);
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);

	return result;
}

static inline uint32_t BPU_CORE_TASK_ID(struct bpu_core *core, uint32_t id)
{
	uint32_t result, id_mask;
	uint64_t in_flags;

	if (core == NULL) {
		return 0;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &in_flags);
	if (core->hw_io == NULL) {
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);
		return 0;
	}

	id_mask = ((uint32_t)0x1 << core->hw_io->prio_offset) - 1u;
	result = id & id_mask;
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);

	return result;
}

static inline uint32_t BPU_CORE_TASK_PRIO(struct bpu_core *core, uint32_t id)
{
	uint32_t result;
	uint64_t in_flags;

	if (core == NULL) {
		return 0;
	}

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &in_flags);
	if (core->hw_io == NULL) {
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);
		return 0;
	}

	result = id >> core->hw_io->prio_offset;
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &in_flags);

	return result;
}

int32_t bpu_core_task_report(struct bpu_core *core, struct bpu_task *task);
// void bpu_core_push_done_id(struct bpu_core *core, uint64_t id);
void bpu_core_delay_trig(struct bpu_core *core, uint32_t ms);
int32_t bpu_core_mem_alloc(struct bpu_core *core, size_t size, struct bpu_core_mem *mem);
int32_t bpu_core_mem_free(struct bpu_core *core, struct bpu_core_mem *mem);
int32_t bpu_core_hw_io_resource_alloc(struct bpu_core *core);
void bpu_core_hw_io_resource_free(struct bpu_core *core);
int32_t bpu_core_hp_iommu_map(struct bpu_core *core, uint64_t raw_addr,
		size_t size, uint64_t *map_addr, int32_t iommu_prot);
void bpu_core_hp_iommu_unmap(struct bpu_core *core, uint64_t map_addr, size_t size);
void bpu_core_hp_time_update(struct bpu_core *core);

#ifdef __QNX__
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
int32_t bpu_smmu_client_register(struct device *dev);
#ifdef ENABLE_QNX_SMMU
struct smmu_client * bpu_get_smmu_handle(void);
#endif
#endif

#endif //__BPU_CORE_H__
