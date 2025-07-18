/**
 * @file        memcpy.c
 * @brief       copy memory area
 * @details     The memcpy() function copies n bytes from memory area src to memory area dest.
 *              The memory areas must not overlap.  Use memmove(3) if the memory areas do overlap.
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
 * @NO{S03E04C02I0002}
 * @ASIL{D}
 * @brief Copy memory area
 * @param[out] dest: Memort destination address
 * @param[in] src: Memory start address
 * @param[in] n: Memory area size
 * @return A pointer to the memory area dest
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
void *memcpy(void *dest, const void *src, size_t n)
{
	char *cdest;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	const char *csrc = src;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cdest = dest;
	while (n-- > 0U) {
		*cdest++ = *csrc++;
	}

	return cdest;
}
