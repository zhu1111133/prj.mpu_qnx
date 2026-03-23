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
int32_t g_vpu_max_instance_count = 0;

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t read_value_from_file(const char *config_path)
{
	int32_t config_value = 0;
	FILE *config_file = fopen(config_path, "r");
	if (config_file != NULL) {
		if (fscanf(config_file, "%d", &config_value) == 1) {
			osal_pr_info("Successfully read config value: %d\n", config_value);
		} else {
			osal_pr_warn("Can't reading value from file: %s\n", config_path);
		}
		(void)fclose(config_file);
	} else {
		osal_pr_warn("Can't opening config file: %s\n", config_path);
	}
	return config_value;
}

//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
static void parse_opt(int argc, char **argv)
{
	int c;
	static const char short_options[] = "i:";

	optind = 1;
	while ((c = getopt(argc, argv, short_options)) != -1) {
		switch ((char)c) {
			case 'i':
				g_vpu_max_instance_count = read_value_from_file(optarg);
				osal_pr_info("<%s:%d> g_vpu_max_instance_count = %d! \n",
					__FUNCTION__, __LINE__, g_vpu_max_instance_count);
				break;
			default:
				osal_pr_err("<%s:%d> Usage: %s [-i vpu_instance.cfg]\n",
					__FUNCTION__, __LINE__, argv[0]);
				osal_pr_err("<%s:%d> 	-i vpu_instance.cfg, specify instance count limit. range (1, 32].\n",
					__FUNCTION__, __LINE__);
				break;
		}
	}
}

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

	parse_opt(argc, argv);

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
