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

#include <regmap.h>
#include "fusa_regmap_dev.h"

extern  int32_t hobot_fusa_regmap_init(void);
extern int32_t hobot_fusa_regmap_probe(struct platform_device *pdev);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_regmap_init(struct device *dev)
{
    struct device_node *np;
    uint32_t passwd_offset;
    uint32_t module_id;
    struct regmap *map;
    int32_t ret;

    np = of_find_node_by_name(dev->of_node, "stl_tee_regmap");
    if (np == NULL) {
        osal_pr_err("[hobot-regmap] of_find_node_by_name failed\n");
        return -ENODEV;
    }
    map = syscon_tee_node_to_regmap(np);
    //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
    if (IS_ERR(map)){
        osal_pr_err("[hobot-regmap] syscon_tee_node_to_regmap failed\n");
        //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
        return (int32_t)PTR_ERR(map);
    }

    ret = of_property_read_u32(dev->of_node, "module-id", &module_id);
    if (ret) {
        osal_pr_err("[hobot-regmap] failed to get module-id properity\n");
        return -1;
    }
    ret = of_property_read_u32(dev->of_node, "passwd-offset", &passwd_offset);
    if (ret) {
        osal_pr_err("[hobot-regmap] failed to get passwd_offset properity\n");
        return -2;
    }
    osal_pr_info("[hobot-regmap] read regmap properity module_id=%d, passwd_offset=0x%x\n", module_id, passwd_offset);

    ret = hobot_fusa_regmap_set((uint16_t)module_id, passwd_offset, map);
    if (ret) {
        osal_pr_err("[hobot-regmap] hobot_fusa_regmap_set failed\n");
        return -3;
    }
    osal_pr_info("Module_id(%d) regmap init succeed\n", module_id);
    return 0;
}


static int32_t hobot_regmap_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = hobot_regmap_init(&pdev->dev);
    if (ret) {
        osal_pr_err("[hobot-regmap] hobot_regmap_init failed, ret:%d\n", ret);
        return ret;
    }
    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hb_regmap_qnx_init(void) {
    struct platform_device *pdev;

    pdev = qnx_drv_register_device(NULL, "hobot-regmap", hobot_regmap_probe);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;
	}

    pdev = qnx_drv_register_device(NULL, "hobot,hobot_fusa_regmap", hobot_fusa_regmap_probe);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;
	}
    return 0;

}

