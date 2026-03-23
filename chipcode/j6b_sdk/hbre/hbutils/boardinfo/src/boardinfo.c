//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "boardinfo.h"

#define BOARD_INFO_SZIE		256U

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char boardinfo[BOARD_INFO_SZIE];
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char* boardinfo_key[] = {
	"soc_gen",
	"soc_name",
	"hw_name",
	"chip_id",
	"bootdevice_name",
	"soc_uid",
	"ddr_type",
	"ddr_size",
	"pcie_mode",
	"board_name",
	"adc_boardid",
	"hw_version"
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int read_from_file(char *dst, char *file)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int fd;
	int rc;
	char buf[4096] = {'\0'};
	if (dst == NULL || file == NULL) {
		return -1;
	}
	if (access(file, R_OK)) {
		return -1;
	}
	fd = open(file, O_RDONLY);
	if (fd < 0) {
		return -1;
	}
	rc = (int)read(fd, (void *)buf, 4095);
	close(fd);
	if (rc < 0) {
		return -1;
	}
	buf[rc] = '\0';
	strcpy(dst, buf);
	return 0;
}

static int32_t hobot_parse_info(char* type, char* dst)
{
	char place[100] = {'\0'};

	snprintf(place, sizeof(place), "/sys/class/boardinfo/%s", type);

	if (read_from_file(dst, place)) {
		strcpy(boardinfo, "");
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		return -HB_BINFO_PLAT_NOT_SUPPORT;
	}

	if (dst[strlen(dst) - (uint32_t)1] == '\n') {
		dst[strlen(dst) - (uint32_t)1] = '\0';
	}

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t get_boardinfo_from_sysfs(char* key, char* dst)
{
	int32_t ret;
	uint32_t i;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
	for (i = 0; i < ARRAY_SIZE(boardinfo_key); i++) {
		if (strcmp(key, boardinfo_key[i]) == 0) {
			ret = hobot_parse_info(key, dst);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto exit;
		}
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	ret = -HB_BINFO_PLAT_NOT_SUPPORT;
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return  ret;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_get_boardinfo(char* key, void *dst, uint32_t len)
{
	int32_t ret;
	char buf[4096] = {'\0'};

	if (key == NULL || dst == NULL) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		ret = -HB_BINFO_INVALID_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	if (get_boardinfo_from_sysfs(key, buf)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		ret = -HB_BINFO_PLAT_NOT_SUPPORT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	if (len < (strlen(buf) + (uint32_t)1)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		ret = -HB_BINFO_SHORT_BUF;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto exit;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	strncpy(dst, buf, len);
	ret = 0;
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return ret;
}
