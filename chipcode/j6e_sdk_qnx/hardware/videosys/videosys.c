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

struct workqueue_struct *system_wq;

extern void *vpu_thread(void *arg);
extern void *jpu_thread(void *arg);

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int main(int argc, char **argv)
{
	struct rlimit64 rlim;
	int ret = 0;
	pthread_t vpu_tid, jpu_tid;

	rlim.rlim_cur = 512;
	rlim.rlim_max = 512;
	setrlimit64(RLIMIT_CHANNELS_NP, &rlim);

	osal_pr_err("enter main.\n");

	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
	if(!alloc_system_wq())
		return	-1;

	osal_pr_err("1. hobot_videosys_module_init\n");
	ret = hobot_videosys_module_init();
	if(ret) {
		osal_pr_err("videosys module init error\n");
		return ret;
	}

	osal_pr_err("2. create jpu_thread\n");
	if (pthread_create(&jpu_tid, NULL, jpu_thread, NULL) != 0) {
		osal_pr_err("Create jpu thread error\n");
		return -1;
	}

	osal_pr_err("3. create vpu_thread\n");
	if (pthread_create(&vpu_tid, NULL, vpu_thread, NULL) != 0) {
		osal_pr_err("Create vpu thread error\n");
		return -1;
	}


	// pthread_join(vpu_tid, NULL);
	// pthread_join(jpu_tid, NULL);
	while(1) {
		osal_msleep(1000);
	}
	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
