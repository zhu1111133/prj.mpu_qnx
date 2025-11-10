/**
 * @file: isp_frameid.c
 * @
 * @NO{S08E01C05}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#include "acamera.h"
#include "isp_drv.h"
#include "isp_frameid.h"

/**
 * @NO{S08E01C05U}
 * @ASIL{B}
 * @brief get free isp slot frame id node
 *
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[out] None
 *
 * @retval isp_frameid_node_t: isp frame id node value
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static isp_frameid_node_t *isp_frameid_get_free_node(isp_ctx_t *p_isp_ctx)
{
	isp_frameid_node_t *isp_frameid_node;
	uint64_t flags;

#ifdef __QNX__
	//delete after verified
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
#endif
	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->frameid_sets.isp_input_frameid.stFreeList)) {
		osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_frameid_node = osal_list_entry(p_isp_ctx->frameid_sets.isp_input_frameid.stFreeList.next, isp_frameid_node_t,
				      list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_frameid_node->list);
	p_isp_ctx->frameid_sets.isp_input_frameid.u32FreeNum--;
	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/

	return isp_frameid_node;
}

/**
 * @NO{S08E01C05U}
 * @ASIL{B}
 * @brief put free isp slot frame id node
 *
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[in] isp_frameid_node_t *isp_frameid_node: isp frameid node value;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_frameid_put_free_node(isp_ctx_t *p_isp_ctx, isp_frameid_node_t *isp_frameid_node)
{
	uint64_t flags;
	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
	if (isp_frameid_node == (isp_frameid_node_t *)HB_NULL) {
		osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_frameid_node->list, &p_isp_ctx->frameid_sets.isp_input_frameid.stFreeList);
	p_isp_ctx->frameid_sets.isp_input_frameid.u32FreeNum++;
	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C05U}
 * @ASIL{B}
 * @brief get isp slot input frame id node
 *
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[out] None
 *
 * @retval isp_frameid_node_t: isp frame id node value
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static isp_frameid_node_t *isp_get_input_frameid(isp_ctx_t *p_isp_ctx)
{
	uint64_t flags;
	isp_frameid_node_t *isp_frameid_node;

	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
	if (LIST_EMPTY_TURE == osal_list_empty(&p_isp_ctx->frameid_sets.isp_input_frameid.stInputList)) {
		osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	isp_frameid_node = osal_list_entry(p_isp_ctx->frameid_sets.isp_input_frameid.stInputList.next, isp_frameid_node_t,
				      list); /*PRQA S 2810,0497*/
	osal_list_del(&isp_frameid_node->list);
	p_isp_ctx->frameid_sets.isp_input_frameid.u32InputNum--;
	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/

	return isp_frameid_node;
}

