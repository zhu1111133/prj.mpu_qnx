/**
 * @file        sigi_timer.c
 * @brief       sigi peripherals interface - timer interface
 * @details     implement the sigi timer peripheral interface definition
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
#include <interface/sys_console.h>
#include <io/sys_io.h>
#include "i_timer.h"
#include "sigi_timer.h"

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
 * @NO{S03E04C02U0015}
 * @ASIL{D}
 * @brief Useconds delay in sigiriya platform
 * @param[in] usec: Useconds count
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static void sigi_udelay(uint32_t usec)
{
	udelay(usec);
}

/**
 * @NO{S03E04C02U0014}
 * @ASIL{D}
 * @brief Get the current time, return the current time microsecond count
 * @return Current time microsecond count
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static uint64_t sigi_get_time_us(void)
{
	return arch_timer_get_usec();;
}

/**
 * @NO{S03E04C02U0013}
 * @ASIL{D}
 * @brief Get Syscnt state interface in sigiriya platform
 * @return 1 if syscnt is ready otherwise 0 if uninit
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static bool sigi_get_syscnt_stat(void)
{
	return arch_timer_get_stat();
}

/**
 * @NO{S03E04C02U0012}
 * @ASIL{D}
 * @brief Timer init interface in sigiriya platform
 * @return None
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
static void sigi_timer_init(void)
{
	if (!sigi_get_syscnt_stat()) {
		arch_timer_init();
	}
}

// clang-format off
/**
 * g_timer_engine: provide timer driver interface
 */
const struct timer_engine g_timer_engine = {
	.init = sigi_timer_init,
	.udelay = sigi_udelay,
	.get_time_us = sigi_get_time_us,
};
// clang-format on
