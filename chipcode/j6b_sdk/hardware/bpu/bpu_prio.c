/**
 * @file bpu_prio.c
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

#include "bpu_prio.h"
#include "bpu_ctrl.h"

/* Use for diagnose report payload code */
#define DIAG_ID	202

/*
 * Provide bpu priority method, some soc can support
 * limited hardware priority, the other not support
 * hardware priority.
 * bpu prio try to support software priority and queue tasks.
 */

/**
 * @brief schedule bpu prio tasks from fifo
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] tmp_prio_node: bpu prio node struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void prio_sched_from_fifo(struct bpu_core *core,
					struct bpu_prio *prio,
					struct bpu_prio_node *tmp_prio_node)
{
	int32_t ret;
	uint64_t flags;
	osal_spinlock_t *prio_lock = &prio->spin_lock;
	struct user_bpu_task *info;
	struct bpu_task *residue_bpu_task = &tmp_prio_node->residue_bpu_task;

	osal_spin_lock_irqsave(prio_lock, &flags);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = osal_fifo_out(&tmp_prio_node->buf_task_fifo, residue_bpu_task,
				(uint32_t)sizeof(*residue_bpu_task));
	osal_spin_unlock_irqrestore(prio_lock, &flags);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	if (ret < sizeof(*residue_bpu_task)) {
		return;
	}

	ret = bpu_write_task_to_core(core, residue_bpu_task, 0);
	if (ret < 0) {
		ret = 0;
	}

	info = &residue_bpu_task->info;
	tmp_prio_node->left_slice_num = (int32_t)info->slice_num - ret;
	if (tmp_prio_node->left_slice_num < 0) {
		tmp_prio_node->left_slice_num = 0;
	}

	if (ret > 0) {
		bpu_prio_trig_out(prio);
	}
}

/**
 * @brief update bpu prio buffered time
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] prio_node: bpu prio node struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void update_prio_buffered_time(struct bpu_prio *prio,
					struct bpu_prio_node *prio_node)
{
	uint64_t flags;

	if (prio_node->left_slice_num == 0) {
		osal_spin_lock_irqsave(&prio->spin_lock, &flags);
		if (prio_node->buffered_time >= prio_node->residue_bpu_task.info.process_time) {
			prio_node->buffered_time -= prio_node->residue_bpu_task.info.process_time;
		} else {
			prio_node->buffered_time = 0;
		}
		osal_spin_unlock_irqrestore(&prio->spin_lock, &flags);
	}
}

/**
 * @brief schedule bpu prio tasks to core
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_prio_sched(struct bpu_prio *prio)
{
	struct bpu_prio_node *tmp_prio_node;
	struct bpu_core *core;
	int32_t ret, i;

	core = prio->bind_core;

	for (i = (int32_t)prio->level_num - 1; i >= 0; i--) {
		tmp_prio_node = &prio->prios[i];
		if (tmp_prio_node->left_slice_num > 0) {
			ret = bpu_write_task_to_core(core,
					&tmp_prio_node->residue_bpu_task,
					tmp_prio_node->residue_bpu_task.info.slice_num
					- (uint32_t)tmp_prio_node->left_slice_num);
			if (ret >= 0) {
				tmp_prio_node->left_slice_num -= ret;
			}
		} else {
			if (osal_fifo_len(&tmp_prio_node->buf_task_fifo) == 0u) {
				if (i == 0) {
					/* no task left in all prio list */
					osal_complete(&prio->no_task_comp);
				}
				continue;
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
			prio_sched_from_fifo(core, prio, tmp_prio_node);
		}
		update_prio_buffered_time(prio, tmp_prio_node);
		break;
	}
}