/**
 * @NO{S08E01C05U}
 * @ASIL{B}
 * @brief put isp slot input frame id node
 *
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[in] isp_frameid_node_t *isp_frameid_node: isp frameid node value;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t isp_put_input_frameid(isp_ctx_t *p_isp_ctx, isp_frameid_node_t *isp_frameid_node)
{
	uint64_t flags;
	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
	if (isp_frameid_node == (isp_frameid_node_t *)HB_NULL) {
		osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/
		return HB_FAILURE;
	}

	osal_list_add_tail(&isp_frameid_node->list, &p_isp_ctx->frameid_sets.isp_input_frameid.stInputList);
	p_isp_ctx->frameid_sets.isp_input_frameid.u32InputNum++;
	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief clear isp slot input frame id node
 *
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_put_clear_input_list(isp_ctx_t *p_isp_ctx)
{
	isp_frameid_node_t *isp_frameid_node = (isp_frameid_node_t *)HB_NULL;

	while (p_isp_ctx->frameid_sets.isp_input_frameid.u32InputNum > 0u) {
		isp_frameid_node = isp_get_input_frameid(p_isp_ctx);
		if (isp_frameid_node == (HB_VOID *)HB_NULL) {
			return HB_FAILURE;
		}
		(HB_VOID) isp_frameid_put_free_node(p_isp_ctx, isp_frameid_node);
	}

	return HB_SUCCESS;
}

/**
  * @NO{S08E01C05I}
  * @ASIL{B}
  * @brief get frame id function for cim manual mode
  *
  * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
  * @param[in] acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr: global isp ctx ptr;
  * @param[out] struct frame_id_desc *frameid: frame id info struct;
  *
  * @retval zero: Success
  * @retval less than zero: Fail，return error code
  *
  * @data_read None
  * @data_updated None
  * @compatibility HW: J6
  * @compatibility SW: v1.0.0
  *
  * @callgraph
  * @callergraph
  * @design
  */
  //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t isp_get_frame_id_on_mcfe_end(isp_ctx_t *p_isp_ctx,
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, struct frame_id_desc *frameid, const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	uint32_t buf0_status = 0, buf1_status = 0;
	uint32_t hw_id, slot_id;
	module_mcfe_bufset_t *bufset;
	int32_t ret = HB_SUCCESS;

	if (((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) || ((struct frame_id_desc *)HB_NULL == frameid) ||
			(p_isp_ctx == (isp_ctx_t *)HB_NULL)) {
		LOG(LOG_ERR, "acamera_isp_ctx_ptr = %pK, frameid = %pK, p_isp_ctx = %pK", acamera_isp_ctx_ptr, frameid, p_isp_ctx);
		return HB_FAILURE;
	}
	hw_id = acamera_isp_ctx_ptr->hw_id;
	slot_id = acamera_isp_ctx_ptr->slot_id;

	if ((module_mcfe_bufset_t *)HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) {
		return HB_FAILURE;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0]) ||
	    ((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[1][0])) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]buff[0][0] = %pK, buff[1][0] = %pK", hw_id, slot_id,
		    p_isp_ctx->flow_id, bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);
		return HB_FAILURE;
	}
	buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type, bufset->buffs.buff[0][0]->index);
	buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type, bufset->buffs.buff[1][0]->index);

	if((buf0_status == ISP_BUFFER_STATUS_FILLED) || (buf1_status == ISP_BUFFER_STATUS_FILLED))
	{
		if((buf0_status == ISP_BUFFER_STATUS_FILLED) && (buf1_status == ISP_BUFFER_STATUS_FILLED)) {
			if (acamera_isp_ctx_ptr->frameid[0].frame_id < acamera_isp_ctx_ptr->frameid[1].frame_id) {
				(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[0], sizeof(acamera_isp_ctx_ptr->frameid[0]));
			} else {
				(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[1], sizeof(acamera_isp_ctx_ptr->frameid[1]));
			}
		} else {
			if (buf0_status == ISP_BUFFER_STATUS_FILLED){
				(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[0], sizeof(acamera_isp_ctx_ptr->frameid[0]));
			}
			if (buf1_status == ISP_BUFFER_STATUS_FILLED)
			{
				(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[1], sizeof(acamera_isp_ctx_ptr->frameid[1]));
			}
		}
	} else {
		LOG_PR_INFO("[hw%d][slot%d][S%d]manual FE end get buf0(%d)-buf1(%d), 0frame_id= %d, 1frame_id= %d, frameid(%d)",
			hw_id, slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status, acamera_isp_ctx_ptr->frameid[0].frame_id,
				acamera_isp_ctx_ptr->frameid[1].frame_id, frameid->frame_id);
		ret = HB_FAILURE;
	}

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]manual FE end get buf0(%d)-buf1(%d), 0frame_id= %d, 1frame_id= %d, frameid(%d)",
		hw_id, slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status, acamera_isp_ctx_ptr->frameid[0].frame_id,
			acamera_isp_ctx_ptr->frameid[1].frame_id, frameid->frame_id);
	LOG_ISP_TRACE("[hw%d][slot%d][S%d]FE b0s(%d)-b1s(%d), f0id(%d)-f1id(%d) fid(%d)", hw_id, slot_id, p_isp_ctx->flow_id,
		buf0_status, buf1_status, acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id, frameid->frame_id);
	return ret;
}

