/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hobot_jpu_ctl.h"
#include "hobot_jpu_debug.h"
#include "hobot_videosys_dev.h"

//coverity[HIS_metric_violation:SUPPRESS]
int32_t hb_jpu_hw_reset(int32_t hw_idx)
{
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	JPU_DEBUG("request jpu reset from application. \n"); /* PRQA S 3432,4543,4403,4558,4542,1861,3344 */

#if defined(CONFIG_HOBOT_VIDEOSYS) || defined(CONFIG_HOBOT_VIDEOSYS_MODULE)
	ret = videosys_set_module_reset((uint32_t)hw_idx, VIDEOSYS_MODULE_JPU);
#endif
	return ret;
}

#ifdef __QNX__
int32_t hb_jpu_register_client(int32_t tgid)
{
	return videosys_register_client(VIDEOSYS_MODULE_JPU, tgid);
}

int32_t hb_jpu_unregister_client(int32_t tgid)
{
	return videosys_unregister_client(VIDEOSYS_MODULE_JPU, tgid);
}

int32_t hb_jpu_set_all_client_exit(void)
{
	return videosys_complete_module_exit(VIDEOSYS_MODULE_JPU);
}
#endif