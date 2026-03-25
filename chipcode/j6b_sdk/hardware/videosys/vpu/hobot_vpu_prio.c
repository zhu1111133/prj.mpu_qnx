/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifdef __linux__
#include <linux/delay.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/sched/signal.h>
#include <linux/wait.h>
#include <linux/debugfs.h>
#include <linux/wait.h>
#endif
#include "hobot_vpu_utils.h"
#include "hobot_vpu_prio.h"
#include "hobot_vpu_reg.h"
#include "hobot_vpu_debug.h"

#define RT_TASK_PRIORITY		((int32_t)PRIO_31)
#define TIME_US_TO_NS			(1000UL)
#define TIME_MS_TO_NS			(1000000UL)
#define HW_PROCESS_COST_2160P		(1000U*TIME_MS_TO_NS*(3840U*2160U)/VPU_MAX_VENC_CAPACITY)
#define HW_PROCESS_COST_LIMIT		((uint64_t)MAX_CMD_IN_PROCESS*HW_PROCESS_COST_2160P - 1UL)
#define HW_PROCESS_COST_LARGE_RESOLUTION   (HW_PROCESS_COST_2160P/4U)	/* 1080P */
#define HW_PROCESS_COST_DEFAULT	(HW_PROCESS_COST_2160P/4U)
#define RT_TASK_LATENCY_EXPECT		(33U)	/* 33ms */
#define SW_PROCESS_COST_MAX		(11U)	/* 11ms */
/*
   user setting the expect latency ms of realtime task.
   Notes: it maybe inaccurate when multi realtime task exist.
*/
static uint32_t g_rt_task_latency_ms_expect = RT_TASK_LATENCY_EXPECT;
/* if the expect latency is too small, prio queue will fix it. */
static uint32_t g_rt_task_latency_ms_fix;
static void update_process_time_limit(hb_vpu_prio_queue_t *vpq);

static struct cmd_handle *cmd_handle_get(hb_vpu_prio_queue_t *vpq, int32_t inst)
{
	struct cmd_handle *handle = NULL;
	struct task_sched_context *task_ctx;
	task_ctx = &vpq->task_ctx[inst];
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	if (osal_list_empty(&task_ctx->cmd_pool)) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	handle = osal_list_first_entry(&task_ctx->cmd_pool, struct cmd_handle, list);
	osal_list_del(&handle->list);
	memset(&handle->info, 0, sizeof(struct cmd_info));
	handle->info.inst = task_ctx->inst_idx;
	handle->info.prio = task_ctx->static_prio;
	handle->info.seq_no = task_ctx->total_cmd[CMD_REQUEST];
	handle->info.slot_id = INVALID_CMD_SLOT_ID;
	handle->info.pts[CMD_REQUEST] = osal_time_get_ns();
	return handle;
}

