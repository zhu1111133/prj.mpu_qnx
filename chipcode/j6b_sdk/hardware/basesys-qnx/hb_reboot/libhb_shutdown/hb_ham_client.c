/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: hb_ham_client.c
 * @
 * @NO{S15E06C01}
 * @ASIL{B}
 */

#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ioctl.h>
#include <devctl.h>
#include <string.h>
#include <libgen.h>

#include <osal_debug.h>
#include "./hb_shutdown_int.h"


#define INITRC_MAGIC_NUM 'S'
#define GET_PIDLIST	_IOR(INITRC_MAGIC_NUM, 1, unsigned long)
#define PRE_REBOOT	_IOR(INITRC_MAGIC_NUM, 2, unsigned long)

#define HAM_DEV_PATH "/dev/initrc"
#define INIT_RC_PATH "/etc/slm/init_qnx.rc"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int ham_get_service_list(struct ham_service_name *service_name, uint64_t num_max)
{
	char line[HAM_INITRC_LINE_MAX] = {0};
	int service_count = 0;
	char name_tmp[HAM_SERVICE_NAME_MAX];
	char *param = NULL;
	char command_with_args[HAM_INITRC_LINE_MAX] = {0};

	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	FILE *file = fopen(INIT_RC_PATH, "r");
	if (file == NULL) {
		perror("Failed to open init.rc");
		return -EINVAL;
	}

	while (fgets(line, (int)sizeof(line), file) != NULL) {
		char *line_trimmed = line;
		while (*line_trimmed == ' ' || *line_trimmed == '\t') line_trimmed++;

		if (line_trimmed[0] == '#' || line_trimmed[0] == '\n') continue;

		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		if (strncmp(line_trimmed, "service", 7) == 0) {
			//coverity[cert_err33_c_violation:SUPPRESS]
			sscanf(line_trimmed, "service %s %[^\n]", name_tmp, command_with_args);

			param = strchr(command_with_args, (int)' ');
			if (param != NULL)
				param[0] = '\0';

			// printf("service_name:%s\n", command_with_args);
			//coverity[cert_err33_c_violation:SUPPRESS]
			snprintf(service_name[service_count++].name, HAM_SERVICE_NAME_MAX,
								"%s", basename(command_with_args));

			if (service_count >= (int)num_max) {
				osal_pr_err("shutdown: initrc service is bigger than %ld\n", num_max);
				break;
			}
		}
	}
	//coverity[cert_err33_c_violation:SUPPRESS]
	fclose(file);

	return 0;
}

#if 0
int ham_get_proc_list(pid_t *pid_list, uint64_t num_max)
{
	int ret = 0;
	int initrc_fd = -1;

	initrc_fd = open(HAM_DEV_PATH, O_RDONLY);
	if(initrc_fd < 0) {
		printf("%s: Open %s device failed. errno: %d\n", __func__, HAM_DEV_PATH, errno);
		return -EINVAL;
	}

	ret = devctl(initrc_fd, GET_PIDLIST, pid_list, sizeof(pid_t) * num_max, NULL);
	if (ret) {
		close(initrc_fd);
		return -EFAULT;
	}

	close(initrc_fd);

	return 0;
}

int ham_stop_all_proc(void)
{
	int ret = 0;
	int initrc_fd = -1;

	initrc_fd = open(HAM_DEV_PATH, O_RDONLY);
	if(initrc_fd < 0) {
		printf("%s: Open %s device failed. errno: %d\n", __func__, HAM_DEV_PATH, errno);
		return -EINVAL;
	}

	ret = devctl(initrc_fd, PRE_REBOOT, NULL, 0, NULL);
	if (ret) {
		close(initrc_fd);
		return -EFAULT;
	}

	close(initrc_fd);

	return 0;
}
#endif
