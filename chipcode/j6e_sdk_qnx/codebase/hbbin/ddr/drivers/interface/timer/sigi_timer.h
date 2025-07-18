/**
 * @file        sigi_timer.h
 * @brief       timer header file for sigi timer driver
 * @details     include timer resource for sigi timer driver
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SIGI_TIMER_H_
#define SIGI_TIMER_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
void arch_timer_init(void);
void udelay(uint32_t usec);
void mdelay(uint32_t msec);
uint64_t arch_timer_get_usec(void);
bool arch_timer_get_stat(void);

#endif  // SIGI_TIMER_H_
