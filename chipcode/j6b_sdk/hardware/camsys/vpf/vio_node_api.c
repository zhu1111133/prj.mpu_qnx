/**
 * @file: vio_group_api.c
 * @
 * @NO{S090E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot_vpf_manager.h"

#ifdef ENABLE_VIOTRACE
#include "vio_trace.h"
#endif

#include "osal.h"

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Initialize struct vio_node instance
 * @param[in] *vnode: point to struct vio_node instance
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
void vio_vnode_init(struct vio_node *vnode)
{
	if (strlen(vnode->name) == 0u) {
		(void)snprintf(vnode->name, sizeof(vnode->name), "%s%d",
			vio_get_ip_name(vnode->id), vnode->hw_id);
		if (vnode->gtask != NULL)
			vnode->gtask->name = vnode->name;
	}

	if (!osal_test_and_set_bit((u32)VIO_NODE_INIT, &vnode->state)) {
		vnode->flow_id = INVALID_FLOW_ID;
		vnode->leader = 0u;
		vnode->next = NULL;
		vnode->vchain = NULL;
		vnode->prev = vnode;
		vnode->head = vnode;
		vnode->last_frame_id = 0u;
		vnode->frame_done_flag = 0u;
		osal_atomic_set(&vnode->rcount, 0);
		osal_atomic_set(&vnode->start_cnt, 0);
		(void)memset(&vnode->frameid, 0, sizeof(struct frame_id_desc));
		memset(&vnode->vevent_mgr, 0, sizeof(struct vio_event_mgr));
		osal_waitqueue_init(&vnode->vevent_mgr.event_queue);
		vnode->vevent_mgr.cb_ctx_id = INVALID_CTX_ID;
		osal_spin_init(&vnode->slock);/*PRQA S 3334*/
	}
	vio_dbg("[%s] %s: done\n", vnode->name, __func__);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Start gtask thread;
 * @param[in] *gtask: point to struct group_task instance
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_group_task_start(struct vio_group_task *gtask)
{
	s32 ret = 0;

	if (gtask == NULL) {
		vio_err("%s: group_task = 0x%pK\n", __func__, gtask);
		return -EINVAL;
	}

	if (osal_atomic_inc_return(&gtask->refcount) > 1)
		return ret;

	gtask->hw_resource_en = 1;
	gtask->sched_mode = GTASK_ROLL_SCHED;
	gtask->rcount = 0;
	osal_spin_init(&gtask->slock);/*PRQA S 3334*/
	osal_list_head_init(&gtask->list);
	osal_set_bit((s32)VIO_GTASK_START, &gtask->state);
	vio_info("[%s] %s: sched_mode %d\n", gtask->name, __func__, gtask->sched_mode);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Stop gtask thread;
 * @param[in] *group_task: point to struct group_task instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_group_task_stop(struct vio_group_task *gtask)
{
	s32 ret = 0;

	if (gtask == NULL) {
		vio_err("%s: gtask = 0x%pK\n", __func__, gtask);
		return -EINVAL;
	}

	if (osal_atomic_read(&gtask->refcount) == 0 ||
			osal_atomic_dec_return(&gtask->refcount) > 0)
		return ret;

	if (osal_list_empty(&gtask->list) == 0)
		vio_err("%s: work list is not empty, please check\n", __func__);

	osal_clear_bit((s32)VIO_GTASK_START, &gtask->state);
	vio_info("[%s] %s: done\n", gtask->name, __func__);

	return ret;

}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get next schedule work;
 * @param[in] *group_task: point to struct group_task instance;
 * @retval vio frame instance
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static struct vio_frame *vpf_get_sched_work(struct vio_group_task *gtask)
{
	struct vio_frame *frame, *tmp;
	struct vio_node *vnode;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	frame = osal_list_first_entry(&gtask->list, struct vio_frame, work_list);
	if (gtask->sched_mode == GTASK_ROLL_SCHED) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		osal_list_for_each_entry(tmp, &gtask->list, work_list) {
			vnode = tmp->vnode;
			if (gtask->last_ctx_id < vnode->ctx_id) {
				frame = tmp;
				break;
			}
		}
	}

	return frame;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get next ready vnode;
 * @param[in] *group_task: point to struct group_task instance;
 * @param[in] *frameid: frame id information;
 * @retval "= NULL" failure
 * @retval "!= NULL" success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static struct vio_node *vpf_get_ready_vnode(struct vio_group_task *gtask,
	struct frame_id_desc *frameid)
{
	u64 flags = 0;
	struct vio_node *vnode = NULL;
	struct vio_frame *frame;

	vio_e_barrier_irqs(gtask, flags);/*PRQA S 2996*/
	if (gtask->hw_resource_en == 0u || gtask->rcount == 0u) {
		vio_x_barrier_irqr(gtask, flags);/*PRQA S 2996*/
		return vnode;
	}

	frame = vpf_get_sched_work(gtask);
	osal_list_del(&frame->work_list);
	frame->work_queued = 0u;

	vnode = frame->vnode;
	gtask->hw_resource_en = 0;
	gtask->rcount--;
	gtask->last_ctx_id = vnode->ctx_id;
	osal_set_bit((u32)VIO_NODE_SHOT, &vnode->state);
	vio_x_barrier_irqr(gtask, flags);/*PRQA S 2996*/
	(void)memcpy(frameid, &frame->frameinfo.frameid, sizeof(struct frame_id_desc));

	vio_dbg("[%s][C%d][F%d] %s next config ready, rcount %d\n", vnode->name, vnode->ctx_id,
		frame->index, __func__, gtask->rcount);

	return vnode;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Update next hardware config;
 * @param[in] *group_task: point to struct group_task instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void vio_update_hw_config(struct vio_group_task *gtask)
{
	struct vio_node *leader, *vnode;
	struct frame_id_desc frameid;

	leader = vpf_get_ready_vnode(gtask, &frameid);
	if (leader != NULL) {
		osal_atomic_dec(&leader->rcount);
		vnode = leader->next;
		while (vnode != NULL && vnode->leader == 0u) {
			(void)memcpy(&vnode->frameid, &frameid, sizeof(vnode->frameid));
			vio_dbg("[S%d][%s]%s #1\n", leader->flow_id, leader->name, __func__);/*PRQA S 0685,1294*/
			if (vnode->frame_work != NULL)
				vnode->frame_work(vnode);
			vnode = vnode->next;
		}
		vio_dbg("[S%d][%s]%s #2\n", leader->flow_id, leader->name, __func__);/*PRQA S 0685,1294*/
		(void)memcpy(&leader->frameid, &frameid, sizeof(vnode->frameid));
		leader->frame_work(leader);
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get next work based on roll schedule;
 * @param[in] *group_task: point to struct group_task instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_roll_sched_work(struct vio_group_task *gtask, struct vio_frame *frame)
{
	u32 cur_index;
	u8 queued = 0;
	struct vio_frame *tmp;
	struct vio_node *vnode;

	vnode = frame->vnode;
	cur_index = vnode->ctx_id;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_reverse(tmp, &gtask->list, work_list) {/*PRQA S 2810,0497*/
		vnode = tmp->vnode;
		if (vnode->ctx_id <= cur_index) {
			osal_list_add(&frame->work_list, &tmp->work_list);
			queued = 1;
			break;
		}
	}

	if (queued == 0u)
		osal_list_add(&frame->work_list, &gtask->list);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get next work based on fifo schedule;
 * @param[in] *group_task: point to struct group_task instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_fifo_sched_work(struct vio_group_task *gtask, struct vio_frame *frame)
{
	osal_list_add_tail(&frame->work_list, &gtask->list);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Queue work into worker queue;
 * @param[in] *vnode: point to struct vio_node instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_group_start_trigger(struct vio_node *vnode, struct vio_frame *frame)
{
	u64 flags = 0;
	struct vio_group_task *gtask;

	if (vnode == NULL || frame == NULL) {
		vio_err("%s: vnode is 0x%pK and frame is 0x%pK\n", __func__, vnode, frame);
		return;
	}

	gtask = vnode->gtask;
	vio_e_barrier_irqs(gtask, flags);/*PRQA S 2996*/
	if (osal_test_bit((u32)VIO_NODE_START, &vnode->state) && frame->work_queued == 0u) {
		osal_atomic_inc(&vnode->rcount);
		gtask->rcount++;
		frame->work_queued = 1u;
		if (gtask->sched_mode == GTASK_ROLL_SCHED)
			vpf_roll_sched_work(gtask, frame);
		else
			vpf_fifo_sched_work(gtask, frame);
	} else {
		vio_dbg("[%s][S%d][C%d][F%d] %s invalid work, work_queued %d\n", vnode->name,
			vnode->flow_id, vnode->ctx_id, frame->index, __func__, frame->work_queued);
	}
	vio_x_barrier_irqr(gtask, flags);/*PRQA S 2996*/
#ifdef ENABLE_VIOTRACE
	trace_vio_gtask_status((u8)vnode->flow_id, (u8)(vnode->id << 4 | vnode->hw_id),
		(u8)vnode->ctx_id, gtask->hw_resource_en, (u8)gtask->rcount);
#endif
	vio_dbg("[%s][S%d][C%d][F%d] %s rcount %d\n", vnode->name, vnode->flow_id,
		vnode->ctx_id, frame->index, __func__, gtask->rcount);

	vio_update_hw_config(gtask);
}
EXPORT_SYMBOL(vio_group_start_trigger);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Cancel work from worker queue;
 * @param[in] *vnode: point to struct vio_node instance;
 * @param[in] *frame: point to struct vio_frame instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void vio_group_cancel_work(struct vio_node *vnode, struct vio_frame *frame)
{
	u64 flags = 0;
	struct vio_group_task *gtask;

	gtask = vnode->gtask;
	vio_e_barrier_irqs(gtask, flags);/*PRQA S 2996*/
	if (frame->work_queued == 1u) {
		osal_atomic_dec(&vnode->rcount);
		osal_list_del(&frame->work_list);
		gtask->rcount--;
		frame->work_queued = 0u;
	}
	vio_x_barrier_irqr(gtask, flags);/*PRQA S 2996*/
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Clear done flag;
 * @param[in] *vnode_leader: point to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void vpf_clear_done_flag(struct vio_node *vnode_leader)
{
	struct vio_node *next_vnode;

	vnode_leader->frame_done_flag = 0;
	next_vnode = vnode_leader->next;
	while (next_vnode != NULL && next_vnode->leader == 0u) {
		next_vnode->frame_done_flag = 0;
		next_vnode = next_vnode->next;
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief IP done notify function;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_set_hw_free(struct vio_node *vnode)
{
	u64 flags = 0;
	struct vio_group_task *gtask;
	struct vio_node *vnode_leader;
	struct vio_node *next_vnode;

	if (vnode == NULL) {
		vio_err("%s: vnode is NULL\n", __func__);
		return;
	}

	vnode->frame_done_flag = 1u;
	if (vnode->leader == 1u)
		vnode_leader = vnode;
	else
		vnode_leader = vnode->head;

	gtask = vnode_leader->gtask;

	vio_e_barrier_irqs(gtask, flags);/*PRQA S 2996*/
	next_vnode = vnode_leader;
	do {
		if (osal_test_bit((s32)VIO_NODE_DMA_OUTPUT, &next_vnode->state) &&
			next_vnode->frame_done_flag == 0u)
			break;

		next_vnode = next_vnode->next;
		if (next_vnode == NULL || next_vnode->leader == 1u) {
			gtask->hw_resource_en = 1u;
			vpf_clear_done_flag(vnode_leader);
		}
	} while (next_vnode != NULL && next_vnode->leader == 0u);
	vio_x_barrier_irqr(gtask, flags);/*PRQA S 2996*/
	vio_dbg("[%s][S%d] %s: %s up hw_resource %d\n",
		vnode->name, vnode->flow_id, __func__,
		vnode_leader->name, gtask->hw_resource_en);
#ifdef ENABLE_VIOTRACE
	trace_vio_gtask_status((u8)vnode->flow_id, (u8)(vnode->id << 4 | vnode->hw_id),
		(u8)vnode->ctx_id, gtask->hw_resource_en, (u8)gtask->rcount);
#endif

	vio_update_hw_config(gtask);
}
EXPORT_SYMBOL(vio_set_hw_free);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get frame id from vin node;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_get_frame_id(struct vio_node *vnode)
{

	struct vio_node *vin_vnode;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	struct cim_interface_ops *cim_cops;
	struct hobot_vpf_dev *vpf_dev;

	if (vnode != NULL) {
		vpf_dev = vpf_get_drvdata();
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
		cim_cops = (struct cim_interface_ops *)vpf_dev->vio_cops[VIN_MODULE][COPS_0].cops;
		vin_vnode = vio_get_vnode(vnode->flow_id, VIN_MODULE);
		cim_cops->get_frame_id(vin_vnode, &vnode->frameid);
	}
}
EXPORT_SYMBOL(vio_get_frame_id);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get frame id from vin node by flow id;
 * @param[in] flow_id: flow id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void vio_get_frame_id_by_flowid(u32 flow_id, struct frame_id_desc *frameid)
{

	struct vio_node *vnode;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	struct cim_interface_ops *cim_cops;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	cim_cops = (struct cim_interface_ops *)vpf_dev->vio_cops[VIN_MODULE][COPS_0].cops;
	vnode = vio_get_vnode(flow_id, VIN_MODULE);
	cim_cops->get_frame_id(vnode, frameid);
	vio_dbg("[S%d] %s: frameid = %d\n", flow_id, __func__, frameid->frame_id);/*PRQA S 0685,1294*/
}
EXPORT_SYMBOL(vio_get_frame_id_by_flowid);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get frame id from head vnode;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_get_head_frame_id(struct vio_node *vnode)
{
	struct vio_node *head;

	if (vnode == NULL){
		vio_err("%s: vnode is null\n", __func__);
		return;
	}

	head = vnode;
	while (head->prev != head) {
		head = head->prev;
		if (head->id == ISP_MODULE) {
			if (vnode->frameid.frame_id == head->frameid.frame_id)
				vio_warn("[S%d] %s: repeat frame id(%d)\n", vnode->flow_id,
					__func__, vnode->frameid.frame_id);
			(void)memcpy(&vnode->frameid, &head->frameid, sizeof(struct frame_id_desc));
			break;
		}
	}
}
EXPORT_SYMBOL(vio_get_head_frame_id);/*PRQA S 0605,0307*/

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_selfcheck_init(struct vio_stl *vstl, u16 error_code)
{
	if (vstl->self_err_code == 0u)
		osal_complete_init(&vstl->self_comp);

	vstl->self_err_code = error_code;
	osal_complete_reinit(&vstl->self_comp);
}
EXPORT_SYMBOL(vio_selfcheck_init);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
s32 vio_selfcheck_wait(struct vio_stl *vstl, u16 error_code)
{
	s32 ret = 0;

	if (osal_complete_wait_interruptible_timeout(&vstl->self_comp, SELF_CHECK_TIMEOUT) == 0) {
		vio_warn("%s wait ecode %d timeout\n", __func__, error_code);
		ret = -EFAULT;
	}

	return ret;
}
EXPORT_SYMBOL(vio_selfcheck_wait);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_selfcheck_complete(struct vio_stl *vstl, u16 error_code)
{
	if (vstl->self_err_code == error_code)
		osal_complete(&vstl->self_comp);
}
EXPORT_SYMBOL(vio_selfcheck_complete);
