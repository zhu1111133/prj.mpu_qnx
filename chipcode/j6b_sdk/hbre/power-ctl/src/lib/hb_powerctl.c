//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include <unistd.h>
#include <stdlib.h>
#ifdef __linux__
#include <linux/reboot.h>
#include <syscall.h>
#endif
#include <sys/mount.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "hb_powerctl.h"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_powerctl_reboot(uint32_t cmd, char *arg)
{
	int32_t ret;

	sync();
#ifdef __linux__
	mount(NULL, "/", NULL,
	      ((unsigned long int)MS_REMOUNT) | ((unsigned long int)MS_RDONLY),
	      NULL);
#endif

	switch (cmd) {
	case RESTART:
		// coverity[cert_env33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_env33_01
		ret = system("reboot");
		break;

	case POWEROFF:
		// coverity[cert_env33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_env33_01
		ret = system("poweroff");
		break;

	default:
		ret = -EINVAL;
		// coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
		fprintf(stderr, "Invalid command %d\n", cmd);
		break;
	}

	return ret;
}
