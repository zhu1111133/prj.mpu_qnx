/**
 * @file bpu_stat.c
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "bpu-stat: " fmt
#include "bpu.h"
#include "bpu_core.h"
#include "bpu_osdep.h"

/* Use for diagnose report payload code */
#define DIAG_ID	204

#define P_RESET_COEF	(16u)

/**
 * @brief caculate time interval
 *
 * @param[in] p_old: old timestamp
 * @param[in] p_new: new timestamp
 *
 * @return the timerstamp interval
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t time_interval(const uint64_t p_old, const uint64_t p_new)
{
	return p_new - p_old;
}

/**
 * @NO{S04E02C01I}
 * @brief get now timestamp
 *
 * @return the now timerstamp value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t bpu_get_time_point(void)
{
	uint64_t tmp_point;

	tmp_point = (uint64_t)osal_time_get_ns();

	return tmp_point;
}
EXPORT_SYMBOL(bpu_get_time_point);

/**
 * @brief update core buffered time
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task struct pointer
 * @param[in] prio: priority number
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void update_core_buffered_time(struct bpu_core *core, struct bpu_task *task, uint32_t prio)
{
	/* update the bpu core bufferd running time */
	if (core->buffered_time[prio] >= task->info.process_time) {
		core->buffered_time[prio] -= task->info.process_time;
		bpu_core_bufferd_time_notify(core, prio, core->buffered_time[prio]);
	} else {
		core->buffered_time[prio] = 0;
		bpu_core_bufferd_time_notify(core, prio, 0);
	}
}

/**
 * @brief get bpu task run timr
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task: bpu task struct pointer
 *
 * @return task run time
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t get_task_run_time(struct bpu_core *core, struct bpu_task *task)
{
	uint64_t start_point;
	uint64_t run_time;

	/* update for start point for interval calc */
	if (task->start_point < core->last_done_point) {
		start_point = (uint64_t)core->last_done_point;
	} else {
		start_point = (uint64_t)task->start_point;
	}

	if (start_point >= (uint64_t)core->p_start_point) {
		run_time = time_interval(start_point, (uint64_t)task->end_point);
	} else {
		run_time = time_interval((uint64_t)core->p_start_point, (uint64_t)task->end_point);
	}

	return run_time;
}

/**
 * @brief update core run time
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] task_time: bpu task run time
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void update_core_run_time(struct bpu_core *core, uint64_t task_time)
{
	core->p_run_time += task_time;

	/* update the global slowest time */
	if (task_time > g_bpu->slow_task_time) {
		g_bpu->slow_task_time = task_time;
	}
}

/**
 * @brief update task group run time
 *
 * @param[in] task: bpu task struct pointer
 * @param[in] task_time: bpu task run time
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void update_task_group_run_time(struct bpu_task *task, uint64_t task_time)
{
	struct bpu_task_group *tgroup;

	osal_spin_lock(&g_bpu->group_spin_lock);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tgroup, &g_bpu->group_list, list) {
		if (tgroup->id == task->g_id) {
			tgroup->p_run_time += task_time;
		}
	}
	osal_spin_unlock(&g_bpu->group_spin_lock);
}

/**
 * @brief update bpu user run time
 *
 * @param[in] core: bpu task struct pointer
 * @param[in] task: bpu task struct pointer
 * @param[in] task_time: bpu task run time
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void update_user_run_time(struct bpu_core *core,
				struct bpu_task *task, uint64_t task_time)
{
	struct bpu_user *buser;

	osal_spin_lock(&g_bpu->user_spin_lock);
	buser = bpu_get_user(task, &core->user_list);
	if (buser != NULL) {
		buser->p_run_time += task_time;
	}


	/* to trigger group check */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry(buser, &g_bpu->user_list, list) {
		buser->update = 1;
#if __linux__
		osal_wake_up(&buser->poll_wait);
#elif __QNX__
		os_poll_wait_wake((os_poll_wait_t *)&buser->notify);
#endif

	}

	osal_spin_unlock(&g_bpu->user_spin_lock);
}

