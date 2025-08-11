#ifndef __SENSOR_IQ_MATH_H__
#define __SENSOR_IQ_MATH_H__
#if defined __linux__
#include <linux/types.h>
#elif defined __QNX__
#include "osal.h"
#endif

typedef struct {
	uint32_t x, y;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} modulation_entry_32_t;

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
uint32_t calc_modulation_u32(uint32_t x, const modulation_entry_32_t *p_table, uint32_t table_len);
uint64_t calc_saturated_division(uint64_t numerator, uint64_t denominator, uint32_t bit_width, uint32_t is_negative);

#endif /* __ACAMERA_MATH_H__ */
