/**
 * @file: awb_statistics.c
 * @
 * @NO{S08E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */



#include "awb_statistics.h"
#include "isp_drv.h"
#include "acamera.h"
#include "init.h"
#include "system_types.h"

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get awb_statistics node from stFreeList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @retval isp_stat_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_stat_node_t *awb_get_free_node(isp_ctx_t *p_isp_ctx)
{
	isp_stat_node_t *isp_stat_node;

	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_awb_stat.stFreeList)) {
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_stat_node = osal_list_entry(p_isp_ctx->isp_awb_stat.stFreeList.next, isp_stat_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_stat_node->list);
	p_isp_ctx->isp_awb_stat.u32FreeNum--;

	return isp_stat_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put awb_statistics node to stFreeList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_stat_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t awb_put_free_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node)
{
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_stat_node->list, &p_isp_ctx->isp_awb_stat.stFreeList);
	p_isp_ctx->isp_awb_stat.u32FreeNum++;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get awb_statistics node from stBusyList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @retval isp_stat_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_stat_node_t *awb_get_busy_node(isp_ctx_t *p_isp_ctx)
{
	isp_stat_node_t *isp_stat_node;

	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_awb_stat.stBusyList)) {
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_stat_node = osal_list_entry(p_isp_ctx->isp_awb_stat.stBusyList.next, isp_stat_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_stat_node->list);
	p_isp_ctx->isp_awb_stat.u32BusyNum--;

	return isp_stat_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put awb_statistics node to stBusyList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_stat_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t awb_put_busy_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node)
{
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_stat_node->list, &p_isp_ctx->isp_awb_stat.stBusyList);
	p_isp_ctx->isp_awb_stat.u32BusyNum++;

	return HB_SUCCESS;
}

