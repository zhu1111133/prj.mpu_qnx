/**
 * @file        sys_testsuite.h
 * @brief       header file template
 * @details     header file to reference
 * @todo        Pending Reviews
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */
#ifndef SYS_TESTSUITE_H_
#define SYS_TESTSUITE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define EXIT_FAIL_NONSTARTER   0x01
#define EXIT_FAIL_ADDRESSLINES 0x02
#define EXIT_FAIL_OTHERTEST    0x04

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
uint8_t memtester(uintptr_t start_addr, uintptr_t end_addr, uint32_t loop_count);
int8_t simple_rw32(uintptr_t start_addr, size_t size, uint32_t step);
int8_t simple_rw64(uintptr_t start_addr, size_t size, uint32_t step);
size_t simple_get_ram_size(uintptr_t *base, size_t maxsize);

#endif  // SYS_TESTSUITE_H_
