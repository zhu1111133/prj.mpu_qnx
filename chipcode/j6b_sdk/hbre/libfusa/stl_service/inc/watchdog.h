//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __WATCHDOG_H
#define __WATCHDOG_H /* PRQA S ALL */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h> /* PRQA S 5123 */
#include <getopt.h>
#include <sys/ioctl.h>

#if defined(__linux__)
#include <linux/types.h>
#include <linux/watchdog.h>
#endif

#define WDIOS_ENABLECARD 0x0002
#define WDIOC_SETOPTIONS _IOR(WATCHDOG_IOCTL_BASE, 4, int)
#define WDIOC_KEEPALIVE _IOR(WATCHDOG_IOCTL_BASE, 5, int)
#define WDIOC_SETTIMEOUT _IOWR(WATCHDOG_IOCTL_BASE, 6, int)
#define WDIOC_SETTIMEOUT_MS _IOWR(WATCHDOG_IOCTL_BASE, 11, int)
#define WDIOC_SETMODE _IOWR(WATCHDOG_IOCTL_BASE, 16, int)

#define SFMU_IRQ_WDT_TIMEOUT	22369
#define DIAG_WDT_MODE 0U

#define CAN_FEED_WDT 1
#define CAN_NOT_FEED_WDT 2

extern int32_t wdt_if_feed_wdt(void);
extern void wdt_set_feed_wdt(int8_t if_feed_wdt);
extern int32_t wdt_enable(void);
extern int32_t wdt_init(void);
extern int32_t wdt_deinit(void);
extern void keep_alive(void);
#endif