static isp_stat_node_t *awb_get_user_node(isp_ctx_t *p_isp_ctx)
{
	isp_stat_node_t *isp_stat_node;

	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_awb_stat.stUserList)) {
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_stat_node = osal_list_entry(p_isp_ctx->isp_awb_stat.stUserList.next, isp_stat_node_t, list);
	osal_list_del(&isp_stat_node->list);
	p_isp_ctx->isp_awb_stat.u32UserNum--;

	return isp_stat_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get awb_statistics node from stUserList according to buf_idx in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *stat_info
 * @retval isp_stat_node_t*
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_stat_node_t *awb_get_user_node_idx(isp_ctx_t *p_isp_ctx, isp_stat_info_t *stat_info)
{
	isp_stat_node_t *isp_stat_node = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(isp_stat_node, &p_isp_ctx->isp_awb_stat.stUserList, list) {
		if (isp_stat_node->stStatInfo.buf_idx == stat_info->buf_idx) {
			stat_info->phy_addr = isp_stat_node->stStatInfo.phy_addr;
			osal_list_del(&isp_stat_node->list);
			p_isp_ctx->isp_awb_stat.u32UserNum--;
			return isp_stat_node;
		} else {
			LOG(LOG_ERR,
			    "get awb use failed, isp_stat_node->stStatInfo.buf_idx = %d, stat_info->buf_idx = %d!\n",
			    isp_stat_node->stStatInfo.buf_idx, stat_info->buf_idx);
		}
	}
	return NULL;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put awb_statistics node to stUserList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_stat_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t awb_put_user_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node)
{
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_stat_node->list, &p_isp_ctx->isp_awb_stat.stUserList);
	p_isp_ctx->isp_awb_stat.u32UserNum++;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Get awb free node to store awb_statistics data from awb_buffer and put node into busy list
 *
 * @param[in] hw_id
 * @param[in] isp_pipe
 * @param[in] *awb_buffer
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t awb_put_stat(uint32_t hw_id, uint32_t slot_id, void const *awb_buffer)
{
	isp_stat_node_t *isp_stat_node = (isp_stat_node_t *)HB_NULL;
	isp_ctx_t *p_isp_ctx;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_hw_ctx_t *p_hw_ctx;
	struct frame_id_desc frameid = { 0 };
	sensor_private_t *priv;
	sensor_param_t *cfg = NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL || p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is %pK, p_isp_fw_ctx is %pK!\n", hw_id, slot_id, p_isp_ctx,
		    p_hw_ctx); /*PRQA S 3335*/
		return HB_FAILURE;
	}

	if (0u == (p_isp_ctx->isp_attr.isp_sw_ctrl.awb_stat_buf_en & 0xffffu)) {
		return HB_SUCCESS;
	}

	if (awb_buffer == (HB_VOID *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]awb_buffer is NULL!\n", hw_id, slot_id);

		return -HB_VIO_ISP_NULL_POINTER;
	}

	osal_spin_lock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	isp_stat_node = awb_get_free_node(p_isp_ctx);
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		/***do deal watermark**/
		if (p_isp_ctx->isp_awb_stat.u32BusyNum > 1u) {
			isp_stat_node = awb_get_busy_node(p_isp_ctx);
			if (isp_stat_node == (HB_VOID *)HB_NULL) {
				osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
				LOG(LOG_ERR, "[hw%d][slot%d]none awb busynode, isp_stat_node is NULL!\n", hw_id,
				    slot_id);

				return -HB_VIO_ISP_NULL_POINTER;
			}
		} else {
			osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
			LOG(LOG_ERR, "[hw%d][slot%d]none awb freenode, isp_stat_node is NULL!\n", hw_id, slot_id);

			return -HB_VIO_ISP_NULL_POINTER;
		}
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	priv = (sensor_private_t *)acamera_isp_ctx_ptr->fsmgr.sensor_fsm.drv_priv;
	cfg = &priv->param;

	if (p_isp_ctx->is_remote == HB_FALSE) {
		if(p_hw_ctx->sched_mode != SCHED_MODE_PASS_THRU) {
			isp_get_output_frame_id(acamera_isp_ctx_ptr, &frameid);
			isp_stat_node->stStatInfo.timestamp = frameid.timestamps;
			isp_stat_node->stStatInfo.frame_id = frameid.frame_id;
		} else {
			isp_stat_node->stStatInfo.timestamp = p_isp_ctx->frameid_sets.be_end_frameid.timestamps;
			isp_stat_node->stStatInfo.frame_id = p_isp_ctx->frameid_sets.be_end_frameid.frame_id;
		}
	} else {
		isp_stat_node->stStatInfo.timestamp = p_isp_ctx->frameid_sets.be_start_frameid.timestamps;
		isp_stat_node->stStatInfo.frame_id = p_isp_ctx->frameid_sets.be_start_frameid.frame_id;
	}

	if (isp_stat_node->stStatInfo.virt_addr == (HB_VOID *)HB_NULL) {
		(HB_VOID) awb_put_free_node(p_isp_ctx, isp_stat_node);
		osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);

		LOG(LOG_ERR, "[hw%d][slot%d]isp_stat_node->stStatInfo.virt_addr is NULL!\n", hw_id, slot_id);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	(HB_VOID) system_memcpy((HB_VOID *)isp_stat_node->stStatInfo.virt_addr, awb_buffer, AWB_BUFFER_SIZE_BYTES);
	(HB_VOID) awb_put_busy_node(p_isp_ctx, isp_stat_node);
	osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	osal_wake_up_interruptible(&p_isp_ctx->isp_awb_stat.stat_wait);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Get awb busy node to fetch stat_info and put node into user list
 *
 * @param[in] *p_isp_ctx
 * @param[in] *awb_time_statistics
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t awb_get_stat(isp_ctx_t *p_isp_ctx, isp_awb_time_statistics_t *awb_time_statistics)
{
	isp_stat_node_t *pstNode = (isp_stat_node_t *)HB_NULL;

	pstNode = awb_get_busy_node(p_isp_ctx);
	if (pstNode == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	(HB_VOID) system_memcpy((HB_VOID *)&awb_time_statistics->stat_info, (HB_VOID *)&pstNode->stStatInfo,
				(uint32_t)sizeof(isp_stat_info_t));
	awb_time_statistics->ion_share_id = (int32_t)pstNode->ion_share_id;
	(void)awb_put_user_node(p_isp_ctx, pstNode);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Return awb statisics, get awb user node and put into free list
 *
 * @param[in] *p_isp_ctx
 * @param[in] *stat_info
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t awb_release_stat(isp_ctx_t *p_isp_ctx, isp_stat_info_t *stat_info)
{
	isp_stat_node_t *pstNode = (isp_stat_node_t *)HB_NULL;
	pstNode = awb_get_user_node_idx(p_isp_ctx, stat_info);
	if (pstNode == (HB_VOID *)HB_NULL) {
		LOG(LOG_ERR, "Get user node failed, invalid stat info, buf_idx %#x\n", stat_info->buf_idx);
		return HB_FAILURE;
	}
	/* put free */
	(void)awb_put_free_node(p_isp_ctx, pstNode);
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Initialize awb statistics nodes
 *
 * @param[in] hw_id
 * @param[in] isp_pipe
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t awb_stat_buf_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret;
	uint32_t i;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	//uint32_t cached = 0;
	struct vbuf_group_info *p_group_info;
	uint32_t buf_num;
	uint32_t buf_en;
	void *vaddr = NULL;
	phys_addr_t paddr = 0;
	isp_stat_node_t *p_isp_stat_node;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);

		return HB_FAILURE;
	}

	osal_spin_init(&p_isp_ctx->isp_awb_stat.stat_list_spinlock); /*PRQA S 3334*/

	osal_spin_lock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	osal_list_head_init(&p_isp_ctx->isp_awb_stat.stFreeList);
	osal_list_head_init(&p_isp_ctx->isp_awb_stat.stBusyList);
	osal_list_head_init(&p_isp_ctx->isp_awb_stat.stUserList);
	osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);

	memset(&p_isp_ctx->awb_buffer[slot_id], 0, sizeof(struct vio_buffer));
	buf_num = p_isp_ctx->isp_attr.isp_sw_ctrl.awb_stat_buf_en >> 16u;
	buf_en = p_isp_ctx->isp_attr.isp_sw_ctrl.awb_stat_buf_en & 0xffffu;
	if (buf_en == 0u) {
		buf_num = 0u;
	} else {
		if (buf_num == 0u) {
			buf_num = 4u;
			LOG_PR_INFO("[hw%d][slot%d] Implicit allocate 4 awb stat buffers", hw_id, slot_id);
		}
	}

	if (buf_num != 0u) {
		p_isp_ctx->awb_buffer[slot_id].ion_cached = 0;
		p_isp_ctx->awb_buffer[slot_id].ion_mmap = 1;
		p_group_info = &p_isp_ctx->awb_buffer[slot_id].vgroup_info;
		p_group_info->bit_map = 1;
		p_group_info->is_alloc = 1;
		p_group_info->vbuf_type_mask = ISP_CDMA_BUFFER_TYPE;
		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS],	## violation reason SYSSW_V_10.6_01
		p_group_info->info[0].planeSize[0] = (uint32_t)AWB_BUFFER_SIZE_BYTES * buf_num;
		p_group_info->info[0].buf_attr.planecount = 1;
		ret = vio_ion_alloc(&p_isp_ctx->awb_buffer[slot_id]);
		if (ret < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]vio_ion_alloc fail, ret = %d \n", hw_id, slot_id, ret);
			return HB_VIO_ISP_NOMEM;
		}

		vaddr = p_group_info->info[0].addr[0];
		paddr = p_group_info->info[0].paddr[0];
		LOG_PR_INFO("[hw%d][slot%d] awb alloc: vaddr = %pK, paddr = 0x%llx", hw_id, slot_id, vaddr, paddr);
	}

	for (i = 0; i < buf_num; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		p_isp_stat_node = (isp_stat_node_t *)osal_kzalloc(sizeof(isp_stat_node_t), OSAL_KMALLOC_KERNEL);
		if (p_isp_stat_node == (isp_stat_node_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp kmalloc failed", hw_id, slot_id);
			return HB_FAILURE;
		}
		osal_spin_lock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS],	## violation reason SYSSW_V_10.6_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		p_isp_stat_node->stStatInfo.virt_addr = vaddr + i * (uint32_t)AWB_BUFFER_SIZE_BYTES;
		p_isp_stat_node->stStatInfo.phy_addr = paddr + i * (uint64_t)AWB_BUFFER_SIZE_BYTES;
		p_isp_stat_node->ion_share_id = (int32_t)p_group_info->info[0].share_id[0];
		p_isp_stat_node->stStatInfo.buf_idx = i;
		osal_list_add_tail(&p_isp_stat_node->list, &p_isp_ctx->isp_awb_stat.stFreeList);
		osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	}

	osal_spin_lock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	p_isp_ctx->isp_awb_stat.u32BusyNum = 0;
	p_isp_ctx->isp_awb_stat.u32UserNum = 0;
	p_isp_ctx->isp_awb_stat.u32FreeNum = buf_num;
	p_isp_ctx->isp_awb_stat.u32TotalNum = buf_num;
	osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	osal_waitqueue_init(&p_isp_ctx->isp_awb_stat.stat_wait);

	LOG(LOG_NOTICE, "[hw%d][slot%d] awb buf cnt %d", hw_id, slot_id, buf_num);
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Deinitialize awb statistics nodes
 *
 * @param[in] hw_id
 * @param[in] isp_pipe
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t awb_stat_buf_deinit(uint32_t hw_id, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t i;
	uint32_t count;
	isp_stat_node_t *p_isp_stat_node;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);

		return HB_FAILURE;
	}

	osal_spin_lock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);
	count = p_isp_ctx->isp_awb_stat.u32BusyNum;
	for (i = 0; i < count; i++) {
		p_isp_stat_node = awb_get_busy_node(p_isp_ctx);
		if (p_isp_stat_node != (isp_stat_node_t *)HB_NULL) {
			osal_kfree(p_isp_stat_node);
			p_isp_stat_node = (isp_stat_node_t *)HB_NULL;
			p_isp_ctx->isp_awb_stat.u32TotalNum--;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]get busy node failed", hw_id, slot_id);
		}
	}
	count = p_isp_ctx->isp_awb_stat.u32FreeNum;
	for (i = 0; i < count; i++) {
		p_isp_stat_node = awb_get_free_node(p_isp_ctx);
		if (p_isp_stat_node != (isp_stat_node_t *)HB_NULL) {
			osal_kfree(p_isp_stat_node);
			p_isp_stat_node = (isp_stat_node_t *)HB_NULL;
			p_isp_ctx->isp_awb_stat.u32TotalNum--;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]get free node failed", hw_id, slot_id);
		}
	}
	count = p_isp_ctx->isp_awb_stat.u32UserNum;
	for (i = 0; i < count; i++) {
		p_isp_stat_node = awb_get_user_node(p_isp_ctx);
		if (p_isp_stat_node != (isp_stat_node_t *)HB_NULL) {
			osal_kfree(p_isp_stat_node);
			p_isp_stat_node = (isp_stat_node_t *)HB_NULL;
			p_isp_ctx->isp_awb_stat.u32TotalNum--;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]get user node failed", hw_id, slot_id);
		}
	}
	osal_spin_unlock(&p_isp_ctx->isp_awb_stat.stat_list_spinlock);

	if (p_isp_ctx->awb_buffer[slot_id].ion_alloced != 0u)
		vio_ion_free(&p_isp_ctx->awb_buffer[slot_id]);

	LOG(LOG_NOTICE, "[hw%d][slot%d]Free isp awb node finished total node num = %d", hw_id, slot_id,
	    p_isp_ctx->isp_awb_stat.u32TotalNum);

	return HB_SUCCESS;
}
