/**
 * @file: isp_context.c
 * @
 * @NO{S08E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include "isp.h"


#include "isp_context.h"
#include "init.h"
#include "isp_drv.h"
#include "acamera.h"
#include "system_isp_io.h"

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get context node from stFreeList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @retval isp_context_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_context_node_t *context_get_free_node(isp_ctx_t *p_isp_ctx)
{
	isp_context_node_t *isp_context_node;
	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_context_buf.stFreeList)) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_context_node =
		(isp_context_node_t *)osal_list_entry(p_isp_ctx->isp_context_buf.stFreeList.next, isp_context_node_t, list);
	osal_list_del(&isp_context_node->list);
	p_isp_ctx->isp_context_buf.u32FreeNum--;
	return isp_context_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put context node into stFreeList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_context_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t context_put_free_node(isp_ctx_t *p_isp_ctx, isp_context_node_t *isp_context_node)
{
	if (isp_context_node == (isp_context_node_t *)HB_NULL) {
		return HB_FAILURE;
	}
	osal_list_add_tail(&isp_context_node->list, &p_isp_ctx->isp_context_buf.stFreeList);
	p_isp_ctx->isp_context_buf.u32FreeNum++;
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get the count of context node in stFreeList
 *
 * @param[in] *p_isp_ctx
 * @retval Free node count
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t context_get_free_node_count(isp_ctx_t *p_isp_ctx)
{
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		return 0;
	}
	return p_isp_ctx->isp_context_buf.u32FreeNum;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get context node from stBusyList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @retval isp_context_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_context_node_t *context_get_busy_node(isp_ctx_t *p_isp_ctx)
{
	isp_context_node_t *isp_context_node = (isp_context_node_t *)HB_NULL;
	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_context_buf.stBusyList)) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_context_node =
		(isp_context_node_t *)osal_list_entry(p_isp_ctx->isp_context_buf.stBusyList.next, isp_context_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_context_node->list);
	p_isp_ctx->isp_context_buf.u32BusyNum--;
	return isp_context_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get context node from stBusyList by frame_id in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] frame_id
 * @retval isp_context_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_context_node_t *context_get_busy_node_by_frameid(isp_ctx_t *p_isp_ctx, uint32_t frame_id)
{
	isp_context_node_t *isp_context_node = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(isp_context_node, &p_isp_ctx->isp_context_buf.stBusyList, list) { /*PRQA S 2810,0497*/
		if (isp_context_node->frame_id == frame_id) {
			osal_list_del(&isp_context_node->list);
			p_isp_ctx->isp_context_buf.u32BusyNum--;
			return isp_context_node;
		}
	}
	return NULL;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put context node into stBusyList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_context_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t context_put_busy_node(isp_ctx_t *p_isp_ctx, isp_context_node_t *isp_context_node)
{
	if (isp_context_node == (isp_context_node_t *)HB_NULL) {
		return HB_FAILURE;
	}
	osal_list_add_tail(&isp_context_node->list, &p_isp_ctx->isp_context_buf.stBusyList);
	p_isp_ctx->isp_context_buf.u32BusyNum++;
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Get context node from stBusyList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @retval Free node count
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t context_get_busy_node_count(isp_ctx_t *p_isp_ctx)
{
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		return 0;
	}
	return p_isp_ctx->isp_context_buf.u32BusyNum;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Clear busy list to BUSY_RESERVED
 *
 * @param[in] *p_isp_ctx
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void context_clear_busy_list(isp_ctx_t *p_isp_ctx)
{
	isp_context_node_t *isp_context_node = (isp_context_node_t *)HB_NULL;
	do {
		isp_context_node = context_get_busy_node(p_isp_ctx);
		context_put_free_node(p_isp_ctx, isp_context_node);
	} while (p_isp_ctx->isp_context_buf.u32BusyNum > BUSY_RESERVED);
	return;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put context node into stUserList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_context_node_t *context_get_user_node(isp_ctx_t *p_isp_ctx)
{
	isp_context_node_t *isp_context_node = (isp_context_node_t *)HB_NULL;
	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_context_buf.stUserList)) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_context_node =
		(isp_context_node_t *)osal_list_entry(p_isp_ctx->isp_context_buf.stUserList.next, isp_context_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_context_node->list);
	p_isp_ctx->isp_context_buf.u32UserNum--;

	return isp_context_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put context node into stUserList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_context_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t context_put_user_node(isp_ctx_t *p_isp_ctx, isp_context_node_t *isp_context_node)
{
	if (isp_context_node == (isp_context_node_t *)HB_NULL) {
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_context_node->list, &p_isp_ctx->isp_context_buf.stUserList);
	p_isp_ctx->isp_context_buf.u32UserNum++;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put context node into stTempList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @retval isp_context_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_context_node_t *context_get_temp_node(isp_ctx_t *p_isp_ctx)
{
	isp_context_node_t *isp_context_node = (isp_context_node_t *)HB_NULL;
	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_context_buf.stTempList)) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_context_node =
		(isp_context_node_t *)osal_list_entry(p_isp_ctx->isp_context_buf.stTempList.next, isp_context_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_context_node->list);
	p_isp_ctx->isp_context_buf.u32TempNum--;
	return isp_context_node;
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief Put context node into stTempList in isp_ctx_t
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_context_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t context_put_temp_node(isp_ctx_t *p_isp_ctx, isp_context_node_t *isp_context_node)
{
	if (isp_context_node == (isp_context_node_t *)HB_NULL) {
		return HB_FAILURE;
	}
	osal_list_add_tail(&isp_context_node->list, &p_isp_ctx->isp_context_buf.stTempList);
	p_isp_ctx->isp_context_buf.u32TempNum++;
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Initialize isp context nodes
 *
 * @param[in] hw_id
 * @param[in] slot_id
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
int32_t isp_context_mem_init(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t i;
	int32_t ret;
	isp_ctx_t *p_isp_ctx;
	void *vaddr = NULL;
	phys_addr_t paddr = 0;
	struct vbuf_group_info *p_group_info;
	uint32_t buf_num;
	uint32_t buf_en;

	isp_context_node_t *p_isp_context_node = (isp_context_node_t *)HB_NULL;
	isp_context_node_t *tmp_isp_context_node = (isp_context_node_t *)HB_NULL;
	void *virt_base;
	acamera_isp_ctx_ptr_t p_acamera_ctx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		return HB_FAILURE;
	}

	memset(&p_isp_ctx->ctx_buffer[slot_id], 0, sizeof(struct vio_buffer));
	buf_num = p_isp_ctx->isp_attr.isp_sw_ctrl.ctx_buf_en >> 16u;
	buf_en = p_isp_ctx->isp_attr.isp_sw_ctrl.ctx_buf_en & 0xffffu;
	if (buf_en == 0u) {
		buf_num = 0u;
	} else {
		if (buf_num == 0u) {
			buf_num = 12u;
			LOG_PR_INFO("[hw%d][slot%d] Implicit allocate 12 ctx buffers", hw_id, slot_id);
		}
	}

	if (buf_num != 0u) {
		p_isp_ctx->ctx_buffer[slot_id].ion_cached = 0;
		p_isp_ctx->ctx_buffer[slot_id].ion_mmap = 1;
		p_group_info = &p_isp_ctx->ctx_buffer[slot_id].vgroup_info;
		p_group_info->bit_map = 1;
		p_group_info->is_alloc = 1;
		p_group_info->vbuf_type_mask = ISP_CDMA_BUFFER_TYPE;
		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS],	## violation reason SYSSW_V_10.6_01
		p_group_info->info[0].planeSize[0] = (CONTEXT_SIZE * buf_num);
		p_group_info->info[0].buf_attr.planecount = 1;

		ret = vio_ion_alloc(&p_isp_ctx->ctx_buffer[slot_id]);
		if (ret < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]vio_ion_alloc fail, ret = %d", hw_id, slot_id, ret);
			return HB_VIO_ISP_NOMEM;
		}

		vaddr = p_group_info->info[0].addr[0];
		paddr = p_group_info->info[0].paddr[0];

		LOG_PR_INFO("[hw%d][slot%d]system_context_alloc: vaddr = %pK, paddr = 0x%llx", hw_id, slot_id, vaddr,
			paddr);
	}

	osal_spin_init(&p_isp_ctx->isp_context_buf.isp_context_spinlock); /*PRQA S 3334*/

	osal_spin_lock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
	osal_list_head_init(&p_isp_ctx->isp_context_buf.stFreeList);
	osal_list_head_init(&p_isp_ctx->isp_context_buf.stBusyList);
	osal_list_head_init(&p_isp_ctx->isp_context_buf.stUserList);
	osal_list_head_init(&p_isp_ctx->isp_context_buf.stTempList);
	p_isp_ctx->isp_context_buf.u32BusyNum = 0;
	p_isp_ctx->isp_context_buf.u32UserNum = 0;
	p_isp_ctx->isp_context_buf.u32FreeNum = 0;
	p_isp_ctx->isp_context_buf.u32TempNum = 0;
	p_isp_ctx->isp_context_buf.u32TotalNum = buf_num;
	osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);

	osal_waitqueue_init(&p_isp_ctx->isp_context_buf.context_wait);

	for (i = 0; i < buf_num; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
		p_isp_context_node = (isp_context_node_t *)osal_kzalloc(sizeof(isp_context_node_t), OSAL_KMALLOC_KERNEL);
		if (p_isp_context_node == (isp_context_node_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp kmalloc failed", hw_id, slot_id);
			return HB_FAILURE;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		p_isp_context_node->virt_addr = vaddr + i * CONTEXT_SIZE;
		p_isp_context_node->phy_addr = paddr + i * (uint64_t)CONTEXT_SIZE;
		p_isp_context_node->ion_share_id = (int32_t)p_group_info->info[0].share_id[0];
		p_isp_context_node->offset = CONTEXT_SIZE;
		p_isp_context_node->index = i;
		ret = context_put_free_node(p_isp_ctx, p_isp_context_node);
		if (ret < 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp context put free node failed", hw_id, slot_id);
			return HB_FAILURE;
		}
	}

	if (buf_num != 0u) {
		osal_spin_lock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
		tmp_isp_context_node = context_get_free_node(p_isp_ctx);
		if (tmp_isp_context_node == (isp_context_node_t *)HB_NULL) {
			osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
			LOG(LOG_ERR, "[hw%d][slot%d]isp get free node failed", hw_id, slot_id);
			return HB_FAILURE;
		}
		tmp_isp_context_node->frame_id = 1;
		tmp_isp_context_node->timestamp = p_isp_ctx->frameid_sets.be_end_frameid.timestamps;

		virt_base = (void *)p_acamera_ctx->settings.virt_isp_base;
		memcpy((void *)tmp_isp_context_node->virt_addr, virt_base, 0x4000);

		ret = context_put_temp_node(p_isp_ctx, tmp_isp_context_node);
		if (ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp put temp node failed", hw_id, slot_id);
		}
		osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
	}
	LOG(LOG_NOTICE, "[hw%d][slot%d] ctx buf cnt %d", hw_id, slot_id, buf_num);
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Deinitialize isp context nodes
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void isp_context_mem_free(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t i;
	uint32_t count;
	isp_context_node_t *isp_context_node = (isp_context_node_t *)HB_NULL;
	isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);

	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		return;
	}

	osal_spin_lock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
	count = p_isp_ctx->isp_context_buf.u32BusyNum;
	for (i = 0; i < count; i++) {
		isp_context_node = context_get_busy_node(p_isp_ctx);
		if (isp_context_node != (isp_context_node_t *)HB_NULL) {
			osal_kfree(isp_context_node);
			isp_context_node = (isp_context_node_t *)HB_NULL;
			p_isp_ctx->isp_context_buf.u32TotalNum--;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]get busy node failed", hw_id, slot_id);
		}
	}
	count = p_isp_ctx->isp_context_buf.u32FreeNum;
	for (i = 0; i < count; i++) {
		isp_context_node = context_get_free_node(p_isp_ctx);
		if (isp_context_node != (isp_context_node_t *)HB_NULL) {
			osal_kfree(isp_context_node);
			isp_context_node = (isp_context_node_t *)HB_NULL;
			p_isp_ctx->isp_context_buf.u32TotalNum--;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]get free node failed", hw_id, slot_id);
		}
	}
	count = p_isp_ctx->isp_context_buf.u32UserNum;
	for (i = 0; i < count; i++) {
		isp_context_node = context_get_user_node(p_isp_ctx);
		if (isp_context_node != (isp_context_node_t *)HB_NULL) {
			osal_kfree(isp_context_node);
			isp_context_node = (isp_context_node_t *)HB_NULL;
			p_isp_ctx->isp_context_buf.u32TotalNum--;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]get user node failed", hw_id, slot_id);
		}
	}
	count = p_isp_ctx->isp_context_buf.u32TempNum;
	for (i = 0; i < count; i++) {
		isp_context_node = context_get_temp_node(p_isp_ctx);
		if (isp_context_node != (isp_context_node_t *)HB_NULL) {
			osal_kfree(isp_context_node);
			isp_context_node = (isp_context_node_t *)HB_NULL;
			p_isp_ctx->isp_context_buf.u32TotalNum--;
		} else {
			LOG(LOG_ERR, "[hw%d][slot%d]get temp node failed", hw_id, slot_id);
		}
	}
	osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
	LOG(LOG_NOTICE, "[hw%d][slot%d]Free isp context node finished total node num = %d", hw_id, slot_id,
	    p_isp_ctx->isp_context_buf.u32TotalNum);

	if (p_isp_ctx->ctx_buffer[slot_id].ion_alloced != 0u)
		vio_ion_free(&p_isp_ctx->ctx_buffer[slot_id]);
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Get node from free_node_list and dump context data from cmda
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] event
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void isp_dump_context(uint32_t hw_id, uint32_t slot_id, acamera_irq_t event)
{
	uint32_t free_node_count;
	int32_t ret;
	void *virt_base;
	isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	acamera_isp_ctx_ptr_t p_acamera_ctx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	isp_hw_ctx_t *p_hw_ctx = (isp_hw_ctx_t *)HB_NULL;

	isp_context_node_t *tmp_isp_context_node = (isp_context_node_t *)HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_fw_ctx = %pK, is null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp get ctx failed", hw_id, slot_id);
		return;
	}

	if (event == ACAMERA_IRQ_BE_FRAME_START) {
		osal_spin_lock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
		tmp_isp_context_node = context_get_temp_node(p_isp_ctx);
		if (tmp_isp_context_node == (isp_context_node_t *)HB_NULL) {
			osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
			LOG(LOG_DEBUG, "[hw%d][slot%d]isp get temp node failed", hw_id, slot_id);
			return;
		}
		if (tmp_isp_context_node->frame_id == 1u) {
			tmp_isp_context_node->timestamp = p_isp_ctx->frameid_sets.be_start_frameid.timestamps;
		} else {
			osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
			return;
		}

		virt_base = p_acamera_ctx->settings.virt_isp_base;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		memcpy((void*)tmp_isp_context_node->virt_addr + CONTEXT_OFFSET, virt_base + CONTEXT_OFFSET,
				CONTEXT_SIZE - CONTEXT_OFFSET);
		ret = context_put_busy_node(p_isp_ctx, tmp_isp_context_node);
		osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
		if (ret != HB_SUCCESS) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp put busy node failed", hw_id, slot_id);
		} else {
			osal_wake_up_interruptible(&p_isp_ctx->isp_context_buf.context_wait);
		}
	} else if (event == ACAMERA_IRQ_BE_FRAME_END) {
		osal_spin_lock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
		free_node_count = context_get_free_node_count(p_isp_ctx);
		if (0u == free_node_count) {
			LOG(LOG_INFO, "[hw%d][slot%d]clear busy list", hw_id, slot_id);
			context_clear_busy_list(p_isp_ctx);
		}
		tmp_isp_context_node = context_get_free_node(p_isp_ctx);
		if (tmp_isp_context_node == (isp_context_node_t *)HB_NULL) {
			osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
			LOG(LOG_ERR, "[hw%d][slot%d]isp get free node failed", hw_id, slot_id);
			return;
		}
		if (SCHED_MODE_PASS_THRU == p_hw_ctx->sched_mode) {
			tmp_isp_context_node->frame_id = p_isp_ctx->frameid_sets.be_end_frameid.frame_id + 1u;
			tmp_isp_context_node->timestamp = p_isp_ctx->frameid_sets.be_end_frameid.timestamps;
		} else {
			tmp_isp_context_node->frame_id = p_isp_ctx->frameid_sets.be_start_frameid.frame_id + 1u;
			tmp_isp_context_node->timestamp = p_isp_ctx->frameid_sets.be_start_frameid.timestamps;
		}
		virt_base = (void *)p_acamera_ctx->settings.virt_isp_base;
		memcpy((void *)tmp_isp_context_node->virt_addr, virt_base, 0x4000);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		memcpy((void *)tmp_isp_context_node->virt_addr + CONTEXT_OFFSET, virt_base + CONTEXT_OFFSET,
				CONTEXT_SIZE - CONTEXT_OFFSET);
		ret = context_put_busy_node(p_isp_ctx, tmp_isp_context_node);
		if (ret) {
			LOG(LOG_ERR, "[hw%d][slot%d]isp put temp node failed", hw_id, slot_id);
		}
		osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]invaild event dump context", hw_id, slot_id);
	}
}

