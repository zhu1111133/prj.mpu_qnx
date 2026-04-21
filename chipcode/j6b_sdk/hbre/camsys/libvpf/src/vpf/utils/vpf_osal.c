//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vpf_osal.h"
#include "gdc_cfg_gen.h"
void * osal_malloc(size_t __size)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	return malloc(__size);
}gdc_t * osal_gdc_init(void)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	return gdc_init();
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
uint32_t osal_gdc_calculate(gdc_t *gdc, const param_t *param, const window_t *wnd, uint32_t wnd_num,
				   uint32_t **buffer, int32_t fill_empty, const uint16_t fill_colours[3], ecc_gen_t ecc,
				   int32_t print_tiles)
{

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	return gdc_calculate(gdc, param, wnd, wnd_num, buffer, fill_empty, fill_colours, ecc, print_tiles);

}
