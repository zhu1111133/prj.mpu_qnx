/**
 * @file        i_timer_weak.c
 * @brief       general peripherals interface - timer interface
 * @details     implement the timer general peripheral interface definition, prevent compilation errors
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdbool.h>
#include <assert.h>
#include <compiler/compiler-gcc.h>
#include <interface/sys_console.h>
#include <interface/sys_timer.h>
#include "i_timer.h"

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
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
__weak void i_timer_init(void)
{
	return;
}

/**
 * @brief useconds delay
 * @param usec useconds count
 * @return None
 * @note
 */
__weak void i_udelay(uint32_t usec)
{
	uint32_t count = 10000;
	while (count--) {
	}
}

/**
 * @brief mseconds delay
 * @param msec mseconds count
 * @return None
 * @note
 */
__weak void i_mdelay(uint32_t msec)
{
	while (msec--)
		g_timer_engine.udelay(1000);
}

/**
 * @brief get the current time, return the current time microsecond count
 * @return microsecond count
 * @note
 */
__weak uint64_t i_get_time_us(void)
{
	assert_msg(false, "Function has not been implemented yet");
	return 0;
}
