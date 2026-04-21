/**
 * @file: hobot_dev_gdc_os.c
 * @brief       gdc driver
 * @details     provide device driver os related functions
 * @author      haipeng.yu@horizon.ai
 * @date        2024-5-30
 * @version     v0.0.1
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S09E03C01}
 * @ASIL{B}
 */
#include "hobot_dev_gdc.h"

/**
 * Purpose: gdc reset flag
 * Value: 0:disable reset when exiting; 1:enable reset when exiting.
 * Range: gdc_dev.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int g_rst_en = 1;

/**
 * Purpose: gdc default color bar
 * Value: bit0~7: v, bit 8~15 u, bit 16~23 y.
 * Range: hobot_gdc_ops.c
 * Attention: On j6b,
 *            the bit width of ch1 is related to the format.
 *            In 8-8-8, bit width of ch1 is 8;
 *            in 10-8-8, bit width of ch1 is 10;
 *            in 12-8-8, bit width of ch1 is 12.
 *            The bitwidths of ch2 and ch3 are always 8.
 *            The align rule for ch1, ch2, ch3 is msb.
 *            We currently represent y with 8-bit data
 */
static int g_default_color = 0x008080;


//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_rst_en, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_default_color, int, 0644);/*PRQA S 0605,0636,4501*/

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
osal_module_param_define(hobot_gdc, MODULE_PARAM(g_rst_en), MODULE_PARAM(g_default_color));


/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief Get g_rst_en flag value;
* @param[in] None
* @retval 0 means disable, 1 means enable;
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
s32 gdc_get_rst_en(void)
{
	return g_rst_en;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief Get g_default_color flag value;
* @param[in] None
* @retval g_default_color value;
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
s32 gdc_get_default_color(void)
{
	return g_default_color;
}

/**
* @NO{S09E03C01}
* @ASIL{B}
* @brief Intialize osdev related parameters;
* @param[in] *vpf: point to struct vpf_device instance;
* @param[in] *gdc: point to struct hobot_gdc_dev instance;
* @retval None;
* @param[out] None
* @data_read None
* @data_updated None
* @compatibility None
* @callgraph
* @callergraph
* @design
*/
void gdc_init_vps_osdev(struct vpf_device *vpf, struct hobot_gdc_dev *gdc)
{
	vpf->iommu_dev = &gdc->osdev.pdev->dev;
#ifdef __linux__
	vpf->osdev.owner = THIS_MODULE;
#else
#endif
}


