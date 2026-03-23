
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <string.h>
#include <sched.h>
#include <libgen.h>
#include <sys/procmgr.h>
#include <sys/shutdown.h>
#include <hb_shutdown.h>

#include <osal.h>

static void usage(char *p)
{
	printf("\n" \
	"%s - shutdown the system\n\n" \
	"%s [mode]\n" \
	"mode:normal, main, osoff, whole, wholeoff...\n" \
	"\n", p, p);
}

static int reboot_call(int argc, char **argv)
{
	int32_t ret = 0;
	int32_t type = 0;
	uint32_t shut_mode = 0;
	char *shut_mode_str = NULL;

	/* For poweroff and shutdown command. */
	if ((strcmp(basename(argv[0]), "poweroff") == 0) ||
	    (strcmp(basename(argv[0]), "shutdown") == 0)) {
		type = SHUTDOWN_SYSTEM;
	} else {
		type = SHUTDOWN_REBOOT;
	}

	ret = hb_shutdown_init();
	if (ret == 0) {
		if (argc == 2) {
			shut_mode_str = argv[1];
		}

		if (shut_mode_str != NULL) {
			osal_pr_info("%s system, mode:%s\n", argv[0], shut_mode_str);

			ret = shutdown_mode_get_byname(shut_mode_str, &shut_mode);
			if (ret == 0) {
				shutdown_mode_set(shut_mode);
			} else {
				osal_pr_err("There is no %s mode\n", shut_mode_str);
			}
		}

		shutdown_reason_set((uint32_t)SHUTDOWN_REASON_REBOOT);

		hb_shutdown_system(type, shut_mode);
	} else {
		osal_pr_info("system %s!\n", argv[0]);

		hb_shutdown_system(type, shut_mode);
	}

	return 0;
}

/**
 * @NO{S15E06C01U}
 * @ASIL{B}
 * @brief The main function for reboot command.
 *
 * @param[in] argv: reboot mode
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
/* coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01 */
int main(int argc, char **argv)
{
	pid_t pid;
	int err, ret;
	struct sched_param param = {0};

	param.sched_priority = OSAL_THREAD_PRI_HIGHEST - 1;
	(void)sched_setscheduler(0, SCHED_RR, &param);

	if (argc > 2) {
		usage(argv[0]);
		return -EINVAL;
	}

	pid = fork();
	if (pid > 0) {
		ret = 0;
	} else if (pid == 0) {
		if (setsid() < 0) {
			err = errno;
			printf("reboot: setsid failed with %d %s\n", err, strerror(err));
			return err;
		}
		ret = reboot_call(argc, argv);
	} else {
		err = errno;
		printf("reboot: Failed to fork process with %d %s\n", err, strerror(err));
		ret = pid;
	}

	return ret;
}