static void cmd_handle_put(hb_vpu_prio_queue_t *vpq, struct cmd_handle *handle)
{
	struct task_sched_context *task_ctx;
	task_ctx = &vpq->task_ctx[handle->info.inst];
	memset(&handle->info, 0, sizeof(struct cmd_info));
	handle->info.slot_id = INVALID_CMD_SLOT_ID;
	osal_list_add_tail(&handle->list, &task_ctx->cmd_pool);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static bool cmd_handle_insert_process_slot(hb_vpu_prio_queue_t *vpq, struct cmd_handle *handle)
{
	int32_t slot_id = 0;
	struct task_sched_context *task_ctx;
	/* Notes: insert command only process slots empty. */
	if (vpq->process_slots_bitmap != 0UL) {
		return false;
	}
	task_ctx = &vpq->task_ctx[handle->info.inst];

	// Skip enqueue runable and schedule.
	task_ctx->total_cmd[CMD_REQUEST]++;
	handle->info.slot_id = slot_id;
	vpq->inst_in_process_slot[slot_id] = handle->info.inst;
	osal_set_bit((uint32_t)slot_id, &vpq->process_slots_bitmap);

	// Push the cmd to process list
	handle->info.pts[CMD_PROCESS] = osal_time_get_ns();
	handle->info.schedule_cost = handle->info.pts[CMD_PROCESS] - handle->info.pts[CMD_REQUEST];
	osal_list_add_tail(&handle->list, &vpq->process_cmds_list);
	vpq->remain_process_time += task_ctx->expect_hw_process_cost;
	task_ctx->total_cmd[CMD_PROCESS]++;
	VPU_DEBUG("Insert cmd(inst=[%02d], prio=%d, seq=%d, slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
		handle->info.inst, handle->info.prio, handle->info.seq_no, handle->info.slot_id,
		vpq->runable_cmds_count, vpq->process_slots_bitmap);
	return true;
}

static void cmd_handle_enqueue_runable(hb_vpu_prio_queue_t *vpq, struct cmd_handle *handle)
{
	struct task_sched_context *task_ctx;
	task_ctx = &vpq->task_ctx[handle->info.inst];
	if (task_ctx->type == (int32_t)TASK_TYPE_REALTIME) {
		osal_list_add_tail(&handle->list, &vpq->rt_runable_cmds_list);
	} else {
		osal_list_add_tail(&handle->list, &vpq->runable_cmds_list);
	}
	task_ctx->total_cmd[CMD_REQUEST]++;
	vpq->runable_cmds_count++;
	VPU_DEBUG("Queue cmd(inst=[%02d], prio=%d, seq=%d, slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
		handle->info.inst, handle->info.prio, handle->info.seq_no, handle->info.slot_id,
		vpq->runable_cmds_count, vpq->process_slots_bitmap);
}

static struct cmd_handle *cmd_handle_enqueue_find(hb_vpu_prio_queue_t *vpq, int32_t inst)
{
	struct task_sched_context *task_ctx;
	struct cmd_handle *handle, *tmp_next;
	osal_list_head_t *search_list;
	task_ctx = &vpq->task_ctx[inst];
	search_list = (task_ctx->type == (int32_t)TASK_TYPE_NORMAL)? &vpq->runable_cmds_list:&vpq->rt_runable_cmds_list;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(handle, tmp_next, search_list, list) {
		if (handle->info.inst == inst) {
			return handle;
		}
	}
	return NULL;
}

static void cmd_handle_enqueue_drop(hb_vpu_prio_queue_t *vpq, struct cmd_handle *handle)
{
	struct task_sched_context *task_ctx;
	task_ctx = &vpq->task_ctx[handle->info.inst];
	vpq->runable_cmds_count--;
	task_ctx->total_cmd[CMD_REQUEST]--;
	osal_list_del(&handle->list);
	cmd_handle_put(vpq, handle);
	VPU_DEBUG("Queue drop(inst=[%02d], prio=%d, seq=%d, slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
		handle->info.inst, handle->info.prio, handle->info.seq_no, handle->info.slot_id,
		vpq->runable_cmds_count, vpq->process_slots_bitmap);
}

static bool test_inst_in_process_slot(hb_vpu_prio_queue_t *vpq, int32_t inst, int32_t *slot)
{
	int32_t slot_id = 0;
	bool ret = false;
	for (slot_id = 0; slot_id < MAX_CMD_IN_PROCESS; slot_id++) {
		if (vpq->inst_in_process_slot[slot_id] == inst) {
			if (slot != NULL) {
				*slot = slot_id;
			}
			ret = true;
			break;
		}
	}
	return ret;
}

static bool test_cmd_interrupt_reason(uint32_t intr_reason)
{
	return ((intr_reason != 0U) && (intr_reason != (1U << INT_WAVE5_INIT_SEQ)) &&
			(intr_reason != (1U << INT_WAVE5_ENC_SET_PARAM)));
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t vpu_prio_finish_process_cmd(hb_vpu_dev_t *dev, int32_t inst, uint32_t intr_reason)
{
	bool found_cmd = false;
	struct cmd_handle *handle, *tmp_next;
	struct task_sched_context *task_ctx;
	struct cmd_info info;
	hb_vpu_prio_queue_t *vpq = NULL;
	if ((dev == NULL) || (dev->prio_queue == NULL)) {
		VPU_ERR("Invalid param.\n");
		return -EINVAL;
	}
	if (!test_cmd_interrupt_reason(intr_reason)) {
		return 0;
	}

	vpq = dev->prio_queue;
	osal_spin_lock(&vpq->vpq_lock);
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (vpq->dyn_state == PRIO_QUEUE_STATE_OFF) {
		osal_spin_unlock(&vpq->vpq_lock);
		return 0;
	} else if (!osal_test_bit((uint32_t)inst, &vpq->debounce_done_bitmap)) {
		task_ctx = &vpq->task_ctx[inst];
		task_ctx->debounce_old_cmd_cnt++;
		if (task_ctx->debounce_old_cmd_cnt > MAX_DEBOUNCE_OLD_COMMAND) {
			task_ctx->debounce_old_cmd_cnt = 0U;
			osal_set_bit((uint32_t)inst, &vpq->debounce_done_bitmap);
			VPU_DEBUG("vpq state: inst[%02d] running debounce done.\n", inst);
		}
	}

	task_ctx = &vpq->task_ctx[inst];
	/* Dequeue the cmd from process list */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(handle, tmp_next, &vpq->process_cmds_list, list) {
		if ((handle->info.inst == inst) &&
			(handle->info.slot_id != INVALID_CMD_SLOT_ID) && 
			(vpq->inst_in_process_slot[handle->info.slot_id] == inst)) {
			handle->info.pts[CMD_DONE] = osal_time_get_ns();
			handle->info.hw_process_cost = handle->info.pts[CMD_DONE] - handle->info.pts[CMD_PROCESS];
			task_ctx->total_cmd[CMD_DONE]++;
			//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
			info = handle->info;	// store the cmd info.
			osal_list_del(&handle->list);
			if (vpq->dyn_state == PRIO_QUEUE_STATE_SWITCH_OFF) {
				VPU_DEBUG("vpq state: doing switch off, remain process_slots=0x%llx.\n", vpq->process_slots_bitmap);
			}
			vpq->remain_process_time -= task_ctx->expect_hw_process_cost;
			osal_list_add_tail(&handle->list, &task_ctx->report_cmds_list);
			found_cmd = true;
			break;
		}
	}
	if (!found_cmd) {
		if (osal_test_bit((uint32_t)inst, &vpq->debounce_done_bitmap)) {
			VPU_ERR("Failed to match the intr_inst=[%02d] with process_cmds_list, vpq status(runable=%d, process_slots=0x%llx).\n",
				inst, vpq->runable_cmds_count, vpq->process_slots_bitmap);
			osal_spin_unlock(&vpq->vpq_lock);
			return -EFAULT;
		} else {
			/* handle residual old interrupts */
			handle = cmd_handle_enqueue_find(vpq, inst);
			// scenario1: queue runable list then old intr happens.
			if (handle != NULL) {
				cmd_handle_enqueue_drop(vpq, handle);
				task_ctx->event = TASK_EVENT_DEBOUNCE;
				osal_wake_up(&task_ctx->event_wq);
			}
			// scenario2: old intr happens then try to queue runable list.
			task_ctx->ignore_old_interrupt++;

			VPU_DEBUG("vpq state: running debounce, ignore inst[%02d], old_intr=%d.\n",
				inst, task_ctx->ignore_old_interrupt);
			osal_spin_unlock(&vpq->vpq_lock);
			return 0;
		}
	}

	if ((vpq->runable_cmds_count != 0U) &&
		(vpq->process_slots_bitmap != PROCESS_SLOTS_FULL)) {
		queue_work(vpq->sched_workq, &task_ctx->sched_work);
	}
	VPU_DEBUG("Finish cmd(inst=[%02d], prio=%d, seq=%d, slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
		info.inst, info.prio, info.seq_no, info.slot_id,
		vpq->runable_cmds_count, vpq->process_slots_bitmap);
	osal_spin_unlock(&vpq->vpq_lock);
	return 0;
}

static bool test_skip_for_process_latency(hb_vpu_prio_queue_t *vpq, struct cmd_handle *handle)
{
	bool need_skip = false;
	struct task_sched_context *task_ctx;
	task_ctx = &vpq->task_ctx[handle->info.inst];
	/* Shouldn't skip when realtime task */
	if (task_ctx->type != (int32_t)TASK_TYPE_NORMAL) {
		return need_skip;
	}
	/* Shouldn't skip when process slots empty */
	if (vpq->process_slots_bitmap == 0UL) {
		return need_skip;
	}

	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if ((vpq->process_time_limit != 0UL) &&
		(task_ctx->expect_hw_process_cost + vpq->remain_process_time > vpq->process_time_limit)) {
		VPU_DEBUG("Pick cmd skip(inst=[%02d], hw_process_cost=%lld) because of process_time_limit(%lld).\n",
			handle->info.inst, task_ctx->expect_hw_process_cost, vpq->process_time_limit);
		need_skip = true;
	/* Notes: schedule not equal execute immediately, avoid normal task get vdi_lock first. */
	} else if (vpq->last_pick_rtcmd_pts != 0UL) {
		need_skip = true;
	}
	return need_skip;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void vpu_prio_schedule_work(struct work_struct *work)
{
	int32_t slot_id;
	uint64_t flags_tmp;
	struct cmd_handle *handle;
	struct task_sched_context *task_ctx;
	hb_vpu_prio_queue_t *vpq;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	task_ctx = container_of(work, struct task_sched_context, sched_work);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vpq = (hb_vpu_prio_queue_t *)task_ctx->vpq;

	osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
	for (slot_id = 0; slot_id < MAX_CMD_IN_PROCESS; slot_id++) {
		if (vpq->inst_in_process_slot[slot_id] != INVALID_INSTANCE_ID) {
			continue;
		}
		if (vpq->runable_cmds_count == 0U) {
			VPU_DEBUG("No runable cmds, skip pick, vpq status(runable=%d, process_slots=0x%llx).\n",
				vpq->runable_cmds_count, vpq->process_slots_bitmap);
			break;
		}

		// peek a cmd and check the latency
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		if (!osal_list_empty(&vpq->rt_runable_cmds_list)) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			handle = osal_list_first_entry(&vpq->rt_runable_cmds_list, struct cmd_handle, list);
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			handle = osal_list_first_entry(&vpq->runable_cmds_list, struct cmd_handle, list);
		}
		if (test_skip_for_process_latency(vpq, handle)) {
			break;
		}

		// Remove the cmd and update slot.
		task_ctx = &vpq->task_ctx[handle->info.inst];
		osal_list_del(&handle->list);
		vpq->runable_cmds_count--;
		handle->info.slot_id = slot_id;
		vpq->inst_in_process_slot[slot_id] = handle->info.inst;
		osal_set_bit((uint32_t)slot_id, &vpq->process_slots_bitmap);

		// Push the cmd to process list
		handle->info.pts[CMD_PROCESS] = osal_time_get_ns();
		handle->info.schedule_cost = handle->info.pts[CMD_PROCESS] - handle->info.pts[CMD_REQUEST];
		osal_list_add_tail(&handle->list, &vpq->process_cmds_list);
		task_ctx->total_cmd[CMD_PROCESS]++;
		vpq->remain_process_time += task_ctx->expect_hw_process_cost;
		vpq->last_pick_rtcmd_pts = (task_ctx->type == (int32_t)TASK_TYPE_REALTIME)? osal_time_get_ns():0UL;
		task_ctx->event = TASK_EVENT_PICK;
		osal_wake_up(&task_ctx->event_wq);
		VPU_DEBUG("Pick cmd(inst=[%02d], prio=%d, seq=%d, slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
			handle->info.inst, handle->info.prio, handle->info.seq_no, slot_id,
			vpq->runable_cmds_count, vpq->process_slots_bitmap);
	}
	osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t vpu_prio_free_process_slot(hb_vpu_dev_t *dev, int32_t inst, uint32_t intr_reason)
{
	int32_t ret = 0;
	uint64_t flags_tmp;
	hb_vpu_prio_queue_t *vpq = NULL;
	struct cmd_info info;
	struct cmd_handle *handle, *tmp_cmd;
	struct task_sched_context *task_ctx;
	if ((dev == NULL) || (dev->prio_queue == NULL)) {
		VPU_ERR("Invalid param.\n");
		return -EINVAL;
	}
	if (!test_cmd_interrupt_reason(intr_reason)) {
		return 0;
	}

	vpq = dev->prio_queue;
	osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
	if (vpq->dyn_state == PRIO_QUEUE_STATE_OFF) {
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		return 0;
	}

	task_ctx = &vpq->task_ctx[inst];
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	if (osal_list_empty(&task_ctx->report_cmds_list)) {
		if (!osal_test_bit((uint32_t)inst, &vpq->debounce_done_bitmap)) {
			task_ctx->ignore_old_interrupt--;
			VPU_DEBUG("vpq state: running debounce, ignore inst[%02d], old_intr=%d.\n",
				inst, task_ctx->ignore_old_interrupt);
			ret = 0;
		} else {
			VPU_ERR("Failed to peek cmd from report_cmds_list.\n");
			ret = -EFAULT;
		}
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		return ret;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	handle = osal_list_first_entry(&task_ctx->report_cmds_list, struct cmd_handle, list);
	handle->info.pts[CMD_REPORT] = osal_time_get_ns();
	handle->info.report_cost = handle->info.pts[CMD_REPORT] - handle->info.pts[CMD_DONE];
	task_ctx->total_cmd[CMD_REPORT]++;
	info = handle->info;
	osal_list_del(&handle->list);
	cmd_handle_put(vpq, handle);

	/* Free the process cmds slot. */
	vpq->inst_in_process_slot[info.slot_id] = INVALID_INSTANCE_ID;
	osal_clear_bit((uint32_t)info.slot_id, &vpq->process_slots_bitmap);
	if (vpq->runable_cmds_count != 0U) {
		queue_work(vpq->sched_workq, &task_ctx->sched_work);
	}
	VPU_DEBUG("Free cmd(inst=[%02d], slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
		info.inst, info.slot_id,
		vpq->runable_cmds_count, vpq->process_slots_bitmap);

	/* Update task_ctx message */
	osal_spin_lock(&task_ctx->task_lock);
	task_ctx->total_process_time += (info.pts[CMD_REPORT] - info.pts[CMD_REQUEST]);
	task_ctx->avg_process_time = task_ctx->total_process_time/((uint64_t)info.seq_no+1UL);
	/* store the cmd info to display list */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	tmp_cmd = osal_list_first_entry(&task_ctx->display_cmds_list, struct cmd_handle, list);
	tmp_cmd->info = info;
	osal_list_del(&tmp_cmd->list);
	osal_list_add_tail(&tmp_cmd->list, &task_ctx->display_cmds_list);
	osal_spin_unlock(&task_ctx->task_lock);

	/* vpq state switch condition check. */
	if ((vpq->dyn_state == PRIO_QUEUE_STATE_SWITCH_OFF) &&
		(vpq->process_slots_bitmap == 0U)) {
		vpq->dyn_state = PRIO_QUEUE_STATE_OFF;
		VPU_DEBUG("vpq state: switch off done!!!\n");
	}

	osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t vpu_prio_wait_task_event(struct task_sched_context *task_ctx)
{
	int32_t ret = 0;

#ifdef __linux__
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	ret = (int32_t)wait_event_interruptible_hrtimeout(task_ctx->event_wq,
		(task_ctx->event != TASK_EVENT_NONE), ktime_set(0, 1000 * TIME_MS_TO_NS));
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (ret == -ETIME) {
		VPU_INFO("Notes: wait task(inst=[%02d], prio=%d) timeout.\n",
			task_ctx->inst_idx, task_ctx->static_prio);
	} else if (ret == -ERESTARTSYS) {
		VPU_INFO("Notes: wait task(inst=[%02d], prio=%d) ERESTARTSYS.\n",
			task_ctx->inst_idx, task_ctx->static_prio);
	}
#else
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = (int32_t)osal_wait_event_interruptible_timeout(task_ctx->event_wq,
		(task_ctx->event != TASK_EVENT_NONE), 1000U);
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (ret == 0) {
		VPU_INFO("Notes: wait task(inst=[%02d], prio=%d) timeout.\n",
			task_ctx->inst_idx, task_ctx->static_prio);
		ret = -ETIME;	// timeout
		return ret;
	} else if (ret < 0) {
		VPU_INFO("Notes: wait task(inst=[%02d], prio=%d) ERESTARTSYS.\n",
			task_ctx->inst_idx, task_ctx->static_prio);
		return ret;	// interrupt
	} else {
		ret = 0;	// condition is true.
	}
#endif
	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS]
int32_t vpu_prio_set_enc_dec_pic(struct file *filp, hb_vpu_dev_t *dev, u_long arg)
{
	int32_t ret = 0;
	hb_vpu_prio_enc_data_t enc_cmd = {0, };
	struct cmd_handle *handle = NULL;
	hb_vpu_prio_queue_t *vpq = NULL;
	struct task_sched_context *task_ctx;
	bool need_queue_runable = true;
	uint64_t flags_tmp;
	int32_t tmp_slotid = INVALID_CMD_SLOT_ID;

	if ((dev == NULL) || (dev->prio_queue == NULL)) {
		VPU_ERR("Invalid param.\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = (int32_t)osal_copy_from_app((void *)&enc_cmd,
			(const void __user*)arg,
			sizeof(hb_vpu_prio_enc_data_t));
	if ((ret != 0) || (enc_cmd.inst_idx >= MAX_NUM_VPU_INSTANCE) ||
		(enc_cmd.priority >= (uint32_t)MAX_PRIO_32)) {
		VPU_ERR("Failed to copy from user or invalid params from user.\n");
		return -EFAULT;
	}

	vpq = dev->prio_queue;
	osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (vpq->dyn_state == PRIO_QUEUE_STATE_OFF) {
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		return 0;
	} else if ((vpq->dyn_state == PRIO_QUEUE_STATE_SWITCH_OFF)) {
		VPU_DEBUG("inst=[%02d], vpq state: doing switch(%d), process_slots=0x%llx.\n",
			enc_cmd.inst_idx, vpq->dyn_state, vpq->process_slots_bitmap);
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		return (int32_t)RETCODE_CMD_QUEUE_NOT_READY;
	}

	task_ctx = &vpq->task_ctx[enc_cmd.inst_idx];
	if (task_ctx->ignore_old_interrupt != 0U ||
		test_inst_in_process_slot(vpq, (int32_t)enc_cmd.inst_idx, &tmp_slotid)) {
		VPU_DEBUG("Notes: Command is processing(inst=[%02d], old_intr=%d, in_slot=%d).\n",
			task_ctx->inst_idx, task_ctx->ignore_old_interrupt, tmp_slotid);
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		return (int32_t)RETCODE_CMD_IN_PROCESS;
	}
	handle = cmd_handle_get(vpq, (int32_t)enc_cmd.inst_idx);
	if (handle == NULL) {
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		VPU_ERR("Failed to cmd_handle_get for inst[%02d].\n", enc_cmd.inst_idx);
		return -EFAULT;
	}

	// if process idle, skip sched wait for the first cmd.
	if ((vpq->runable_cmds_count == 0U) &&
		(cmd_handle_insert_process_slot(vpq, handle))) {
		need_queue_runable = false;
	}

	if (need_queue_runable) {
		/* 1. queue to the task list */
		cmd_handle_enqueue_runable(vpq, handle);
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);

		/* 2. wait the task event. */
		ret = vpu_prio_wait_task_event(task_ctx);

		osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
		if (task_ctx->event != TASK_EVENT_NONE) {
			if (task_ctx->event == TASK_EVENT_PICK) {
				task_ctx->event = TASK_EVENT_NONE;
			} else if (task_ctx->event == TASK_EVENT_QUIT) {
				task_ctx->event = TASK_EVENT_NONE;
				osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
				VPU_DEBUG("Notes: wait task(inst=[%02d], prio=%d) abort, vpq state=%d.\n",
					task_ctx->inst_idx, task_ctx->static_prio, vpq->dyn_state);
				return (int32_t)RETCODE_CMD_QUEUE_NOT_READY;
			} else if (task_ctx->event == TASK_EVENT_DEBOUNCE) {
				task_ctx->event = TASK_EVENT_NONE;
				osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
				VPU_DEBUG("Notes: running debounce, fetech old interrupt first(inst=[%02d], prio=%d).\n",
					task_ctx->inst_idx, task_ctx->static_prio);
				return (int32_t)RETCODE_CMD_IN_PROCESS;
			} else {
				VPU_ERR("ERROR task(inst=[%02d], prio=%d) event=%d.\n",
					task_ctx->inst_idx, task_ctx->static_prio, task_ctx->event);
				task_ctx->event = TASK_EVENT_NONE;
			}
		} else {	// ETIME or ERESTARTSYS
			cmd_handle_enqueue_drop(vpq, handle);
			osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
			VPU_INFO("Notes: Couldn't wait task(inst=[%02d], prio=%d) sched selected, ret=%d.\n",
					task_ctx->inst_idx, task_ctx->static_prio, ret);
			return (int32_t)RETCODE_FAILURE;
		}
	}

	if ((handle->info.slot_id != INVALID_CMD_SLOT_ID) &&
		(vpq->inst_in_process_slot[handle->info.slot_id] == handle->info.inst)) {
		VPU_DEBUG("Start cmd(inst=[%02d], prio=%d, seq=%d, slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
			handle->info.inst, handle->info.prio, handle->info.seq_no, handle->info.slot_id,
			vpq->runable_cmds_count, vpq->process_slots_bitmap);
	} else {
		ret = -EFAULT;
		VPU_ERR("ERROR cmd(inst=[%02d], prio=%d, seq=%d, slot=%d), vpq status(runable=%d, process_slots=0x%llx).\n",
			handle->info.inst, handle->info.prio, handle->info.seq_no, handle->info.slot_id,
			vpq->runable_cmds_count, vpq->process_slots_bitmap);
		VPU_ERR("ERROR vpq process slots status([0]=%d, [1]=%d).\n",
			vpq->inst_in_process_slot[0], vpq->inst_in_process_slot[1]);
	}
	osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);

	return ret;
}

static uint64_t expect_process_cost_caculate(hb_vpu_ctx_info_t *vpu_ctx, hb_vpu_status_info_t *vpu_status)
{
	uint64_t resolution, max_resolution;
	media_codec_context_t *context = &(vpu_ctx->context);
	mc_h264_h265_output_frame_info_t *frame_infos =	&(vpu_status->frame_info);

	if (context->encoder) {
		resolution = (uint64_t)context->video_enc_params.width * (uint64_t)context->video_enc_params.height;
		max_resolution = VPU_MAX_VENC_CAPACITY;
	} else {
		resolution = (uint64_t)frame_infos->display_height * (uint64_t)frame_infos->display_width;
		max_resolution = VPU_MAX_VDEC_CAPACITY;
	}
	return ((uint64_t)1000UL * (uint64_t)TIME_MS_TO_NS * resolution / max_resolution);
}

int32_t vpu_prio_update_expect_process(hb_vpu_dev_t *dev, int32_t inst, hb_vpu_status_info_t *status)
{
	uint64_t flags_tmp;
	hb_vpu_prio_queue_t *vpq = NULL;
	struct task_sched_context *task_ctx;
	if ((dev == NULL) || (dev->prio_queue == NULL) ||
		(status == NULL) || (inst >= (int32_t)MAX_NUM_VPU_INSTANCE)) {
			VPU_ERR("Invalid params(inst=[%02d])\n", inst);
		return -EINVAL;
	}
	vpq = dev->prio_queue;
	osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
	task_ctx = &vpq->task_ctx[inst];
	if (task_ctx->inst_idx == INVALID_INSTANCE_ID) {
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		return 0;
	}

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
	if ((!dev->vpu_ctx[inst].context.encoder) &&
		((dev->vpu_status[inst].frame_info.display_height != status->frame_info.display_height) ||
		 (dev->vpu_status[inst].frame_info.display_width != status->frame_info.display_width))) {
		task_ctx->expect_hw_process_cost = expect_process_cost_caculate(&dev->vpu_ctx[inst], status);
		VPU_DEBUG("done(inst=[%02d], expect_hw_process_cost=%lldus)\n",
			inst, task_ctx->expect_hw_process_cost/1000U);
	}
	osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t vpu_prio_register_instance(hb_vpu_dev_t *dev, int32_t inst, int32_t prio)
{
	int32_t i;
	hb_vpu_prio_queue_t *vpq = NULL;
	enum TASK_TYPE tmp_type;
	uint64_t expect_cost = 0UL;
	struct task_sched_context *task_ctx;
	uint64_t flags_tmp;
	if ((dev == NULL) || (dev->prio_queue == NULL) ||
		(inst >= (int32_t)MAX_NUM_VPU_INSTANCE) || (prio >= (int32_t)MAX_PRIO_32)) {
			VPU_ERR("Invalid params(inst=[%02d], prio=%d)\n", inst, prio);
		return -EINVAL;
	}

	vpq = dev->prio_queue;
	osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
	/* vpq state switch condition check. */
	tmp_type = (prio == RT_TASK_PRIORITY)? TASK_TYPE_REALTIME:TASK_TYPE_NORMAL;
	if ((tmp_type == TASK_TYPE_REALTIME) &&
		(vpq->vpq_bitmap[TASK_TYPE_REALTIME] == 0UL)) {
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		if (vpq->dyn_state == PRIO_QUEUE_STATE_OFF) {
			vpq->dyn_state = PRIO_QUEUE_STATE_RUNNING;
			vpq->debounce_done_bitmap = 0UL;
			VPU_DEBUG("vpq state: switch(%d)!!!\n", vpq->dyn_state);
		} else if (vpq->dyn_state == PRIO_QUEUE_STATE_SWITCH_OFF) {
			vpq->dyn_state = PRIO_QUEUE_STATE_RUNNING;
			VPU_DEBUG("vpq state: return running, cancel switch off.\n");
		}
	}

	task_ctx = &vpq->task_ctx[inst];
	osal_spin_lock(&task_ctx->task_lock);
	task_ctx->inst_idx = inst;
	task_ctx->static_prio = prio;
	task_ctx->type = (int32_t)tmp_type;
	expect_cost = expect_process_cost_caculate(&dev->vpu_ctx[inst], &dev->vpu_status[inst]);
	task_ctx->expect_hw_process_cost = (expect_cost == 0U)? HW_PROCESS_COST_DEFAULT:expect_cost;
	task_ctx->avg_process_time = 0U;
	task_ctx->total_process_time = 0U;
	memset(task_ctx->total_cmd, 0, sizeof(task_ctx->total_cmd));

	task_ctx->ignore_old_interrupt = 0U;
	task_ctx->debounce_old_cmd_cnt = 0U;
	osal_clear_bit((uint32_t)inst, &vpq->debounce_done_bitmap);
	task_ctx->vpq = (void *)vpq;
	INIT_WORK(&task_ctx->sched_work, vpu_prio_schedule_work);
	task_ctx->event = TASK_EVENT_NONE;

	osal_list_head_init(&task_ctx->cmd_pool);
	osal_list_head_init(&task_ctx->report_cmds_list);
	for (i = 0; i < MAX_CMDS_IN_TASK; i++) {
		osal_list_add(&task_ctx->cmds[i].list, &task_ctx->cmd_pool);
	}
	osal_list_head_init(&task_ctx->display_cmds_list);
	for (i = 0; i < MAX_DISPLAY_CMDS_STORE; i++) {
		osal_list_add(&task_ctx->display_cmds[i].list, &task_ctx->display_cmds_list);
	}
	osal_spin_unlock(&task_ctx->task_lock);

	osal_set_bit((uint32_t)task_ctx->inst_idx, (volatile uint64_t *)&vpq->vpq_bitmap[task_ctx->type]);
	update_process_time_limit(vpq);
	VPU_DEBUG("done(inst=[%02d], prio=%d, expect_cost=%lldus), vpq_bitmap(normal=0x%llx, realtime=0x%llx)\n",
		inst, prio, task_ctx->expect_hw_process_cost/1000U,
		vpq->vpq_bitmap[TASK_TYPE_NORMAL], vpq->vpq_bitmap[TASK_TYPE_REALTIME]);
	osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
	return 0;
}

static void vpu_prio_remove_task_cmd(hb_vpu_prio_queue_t *vpq, int32_t inst)
{
	struct cmd_handle *handle, *tmp_next;
	struct task_sched_context *task_ctx;
	task_ctx = &vpq->task_ctx[inst];
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(handle, tmp_next, &vpq->process_cmds_list, list) {
		if ((handle->info.inst == inst) &&
			(handle->info.slot_id != INVALID_CMD_SLOT_ID) &&
			(vpq->inst_in_process_slot[handle->info.slot_id] == inst)) {
			task_ctx->total_cmd[CMD_DONE]++;
			vpq->remain_process_time -= task_ctx->expect_hw_process_cost;
			VPU_DEBUG("Notes: Remove process cmd(inst[%02d], seq=%d, slot=%d).\n",
				inst, handle->info.seq_no, handle->info.slot_id);
			osal_list_del(&handle->list);
			cmd_handle_put(vpq, handle);
		}
	}
}
static void vpu_prio_set_normal_task_exit(hb_vpu_prio_queue_t *vpq)
{
	struct cmd_handle *handle, *tmp_next;
	struct task_sched_context *task_ctx;
	if (vpq->runable_cmds_count == 0U) {
		return ;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	if (!osal_list_empty(&vpq->runable_cmds_list)) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(handle, tmp_next, &vpq->runable_cmds_list, list) {
			task_ctx = &vpq->task_ctx[handle->info.inst];
			VPU_DEBUG("Notes: Remove runable cmd(inst[%02d], seq=%d).\n",
				handle->info.inst, handle->info.seq_no);
			cmd_handle_enqueue_drop(vpq, handle);
			task_ctx->event = TASK_EVENT_QUIT;
			osal_wake_up(&task_ctx->event_wq);
		}
	}
	VPU_DEBUG("done, vpq status(runable=%d, process_slots=0x%llx)\n",
		vpq->runable_cmds_count, vpq->process_slots_bitmap);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t vpu_prio_unregister_instance(hb_vpu_dev_t *dev, int32_t inst)
{
	hb_vpu_prio_queue_t *vpq = NULL;
	struct task_sched_context *task_ctx;
	int32_t slot_id = INVALID_CMD_SLOT_ID;
	uint64_t flags_tmp;
	if ((dev == NULL) || (dev->prio_queue == NULL)) {
		VPU_ERR("Invalid params\n");
		return -EINVAL;
	}
	vpq = dev->prio_queue;
	osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
	task_ctx = &vpq->task_ctx[inst];
	osal_spin_lock(&task_ctx->task_lock);
	task_ctx->inst_idx = INVALID_INSTANCE_ID;
	osal_spin_unlock(&task_ctx->task_lock);
	osal_clear_bit((uint32_t)inst, (volatile uint64_t *)&vpq->vpq_bitmap[task_ctx->type]);
	update_process_time_limit(vpq);

	/* task is still process in vpq. */
	if (test_inst_in_process_slot(vpq, inst, &slot_id)) {
		vpu_prio_remove_task_cmd(vpq, inst);
		vpq->inst_in_process_slot[slot_id] = INVALID_INSTANCE_ID;
		osal_clear_bit((uint32_t)slot_id, &vpq->process_slots_bitmap);
		queue_work(vpq->sched_workq, &task_ctx->sched_work);
		if ((vpq->process_slots_bitmap == 0U) &&
			(vpq->dyn_state == PRIO_QUEUE_STATE_SWITCH_OFF)) {
			vpq->dyn_state = PRIO_QUEUE_STATE_OFF;
		}
		VPU_DEBUG("Notes: crash inst[%02d] in slot[%d], vpq state(%d).\n",
			inst, slot_id, vpq->dyn_state);
	}
	task_ctx->ignore_old_interrupt = 0U;
	task_ctx->debounce_old_cmd_cnt = 0U;
	osal_clear_bit((uint32_t)inst, &vpq->debounce_done_bitmap);

	/* vpq state switch condition check. */
	if ((task_ctx->type == (int32_t)TASK_TYPE_REALTIME) &&
		(vpq->vpq_bitmap[TASK_TYPE_REALTIME] == 0UL)) {
		if (vpq->dyn_state == PRIO_QUEUE_STATE_RUNNING) {
			vpq->dyn_state = (vpq->process_slots_bitmap != 0UL)?
				PRIO_QUEUE_STATE_SWITCH_OFF:PRIO_QUEUE_STATE_OFF;
			vpu_prio_set_normal_task_exit(vpq);
			VPU_DEBUG("vpq state: switch(%d)!!! process_slots=0x%llx\n",
				vpq->dyn_state, vpq->process_slots_bitmap);
		}
	}
	VPU_DEBUG("done(inst=[%02d]), vpq_bitmap(normal=0x%llx, realtime=0x%llx)\n",
		inst, vpq->vpq_bitmap[TASK_TYPE_NORMAL], vpq->vpq_bitmap[TASK_TYPE_REALTIME]);
	osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);

	return 0;
}



static int32_t cmdsched_status_show(struct seq_file *s, void *unused) /* PRQA S 3206 */
{
	int32_t i, output = 0;
	struct cmd_handle *handle, *tmp_next;
	struct task_sched_context *task_ctx;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	hb_vpu_dev_t *dev = (hb_vpu_dev_t *)s->private;
	hb_vpu_prio_queue_t *vpq;
	if (dev == NULL) {
		VPU_ERR("Invalid null dev\n");
		return -EINVAL;
	}

	vpq = dev->prio_queue;
	for (i = 0; i < (int32_t)MAX_NUM_VPU_INSTANCE; i++) {
		task_ctx = &vpq->task_ctx[i];
		if (task_ctx->inst_idx == INVALID_INSTANCE_ID) {
			continue;	// skip the unuse task.
		}
		if (output++ == 0) {
			seq_printf(s, "---- cmd sched status----\n");
		}

		osal_spin_lock(&task_ctx->task_lock);
		seq_printf(s, "inst[%02d]: prio(%02d) total_cmd(%d), avg_exec(%lld).\n",
				task_ctx->inst_idx, task_ctx->static_prio,
				task_ctx->total_cmd[CMD_DONE], task_ctx->avg_process_time/1000U);

		seq_printf(s, "%6s %18s %18s %18s (%18s %18s %18s)\n", "seq_no",
			"schedule_cost", "hw_process_cost", "report_cost",
			"request_pts", "process_pts", "complete_pts");
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(handle, tmp_next, &task_ctx->display_cmds_list, list) {
			seq_printf(s, "%6d %18lld %18lld %18lld (%18lld %18lld %18lld)\n",
				handle->info.seq_no,
				handle->info.schedule_cost/1000U, handle->info.hw_process_cost/1000U, handle->info.report_cost/1000U,
				handle->info.pts[CMD_REQUEST]/1000U, handle->info.pts[CMD_PROCESS]/1000U, handle->info.pts[CMD_DONE]/1000U);
		}
		seq_printf(s, "\n");
		osal_spin_unlock(&task_ctx->task_lock);
	}
	
	return 0;
}

static int32_t cmdsched_status_open(struct inode *inodes, struct file *files) /* PRQA S 3673 */
{
	return single_open(files, cmdsched_status_show, inodes->i_private);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
static const struct file_operations cmdsched_status_fops = {
	.open = cmdsched_status_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static void update_process_time_limit(hb_vpu_prio_queue_t *vpq)
{
	uint32_t i;
	uint64_t expect_latency = (uint64_t)g_rt_task_latency_ms_expect*TIME_MS_TO_NS;
	uint64_t sw_cost_max = SW_PROCESS_COST_MAX*TIME_MS_TO_NS, tmp_cost;
	uint64_t rt_hw_process = 0U, max_normal_hw_process = 0U, min_normal_hw_process = (uint64_t)(-1);
	/* limit process time only rt&normal task both exist */
	if ((vpq->vpq_bitmap[TASK_TYPE_REALTIME] == 0U) ||
		(vpq->vpq_bitmap[TASK_TYPE_NORMAL] == 0U)) {
		vpq->process_time_limit = HW_PROCESS_COST_LIMIT;
		return ;
	}

	/* find rt_task->hw_process */
	for (i = 0U; i < MAX_NUM_VPU_INSTANCE; i++) {
		if (osal_test_bit(i, &vpq->vpq_bitmap[TASK_TYPE_REALTIME])) {
			rt_hw_process = vpq->task_ctx[i].expect_hw_process_cost;
			break;
		}
	}

	/* find the max and min of normal_task->hw_process */
	for (i = 0U; i < MAX_NUM_VPU_INSTANCE; i++) {
		if (!osal_test_bit(i, &vpq->vpq_bitmap[TASK_TYPE_NORMAL])) {
			continue;
		}
		if (vpq->task_ctx[i].expect_hw_process_cost > max_normal_hw_process) {
			max_normal_hw_process = vpq->task_ctx[i].expect_hw_process_cost;
		}
		if (vpq->task_ctx[i].expect_hw_process_cost < min_normal_hw_process) {
			min_normal_hw_process = vpq->task_ctx[i].expect_hw_process_cost;
		}
	}

	tmp_cost = rt_hw_process + sw_cost_max;
	if (expect_latency < tmp_cost + max_normal_hw_process) {
		vpq->process_time_limit = max_normal_hw_process;
		g_rt_task_latency_ms_fix = (uint32_t)((max_normal_hw_process + tmp_cost)/TIME_MS_TO_NS);
		VPU_DEBUG("Expect latency of realtime task is too small(%dms), use %dms.\n",
			g_rt_task_latency_ms_expect, g_rt_task_latency_ms_fix);
	} else if (expect_latency >= tmp_cost + (uint64_t)MAX_CMD_IN_PROCESS*max_normal_hw_process) {
		vpq->process_time_limit = 0UL;
		g_rt_task_latency_ms_fix = 0U;
	} else {
		vpq->process_time_limit = expect_latency - tmp_cost;
		g_rt_task_latency_ms_fix = 0U;
	}
	VPU_DEBUG("rt task latency status(expect=%dms, fix=%dms), limit process time %lldus.\n",
			g_rt_task_latency_ms_expect, g_rt_task_latency_ms_fix, vpq->process_time_limit/TIME_US_TO_NS);
}

static int32_t expect_latency_show(struct seq_file *s, void *unused) /* PRQA S 3206 */
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	hb_vpu_dev_t *dev = (hb_vpu_dev_t *)s->private;
	if (dev == NULL) {
		VPU_ERR("Invalid null dev\n");
		return -EINVAL;
	}
	seq_printf(s, "Expect latency of realtime task is %dms(fix=%dms).\n",
		g_rt_task_latency_ms_expect, g_rt_task_latency_ms_fix);
	return 0;
}

static int32_t expect_latency_open(struct inode *inodes, struct file *files) /* PRQA S 3673 */
{
	return single_open(files, expect_latency_show, inodes->i_private);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static ssize_t expect_latency_write(struct file *filp, const char __user *buf, size_t len, loff_t *off)
{
	uint64_t flags_tmp;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct seq_file *s = (struct seq_file *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hb_vpu_dev_t *dev = (hb_vpu_dev_t *)s->private;
	hb_vpu_prio_queue_t *vpq;
	#define BUF_SIZE 16U
	uint32_t number = 0U;
	char tmp_buffer[BUF_SIZE];
	if ((dev == NULL) || (dev->prio_queue == NULL)) {
		VPU_ERR("Invalid null dev\n");
		return -EINVAL;
	}
	vpq = dev->prio_queue;
	osal_spin_lock_irqsave(&vpq->vpq_lock, &flags_tmp);
	if (vpq->dyn_state != PRIO_QUEUE_STATE_OFF) {
		osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);
		VPU_DEBUG("Couldn't update param when prio_queue is running.");
		return (ssize_t)len;
	}
	osal_spin_unlock_irqrestore(&vpq->vpq_lock, &flags_tmp);

	if (len > BUF_SIZE - 1U) {
		len = BUF_SIZE - 1U;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if(copy_from_user(&tmp_buffer, buf, len)) {
		(void)VPU_ERR("read data from user failed\n");
		return -EFAULT;
	}
	tmp_buffer[len] = '\0';
	if (kstrtou32(tmp_buffer, 10, &number) != 0) {
		(void)VPU_ERR("failed to kstrtou32.\n");
		return -EINVAL;
	}
	g_rt_task_latency_ms_expect = number;
	return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
static const struct file_operations expect_latency_debug_fops = {
	.open = expect_latency_open,
	.read = seq_read,
	.write = expect_latency_write,
	.llseek = seq_lseek,
	.release = single_release,
};

//coverity[HIS_metric_violation:SUPPRESS]
int32_t vpu_prio_init(hb_vpu_dev_t *dev)
{
	int32_t i = 0;
	hb_vpu_prio_queue_t *vpq = NULL;
	if (dev == NULL) {
		VPU_ERR("Invalid vpu device\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vpq = (hb_vpu_prio_queue_t *)osal_kzalloc(sizeof(*vpq), OSAL_KMALLOC_ATOMIC);
	if (vpq == NULL) {
		VPU_ERR("Not enough memory for prio queue.\n");
		return -ENOMEM;
	}

	osal_spin_init(&vpq->vpq_lock);
	vpq->process_time_limit = HW_PROCESS_COST_LIMIT;

	osal_list_head_init(&vpq->runable_cmds_list);
	osal_list_head_init(&vpq->rt_runable_cmds_list);
	for (i = 0; i < (int32_t)MAX_NUM_VPU_INSTANCE; i++) {
		vpq->task_ctx[i].inst_idx = INVALID_INSTANCE_ID;
		osal_spin_init(&vpq->task_ctx[i].task_lock);
		osal_waitqueue_init(&vpq->task_ctx[i].event_wq);
	}

	osal_list_head_init(&vpq->process_cmds_list);
	for (i = 0; i < MAX_CMD_IN_PROCESS; i++) {
		vpq->inst_in_process_slot[i] = INVALID_INSTANCE_ID;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	vpq->sched_workq = create_workqueue("vpu_sched_workq");
	if (vpq->sched_workq == NULL) {
		osal_kfree(vpq);
		VPU_ERR("Failed to create workqueue\n");
		return -ENOMEM;
	}

	dev->debug_file_expect_latency = debugfs_create_file("rt_task_expect_latency_ms", 0644, /* PRQA S 0339,3120 */
		dev->debug_root, (void *)dev, &expect_latency_debug_fops);
	if (dev->debug_file_expect_latency == NULL) {
		VPU_INFO("Notes: There is no debugfs file(rt_task_expect_latency_ms).\n");
	}
	dev->debug_file_cmdsched = debugfs_create_file("cmdsched_status", 0644, /* PRQA S 0339,3120 */
		dev->debug_root, (void *)dev, &cmdsched_status_fops);
	if (dev->debug_file_cmdsched == NULL) {
		VPU_INFO("Notes: There is no debugfs file(cmd_sched_status).\n");
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	dev->prio_queue = vpq;
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
void vpu_prio_deinit(hb_vpu_dev_t *dev)
{
	hb_vpu_prio_queue_t *vpq = NULL;

	if ((dev == NULL) || (dev->prio_queue == NULL)) {
		VPU_ERR("Invalid param!!!\n");
		return;
	}

	vpq = dev->prio_queue;
	if (vpq->sched_workq != NULL) {
#ifdef __linux__
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		flush_workqueue(vpq->sched_workq);
#endif
		destroy_workqueue(vpq->sched_workq);
	}
	osal_kfree(vpq);

	return;
}