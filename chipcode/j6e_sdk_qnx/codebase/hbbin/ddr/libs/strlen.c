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
size_t strlen(const char *str) {
	const char *s = str;
	while (*s) {
		s++;
	}
	ptrdiff_t len = s - str;
	if (len < 0) {
		return 0;
	}
	return (size_t)len;
}