/**
 * @NO{S04E02C01I}
 * @brief update the bpu core statistic by bpu task task, bpu time
 * statistics mainly trigger by task event
 *
 * @param[in] core: bpu core struct pointer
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
void bpu_core_update(struct bpu_core *core, struct bpu_task *task)
{
	uint64_t task_time;
	uint64_t flags;
	uint32_t prio;

	if ((core == NULL) || (task == NULL)) {
		return;
	}

	prio = BPU_CORE_TASK_PRIO(core, task->hw_id);

	osal_spin_lock_irqsave(&core->spin_lock, &flags);

	task->end_point = (ktime_t)bpu_get_time_point();
	task->info.process_time = time_interval((uint64_t)task->start_point, (uint64_t)task->end_point);

	update_core_buffered_time(core, task, prio);
	task_time = get_task_run_time(core, task);
	update_core_run_time(core, task_time);
	update_task_group_run_time(task, task_time);
	update_user_run_time(core, task, task_time);

	core->last_done_point = task->end_point;

	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);
}
EXPORT_SYMBOL(bpu_core_update);

/**
 * @brief reset the bpu core statistic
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
static int32_t bpu_core_stat_reset(struct bpu_core *core)
{
	uint64_t start_point;
	struct bpu_user *tmp_user;
	uint64_t task_time;
	uint64_t flags;
	uint64_t user_flags;
	osal_spinlock_t *user_lock, *core_lock;
	ktime_t p_start_point;

	if (core == NULL) {
		return -EINVAL;
	}
	core_lock= &core->spin_lock;

	osal_spin_lock_irqsave(core_lock, &flags);

	start_point = bpu_get_time_point();
	core->p_run_time /= P_RESET_COEF;

	/* reset the core user p_run_time */
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	osal_list_for_each_entry(tmp_user, &core->user_list, list) {
		user_lock = &tmp_user->spin_lock;
		osal_spin_lock_irqsave(user_lock, &user_flags);
		tmp_user->p_run_time /= P_RESET_COEF;
		osal_spin_unlock_irqrestore(user_lock, &user_flags);
	}

	/* use last reset interval coefficient */
	p_start_point = core->p_start_point;
	if (p_start_point / NSEC_PER_SEC != 0) {
		task_time = start_point - (time_interval((uint64_t)p_start_point, start_point) / P_RESET_COEF);
		core->p_start_point = (ktime_t)task_time;
	} else {
		core->p_start_point = (ktime_t)start_point;
	}

	osal_spin_unlock_irqrestore(core_lock, &flags);

	return 0;
}

/**
 * @brief reset task group run time
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void reset_task_group_run_time(struct bpu *bpu_dev)
{
	struct bpu_task_group *tgroup;

	osal_spin_lock(&bpu_dev->group_spin_lock);

	/* reset the bpu group p_run_time */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tgroup, &bpu_dev->group_list, list) {
		osal_spin_lock(&tgroup->spin_lock);
		tgroup->p_run_time /= P_RESET_COEF;
		osal_spin_unlock(&tgroup->spin_lock);
	}
	osal_spin_unlock(&bpu_dev->group_spin_lock);
}

/**
 * @brief reset bpu user run time
 *
 * @param[in] bpu_dev: bpu struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void reset_user_run_time(struct bpu *bpu_dev)
{
	struct bpu_user *buser;

	osal_spin_lock(&bpu_dev->user_spin_lock);
	/* reset the bpu user p_run_time */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(buser, &bpu_dev->user_list, list) {
		osal_spin_lock(&buser->spin_lock);
		buser->p_run_time /= P_RESET_COEF;
		osal_spin_unlock(&buser->spin_lock);
	}
	osal_spin_unlock(&bpu_dev->user_spin_lock);
}

