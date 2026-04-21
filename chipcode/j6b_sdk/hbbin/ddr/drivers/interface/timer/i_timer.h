/**
 * @file        i_timer.h
 * @brief       interface layer header file for timer
 * @details     include struct define and global variable extern
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef I_TIMER_H_
#define I_TIMER_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct timer_engine
 * @brief Timer engine struct, provides low-level drivers for common layer interfaces
 * @NO{S03E04C02}
 */
struct timer_engine {
	void (*init)(void);
	/**< Timer initialization interface */
	void (*udelay)(uint32_t usec);
	/**< Useconds delay interface */
	uint64_t (*get_time_us)(void);
	/**< Get current time microsecond count */
};

extern const struct timer_engine g_timer_engine;

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

#endif  // I_TIMER_H_
