/**
 * @file        sys_clk.h
 * @brief       header file for system clock
 * @details     include clock interface layer driver interface
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SYS_CLK_H_
#define SYS_CLK_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define CLOCK_INVALID_FREQ    -1

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
int8_t i_clk_prepare(uint8_t sys, uint32_t freq);
void i_clk_enable(uint8_t sys);
uint32_t i_clk_get(uint8_t sys);

#endif  // SYS_CLK_H_
