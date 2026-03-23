/**
 * @file ota_process.c
 *
 * @NO{S21E03C03U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stdio.h>
#include <stdint.h>
#include <getopt.h>
#include <fcntl.h>

#include "ota_log.h"
#include "ota_update.h"
#include "up_partition.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char	   g_short_options[] = "p:z:h"; /** < command options */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct option g_long_options[] = {
	{ "pipe", required_argument, NULL, (int)'p' },
	{ "zip", required_argument, NULL, (int)'z' },
	{ "help", no_argument, NULL, (int)'h' },
	{ 0, 0, 0, 0 }
}; /** < command options long */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t g_pipe_fd = -1; /**< global pipe fd */

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief show usage information
 *
 * @param[in] process: Executed file name
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void show_usage(char *process)
{
	printf("%s Usage:\n"
	       "   -p, --pipe [pipe file path]        Pipeline file path.\n"
	       "   -z, --zip [zip path]               the package paths can be absolute only.\n"
	       "   -h, --help                         Display this help screen.\n"
	       "Warnning: This file cannot be executed manually\n",
	       process);
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief check the package name and call the corresponding upgrade function
 *
 * @param[in] zip_path: zip package path string pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ota_update_process(const char *zip_path)
{
	int32_t ret = 0;

	OTA_LOGINFO("process zip path: %s\n", zip_path);
	set_result(UPGRADE_IN_PROGRESS);
	ret = update_ota_partition_path();
	if (ret < 0) {
		OTA_LOGERR("use default ot mount path\n");
		return ret;
	}
	ret = ota_get_package_path(zip_path);
	if (ret < 0) {
		OTA_LOGERR("get package path failed\n");
		return ret;
	}

	if ((ret = ota_start_upgrade()) == 0) {
		set_imgname("all_img_finish");
		set_progress(100u);
		set_result(UPGRADE_SUCCESS);
	} else {
		set_result(UPGRADE_FAILED);
	}

	return ret;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief OTA process main function
 *
 * @param[in] argc: the length of input parameters
 * @param[in] argv: the list of parameters
 * 					-p, --pipe [pipe file path]: Pipeline file path;
 * 					-z, --zip [zip path]:the package paths can be absolute only;
 * 					-h, --help: Display this help screen.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_short_options: Short parameter list
 * @data_read g_long_options: Long parameter list
 * @data_updated g_pipe_fd: Pipeline File Descriptor
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t main(int argc, char *argv[])
{
	int32_t opt = 0;
	int32_t opt_index = 0;
	int32_t ret = 0;
	char	zip_path[ARRAY_256 * 4] = { 0 };
	char	pipe_file[ARRAY_32] = { 0 };

	if (argc < 2) {
		show_usage(argv[0]);
		return 0;
	}
	if (argv[1][0] != '-') {
		OTA_LOGERR("%s: invalid option -- %s\n", argv[0], argv[1]);
		show_usage(argv[0]);
		return -1;
	}
	while ((opt = getopt_long(argc, argv, g_short_options, g_long_options,
				  &opt_index)) != -1) {
		switch (opt) {
		case (int)'p':
			if (optarg != NULL) {
				(void)snprintf(pipe_file, sizeof(pipe_file), "%s",
					 optarg);
			} else {
				show_usage(argv[0]);
				return 0;
			}
			break;
		case (int)'z':
			if (optarg != NULL) {
				(void)snprintf(zip_path, sizeof(zip_path), "%s",
					 optarg);
			} else {
				show_usage(argv[0]);
				return 0;
			}
			break;
		case (int)'h':
			show_usage(argv[0]);
			return 0;
		default:
			show_usage(argv[0]);
			return 0;
		}
	}

	/*0 建立与ota library通信的管道*/
	g_pipe_fd = open(pipe_file, O_WRONLY);
	if (g_pipe_fd == -1) {
		OTA_LOGERR("open pipe file %s failed\n", pipe_file);
		return -(int32_t)OTAERR_IO;
	}

	ret = ota_update_process(zip_path);
	close(g_pipe_fd);

	if (ret == 0) {
		OTA_LOGINFO("OTA process run success, exit\n");
	} else {
		OTA_LOGERR("OTA process run failed, exit\n");
	}
	return ret;
}
