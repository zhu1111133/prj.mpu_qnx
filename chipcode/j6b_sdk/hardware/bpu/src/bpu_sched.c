/**
 * @file bpu_sched.c
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu: " fmt

#include "bpu.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"

/* Use for diagnose report payload code */
#define DIAG_ID	203

#define DEFAULT_SCHED_SEED (2u)
#define STATE_SHIFT		(32u)

static uint8_t bpu_recovery_work_inited = 0u;
static struct workqueue_struct *bpu_recovery_workqueue;
static struct work_struct bpu_recovery_work;
static struct bpu_core *recovery_core;

/**
 * @NO{S04E02C01I}
 * @brief Dynamic adjustment BPU schedule seed, BPU schedule seed
 * 			use for ratio or other schedule strategy
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_sched_seed_update(void)
{
	struct bpu_core *tmp_core;
	int32_t run_task_num = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		run_task_num += tmp_core->running_task_num;
	}

	if (run_task_num > 0) {
		if (g_bpu->sched_seed < (uint32_t)HZ) {
			g_bpu->sched_seed++;
		}
		if (g_bpu->sched_seed > (uint32_t)HZ) {
			g_bpu->sched_seed = HZ;
		}
	} else {
		g_bpu->sched_seed = DEFAULT_SCHED_SEED;
	}
}
EXPORT_SYMBOL(bpu_sched_seed_update);

/**
 * @brief reset bpu hardware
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
static void hw_io_reset_and_recover(struct bpu_core *core)
{
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.reset!= NULL) {
			(void)core->hw_io->ops.reset(&core->inst);

			if (bpu_core_process_recover(core) != 0) {
				bpu_dev_err(core, "BPU core%d recover failed\n", core->index);
			}
		}
	}
}

/**
 * @brief get bpu update state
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
static void hw_io_update_state(struct bpu_core *core)
{
	uint64_t flags;

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd!= NULL) {
			(void)core->hw_io->ops.cmd(&core->inst, (uint32_t)UPDATE_STATE, 0);
		}
	}
	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);
}

/**
 * @brief get bpu work state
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
static int32_t hw_io_work_state(struct bpu_core *core)
{
	if (core->hw_io->ops.cmd(&core->inst, (uint32_t)WORK_STATE, 0) > 0) {
		(void)core->hw_io->ops.cmd(&core->inst, (uint32_t)UPDATE_STATE, 0);
		return -1;
	}

	return 0;
}

/**
 * @brief check hw_io work state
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
static int32_t check_hw_io_work_state(struct bpu_core *core)
{
	int32_t ret = -1;
	uint64_t flags;

	osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);

	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd != NULL) {
			ret = hw_io_work_state(core);
		}
	}

	osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);

	return ret;
}

/**
 * @brief the workqueue for recovey bpu core
 *
 * @param[in] work: work struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_recovery_work_func(struct work_struct *work)
{
	struct bpu_core *core = recovery_core;
	osal_spinlock_t *core_spin_lock;
	uint64_t flags;

	if (core == NULL) {
		return;
	}

	core_spin_lock = &core->spin_lock;

	osal_mutex_lock(&core->m_lock);
	if (core->hw_enabled <= 0u) {
		osal_mutex_unlock(&core->m_lock);
		return;
	}

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	(void)bpu_core_pend_on(core);
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	hw_io_reset_and_recover(core);

	core->last_err_point = bpu_get_time_point();

	osal_spin_lock_irqsave(core_spin_lock, &flags);
	(void)bpu_core_pend_off(core);
	osal_spin_unlock_irqrestore(core_spin_lock, &flags);

	hw_io_update_state(core);

	osal_mutex_unlock(&core->m_lock);
}

/**
 * @NO{S04E02C01I}
 * @brief to recovery bpu core
 *
 * @param[in] core: the bpu core struct pointer
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_sched_recover_core(struct bpu_core *core)
{
	uint64_t flags;

	if (core == NULL) {
		return -ENODEV;
	}

	if ((bpu_get_time_point() < core->last_err_point + (u64)NSEC_PER_SEC * 4u)
			&& (core->last_err_point != 0u)) {
		core->last_err_point = bpu_get_time_point();
		return -EINVAL;
	}

	if (core->hw_enabled > 0u) {
		osal_spin_lock_irqsave(&core->hw_io_spin_lock, &flags);
		if (core->hw_io != NULL) {
			if (core->hw_io->ops.cmd != NULL) {
				(void)core->hw_io->ops.cmd(&core->inst, (uint32_t)TERMINATE_RUN, 0);
			}
		}
		osal_spin_unlock_irqrestore(&core->hw_io_spin_lock, &flags);
	}

	recovery_core = core;
	osal_spin_lock_irqsave(&g_bpu->sched_spin_lock, &flags);
	if (bpu_recovery_work_inited > 0u) {
		queue_work(bpu_recovery_workqueue, &bpu_recovery_work);
	} else {
		osal_spin_unlock_irqrestore(&g_bpu->sched_spin_lock, &flags);
		return -ENODEV;
	}
	osal_spin_unlock_irqrestore(&g_bpu->sched_spin_lock, &flags);

	return 0;
}
EXPORT_SYMBOL(bpu_sched_recover_core);

/**
 * @NO{S04E02C01I}
 * @brief to recovery bpu core use core index
 *
 * @param[in] index: the bpu core index
 *
 * @retval <0: failure
 * @retval =0: success
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_sched_recover_core_index(int32_t index)
{
	struct bpu_core *tmp_core;
	int32_t ret;

	if (index < 0) {
		return -EINVAL;
	}

	if (g_bpu == NULL) {
		return -ENODEV;
	}

	osal_spin_lock(&g_bpu->spin_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		if (tmp_core->inst.index == index) {
			ret = bpu_sched_recover_core(tmp_core);
			osal_spin_unlock(&g_bpu->spin_lock);
			return ret;
		}
	}
	osal_spin_unlock(&g_bpu->spin_lock);

	return -ENODEV;
}
EXPORT_SYMBOL(bpu_sched_recover_core_index);

/**
 * @brief schedule bpu core tasklet
 *
 * @param[in] bpu_dev: bpu struct pointer
 * @param[in] tmp_core: bpu core struct pointer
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
static void sched_check_to_core(const struct bpu *bpu_dev, struct bpu_core *tmp_core)
{
	uint64_t tmp_done_hw_id;
	bpu_core_hw_inst_t *inst = &tmp_core->inst;
	uint64_t uint64_max_val = (uint64_t)-1;

	tmp_done_hw_id = (uint64_max_val << STATE_SHIFT);
	if (osal_fifo_is_full(&tmp_core->done_hw_ids)) {
		osal_fifo_skip_n(&tmp_core->done_hw_ids, (uint32_t)sizeof(tmp_done_hw_id));
	}
	osal_fifo_in(&tmp_core->done_hw_ids, &tmp_done_hw_id, (uint32_t)sizeof(tmp_done_hw_id));
	tasklet_schedule(&tmp_core->tasklet);

	bpu_extra_ops_report(inst, 0, uint64_max_val, 2);
}

/**
 * @brief check bpu cores to check if hung
 *
 * @param[in] bpu: bpu framework pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_sched_check_to_core(const struct bpu *bpu_dev)
{
	struct bpu_core *tmp_core;

	if (bpu_dev == NULL) {
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &bpu_dev->core_list, list) {
		if (tmp_core->hw_enabled == 0u) {
			continue;
		}

		if (check_hw_io_work_state(tmp_core) != 0) {
			continue;
		}

		if (bpu_sched_recover_core(tmp_core) != 0) {
			/* when found bpu hung, report to user */
			sched_check_to_core(bpu_dev, tmp_core);
		}
	}
}

