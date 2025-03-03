/**
 * @file        hexdump.h
 * @brief       Provide memdump related interface
 * @details     For debugging, include memdump and so on
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef HEXDUMP_H_
#define HEXDUMP_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
void hexdump(const char *prefix_str, const void *buf, size_t len, bool ascii);
void hexdump_ex(const char *prefix_str, int prefix_type, int rowsize, int groupsize,
			const void *buf, size_t len, bool ascii);

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/


/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

#endif /* HEXDUMP_H_ */