/**
 * @brief reset all bpu statistic
 *
 * @param[in] bpu: bpu framework struct pointer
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
int32_t bpu_stat_reset(struct bpu *bpu_dev)
{
	struct bpu_core *core;
	uint64_t flags;
	int32_t ret;

	/* reset the global slowest time in reset period */
	bpu_dev->slow_task_time = 0u;
	/* reset the bpu core */
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	osal_list_for_each_entry(core, &bpu_dev->core_list, list) {
		ret = bpu_core_stat_reset(core);
		if (ret != 0) {
			bpu_dev_err(core, "bpu core[%d] stat reset failed\n", core->index);
			return ret;
		}
	}

	osal_spin_lock_irqsave(&bpu_dev->spin_lock, &flags);
	reset_task_group_run_time(bpu_dev);
	reset_user_run_time(bpu_dev);
	osal_spin_unlock_irqrestore(&bpu_dev->spin_lock, &flags);

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief get process ratio of bpu core
 *
 * @param[in] core: bpu core struct pointer
 *
 * @return bpu core run ratio
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t bpu_core_ratio(struct bpu_core *core)
{
	uint64_t tmp_point;
	uint64_t pass_time;
	uint64_t flags;
	uint64_t ratio;

	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	tmp_point = bpu_get_time_point();

	pass_time = time_interval((uint64_t)core->p_start_point, tmp_point);
	if (core->p_run_time > pass_time) {
		core->p_run_time = pass_time;
	}

	ratio = core->p_run_time * PERSENT / pass_time;
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);

	core->ratio = (uint32_t)ratio;

	return (uint32_t)ratio;
}
EXPORT_SYMBOL(bpu_core_ratio);

