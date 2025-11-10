/** 
 * @file: isp_context.h
 * @
 * @NO{S08E01C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2022 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_CONTEXT_H__
#define __ISP_CONTEXT_H__ /*PRQA S 0603*/

#include "isp.h"

extern int32_t isp_context_mem_init(uint32_t hw_id, uint32_t isp_pipe);
extern void isp_context_mem_free(uint32_t hw_id, uint32_t isp_pipe);
extern void isp_free_context(uint32_t hw_id, uint32_t isp_pipe);
extern void isp_dump_context(uint32_t hw_id, uint32_t isp_pipe, acamera_irq_t event);
extern isp_context_node_t *isp_get_context_timeout(uint32_t hw_id, uint32_t isp_pipe, int32_t timeout,
						   uint32_t frame_id);
#endif
