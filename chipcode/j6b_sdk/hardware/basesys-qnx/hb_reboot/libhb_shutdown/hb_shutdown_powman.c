#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/neutrino.h>
#include <string.h>
#include <spawn.h>

#include <osal_debug.h>

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_shutdown_notify_system(void)
{
	int32_t ret, err;
	pid_t child_pid;
	int32_t status;
	char * const argv[] = {"/usr/sbin/hb_powman_bridge", "pre", "suspend", NULL};

	// Must do jobs on core0
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_2);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	(void)ThreadCtl(_NTO_TCTL_RUNMASK, (void *)0x1);

	ret = posix_spawn(&child_pid, "/usr/sbin/hb_powman_bridge", NULL, NULL, argv, NULL);
	if (ret != 0) {
		err = errno;
		osal_pr_err("hb_powman_bridge failed with: %d, errno: %d %s\n", ret, err, strerror(err));

		return ret;
	}

	ret = waitpid(child_pid, &status, 0);
	if (ret == -1) {
		err = errno;
		printf("waitpid() failed with: %d %s\n", err, strerror(err));
		return ret;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (WIFEXITED(status)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		printf("hb_powman_bridge exited with status: %d\n", WEXITSTATUS(status));
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ret = WEXITSTATUS(status);
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		printf("hb_powman_bridge stopped with status: %d\n", WTERMSIG(status));
		ret = -1;
	}

	return ret;
}
