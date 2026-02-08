#include "sensor_iq_math.h"

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
uint32_t __attribute__((weak)) calc_modulation_u32(uint32_t x, const modulation_entry_32_t *p_table, uint32_t table_len)
{
	uint32_t data = 0;
	if ((p_table == NULL) || (table_len == 0u)) {
		data = 0u;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit_flag; 
	}

	if (x <= p_table->x) {
		data = p_table->y;
	} else if (x >= p_table[table_len - 1u].x) {
		data = p_table[table_len - 1u].y;
	} else {
		uint32_t i;
		for (i = 1u; i < table_len; ++i) {
			if (x < p_table[i].x) {
				break;
			}
		}
		if (p_table[i].x != p_table[i - 1u].x) {
			// 32-bit choosen to prevent overflows.
			uint32_t alpha = (x - p_table[i - 1u].x) * 256u /
					 (p_table[i].x - p_table[i - 1u].x); // division by zero is checked
			data = (uint32_t)(((uint64_t)p_table[i].y * alpha + (uint64_t)p_table[i - 1u].y * ((uint64_t)256u - alpha)) >> 8u);
		} else {
			data = p_table[i].y;
		}
	}

err_exit_flag:
	return data;
}

uint64_t calc_saturated_division(uint64_t numerator, uint64_t denominator, uint32_t bit_width, uint32_t is_negative) 
{
    if (denominator == 0u || numerator == 0u || bit_width == 0u || bit_width > 63u) {
	    return 0;
    }
    const uint64_t quotient = numerator / denominator;
    const uint32_t data_bits = bit_width - 1u;
    const uint64_t max_magnitude = (1ULL << data_bits) - 1u;
    const uint64_t saturated = (quotient > max_magnitude) ? max_magnitude : quotient;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason SYSSW_V_10.1_01
    const uint64_t sign_bit = (uint64_t)is_negative ? (1ULL << (uint64_t)data_bits) : (uint64_t)0;
    return (saturated | sign_bit) & ((1ULL << bit_width) - 1u);
}
