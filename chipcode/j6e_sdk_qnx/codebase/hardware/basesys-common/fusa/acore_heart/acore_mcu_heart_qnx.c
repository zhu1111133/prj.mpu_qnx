/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: jiahua.zhang<jiahua.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <osal.h>
#include "acore_mcu_heart.h"

extern void acore_heart_stop(void);
extern void acore_heart_start(void);
extern int32_t acore_mcu_heart_debug_init(void);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static int32_t acore_mcu_heart_probe(struct platform_device *pdev)
{
    /* acore mcu init */
    (void)acore_mcu_heart_debug_init();
    acore_heart_start();

    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t acore_mcu_heart_qnx_init(void) {
    struct platform_device *pdev = NULL;

    pdev = qnx_drv_register_device(NULL, "hobot,acore_mcu_heart", acore_mcu_heart_probe);
    if (pdev != NULL) {
		osal_pr_info("[%s, %d], pdev->name:%s, node_name:%s\n", __func__, __LINE__, pdev->name, pdev->dev.of_node->name);
	} else {
		osal_pr_err("Can not find acore_mcu_heart\n");
	}

    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t acore_mcu_heart_qnx_deinit(void)
{
    acore_heart_stop();
    return 0;
}

void memcpy_toio(volatile void __iomem *to, const void *from, long count)
{
	/* Optimize co-aligned transfers.  Everything else gets handled
	   a byte at a time. */
	/* FIXME -- align FROM.  */

	if (count >= 8 && ((u64)to & 7) == ((u64)from & 7)) {
		count -= 8;
		do {
			__raw_writeq(*(const u64 *)from, to);
			count -= 8;
			to += 8;
			from += 8;
		} while (count >= 0);
		count += 8;
	}

	if (count >= 4 && ((u64)to & 3) == ((u64)from & 3)) {
		count -= 4;
		do {
			__raw_writel(*(const u32 *)from, to);
			count -= 4;
			to += 4;
			from += 4;
		} while (count >= 0);
		count += 4;
	}

	if (count >= 2 && ((u64)to & 1) == ((u64)from & 1)) {
		count -= 2;
		do {
			__raw_writew(*(const u16 *)from, to);
			count -= 2;
			to += 2;
			from += 2;
		} while (count >= 0);
		count += 2;
	}

	while (count > 0) {
		__raw_writeb(*(const u8 *) from, to);
		count--;
		to++;
		from++;
	}
	mb();
}
