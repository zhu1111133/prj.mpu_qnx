/**
 * @file        rand.c
 * @brief       Generate random 32-bit or 64 bit data according to the compiled system
 * @author      yuewen.li@horizon.ai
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
#include <rand.h>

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
uintptr_t rand(void)
{
	uintptr_t rand_data = 0;
#if 0
#ifdef __aarch64__
	rand_data = (i_get_time_us() | (uintptr_t)i_get_time_us() << 32);
#else
	rand_data = i_get_time_us();
#endif
#else
	/**
	 * Due to timer interface unimplement, so return a fixed pseudo-random number.
	 * will delete it when timer interface implement
	 */
	rand_data = DDR_IMPL_GIT_SHA1;
#endif

	return rand_data;
}

uint32_t rand_32bit(void)
{
	return ((uint32_t)rand() | ((uint32_t)rand() << 16));
}

uint64_t rand_64bit(void)
{
	return ((uint64_t)rand_32bit() | ((uint64_t)rand_32bit() << 16));
}
