/**
 * @file: pixel_consistency.c
 * @
 * @NO{S08E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */
#ifdef ISP_PIXEL_CONS


#include "isp_drv.h"
#include "acamera.h"
#include "pixel_consistency.h"
#include "init.h"

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get pixel_consistency node from stFreeList in isp_ctx_t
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
static isp_stat_node_t *pixel_consistency_get_free_node(isp_ctx_t *p_isp_ctx)
{
	isp_stat_node_t *isp_stat_node;

	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->pixel_consistency.stFreeList)) {
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_stat_node = osal_list_entry(p_isp_ctx->pixel_consistency.stFreeList.next, isp_stat_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_stat_node->list);
	p_isp_ctx->pixel_consistency.u32FreeNum--;

	return isp_stat_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put pixel_consistency node to stFreeList in isp_ctx_t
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
static int32_t pixel_consistency_put_free_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node)
{
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_stat_node->list, &p_isp_ctx->pixel_consistency.stFreeList);
	p_isp_ctx->pixel_consistency.u32FreeNum++;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get pixel_consistency node from stBusyList in isp_ctx_t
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
static isp_stat_node_t *pixel_consistency_get_busy_node(isp_ctx_t *p_isp_ctx)
{
	isp_stat_node_t *isp_stat_node;

	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->pixel_consistency.stBusyList)) {
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_stat_node = osal_list_entry(p_isp_ctx->pixel_consistency.stBusyList.next, isp_stat_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_stat_node->list);
	p_isp_ctx->pixel_consistency.u32BusyNum--;

	return isp_stat_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put pixel_consistency node to stBusyList in isp_ctx_t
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
static int32_t pixel_consistency_put_busy_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node)
{
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_stat_node->list, &p_isp_ctx->pixel_consistency.stBusyList);
	p_isp_ctx->pixel_consistency.u32BusyNum++;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get pixel_consistency node from stUserList according to buf_idx in isp_ctx_t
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
static isp_stat_node_t *pixel_consistency_get_user_node(isp_ctx_t *p_isp_ctx, isp_stat_info_t *stat_info)
{
	isp_stat_node_t *isp_stat_node = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(isp_stat_node, &p_isp_ctx->pixel_consistency.stUserList, list) {
		if (isp_stat_node->stStatInfo.buf_idx == stat_info->buf_idx) {
			stat_info->phy_addr = isp_stat_node->stStatInfo.phy_addr;
			osal_list_del(&isp_stat_node->list);
			p_isp_ctx->pixel_consistency.u32UserNum--;
			return isp_stat_node;
		} else {
			LOG(LOG_ERR,
			    "get pixel_consistency use failed, isp_stat_node->stStatInfo.buf_idx = %d, stat_info->buf_idx = %d!\n",
			    isp_stat_node->stStatInfo.buf_idx, stat_info->buf_idx);
		}
	}
	return NULL;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put pixel_consistency node to stUserList in isp_ctx_t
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
static int32_t pixel_consistency_put_user_node(isp_ctx_t *p_isp_ctx, isp_stat_node_t *isp_stat_node)
{
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_stat_node->list, &p_isp_ctx->pixel_consistency.stUserList);
	p_isp_ctx->pixel_consistency.u32UserNum++;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01}
 * @ASIL{B}
 * @brief Get node to store pixel_consistency data from pixel_consistency_buffer
 *
 * @param[in] hw_id
 * @param[in] isp_pipe
 * @param[in] *pixel_consistency_buffer
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t pixel_consistency_put(uint32_t hw_id, uint32_t slot_id, void const *pixel_consistency_buffer)
{
	isp_stat_node_t *isp_stat_node = (isp_stat_node_t *)HB_NULL;
	isp_ctx_t *p_isp_ctx;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;
	isp_hw_ctx_t *p_hw_ctx;
	struct frame_id_desc frameid = { 0 };

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL || p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is %pK, p_isp_fw_ctx is %pK!\n", hw_id, slot_id, p_isp_ctx,
		    p_hw_ctx); /*PRQA S 3335*/
		return HB_FAILURE;
	}

	if (0u == p_isp_ctx->isp_attr.isp_sw_ctrl.pixel_consistency_en) {
		return HB_SUCCESS;
	}

	if (pixel_consistency_buffer == (HB_VOID *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]pixel_consistency_buffer is NULL!\n", hw_id, slot_id);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	osal_spin_lock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	isp_stat_node = pixel_consistency_get_free_node(p_isp_ctx);
	if (isp_stat_node == (HB_VOID *)HB_NULL) {
		/***do deal watermark**/
		if (p_isp_ctx->pixel_consistency.u32BusyNum > 1u) {
			isp_stat_node = pixel_consistency_get_busy_node(p_isp_ctx);
			if (isp_stat_node == (HB_VOID *)HB_NULL) {
				osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
				LOG(LOG_ERR, "[hw%d][slot%d]none pixel_consistency busynode, isp_stat_node is NULL!\n", hw_id,
				    slot_id);

				return -HB_VIO_ISP_NULL_POINTER;
			}
		} else {
			osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
			LOG(LOG_ERR, "[hw%d][slot%d]none pixel_consistency freenode, isp_stat_node is NULL!\n", hw_id, slot_id);

			return -HB_VIO_ISP_NULL_POINTER;
		}
	}

	if (isp_stat_node->stStatInfo.virt_addr == (HB_VOID *)HB_NULL) {
		(HB_VOID) pixel_consistency_put_free_node(p_isp_ctx, isp_stat_node);
		osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);

		LOG(LOG_ERR, "[hw%d][slot%d]isp_stat_node->stStatInfo.virt_addr is NULL!\n", hw_id, slot_id);
		return -HB_VIO_ISP_NULL_POINTER;
	}

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);

	if ((p_isp_ctx->is_remote == HB_FALSE) && (p_hw_ctx->sched_mode != SCHED_MODE_PASS_THRU)) {
		isp_get_output_frame_id(acamera_isp_ctx_ptr, &frameid);
		isp_stat_node->stStatInfo.timestamp = frameid.timestamps;
		isp_stat_node->stStatInfo.frame_id = frameid.frame_id;
	} else if ((p_isp_ctx->is_remote == HB_FALSE) && (p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU)) {
		isp_stat_node->stStatInfo.timestamp = p_isp_ctx->frameid_sets.be_end_frameid.timestamps;
		isp_stat_node->stStatInfo.frame_id = p_isp_ctx->frameid_sets.be_end_frameid.frame_id;
	} else {
		isp_stat_node->stStatInfo.timestamp = p_isp_ctx->frameid_sets.be_start_frameid.timestamps;
		isp_stat_node->stStatInfo.frame_id = p_isp_ctx->frameid_sets.be_start_frameid.frame_id;
	}

	(HB_VOID) system_memcpy((HB_VOID *)isp_stat_node->stStatInfo.virt_addr, pixel_consistency_buffer, CONSISTENCY_SIZE_BYTES);
	(HB_VOID) pixel_consistency_put_busy_node(p_isp_ctx, isp_stat_node);
	osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	osal_wake_up_interruptible(&p_isp_ctx->pixel_consistency.stat_wait);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01}
 * @ASIL{B}
 * @brief Get pixel_consistency busy node to fetch stat_info and put node into user list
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
int32_t pixel_consistency_get(isp_ctx_t *p_isp_ctx, isp_pixel_consistency_time_t *pixel_consistency_time)
{
	isp_stat_node_t *pstNode = (isp_stat_node_t *)HB_NULL;

	pstNode = pixel_consistency_get_busy_node(p_isp_ctx);
	if (pstNode == (HB_VOID *)HB_NULL) {
		return HB_FAILURE;
	}

	(HB_VOID) system_memcpy((HB_VOID *)&pixel_consistency_time->stat_info, (HB_VOID *)&pstNode->stStatInfo,
				(uint32_t)sizeof(isp_stat_info_t));
	pixel_consistency_time->ion_share_id = (int32_t)pstNode->ion_share_id;
	(void)pixel_consistency_put_user_node(p_isp_ctx, pstNode);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01}
 * @ASIL{B}
 * @brief Return pixel_consistency statisics, get pixel_consistency user node and put into free list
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
int32_t pixel_consistency_release(isp_ctx_t *p_isp_ctx, isp_stat_info_t *stat_info)
{
	isp_stat_node_t *pstNode = (isp_stat_node_t *)HB_NULL;
	pstNode = pixel_consistency_get_user_node(p_isp_ctx, stat_info);
	if (pstNode == (HB_VOID *)HB_NULL) {
		LOG(LOG_ERR, "Get user node failed, invalid stat info, buf_idx %#x\n", stat_info->buf_idx);
		return HB_FAILURE;
	}
	/* put free */
	(void)pixel_consistency_put_free_node(p_isp_ctx, pstNode);
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01}
 * @ASIL{B}
 * @brief Initialize pixel_consistency statistics nodes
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t pixel_consistency_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t ret;
	uint32_t i;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	//uint32_t cached = 0;
	struct vbuf_group_info *p_group_info;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);
		return HB_FAILURE;
	}
	osal_spin_init(&p_isp_ctx->pixel_consistency.stat_list_spinlock); /*PRQA S 3334*/

	osal_spin_lock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	osal_list_head_init(&p_isp_ctx->pixel_consistency.stFreeList);
	osal_list_head_init(&p_isp_ctx->pixel_consistency.stBusyList);
	osal_list_head_init(&p_isp_ctx->pixel_consistency.stUserList);
	osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);

	for (i = 0; i < MAX_ISP_STAT_BUF_NUM; i++) {
		p_isp_ctx->pixel_consistency_viobuffer[slot_id][i].ion_cached = 0;
		p_isp_ctx->pixel_consistency_viobuffer[slot_id][i].ion_mmap = 1;
		p_group_info = &p_isp_ctx->pixel_consistency_viobuffer[slot_id][i].vgroup_info;
		p_group_info->bit_map = 1;
		p_group_info->is_alloc = 1;
		p_group_info->vbuf_type_mask = ISP_CDMA_BUFFER_TYPE;
		p_group_info->info[0].planeSize[0] = CONSISTENCY_SIZE_BYTES;
		p_group_info->info[0].buf_attr.planecount = 1;

		ret = vio_ion_alloc(&p_isp_ctx->pixel_consistency_viobuffer[slot_id][i]);
		if (ret < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]vio_ion_alloc fail, ret = %d \n", hw_id, slot_id, ret);
			return HB_VIO_ISP_NOMEM;
		}

		p_isp_ctx->pixel_consistency.astNode[i].stStatInfo.virt_addr = p_group_info->info[0].addr[0];
		if (IS_ERR_OR_NULL(p_isp_ctx->pixel_consistency.astNode[i].stStatInfo.virt_addr)) {
			LOG(LOG_ERR, "[hw%d][slot%d]vio_isp_ion_alloc fail !! vaddr is null \n", hw_id, slot_id);
			return -HB_VIO_ISP_NOMEM;
		}

		osal_spin_lock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
		p_isp_ctx->pixel_consistency.astNode[i].stStatInfo.phy_addr = p_group_info->info[0].paddr[0];
		p_isp_ctx->pixel_consistency.astNode[i].ion_share_id =
			p_isp_ctx->pixel_consistency_viobuffer[slot_id][i].vgroup_info.info[0].share_id[0];
		p_isp_ctx->pixel_consistency.astNode[i].stStatInfo.buf_idx = i;
		osal_list_add_tail(&p_isp_ctx->pixel_consistency.astNode[i].list, &p_isp_ctx->pixel_consistency.stFreeList);
		osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	}

	osal_spin_lock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	p_isp_ctx->isp_attr.isp_sw_ctrl.pixel_consistency_en = 1u;
	p_isp_ctx->pixel_consistency.u32BusyNum = 0;
	p_isp_ctx->pixel_consistency.u32UserNum = 0;
	p_isp_ctx->pixel_consistency.u32FreeNum = MAX_ISP_STAT_BUF_NUM;

	osal_spin_unlock(&p_isp_ctx->pixel_consistency.stat_list_spinlock);
	osal_waitqueue_init(&p_isp_ctx->pixel_consistency.stat_wait);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01}
 * @ASIL{B}
 * @brief Deinitialize pixel_consistency statistics nodes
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
int32_t pixel_consistency_deinit(uint32_t hw_id, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t i;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);

		return HB_FAILURE;
	}

	for (i = 0; i < MAX_ISP_STAT_BUF_NUM; i++) {
		if (p_isp_ctx->pixel_consistency_viobuffer[slot_id][i].ion_alloced != 0u)
			vio_ion_free(&p_isp_ctx->pixel_consistency_viobuffer[slot_id][i]);
	}

	return HB_SUCCESS;
}
#endif