/**
 * @NO{S08E01C05U}
 * @ASIL{B}
 * @brief get frame id internal function for frame be start process
 *
 * @param[in] acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr: global isp ctx ptr;
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[in] buf0_status: isp slot hw buffer0 status;
 * @param[in] buf1_status: isp slot hw buffer1 status;
 * @param[out] struct frame_id_desc *frameid: frame id info struct;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void isp_fs_get_frame_id_internal(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, struct frame_id_desc *frameid,
					 isp_ctx_t *p_isp_ctx, uint32_t buf0_status, uint32_t buf1_status)
{
	uint32_t hw_id = acamera_isp_ctx_ptr->hw_id;
	uint32_t slot_id = acamera_isp_ctx_ptr->slot_id;

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]be start get buf0(%d)-buf1(%d), 0frame_id= %d, 1frame_id= %d, beset_frame(%d)",
		hw_id, slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status, acamera_isp_ctx_ptr->frameid[0].frame_id,
			acamera_isp_ctx_ptr->frameid[1].frame_id, p_isp_ctx->frameid_sets.be_start_list_frameid.frame_id);

	LOG_ISP_TRACE("[hw%d][slot%d][S%d]BS b0s(%d)-b1s(%d), 0fid= %d, 1fid= %d, besetfid(%d)",
		hw_id, slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status, acamera_isp_ctx_ptr->frameid[0].frame_id,
			acamera_isp_ctx_ptr->frameid[1].frame_id, p_isp_ctx->frameid_sets.be_start_list_frameid.frame_id);

	if (buf0_status == ISP_BUFFER_STATUS_READING) {
		if (0u == acamera_isp_ctx_ptr->frameid[0].frame_id) {
			(void)memcpy((void *)frameid, (const void *)&p_isp_ctx->frameid_sets.be_start_list_frameid,
				     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
		} else {
			(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[0],
				     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
			(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[0], 0,
						(uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
		}
	}
	if (buf1_status == ISP_BUFFER_STATUS_READING) {
		//solution for lost interrupt under pressure env.
		if (0u == acamera_isp_ctx_ptr->frameid[1].frame_id) {
			(void)memcpy((void *)frameid, (const void *)&p_isp_ctx->frameid_sets.be_start_list_frameid,
				     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[1]));
		} else {
			(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[1],
				     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[1]));
			(HB_VOID) system_memset((HB_VOID *)&acamera_isp_ctx_ptr->frameid[1], 0,
						(uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[1]));
		}
	}

	//need change to while 1, test for some times
	if ((frameid->frame_id > p_isp_ctx->frameid_sets.be_start_list_frameid.frame_id) && (0u != p_isp_ctx->frameid_sets.be_start_list_frameid.frame_id)) {
		isp_get_frameid_on_mcbe_start(hw_id, slot_id, p_isp_ctx,
						  &p_isp_ctx->frameid_sets.be_start_list_frameid);
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]frameid.frame_id = %d,p_isp_ctx->frameid_sets.be_start_list_frameid.frame_id = %d",
		    hw_id, slot_id, p_isp_ctx->flow_id, frameid->frame_id, p_isp_ctx->frameid_sets.be_start_list_frameid.frame_id);
	}
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief get frame id function for frame be start process
 *
 * @param[in] acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr: global isp ctx ptr;
 * @param[in] const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]: isp all slot hw buffer status;
 * @param[out] struct frame_id_desc *frameid: frame id info struct;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void isp_fs_get_frame_id(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, struct frame_id_desc *frameid,
			 const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	uint32_t buf0_status = 0, buf1_status = 0;
	uint32_t hw_id, slot_id;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	module_mcfe_bufset_t *bufset;

	if (((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) || ((struct frame_id_desc *)HB_NULL == frameid)) {
		LOG(LOG_ERR, "acamera_isp_ctx_ptr = %pK, frameid = %pK", acamera_isp_ctx_ptr, frameid);
		return;
	}
	hw_id = acamera_isp_ctx_ptr->hw_id;
	slot_id = acamera_isp_ctx_ptr->slot_id;

	if (acamera_isp_ctx_ptr->slot_id >= MODULE_MCFE_INPUT_PORT_MAX) {
		(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[0],
			     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
		return;
	}

	p_isp_ctx = isp_drv_get_ctx(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx is null", hw_id, slot_id);

		return;
	}

	if (HB_FALSE == p_isp_ctx->slot_init) {
		LOG(LOG_NOTICE, "[hw%d][slot%d] p_isp_ctx->slot_init = %d,  is not inited", hw_id, slot_id,
		    p_isp_ctx->slot_init);
		return;
	}

	if (SCHED_MODE_PASS_THRU == p_isp_ctx->isp_attr.sched_mode) {
		memcpy((void *)frameid, (void *)&p_isp_ctx->frameid_sets.fs_start_frameid,
		       (uint32_t)sizeof(p_isp_ctx->frameid_sets.fs_start_frameid));
		return;
	}


	if ((module_mcfe_bufset_t *)HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) {
		return;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0]) ||
	    ((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[1][0])) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]buff[0][0] = %pK, buff[1][0] = %pK", hw_id, slot_id,
		    p_isp_ctx->flow_id, bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);
		return;
	}

	buf0_status = buff_status[bufset->buffs.buff[0][0]->index];
	buf1_status = buff_status[bufset->buffs.buff[1][0]->index];
	isp_fs_get_frame_id_internal(acamera_isp_ctx_ptr, frameid, p_isp_ctx, buf0_status, buf1_status);
}

/**
 * @NO{S08E01C05U}
 * @ASIL{B}
 * @brief get frame id internal function for frame be end isp output process
 *
 * @param[in] acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr: global isp ctx ptr;
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[in] buf0_status: isp slot hw buffer0 status;
 * @param[in] buf1_status: isp slot hw buffer1 status;
 * @param[out] struct frame_id_desc *frameid: frame id info struct;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void isp_get_output_frame_id_internal(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, struct frame_id_desc *frameid,
					     isp_ctx_t *p_isp_ctx, uint32_t buf0_status, uint32_t buf1_status)
{
	//this is for no 1 statu is filled--writing when first interrupt is comming
	if ((0u == frameid->frame_id) && (p_isp_ctx->frameid_sets.fe_end_frameid.frame_id == 1u)) {
		(void)memcpy((void *)frameid, (const void *)&p_isp_ctx->frameid_sets.fe_end_frameid,
			     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
	} else {
		if (p_isp_ctx->frameid_sets.be_start_frameid.frame_id != 0u) {
			(void)memcpy((void *)frameid, (const void *)&p_isp_ctx->frameid_sets.be_start_frameid,
				     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
		} else // this is for first frame that be start is later then fe start
		{
			if (acamera_isp_ctx_ptr->frameid[0].frame_id > 0u)
				(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[0],
					     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[0]));
			if (acamera_isp_ctx_ptr->frameid[1].frame_id > 0u)
				(void)memcpy((void *)frameid, (const void *)&acamera_isp_ctx_ptr->frameid[1],
					     (uint32_t)sizeof(acamera_isp_ctx_ptr->frameid[1]));
		}
	}
	LOG(LOG_NOTICE,
	    "[hw%d][slot%d][S%d]buf0(%d)-buf1(%d), 0frame_id= %d, 1frame_id= %d, feframeid = %d,beframeid= %d, frameid= %d",
	    acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id, buf0_status, buf1_status,
	    acamera_isp_ctx_ptr->frameid[0].frame_id, acamera_isp_ctx_ptr->frameid[1].frame_id,
	    p_isp_ctx->frameid_sets.fe_end_frameid.frame_id, p_isp_ctx->frameid_sets.be_start_frameid.frame_id,
	    frameid->frame_id);
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief get frame id function for frame be end isp output process
 *
 * @param[in] acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr: global isp ctx ptr;
 * @param[out] struct frame_id_desc *frameid: frame id info struct;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void isp_get_output_frame_id(acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr, struct frame_id_desc *frameid)
{
	uint32_t buf0_status = 0, buf1_status = 0;
	uint32_t hw_id, slot_id;
	module_mcfe_bufset_t *bufset;

	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	if (((acamera_isp_ctx_ptr_t)HB_NULL == acamera_isp_ctx_ptr) ||
	    ((module_mcfe_bufset_t *)HB_NULL == acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw) ||
	    ((struct frame_id_desc *)HB_NULL == frameid)) {
		if ((acamera_isp_ctx_ptr_t)HB_NULL != acamera_isp_ctx_ptr)
			LOG(LOG_NOTICE,
			    "acamera_isp_ctx_ptr = %pK, acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw = %pK, frame_id = %pK",
			    acamera_isp_ctx_ptr, acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw, frameid);
		return;
	}
	hw_id = acamera_isp_ctx_ptr->hw_id;
	slot_id = acamera_isp_ctx_ptr->slot_id;

	if (acamera_isp_ctx_ptr->slot_id >= MODULE_MCFE_INPUT_PORT_MAX) {
		LOG(LOG_ERR, "[hw%d][slot%d]slot_id is not match, its must be [0, 3]", hw_id, slot_id);
		return;
	}

	p_isp_ctx = isp_drv_get_ctx(acamera_isp_ctx_ptr->hw_id, acamera_isp_ctx_ptr->slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx is null", hw_id, slot_id);
		return;
	}

	if (HB_FALSE == p_isp_ctx->slot_init) {
		LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx->slot_init = %d, is not inited", hw_id, slot_id,
		    p_isp_ctx->slot_init);
		return;
	}

	bufset = acamera_isp_ctx_ptr->fsmgr.mcfe_fsm.usecase_cfg.bufset_raw;
	if (((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[0][0]) ||
	    ((module_mcfe_buf_t *)HB_NULL == bufset->buffs.buff[1][0])) {
		LOG(LOG_ERR, "[hw%d][slot%d][S%d]buff[0][0] = %pK, buff[1][0] = %pK", hw_id, slot_id,
		    p_isp_ctx->flow_id, bufset->buffs.buff[0][0], bufset->buffs.buff[1][0]);
		return;
	}

	buf0_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[0][0]->type,
						bufset->buffs.buff[0][0]->index);
	buf1_status = mcfe_hwif_buff_status_get(acamera_isp_ctx_ptr->hw_id, bufset->buffs.buff[1][0]->type,
						bufset->buffs.buff[1][0]->index);

	isp_get_output_frame_id_internal(acamera_isp_ctx_ptr, frameid, p_isp_ctx, buf0_status, buf1_status);
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid update via cim frame start
 *
 * @param[in] struct vio_frame *vframe: cimdma vframe;
 * @param[out] struct frame_id_desc *frame_id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_get_frameid_on_mcbe_start(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx, struct frame_id_desc *frameid)
{
	isp_frameid_node_t *isp_frameid_node = (isp_frameid_node_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	isp_frameid_node = isp_get_input_frameid(p_isp_ctx);
	if (isp_frameid_node != (HB_VOID *)HB_NULL) {
		(HB_VOID) system_memcpy((HB_VOID *)frameid, (HB_VOID *)&isp_frameid_node->stframid,
					(uint32_t)sizeof(struct frame_id_desc));
		isp_frameid_put_free_node(p_isp_ctx, isp_frameid_node);
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]mcbe start be sets frame_id(%d), timestamps = %lld", hw_id, slot_id,
		    p_isp_ctx->flow_id, isp_frameid_node->stframid.frame_id, isp_frameid_node->stframid.timestamps);
		LOG_ISP_TRACE("[hw%d][slot%d][S%d]BE SETS fid(%d), timestamps = %lld", hw_id, slot_id,
			p_isp_ctx->flow_id, isp_frameid_node->stframid.frame_id, isp_frameid_node->stframid.timestamps);
	} else {
		(HB_VOID) system_memset((HB_VOID *)frameid, 0, (uint32_t)sizeof(struct frame_id_desc));
		LOG(LOG_DEBUG, "[hw%d][slot%d][S%d]isp_frameid_node is NULL", hw_id, slot_id, p_isp_ctx->flow_id);
		LOG_ISP_TRACE("[hw%d][slot%d][S%d]BE list node is NULL", hw_id, slot_id, p_isp_ctx->flow_id);
	}
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid init
 *
 * @param[in] hw_id: hw id;
 * @param[in] slot_id: isp slot id;
 * @param[out] timestamps: stats timestamps;
 * @param[out] frameid: stats frame id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_get_stats_done_timestamps(uint32_t hw_id, uint32_t slot_id, uint64_t *timestamps, uint32_t *frameid)
{
	isp_ctx_t *p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		*timestamps = 0;
		*frameid = 0;
		return HB_FAILURE;
	}
	if(p_isp_ctx->isp_attr.sched_mode != SCHED_MODE_PASS_THRU) {
		*timestamps = p_isp_ctx->frameid_sets.be_start_frameid.timestamps;
		*frameid = p_isp_ctx->frameid_sets.be_start_frameid.frame_id;
	} else {
		*timestamps = p_isp_ctx->frameid_sets.be_end_frameid.timestamps;
		*frameid = p_isp_ctx->frameid_sets.be_end_frameid.frame_id;
	}
	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]stats frame_id(%d), timestamps = %lld", hw_id, slot_id,
		p_isp_ctx->flow_id, *frameid, *timestamps);
	return HB_SUCCESS;
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid update via cim frame start
 *
 * @param[in] struct vio_frame *vframe: cimdma vframe;
 * @param[out] struct frame_id_desc *frame_id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_release_frameid_on_isp_mcfe_start(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx)
{
	isp_frameid_node_t *isp_frameid_node = (isp_frameid_node_t *)HB_NULL;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null", hw_id, slot_id, p_hw_ctx);
		return;
	}

	isp_frameid_node = isp_get_input_frameid(p_isp_ctx);
	if (isp_frameid_node != (HB_VOID *)HB_NULL) {
		isp_frameid_put_free_node(p_isp_ctx, isp_frameid_node);
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]release be sets frame_id(%d)", hw_id, slot_id,
		    p_isp_ctx->flow_id, isp_frameid_node->stframid.frame_id);
		LOG_ISP_TRACE("[hw%d][slot%d][S%d]fs release sets fid(%d)", hw_id, slot_id,
			p_isp_ctx->flow_id, isp_frameid_node->stframid.frame_id);
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]lst isp_frameid_node is NULL", hw_id, slot_id, p_isp_ctx->flow_id);
		LOG_ISP_TRACE("[hw%d][slot%d][S%d]fs list node is NULL", hw_id, slot_id, p_isp_ctx->flow_id);
	}
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid update via cim frame start
 *
 * @param[in] struct vio_frame *vframe: cimdma vframe;
 * @param[out] struct frame_id_desc *frame_id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_set_frameid_to_output_frame(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx, struct vio_frame *vframe)
{
	if (vframe == HB_NULL || p_isp_ctx == HB_NULL) {
		LOG(LOG_WARNING, "[hw%d][slot%d]raw-frameid is 0x%pK", hw_id, slot_id, vframe);
		return;
	}

	memcpy(&vframe->frameinfo.frameid, &p_isp_ctx->frameid_sets.be_start_frameid, (uint32_t)sizeof(struct frame_id_desc));
	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]isp output frame id = %d, be_start_list_frameid.frame_id=%d", hw_id, slot_id,
	    p_isp_ctx->flow_id, vframe->frameinfo.frameid.frame_id, p_isp_ctx->frameid_sets.be_start_list_frameid.frame_id);
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid update via cim frame start
 *
 * @param[in] struct vio_frame *vframe: cimdma vframe;
 * @param[out] struct frame_id_desc *frame_id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void isp_update_frameid_via_cim_frame_start(uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx,
					    struct frame_id_desc *raw_frameid)
{
	isp_frameid_node_t *isp_frameid_node = (isp_frameid_node_t *)HB_NULL;
	if (raw_frameid == HB_NULL) {
		LOG(LOG_WARNING, "[hw%d][slot%d]raw-frameid is 0x%pK", hw_id, slot_id, raw_frameid);
		return;
	}

	isp_frameid_node = isp_frameid_get_free_node(p_isp_ctx);
	if (isp_frameid_node != (HB_VOID *)HB_NULL) {
		(HB_VOID) system_memcpy((HB_VOID *)&isp_frameid_node->stframid, (HB_VOID *)raw_frameid,
					(uint32_t)sizeof(struct frame_id_desc));
		(HB_VOID) isp_put_input_frameid(p_isp_ctx, isp_frameid_node);
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]frame_id(%d), isp_frameid_node is NULL", hw_id, slot_id,
		    p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id);
		LOG_ISP_TRACE("[hw%d][slot%d][S%d]frame_id(%d),list node is NULL", hw_id, slot_id,
			p_isp_ctx->flow_id, p_isp_ctx->frameid_sets.fs_start_frameid.frame_id); /*PRQA S ALL*/
	}

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]cim -trans to isp frame_id(%d), timestamps = %lld", hw_id, slot_id,
		p_isp_ctx->flow_id, raw_frameid->frame_id, raw_frameid->timestamps);
	LOG_ISP_TRACE("[hw%d][slot%d][S%d]FS cim -trans to isp fid(%d), timestamps = %lld", hw_id, slot_id,
		p_isp_ctx->flow_id, raw_frameid->frame_id, raw_frameid->timestamps);
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid update via frame start
 *
 * @param[in] struct vio_frame *vframe: cimdma vframe;
 * @param[out] struct frame_id_desc *frame_id;
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_update_frameid_via_cimdma_buffer_done(uint32_t flow_id, isp_ctx_t *p_isp_ctx, struct vio_frame *vframe,
						  struct frame_id_desc *frame_id)
{
	int32_t ret = HB_SUCCESS;
	uint32_t hw_id, slot_id;
	isp_frameid_node_t *isp_frameid_node = (isp_frameid_node_t *)HB_NULL;

