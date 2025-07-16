/**
 * @file bpu_core.c
 *
 * @NO{S04E02C02U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#define pr_fmt(fmt) "bpu-core: " fmt
#include "bpu.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"
#include "bpu_core.h"
#include "bpu_core_hp.h"

#include "bpu_osdep.h"

/* Use for diagnose report payload code */
#define DIAG_ID	207


#define MAX_RECORD_MEM_NUM	(1024)
static int32_t bpu_core_alloc_fifos(struct bpu_core *core);

/**
 * @brief wake up user threads to read task status
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task pointer
 * @param[in] tmp_user: bpu_user pointer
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
static int32_t bpu_core_task_report_user(struct bpu_core *core, struct bpu_task *task,
					struct bpu_user *tmp_user)
{
	int32_t ret;

	if (tmp_user->is_alive > 0u) {
		/* There is no space, drop one */
		if (osal_fifo_is_full(&tmp_user->done_task_fifo)) {
			bpu_dev_err(core, "user[%d] (%d)read data too Slow\n",
					osal_fifo_len(&tmp_user->done_task_fifo), (uint32_t)(tmp_user->id & USER_MASK));
			osal_fifo_skip_n(&tmp_user->done_task_fifo, (uint32_t)sizeof(task->info));
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_fifo_in(&tmp_user->done_task_fifo, &task->info, (uint32_t)sizeof(task->info));
		if (ret < 1) {
			bpu_dev_err(core, "bpu buffer bind user error\n");
			return -ENOMEM;
		}
#if defined(__linux__)
		osal_wake_up(&tmp_user->poll_wait);
#elif __QNX__
		os_poll_wait_wake((os_poll_wait_t *)&tmp_user->notify);
#endif
	}
	tmp_user->running_task_num--;

	if ((tmp_user->running_task_num <= 0) && (tmp_user->is_alive == 0u)) {
		osal_complete(&tmp_user->no_task_comp);
	}

	return 0;
}

/**
 * @brief record bpu task in bpu core
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task pointer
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
static int32_t bpu_core_task_report_core(struct bpu_core *core, struct bpu_task *task)
{
	int32_t ret;

	if (osal_fifo_is_full(&core->done_task_fifo)) {
		osal_fifo_skip_n(&core->done_task_fifo, (uint32_t)sizeof(*task));
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = osal_fifo_in(&core->done_task_fifo, task, (uint32_t)sizeof(*task));
	if (ret < 1) {
		return -ENOMEM;
	}

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief report bpu task status
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task pointer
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
int32_t bpu_core_task_report(struct bpu_core *core, struct bpu_task *task)
{
	struct bpu_user *tmp_user;
	uint64_t flags;
	int32_t ret;
	osal_spinlock_t *core_spin_lock;
	osal_spinlock_t *user_spin_lock;

	if ((core == NULL) || (task == NULL)) {
		return -EINVAL;
	}

	core_spin_lock = &core->spin_lock;
	user_spin_lock = &core->host->user_spin_lock;

	task->info.run_c_mask = ((uint64_t)0x1 << (uint32_t)core->index);

	osal_spin_lock_irqsave(user_spin_lock, &flags);
	tmp_user = bpu_get_user(task, &core->user_list);
	if (tmp_user != NULL) {
		ret = bpu_core_task_report_user(core, task, tmp_user);
		if (ret != 0) {
			osal_spin_unlock_irqrestore(user_spin_lock, &flags);
			return ret;
		}
	}
	osal_spin_unlock_irqrestore(user_spin_lock, &flags);

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	ret = bpu_core_task_report_core(core, task);
	if (ret != 0) {
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		return ret;
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	return 0;
}
EXPORT_SYMBOL(bpu_core_task_report);

/**
 * @brief report bpu task state
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] hw_id: bpu task id
 * @param[in] state: bpu task state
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
static int32_t bpu_core_tasklet_with_hw_id(struct bpu_core *core,
					uint32_t hw_id, uint32_t state)
{
	int32_t ret;
	uint64_t tmp_id;
	struct bpu_task *run_task;
	struct bpu_task task;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	uint64_t flags;

	tmp_id = BPU_CORE_TASK_ID(core, hw_id);
	run_task = &core->run_task_buf[tmp_id];

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	if ((run_task->info.id == tmp_id) && (tmp_id != 0u)) {
		task = *run_task;
		task.info.status = (int32_t)state;
	} else {
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		bpu_prio_trig_out(core->prio_sched);
		return -1;
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	/* update the statistics element */
	bpu_core_update(core, &task);

	ret = bpu_core_task_report(core, &task);

	/* clear task in run_task_buf */
	osal_spin_lock_irqsave(core_spin_lock, &flags);
	if (run_task->info.id == tmp_id) {
		osal_list_del(&run_task->list);
		run_task->info.id = 0;
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		bpu_task_clear(run_task);
		osal_spin_lock_irqsave(core_spin_lock, &flags);
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	core->running_task_num--;
	if (core->running_task_num <= 0) {
		osal_complete(&core->no_task_comp);
	}

	bpu_prio_trig_out(core->prio_sched);
	if (ret < 0) {
		bpu_sched_seed_update();
		bpu_dev_err(core, "bpu buffer bind user and report error\n");
		return -1;
	}

	/* -1: break, 0: continue */
	return 0;
}

/**
 * @brief bpu core irq the latter part tasklet
 *
 * @param[in] data: data to bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void bpu_core_tasklet(unsigned long data)
{
	/* tasklet just to do statistics work */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	struct bpu_core *core = (struct bpu_core *)data;
	uint64_t done_hw_id;
	uint32_t hw_id, state;
	int32_t ret;

	if (core == NULL) {
		return;
	}

	do {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_fifo_out(&core->done_hw_ids, &done_hw_id, (uint32_t)sizeof(done_hw_id));
		if (ret == 0) {
			return;
		}

		hw_id = (uint32_t)(done_hw_id & ID_MASK);
		state = (uint32_t)(done_hw_id >> STATE_SHIFT);

		ret = bpu_core_tasklet_with_hw_id(core, hw_id, state);
		if (ret != 0) {
			return;
		}
	} while (osal_fifo_is_empty(&core->done_hw_ids));

	/* core ratio will be update by group check */
	bpu_sched_seed_update();
}

