/**
 * @file        memset.c
 * @brief       fill memory with a constant byte
 * @details     The memset() function fills the first n bytes of the memory area pointed to by s with the constant byte
 * c.
 * @author      peng.liu@horizon.ai
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <string.h>
#include <io/sys_io.h>

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/

/**
 * @NO{S03E04C02I0001}
 * @ASIL{D}
 * @brief Fill memory with a constant byte
 * @param[out] dest: Memort destination address
 * @param[in] c: Constant byte
 * @param[in] size: Memory area size
 * @return A pointer to the memory area dest
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
void *memset(void *dest, int c, size_t size)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	unsigned char *d = (unsigned char *)dest;

	while (size-- > 0U) {
		*d++ = (unsigned char)c;
	}

	return dest;
}
#endif

/* coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01 */
static void *early_memset(void *m, int32_t c, size_t n)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	uint8_t *s = (uint8_t *) m;
	uint32_t i = 0x0;
	uintptr_t buffer = 0x0;
	uintptr_t *aligned_addr = NULL;
	uint32_t d = (uint32_t)c & 0xffU;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_02
	while ((uintptr_t)s & (sizeof(uintptr_t) - 1U)) {
		if (n--) {
			*s++ = (uint8_t)c;
		} else {
			return m;
		}
	}

	if (n >= sizeof(uintptr_t)) {
		/* If we get this far, we know that n is large and s is word-aligned. */
		aligned_addr = (uintptr_t *)s;

		/* Store D into each char sized location in BUFFER so that
		   we can set large blocks quickly.  */
		buffer = (uintptr_t)(((uintptr_t)d << 8) | (uintptr_t)d);
		buffer |= (buffer << 16);
		for (i = 32; i < sizeof(uintptr_t) * 8U; i <<= 1) {
			buffer = (buffer << i) | buffer;
		}

		/* Unroll the loop.  */
		while (n >= sizeof(uintptr_t) * 4U) {
			*aligned_addr++ = buffer;
			*aligned_addr++ = buffer;
			*aligned_addr++ = buffer;
			*aligned_addr++ = buffer;
			n -= 4U * sizeof(uintptr_t);
		}

		while (n >= sizeof(uintptr_t)) {
			*aligned_addr++ = buffer;
			n -= sizeof(uintptr_t);
		}
		/* Pick up the remainder with a bytewise loop.  */
		s = (char*)aligned_addr;
    }

	while (n--) {
		*s++ = (uint8_t) c;
	}
	return m;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
uint32_t arch_zero_block(void *addr, uint32_t size)
{
	early_memset(addr, 0, size);

	return 0;
}
