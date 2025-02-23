#ifndef __SENSOR_IQ_MATH_H__
#define __SENSOR_IQ_MATH_H__
#include "osal.h"


typedef struct {
	uint32_t x, y;
} modulation_entry_32_t;

uint32_t calc_modulation_u32(uint32_t x, const modulation_entry_32_t *p_table, uint32_t table_len);

#endif /* __ACAMERA_MATH_H__ */