/**
 * @NO{S04E02C02I}
 * @brief push done task id to bpu core done recored
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] id: task id
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_push_done_id(struct bpu_core *core, uint64_t id)
{
	struct tasklet_struct *tasklet;

	if ((core == NULL) || (id == 0u)) {
		return;
	}

	tasklet = &core->tasklet;

	if (osal_fifo_is_full(&core->done_hw_ids)) {
		osal_fifo_skip_n(&core->done_hw_ids, (uint32_t)sizeof(id));
	}

	osal_fifo_in(&core->done_hw_ids, &id, (uint32_t)sizeof(id));

	tasklet_schedule(tasklet);
}


/**
 * @brief read task state by hw_io
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] hw_id: bpu task id
 * @param[out] err: task err state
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
static int32_t bpu_core_hw_io_read_task(struct bpu_core *core,
					uint32_t *hw_id, uint32_t *err)
{
	int32_t ret;

	osal_spin_lock(&core->hw_io_spin_lock);
	if (core->hw_io == NULL) {
		bpu_dev_err(core, "BPU HW IO has been unregister\n");
		ret = -1;
	} else {
		ret = core->hw_io->ops.read_task(&core->inst, hw_id, err);
	}
	osal_spin_unlock(&core->hw_io_spin_lock);

	return ret;
}

/**
 * @NO{S04E02C02I}
 * @brief the bpu core irq handler implemention
 *
 * @param[in] irq: irq number
 * @param[in] dev_id: bpu core struct pointer
 *
 * @return always 0
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_irq_handler_impl(int32_t irq, void *dev_id)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_id;
	uint32_t tmp_hw_id, err;
	uint64_t tmp_done_hw_id;
	int32_t ret;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	struct bpu_prio *prio_sched = core->prio_sched;
	osal_pr_debug("bpu_core_irq_handler_impl\n");
	if (osal_atomic_read(&core->host->open_counter) == 0) {
		return 0;
	}

	osal_spin_lock(core_spin_lock);
	ret = bpu_core_hw_io_read_task(core, &tmp_hw_id, &err);
	if (ret <= 0) {
		osal_spin_unlock(core_spin_lock);
		bpu_prio_trig_out(prio_sched);
		return 0;
	}
	osal_spin_unlock(core_spin_lock);
	osal_pr_debug("BPU Core[%d] irq %d come\n", core->index, tmp_hw_id);

	if (tmp_hw_id == BPU_CORE_TASK_ID_MAX(core)) {
		bpu_prio_trig_out(prio_sched);
		return 0;
	}

	tmp_done_hw_id = ((uint64_t)err << STATE_SHIFT) | (uint64_t)tmp_hw_id;
	bpu_core_push_done_id(core, tmp_done_hw_id);

	bpu_prio_trig_out(prio_sched);

	return 0;
}


/**
 * @brief setup bpu power
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: power level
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
static int32_t bpu_core_ioctl_set_power(struct bpu_core *core, int16_t level)
{
	int32_t ret = 0;
	int32_t core_index = core->index;
	osal_mutex_t *core_m_lock = &core->m_lock;

	if (level <= 0) {
		osal_mutex_lock(core_m_lock);

		ret = bpu_core_disable(core);
		osal_mutex_unlock(core_m_lock);
		if (ret != 0) {
			bpu_dev_err(core, "Disable BPU core%d failed\n", core_index);
			return ret;
		}
	} else {
		osal_mutex_lock(core_m_lock);

		ret = bpu_core_enable(core);
		osal_mutex_unlock(core_m_lock);
		if (ret != 0) {
			bpu_dev_err(core, "Enable BPU core%d failed\n", core_index);
			return ret;
		}
	}

	return ret;
}

/**
 * @brief setup bpu freq
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: power level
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
static int32_t bpu_core_ioctl_set_freq(struct bpu_core *core, int16_t level)
{
	int32_t ret = 0;
	osal_mutex_t *core_m_lock = &core->m_lock;

	osal_mutex_lock(core_m_lock);

	ret = bpu_core_set_freq_level(core, level);
	osal_mutex_unlock(core_m_lock);

	return ret;
}

/**
 * @brief setup bpu clock
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] clock: bpu clock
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
static int32_t bpu_core_ioctl_set_clk(struct bpu_core *core, uint64_t *clock)
{
	int32_t ret;
	osal_mutex_t *core_m_lock = &core->m_lock;

	osal_mutex_lock(core_m_lock);

	ret = bpu_core_ext_ctrl(core, SET_CLK, clock);
	osal_mutex_unlock(core_m_lock);

	return ret;
}

#define MAP_RDONLY_MASK		(0x1u)
/**
 * @brief bpu core iommu map
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] bc_iommu_map: bpu core iommu map struct pointer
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
static int32_t bpu_core_ioctl_iommu_map(struct bpu_core *core, struct bpu_iommu_map *bc_iommu_map)
{
	int32_t ret = 0;
	osal_mutex_t *core_m_lock = &core->m_lock;
	uint64_t iommu_raw_addr = bc_iommu_map->raw_addr;
	uint64_t iommu_size = bc_iommu_map->size;
	uint64_t *iommu_map_device_addr = &bc_iommu_map->map_addr.dev;
	uint64_t *iommu_map_host_addr = &bc_iommu_map->map_addr.host;
	uint32_t mode = bc_iommu_map->mode;
	struct device *dev = core->osdev.dev;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;

	osal_mutex_lock(core_m_lock);


	if (core->hw_enabled == 0u) {
		osal_mutex_unlock(core_m_lock);
		bpu_dev_err(core, "Try to mmap when bpu has been powered off\n");
		return -EFAULT;
	}

	if ((core->use_iommu > 0u)) {
		if (((mode & (uint32_t)MAP_RDONLY_MASK)) != 0u) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			iommu_prot = IOMMU_READ;
		}
		ret = ion_iommu_map_ion_phys(dev, iommu_raw_addr, iommu_size, (dma_addr_t *)iommu_map_device_addr, iommu_prot);
		if(ret < 0) {
			osal_mutex_unlock(core_m_lock);
			bpu_dev_err(core, "BPU core map iommu failed %d [0x%llx, 0x%llx]\n", ret, iommu_raw_addr, iommu_size);
			return ret;
		}
		ret = bpu_core_hp_iommu_map(core, iommu_raw_addr, iommu_size, (dma_addr_t *)iommu_map_host_addr, iommu_prot);
		if(ret < 0) {
			osal_mutex_unlock(core_m_lock);
			return ret;
		}
	} else {
		if (core->inst.is_sim > 0u) {
			*iommu_map_device_addr = iommu_raw_addr - 0x80000000;
			*iommu_map_host_addr = iommu_raw_addr - 0x80000000;
		} else {
			*iommu_map_device_addr = iommu_raw_addr;
			*iommu_map_host_addr = iommu_raw_addr;
		}
	}
	osal_mutex_unlock(core_m_lock);

	return ret;
}

/**
 * @brief bpu core iommu unmap
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] bc_iommu_map: bpu core iommu map struct pointer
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
static int32_t bpu_core_ioctl_iommu_unmap(struct bpu_core *core, struct bpu_iommu_map *bc_iommu_map)
{
	int32_t ret = 0;
	osal_mutex_t *core_m_lock = &core->m_lock;

	size_t iommu_size = (size_t)bc_iommu_map->size;
	uint64_t iommu_map_device_addr = bc_iommu_map->map_addr.dev;
	uint64_t iommu_map_host_addr = bc_iommu_map->map_addr.host;

	osal_mutex_lock(core_m_lock);
	if (bpu_ion_iommu_attached(core) && (core->use_iommu > 0u) && (core->hw_enabled > 0u)) {
		bpu_core_hp_iommu_unmap(core, iommu_map_host_addr, iommu_size);
		bpu_ion_iommu_unmap_ion_phys(core, (dma_addr_t)iommu_map_device_addr, iommu_size);
	}
	osal_mutex_unlock(core_m_lock);

	return ret;
}

/**
 * @brief cancel bpu task
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task pointer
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
static int32_t bpu_core_cancel_task(struct bpu_core *core, struct bpu_task *task)
{
	uint64_t flags;
	int32_t ret;
	uint64_t id = task->info.id;
	struct bpu_task *run_task;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;
	struct bpu_hw_io_t *core_hw_io = core->hw_io;

	if (id > BPU_MAX_ID_NUM) {
		return -1;
	}

	ret = bpu_prio_task_cancel(core->prio_sched, task);
	if (ret > 0) {
		return ret;
	}

	ret = 0;

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	run_task = &core->run_task_buf[id];
	if (run_task->info.id == id) {
		osal_spin_lock(hw_io_spin_lock);
		if (core_hw_io != NULL) {
			if (core_hw_io->ops.cancel_task != NULL) {
				osal_spin_unlock(hw_io_spin_lock);
				osal_spin_unlock_irqrestore(core_spin_lock, &flags);
				core_hw_io->ops.cancel_task(&core->inst, run_task);
				osal_spin_lock_irqsave(core_spin_lock, &flags);
				osal_spin_lock(hw_io_spin_lock);
			}
		}
		osal_spin_unlock(hw_io_spin_lock);
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	return ret;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops ioctl implementation
 *
 * @param[in] buser: bpu user to serve
 * @param[in] cmd: ioctl command
 * @param[in] arg: parameter to pass data
 *
 * @return the VFS ioctl callback return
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t bpu_core_ioctl_impl(struct bpu_user *buser, uint32_t cmd, uint64_t arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;
	osal_mutex_t *core_m_lock = &core->m_lock;
	struct bpu_iommu_map tmp_iommu_map;
	struct bpu_iommu_map_legacy tmp_iommu_map_legacy;
	struct bpu_task_run_time tmp_task_run_time;
	struct bpu_task tmp_task;
	int32_t core_index = core->index;
	uint32_t ratio;
	uint16_t cap;
	int16_t level;
	uint32_t limit;
	uint64_t tmp_clock, tmp_type, tmp_est_time;
	uint16_t type;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_RATIO:
		ratio = bpu_core_ratio(core);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &ratio, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_CAP:
		/* get the lowest prio fifo size to user */
		osal_mutex_lock(core_m_lock);
		if (bpu_core_is_online(core) || (core->hotplug > 0u)) {
			cap = (uint16_t)bpu_core_avl_cap(core);
		} else {
			cap = 0;
		}
		osal_mutex_unlock(core_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &cap, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_SET_POWER:
		level = 0;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app(&level, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data from userspace failed\n");
			return -EFAULT;
		}

		ret = bpu_core_ioctl_set_power(core, level);
		if (ret != 0) {
			bpu_dev_err(core, "BPU set power failed\n");
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_SET_FREQ_LEVEL:
		level = 0;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app(&level, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data from userspace failed\n");
			return -EFAULT;
		}

		ret = bpu_core_ioctl_set_freq(core, level);
		if (ret != 0) {
			bpu_dev_err(core, "Set BPU core%d freq level(%d)failed\n",
					core_index, level);
			return ret;
		}

		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_FREQ_LEVEL:
		level = bpu_core_ioctl_get_freq_level(core);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &level, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_FREQ_LEVEL_NUM:
		if ((level = bpu_core_dvfs_get_level_num(core)) < 0)
			level = 1;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &level, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_SET_CLK:
		tmp_clock = 0;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_clock, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data from userspace failed\n");
			return -EFAULT;
		}
		ret = bpu_core_ioctl_set_clk(core, &tmp_clock);
		if (ret != 0) {
			bpu_dev_err(core, "Set BPU core%d clock(%lld)failed\n", core_index, tmp_clock);
			return ret;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_GET_CLK:
		ret = bpu_core_ext_ctrl(core, GET_CLK, &tmp_clock);
		if (ret != 0) {
			bpu_dev_err(core, "Get BPU core%d clock failed\n", core_index);
			return ret;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_clock, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_RESET:
		osal_mutex_lock(core_m_lock);
		if (ret < 0) {
			return ret;
		}
		ret = bpu_core_reset(core);
		osal_mutex_unlock(core_m_lock);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_SET_LIMIT:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&limit, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		ret = bpu_core_set_limit(core, (int32_t)limit);
		if (ret != 0) {
			bpu_dev_err(core, "BPU core set prio limit failed\n");
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_IOMMU_MAP:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_iommu_map, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "%s: copy data failed from userspace(iommu map)\n", __func__);
			return -EFAULT;
		}

		ret = bpu_core_ioctl_iommu_map(core, &tmp_iommu_map);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_iommu_map, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed(iommu map)\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_IOMMU_MAP_LEGACY:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app((void *)&tmp_iommu_map_legacy, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "%s: copy data failed from userspace(iommu map)\n", __func__);
			return -EFAULT;
		}

		tmp_iommu_map.raw_addr = tmp_iommu_map_legacy.raw_addr;
		tmp_iommu_map.map_addr = tmp_iommu_map_legacy.map_addr;
		tmp_iommu_map.size = tmp_iommu_map_legacy.size;
		tmp_iommu_map.mode = 0;

		ret = bpu_core_ioctl_iommu_map(core, &tmp_iommu_map);

		tmp_iommu_map_legacy.raw_addr = tmp_iommu_map.raw_addr;
		tmp_iommu_map_legacy.map_addr = tmp_iommu_map.map_addr;
		tmp_iommu_map_legacy.size = tmp_iommu_map.size;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_iommu_map_legacy, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed(iommu map)\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_IOMMU_UNMAP:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app((void *)&tmp_iommu_map, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "%s: copy data failed from userspace(iommu unmap)\n", __func__);
			return -EFAULT;
		}
		ret = bpu_core_ioctl_iommu_unmap(core, &tmp_iommu_map);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_IOMMU_UNMAP_LEGACY:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app((void *)&tmp_iommu_map_legacy, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "%s: copy data failed from userspace(iommu unmap)\n", __func__);
			return -EFAULT;
		}
		tmp_iommu_map.raw_addr = tmp_iommu_map_legacy.raw_addr;
		tmp_iommu_map.map_addr = tmp_iommu_map_legacy.map_addr;
		tmp_iommu_map.size = tmp_iommu_map_legacy.size;
		tmp_iommu_map.mode = 0;

		ret = bpu_core_ioctl_iommu_unmap(core, &tmp_iommu_map);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_CORE_TYPE:
		ret = bpu_core_ext_ctrl(core, CORE_TYPE, &tmp_type);
		if (ret != 0) {
			bpu_dev_err(core, "Get BPU core%d type failed\n", core_index);
			return ret;
		}
		type = (uint16_t) (tmp_type & BYTE_MASK);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &type, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_TASK_RUN_TIME:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_task_run_time, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}

		//coverity[misra_c_2012_rule_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
		ret = bpu_check_task_run_time(core, &tmp_task_run_time);
		if (ret < 0) {
			tmp_task_run_time.run_time = 0;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_task_run_time, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_EST_TIME:
		/* user use ext_time to set prio level */
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_est_time, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}

		osal_mutex_lock(core_m_lock);
		tmp_est_time = bpu_core_bufferd_time(core, (uint32_t)tmp_est_time);
		osal_mutex_unlock(core_m_lock);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &tmp_est_time, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_TASK_CANCEL:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_task.info, (void __user *)arg, (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(core_m_lock);
		ret = bpu_core_cancel_task(core, &tmp_task);
		if (ret < 0) {
			bpu_dev_err(core, "%s: BPU Cancel task(%lld) failed\n", __func__, tmp_task.info.id);
		}
		osal_mutex_unlock(core_m_lock);
		break;
	default:
		bpu_dev_err(core, "%s: BPU invalid ioctl argument\n", __func__);
		ret = -EINVAL;
		break;
	}

	return ret;
}