/**
 * @brief get process ratio of bpu group
 *
 * @param[in] group: bpu group struct pointer
 *
 * @return bpu group run ratio
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t bpu_task_group_ratio(struct bpu_task_group *group)
{
	uint64_t tmp_point;
	struct bpu_core *tmp_core;
	uint64_t pass_time = 0;
	uint64_t flags;
	uint64_t ratio = 0;

	if (group == NULL) {
		return 0;
	}

	osal_spin_lock_irqsave(&group->spin_lock, &flags);
	tmp_point = bpu_get_time_point();
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		if (bpu_core_is_online(tmp_core)) {
			pass_time += time_interval((uint64_t)tmp_core->p_start_point, tmp_point);
		}
	}

	if (pass_time != 0u) {
		if (group->p_run_time > pass_time) {
			group->p_run_time = pass_time;
		}

		ratio = group->p_run_time * PERSENT / pass_time;
	}
	osal_spin_unlock_irqrestore(&group->spin_lock, &flags);

	return (uint32_t)ratio;
}

/**
 * @brief get process ratio of bpu user
 *
 * @param[in] user: bpu user struct pointer
 *
 * @return bpu user run ratio
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t bpu_user_ratio(struct bpu_user *buser)
{
	uint64_t tmp_point;
	struct bpu_core *tmp_core;
	uint64_t pass_time = 0;
	uint64_t flags;
	uint64_t ratio = 0u;

	if (buser == NULL) {
		return 0;
	}

	osal_spin_lock_irqsave(&buser->spin_lock, &flags);
	tmp_point = bpu_get_time_point();
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
		if (bpu_core_is_online(tmp_core)) {
			pass_time += time_interval((uint64_t)tmp_core->p_start_point, tmp_point);
		}
	}

	if (pass_time != 0u) {
		if (buser->p_run_time > pass_time) {
			buser->p_run_time = pass_time;
		}

		ratio = buser->p_run_time * PERSENT / pass_time;
	}
	osal_spin_unlock_irqrestore(&buser->spin_lock, &flags);

	return (uint32_t)ratio;
}

/**
 * @NO{S04E02C01I}
 * @brief get process ratio of bpu framework
 *
 * @param[in] bpu: bpu framework struct pointer
 *
 * @return bpu run ratio
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t bpu_ratio(struct bpu *bpu_dev)
{
	struct bpu_core *tmp_core;
	uint32_t ratio = 0u;
	uint32_t core_num = 0u;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry(tmp_core, &bpu_dev->core_list, list) {
		if (bpu_core_is_online(tmp_core)) {
			ratio += bpu_core_ratio(tmp_core);
			core_num++;
		}
	}
	if (core_num == 0u) {
		return 0;
	}

	bpu_dev->ratio = ratio / core_num;

	return bpu_dev->ratio;
}
EXPORT_SYMBOL(bpu_ratio);

/**
 * @brief check whether task_run_time matches the specified task
 *
 * @param[in] core: bpu task struct pointer
 * @param[in] task_run_time: runtime task pointer
 * @param[in] tmp_bpu_task: bpu task struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t task_is_matched(struct bpu_core *core,
							struct bpu_task_run_time *task_run_time,
							struct bpu_task *tmp_bpu_task)
{
	int32_t ret = -1;
	uint64_t flags;
	struct bpu_user *tmp_user;
	uint32_t user_id = (uint32_t)osal_get_pid();

	osal_spin_lock_irqsave(&g_bpu->user_spin_lock, &flags);
	tmp_user = bpu_get_user(tmp_bpu_task, &core->user_list);
	if (tmp_user == NULL) {
		osal_spin_unlock_irqrestore(&g_bpu->user_spin_lock, &flags);
		return -1;
	}

	if ((tmp_bpu_task->info.core_mask == task_run_time->core_mask)
			&& (user_id == (uint32_t)(tmp_user->id & USER_MASK))) {
		if ((tmp_bpu_task->info.id == task_run_time->id) || (task_run_time->id == 0u)) {
			ret = 0;
		}
	}
	osal_spin_unlock_irqrestore(&g_bpu->user_spin_lock, &flags);

	return ret;
}

/**
 * @brief find if task matches with task_run_time
 *
 * @param[in] core: bpu task struct pointer
 * @param[in] task_run_time: runtime task pointer
 * @param[in] tmp_bpu_task: bpu task struct pointer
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
static int32_t find_matched_task(struct bpu_core *core,
							struct bpu_task_run_time *task_run_time,
							struct bpu_task *tmp_bpu_task)
{
	int32_t ret;

	*tmp_bpu_task = core->run_task_buf[task_run_time->id];
	ret  = task_is_matched(core, task_run_time, tmp_bpu_task);
	if (ret == 0) {
		return 0;
	}

	return -1;
}

/**
 * @brief to check the task run time with check time pointer
 *
 * @param[in] core: to check bpu core struct pointer
 * @param[out] task_run_time: the space to place the task run time
 * @param[in] check_point: to timestamp to check
 *
 * @retval <0: failure
 * @retval =0: find no task
 * @retval >0: get the task time
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_check_task_run_time_from_core(struct bpu_core *core,
		struct bpu_task_run_time *task_run_time, uint64_t check_point)
{
	struct bpu_task tmp_bpu_task;
	uint64_t tmp_start_point;
	int32_t ret;

	osal_spin_lock(&core->spin_lock);

	ret = find_matched_task(core, task_run_time, &tmp_bpu_task);
	if (ret != 0) {
		task_run_time->run_time = 0u;
		ret = 0;
	} else {
		if (tmp_bpu_task.start_point < core->last_done_point) {
			tmp_start_point = (uint64_t)core->last_done_point;
		} else {
			tmp_start_point = (uint64_t)tmp_bpu_task.start_point;
		}

		task_run_time->run_time = (uint32_t)(time_interval(tmp_start_point, check_point) /
												(uint32_t)NSEC_PER_USEC);
		ret = 1;
	}

	osal_spin_unlock(&core->spin_lock);

	return ret;
}

/**
 * @NO{S04E02C01I}
 * @brief to check the task run time
 *
 * @param[in] core: to check bpu core struct pointer
 * @param[out] task_run_time: the space to place the task run time
 *
 * @retval <0: failure
 * @retval =0: find no task
 * @retval >0: get the task time
 *
 * @data_read g_bpu: global bpu struct pointer
 * @data_updated g_bpu: global bpu struct pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_check_task_run_time(struct bpu_core *core,
		struct bpu_task_run_time *task_run_time)
{
	uint64_t tmp_check_point;
	struct bpu_core *tmp_core;
	int32_t ret = 0;

	tmp_check_point = bpu_get_time_point();

	/* if not not specified core, check from all registered bpu cores*/
	if (core == NULL) {
		osal_spin_lock(&g_bpu->spin_lock);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_list_for_each_entry(tmp_core, &g_bpu->core_list, list) {
			ret = bpu_check_task_run_time_from_core(tmp_core, task_run_time, tmp_check_point);
			if (ret > 0) {
				break;
			}
		}
		osal_spin_unlock(&g_bpu->spin_lock);
	} else {
		ret = bpu_check_task_run_time_from_core(core, task_run_time, tmp_check_point);
	}

	return ret;
}
EXPORT_SYMBOL(bpu_check_task_run_time);

