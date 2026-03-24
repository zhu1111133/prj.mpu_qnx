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
	int32_t ret = 0;
	int32_t i;
	struct bpu_task *task;
	uint64_t flags, task_id;
	osal_spinlock_t *core_spin_lock;

	core_spin_lock = &core->spin_lock;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < BPU_MAX_ID_NUM; i++) {
		task = &core->run_task_buf[i];
		osal_spin_lock_irqsave(core_spin_lock, &flags);
		task_id = task->info.id;
		if (task_id != 0u) {
			osal_spin_unlock_irqrestore(core_spin_lock, &flags);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			if (osal_complete_wait_uninterruptible_timeout(&task->done_comp, 200ULL) == 0) {
				osal_pr_info("wait for task %lld incomplete\n", task_id);
			}
		} else {
			osal_spin_unlock_irqrestore(core_spin_lock, &flags);
		}
	}
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.reset!= NULL) {
#ifdef __linux__
			disable_irq(core->irq);
			synchronize_irq(core->irq);
#else
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
			InterruptMask(0, core->irq);
#endif
			ret = core->hw_io->ops.reset(&core->inst);
			if (ret < 0) {
				bpu_dev_err(core, "BPU core%d recover but reset failed\n", core->index);
#ifdef __linux__
				enable_irq(core->irq);
#else
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
				InterruptUnmask(0, core->irq);
#endif
				return;
			}
#ifdef __linux__
				enable_irq(core->irq);
#else
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_02
				InterruptUnmask(0, core->irq);
#endif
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
	if (core->hw_io->ops.cmd(&core->inst, (uint32_t)WORK_STATE, 0) != 0) {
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void bpu_recovery_work_func(struct work_struct *work)
{
	struct bpu_core *core = recovery_core;
	osal_spinlock_t *core_spin_lock;
	uint64_t flags;
	uint32_t log_len = 0;
	uint8_t *log_buf = NULL;
	uint32_t i, log_space_size = 0x100000;

	if (core == NULL) {
		return;
	}

	core_spin_lock = &core->spin_lock;

	/* Delay for last log transfer and save*/
	osal_mutex_lock(&core->m_lock);
	if (core->hw_enabled <= 0u) {
		osal_mutex_unlock(&core->m_lock);
		return;
	}

	/* transfer and save bpu last log before recvoery */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	log_buf = osal_malloc(log_space_size);
	if (log_buf != NULL) {
		osal_pr_info("BPU Core(%d) last log start...\n", core->index);
		do {
			memset(log_buf, 0, log_space_size);
			osal_msleep(100);
			log_len = bpu_msg_read((char*)log_buf, log_space_size, core->log_mem.addr);
			if (log_len > 0u) {
				for (i = 0u; i < log_len; i += 512u){
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
					osal_pr_info("%.*s\n", min(log_len - i, 512), &log_buf[i]);
				}
			}
		} while(log_len > 0u);
		osal_pr_info("BPU Core(%d) last log end\n", core->index);
		osal_free(log_buf);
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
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
 * @NO{S04E02C01I}
 * @brief Get bpu core firmware heartbeat timestamp by index
 *
 * @param[in] index: the bpu core index
 *
 * @retval >0: timestamp
 * @retval =0: invalid timestamp
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
uint64_t bpu_fw_heartbeat_timestamp(int32_t index)
{
	struct bpu_core *tmp_core;
	uint64_t tmp_timestamp = 0;
	int32_t ret;

	if (index < 0) {
		return 0;
	}

	if (g_bpu == NULL) {
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		if (tmp_core->inst.index == index) {
			if (tmp_core->hw_enabled > 0u) {
				if (tmp_core->hw_io->ops.cmd != NULL) {
					//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
					ret = tmp_core->hw_io->ops.cmd(&tmp_core->inst, (uint32_t)FW_HEARTBEAT_TIME, (uint64_t)&tmp_timestamp);
					if (ret <= 0) {
						tmp_timestamp = 0;
					}
				}
			}
		}
	}

	return tmp_timestamp;
}
EXPORT_SYMBOL(bpu_fw_heartbeat_timestamp);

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
	if (osal_fifo_avail(&tmp_core->done_hw_ids) < sizeof((uint32_t)sizeof(tmp_done_hw_id))) {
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
	//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	struct bpu *bpu = (struct bpu *)data;
	uint32_t tmp_reset_count;
	int32_t ret;

	if (bpu == NULL) {
		bpu_pr_err("No bpu to sched!\n");
		return OSAL_TIMER_NORESTART;
	}

	bpu->stat_reset_count++;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS] ## violation reason SYSSW_V_5.7_01
	tmp_reset_count = (uint32_t)HZ / bpu->sched_seed;
	if (bpu->stat_reset_count >= tmp_reset_count) {
		ret = bpu_stat_reset(bpu);
		if (ret != 0) {
			bpu_pr_err("Bpu stat reset failed!\n");
		}

		/* judge wether bpu core dead, if dead, reset and recovery */
		bpu_sched_check_to_core(bpu);

		bpu->stat_reset_count = 0;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = osal_timer_restart(&bpu->sched_timer, bpu->sched_seed * (1000UL / (uint32_t)HZ) * 1000UL);

	if (bpu->sched_seed < (uint32_t)HZ) {
		bpu->sched_seed++;
	}
	if (bpu->sched_seed > (uint32_t)HZ) {
		bpu->sched_seed = HZ;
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
	osal_spin_unlock_irqrestore(&bpu_dev->sched_spin_lock, &flags);
	ret = osal_timer_stop(&bpu_dev->sched_timer);
	(void)osal_timer_destroy(&bpu_dev->sched_timer);
	destroy_workqueue(bpu_recovery_workqueue);
	if (ret == 0) {
		osal_pr_debug("del no sched timer\n");
	}
}

MODULE_DESCRIPTION("BPU and Cores sched for process");
MODULE_AUTHOR("Zhang Guoying <guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");