/**
 * @brief alloc bpu hw_io task buffer
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task_range_size: task buffer size
 * @param[in] prio_num: core priority numbers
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
static int32_t bpu_core_hw_io_task_base_alloc(struct bpu_core *core,
					uint32_t task_range_size, int32_t prio_num)
{
	int32_t i, ret;

	if (task_range_size > 0u) {
		core->inst.task_range_size = task_range_size;
		for (i = 0; i < prio_num; i++) {
			ret = bpu_memory_allocate((size_t)task_range_size + BPU_PAGE_SIZE, &core->inst.task_phy_base[i],
					&core->inst.task_base[i], &core->inst.task_base_handle[i]);
			if (ret != 0) {
				bpu_dev_err(core, "bpu core alloc task mem failed\n");
				return ret;
			}
		}
	}

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief Allocate bpu hw io software resource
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
int32_t bpu_core_hw_io_resource_alloc(struct bpu_core *core)
{
	uint32_t task_range_size = 0;
	uint64_t flags;
	int32_t prio_num = 0;
	void *tmp_data = NULL;

	if (core == NULL) {
		return -ENODEV;
	}

	if (core->inst.task_range_size != 0u) {
		return 0;
	}

	tmp_data = osal_kmalloc(sizeof(osal_sem_t), OSAL_KMALLOC_KERNEL);
	if (tmp_data == NULL) {
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	osal_sema_init((osal_sem_t *)tmp_data, 0);

	prio_num = BPU_CORE_PRIO_NUM(core);

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		task_range_size = core->hw_io->task_size * core->hw_io->task_capacity;
		if (core->hw_io->arch == ARCH_BAYES && (core->inst.reserved[3] == 0u)) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
			core->inst.reserved[3] = (uint64_t)tmp_data;
		} else {
			osal_kfree(tmp_data);
		}
	} else {
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);
		osal_kfree(tmp_data);
		bpu_dev_err(core, "No BPU HW IO for Core to use!\n");
		return -ENODEV;
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	if (bpu_core_hw_io_task_base_alloc(core, task_range_size, prio_num) != 0) {
		bpu_core_hw_io_resource_free(core);
		return -ENOMEM;
	}

	core->inst.log_mem = &core->log_mem;
	core->inst.trace_mem = &core->trace_mem;

	return 0;
}
EXPORT_SYMBOL(bpu_core_hw_io_resource_alloc);

/**
 * @NO{S04E02C02I}
 * @brief Free bpu hw io software resource
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_hw_io_resource_free(struct bpu_core *core)
{
	uint64_t flags;
	int32_t i;
	bpu_core_hw_inst_t *inst;
	void *task_base;
	void *res;
	osal_spinlock_t *hw_io_spin_lock;

	if (core == NULL) {
		return;
	}
	inst = &core->inst;
	hw_io_spin_lock = &core->hw_io_spin_lock;

	if (inst->task_range_size == 0u) {
		return;
	}

	for (i = 0; i < BPU_CORE_PRIO_NUM(core); i++) {
		task_base = inst->task_base[i];
		if (task_base != NULL) {
			(void)bpu_memory_free((size_t)inst->task_range_size + BPU_PAGE_SIZE,
					inst->task_phy_base[i], task_base, inst->task_base_handle[i]);
			inst->task_base[i] = NULL;
		}
	}

	osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	res = (void *)inst->reserved[3];
	if (res != NULL) {
		osal_kfree(res);
		inst->reserved[3] = 0;
	}

	osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
	inst->task_range_size = 0;
}
EXPORT_SYMBOL(bpu_core_hw_io_resource_free);

/**
 * @brief open bpu core and alloc some resources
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
static int32_t bpu_core_first_open(struct bpu_core *core)
{
	int32_t ret;
	int32_t prio_num;
	uint32_t i;

	if (bpu_core_alloc_fifos(core) != 0) {
		bpu_dev_err(core, "No BPU HW IO for Core to use!\n");
		return -ENODEV;
	}

	ret = bpu_core_hw_io_resource_alloc(core);
	if (ret < 0) {
		return ret;
	}

	core->prio_sched = bpu_prio_init(core, CONFIG_BPU_PRIO_NUM);
	if (core->prio_sched == NULL) {
		bpu_dev_err(core, "Init bpu core prio sched failed\n");
		return -EINVAL;
	}

	ret = bpu_core_enable(core);
	if (ret != 0) {
		bpu_dev_err(core, "Can't bpu core hw enable failed\n");
		return ret;
	}

	prio_num = BPU_CORE_PRIO_NUM(core);
	for (i = 0; i < (uint32_t)prio_num; i++) {
		osal_atomic_set(&core->hw_id_counter[i], 1);
		core->buffered_time[i] = 0;
		bpu_core_bufferd_time_notify(core, i, 0);
	}

	osal_fifo_reset(&core->done_hw_ids);
	core->inst.task_buf_limit = 0;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	tasklet_init(&core->tasklet, bpu_core_tasklet, (uint64_t)core);

	return 0;
}

/**
 * @brief check to open bpu core and init resources
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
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
int32_t bpu_core_check_to_open(struct bpu_core *core)
{
	int32_t ret = 0;

	if (osal_atomic_read(&core->open_counter) == 0) {
		ret = bpu_core_first_open(core);
	} else {
		if (core->hw_enabled == 0u) {
			ret = bpu_core_enable(core);
			if (ret != 0) {
				bpu_dev_err(core, "Can't bpu core hw enable failed\n");
				return ret;
			}
		}
	}

	return ret;
}

/**
 * @brief close bpu core and release resoures
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_make_sure_close(struct bpu_core *core)
{
	int32_t ret, i;
	int32_t prio_num;

	/* release the real bpu core */
	bpu_prio_exit(core->prio_sched);
	core->prio_sched = NULL;

	prio_num = BPU_CORE_PRIO_NUM(core);
	for (i = 0; i < prio_num; i++) {
		core->inst.task_map_base[i] = 0;
	}
	ret = bpu_core_disable(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core disable failed\n");
	}
	tasklet_kill(&core->tasklet);
