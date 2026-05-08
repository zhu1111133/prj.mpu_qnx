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
#ifdef __linux__
#include <linux/slab.h>
#include <linux/poll.h>
#include <linux/irq.h>
#include <linux/io.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/module.h>
#include <linux/pm_runtime.h>
#include <linux/interrupt.h>
#include <linux/device.h>
#include <linux/of_address.h>
#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/regulator/consumer.h>
#include <linux/dma-map-ops.h>
#include <linux/random.h>
#include <linux/reset.h>
#include <linux/platform_device.h>
#include <linux/delay.h>
#ifdef CONFIG_HOBOT_J5
#include <linux/hobot_diag.h>
#endif
#else
#include <devctl.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "hw_io/bpu_hw_io_j6/bpu_hw_io.h"
#include <of_fdt.h>
#include <sys/neutrino.h>
#include "reset.h"
#include "clk.h"
#include "osal_log_ctx.h"
#endif
#include "bpu.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"
#include "bpu_core.h"
#include "bpu_core_hp.h"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#include "hb_powman.h"
#endif

/* Use for diagnose report payload code */
#define DIAG_ID	207

#define NAME_LEN		(10)
#define ID_LOOP_GAP		(10)
#define ID_MASK			(0xFFFFFFFFu)
#define STATE_SHIFT		(32u)
#define BYTE_MASK		(0xFFFFu)

#define MAX_RECORD_MEM_NUM	(2048)

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t bpu_core_bufcnt_can_alloc[BUFCNT_NUM] = {
	0, 0, 0, 0, 0, 0, 0, 1,
	1, 1, 1, 0, 0, 0, 0, 0,
};

static int32_t bpu_core_alloc_fifos(struct bpu_core *core);
static int32_t bpu_core_cancel_task(struct bpu_core *core, struct bpu_task *task);
static int32_t bpu_core_trigger_task_debug(struct bpu_core *core, struct bpu_task *task);

#ifdef __QNX__
//coverity[misra_c_2012_rule_8_8_violation:SUPPRESS] ## violation reason SYSSW_V_8.8_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
int32_t bpu_core_alloc_fifos(struct bpu_core *core);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void os_enable_irq(uint32_t irq, void *handle)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)handle;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	InterruptUnmask(irq, core->irq);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void os_disable_irq(uint32_t irq, void *handle)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)handle;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	InterruptMask(irq, core->irq);
}

static void *bpu_device_io_thread(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)data;
	dispatch_context_t *ctp;

	ctp = dispatch_context_alloc(core->osdev.dpp);

	/* start the resource manager message loop */
	while(1) {
		if(dispatch_block(ctp) == NULL) {
			bpu_pr_err("%s block error\n", __func__);
			break;
		}

		dispatch_handler(ctp);
	}

	return NULL;

}
/**
 * @brief check if the bpu_core has attached the iommu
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
bool bpu_ion_iommu_attached(struct bpu_core *core)
{
#if CONFIG_SMMU_READY
	return (core->dev->iommu != NULL);
#else
	return 0;
#endif
}

/**
 * @brief iommu map API used for OS independent code
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] phy_addr: physical address to map
 * @param[in] size: size of memory region to map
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_ion_iommu_map_ion_phys(struct bpu_core *core, uint64_t phy_addr,
		size_t size, dma_addr_t *hb_iova)
{
#if CONFIG_SMMU_READY
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	return ion_iommu_map_ion_phys(core->dev, phy_addr,
							size, hb_iova, IOMMU_READ | IOMMU_WRITE);
#else
	return 0;
#endif
}

/**
 * @brief iommu unmap API used for OS independent code
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] phy_addr: physical address to map
 * @param[in] size: size of memory region to map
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_ion_iommu_unmap_ion_phys(struct bpu_core *core, dma_addr_t hb_iova, size_t size)
{
#if CONFIG_SMMU_READY
	ion_iommu_unmap_ion_phys(core->dev, hb_iova, size);
#endif
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int16_t bpu_core_dvfs_get_level_num(struct bpu_core *core)
{
	int32_t ret = -1;
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
	if (core->dvfs != NULL) {
		ret = (int16_t)core->dvfs->level_num;
	}
#endif

	return (int16_t)ret;
}

#endif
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
		if (osal_fifo_avail(&tmp_user->done_task_fifo) < (uint32_t)sizeof(task->info)) {
			bpu_dev_err(core, "user[%d] (%d)read data too Slow\n",
					osal_fifo_len(&tmp_user->done_task_fifo), (uint32_t)(tmp_user->id & USER_MASK));
			osal_fifo_skip_n(&tmp_user->done_task_fifo, (uint32_t)sizeof(task->info));
		}

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_fifo_in(&tmp_user->done_task_fifo, &task->info, (uint32_t)sizeof(task->info));
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		if (ret < sizeof(task->info)) {
			bpu_dev_err(core, "bpu buffer bind user error\n");
			return -ENOMEM;
		}
#ifdef __linux__
		osal_wake_up(&tmp_user->poll_wait);
#else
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
	if (osal_fifo_avail(&core->done_task_fifo) < (uint32_t)sizeof(*task)) {
		osal_fifo_skip_n(&core->done_task_fifo, (uint32_t)sizeof(*task));
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = osal_fifo_in(&core->done_task_fifo, task, (uint32_t)sizeof(*task));
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	if (ret < sizeof(*task)) {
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
	int32_t ret = 0;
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
		osal_complete(&run_task->done_comp);
		osal_list_del(&run_task->list);
		run_task->info.id = 0;
		osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		bpu_task_clear(run_task);
		osal_spin_lock_irqsave(core_spin_lock, &flags);
	}
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);
	core->running_task_num--;
	if (core->running_task_num <= 0) {
		core->running_task_num = 0;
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
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS] ## violation reason SYSSW_V_9.1_01
	uint64_t done_hw_id;
	uint32_t hw_id, state;
	int32_t ret;

	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS] ## violation reason SYSSW_V_9.1_01
	if (core == NULL) {
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS] ## violation reason SYSSW_V_9.1_01
		return;
	}

	do {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_fifo_out(&core->done_hw_ids, &done_hw_id, (uint32_t)sizeof(done_hw_id));
		if (ret < sizeof(done_hw_id)) {
			return;
		}

		hw_id = (uint32_t)(done_hw_id & ID_MASK);
		state = (uint32_t)(done_hw_id >> STATE_SHIFT);

		ret = bpu_core_tasklet_with_hw_id(core, hw_id, state);
		if (ret != 0) {
			return;
		}
	} while (!osal_fifo_is_empty(&core->done_hw_ids));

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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
static void bpu_core_push_done_id(struct bpu_core *core, uint64_t id)
{
	struct tasklet_struct *tasklet;

	if ((core == NULL) || (id == 0u)) {
		return;
	}

	tasklet = &core->tasklet;

	if (osal_fifo_avail(&core->done_hw_ids) < (uint32_t)sizeof(id)) {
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
int32_t bpu_core_hw_io_read_task(struct bpu_core *core,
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
 * @brief the bpu core irq handler
 *
 * @param[in] irq: irq number
 * @param[in] dev_id: bpu core struct pointer
 *
 * @return irq handler return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef __linux__
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
irqreturn_t bpu_core_irq_handler(int32_t irq, void *dev_id)
#else
#define IRQ_HANDLED 0
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_core_irq_handler(int32_t irq, void *dev_id)
#endif
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)dev_id;
	uint32_t tmp_hw_id, err;
	uint64_t tmp_done_hw_id;
	int32_t ret;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	struct bpu_prio *prio_sched = core->prio_sched;

	if (osal_atomic_read(&core->host->open_counter) == 0) {
		return IRQ_HANDLED;
	}

	osal_spin_lock(core_spin_lock);
	ret = bpu_core_hw_io_read_task(core, &tmp_hw_id, &err);
	if (ret <= 0) {
		osal_spin_unlock(core_spin_lock);
		bpu_prio_trig_out(prio_sched);
		return IRQ_HANDLED;
	}
	osal_spin_unlock(core_spin_lock);
	osal_pr_debug("BPU Core[%d] irq %d come\n", core->index, tmp_hw_id);

	if (tmp_hw_id == BPU_CORE_TASK_ID_MAX(core)) {
		bpu_prio_trig_out(prio_sched);
		return IRQ_HANDLED;
	}

	tmp_done_hw_id = ((uint64_t)err << STATE_SHIFT) | (uint64_t)tmp_hw_id;
	bpu_core_push_done_id(core, tmp_done_hw_id);

	bpu_prio_trig_out(prio_sched);

	return IRQ_HANDLED;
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_core_ioctl_set_power(struct bpu_core *core, int16_t level)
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_core_ioctl_set_freq(struct bpu_core *core, int16_t level)
{
	int32_t ret = 0;
	osal_mutex_t *core_m_lock = &core->m_lock;

	osal_mutex_lock(core_m_lock);

	ret = bpu_core_set_freq_level(core, level);
	osal_mutex_unlock(core_m_lock);

	return ret;
}

/**
 * @brief get bpu freq
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: power level
 *
 * @return bpu freq level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int16_t bpu_core_ioctl_get_freq_level(struct bpu_core *core)
{
	int16_t level = 0;
#ifdef __linux__
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
	int32_t i;
	struct bpu_core_dvfs *dvfs = core->dvfs;
	if (dvfs != NULL) {
		for (i = 0; i < (int32_t)dvfs->level_num; i++) {
			if (dvfs->rate == dvfs->freq->freq_table[i]) {
				level = (int16_t)(i - (int32_t)dvfs->level_num + 1);
			}
		}
	}
#endif
#endif
	return level;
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_core_ioctl_set_clk(struct bpu_core *core, uint64_t *clock)
{
	int32_t ret;
	osal_mutex_t *core_m_lock = &core->m_lock;

	osal_mutex_lock(core_m_lock);

	ret = bpu_core_ext_ctrl(core, SET_CLK, clock);
	osal_mutex_unlock(core_m_lock);

	return ret;
}

#define MAP_RDONLY_MASK		(0x1U)
#define MAP_SHARED_MASK		(0x4U)
#define MAP_SG_MASK			(0x8U)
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
int32_t bpu_core_ioctl_iommu_map(struct bpu_core *core, struct bpu_iommu_map *bc_iommu_map, struct bpu_user *user)
{
	int32_t ret = 0;
	osal_mutex_t *core_m_lock = &core->m_lock;
	struct device *dev = core->dev;
	uint64_t iommu_raw_addr = bc_iommu_map->raw_addr;
	uint64_t iommu_size = bc_iommu_map->size;
	uint64_t *iommu_map_device_addr = &bc_iommu_map->map_addr.dev;
	uint64_t *iommu_map_host_addr = &bc_iommu_map->map_addr.host;
	uint32_t mode = bc_iommu_map->mode;
#ifdef __linux__
	uint32_t share_id = bc_iommu_map->share_id;
	struct bpu_user_map *tmp_map;
#endif
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
#ifdef __linux__
	struct ion_dma_buf_data host_dma = { 0 };
	struct ion_dma_buf_data device_dma = { 0 };
#endif

	osal_mutex_lock(core_m_lock);

	if (core->hw_enabled == 0u) {
		osal_mutex_unlock(core_m_lock);
		bpu_dev_err(core, "Try to mmap when bpu has been powered off\n");
		return -EFAULT;
	}

#ifdef __linux__
	if (osal_list_empty(&user->free_maps)) {
		osal_mutex_unlock(core_m_lock);
		bpu_dev_err(core, "bpu iommu map list is full\n");
		return -EFAULT;
	}
#endif

	if ((dev->iommu != NULL) && (core->use_iommu > 0u)) {
		if (((mode & (uint32_t)MAP_RDONLY_MASK)) != 0u) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			iommu_prot = IOMMU_READ;
		}
#ifdef __linux__
		/* map device iova */
		if (((mode & (uint32_t)MAP_SHARED_MASK)) != 0u) {
			/* shared iova */
			ret = bpu_shared_iova_map_phys(core, iommu_raw_addr, iommu_size, (dma_addr_t *)iommu_map_device_addr, iommu_prot);
		} else if (((mode & (uint32_t)MAP_SG_MASK)) != 0u) {
			/* buf fd saved in low 32 bit */
			ret = bpu_iommu_map_ion_fd(dev, &device_dma, (int32_t)iommu_raw_addr, iommu_prot);
			*iommu_map_device_addr = (uint64_t)device_dma.dma_addr;
		} else {
			/* normal iova */
			ret = ion_iommu_map_ion_phys(dev, iommu_raw_addr, iommu_size, (dma_addr_t *)iommu_map_device_addr, iommu_prot);
		}
		if(ret < 0) {
			osal_mutex_unlock(core_m_lock);
			bpu_dev_err(core, "BPU core map iommu failed %d [0x%llx, 0x%llx]\n", ret, iommu_raw_addr, iommu_size);
			return ret;
		}

		/* map host iova */
		if (((mode & (uint32_t)MAP_SG_MASK)) != 0u) {
			ret = bpu_core_hp_iommu_map_fd(core, &host_dma, (int32_t)iommu_raw_addr, iommu_prot);
			*iommu_map_host_addr = (uint64_t)host_dma.dma_addr;
		} else {
			ret = bpu_core_hp_iommu_map(core, iommu_raw_addr, iommu_size,
				(dma_addr_t *)iommu_map_host_addr, iommu_prot);
		}

		if(ret < 0) {
			if (((mode & (uint32_t)MAP_SHARED_MASK)) != 0u) {
				bpu_shared_iova_unmap_phys(core, *iommu_map_device_addr, iommu_size);
			} else if (((mode & (uint32_t)MAP_SG_MASK)) != 0u) {
				bpu_iommu_unmap_ion_fd(dev, &device_dma);
			} else {
				ion_iommu_unmap_ion_phys(dev, *((dma_addr_t *)iommu_map_device_addr), iommu_size);
			}
			osal_mutex_unlock(core_m_lock);
			return ret;
		}

		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		tmp_map = (struct bpu_user_map *)osal_list_first_entry(&user->free_maps, struct bpu_user_map, list);
		if (tmp_map != NULL) {
			osal_list_del(&tmp_map->list);
			tmp_map->map_data.map_addr.dev = *iommu_map_device_addr;
			tmp_map->map_data.map_addr.host = *iommu_map_host_addr;
			tmp_map->map_data.size = iommu_size;
			tmp_map->map_data.mode = mode;
			if (((mode & (uint32_t)MAP_SG_MASK)) != 0u) {
				tmp_map->host_dma = host_dma;
				tmp_map->device_dma = device_dma;
			}
			tmp_map->map_data.share_id = share_id;
			if (tmp_map->map_data.share_id != 0u) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
				tmp_map->handle = NULL;
					//(void *)ion_import_dma_buf_with_shareid((struct ion_client*)((struct bpu *)core->host)->mem_client, tmp_map->map_data.share_id);
			}
			osal_list_add(&tmp_map->list, &user->mem_maps);
		}
