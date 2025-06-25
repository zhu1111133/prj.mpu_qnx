/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <sys/resource.h>
#include "osal.h"
#include "osal_log_ctx.h"
#include "hobot_videosys_dev.h"

// struct workqueue_struct *system_wq;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
bool videosys_runing = true;

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int main(int argc, char **argv)
{
	struct rlimit64 rlim;
	int ret = 0;

	rlim.rlim_cur = 512;
	rlim.rlim_max = 512;
	setrlimit64(RLIMIT_CHANNELS_NP, &rlim);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
	// if(!alloc_system_wq())
	// 	return	-1;

	pthread_setname_np(0, "videosys");

	osal_pr_info("----------- init videosys ------------\n");
	ret = hobot_videosys_module_init();
	if (ret != 0) {
		osal_pr_err("videosys module init error\n");
		return -1;
	}

	ret = hobot_videosys_register_submodule();
	if (ret != 0) {
		osal_pr_err("videosys register submodule error\n");
		return -1;
	}

	while (videosys_runing) {
		osal_msleep(1000);
	}

	(void)osal_pr_info("%s: videosys process exit.\n", __func__);

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
