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
#ifndef HOBOT_SECURITY_NITIFIER_H_
#define HOBOT_SECURITY_NITIFIER_H_
#include <linux/notifier.h>
extern struct atomic_notifier_head security_notifier_watchdog;
#define SECURITY_PAUSE_WDT 0
#define SECURITY_PROCEED_WDT 1
#endif // HOBOT_SECURITY_NITIFIER_H_
