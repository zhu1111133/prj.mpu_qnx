/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_STL_INIT_H__
#define __ISP_STL_INIT_H__ /*PRQA S 0603*/

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
 * @NO{S08E05C01}
 * @def TEST_RUNNER_REFERENCE_SLOT_ID
 * reference slot id
 */
#define TEST_RUNNER_REFERENCE_SLOT_ID (0U)

/**
 * @NO{S08E05C01}
 * @def ISP_SLOT_12_FIELD_MASK
 * the safety slot interrupt mask
 */
#define ISP_SLOT_12_FIELD_MASK (0x10000u)

/**
 * @NO{S08E05C01}
 * @def ISP_MOB_POST_SAFETY_SLOT_INDEX
 * the post test slot index
 */
#define ISP_MOB_POST_SAFETY_SLOT_INDEX (0u)

/**
 * @NO{S08E05C01}
 * @def DS_REF_SAFETY_SLOT_ID
 * Reference safety slot ID configuration.
 * This option is only for the POST mode where no mission slots are expected to run.
 */

#define DS_REF_SAFETY_SLOT_ID ( 0u )

/*isp safety slot buffer for rawbuffer & outputbuffer */
#define ISP_STL_ION_BUFFER_NUM (2u)
#define ISP_STL_ION_BUFFER_SIZE (MAX_WIDTH * MAX_HEIGHT)
#define ISP_STL_ION_TOTAL_SIZE (ISP_STL_ION_BUFFER_SIZE * ISP_STL_ION_BUFFER_NUM)


extern int32_t aid_safety_config_init(uint32_t hw_id);
extern int32_t aid_safety_config_deinit(uint32_t hw_id);
extern int32_t isp_stl_post_tests(uint32_t hw_id);

extern void isp_stl_init(uint32_t hw_id, uint32_t ref_slot);
extern int32_t isp_stl_deinit(uint32_t hw_id);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