/**
 * @brief worker for bpu framework to reset bpu status
 *
 * @param[in] t: linux timer pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static osal_timer_fn_ret_t bpu_sched_worker(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu *bpu_ptr = (struct bpu *)data;
	uint32_t tmp_reset_count;
	int32_t ret;

	if (bpu_ptr == NULL) {
		bpu_pr_err("No bpu to sched!\n");
		return OSAL_TIMER_NORESTART;
	}

	bpu_ptr->stat_reset_count++;
	tmp_reset_count = (uint32_t)HZ / bpu_ptr->sched_seed;
	if (bpu_ptr->stat_reset_count >= tmp_reset_count) {
		ret = bpu_stat_reset(bpu_ptr);
		if (ret != 0) {
			bpu_pr_err("Bpu stat reset failed!\n");
		}

		/* judge wether bpu core dead, if dead, reset and recovery */
		bpu_sched_check_to_core(bpu_ptr);

		bpu_ptr->stat_reset_count = 0;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = osal_timer_restart(&bpu_ptr->sched_timer, bpu_ptr->sched_seed * (1000UL / (uint32_t)HZ) * 1000UL);

	if (bpu_ptr->sched_seed < (uint32_t)HZ) {
		bpu_ptr->sched_seed++;
	}
	if (bpu_ptr->sched_seed > (uint32_t)HZ) {
		bpu_ptr->sched_seed = HZ;
	}

	return (osal_timer_fn_ret_t)ret;
}

/**
 * @brief to start bpu sched worker
 *
 * @param[in] bpu: bpu framework pointer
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
int32_t bpu_sched_start(struct bpu *bpu_dev)
{
	uint64_t flags;

	if (bpu_dev == NULL) {
		return -EINVAL;
	}

	bpu_recovery_workqueue = alloc_workqueue("bpu_recovery_workqueue", 0, 0);
	INIT_WORK(&bpu_recovery_work, bpu_recovery_work_func);
	osal_spin_lock_irqsave(&bpu_dev->sched_spin_lock, &flags);
	osal_timer_init(&bpu_dev->sched_timer, bpu_sched_worker, bpu_dev);
	bpu_dev->sched_seed = HZ;
	bpu_dev->stat_reset_count = 0;

	osal_timer_start(&bpu_dev->sched_timer, DEFAULT_SCHED_SEED * (1000UL / (unsigned long)HZ) * 1000UL);
	bpu_recovery_work_inited = 1u;
	osal_spin_unlock_irqrestore(&bpu_dev->sched_spin_lock, &flags);

	return 0;
}

/**
 * @brief stop the bpu sched worker
 *
 * @param[in] bpu: bpu framework pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_sched_stop(struct bpu *bpu_dev)
{
	int32_t ret;
	uint64_t flags;

	if (bpu_dev == NULL) {
		return;
	}

	osal_spin_lock_irqsave(&bpu_dev->sched_spin_lock, &flags);
	bpu_recovery_work_inited = 0u;
	ret = osal_timer_stop(&bpu_dev->sched_timer);
	osal_spin_unlock_irqrestore(&bpu_dev->sched_spin_lock, &flags);
	destroy_workqueue(bpu_recovery_workqueue);
	if (ret == 0) {
		osal_pr_debug("del no sched timer\n");
	}
}

MODULE_DESCRIPTION("BPU and Cores sched for process");
MODULE_AUTHOR("Zhang Guoying <guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");
