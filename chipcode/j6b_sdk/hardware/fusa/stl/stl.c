/*
* Horizon Robotics
*
*  Copyright (C) 2022_2023 Horizon Robotics Inc.
*  All rights reserved.
*  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; either version 2 of the License, or
* (at your option) any later version.
*/
#if defined __QNX__
#include <osal.h>
#include <hobot_diag.h>
#include "stl_qnx.h"

#else
#include <linux/module.h>
#include <linux/init.h>
#include <linux/io.h>
#include <linux/bits.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#endif
extern uint16_t g_stl_run[ModuleDiag_KernelMax];

#define SUPPORT_WRITE_BACK_CHECK 1
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void safety_write_reg(volatile void* addr, uint32_t val, uint16_t module_id)
{
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    volatile void __iomem *addrr = (volatile void __iomem *)addr;
    uint32_t tmp_val = val;

#ifdef SUPPORT_WRITE_BACK_CHECK
    __raw_writel(val, addrr);
    val = __raw_readl(addrr);
    if (val != tmp_val) {
        osal_pr_err("[%s, %d]module_id(%d) Readback failed! the addr:%pK\n", __func__, __LINE__, module_id, addrr);
        //memcpy(payload, addrr, sizeof(addrr));
        (void)diag_send_event_software_payload(module_id, (uint16_t)EventId_RBackErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
    }
#else
    __raw_writel(val, addrr);
#endif
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(safety_write_reg);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t safety_read_reg(volatile void* addr)
{
    volatile void __iomem *addrr = (volatile void __iomem *)addr;
    return __raw_readl(addrr);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(safety_read_reg);

static int32_t stl_common_init(struct device *dev)
{
    uint32_t module_id;
    int32_t ret = 0;

    ret = of_property_read_u32(dev->of_node, "module-id", &module_id);
    if (ret) {
        return ret;
    }
    if (module_id >= (uint32_t)ModuleDiag_KernelMax) {
        osal_pr_err("[%s, %d]stl dtsi, wrong module_id:%d\n", __func__, __LINE__, module_id);
        return ret;
    }
    g_stl_run[module_id] = 1;
    osal_pr_info("[%s, %d] stl(%d) load successfully\n", __func__, __LINE__, module_id);
    return 0;
}

int32_t stl_common_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    int32_t ret = 0;

    ret = stl_common_init(dev);
    if (ret) {
        osal_pr_err("[%s, %d] stl_common_init failed\n", __func__, __LINE__);
        return ret;
    }
    return 0;
}

MODULE_DESCRIPTION("stl common driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
