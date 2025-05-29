#ifndef __SENSOR_IQ_MATH_H__
#define __SENSOR_IQ_MATH_H__
#include "osal.h"


typedef struct {
	uint32_t x, y;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} modulation_entry_32_t;

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
uint32_t calc_modulation_u32(uint32_t x, const modulation_entry_32_t *p_table, uint32_t table_len);

#endif /* __ACAMERA_MATH_H__ */