#if CONFIG_SMMU_READY
	if (core->osdev.dev->iommu != NULL) {
		ret = ion_iommu_reset_mapping(core->osdev.dev);
		if (ret != 0) {
			bpu_dev_err(core, "BPU core(%d) iommu reset failed\n", core->index);
		}
	}
#endif
	bpu_core_hw_io_resource_free(core);

	core->p_run_time = 0;
	core->ratio = 0;
	core->running_task_num = 0;
	bpu_core_reset_run_task_fifo(core);
}


/**
 * @brief create an user instance for the bpu core
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval =NULL: create user failure
 * @retval !=NULL: the user struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct bpu_user *bpu_core_create_user(struct bpu_core *core)
{
	struct bpu_user *buser;
	uint64_t flags;
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buser = (struct bpu_user *)osal_kzalloc(sizeof(struct bpu_user), OSAL_KMALLOC_KERNEL);
	if (buser == NULL) {
		bpu_dev_err(core, "Can't bpu user mem\n");
		return NULL;
	}

	buser->id = (uint64_t)(osal_get_pid()
				| ((uint64_t)osal_get_random_u32() << USER_RANDOM_SHIFT));

	/* init fifo which report to userspace */
	ret = osal_fifo_alloc(&buser->done_task_fifo,
			(uint32_t)(BPU_CORE_RECORE_NUM * sizeof(struct user_bpu_task)), OSAL_KMALLOC_KERNEL);
	if (ret != 0) {
		osal_kfree((void *)buser);
		bpu_dev_err(core, "Can't bpu user fifo buffer\n");
		return NULL;
	}