/**
 * @NO{S08E01C01U}
 * @ASIL{B}
 * @brief isp get context from busy to user
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] event
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static isp_context_node_t *isp_get_context_from_busy_to_user(uint32_t hw_id, uint32_t slot_id,
								      isp_ctx_t *p_isp_ctx, uint32_t frame_id)
{
	isp_context_node_t *p_isp_context_node = (isp_context_node_t *)HB_NULL;

	osal_spin_lock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
	if (frame_id != 0u) {
		p_isp_context_node = context_get_busy_node_by_frameid(p_isp_ctx, frame_id);
	}
	if (p_isp_context_node == (isp_context_node_t *)HB_NULL) {
		p_isp_context_node = context_get_busy_node(p_isp_ctx);
		if (p_isp_context_node == (isp_context_node_t *)HB_NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]get context busy node failed", hw_id, slot_id);
		} else {
			LOG(LOG_WARNING,
			    "[hw%d][slot%d]find context frame_id%d in busylist, pop frame id%d", hw_id,
			    slot_id, frame_id, p_isp_context_node->frame_id);
		}
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d]find context by frame_id%d success, index = %d", hw_id, slot_id,
		    frame_id, p_isp_context_node->index);
	}
	context_put_user_node(p_isp_ctx, p_isp_context_node);
	osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);

	return p_isp_context_node;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Get context node from busy list and put into user list
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @param[in] timeout
 * @param[in] frame_id
 * @retval isp_context_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS]
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
isp_context_node_t *isp_get_context_timeout(uint32_t hw_id, uint32_t slot_id, int32_t timeout, uint32_t frame_id)
{
	int64_t ret = 0;

	isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp get ctx failed", hw_id, slot_id);
		return (isp_context_node_t *)HB_NULL;
	}

	// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10_1_01
	// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
	// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	ret = osal_wait_event_interruptible_timeout(p_isp_ctx->isp_context_buf.context_wait,
					       context_get_busy_node_count(p_isp_ctx) != 0u,
					       (uint32_t)timeout);
	if (ret < 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp get context interrupted by signal! ret=%lld", hw_id, slot_id, ret);
		return (isp_context_node_t *)HB_NULL;
	} else if (ret == 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp get context timeout! ret=%lld", hw_id, slot_id, ret);
		return (isp_context_node_t *)HB_NULL;
	} else {
		return isp_get_context_from_busy_to_user(hw_id, slot_id, p_isp_ctx, frame_id);
	}
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Remove one node from user list to free list
 *
 * @param[in] hw_id
 * @param[in] slot_id
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void isp_free_context(uint32_t hw_id, uint32_t slot_id)
{
	isp_context_node_t *p_isp_context_node = (isp_context_node_t *)HB_NULL;
	isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]isp get ctx failed", hw_id, slot_id);
		return;
	}
	osal_spin_lock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
	p_isp_context_node = context_get_user_node(p_isp_ctx);
	context_put_free_node(p_isp_ctx, p_isp_context_node);
	osal_spin_unlock(&p_isp_ctx->isp_context_buf.isp_context_spinlock);
}