	ret = isp_get_hw_id_slot_id(flow_id, &hw_id, &slot_id);
	if (ret != 0) {
		LOG(LOG_ERR, "[S%d]get slot id failed, ret = %d", flow_id, ret);
		return HB_FAILURE;
	}

	if (vframe != NULL && frame_id != HB_NULL) {
		(void)memcpy((HB_VOID *)frame_id, (HB_VOID*)&vframe->frameinfo.frameid, (uint32_t)sizeof(struct frame_id_desc));
		(HB_VOID)system_memcpy((HB_VOID *)&p_isp_ctx->frameid_sets.fe_end_frameid,
					(HB_VOID *)&vframe->frameinfo.frameid, (uint32_t)sizeof(struct frame_id_desc));

		isp_frameid_node = isp_frameid_get_free_node(p_isp_ctx);
		if (isp_frameid_node != (HB_VOID *)HB_NULL) {
			(HB_VOID) system_memcpy((HB_VOID *)&isp_frameid_node->stframid, (HB_VOID *)frame_id,
						(uint32_t)sizeof(struct frame_id_desc));
			(HB_VOID) isp_put_input_frameid(p_isp_ctx, isp_frameid_node);
		} else {
			LOG(LOG_WARNING, "[hw%d][slot%d][S%d]frame_id(%d), isp_frameid_node is NULL", hw_id, slot_id,
			    flow_id, vframe->frameinfo.frameid.frame_id); /*PRQA S ALL*/
		}

		vio_set_stat_info(flow_id, ISP_MODULE, STAT_FS, frame_id->frame_id);

		LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]cimdma input frame id = %d, timestamps = %lld", hw_id, slot_id, flow_id,
		    frame_id->frame_id, frame_id->timestamps);
	} else {
		LOG(LOG_WARNING, "[hw%d][slot%d][S%d]cimdma input frame id incorrect", hw_id, slot_id, flow_id);
		return HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid update via frame start
 *
 * @param[in] uint32_t hw_id: hw id;
 * @param[in] isp_ctx_t *p_isp_ctx: point to struct isp_ctx_t global data;
 * @param[in] acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr: global isp ctx ptr;
 * @param[in]const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS]: input port buffer status;
 * @param[in] slot_id: isp slot id;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_update_frameid_via_frame_start(uint32_t hw_id, isp_ctx_t *p_isp_ctx,
					   acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr,
					   const uint8_t buff_status[ISP_INPUT_RAW_BUFFERS])
{
	isp_hw_ctx_t *p_hw_ctx;
	isp_fw_ctx_t *p_fw_ctx = HB_NULL;
	struct vio_node frameid_vnode= {0};

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if (p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_fw_ctx is = %pK null", hw_id, acamera_isp_ctx_ptr->slot_id,
		    p_hw_ctx);
		return HB_FAILURE;
	}

	p_fw_ctx = isp_drv_get_fw_ctx();
	if ((isp_fw_ctx_t *)HB_NULL == p_fw_ctx) {
		LOG(LOG_ERR, "p_fw_ctx is = %pK null!\n", p_fw_ctx);
		return HB_FAILURE;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason SYSSW_V_10.8_01
	frameid_vnode.flow_id = p_isp_ctx->flow_id;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (p_hw_ctx->sched_mode == SCHED_MODE_PASS_THRU  && acamera_isp_ctx_ptr->slot_id != 0u) {
		frameid_vnode.flow_id = p_hw_ctx->passthru_main_flow;
	}
#endif
	vio_get_frame_id(&frameid_vnode);
	(HB_VOID) system_memcpy((HB_VOID *)&p_isp_ctx->frameid_sets.fs_start_frameid,
				(HB_VOID *)&frameid_vnode.frameid, (uint32_t)sizeof(struct frame_id_desc));

	LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]fs_start_frameid frame_id(%d), p_hw_ctx->vnode[ctx_id].frameid.frame_id = %d", hw_id, acamera_isp_ctx_ptr->slot_id, p_isp_ctx->flow_id,
		p_isp_ctx->frameid_sets.fs_start_frameid.frame_id, frameid_vnode.frameid.frame_id);
	acamera_set_frame_id(acamera_isp_ctx_ptr, buff_status);

	return HB_SUCCESS;
}

