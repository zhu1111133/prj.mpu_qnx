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

#include "bpu.h"
#include "bpu_prio.h"
#include "osal.h"
#include <ion_client.h>
#include <hb_mem_mgr.h>
#include <ion.h>
#include <reset.h>

#define DONE_FC_ID_DEPTH	(8)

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
	STATUS_CMD_MAX,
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

/**
 * @struct bpu_core
 * Define the struct for bpu core
 * In bpu driver, a struct bpu_core represents unique BPU core, the
 * bpu core operations need use struct bpu_core
 * @NO{S04E02C02}
 *
 * @var bpu_core::node
 * node for bpu framework record list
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
 * @var bpu_core::miscdev
 * for misc device node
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
	struct bpu_core_osdev osdev;
	struct tasklet_struct tasklet;
	struct bpu *host;
	struct device *dev;
	bpu_core_hw_inst_t inst;
	bpu_hw_io_t *hw_io;
	void *hyper;
	int16_t hyper_idx;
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
	uint8_t done_hw_ids_data[DONE_FC_ID_DEPTH * sizeof(uint64_t)]; /* TODO 确认大小端没问题 */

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

	struct bpu_core_mem log_mem;
	struct bpu_core_mem trace_mem;

	int32_t running_task_num;
	osal_complete_t no_task_comp;
	int32_t power_level;

	uint16_t hotplug;
	uint16_t hw_enabled;

	ktime_t last_done_point;
	ktime_t p_start_point;

	uint64_t p_run_time;
	uint32_t ratio;

	uint64_t last_err_point;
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
//void bpu_core_push_done_id(struct bpu_core *core, uint64_t id);
void bpu_core_delay_trig(struct bpu_core *core, uint32_t ms);
int32_t bpu_core_mem_alloc(struct bpu_core *core, size_t size, struct bpu_core_mem *mem);
int32_t bpu_core_mem_free(struct bpu_core *core, struct bpu_core_mem *mem);
int32_t bpu_core_hw_io_resource_alloc(struct bpu_core *core);
void bpu_core_hw_io_resource_free(struct bpu_core *core);
int32_t bpu_core_hp_iommu_map(struct bpu_core *core, uint64_t raw_addr,
		size_t size, uint64_t *map_addr, int32_t iommu_prot);
void bpu_core_hp_iommu_unmap(struct bpu_core *core, uint64_t map_addr, size_t size);
void bpu_core_hp_time_update(struct bpu_core *core);


// below for bpu_core_linux.c
void bpu_core_hw_inst_data_init(struct bpu_core *core);
void bpu_core_free_fifos(struct bpu_core *core);
void bpu_core_release_fw_mem(struct bpu_core *core);
void bpu_core_wait_user_tasks(struct bpu_core *core, struct bpu_user *buser);
void bpu_core_discard_user(struct bpu_user *buser);
struct bpu_user *bpu_core_create_user(struct bpu_core *core);
int32_t bpu_core_cancel_task(struct bpu_core *core, struct bpu_task *task);
int32_t bpu_core_check_to_open(struct bpu_core *core);
int32_t bpu_core_ioctl_set_clk(struct bpu_core *core, uint64_t *clock);
int32_t bpu_core_ioctl_set_freq(struct bpu_core *core, int16_t level);
int32_t bpu_core_ioctl_set_power(struct bpu_core *core, int16_t level);
int32_t bpu_core_hw_io_read_task(struct bpu_core *core, uint32_t *hw_id, uint32_t *err);
void bpu_core_push_done_id(struct bpu_core *core, uint64_t id);
void bpu_core_data_init(struct bpu_core *core);
bool bpu_ion_iommu_attached(struct bpu_core *core);
int32_t bpu_ion_iommu_reset_mapping(struct bpu_core *core);
int32_t bpu_ion_iommu_map_ion_phys(struct bpu_core *core, uint64_t phy_addr, size_t size, dma_addr_t *hb_iova);
void bpu_ion_iommu_unmap_ion_phys(struct bpu_core *core, dma_addr_t hb_iova, size_t size);
int32_t bpu_core_irq_handler_impl(int32_t irq, void *dev_id);
int32_t bpu_core_ioctl_impl(struct bpu_user *buser, uint32_t cmd, uint64_t arg);
int32_t bpu_core_irq_handler_impl(int32_t irq, void *dev_id);
int16_t bpu_core_ioctl_get_freq_level(struct bpu_core *core);
int16_t bpu_core_dvfs_get_level_num(struct bpu_core *core);
struct bpu_core *bpu_core_dev_alloc(void);
#ifdef ENABLE_QNX_SMMU
struct smmu_client * bpu_get_smmu_handle(void);
#endif
#define NAME_LEN		(10)
#define ID_LOOP_GAP		(10)
#define ID_MASK			(0xFFFFFFFFu)
#define STATE_SHIFT		(32u)
#define BYTE_MASK		(0xFFFFu)
#define LOG_MEM_SIZE	(0x100000)
#define TRACE_MEM_SIZE	(0x100000)


#endif //__BPU_CORE_H__
