/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_STL_FAULT_H__
#define __ISP_STL_FAULT_H__ /*PRQA S 0603*/

#include "system_types.h"
#include "aid_fault.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
 * @NO{S08E05C01}
 * @def FUSA_STATUS_ADDR_START
 * isp fusa status register address start
 */
#define FUSA_STATUS_ADDR_START (0x1c48u)

/**
 * @NO{S08E05C01}
 * @def FUSA_SLOT_ADDR_START
 * isp fusa slot register address start
 */
#define FUSA_SLOT_ADDR_START (0x1cd8u)

/**
 * @NO{S08E05C01}
 * @def FUSA_STATUS_SLOT_BIT_NUM
 * isp fusa slot bit number
 */
#define FUSA_STATUS_SLOT_BIT_NUM (3u)

/**
 * @NO{S08E05C01}
 * @def FUSA_STATUS_SLOT_MASK
 * isp fusa slot bit number
 */
#define FUSA_STATUS_SLOT_MASK (0xfu)

/**
 * @NO{S08E05C01}
 * @def FUSA_SLOT_MULTIPLE_MASK
 * isp fusa multiole slot bits
 */
#define FUSA_SLOT_MULTIPLE_MASK (0x80u)

/**
 * @NO{S08E05C01}
 * @def ISP_FUSA_STATUS_NUM
 * isp fusa status counter
 */
#define ISP_FUSA_STATUS_NUM (548u)

#define DIM(x) (sizeof(x) / sizeof(x[0]))

#define VALUE_TO_STR(t, n, v)                               \
	({                                                  \
		int32_t __i;                                \
		const char *__str = (const char *)NULL;     \
		for (__i = 0; __i < (n); __i++) {           \
			if ((int32_t)(t[__i].value) == v) { \
				__str = t[__i].str;         \
				break;                      \
			}                                   \
		}                                           \
		__str;                                      \
	})


struct value_string {
	aid_fault_t value;
	const char *str;
};

/**
 * @NO{S08E05C01}
 * @def ISP_FUSA_ARRAY_NUM
 * isp fusa status counter
 */
#define ISP_FUSA_ARRAY_NUM (18)

//fusa error mask for all error
extern const uint32_t fault_interrupt_mask[ISP_FUSA_ARRAY_NUM];

//fusa error mask for mcfe error
extern const uint32_t fault_interrupt_input_0_mcfe_mask[ISP_FUSA_ARRAY_NUM];

//fusa error mask for mcfe error
extern const uint32_t fault_interrupt_input_1_mcfe_mask[ISP_FUSA_ARRAY_NUM];

//fusa error mask for mcfe error
extern const uint32_t fault_interrupt_input_2_mcfe_mask[ISP_FUSA_ARRAY_NUM];

//fusa error mask for mcfe error
extern const uint32_t fault_interrupt_input_3_mcfe_mask[ISP_FUSA_ARRAY_NUM];

//fusa error mask for mcbe error
extern const uint32_t fault_interrupt_mcbe_mask[ISP_FUSA_ARRAY_NUM];


extern const char *fault_status_to_str(uint32_t status);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
