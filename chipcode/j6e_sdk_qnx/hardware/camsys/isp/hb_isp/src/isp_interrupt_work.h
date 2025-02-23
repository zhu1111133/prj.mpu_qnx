/** 
 * @file: isp_interrupt_work.h
 * @
 * @NO{S08E01C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_INTERRUPT_WORK_H__
#define __ISP_INTERRUPT_WORK_H__ /*PRQA S 0603*/

#include "isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */
extern isp_work_item_node_t *isp_interrupt_work_get_free_node(isp_hw_ctx_t *p_hw_ctx);
extern int32_t isp_interrupt_work_put_free_node(isp_hw_ctx_t *p_hw_ctx, isp_work_item_node_t *isp_work_item_node);
extern isp_work_item_node_t *isp_ctx_interrupt_work_get_input_node(isp_ctx_t *p_isp_ctx);
extern int32_t isp_ctx_interrupt_work_put_input_node(isp_ctx_t *p_isp_ctx, isp_work_item_node_t *isp_work_item_node);
extern int32_t isp_ctx_interrupt_work_clear_input_list(isp_hw_ctx_t *p_hw_ctx, isp_ctx_t *p_isp_ctx);
extern int32_t isp_work_item_init(uint32_t hw_id);
extern int32_t isp_ctx_work_item_init(uint32_t hw_id, uint32_t isp_pipe);
extern int32_t isp_work_item_deinit(uint32_t hw_id);
// extern int32_t isp_ctx_work_item_deinit(uint32_t hw_id, uint32_t isp_pipe);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