/**
* @NO{S08E01C05I}
* @ASIL{B}
* @brief frameid update via cim frame start
*
* @param[in] struct vio_frame *vframe: cimdma vframe;
* @param[out] struct frame_id_desc *frame_id;
*
* @retval zero: Success
* @retval less than zero: Fail，return error code
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: v1.0.0
*
* @callgraph
* @callergraph
* @design
*/
void isp_update_frameid_via_be_end(uint32_t flow_id, uint32_t hw_id, uint32_t slot_id, isp_ctx_t *p_isp_ctx)
{
   (HB_VOID) system_memcpy((HB_VOID *)&p_isp_ctx->frameid_sets.be_end_frameid,
			   (HB_VOID *)&p_isp_ctx->frameid_sets.be_start_frameid, (uint32_t)sizeof(struct frame_id_desc));

   vio_set_stat_info(flow_id, ISP_MODULE, STAT_FE,
			p_isp_ctx->frameid_sets.be_end_frameid.frame_id);

   LOG(LOG_NOTICE, "[hw%d][slot%d][S%d]be end frame_id(%d), timestamps = %lld", hw_id, slot_id, flow_id,
	   p_isp_ctx->frameid_sets.be_end_frameid.frame_id, p_isp_ctx->frameid_sets.be_end_frameid.timestamps);
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid init
 *
 * @param[in] uint32_t hw_id: hw id;
 * @param[in] slot_id: isp slot id;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_frameid_init(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t i;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint64_t flags;

	acamera_isp_ctx_ptr_t p_acamera_ictx = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, slot_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	sensor_private_t *priv = (sensor_private_t *)p_acamera_ictx->fsmgr.sensor_fsm.drv_priv;
	sensor_param_t *cfg = &priv->param;
	if (NULL == cfg) {
		LOG(LOG_ERR, "[hw%d][slot%d]output_buf_init...p_isp_ctx = %pK, cfg = %pK ", hw_id, slot_id, p_isp_ctx,
		    cfg);
		return HB_FAILURE;
	}

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d] p_isp_ctx is null", hw_id, slot_id);

		return HB_FAILURE;
	}

	osal_raw_spin_lock_irqsave(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/;

	osal_list_head_init(&p_isp_ctx->frameid_sets.isp_input_frameid.stInputList);
	osal_list_head_init(&p_isp_ctx->frameid_sets.isp_input_frameid.stFreeList);

	for (i = 0; i < MAX_ISP_FRAME_COUNT_NUM; i++) {
		osal_list_add_tail(&p_isp_ctx->frameid_sets.isp_input_frameid.idNode[i].list,
			      &p_isp_ctx->frameid_sets.isp_input_frameid.stFreeList);
	}

	p_isp_ctx->frameid_sets.isp_input_frameid.u32InputNum = 0;
	p_isp_ctx->frameid_sets.isp_input_frameid.u32FreeNum = MAX_ISP_FRAME_COUNT_NUM;

	osal_raw_spin_unlock_irqrestore(&p_isp_ctx->isp_frameid_spinlock, &flags); /*PRQA S 2996*/;

	return HB_SUCCESS;
}

/**
 * @NO{S08E01C05I}
 * @ASIL{B}
 * @brief frameid deinit
 *
 * @param[in] uint32_t hw_id: hw id;
 * @param[in] slot_id: isp slot id;
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: v1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t isp_frameid_deinit(uint32_t hw_id, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null", hw_id, slot_id);

		return HB_FAILURE;
	}

	return HB_SUCCESS;
}
