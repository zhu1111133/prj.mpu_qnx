//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <errno.h>

#include <hb_powerctl.h>

/* coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01 */
int main(int argc, char *argv[])
{
	int32_t power_state;
	int32_t ret;

	if (argc < 2) {
		perror("Usage: hb_powerctl <power_state>\n");
		return -1;
	}

	errno = 0;
	power_state = (int32_t)strtoul(argv[1], NULL, 10);
	if (errno != 0) {
		perror("get power state failed\n");
		return -1;
	}

	ret = hb_powerctl_reboot((uint32_t)power_state, *argv);
	if (ret) {
		perror("failed to set power state");
	}

	return ret;
}
