/**
 * @file        i_timer.c
 * @brief       general peripherals interface - timer interface
 * @details     implement the timer general peripheral interface definition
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
/**
 * @NO{S03E04C02I0015}
 * @ASIL{D}
 * @brief Timer initialization
 * @return None
 * @data_read g_timer_engine: Get timer engine driver
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
void i_timer_init(void)
{
	g_timer_engine.init();
}

/**
 * @NO{S03E04C02I0014}
 * @ASIL{D}
 * @brief Useconds delay
 * @param[in] usec: Useconds count
 * @return None
 * @data_read g_timer_engine: Get timer engine driver
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
void i_udelay(uint32_t usec)
{
	g_timer_engine.udelay(usec);
}

/**
 * @NO{S03E04C02I0013}
 * @ASIL{D}
 * @brief Mseconds delay
 * @param[in] msec: Mseconds count
 * @return None
 * @data_read g_timer_engine: Get timer engine driver
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
void i_mdelay(uint32_t msec)
{
	while (msec--)
		g_timer_engine.udelay(1000);
}

/**
 * @NO{S03E04C02I0012}
 * @ASIL{D}
 * @brief Get the current time, return the current time microsecond count
 * @return Microsecond count
 * @data_read g_timer_engine: Get timer engine driver
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t i_get_time_us(void)
{
	return g_timer_engine.get_time_us();
}
