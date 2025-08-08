/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include "../inc/watchdog.h"
#include "logging.h"
#if 0
static const char v = 'V';
static int32_t wdt_fd;
static int8_t whether_feed_wdt = 0; // 1: can feed watchdog; 2:can't feed watchdog

/*
 * The main program.  Run the program with "-d" to disable the card,
 * or "-e" to enable the card.
 */

static void term(int32_t sig) 
{
	ssize_t ret = write(wdt_fd, &v, 1);

	close(wdt_fd);
	if (ret < 0) {
		pr_info("\nStopping watchdog ticks failed (%d)...\n", errno);
	}
	else {
		pr_info("\nStopping watchdog ticks...\n");
	}
}
int32_t wdt_enable(void)
{
	int32_t flags;
	int32_t ret;

	flags = WDIOS_ENABLECARD;

	ret = osal_ioctl(wdt_fd, WDIOC_SETOPTIONS, &flags);
	if (ret != 0) {
		pr_info("WDIOS_ENABLECARD errno '%s'\n", strerror(errno));
		close(wdt_fd);
		return -1;
	}

	signal(SIGINT, term);
	return 0;
}

int32_t wdt_if_feed_wdt(void)
{
	if (whether_feed_wdt == CAN_FEED_WDT)
		return 0;
	else
		return -1;
}

void wdt_set_feed_wdt(int8_t if_feed_wdt)
{
	if (if_feed_wdt == CAN_FEED_WDT)
		whether_feed_wdt = CAN_FEED_WDT;
	else
		whether_feed_wdt = CAN_NOT_FEED_WDT;
}

int32_t wdt_init(void)
{
	int32_t flags;
	int32_t ret;

	wdt_fd = open("/dev/watchdog4", O_WRONLY);

	if (wdt_fd == -1) {
		pr_info("Watchdog device not enabled.\n");
		return -1;
	}

	flags = SFMU_IRQ_WDT_TIMEOUT;
	ret = osal_ioctl(wdt_fd, WDIOC_SETTIMEOUT_MS, &flags);
	if (ret != 0) {
		pr_info("WDIOC_SETTIMEOUT errno '%s'\n", strerror(errno));
		close(wdt_fd);
		return -1;
	}

	flags = DIAG_WDT_MODE;
	ret = osal_ioctl(wdt_fd, WDIOC_SETMODE, &flags);
	if (ret != 0) {
		pr_info("sfmu set mode errno '%s'\n", strerror(errno));
		close(wdt_fd);
		return -1;
	}

	whether_feed_wdt = CAN_FEED_WDT;

	return 0;
}

int32_t wdt_deinit(void)
{
	ssize_t ret = write(wdt_fd, &v, 1);

	close(wdt_fd);
	if (ret < 0) {
		pr_info("\nStopping watchdog ticks failed (%d)...\n", errno);
	}
	else {
		pr_info("\nStopping watchdog ticks...\n");
	}
	return 0;
}
/*
 * This function simply sends an IOCTL to the driver, which in turn ticks
 * the PC Watchdog card to reset its internal timer so it doesn't trigger
 * a computer reset.
 */
void keep_alive(void)
{
	int32_t dummy;
	int32_t ret;

	ret = osal_ioctl(wdt_fd, WDIOC_KEEPALIVE, &dummy);
	if (0 == ret)
		pr_info(".");
}
#endif
