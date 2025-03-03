/**
 * @file        sys_timer.h
 * @brief       header file for system timer
 * @details     include timer interface layer driver interface
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SYS_TIMER_H_
#define SYS_TIMER_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <generated/autoconf.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
void i_timer_init(void);
void i_udelay(uint32_t usec);
void i_mdelay(uint32_t msec);
uint64_t i_get_time_us(void);

#endif  // SYS_TIMER_H_
