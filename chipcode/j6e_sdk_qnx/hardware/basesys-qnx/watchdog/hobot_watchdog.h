/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef DRIVERS_WATCHDOG_HOBOT_WATCHDOG_H_
#define DRIVERS_WATCHDOG_HOBOT_WATCHDOG_H_

enum hb_wdt_pause_assert {
	ASSERT = 1,
	/**< hb wdt pause assert. */
	DEASSERT,
	/**< hb wdt pause deassert. */
};
/**
 * @def  WDT_MAGIC_NUM
 *  ioctl magic num
 */
#define WDT_MAGIC_NUM 		((unsigned int)('W'))

#define WDIOC_GETSTATUS         _IOR(WATCHDOG_IOCTL_BASE, 1U, int)
#define WDIOC_GETBOOTSTATUS     _IOR(WATCHDOG_IOCTL_BASE, 2U, int)
#define WDIOC_GETTEMP           _IOR(WATCHDOG_IOCTL_BASE, 3U, int)
#define WDIOC_SETOPTIONS        _IOW(WATCHDOG_IOCTL_BASE, 4U, int)
#define WDIOC_KEEPALIVE         _IOR(WATCHDOG_IOCTL_BASE, 5U, int)
#define WDIOC_SETTIMEOUT        _IOWR(WATCHDOG_IOCTL_BASE, 6U, int)
#define WDIOC_GETTIMEOUT        _IOR(WATCHDOG_IOCTL_BASE, 7U, int)
#define WDIOC_SETPRETIMEOUT     _IOWR(WATCHDOG_IOCTL_BASE, 8U, int)
#define WDIOC_GETPRETIMEOUT     _IOR(WATCHDOG_IOCTL_BASE, 9U, int)
#define WDIOC_GETTIMELEFT       _IOR(WATCHDOG_IOCTL_BASE, 10U, int)


// values for WDIOC_SETOPTIONS command
#define WDIOS_DISABLECARD    0x0001    // Turn off the watchdog timer 
#define WDIOS_ENABLECARD     0x0002    // Turn on the watchdog timer 

/**
 * @def  HB_WDT_START
 *  ioctl cmd to start
 */
#define HB_WDT_START		_IO(WDT_MAGIC_NUM, 11U)
/**
 * @def  HB_WDT_STOP
 *  ioctl cmd to stop
 */
#define HB_WDT_STOP		_IO(WDT_MAGIC_NUM, 12U)
/**
 * @def  HB_WDT_RESTART
 *  ioctl cmd to restart
 */
#define HB_WDT_RESTART		_IO(WDT_MAGIC_NUM, 13U)
/**
 * @def  HB_WDT_GETSTATUS
 *  ioctl cmd to get status
 */
#define HB_WDT_GETSTATUS	_IO(WDT_MAGIC_NUM, 14U)
/**
 * @def  HB_WDT_SETTIMEOUT
 *  ioctl cmd to set timeout
 */
#define HB_WDT_SETTIMEOUT	_IOW(WDT_MAGIC_NUM, 15U, int)
/**
 * @def  HB_WDT_GETTIMEOUT
 *  ioctl cmd to get timeout
 */
#define HB_WDT_GETTIMEOUT	_IO(WDT_MAGIC_NUM, 16U)
/**
 * @def  HB_WDT_GETTIMELEFT
 *  ioctl cmd to get timeleft
 */
#define HB_WDT_GETTIMELEFT	_IO(WDT_MAGIC_NUM, 17U)
/**
 * @def  HB_WDT_SETMODE
 *  ioctl cmd to set mode
 */
#define HB_WDT_SETMODE		_IOW(WDT_MAGIC_NUM, 18U, int)
/**
 * @def  HB_WDT_GETMODE
 *  ioctl cmd to get mode
 */
#define HB_WDT_GETMODE		_IO(WDT_MAGIC_NUM, 19U)
/**
 * @def  HB_WDT_PAUSE
 *  ioctl cmd to pause
 */
#define HB_WDT_PAUSE		_IO(WDT_MAGIC_NUM, 20U)
/**
 * @def  HB_WDT_PROCEED
 *  ioctl cmd to proceed
 */
#define HB_WDT_PROCEED		_IO(WDT_MAGIC_NUM, 21U)

#endif
