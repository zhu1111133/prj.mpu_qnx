/**
 * @file: isp_interrupt_work.c
 * @
 * @NO{S08E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */
#include "acamera.h"
#include "isp_interrupt_work.h"
#include "isp_drv.h"
/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Get interrupt work free node from total linked list
 *
 * @param[in] *p_hw_ctx
 * @retval isp_work_item_node_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
isp_work_item_node_t *isp_interrupt_work_get_free_node(isp_hw_ctx_t *p_hw_ctx)
{
	isp_work_item_node_t *isp_work_item_node = (isp_work_item_node_t *)HB_NULL;
	uint64_t flags;

	osal_raw_spin_lock_irqsave(&p_hw_ctx->isp_work_spinlock, &flags); /*PRQA S 2996*/
	if (LIST_EMPTY_TURE == osal_list_empty(&p_hw_ctx->isp_work_item.stFreeList)) {
		osal_raw_spin_unlock_irqrestore(&p_hw_ctx->isp_work_spinlock, &flags); /*PRQA S 2996*/
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_work_item_node =
		osal_list_entry(p_hw_ctx->isp_work_item.stFreeList.next, isp_work_item_node_t, list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_work_item_node->list);
	p_hw_ctx->isp_work_item.u32FreeNum--;
	osal_raw_spin_unlock_irqrestore(&p_hw_ctx->isp_work_spinlock, &flags); /*PRQA S 2996*/

	return isp_work_item_node;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Put interrupt work free node to total linked list
 *
 * @param[in] *p_hw_ctx
 * @param[in] *isp_work_item_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_interrupt_work_put_free_node(isp_hw_ctx_t *p_hw_ctx, isp_work_item_node_t *isp_work_item_node)
{
	uint64_t flags;

	osal_raw_spin_lock_irqsave(&p_hw_ctx->isp_work_spinlock, &flags); /*PRQA S 2996*/
	if (isp_work_item_node == (isp_work_item_node_t *)HB_NULL) {
		osal_raw_spin_unlock_irqrestore(&p_hw_ctx->isp_work_spinlock, &flags); /*PRQA S 2996*/
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_work_item_node->list, &p_hw_ctx->isp_work_item.stFreeList);
	p_hw_ctx->isp_work_item.u32FreeNum++;
	osal_raw_spin_unlock_irqrestore(&p_hw_ctx->isp_work_spinlock, &flags); /*PRQA S 2996*/

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Get interrupt work input node from per-context linked list
 *
 * @param[in] *p_isp_ctx
 * @retval isp_work_item_node_t*
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
isp_work_item_node_t *isp_ctx_interrupt_work_get_input_node(isp_ctx_t *p_isp_ctx)
{
	uint64_t flags;
	isp_work_item_node_t *isp_work_item_node;

	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_ctx_work_spinlock, &flags); /*PRQA S 2996*/
	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->isp_ctx_work_item.stInputList)) {
		osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_ctx_work_spinlock, &flags); /*PRQA S 2996*/
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_work_item_node = osal_list_entry(p_isp_ctx->isp_ctx_work_item.stInputList.next, isp_work_item_node_t,
					list); /*PRQA S 2810,0497*/

	osal_list_del(&isp_work_item_node->list);
	p_isp_ctx->isp_ctx_work_item.u32InputNum--;
	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_ctx_work_spinlock, &flags); /*PRQA S 2996*/

	return isp_work_item_node;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Put interrupt work input node to per-context linked list
 *
 * @param[in] *p_isp_ctx
 * @param[in] *isp_work_item_node
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_ctx_interrupt_work_put_input_node(isp_ctx_t *p_isp_ctx, isp_work_item_node_t *isp_work_item_node)
{
	uint64_t flags;

	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_ctx_work_spinlock, &flags); /*PRQA S 2996*/
	if (isp_work_item_node == (isp_work_item_node_t *)HB_NULL) {
		osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_ctx_work_spinlock, &flags); /*PRQA S 2996*/
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_work_item_node->list, &p_isp_ctx->isp_ctx_work_item.stInputList);
	p_isp_ctx->isp_ctx_work_item.u32InputNum++;

	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_ctx_work_spinlock, &flags); /*PRQA S 2996*/

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Clear per-context input nodes and return to total free linked list
 *
 * @param[in] *p_hw_ctx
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
int32_t isp_ctx_interrupt_work_clear_input_list(isp_hw_ctx_t *p_hw_ctx, isp_ctx_t *p_isp_ctx)
{
	isp_work_item_node_t *isp_work_item_node;

	while (p_isp_ctx->isp_ctx_work_item.u32InputNum > 0u) {
		isp_work_item_node = isp_ctx_interrupt_work_get_input_node(p_isp_ctx);
		if (isp_work_item_node == (HB_VOID *)HB_NULL) {
			return HB_FAILURE;
		}
		isp_interrupt_work_put_free_node(p_hw_ctx, isp_work_item_node);
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Init total interrupt work list
 *
 * @param[in] hw_id
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_work_item_init(uint32_t hw_id)
{
	uint32_t i;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	uint64_t flags;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx is = %pK null!\n", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}
	osal_raw_spin_init(&p_hw_ctx->isp_work_spinlock);

	osal_raw_spin_lock_irqsave(&p_hw_ctx->isp_work_spinlock, &flags);

	osal_list_head_init(&p_hw_ctx->isp_work_item.stFreeList);

	for (i = 0; i < MAX_ISP_INTERRUPT_WORK; i++) {
		osal_list_add_tail(&p_hw_ctx->isp_work_item.idNode[i].list, &p_hw_ctx->isp_work_item.stFreeList);
	}
	p_hw_ctx->isp_work_item.u32FreeNum = MAX_ISP_INTERRUPT_WORK;

	osal_raw_spin_unlock_irqrestore(&p_hw_ctx->isp_work_spinlock, &flags);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Init per-context interrupt work list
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
int32_t isp_ctx_work_item_init(uint32_t hw_id, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint64_t flags;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx is null!\n", hw_id, slot_id);

		return HB_FAILURE;
	}

	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_ctx_work_spinlock, &flags);
	osal_list_head_init(&p_isp_ctx->isp_ctx_work_item.stInputList);
	p_isp_ctx->isp_ctx_work_item.u32InputNum = 0;
	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_ctx_work_spinlock, &flags);

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C01I}
 * @ASIL{B}
 * @brief Deinit total interrupt work list
 *
 * @param[in] hw_id
 * @retval < 0:Failure
 * @retval = 0:Success
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_work_item_deinit(uint32_t hw_id)
{
	return HB_SUCCESS;
}