#else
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
#endif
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_core_ioctl_iommu_unmap(struct bpu_core *core, struct bpu_iommu_map *bc_iommu_map, struct bpu_user *user)
{
	int32_t ret = 0;
#ifdef __linux__
	struct device *dev = core->dev;
#endif
	osal_mutex_t *core_m_lock = &core->m_lock;
	size_t iommu_size = (size_t)bc_iommu_map->size;
	uint64_t iommu_map_device_addr = bc_iommu_map->map_addr.dev;
	uint64_t iommu_map_host_addr = bc_iommu_map->map_addr.host;
#ifdef __linux__
	uint32_t mode = bc_iommu_map->mode;
	struct bpu_user_map *tmp_map, *tmp_map_next;
#endif

	osal_mutex_lock(core_m_lock);
#ifdef __linux__
	if ((dev->iommu != NULL) && (core->use_iommu > 0u) && (core->hw_enabled > 0u)) {
		if (((mode & (uint32_t)MAP_SG_MASK)) == 0u) {
			bpu_core_hp_iommu_unmap(core, iommu_map_host_addr, iommu_size);
			//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS] ## violation reason SYSSW_V_9.1_01
			if (((mode & (uint32_t)MAP_SHARED_MASK)) != 0u) {
				bpu_shared_iova_unmap_phys(core, iommu_map_device_addr, iommu_size);
			} else {
				ion_iommu_unmap_ion_phys(dev, (dma_addr_t)iommu_map_device_addr, iommu_size);
			}
		}

		list_for_each_entry_safe(tmp_map, tmp_map_next, &user->mem_maps, list) {
			if ((tmp_map->map_data.map_addr.host == iommu_map_host_addr)
					&& (tmp_map->map_data.map_addr.dev == iommu_map_device_addr)
					&& (tmp_map->map_data.size == iommu_size)) {
				if (((mode & (uint32_t)MAP_SG_MASK)) != 0u) {
					bpu_core_hp_iommu_unmap_fd(core, &tmp_map->host_dma);
					bpu_iommu_unmap_ion_fd(dev, &tmp_map->device_dma);
				}
				if (!IS_ERR_OR_NULL(tmp_map->handle)) {
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
					ion_free((struct ion_client*)((struct bpu *)core->host)->mem_client, (struct ion_handle *)tmp_map->handle);
					tmp_map->map_data.share_id = 0u;
					tmp_map->handle = NULL;
				}
				list_del(&tmp_map->list);
				list_add_tail(&tmp_map->list, &user->free_maps);
			}
		}
	}
#else
	if (bpu_ion_iommu_attached(core) && (core->use_iommu > 0u) && (core->hw_enabled > 0u)) {
		bpu_core_hp_iommu_unmap(core, iommu_map_host_addr, iommu_size);
		bpu_ion_iommu_unmap_ion_phys(core, (dma_addr_t)iommu_map_device_addr, iommu_size);
	}
#endif

	osal_mutex_unlock(core_m_lock);

	return ret;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops ioctl callback
 *
 * @param[in] filp: file pointer of the VFS framework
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
#ifdef __linux__
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static long bpu_core_ioctl(struct file *filp,
		unsigned int cmd, unsigned long arg)
#else
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_core_ioctl(struct bpu_user *buser, uint32_t cmd, uint64_t arg)
#endif
{
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_01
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
	uint64_t tmp_clock, tmp_type, tmp_est_time, lock_flags;
	uint64_t tmp_id_info_offset;
	uint16_t type;
	uint64_t bufcnt_index;
	int32_t ret = 0, i;

	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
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
		if (osal_copy_from_app(&level, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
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
		if (osal_copy_from_app(&level, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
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
#ifdef __QNX__
		if ((level = bpu_core_dvfs_get_level_num(core)) < 0) {
			level = 1;
		}
#endif
		level = 1;
#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
		if (core->dvfs != NULL) {
			level = (int16_t)core->dvfs->level_num;
		}
#endif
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
		tmp_iommu_map.share_id = 0;
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&tmp_iommu_map, (void __user *)arg, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_dev_err(core, "%s: copy data failed from userspace(iommu map)\n", __func__);
			return -EFAULT;
		}

		ret = bpu_core_ioctl_iommu_map(core, &tmp_iommu_map, buser);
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
		tmp_iommu_map.share_id = 0;

		ret = bpu_core_ioctl_iommu_map(core, &tmp_iommu_map, buser);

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
		ret = bpu_core_ioctl_iommu_unmap(core, &tmp_iommu_map, buser);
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

		ret = bpu_core_ioctl_iommu_unmap(core, &tmp_iommu_map, buser);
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
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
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
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_TASK_DEBUG:
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
		if (osal_copy_from_app(&tmp_task.info, (void __user *)arg,  (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(core_m_lock);
		ret = bpu_core_trigger_task_debug(core, &tmp_task);
		if (ret < 0) {
			bpu_dev_err(core, "%s: BPU trigger task(%lld) debug failed\n", __func__, tmp_task.info.id);
		}
		osal_mutex_unlock(core_m_lock);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_BUFCNT_ALLOC:
		bufcnt_index = BUFCNT_NUM;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
		if (osal_copy_from_app(&tmp_id_info_offset, (void __user *)arg,  (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		osal_mutex_lock(core_m_lock);
		for (i = 0; i < (int32_t)BUFCNT_NUM; i++) {
			if ((core->bufcnt_infos[i].user_id == 0u) && (bpu_core_bufcnt_can_alloc[i] > 0u)) {
				core->bufcnt_infos[i].user_id = buser->id;
				core->bufcnt_infos[i].id_info_offset = tmp_id_info_offset;
				bufcnt_index = core->bufcnt_infos[i].index;
				break;
			}
		}
		osal_mutex_unlock(core_m_lock);
		if (bufcnt_index == BUFCNT_NUM) {
			bpu_pr_err("No valid bpu bufcnt for user\n");
			return -EBUSY;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &bufcnt_index, (size_t)_IOC_SIZE(cmd)) != 0U) {
			core->bufcnt_infos[i].user_id = 0;
			core->bufcnt_infos[i].id_info_offset = 0;
			bpu_pr_err("copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_BUFCNT_FREE:
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
		if (osal_copy_from_app(&bufcnt_index, (void __user *)arg,  (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}

		if (bufcnt_index >= BUFCNT_NUM) {
			bpu_pr_err("%s: To free invalid bufcnt index(%lld)\n", __func__, bufcnt_index);
			return -EFAULT;
		}
		osal_mutex_lock(core_m_lock);
		if (core->bufcnt_infos[bufcnt_index].user_id == buser->id) {
			core->bufcnt_infos[bufcnt_index].user_id = 0;
			core->bufcnt_infos[bufcnt_index].id_info_offset = 0;
		}
		osal_mutex_unlock(core_m_lock);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	case BPU_IOMEM_BASE:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, &core->inst.phy_base, (size_t)_IOC_SIZE(cmd)) != 0U) {
			bpu_pr_err("copy data to userspace failed\n");
			return -EFAULT;
		}
		break;
	case BPU_CORE_LOCK:
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_from_app(&lock_flags, (void __user *)arg,  (size_t)_IOC_SIZE(cmd))) {
			bpu_pr_err("%s: copy data failed from userspace\n", __func__);
			return -EFAULT;
		}
		do {
			osal_mutex_lock(&core->exclusive_config_lock);
			if (core->execusive_user_id == 0u) {
				core->execusive_user_id = buser->id;
				core->execusive_lock_flags = lock_flags;
			} else {
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				if ((core->execusive_user_id != buser->id) && ((lock_flags & BPU_CORE_LOCK_NO_BLOCK) != 0u)) {
					osal_mutex_unlock(&core->exclusive_config_lock);
					return -EBUSY;
				}
			}
			osal_mutex_unlock(&core->exclusive_config_lock);
			if (core->execusive_user_id != buser->id) {
				ret = osal_complete_wait_interruptible(&core->exclusive_complete);
				if (ret < 0) {
					return ret;
				}
			}

			osal_wake_up_all(&core->exclusive_waitqueue);
		} while (core->execusive_user_id != buser->id);
		break;
	case BPU_CORE_UNLOCK:
		osal_mutex_lock(&core->exclusive_config_lock);
		if (core->execusive_user_id == buser->id) {
			core->execusive_user_id = 0;
			core->execusive_lock_flags = 0;
			osal_complete(&core->exclusive_complete);
		}
		osal_mutex_unlock(&core->exclusive_config_lock);
		osal_wake_up_all(&core->exclusive_waitqueue);
		break;
	default:
		bpu_dev_err(core, "%s: BPU invalid ioctl argument\n", __func__);
		ret = -EINVAL;
		break;
	}

	return ret;
}

#ifdef __linux__
/**
 * @NO{S04E02C01I}
 * @brief bpu core deivce fops mmap callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] vma: linux vm map vm area struct pointer
 *
 * @return the VFS mmap callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_mmap(struct file *filp, struct vm_area_struct *vma)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	struct bpu_core *core = (struct bpu_core *)buser->host;
	uint64_t offset = vma->vm_pgoff << PAGE_SHIFT;
	uint64_t size = vma->vm_end - vma->vm_start;
	uint64_t pfn;

	if (size != PAGE_SIZE) {
		bpu_dev_err(core, "To mmap bpu core io memory invalid size(0x%x)\n", size);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	vma->vm_flags |= VM_IO | VM_DONTEXPAND | VM_DONTDUMP | VM_DONTCOPY;
	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);

	if (offset == 0u) {
		pfn = core->inst.phy_base >> PAGE_SHIFT;
		return remap_pfn_range(vma, vma->vm_start, pfn, PAGE_SIZE, vma->vm_page_prot);
	}

	return -EINVAL;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops poll callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] wait: linux vps poll table pointer
 *
 * @return the VFS poll callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t bpu_core_poll(struct file *filp, poll_table *wait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	uint32_t mask = 0;

	poll_wait(filp, &buser->poll_wait, wait);
	osal_mutex_lock(&buser->m_lock);

	if (osal_fifo_len(&buser->done_task_fifo)) {
		mask |= (uint32_t)POLLIN;
		mask |= (uint32_t)POLLRDNORM;
	}

	osal_mutex_unlock(&buser->m_lock);

	return mask;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops read callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[out] buf: buffer pointer to put read data
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to read
 *
 * @return the VFS read callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_core_read(struct file *filp,
		char __user *buf, size_t len, loff_t *f_pos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;

	return bpu_read_with_user(core, buser, buf, len);
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops write callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] buf: write data pointer
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to write
 *
 * @return the VFS write callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t bpu_core_write(struct file *filp,
		const char __user *buf, size_t len, loff_t *f_pos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	int32_t ret;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = osal_wait_event_interruptible(core->exclusive_waitqueue,
			((buser->id == core->execusive_user_id)
			|| (core->execusive_user_id == 0u)
			|| ((core->execusive_lock_flags & BPU_CORE_LOCK_ALLOW_OTHER_PROCESS_TASK) != 0u)));
	if (ret < 0) {
		//coverity[DEADCODE:SUPPRESS], ## violation reason
		return 0;
	}
#endif

	return bpu_write_with_user(core, buser, buf, len);
}
#endif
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

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	if (task_range_size > 0) {
		core->inst.task_range_size = task_range_size;
		for (i = 0; i < prio_num; i++) {
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
			ret = bpu_memory_allocate(task_range_size + (uint32_t)MISC_RANGE_SIZE, &core->inst.task_phy_base[i],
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
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		osal_sema_destroy((osal_sem_t *)tmp_data);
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
	core->inst.spu_trace_mem = &core->spu_trace_mem;
#ifdef __linux__
	core->inst.spu_log_mem = &core->spu_log_mem;
#endif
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
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
		task_base = inst->task_base[i];
		if (task_base != NULL) {
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
			(void)bpu_memory_free(inst->task_range_size + (uint32_t)MISC_RANGE_SIZE,
					inst->task_phy_base[i], task_base, inst->task_base_handle[i]);
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			inst->task_base[i] = NULL;
		}
	}

	osal_spin_lock_irqsave(hw_io_spin_lock, &flags);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	res = (void *)inst->reserved[3];
	if (res != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
		osal_sema_destroy((osal_sem_t *)res);
		osal_kfree(res);
		inst->reserved[3] = 0u;
	}

	osal_spin_unlock_irqrestore(hw_io_spin_lock, &flags);
	inst->task_range_size = 0u;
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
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

	ret = bpu_core_disable(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core disable failed\n");
	}

	/* after iommu map reset, task map base not valid */
	prio_num = BPU_CORE_PRIO_NUM(core);
	for (i = 0; i < prio_num; i++) {
		core->inst.task_map_base[i] = 0;
	}

	tasklet_kill(&core->tasklet);

	if (core->dev->iommu != NULL) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		bpu_core_power_on(core);
#endif
		ret = ion_iommu_reset_mapping(core->dev);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		bpu_core_power_off(core);
#endif
		if (ret != 0) {
			bpu_dev_err(core, "BPU core(%d) iommu reset failed\n", core->index);
		}
	}

	bpu_core_hw_io_resource_free(core);

	core->p_run_time = 0;
	core->ratio = 0;
	core->running_task_num = 0;
	bpu_core_reset_run_task_fifo(core);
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
static int32_t bpu_core_cancel_task(struct bpu_core *core, struct bpu_task *task)
{
	uint64_t flags;
	int32_t ret;
	uint64_t id = task->info.id;
	struct bpu_task *run_task;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;
	struct bpu_hw_io_t *core_hw_io = core->hw_io;

	if (id >= BPU_MAX_ID_NUM) {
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
 * @brief trigger bpu task debug event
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
static int32_t bpu_core_trigger_task_debug(struct bpu_core *core, struct bpu_task *task)
{
	uint64_t flags;
	int32_t ret;
	uint64_t id = task->info.id;
	struct bpu_task *run_task;
	osal_spinlock_t *core_spin_lock = &core->spin_lock;
	osal_spinlock_t *hw_io_spin_lock = &core->hw_io_spin_lock;
	struct bpu_hw_io_t *core_hw_io = core->hw_io;

	if (id >= BPU_MAX_ID_NUM) {
		return -1;
	}

	ret = 0;

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	run_task = &core->run_task_buf[id];
	if (run_task->info.id == id) {
		osal_spin_lock(hw_io_spin_lock);
		if (core_hw_io != NULL) {
			if (core_hw_io->ops.cmd != NULL) {
				osal_spin_unlock(hw_io_spin_lock);
				osal_spin_unlock_irqrestore(core_spin_lock, &flags);
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
				core_hw_io->ops.cmd(&core->inst, DEBUG_USER_TASK, (uint64_t)task);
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
#ifdef __linux__
struct bpu_user *bpu_core_create_user(struct bpu_core *core)
#else
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
struct bpu_user *bpu_core_create_user(struct bpu_core *core, resmgr_context_t *ctp)
#endif
{
	struct bpu_user *buser;
	uint64_t flags;
	int32_t ret;
	uint32_t user_pid;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buser = (struct bpu_user *)osal_kzalloc(sizeof(struct bpu_user), OSAL_KMALLOC_KERNEL);
	if (buser == NULL) {
		bpu_dev_err(core, "Can't bpu user mem\n");
		return NULL;
	}

#ifdef __linux__
	user_pid = osal_get_pid();
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	user_pid = ctp->info.pid;
#endif

	buser->id = (uint64_t)(user_pid
				| ((uint64_t)osal_get_random_u32() << USER_RANDOM_SHIFT));

	/* init fifo which report to userspace */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	ret = osal_fifo_alloc(&buser->done_task_fifo,
			(uint32_t)(BPU_CORE_RECORE_NUM * sizeof(struct user_bpu_task)), OSAL_KMALLOC_KERNEL);
	if (ret != 0) {
		osal_kfree((void *)buser);
		bpu_dev_err(core, "Can't bpu user fifo buffer\n");
		return NULL;
	}

	buser->host = (void *)core;
	osal_list_head_init(&buser->mem_maps);
#if __linux__
	osal_list_head_init(&buser->free_maps);
#endif
	osal_spin_init(&buser->spin_lock);
	osal_mutex_init(&buser->m_lock);
	osal_complete_init(&buser->no_task_comp);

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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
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

#ifdef __linux__
/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops open callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS open callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_open(struct inode *ind, struct file *filp)
{
	struct bpu_core *core = (struct bpu_core *)container_of(ind->i_cdev, struct bpu_core, c_dev);
	struct bpu_user *buser;
	int32_t ret, i;

	osal_mutex_lock(&core->m_lock);
	ret = bpu_core_check_to_open(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		return ret;
	}

	buser = bpu_core_create_user(core);
	if (buser == NULL) {
		osal_mutex_unlock(&core->m_lock);
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	buser->free_map_memory = (struct bpu_user_map *)osal_calloc(MAX_RECORD_MEM_NUM, sizeof(struct bpu_user_map));
	if (buser->free_map_memory != NULL) {
		for (i = 0; i < MAX_RECORD_MEM_NUM; i++) {
			osal_list_add_tail((struct list_head *)(&buser->free_map_memory[i]), &buser->free_maps);
		}
	} else {
		bpu_dev_err(core, "Alloc user free map memory failed\n");
	}

	buser->is_alive = 1;
	buser->running_task_num = 0;
	/* replace user the private to store user */
	filp->private_data = (void *)buser;

	osal_atomic_inc(&core->open_counter);
	osal_mutex_unlock(&core->m_lock);

	return 0;
}
#endif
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
			if (core_hw_io != NULL) {
				core_hw_io_ops = &core_hw_io->ops;
				if (core_hw_io_ops->cancel_task != NULL) {
					osal_spin_unlock(hw_io_spin_lock);
					osal_spin_unlock_irqrestore(core_spin_lock, &flags);
					core_hw_io_ops->cancel_task(&core->inst, &cancel_task);
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					if (osal_complete_wait_uninterruptible_timeout(&task->done_comp, 200ULL) == 0) {
						osal_pr_info("core%d wait for task %lld incomplete when release\n", core->index, cancel_task.info.id);
					}
					bpu_core_update(core, &cancel_task);
					osal_spin_lock_irqsave(core_spin_lock, &flags);
					osal_spin_lock(hw_io_spin_lock);
					if (task->info.id != 0u) {
						osal_list_del(&task->list);
						task->info.id = 0;
						osal_spin_unlock(hw_io_spin_lock);
						osal_spin_unlock_irqrestore(core_spin_lock, &flags);
						bpu_task_clear(task);
						osal_spin_lock_irqsave(core_spin_lock, &flags);
						osal_spin_lock(hw_io_spin_lock);
					}
				}
			}
			if (buser->running_task_num > 0) {
				buser->running_task_num--;
				if (core->running_task_num > 0) {
					core->running_task_num--;
				}
			}
			task->user_id = 0;
			osal_spin_unlock(hw_io_spin_lock);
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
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
		if((osal_complete_wait_uninterruptible_timeout(&user->no_task_comp, HZ) == 0)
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

	osal_mutex_lock(&core->exclusive_config_lock);
	if (core->execusive_user_id == buser->id) {
		core->execusive_user_id = 0;
		core->execusive_lock_flags = 0;
		osal_complete(&core->exclusive_complete);
	}
	osal_mutex_unlock(&core->exclusive_config_lock);
	osal_wake_up_all(&core->exclusive_waitqueue);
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_core_release_fw_mem(struct bpu_core *core)
{
	if (osal_atomic_read(&core->open_counter) == 0) {
		bpu_core_make_sure_close(core);
		core->inst.fw_mem.addr = NULL;
		core->inst.fw_mem.phy_addr = 0;
		core->inst.fw_mem.size= 0;
	}
}
#ifdef __linux__
/**
 * @NO{S04E02C02I}
 * @brief bpu core deivce fops release callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS release callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS],## violation reason SYSSW_V_VOCF_04
static int32_t bpu_core_release(struct inode *ind, struct file *filp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;
	struct bpu_user_map *tmp_map, *tmp_map_next;
	uint64_t flags;
	uint32_t mode;
	int32_t i;

	bpu_core_wait_user_tasks(core, buser);
	osal_mutex_lock(&core->m_lock);

	for (i = 0; i < (int32_t)BUFCNT_NUM; i++) {
		if (core->bufcnt_infos[i].user_id == buser->id) {
			core->bufcnt_infos[i].user_id = 0;
		}
	}
	osal_mutex_unlock(&core->m_lock);

	osal_mutex_lock(&core->m_lock);
	osal_atomic_dec(&core->open_counter);

	/* unmap all user mapped memorys */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(tmp_map, tmp_map_next, &buser->mem_maps, list) {
		mode = tmp_map->map_data.mode;

		if (((mode & (uint32_t)MAP_SG_MASK)) != 0u) {
			bpu_core_hp_iommu_unmap_fd(core, &tmp_map->host_dma);
			bpu_iommu_unmap_ion_fd(core->dev, &tmp_map->device_dma);
		} else {
			bpu_core_hp_iommu_unmap(core, tmp_map->map_data.map_addr.host, tmp_map->map_data.size);

			if (((mode & (uint32_t)MAP_SHARED_MASK)) != 0u) {
				bpu_shared_iova_unmap_phys(core, tmp_map->map_data.map_addr.dev, tmp_map->map_data.size);
			} else {
				ion_iommu_unmap_ion_phys(core->dev, (dma_addr_t)tmp_map->map_data.map_addr.dev, tmp_map->map_data.size);
			}
			if (!IS_ERR_OR_NULL(tmp_map->handle)) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
				ion_free((struct ion_client*)((struct bpu *)core->host)->mem_client, (struct ion_handle *)tmp_map->handle);
				tmp_map->map_data.share_id = 0u;
				tmp_map->handle = NULL;
			}
		}
		osal_list_del(&tmp_map->list);
		osal_list_add_tail(&tmp_map->list, &buser->free_maps);
	}

	if (buser->free_map_memory != NULL) {
		osal_free((void *)buser->free_map_memory);
		buser->free_map_memory = NULL;
	}

	bpu_core_release_fw_mem(core);

	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	bpu_core_discard_user(buser);
	filp->private_data = NULL;
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);
	osal_mutex_unlock(&core->m_lock);

	return 0;
}
#endif

#if defined(CONFIG_PM) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
/**
 * @NO{S04E02C02I}
 * @brief  suspend callback for linux
 *
 * @param[in] dev: linux device pointer
 *
 * @return suspend callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_suspend(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	uint16_t tmp_hw_state;
	int32_t ret;

	if ((osal_atomic_read(&core->open_counter) == 0) && (core->hw_enabled == 0u)) {
		return 0;
	}

	osal_mutex_lock(&core->m_lock);
	if (core->running_task_num != 0) {
		osal_mutex_unlock(&core->m_lock);
		bpu_dev_err(core, "BPU core%d suspend failed, %d running tasks\n",
			core->index, core->running_task_num);
		return -EBUSY;
	}
	tmp_hw_state = core->hw_enabled;
	ret = bpu_core_disable(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		bpu_dev_err(core, "BPU core%d suspend failed\n", core->index);
		return ret;
	}
	core->hw_enabled = tmp_hw_state;
	osal_mutex_unlock(&core->m_lock);

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief  resume callback for linux
 *
 * @param[in] dev: linux device pointer
 *
 * @return resume callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	int32_t ret;

#ifdef CONFIG_HOBOT_J5
	ret = diagnose_report_wakeup_status((uint16_t)(ModuleDiag_bpu0 + core->index),
			(uint8_t)MODULE_WAKEUP_BEGIN);
	if (ret != 0) {
		bpu_dev_err(core,
				"BPU Core%d report resume start event failed!\n",
				core->index);
	}
#endif
	if ((osal_atomic_read(&core->open_counter) == 0) && (core->hw_enabled == 0u)) {
		return 0;
	}

	osal_mutex_lock(&core->m_lock);
	if (core->hw_enabled == 0u) {
		osal_mutex_unlock(&core->m_lock);
#ifdef CONFIG_HOBOT_J5
		ret = diagnose_report_wakeup_status((uint16_t)(ModuleDiag_bpu0 + core->index),
				(uint8_t)MODULE_WAKEUP_END);
		if (ret != 0) {
			bpu_dev_err(core,
					"BPU Core%d report resume start event failed!\n",
					core->index);
		}
#endif
		return 0;
	}

	core->hw_enabled = 0u;
	ret = bpu_core_enable(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		bpu_dev_err(core, "BPU core%d resume failed\n", core->index);
		return ret;
	}

	ret = bpu_core_process_recover(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		bpu_dev_err(core, "BPU core%d recovery failed\n", core->index);
		return ret;
	}
	osal_mutex_unlock(&core->m_lock);
	bpu_prio_trig_out(core->prio_sched);

#ifdef CONFIG_HOBOT_J5
	ret = diagnose_report_wakeup_status((uint16_t)(ModuleDiag_bpu0 + core->index),
			(uint8_t)MODULE_WAKEUP_END);
	if (ret != 0) {
		bpu_dev_err(core,
				"BPU Core%d report resume start event failed!\n",
				core->index);
	}
#endif

	return ret;
}

#ifdef CONFIG_PM
static SIMPLE_DEV_PM_OPS(bpu_core_pm_ops,
			bpu_core_suspend, bpu_core_resume);
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hb_powman_pm_ops bpu_pm_ops = {
   .suspend = bpu_core_suspend,
   .resume = bpu_core_resume,
};
#endif

#endif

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
#ifdef __linux__
	struct device *dev = core->dev;
#endif
	size_t mem_size = mem->size;

	if ((mem->device_iova_addr != 0u) && (mem_size != 0u) && (mem->device_map_cnt <= 1)) {
		if (core->inst.is_sim == 0U) {
#ifdef __linux__
			ion_iommu_unmap_ion_phys(dev, (dma_addr_t)mem->device_iova_addr, mem_size);
#else
			bpu_ion_iommu_unmap_ion_phys(core, (dma_addr_t)mem->device_iova_addr, mem_size);
#endif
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
#ifdef __linux__
	struct device *dev;
#endif
	if ((mem == NULL) || (core == NULL)) {
		return -EINVAL;
	}
#ifdef __linux__
	dev = core->dev;
#endif
	mem->use_cnt--;

#ifdef __linux__
	if ((mem->os_iova_addr != 0u) && (mem->size != 0u) && (mem->os_map_cnt <= 1)) {
		bpu_core_hp_iommu_unmap(core, mem->os_iova_addr, (size_t)mem->size);
		mem->os_iova_addr = 0;
		mem->os_map_cnt = 0;
	} else {
		mem->os_map_cnt--;
	}

	if ((dev->iommu != NULL) && (core->use_iommu > 0u) && (core->hw_enabled > 0u)) {
		bpu_core_ion_iommu_mem_unmap(core, mem);
	}
#else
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
#endif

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
#ifdef __linux__
	if ((mem->device_iova_addr == 0u) && (size != 0u)) {
		if (core->inst.is_sim > 0u) {
			mem->device_iova_addr = phy_addr - 0x80000000;
		} else {
			if ((core->dev->iommu != NULL) && (core->use_iommu > 0u)) {
				ret = ion_iommu_map_ion_phys(core->dev, phy_addr,
						size, (dma_addr_t *)&mem->device_iova_addr,
						IOMMU_READ | IOMMU_WRITE);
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

#else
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
#endif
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

	osal_pr_info("bpu core mem alloc mem addr addr = 0x%pK, 0x%llx, 0x%llx, 0x%llx, 0x%lx\n",
			mem->addr, mem->phy_addr, mem->os_iova_addr, mem->device_iova_addr, mem->size);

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_8_violation:SUPPRESS] ## violation reason SYSSW_V_8.8_03
int32_t bpu_core_alloc_fifos(struct bpu_core *core)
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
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
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_core_free_fifos(struct bpu_core *core)
{
	int32_t i, prio_num;
	uint64_t flags;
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
 * @brief parse bpu clock dts
 *
 * @param[in] pdev: bpu core platform device pointer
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void bpu_core_parse_clk_dts(struct platform_device *pdev, struct bpu_core *core)
{
	int32_t i;
	int32_t ret;
	struct clk *clock;
	struct bpu_clocks bpu_clks = {
		.clks = {NULL},
		.names = {
			"bpu_clk0",
			"bpu_clk1",
			"bpu_clk2",
			"bpu_clk3",
			"bpu_clk4",
			"bpu_clk5",
		}
	};

	for (i = 0; i < 6; i++) {
		clock = devm_clk_get(&pdev->dev, bpu_clks.names[i]);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
		if (IS_ERR(clock)) {
			osal_pr_debug("Can't get bpu clk: %s\n", bpu_clks.names[i]);
			clock = NULL;
		} else {
			ret = clk_prepare_enable(clock);
			if (ret != 0) {
				osal_pr_debug("bpu core[%d] clk enable failed\n",core->index);
			}

			clk_disable_unprepare(clock);
		}
		bpu_clks.clks[i] = clock;
	}

	core->clks = bpu_clks;
}

/**
 * @brief parse bpu core power related device information which from device tree
 *
 * @param[in] pdev: bpu core platform device pointer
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
static void bpu_core_parse_power_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct device *dev = &pdev->dev;
	struct reset_control *rst;
#ifdef __linux__
	struct regulator *regu;
	regu = devm_regulator_get_optional(dev, "bpu_regu");
	if (IS_ERR(regu)) {
		/* some platform not has regulator, so just report error info */
		regu = NULL;
		osal_pr_debug("Can't get bpu core regulator\n");
	}
	core->regu = regu;
#endif
	rst = devm_reset_control_get(dev, "bpu_rst");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(rst)) {
		/* some platform not has rst, so just report error info */
		rst = NULL;
		osal_pr_debug("Can't get bpu core rst\n");
	}
	core->rst = rst;

	bpu_core_parse_clk_dts(pdev, core);
}

/**
 * @brief parse bpu memory dts
 *
 * @param[in] pdev: bpu core platform device pointer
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
static int32_t bpu_core_parse_mem_dts(struct platform_device *pdev, struct bpu_core *core)
{
	struct resource *res;
	struct device *dev = &pdev->dev;

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (res == NULL) {
		bpu_dev_err(core, "Can't get bpu core resource error\n");
		return -ENODEV;
	}

	core->inst.base = devm_ioremap_resource(dev, res);
	if (IS_ERR(core->inst.base)) {
		bpu_dev_err(core, "Can't get bpu core resource failed\n");
		return (int32_t)PTR_ERR(core->inst.base);
	}
	core->inst.phy_base = res->start;

#ifdef CONFIG_HOBOT_XJ3
	/* try to get the extra mem resorece */
	resource = platform_get_resource(pdev, IORESOURCE_MEM, 1);
	if (resource != NULL) {
		core->inst.reserved[1] = (uint64_t)devm_ioremap(dev,
				resource->start, resource_size(resource));
		if (IS_ERR((void *)core->inst.reserved[1])) {
			bpu_dev_err(core, "Can't get bpu core extra resource failed[%ld]\n",
					PTR_ERR((void *)core->inst.reserved[1]));
			core->inst.reserved[1] = 0;
		}
	} else {
		core->inst.reserved[1] = 0;
	}
#endif

	return 0;
}

/**
 * @brief parse bpu core device information which from device tree
 *
 * @param[in] pdev: bpu core platform device pointer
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
//coverity[HIS_VOCF:SUPPRESS],## violation reason SYSSW_V_VOCF_04
static int32_t bpu_core_parse_dts(struct platform_device *pdev, struct bpu_core *core)
{
#ifdef __linux__
	struct device_node *np, *sub_np;
#else
	struct device_node *np;
#endif
	bpu_core_hw_inst_t *inst;
	struct device *dev;
	uint32_t tmp_val;
	int32_t ret;

	inst = &core->inst;
	np = pdev->dev.of_node;
	dev = &pdev->dev;
	core->dev = dev;
#ifdef __linux__
	ret = bpu_core_bind_hp(np, core);
	if (ret < 0) {
		core->hyper = NULL;
		bpu_dev_err(core, "Can't get bpu core hp resource error\n");
	}
	sub_np = of_parse_phandle(np, "stl", 0);
	if (sub_np != NULL) {
		core->stl_dev = sub_np->fwnode.dev;
	} else {
		core->stl_dev = NULL;
	}
#else
	struct device *stl_dev;
	ret = bpu_core_bind_hp(bpu_core_hp_init(), core);
	if (ret < 0) {
		core->hyper = NULL;
		bpu_dev_err(core, "Can't get bpu core hp resource error\n");
	}

	stl_dev = bpu_stl_so_init();
	if (stl_dev != NULL) {
		core->stl_dev = stl_dev;
	} else {
		core->stl_dev = NULL;
	}
#endif
	ret = bpu_core_parse_mem_dts(pdev, core);
	if (ret != 0) {
		return ret;
	}

	ret = of_property_read_u32(np, "vm_thres", &inst->vm_thres);
	if (ret < 0) {
		inst->vm_thres = PERSENT;
	} else {
		if (inst->vm_thres > PERSENT) {
			inst->vm_thres = PERSENT;
		}
	}

	inst->is_sim = 0;
	ret = of_property_read_u32(np, "simulator", &tmp_val);
	if ( ret == 0) {
		if (tmp_val > 0u) {
			inst->is_sim = 1;
		}
	}

	ret = of_property_read_u32(np, "mem-heap-size", &inst->mem_heap_size);
	if (ret < 0) {
		inst->mem_heap_size = 0x1000000;
	}

	ret = of_property_read_u32(np, "cnn-id", &tmp_val);
	if (ret < 0) {
		ret = of_property_read_u32(np, "id", &tmp_val);
		if (ret < 0) {
			bpu_dev_err(core, "Can't get bpu core index\n");
			return ret;
		}
	}
	core->index = (int32_t)tmp_val;

	ret = of_property_read_u32(np, "power_delay", &core->power_delay);
	if (ret < 0) {
		core->power_delay = 600;
	}

	bpu_core_parse_power_dts(pdev, core);

	core->irq = irq_of_parse_and_map(np, 0);
	if (core->irq <= 0u) {
		bpu_dev_err(core, "Can't find bpu core irq\n");
		return -EFAULT;
	}
#ifdef __linux__
	if (dev->iommu != NULL) {
		core->use_iommu = 1u;
	} else {
		core->use_iommu = 0u;
	}

	/* BPU IP support 36bit address */
	ret = dma_set_mask_and_coherent(dev, DMA_BIT_MASK(36));
	if (ret != 0) {
		dev_err(dev, "Set iommu address mask width failed\n");
	}
#else
#if CONFIG_SMMU_READY
	if (dev->iommu != NULL) {
		core->use_iommu = 1u;
	} else {
		core->use_iommu = 0u;
	}
#endif

	/* BPU IP support 36bit address */
#ifdef CONFIG_DMA_READY
	ret = dma_set_mask_and_coherent(dev, DMA_BIT_MASK(36));
	if (ret != 0) {
		dev_err(dev, "Set iommu address mask width failed\n");
	}
#endif
#endif

	return 0;
}

#ifdef __linux__
/**
 * @brief request irq and install irq handler
 *
 * @param[in] pdev: bpu core platform device pointer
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
static int32_t bpu_core_irq_init(struct platform_device *pdev, struct bpu_core *core)
{
	int32_t ret;

	ret = devm_request_irq(&pdev->dev, core->irq, bpu_core_irq_handler,
			0, NULL, core);
	if (ret != 0) {
		bpu_dev_err(core, "request '%d' for bpu core failed with %d\n",
			core->irq, ret);
		return ret;
	}

	disable_irq(core->irq);

	return 0;
}
/**
 * @brief release irq
 *
 * @param[in] pdev: bpu core platform device pointer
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
static void bpu_core_irq_deinit(struct platform_device *pdev, struct bpu_core *core)
{
	devm_free_irq(&pdev->dev, core->irq, core);
}

/**
 * @brief alloc misc device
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
static int32_t bpu_core_alloc_misc_dev(struct bpu_core *core)
{
	int32_t ret;
	static atomic_t bpu_core_fd_idx = ATOMIC_INIT(0);
	static const struct file_operations bpu_core_fops = {
		.owner		= THIS_MODULE,
		.open		= bpu_core_open,
		.release	= bpu_core_release,
		.read		= bpu_core_read,
		.write		= bpu_core_write,
		.poll		= bpu_core_poll,
		.unlocked_ioctl = bpu_core_ioctl,
		.compat_ioctl = bpu_core_ioctl,
		.mmap		= bpu_core_mmap,
	};

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	core->name = kasprintf(GFP_KERNEL, "bpu_core%d", atomic_fetch_add(1, &bpu_core_fd_idx));
	if (core->name == NULL) {
		bpu_pr_err("failed to alloc bpu core name\n");
		return -1;
	}

	ret = alloc_chrdev_region(&core->devt, 0, 1, core->name);
	if (ret) {
		bpu_pr_err("bpu core alloc chrdev region err with ret %d!\n", ret);
		kfree(core->name);
		return ret;
	}

	cdev_init(&core->c_dev, &bpu_core_fops);
	core->c_dev.owner = THIS_MODULE;

	ret = cdev_add(&core->c_dev, core->devt, 1);
	if (ret) {
		unregister_chrdev_region(core->devt, 1);
		kfree(core->name);
		bpu_pr_err("bpu core add cdev err with return value %d\n",ret);
		return ret;
	}

	if (IS_ERR(device_create(&bpu_class, NULL, core->devt, NULL, core->name))) {
		cdev_del(&core->c_dev);
		unregister_chrdev_region(core->devt, 1);
		kfree(core->name);
		bpu_pr_err("bpu core create device fail!\n");
		return ret;
	}

	return 0;
}

/**
 * @brief free misc device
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
static void bpu_core_free_misc_dev(struct bpu_core *core)
{
	device_destroy(&bpu_class, core->devt);
	unregister_chrdev_region(core->devt, 1);
	cdev_del(&core->c_dev);
	kfree(core->name);
}
#endif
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void bpu_core_data_init(struct bpu_core *core)
{
	int16_t i;

	bpu_core_lock_init(core);
	osal_list_head_init(&core->user_list);
	osal_atomic_set(&core->open_counter, 0);
	osal_atomic_set(&core->pend_flag, 0);
	core->running_task_num = 0;
	osal_complete_init(&core->no_task_comp);

	osal_waitqueue_init(&core->exclusive_waitqueue);
	osal_complete_init(&core->exclusive_complete);
	osal_mutex_init(&core->exclusive_config_lock);
	core->execusive_user_id = 0;
	core->execusive_lock_flags = 0;

	for (i = 0; i < (int16_t)BUFCNT_NUM; i++) {
		core->bufcnt_infos[i].index = (uint16_t)i;
		core->bufcnt_infos[i].user_id = 0;
	}
}
#ifdef __linux__
/**
 * @brief alloc bpu core struct and init
 *
 * @param[in] pdev: bpu core platform device pointer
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
static struct bpu_core *bpu_core_dev_alloc(struct platform_device *pdev)
#else
static struct bpu_core *bpu_core_dev_alloc(void)
#endif
{
	struct bpu_core *core;
#ifdef __linux__
	struct device *dev = &pdev->dev;
#endif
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

#ifdef __linux__
	core->dev = dev;
	dev_set_drvdata(dev, core);
#endif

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
static void bpu_core_hw_inst_data_init(struct bpu_core *core)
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

#ifdef __linux__
/**
 * @NO{S04E02C02I}
 * @brief Linux driver probe function
 *
 * @param[in] pdev: bpu core platform device pointer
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
static int32_t bpu_core_probe(struct platform_device *pdev)
{
	struct bpu_core *core;
	struct bpu_core_mem *log_mem;
	int32_t ret;
#ifdef CONFIG_HOBOT_J5
	int32_t index;
#endif

	core = bpu_core_dev_alloc(pdev);
	if (core == NULL) {
		return -ENOMEM;
	}
	log_mem = &core->log_mem;

	ret = bpu_core_parse_dts(pdev, core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core parse dts failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_pm_ctrl(core, 1, 1);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core PM enable failed when probe!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_mem_alloc(core, LOG_MEM_SIZE, log_mem);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core log mem alloc failed[0x%llx]\n", LOG_MEM_SIZE);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_pm_off;
	}

	ret = bpu_core_alloc_misc_dev(core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_log_mem_free;
	}

	ret = bpu_core_create_sys(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core registe sys failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_misc_dev_free;
	}

	ret = bpu_core_msg_init(core); //proc
	if (ret != 0) {
		pr_warn("BPU proc msg create fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_discard_sys;
	}

	ret = bpu_core_dvfs_register(core, NULL);
	if (ret != 0) {
		pr_warn("BPU core dvfs register fail\n");
	}

	ret = bpu_core_register(core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_unregister_dvfs;
	}

	bpu_core_hw_inst_data_init(core);

	ret = bpu_core_irq_init(pdev, core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_unregister_core;
	}

	ret = bpu_core_pm_ctrl(core, 0, 0);
	if (ret != 0) {
		pr_warn("BPU core pm ctrl fail\n");
	}

#ifdef CONFIG_HOBOT_J5
	index = core->index;
	ret = diagnose_report_startup_status((uint16_t)(ModuleDiag_bpu0 + index),
			(uint8_t)MODULE_STARTUP_END);
	if (ret != 0) {
		bpu_dev_err(core,
				"BPU Core%d report probe end event failed!\n", index);
	}

	core->hwlock = hwspin_lock_request_specific(
			(uint32_t)HWLOCK_BPU_ID_BASE + (uint32_t)index);
	if (core->hwlock == NULL) {
		bpu_dev_err(core, "BPU CORE%d request hwlock failed\n",
				index);
	}
#endif

	return 0;

err_unregister_core:
	bpu_core_unregister(core);
err_unregister_dvfs:
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
err_discard_sys:
	bpu_core_discard_sys(core);
err_misc_dev_free:
	bpu_core_free_misc_dev(core);
err_log_mem_free:
	(void)bpu_core_mem_free(core, log_mem);
err_pm_off:
	(void)bpu_core_pm_ctrl(core, 1, 0);
err_bpu_dev_free:
	vfree((void *)core->run_task_buf);
	kfree((void *)core);

	return -1;
}

/**
 * @NO{S04E02C02I}
 * @brief Linux driver remove function
 *
 * @param[in] pdev: bpu core platform device pointer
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
static int32_t bpu_core_remove(struct platform_device *pdev)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(&pdev->dev);

#ifdef CONFIG_HOBOT_J5
	if (core->hwlock != NULL) {
		ret = hwspin_lock_free(core->hwlock);
		if (ret == 0) {
			core->hwlock = NULL;
		} else {
			bpu_dev_err(core, "BPU Core%d release hwlock failed\n", core->index);
		}
	}
#endif

	bpu_core_irq_deinit(pdev, core);
	bpu_core_unregister(core);
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
	bpu_core_discard_sys(core);
	bpu_core_free_misc_dev(core);
	bpu_core_free_fifos(core);
	(void)bpu_core_mem_free(core, &core->log_mem);
	(void)bpu_core_pm_ctrl(core, 1, 0);
	vfree((void *)core->run_task_buf);
	kfree((void *)core);

	return 0;
}

static const struct of_device_id bpu_core_of_match[] = {
	{ .compatible = "hobot,hobot-bpu", },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, bpu_core_of_match);

static struct platform_driver bpu_core_platform_driver = {
	.probe	 = bpu_core_probe,
	.remove  = bpu_core_remove,
	.driver  = {
		.name = "bpu-core",
		.of_match_table = bpu_core_of_match,
#ifdef CONFIG_PM
		.pm = &bpu_core_pm_ops,
#endif
#ifdef CONFIG_FAULT_INJECTION_ATTR
		.fault_injection_store = bpu_core_fault_injection_store,
		.fault_injection_show = bpu_core_fault_injection_show,
#endif
	},
};

/**
 * @NO{S04E02C02I}
 * @brief Linux module init function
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
static int32_t __init bpu_core_init(void)
{
	int32_t ret;

	bpu_core_hp_init();
	ret = platform_driver_register(&bpu_core_platform_driver);
	if (ret != 0) {
		bpu_pr_err("BPU Core driver register failed\n");
	}

	return ret;
}

/**
 * @NO{S04E02C02I}
 * @brief Linux module exit function
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit bpu_core_exit(void)
{
	platform_driver_unregister(&bpu_core_platform_driver);
	bpu_core_hp_exit();
}

module_init(bpu_core_init);
module_exit(bpu_core_exit);
MODULE_DESCRIPTION("Driver for Horizon BPU Process Core");
MODULE_AUTHOR("Zhang Guoying<guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");
#endif

#ifdef __QNX__
#define PATH_NAME_LEN 32
#ifdef ENABLE_QNX_SMMU
static struct smmu_client *g_bpu_smmu = NULL;
#endif


static void *bpu_core_irq_thread(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct bpu_core *core = (struct bpu_core *)data;
	int32_t id;
	int32_t ret;
	struct sched_param param = {0};

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	id = InterruptAttachThread(core->irq, _NTO_INTR_FLAGS_NO_UNMASK);
	if (id == -1) {
		bpu_pr_err("Failed to InterruptAttachThread of irq:%d", core->irq);
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	core->irq = id;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	InterruptMask(0, core->irq);

	param.sched_priority = 200;
	(void)sched_setscheduler(0, SCHED_FIFO, &param);

	for (;;) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		ret = InterruptWait(_NTO_INTR_WAIT_FLAGS_UNMASK | _NTO_INTR_WAIT_FLAGS_FAST, NULL);
		if (ret == -1) {
			bpu_pr_err("InterruptWait error, rc:%d", ret);
			break;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		bpu_core_irq_handler(core->irq, (void *)core);
	}

	return NULL;
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops ioctl callback
 *
 * @param[in] filp: file pointer of the VFS framework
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
static int bpu_core_ioctl_qnx(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	uint16_t d_size = 0;
	int ret;

	if(ocb->reserved == NULL)
		return 0;

	ret = iofunc_devctl_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (ret != _RESMGR_DEFAULT) {
		bpu_pr_err("iofunc devctrl failed\n");
		return ret;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (IOCGROUP(msg->i.dcmd) != BPU_IOC_MAGIC)
		return -ENOTTY;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = bpu_core_ioctl(buser, (uint32_t)msg->i.dcmd, (uint64_t)_DEVCTL_DATA(msg->i));
	d_size = (uint16_t)msg->i.nbytes;
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = d_size;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}


/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops read callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[out] buf: buffer pointer to put read data
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to read
 *
 * @return the VFS read callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_poll(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	uint32_t mask = 0;
	osal_pr_debug("bpu_core_poll\n");
	if(ocb->reserved == NULL)
		return 0;
	osal_mutex_lock(&buser->m_lock);

	if (osal_fifo_len(&buser->done_task_fifo)) {
		mask |= (uint32_t)_NOTIFY_COND_INPUT;
	}

	osal_mutex_unlock(&buser->m_lock);
	osal_pr_debug("bpu_core_poll mask %lx\n", mask);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	return iofunc_notify(ctp, msg, buser->notify, mask, NULL, NULL);
}

/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops read callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[out] buf: buffer pointer to put read data
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to read
 *
 * @return the VFS read callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = (struct bpu_core *)buser->host;
	char *buf;
	int32_t ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	size_t len = msg->i.nbytes;
	osal_pr_debug("bpu_core_read\n");
	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		bpu_pr_err("iofunc_read_verify failed\n");
		return ret;
	}
	osal_pr_debug("nbytes %d\n",len);
	buf = (char *)msg;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	// len = len / (sizeof(struct user_bpu_task));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = bpu_read_with_user(core, buser, buf, len);
	if (ret < 0) {
		bpu_pr_err("bpu core read %lu bytes failed\n", len);
		return -EIO;
	} else {
		//os_mutex_unlock(&log->mutex);
		_IO_SET_READ_NBYTES(ctp, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		return _RESMGR_PTR(ctp, buf, ret);
	}
}
/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops write callback
 *
 * @param[in] filp: file pointer of the VFS framework
 * @param[in] buf: write data pointer
 * @param[in] len: max read data len
 * @param[in] f_pos: pos to write
 *
 * @return the VFS write callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_core *core = (struct bpu_core *)buser->host;
	char *buf;
	int status;
	size_t nbytes;

	if ((status = iofunc_write_verify(ctp, msg, ocb, NULL)) != EOK)
		return (status);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((msg->i.xtype & (uint32_t)_IO_XTYPE_MASK) != _IO_XTYPE_NONE)
		return(ENOSYS);

	/* Extract the length of the client's message. */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	nbytes = _IO_WRITE_GET_NBYTES(msg);

	/* Filter out malicious write requests that attempt to write more
	data than they provide in the message. */
	if(nbytes > (size_t)ctp->info.srcmsglen - (size_t)ctp->offset - sizeof(io_write_t)) {
		return EBADMSG;
	}

	/* set up the number of bytes (returned by client's write()) */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	_IO_SET_WRITE_NBYTES (ctp, nbytes);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	buf = (char *) osal_malloc(nbytes + 1u);
	if (buf == NULL)
		return(-ENOMEM);

	/*
	 *  Read the data from the sender's message.
	 *  We're not assuming that all of the data fit into the
	 *  resource manager library's receive buffer.
	 */
	resmgr_msgget(ctp, buf, nbytes, sizeof(msg->i));


	status = bpu_write_with_user(core, buser, buf, nbytes);
	if (status != (int)nbytes) {
		bpu_pr_err("%s %ld bytes not fully wrote!\n", __func__, nbytes);
	}
	osal_free(buf);

	return (_RESMGR_NPARTS (0));

}
/**
 * @NO{S04E02C02I}
 * @brief  bpu core deivce fops open callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS open callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_open(resmgr_context_t *ctp, io_open_t *msg,
			RESMGR_HANDLE_T *handle, void *extra)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct qnx_osdev *osdev = container_of(handle, struct qnx_osdev, iofunc_attr);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core *core = container_of(osdev, struct bpu_core, osdev);
	struct bpu_user *buser;
	iofunc_ocb_t *ocb = NULL;
	int32_t ret;


	ThreadCtl(_NTO_TCTL_IO_PRIV, NULL);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		bpu_pr_err("%s:alloc ocb mem failed\n", __func__);
		return -ENOMEM;
	}
	iofunc_attr_lock(&core->osdev.iofunc_attr);
	ret = iofunc_ocb_attach(ctp, msg, ocb, &core->osdev.iofunc_attr, NULL);
	iofunc_attr_unlock(&core->osdev.iofunc_attr);
	if (ret != 0) {
		osal_free(ocb);
		bpu_pr_err("attach ocb failed\n");
		return ret;
	}


	osal_mutex_lock(&core->m_lock);
	ret = bpu_core_check_to_open(core);
	if (ret != 0) {
		osal_mutex_unlock(&core->m_lock);
		return ret;
	}

	buser = bpu_core_create_user(core, ctp);
	if (buser == NULL) {
		osal_mutex_unlock(&core->m_lock);
		return -ENOMEM;
	}
	ocb->reserved = (void *)buser;

	buser->is_alive = 1;
	buser->running_task_num = 0;

	osal_atomic_inc(&core->open_counter);
	osal_mutex_unlock(&core->m_lock);

	osal_pr_debug("bpu_core_open success\n");
	return 0;
}
/**
 * @NO{S04E02C02I}
 * @brief bpu core deivce fops release callback
 *
 * @param[in] inode: inode pointer of the VFS framework
 * @param[in] filp: file pointer of the VFS framework
 *
 * @return the VFS release callback return
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_user *buser = (struct bpu_user *)ocb->reserved;
	struct bpu_core *core;
	uint64_t flags;
	int32_t i;

	if (buser == NULL) {
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	core = (struct bpu_core *)buser->host;
	osal_pr_debug("bpu_core_release \n");
	bpu_core_wait_user_tasks(core, buser);
	osal_mutex_lock(&core->m_lock);

	for (i = 0; i < (int32_t)BUFCNT_NUM; i++) {
		if (core->bufcnt_infos[i].user_id == buser->id) {
			core->bufcnt_infos[i].user_id = 0;
		}
	}

	osal_mutex_unlock(&core->m_lock);

	osal_mutex_lock(&core->m_lock);
	osal_atomic_dec(&core->open_counter);

	bpu_core_release_fw_mem(core);

	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	bpu_core_discard_user(buser);
	ocb->reserved = NULL;
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);
	osal_mutex_unlock(&core->m_lock);
	iofunc_attr_lock(&core->osdev.iofunc_attr);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock(&core->osdev.iofunc_attr);
	/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
	free(ocb);
	return 0;
}

static int32_t bpu_core_irq_init(struct bpu_core *core)
{
	int32_t ret = 0;
	pthread_t pth_bpu;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	pthread_attr_t bpu_core_irq_attr;
	pthread_attr_init(&bpu_core_irq_attr);
	(void)pthread_attr_setstacksize(&bpu_core_irq_attr, 32 * 1024);
	ret = pthread_create(&pth_bpu, &bpu_core_irq_attr, bpu_core_irq_thread, core);
#else
	ret = pthread_create(&pth_bpu, NULL, bpu_core_irq_thread, core);
#endif
	if (ret != 0) {
		bpu_pr_err("Create bpu thread error\n");
		return -1;
	}
	(void)pthread_setname_np(pth_bpu, "bpu_core_irq_thread");
	pthread_join(pth_bpu, NULL);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	InterruptMask(0, core->irq);

	return 0;
}

/**
 * @brief alloc misc device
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
static int32_t bpu_core_create_resmgr(struct bpu_core *core)
{
	char pathname[PATH_NAME_LEN];
	int32_t ret = 0;
	int core_id = 0;
	static pthread_attr_t pthread_default_attr;

	ThreadCtl(_NTO_TCTL_IO, NULL);
	core->osdev.dpp = dispatch_create();
	if (core->osdev.dpp == NULL) {
		bpu_pr_err("Unable to allocate dispatch handle\n");
		return -ENOMEM;
	}

	memset(&core->osdev.resmgr_attr, 0, sizeof(core->osdev.resmgr_attr));
	core->osdev.resmgr_attr.nparts_max = 1;
	core->osdev.resmgr_attr.msg_max_size = 2048;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &core->osdev.connect_funcs,
					_RESMGR_IO_NFUNCS, &core->osdev.io_funcs);
	core->osdev.connect_funcs.open = bpu_core_open;
	core->osdev.io_funcs.devctl = bpu_core_ioctl_qnx;
	core->osdev.io_funcs.notify = bpu_core_poll;
	core->osdev.io_funcs.close_ocb = bpu_core_release;
	core->osdev.io_funcs.read = bpu_core_read;
	core->osdev.io_funcs.write = bpu_core_write;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	iofunc_attr_init(&core->osdev.iofunc_attr, S_IFNAM | 0666, NULL, NULL);
	core->osdev.iofunc_attr.nbytes = 2048;
	// core->osdev.iofunc_attr.reserved = ;

	ret = snprintf(pathname, PATH_NAME_LEN, "/dev/bpu_core%d", core_id);
	if (ret <= 0) {
		bpu_pr_err("%s create failed\n", pathname);
		return ret;
	}

	core->osdev.link_id = resmgr_attach(core->osdev.dpp, &core->osdev.resmgr_attr, pathname, _FTYPE_ANY, 0,
				&core->osdev.connect_funcs, &core->osdev.io_funcs, &core->osdev.iofunc_attr);
	if (core->osdev.link_id < 0) {
		dispatch_destroy(core->osdev.dpp);
		bpu_pr_err("Unable to attach %s.\n", pathname);
		return -ENODEV;
	}
	init_default_attr(&pthread_default_attr);
	ret = pthread_create(&core->osdev.io_thd, &pthread_default_attr, bpu_device_io_thread, core);
	if (ret != 0) {
		bpu_pr_err("failed to create io thread for %s \n", pathname);
		return ret;
	}
	(void)pthread_setname_np(core->osdev.io_thd, "bpu_device_io_thread");

	return 0;
}

#ifdef ENABLE_QNX_SMMU
static int32_t bpu_smmu_client_create()
{
	#define J6E_BPU_HP_BASE		0x28100000
	#define J6E_BPU_HP_SIZE		0x6000
	#define J6E_BPU_VM0_BASE	0x28108000
	#define J6E_BPU_VM0_SIZE	0x1000
	#define J6E_BPU_RESERVED_PADDR	0x9A000000
	#define J6E_BPU_RESERVED_VADDR	0x9A000000
	#define J6E_BPU_RESERVED_LEN	0x6000000
	int ret = 0;
	uint64_t bpu_smmu_client_dev_info[][2] = {
#ifdef ENABLE_QNX_SMMU_HP
		{J6E_BPU_HP_BASE, J6E_BPU_HP_SIZE},
#endif
		{J6E_BPU_VM0_BASE, J6E_BPU_VM0_SIZE},
	};
#ifdef ENABLE_QNX_SMMU_HP
	struct smmu_fixed_map_entry bpu_fixed_entry[1] = {
		[0] = {
			.fixed_vaddr = J6E_BPU_RESERVED_VADDR,
			.fixed_paddr = J6E_BPU_RESERVED_PADDR,
			.mapping_len = J6E_BPU_RESERVED_LEN
		}
	};
#endif

#ifdef ENABLE_QNX_SMMU_STATIC_MAPPING
	struct smmu_fixed_map_entry bpu_fixed_entry_static[] = {
		{
			.fixed_vaddr = 0x40000000,
			.fixed_paddr = 0x800000000,
			.mapping_len = 0x60000000,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = 0xC0000000,
			.fixed_paddr = 0xC80000000,
			.mapping_len = 0x60000000,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = 0xE0000000,
			.fixed_paddr = 0x400000000,
			.mapping_len = 0x60000000,
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
	};

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	g_bpu_smmu = smmu_client_create(bpu_smmu_client_dev_info, \
			sizeof(bpu_smmu_client_dev_info) / sizeof(bpu_smmu_client_dev_info[0]),
			HOBOT_SMMU_STATIC_MAPPING);
	if (IS_ERR((void *)g_bpu_smmu)) {
		osal_pr_info("%s: bpu smmu client create failed.\n", __func__);
		return -EFAULT;
	}
	ret = g_bpu_smmu->smmu_fixed_map(g_bpu_smmu, bpu_fixed_entry_static, sizeof(bpu_fixed_entry_static)/ sizeof(bpu_fixed_entry_static[0]));
	if (ret < 0) {
		osal_pr_err("%s: bpu smmu fixed map failed, %d.\n", __func__, ret);
		smmu_client_destroy(g_bpu_smmu);
		return -EFAULT;
	}
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	g_bpu_smmu = smmu_client_create(bpu_smmu_client_dev_info, \
			sizeof(bpu_smmu_client_dev_info) / sizeof(bpu_smmu_client_dev_info[0]),
			HOBOT_SMMU_DYNAMIC_MAPPING);
	if (IS_ERR((void *)g_bpu_smmu)) {
		osal_pr_info("%s: bpu smmu client create failed.\n", __func__);
		return -EFAULT;
	}
#endif

#ifdef ENABLE_QNX_SMMU_HP
	ret = g_bpu_smmu->smmu_fixed_map(g_bpu_smmu, bpu_fixed_entry, 1);
#endif
	return ret;
}

struct smmu_client * bpu_get_smmu_handle(void)
{
	if (g_bpu_smmu == NULL) {
		if (bpu_smmu_client_create()) {
			return NULL;
		}
	}
	return g_bpu_smmu;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
int32_t bpu_smmu_client_register(struct device *dev)
{
	if(dev->iommu == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		dev->iommu = (struct dev_iommu *)osal_kzalloc(sizeof(struct dev_iommu), 0);
		if (dev->iommu == NULL) {
			osal_pr_err(" %s no memory left\n", __func__);
			return -1;
		}
	}

	dev->iommu->priv = bpu_get_smmu_handle();
	if (dev->iommu->priv == NULL) {
		osal_pr_err(" %s no smmu handle found\n", __func__);
		return -1;
	}

	return 0;
}

static int32_t bpu_smmu_client_unregister(struct device *dev)
{
	struct smmu_client *p_bpu_smmu_client;

	if(dev->iommu != NULL) {
		if (dev->iommu->priv != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			p_bpu_smmu_client = (struct smmu_client *)dev->iommu->priv;
			smmu_client_destroy(p_bpu_smmu_client);
		}
		osal_kfree(dev->iommu);
	}

	return 0;
}
#endif
/**
 * @NO{S04E02C02I}
 * @brief Linux driver probe function
 *
 * @param[in] pdev: bpu core platform device pointer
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
static int32_t bpu_core_probe(struct platform_device *pdev)
{
	struct bpu_core *core;
	struct bpu_core_mem *log_mem;
	int32_t ret;

	osal_pr_info(" %s pdev->name:%s, node_name:%s\n", __func__, pdev->name, pdev->dev.of_node->name);
	core = bpu_core_dev_alloc();
	if (core == NULL) {
		return -ENOMEM;
	}
	core->dev = &pdev->dev;
	dev_set_drvdata(&pdev->dev, core);

	log_mem = &core->log_mem;

#ifdef ENABLE_QNX_SMMU

	ret = bpu_smmu_client_register(core->dev);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core register smmu client failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}
#endif

	ret = bpu_core_parse_dts(pdev, core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core parse dts failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_pm_ctrl(core, 1, 1);
	if (ret != 0) {
		bpu_dev_err(core, "BPU Core PM enable failed when probe!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_mem_alloc(core, LOG_MEM_SIZE, log_mem);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core log mem alloc failed[0x%x]\n", LOG_MEM_SIZE);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_bpu_dev_free;
	}

	ret = bpu_core_create_resmgr(core);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_log_mem_free;
	}

	ret = bpu_core_create_sys(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core registe sys failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_log_mem_free;
	}

	ret = bpu_core_msg_init(core); //proc
	if (ret != 0) {
		bpu_dev_err(core,"BPU proc msg create fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_discard_sys;
	}

	ret = bpu_core_dvfs_register(core, NULL);
	if (ret != 0) {
		osal_pr_warn("BPU core dvfs register fail\n");
	}

	ret = bpu_core_register(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core registe failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_unregister_dvfs;
	}

	bpu_core_hw_inst_data_init(core);

	ret = bpu_ipc_probe();
	if (ret) {
		bpu_dev_err(core, "no bpu ipc channel find\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unregister_core;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	core->powman = hb_powman_register(core->dev, "bpu", HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 100U, &bpu_pm_ops);
	if (core->powman == NULL) {
		bpu_dev_err(core, "bpu powman register failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		goto err_unregister_core;
	}
#endif

	osal_pr_debug("bpu_core_init success\n");
	return 0;

err_unregister_core:
	bpu_core_unregister(core);
err_unregister_dvfs:
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
err_discard_sys:
	bpu_core_discard_sys(core);
err_log_mem_free:
	(void)bpu_core_mem_free(core, log_mem);
#ifdef ENABLE_QNX_SMMU
	bpu_smmu_client_unregister(core->dev);
#endif
err_bpu_dev_free:
	osal_free((void *)core->run_task_buf);
	osal_kfree((void *)core);

	return -1;
}

/**
 * @NO{S04E02C02I}
 * @brief Linux driver remove function
 *
 * @param[in] pdev: bpu core platform device pointer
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
static int32_t bpu_core_exit(struct bpu_core *core)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	hb_powman_unregister(core->powman);
#endif
	//bpu_core_irq_deinit(pdev, core);
	bpu_core_unregister(core);
	bpu_core_dvfs_unregister(core);
	bpu_core_msg_deinit(core);
	bpu_core_discard_sys(core);
//	bpu_core_free_misc_dev(core);
	bpu_core_free_fifos(core);
	(void)bpu_core_mem_free(core, &core->log_mem);
	(void)bpu_core_pm_ctrl(core, 1, 0);
	osal_free((void *)core->run_task_buf);
	osal_kfree((void *)core);

	return 0;
}

/**
 * @NO{S04E02C02I}
 * @brief Qnx init function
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
static struct bpu_core *bpu_core_init(void)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device("bpu", "hobot,hobot-bpu", bpu_core_probe);
	if (pdev == NULL) {
		bpu_pr_err("Can not find bpu device\n");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	return (struct bpu_core *)dev_get_drvdata(&pdev->dev);
}

void *bpu_core_thread(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	sem_t *sem = (sem_t *)arg;
	struct bpu_core *core;
	int ret;

	sem_wait(sem);
	core = bpu_core_init();
	if (core == NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
		bpu_pr_err("bpu core Init Failed, ret %llx\n", (uint64_t)core);
		return NULL;
	}

	ret = bpu_hw_io_init();
	if (ret != 0) {
		bpu_pr_err("bpu hw Init Failed, ret %x\n", ret);
		return NULL;
	}

	ret = bpu_core_irq_init(core);
	if (ret != 0) {
		bpu_dev_err(core, "BPU core irq init failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS] ## violation reason SYSSW_V_15.1_01
		return NULL;
	}
	bpu_pr_err("bpu_core_thread destory.\n");
	bpu_hw_io_exit();
	bpu_core_exit(core);
	return NULL;
}

#endif
