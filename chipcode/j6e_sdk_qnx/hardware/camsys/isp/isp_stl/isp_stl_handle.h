/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_STL_HANDLE_H__
#define __ISP_STL_HANDLE_H__ /*PRQA S 0603*/

#include <hobot_diag.h>
#include "system_types.h"

#include "aid_fault.h"
#include "aid_module.h"
#include "aid_module_status.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
* @NO{S08E05C01}
* @enum module_id_t
* Describe Define module_id.
*/
typedef enum module_id_s {
	module_id_mcfe, /**mcfe mode check*/
	module_id_mcbe, /**mcbe mode check*/
	number_of_module_ids
} module_id_t;


extern int32_t isp_hw_fault_status_check(uint32_t hw_id);
extern int32_t isp_hw_fault_status_mcfe_check(uint32_t hw_id, uint32_t isp_pipe, uint32_t frameid);
extern int32_t isp_hw_fault_status_mcbe_check(uint32_t hw_id, uint32_t isp_pipe, uint32_t frameid);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
