/*
 * Copyright (C) 2020 Horizon Robotics
 *
 * Zhu Xin <xin01.zhu@horizon.ai>
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */

#include "reset-j6x.h"
#include "j6x-resets.h"

static j6x_reset_idle sample0_idle[] = {
	{
		.name				= "sample0_idle0",
		.idle_req_off		= 0x10,
		.idle_req_bit		= BIT(0),
		.idle_status_off	= 0x14,
		.idle_status_bit	= BIT(0),
	}, {
		.name				= "sample0_idle1",
		.idle_req_off		= 0x10,
		.idle_req_bit		= BIT(1),
		.idle_status_off	= 0x14,
		.idle_status_bit	= BIT(1),
	}, {
		.name				= "sample0_idle2",
		.idle_req_off		= 0x10,
		.idle_req_bit		= BIT(2),
		.idle_status_off	= 0x14,
		.idle_status_bit	= BIT(2),
	}
};

#define SAMPLE0_BASEADDR     (0x20060500)
#define SAMPLE0_SIZE         (0x40)
#define SAMPLE0_RSOFF        (0x4)
#define SAMPLE0_RSBIT        BIT(0)

#define SAMPLE1_BASEADDR     (0x200605a0)
#define SAMPLE1_SIZE         (0x40)
#define SAMPLE1_RSOFF        (0x4)
#define SAMPLE1_RSBIT        BIT(0)

#define SAMPLE2_BASEADDR     (0x200605a0)
#define SAMPLE2_SIZE         (0x40)
#define SAMPLE2_RSOFF        (0x8)
#define SAMPLE2_RSBIT        BIT(0)

DECLARE_J6X_RSDEV(sample0, J6X_RESETS_SAMPLE0_ID, SAMPLE0_BASEADDR, SAMPLE0_SIZE,
					SAMPLE0_RSOFF, SAMPLE0_RSBIT, true,
					ARRAY_SIZE(sample0_idle), sample0_idle);
DECLARE_J6X_RSDEV(sample1, J6X_RESETS_SAMPLE1_ID, SAMPLE1_BASEADDR, SAMPLE1_SIZE,
					SAMPLE1_RSOFF, SAMPLE1_RSBIT, false, 0, NULL);
DECLARE_J6X_RSDEV(sample2, J6X_RESETS_SAMPLE2_ID, SAMPLE2_BASEADDR, SAMPLE2_SIZE,
					SAMPLE2_RSOFF, SAMPLE2_RSBIT, false, 0, NULL);