#if __linux__
	osal_waitqueue_init(&buser->poll_wait);
#elif __QNX__
	os_poll_wait_init((os_poll_wait_t *)&buser->notify);
#endif
	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	osal_spin_lock(&core->host->user_spin_lock);
	osal_list_add((osal_list_head_t *)buser, &core->user_list);
	osal_spin_unlock(&core->host->user_spin_lock);
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);
	buser->host = (void *)core;
	osal_list_head_init(&buser->mem_maps);
	osal_list_head_init(&buser->free_maps);
	osal_spin_init(&buser->spin_lock);
	osal_mutex_init(&buser->m_lock);
	osal_complete_init(&buser->no_task_comp);

	return buser;
}

/**
 * @brief discard user instance
 *
 * @param[in] user: the user pointer which will discard
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_discard_user(struct bpu_user *buser)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	osal_spin_lock(&((struct bpu_core *)buser->host)->host->user_spin_lock);
	osal_list_del((osal_list_head_t *)buser);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
	osal_spin_unlock(&((struct bpu_core *)buser->host)->host->user_spin_lock);
	osal_fifo_free(&buser->done_task_fifo);
	osal_kfree((void *)buser);
}

/**
 * @brief cancel bpu tasks created by buser
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] buser: bpu user pointer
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
static int32_t bpu_core_cancel_user_tasks(struct bpu_core *core, struct bpu_user *buser)
{
	uint64_t flags;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;
	bpu_hw_io_t *core_hw_io;
	bpu_hw_ops_t *core_hw_io_ops;
	struct bpu_task cancel_task;
	struct bpu_task *task;
	int32_t i;

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	core_hw_io = core->hw_io;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < BPU_MAX_ID_NUM; i++) {
		task = &core->run_task_buf[i];
		if ((task->info.id != 0u) && (task->user_id == buser->id)) {
			osal_spin_lock(hw_io_spin_lock);
			cancel_task = *task;
			osal_list_del(&task->list);
			task->info.id = 0;
			if (core_hw_io != NULL) {
				core_hw_io_ops = &core_hw_io->ops;
				if (core_hw_io_ops->cancel_task != NULL) {
					osal_spin_unlock(hw_io_spin_lock);
					osal_spin_unlock_irqrestore(core_spin_lock, &flags);
					core_hw_io_ops->cancel_task(&core->inst, &cancel_task);
					osal_udelay(500);
					bpu_task_clear(task);
					osal_spin_lock_irqsave(core_spin_lock, &flags);
					osal_spin_lock(hw_io_spin_lock);
				}
			}
			osal_spin_unlock(hw_io_spin_lock);
			buser->running_task_num--;
			task->user_id = 0;
		}
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	return 0;
}

/**
 * @brief Wait the tasks which from user to process done
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] user: the bpu user pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_wait_user_tasks(struct bpu_core *core,
		struct bpu_user *buser)
{
#ifndef SOC_J6
	int32_t core_work_state = 1;
#endif
	int32_t ret;
	bpu_hw_io_t *core_hw_io = core->hw_io;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;

	buser->is_alive = 0;
	/* wait user running task done */
	while((buser->running_task_num > 0) && (core->hw_enabled > 0u)) {
#ifdef SOC_J6
		ret = bpu_core_cancel_user_tasks(core, buser);
		if (ret != 0) {
			return;
		}

		osal_spin_lock(hw_io_spin_lock);
		if (core_hw_io != NULL) {
			if (core_hw_io->ops.cmd != NULL) {
				core_hw_io->ops.cmd(&core->inst, CANCEL_USER_TASK, buser->id);
			}
		}
		osal_spin_unlock(hw_io_spin_lock);
		osal_msleep(500);
		buser->running_task_num = 0;
#else
		if (core_hw_io->ops.cmd != NULL) {
			(void)core_hw_io->ops.cmd(&core->inst, (uint32_t)UPDATE_STATE, 0);
			core_work_state = core_hw_io->ops.cmd(&core->inst, (uint32_t)WORK_STATE, 0);
		}

		/* timeout to prevent bpu hung make system hung*/
		if((osal_complete_wait_interruptible_timeout(&user->no_task_comp, HZ) == 0)
				&& (core_work_state > 0)) {
			if (core_hw_io->ops.cmd != NULL) {
				(void)core_hw_io->ops.cmd(&core->inst, (uint32_t)UPDATE_STATE, 0);
				ret = core_hw_io->ops.cmd(&core->inst, (uint32_t)WORK_STATE, 0);
				if (ret == core_work_state) {
					/* if states between wait are same, break to not wait*/
					break;
				}
			}
			user->running_task_num--;
		} else {
			break;
		}
#endif
	}
}

