/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_STL_COMMON_H__
#define __ISP_STL_COMMON_H__ /*PRQA S 0603*/


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */


#define SHIT_2 (2u)
#define SHIT_5 (5u)

#define REG_OFFSET (3u)
#define BTI_NUM_8 (8)

#define WORD_BIT_NUM_31 (31u)
#define ONE_BYTE_MASK (0xffu)

/**
* @NO{S08E05C01}
* @enum isp_stl_fuc_e
* Describe Define Define isp stl function.
*/
typedef enum enum_isp_stl_fuc_e {
	ISP_STL_FUC_POWER_ON_BIST = 1,
	ISP_STL_FUC_RUNTIME_BIST_EN = 2,
	ISP_STL_FUC_RUNTIME_BIST_DISABLE = 3,
	ISP_STL_FUC_FAULT_INJECTION = 4,
	ISP_STL_FUC_REPEAT_FRAME_CHECK_EN = 5,
	ISP_STL_FUC_REPEAT_FRAME_CHECK_DISABLE = 6,

	ISP_STL_FUC__BUTT
} isp_stl_fuc_e;

typedef enum tag_safety_status_e {
	SAFETY_STATUS_START = 0,
	SAFETY_STATUS_DOWN = 1,

	SAFETY_STATUS_BUTT
} safety_status_e;



#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