/**
 * @brief bpu prio task tasklet for setting buffer task to core
 *
 * @param[in] data: to store bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_prio_tasklet(unsigned long data)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	struct bpu_prio *prio = (struct bpu_prio *)data;
	struct bpu_core *core;
	int32_t running_task_num = 0;
	uint64_t flags;

	if (prio == NULL) {
		return;
	}

	if (prio->inited == 0u) {
		return;
	}

	core = prio->bind_core;

	if (core == NULL) {
		bpu_pr_err("BPU Prio has not bind bpu core\n");
		return;
	}

	if (core->inst.task_buf_limit > 0) {
		running_task_num = core->running_task_num;

		if (running_task_num >= core->inst.task_buf_limit) {
			return;
		}
	}

	osal_spin_lock_irqsave(&prio->seq_spin_lock, &flags);
	bpu_prio_sched(prio);
	osal_spin_unlock_irqrestore(&prio->seq_spin_lock, &flags);
}

/**
 * @brief shedule task from delay time
 *
 * @param[in] t: timer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static osal_timer_fn_ret_t bpu_prio_delay_trig_worker(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct bpu_prio *bprio = (struct bpu_prio *)data;

	bpu_prio_trig_out(bprio);

	return OSAL_TIMER_NORESTART;
}

/**
 * @brief init locks in bpu prio
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void prio_lock_init(struct bpu_prio *prio)
{
	osal_mutex_init(&prio->m_lock);
	osal_spin_init(&prio->spin_lock);
	osal_spin_init(&prio->seq_spin_lock);
	osal_complete_init(&prio->no_task_comp);
}

/**
 * @brief clean fifos in bpu prio
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] i: prios number
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void prio_mem_fifo_clean(struct bpu_prio *prio, uint32_t i)
{
	uint32_t j;

	for (j = 0; j < i; j++) {
		osal_free(prio->prios[i].bpu_task_fifo_buf);
	}
}

/**
 * @brief alloc prio_nodes and task buf used by bpu prio
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] prio: bpu prio struct pointer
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
static int32_t prio_mem_alloc(struct bpu_core *core, struct bpu_prio *prio)
{
	uint32_t i;
	uint32_t level = prio->level_num;
	struct bpu_prio_node *pnode;
	struct bpu_prio_node *prio_nodes;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	prio_nodes = (struct bpu_prio_node *)osal_kzalloc(sizeof(struct bpu_prio_node) * level, OSAL_KMALLOC_KERNEL);
	prio->prios = prio_nodes;
	if (prio_nodes == NULL) {
		bpu_dev_err(core, "Create bpu prio container failed!!\n");
		return -1;
	}

	for (i = 0u; i < level; i++) {
		pnode = &prio_nodes[i];
		pnode->bpu_task_fifo_buf =
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
			osal_malloc(roundup_pow_of_two(MAX_HW_FIFO_CAP / (i + 1u))
					* sizeof(struct bpu_task));
		if (pnode->bpu_task_fifo_buf == NULL) {
			prio_mem_fifo_clean(prio, i);

			osal_kfree((void *)prio_nodes);
			prio->prios = NULL;
			bpu_dev_err(core, "Create bpu prio container buf failed!!\n");
			return -1;
		}

		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		osal_fifo_init(&pnode->buf_task_fifo, pnode->bpu_task_fifo_buf,
					roundup_pow_of_two(MAX_HW_FIFO_CAP / (i + 1u)) * sizeof(struct bpu_task));

		pnode->level = (uint32_t)i;
		pnode->left_slice_num = 0;
	}

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief init software priority strategy for bpu core
 * init software priority strategy which will bind to bpu core
 * to buffer and sort set prio tasks
 *
 * @param[in] core: the bpu core of the prio bind
 * @param[in] levels: bpu prio level
 *
 * @retval !=NULL: valid bpu prio struct pointer
 * @retval =NULL: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct bpu_prio *bpu_prio_init(struct bpu_core *core, uint32_t levels)
{
	struct bpu_prio *prio;

	if (core == NULL) {
		bpu_pr_err("BPU Prio init for invalid BPU Core\n");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	prio = (struct bpu_prio *)osal_kzalloc(sizeof(struct bpu_prio), OSAL_KMALLOC_KERNEL);
	if (prio == NULL) {
		bpu_dev_err(core, "Create bpu prio failed!!\n");
		return NULL;
	}

	prio_lock_init(prio);
	prio->bind_core = core;
	prio->level_num = levels;

	if (prio_mem_alloc(core, prio) != 0) {
		osal_kfree((void *)prio);
		return NULL;
	}

	osal_timer_init(&prio->delay_trig_timer, bpu_prio_delay_trig_worker, (void *)prio);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	tasklet_init(&prio->tasklet, bpu_prio_tasklet, (unsigned long)prio);

	prio->plug_in = 1;
	prio->inited = 1;

	return prio;
}
EXPORT_SYMBOL(bpu_prio_init);

/**
 * @brief clean task fifo in bpu prio
 *
 * @param[in] prio_node: bpu prio node struct pointer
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
static void prio_clear_fifo(struct bpu_prio_node *prio_node)
{
	int32_t ret;
	struct bpu_task tmp_bpu_task;

	while (!osal_fifo_is_empty(&prio_node->buf_task_fifo)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		ret = osal_fifo_out(&prio_node->buf_task_fifo, &tmp_bpu_task, (uint32_t)sizeof(tmp_bpu_task));
		if (ret < sizeof(tmp_bpu_task)) {
			continue;
		}
		bpu_task_clear(&tmp_bpu_task);
	}
	osal_free(prio_node->bpu_task_fifo_buf);
}

/**
 * @brief clean bpu prio memory
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void prio_mem_free(struct bpu_prio *prio)
{
	uint32_t i;

	for (i = 0u; i < prio->level_num; i++) {
		prio_clear_fifo(&prio->prios[i]);
	}

	osal_kfree((void *)prio->prios);
	prio->prios = NULL;
}

/**
 * @NO{S04E02C01I}
 * @brief exit software priority strategy
 * when bpu priority not need, should be exited
 *
 * @param[in] prio: the bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_prio_exit(struct bpu_prio *prio)
{
	if(prio == NULL) {
		return;
	}

	osal_mutex_lock(&prio->m_lock);
	tasklet_kill(&prio->tasklet);

	(void)osal_timer_stop(&prio->delay_trig_timer);
	(void)osal_timer_destroy(&prio->delay_trig_timer);
	prio->plug_in = 0;
	prio->inited = 0;

	prio_mem_free(prio);

	osal_mutex_unlock(&prio->m_lock);
	osal_kfree((void *)prio);
}
EXPORT_SYMBOL(bpu_prio_exit);

/**
 * @brief put bpu task in prio fifo
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] task: bpu task struct pointer
 * @param[in] level: priority level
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
static int32_t prio_in(struct bpu_prio *prio, const struct bpu_task *task, uint32_t level)
{
	uint64_t flags;
	int32_t ret;

	if (prio->inited == 0u) {
		return -EINVAL;
	}

	if (osal_fifo_avail(&prio->prios[level].buf_task_fifo) < (uint32_t)sizeof(*task)) {
		return -EBUSY;
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS] ## violation reason SYSSW_V_2.1_01
	osal_spin_lock_irqsave(&prio->spin_lock, &flags);
	prio->prios[level].buffered_time += task->info.process_time;
	osal_spin_unlock_irqrestore(&prio->spin_lock, &flags);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	ret = osal_fifo_in(&prio->prios[level].buf_task_fifo, (void *)task, (uint32_t)sizeof(*task));
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	if (ret < sizeof(*task)) {
		return -EBUSY;
	}

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief push bpu task task to software priority strategy
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] bpu_task: bpu task struct pointer
 *
 * @retval <0: success
 * @retval =0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_prio_in(struct bpu_prio *prio, const struct bpu_task *task)
{
	uint64_t flags;
	uint32_t level;
	int32_t ret;

	if (prio == NULL) {
		return -EINVAL;
	}

	level = task->info.priority;

	if (level >= prio->level_num) {
		level = prio->level_num - 1u;
	}

	osal_mutex_lock(&prio->m_lock);

	ret = prio_in(prio, task, level);
	if (ret != 0) {
		osal_spin_lock_irqsave(&prio->spin_lock, &flags);
		if (prio->prios[level].buffered_time >= task->info.process_time) {
			prio->prios[level].buffered_time -= task->info.process_time;
		} else {
			prio->prios[level].buffered_time = 0;
		}
		osal_spin_unlock_irqrestore(&prio->spin_lock, &flags);
	}

	if (prio->bind_core->inst.hw_prio_en == 0) {
		bpu_prio_trig_out(prio);
	} else {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
		bpu_prio_tasklet((unsigned long)prio);
	}
	osal_mutex_unlock(&prio->m_lock);

	return ret;
}
EXPORT_SYMBOL(bpu_prio_in);

/**
 * @NO{S04E02C01I}
 * @brief trigger software priority strategy to dispatch task
 * 		when triggered, priority strategy will choose optimal
 * 		task and try to set to bpu core hardware.
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_prio_trig_out(struct bpu_prio *prio)
{
	if (prio == NULL) {
		return;
	}

	if (prio->inited == 0u) {
		return;
	}
	tasklet_schedule(&prio->tasklet);
}
EXPORT_SYMBOL(bpu_prio_trig_out);

/**
 * @NO{S04E02C01I}
 * @brief trigger out in a delay
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] ms: delay time in ms
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_prio_delay_trig_out(struct bpu_prio *prio, uint32_t ms)
{
	if (ms == 0u) {
		return bpu_prio_trig_out(prio);
	}

	if (prio == NULL) {
		return;
	}

	if (prio->inited == 0u) {
		return;
	}
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	osal_timer_start(&prio->delay_trig_timer, ((uint64_t)ms * 1000U));
}
EXPORT_SYMBOL(bpu_prio_delay_trig_out);

/**
 * @brief get the bpu prio buffered task number
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @return the task number which the prio buffered
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t bpu_prio_left_task_num(struct bpu_prio *prio)
{
	uint32_t left_num = 0u;
	uint32_t slice_task_left_num = 0u;
	uint32_t i;

	if (prio == NULL) {
		return 0;
	}

	if (prio->inited == 0u) {
		return 0;
	}

	osal_mutex_lock(&prio->m_lock);
	for (i = 0u; i < prio->level_num; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		left_num += (osal_fifo_len(&prio->prios[i].buf_task_fifo) / sizeof(struct bpu_task));
		if (prio->prios[i].left_slice_num > 0) {
			slice_task_left_num += 1u;
		}
	}
	osal_mutex_unlock(&prio->m_lock);

	return left_num + slice_task_left_num;
}

/**
 * @brief check if bpu prio in is bind(plug in) to bpu core
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @return if bpu prio plug in
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool bpu_prio_is_plug_in(const struct bpu_prio *prio)
{
	if (prio == NULL) {
		return false;
	}

	if (prio->inited == 0u) {
		return false;
	}

	if (prio->plug_in > 0u) {
		return true;
	}

	return false;
}

/**
 * @NO{S04E02C01I}
 * @brief make software priority strategy inline
 *		when prio init, default prio inline
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_prio_plug_in(struct bpu_prio *prio)
{
	if (prio == NULL) {
		return;
	}

	if (prio->inited == 0u) {
		return;
	}

	prio->plug_in = 1u;
}
EXPORT_SYMBOL(bpu_prio_plug_in);

/**
 * @NO{S04E02C01I}
 * @brief make software priority strategy offline
 *		when make prio offline, bpu task can't push
 *		to priority strategy
 *
 * @param[in] prio: bpu prio struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_prio_plug_out(struct bpu_prio *prio)
{
	if (prio == NULL) {
		return;
	}

	if (prio->inited == 0u) {
		return;
	}

	prio->plug_in = 0u;
}
EXPORT_SYMBOL(bpu_prio_plug_out);

/**
 * @NO{S04E02C01I}
 * @brief try to wait all task in prio to be processed
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] jiffes: wait timeout jiffes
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
int32_t bpu_prio_wait_empty(struct bpu_prio *prio, int32_t jiffes)
{
	uint32_t left_num;

	if (prio == NULL) {
		return 0;
	}

	if (prio->inited == 0u) {
		return 0;
	}

	left_num = bpu_prio_left_task_num(prio);
	if (left_num > 0u) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if(osal_complete_wait_uninterruptible_timeout(&prio->no_task_comp, (uint64_t)jiffes) == 0) {
			/* timeout, may need wait again*/
			return -EAGAIN;
		}
	}

	return 0;
}
EXPORT_SYMBOL(bpu_prio_wait_empty);