/**
 * @brief release bpu fw memory
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_release_fw_mem(struct bpu_core *core)
{
	if (osal_atomic_read(&core->open_counter) == 0) {
		bpu_core_make_sure_close(core);
		core->inst.fw_mem.addr = NULL;
		core->inst.fw_mem.phy_addr = 0;
		core->inst.fw_mem.size= 0;
	}
}

/**
 * @NO{S04E02C02I}
 * @brief call delay trig, make sure bpu core not close
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] ms: delay ms
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_delay_trig(struct bpu_core *core, uint32_t ms)
{
	if (core == NULL) {
		return;
	}

	if (core->prio_sched == NULL) {
		return;
	}

	bpu_prio_delay_trig_out(core->prio_sched, ms);
}
EXPORT_SYMBOL(bpu_core_delay_trig);

/**
 * @brief unmap iommu memory
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] mem: bpu core memory struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_ion_iommu_mem_unmap(struct bpu_core *core, struct bpu_core_mem *mem)
{
	size_t mem_size = mem->size;

	if ((mem->device_iova_addr != 0u) && (mem_size != 0u) && (mem->device_map_cnt <= 1)) {
		if (core->inst.is_sim == 0U) {
			bpu_ion_iommu_unmap_ion_phys(core, (dma_addr_t)mem->device_iova_addr, mem_size);
		}
		mem->device_iova_addr = 0;
		mem->device_map_cnt = 0;
	} else {
		mem->device_map_cnt--;
	}
}

/**
 * @NO{S04E02C02I}
 * @brief free bpu core memory
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] mem: bpu core memory struct pointer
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
int32_t bpu_core_mem_free(struct bpu_core *core, struct bpu_core_mem *mem)
{
	if ((mem == NULL) || (core == NULL)) {
		return -EINVAL;
	}

	mem->use_cnt--;

	if (core->hw_enabled > 0u) {
		if ((mem->os_iova_addr != 0u) && (mem->size != 0u) && (mem->os_map_cnt <= 1)) {
			bpu_core_hp_iommu_unmap(core, mem->os_iova_addr, (size_t)mem->size);
			mem->os_iova_addr = 0;
			mem->os_map_cnt = 0;
		} else {
			mem->os_map_cnt--;
		}
	}

	if (bpu_ion_iommu_attached(core) && (core->use_iommu > 0u) && (core->hw_enabled > 0u)) {
		bpu_core_ion_iommu_mem_unmap(core, mem);
	}

	if ((mem->addr != NULL) && (mem->use_cnt <= 1)) {
		(void)bpu_memory_free(mem->size, mem->phy_addr, mem->addr, mem->reserved);
		(void)memset(mem, 0, sizeof(struct bpu_core_mem));
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_mem_free);


/**
 * @brief map ion iommu memory for device
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] mem: bpu core memory struct pointer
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
static int32_t bpu_core_ion_iommu_map_device(struct bpu_core *core,
							struct bpu_core_mem *mem)
{
	int32_t ret;
	uint64_t phy_addr = mem->phy_addr;
	size_t size = mem->size;

	if ((mem->device_iova_addr == 0u) && (size != 0u)) {
		if (core->inst.is_sim > 0u) {
			mem->device_iova_addr = phy_addr - 0x80000000;
		} else {
			if (bpu_ion_iommu_attached(core) && (core->use_iommu > 0u)) {
				ret = bpu_ion_iommu_map_ion_phys(core, phy_addr, size, (dma_addr_t *)&mem->device_iova_addr);
				if(ret < 0) {
					bpu_core_mem_free(core, mem);
					bpu_dev_err(core, "BPU core map iommu failed %d [0x%llx, 0x%lx]\n",
							ret, phy_addr, size);
					return ret;
				}
			} else {
				mem->device_iova_addr = phy_addr;
			}
		}
		mem->device_map_cnt++;
	} else {
		mem->device_map_cnt++;
	}

	return 0;
}

/**
 * @brief map ion iommu memory for os
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] mem: bpu core memory struct pointer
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
static int32_t bpu_core_ion_iommu_map_os(struct bpu_core *core,
							struct bpu_core_mem *mem)
{
	int32_t ret;
	uint64_t phy_addr = mem->phy_addr;
	size_t size = mem->size;

	if ((mem->os_iova_addr == 0u) && (size != 0u)) {
		mem->os_iova_addr = phy_addr;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ret = bpu_core_hp_iommu_map(core, phy_addr,
				size, &mem->os_iova_addr, IOMMU_READ | IOMMU_WRITE);
		if(ret < 0) {
			bpu_core_mem_free(core, mem);
			bpu_dev_err(core, "BPU core map iommu failed %d [0x%llx, 0x%lx]\n",
					ret, phy_addr, size);
			return ret;
		}
		mem->os_map_cnt++;
	} else {
		mem->os_map_cnt++;
	}

	return 0;
}

/**
 * @brief alloc memory for bpu
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] size: memory size
 * @param[in] mem: bpu core memory struct pointer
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
static int32_t alloc_bpu_memory(struct bpu_core *core, size_t size, struct bpu_core_mem *mem)
{
	int32_t ret;

	(void)memset(mem, 0, sizeof(struct bpu_core_mem));
	ret = bpu_memory_allocate(size, &mem->phy_addr, &mem->addr, &mem->reserved);
	if (ret < 0) {
		bpu_dev_err(core, "BPU core alloc memory failed[0x%llx]\n", size);
		return ret;
	}
	memset(mem->addr, 0, size);
	mem->size = size;
	mem->use_cnt++;

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief alloc and map memory for bpu
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] size: memory size
 * @param[in] mem: bpu core memory struct pointer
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
int32_t bpu_core_mem_alloc(struct bpu_core *core, size_t size, struct bpu_core_mem *mem)
{
	int32_t ret;

	if ((mem == NULL) || (core == NULL) || (size == 0u)) {
		return -EINVAL;
	}

	if (mem->addr == NULL) {
		ret = alloc_bpu_memory(core, size, mem);
		if (ret < 0) {
			return ret;
		}
	}
	mem->use_cnt++;

	if (core->hw_enabled > 0u) {
		ret = bpu_core_ion_iommu_map_device(core, mem);
		if (ret != 0) {
			return ret;
		}
		ret = bpu_core_ion_iommu_map_os(core, mem);
		if (ret != 0) {
			return ret;
		}
	}

	osal_pr_info("bpu core mem alloc mem addr addr = 0x%pK, 0x%llx, 0x%llx, 0x%lx\n",
			 mem->addr, mem->phy_addr, mem->device_iova_addr, mem->size);

	return 0;
}
EXPORT_SYMBOL(bpu_core_mem_alloc);

/**
 * @brief init run task list for bpu core
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] prio_num: bpu priority numbers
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
static int32_t bpu_core_run_task_list(struct bpu_core *core, int32_t prio_num)
{
	int32_t i;

	for (i = 0; i < prio_num; i++) {
		osal_list_head_init(&core->run_task_list[i]);
	}

	return 0;
}

/**
 * @brief alloc bpu done task fifo
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] prio_num: bpu priority numbers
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
static int32_t bpu_core_done_task_fifo_alloc(struct bpu_core *core, int32_t prio_num)
{
	int32_t ret;

	/* done task fifo mainly for debug */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = osal_fifo_alloc(&core->done_task_fifo,
			(uint32_t)BPU_CORE_RECORE_NUM * sizeof(struct bpu_task), OSAL_KMALLOC_KERNEL);
	if (ret != 0) {
		bpu_dev_err(core, "Can't bpu core done fifo buffer\n");
		return ret;
	}

	return 0;
}