/**
 * @brief Get left buffered task estimate time of other vm which also run bpu core
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: priority level
 *
 * @return time value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t bpu_core_bufferd_time_get(struct bpu_core *core, uint32_t level)
{
	struct bpu_buf_time_info tmp_buf_info = {0};

	tmp_buf_info.prio = (uint8_t)level;

	osal_spin_lock(&core->hw_io_spin_lock);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd != NULL) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
			core->hw_io->ops.cmd(&core->inst, BUF_TIME_GT, (uint64_t)&tmp_buf_info);
		}
	}
	osal_spin_unlock(&core->hw_io_spin_lock);

	return tmp_buf_info.time;
}

/**
 * @brief get adjusted priority number
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: priority level
 *
 * @return new level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t get_adjusted_level(struct bpu_core *core, uint32_t level)
{
	uint32_t new_level = level;

	if (level > core->prio_sched->level_num) {
		if (core->prio_sched->level_num == 0u) {
			new_level = core->prio_sched->level_num ;
		} else {
			new_level = core->prio_sched->level_num - 1u;
		}
	}

	return new_level;
}

/**
 * @NO{S04E02C01I}
 * @brief Get all buffered task estimate time
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: priority level
 *
 * @return time value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t bpu_core_bufferd_time(struct bpu_core *core, uint32_t level)
{
	uint64_t task_time = 0;
	uint32_t hw_prio;
	uint64_t flags;
	uint32_t i;
	int32_t prio_num;
	uint32_t new_level;

	if (core == NULL) {
		return 0;
	}

	prio_num = BPU_CORE_PRIO_NUM(core);
	if (core->prio_sched != NULL) {
		new_level = get_adjusted_level(core, level);
	} else {
		new_level = (uint32_t)prio_num;
	}

	if (prio_num == 0){
		hw_prio = new_level;
	} else {
		if (new_level > ((uint32_t)prio_num - 1u)) {
			hw_prio = (uint32_t)prio_num - 1u;
		} else {
			hw_prio = new_level;
		}
	}
	// highest_prio = hw_prio;

	if (core->prio_sched != NULL) {
		for (i = new_level; i < core->prio_sched->level_num; i++) {
			task_time += core->prio_sched->prios[i].buffered_time;
		}
	}

	/* Accumulates all high priorities buffered */
	osal_spin_lock_irqsave(&core->spin_lock, &flags);
	for (i = hw_prio; i < (uint32_t)prio_num; i++) {
		task_time += core->buffered_time[i] + bpu_core_bufferd_time_get(core, i);;
	}
	osal_spin_unlock_irqrestore(&core->spin_lock, &flags);

	return task_time;
}
EXPORT_SYMBOL(bpu_core_bufferd_time);

/**
 * @NO{S04E02C01I}
 * @brief Report bpu core pending task estimate time to low
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: priority level
 * @param[in] time: time value
 *
 * @return time value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_bufferd_time_notify(struct bpu_core *core, uint32_t level, uint64_t time)
{
	struct bpu_buf_time_info tmp_buf_info;

	if (core == NULL) {
		return;
	}

	tmp_buf_info.prio = (uint8_t)level;
	tmp_buf_info.time = time;

	osal_spin_lock(&core->hw_io_spin_lock);
	if (core->hw_io != NULL) {
		if (core->hw_io->ops.cmd != NULL) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
			core->hw_io->ops.cmd(&core->inst, BUF_TIME_NT, (uint64_t)&tmp_buf_info);
		}
	}
	osal_spin_unlock(&core->hw_io_spin_lock);
}
EXPORT_SYMBOL(bpu_core_bufferd_time_notify);

/**
 * @NO{S04E02C01I}
 * @brief get the bpu core last done time
 *
 * @param[in] core: bpu core struct pointer
 *
 * @return the time stamp value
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
uint64_t bpu_core_last_done_time(struct bpu_core *core)
{
	if (core == NULL) {
		return 0;
	}

	return (uint64_t)core->last_done_point;
}
EXPORT_SYMBOL(bpu_core_last_done_time);


MODULE_DESCRIPTION("BPU and Cores statistics related realize");
MODULE_AUTHOR("Zhang Guoying <guoying.zhang@horizon.ai>");
MODULE_LICENSE("GPL v2");
