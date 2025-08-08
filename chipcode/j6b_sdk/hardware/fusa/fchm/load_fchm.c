/*  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#if defined __QNX__
#include <osal.h>

#include <of_fdt.h>
#else
#include <linux/module.h>
#include <linux/init.h>
#include <linux/bits.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#endif

#include "l2_fchm_driver.h"
#include "l1_fchm_driver.h"


extern struct l2_fchm_hw_config l2fchm_hw_config[L2_FCHM_ACORE_MAX];
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void load_fchm_get_res_init(struct device *dev, uint16_t* ffchm_id)
{
    int32_t ret = 0;
    const char *l2_fchm_name;
    uint32_t fchm_id;
    uint32_t ex_err_num;
    uint32_t hw_err_num;
    uint32_t sw_err_num;
    uint32_t all_err_num;
    uint32_t ex_vid_base;
    uint32_t ex_en_base;
    uint32_t l2_fchm_sw_assert;
    uint32_t cf_err_code;
    uint32_t ncf_err_code;
    uint32_t cf_ctrl_en;
    uint32_t ncf_ctrl_en;
    uint32_t passwd_addr_offset;
    uint32_t ctrl_addr_offset;
    uint32_t err1_bit;
    uint32_t err2_bit;

    ret = of_property_read_u32(dev->of_node, "fchm-id", &fchm_id);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].fchm_id = fchm_id;
    *ffchm_id = (uint16_t)fchm_id;
    ret = of_property_read_string(dev->of_node, "fchm-name", &l2_fchm_name);
    ret = of_property_read_u32(dev->of_node, "ex-num", &ex_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].ex_err_num = (uint64_t)ex_err_num;
    ret = of_property_read_u32(dev->of_node, "hw-num", &hw_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].hw_err_num = (uint64_t)hw_err_num;
    ret = of_property_read_u32(dev->of_node, "sw-num", &sw_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].sw_err_num = (uint64_t)sw_err_num;
    ret = of_property_read_u32(dev->of_node, "all-num", &all_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].l2_err_num = (uint64_t)all_err_num;
    ret = of_property_read_u32(dev->of_node, "ex-vid-base", &ex_vid_base);
    l2fchm_hw_config[fchm_id].ex_vid_base = (uint64_t)ex_vid_base;
    ret = of_property_read_u32(dev->of_node, "ex-en-base", &ex_en_base);
    l2fchm_hw_config[fchm_id].ex_en_base = (uint64_t)ex_en_base;
    ret = of_property_read_u32(dev->of_node, "fchm-sw-assert", &l2_fchm_sw_assert);
    l2fchm_hw_config[fchm_id].l2_fchm_sw_assert = l2_fchm_sw_assert;
    ret = of_property_read_u32(dev->of_node, "cf-code", &cf_err_code);
    l2fchm_hw_config[fchm_id].cf_err_code = cf_err_code;
    ret = of_property_read_u32(dev->of_node, "ncf-code", &ncf_err_code);
    l2fchm_hw_config[fchm_id].ncf_err_code = ncf_err_code;
    ret = of_property_read_u32(dev->of_node, "cf-ctrl", &cf_ctrl_en);
    l2fchm_hw_config[fchm_id].cf_ctrl_en = cf_ctrl_en;
    ret = of_property_read_u32(dev->of_node, "ncf-ctrl", &ncf_ctrl_en);
    l2fchm_hw_config[fchm_id].ncf_ctrl_en = ncf_ctrl_en;
    ret = of_property_read_u32(dev->of_node, "sys-pass-offset", &passwd_addr_offset);
    l2fchm_hw_config[fchm_id].passwd_addr_offset = passwd_addr_offset;
    ret = of_property_read_u32(dev->of_node, "sys-ctrl-offset", &ctrl_addr_offset);
    l2fchm_hw_config[fchm_id].ctrl_addr_offset = ctrl_addr_offset;
    ret = of_property_read_u32(dev->of_node, "err1-bit", &err1_bit);
    l2fchm_hw_config[fchm_id].err1_bit = err1_bit;
    ret = of_property_read_u32(dev->of_node, "err2-bit", &err2_bit);
    l2fchm_hw_config[fchm_id].err2_bit = err2_bit;
    l2fchm_hw_config[fchm_id].status = (uint8_t)enable;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t load_fchm_res_init(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    uint16_t fchm_id;

    load_fchm_get_res_init(dev, &fchm_id);
    (void)l2_fchm_hw_init(fchm_id);
    l2_fchm_vid_init(fchm_id);
#if defined __QNX__
    /* for restart */
    l2_fchm_disable_errcode(fchm_id);
    l1_fchm_dynamics_disable((uint16_t)fchm_id);
    l2_fchm_dynamics_hw_deinit((uint16_t)fchm_id);
#endif
    l2_fchm_dynamics_hw_init(fchm_id);
    l2_fchm_sysreg_init(pdev, fchm_id);
    l1_fchm_dynamics_enable(fchm_id);
    l2_fchm_enable_errcode(fchm_id);
    osal_pr_info("[%s, %d]l2 fchm(%d) load resource successfully\n", __func__, __LINE__, fchm_id);
    return 0;
}

MODULE_DESCRIPTION("L2_FCHM driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