/**
 * @brief alloc fifos for bpu core
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_alloc_fifos(struct bpu_core *core)
{
	uint32_t task_cap;
	uint64_t flags;
	int32_t prio_num, ret;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;

	if (core->fifo_created > 0u) {
		return 0;
	}

	prio_num = BPU_CORE_PRIO_NUM(core);
	task_cap = 0;
	osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		task_cap = core->hw_io->task_capacity;
	} else {
		osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
		return -ENODEV;
	}
	osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);

	if ((prio_num == 0) || (task_cap == 0u)) {
		return -ENODEV;
	}

	ret = bpu_core_run_task_list(core, prio_num);
	if (ret != 0) {
		return -ENODEV;
	}

	ret = bpu_core_done_task_fifo_alloc(core, prio_num);
	if (ret != 0) {
		return -ENODEV;
	}

	core->fifo_created = 1;

	return 0;
}

/**
 * @brief release the fifo with the specified priority
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] i: priority number
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void free_run_task_fifos(struct bpu_core *core, int32_t i)
{
	struct bpu_task *tmp_task, *tmp_task_next;
	osal_spinlock_t *core_spin_lock;
	uint64_t flags;

	core_spin_lock = &core->spin_lock;
	osal_spin_lock_irqsave(core_spin_lock, &flags);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(tmp_task, tmp_task_next, &core->run_task_list[i], list) {
		osal_list_del((osal_list_head_t *)tmp_task);
		bpu_task_clear(tmp_task);
		tmp_task->info.id = 0;
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);
}

/**
 * @brief free bpu core fifos
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_free_fifos(struct bpu_core *core)
{
	int32_t i, prio_num;
	unsigned long flags;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;

	if (core == NULL) {
		return;
	}

	if (core->fifo_created == 0u) {
		return;
	}

	osal_fifo_free(&core->done_task_fifo);

	osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
	if (core->hw_io == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		prio_num = core->fifo_created;
		osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
	} else {
		osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
		prio_num = BPU_CORE_PRIO_NUM(core);
	}

	for (i = 0; i < prio_num; i++) {
		free_run_task_fifos(core, i);
	}

	core->fifo_created = 0;
}

/**
 * @brief init locks in bpu core struct
 *
 * @param[in] core: bpu core struct pointer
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
static void bpu_core_lock_init(struct bpu_core *core)
{
	osal_mutex_init(&core->m_lock);
	osal_spin_init(&core->spin_lock);
	osal_spin_init(&core->hw_io_spin_lock);
}

/**
 * @brief init datas in bpu core struct
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_data_init(struct bpu_core *core)
{
	bpu_core_lock_init(core);
	osal_list_head_init(&core->user_list);
	osal_atomic_set(&core->open_counter, 0);
	osal_atomic_set(&core->pend_flag, 0);
	core->running_task_num = 0;
	osal_complete_init(&core->no_task_comp);
}

/**
 * @brief alloc bpu core struct and init
 *
 * @return bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct bpu_core *bpu_core_dev_alloc(void)
{
	struct bpu_core *core;
	struct bpu_task *run_task_buf;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	core = (struct bpu_core *)osal_kzalloc(sizeof(struct bpu_core), OSAL_KMALLOC_KERNEL);
	if (core == NULL) {
		bpu_pr_err("Can't alloc bpu core mem\n");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	run_task_buf = (struct bpu_task *)osal_malloc(BPU_MAX_ID_NUM * sizeof(struct bpu_task));
	if (run_task_buf == NULL) {
		osal_kfree(core);
		bpu_pr_err("Can't alloc bpu core run task buf mem\n");
		return NULL;
	}
	memset(run_task_buf, 0, BPU_MAX_ID_NUM * sizeof(struct bpu_task));
	core->run_task_buf = run_task_buf;

	bpu_core_data_init(core);

	osal_fifo_init(&core->done_hw_ids, (void *)core->done_hw_ids_data,
			(uint32_t)sizeof(core->done_hw_ids_data));

	return core;
}


/**
 * @brief bpu core hw instance struct data init
 *
 * @param[in] core: bpu core struct pointer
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
void bpu_core_hw_inst_data_init(struct bpu_core *core)
{
	bpu_core_hw_inst_t *inst = &core->inst;
	struct bpu *host = core->host;
	struct bpu_core_mem *id_info_mem = &host->id_info_mem;

	inst->hw_io_ver = BPU_HW_IO_VERSION;
	inst->host = core;
	inst->index = core->index;
	inst->vm_thres = 100;
	inst->task_buf_limit = 0; /* 0 is not limit, just by the max fifo length */
	inst->id_info_mem = id_info_mem;
}