/**
 * @brief try to wait all task in prio to be processed
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] jiffes: wait timeout jiffes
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
static uint32_t get_real_prio_level(struct bpu_prio *prio, struct bpu_task *task)
{
	uint32_t prio_level;

	prio_level = task->info.priority;
	if (prio_level > prio->level_num) {
		prio_level = prio->level_num;
	}

	return prio_level;
}

/**
 * @brief cancel residue bpu task
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] tmp_prio_node: bpu prio node struct pointer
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
static int32_t residue_task_cancel(struct bpu_prio *prio,
				struct bpu_prio_node *tmp_prio_node, struct bpu_task *task)
{
	if (tmp_prio_node->left_slice_num > 0) {
		if (tmp_prio_node->residue_bpu_task.info.id == task->info.id) {
			tmp_prio_node->residue_bpu_task.info.user_id = 0;
			return 1;
		}
	}

	return 0;
}

/**
 * @brief cancel bpu tasks in prio fifo
 *
 * @param[in] prio: bpu prio struct pointer
 * @param[in] tmp_prio_node: bpu prio node struct pointer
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
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t buf_fifo_task_cancel(struct bpu_prio *prio,
				struct bpu_prio_node *tmp_prio_node, struct bpu_task *task)
{
	int32_t ret;
	uint64_t flags;
	struct bpu_task tmp_bpu_task;
	int32_t cancel_num = 0;
	struct bpu_core *core = prio->bind_core;
	osal_fifo_t tmp_task_fifo;;

	if (osal_fifo_len(&tmp_prio_node->buf_task_fifo) == 0u) {
		return 0;
	}

	osal_spin_lock_irqsave(&prio->spin_lock, &flags);
	(void)memcpy((void *)&tmp_task_fifo, (void *)&tmp_prio_node->buf_task_fifo,
			sizeof(tmp_task_fifo));

	osal_fifo_reset(&tmp_prio_node->buf_task_fifo);
	osal_spin_unlock_irqrestore(&prio->spin_lock, &flags);

	while (osal_fifo_len(&tmp_task_fifo) > 0u) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_fifo_out(&tmp_task_fifo, &tmp_bpu_task, sizeof(tmp_bpu_task));
		if (ret < sizeof(tmp_bpu_task)) {
			bpu_dev_err(core,
					"Get bpu task to cancel from prio fifo in BPU Core%d\n",
					core->index);
			continue;
		}

		if (tmp_bpu_task.info.id == task->info.id) {
			cancel_num++;
			if (tmp_prio_node->buffered_time >= tmp_bpu_task.info.process_time) {
				tmp_prio_node->buffered_time -= tmp_bpu_task.info.process_time;
			}
			bpu_task_clear(&tmp_bpu_task);
			continue;
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS] ## violation reason SYSSW_V_9.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_fifo_in(&tmp_prio_node->buf_task_fifo, &tmp_bpu_task, sizeof(tmp_bpu_task));
		if (ret < sizeof(tmp_bpu_task)) {
			bpu_dev_err(core,
					"Put bpu task to cancel from prio fifo in BPU Core%d\n",
					core->index);
		}
	}

	return cancel_num;
}

/**
 * @NO{S04E02C01I}
 * @brief cancel bpu tasks in prio fifo with priority level
 *
 * @param[in] prio: bpu prio struct pointer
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
int32_t bpu_prio_task_cancel(struct bpu_prio *prio, struct bpu_task *task)
{
	struct bpu_prio_node *tmp_prio_node;
	uint32_t tmp_prio_level;
	int32_t cancel_num;

	if ((prio == NULL) || (task == NULL)) {
		return -EINVAL;
	}

	if (prio->inited == 0u) {
		return 0;
	}

	tmp_prio_level = get_real_prio_level(prio, task);

	osal_mutex_lock(&prio->m_lock);

	tmp_prio_node = &prio->prios[tmp_prio_level];

	/* cancel residue firstly */
	cancel_num = residue_task_cancel(prio, tmp_prio_node, task);
	if (cancel_num <= 0) {
		cancel_num = buf_fifo_task_cancel(prio, tmp_prio_node, task);
	}

	bpu_prio_trig_out(prio);
	osal_mutex_unlock(&prio->m_lock);
	/* FIXME: if cancel success, report task cancel done */

	return cancel_num;
}
EXPORT_SYMBOL(bpu_prio_task_cancel);
