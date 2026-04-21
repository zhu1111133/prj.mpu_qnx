//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include <stdbool.h>
#include <fcntl.h>
#include <errno.h>
#include "hrut_ddr_tool.h"

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int ddr_para_fd;

#define DDR_USER_CONFIG_MISC_CFG_RAMDUMP_BIT ((uint32_t)1U << 0U)

static void help(void)
{
	printf("Usage:  hrut_ddr_misc [OPTIONS] <op> <bit_idx> <value>\n");
	printf("Example: \n");
	printf("    hrut_ddr_misc g\n");
	printf("    hrut_ddr_misc s bit 0 1\n");
	printf("Options:\n");
	printf("    g   Get ddr misc config\n");
	printf("    s   Set ddr misc config\n");
	printf("    h   Display this help text\n");
	printf("op:\n");
	printf("    [bit] Operation for bit\n");
	printf("bit_idx:\n");
	printf("    bit index to operate\n");
	printf("value:\n");
	printf("    0 : function off\n");
	printf("    1 : function on\n");
}

static void print_misc_config(uint32_t misc_cfg)
{
	printf("Bit idx\t Function name\t Status\n");

	printf("0\t RAMDUMP\t %s\n",
		((misc_cfg & ((uint32_t)DDR_USER_CONFIG_MISC_CFG_RAMDUMP_BIT)) != 0U)
		? "on" : "off");
}

static int32_t write_misc_ddr_user_config(struct ddr_user_config *config)
{
	int ret = 0;

	printf("update misc para begin\n");

	ret = write_ddr_user_config(ddr_para_fd, config);
	if (ret) {
		printf("write ddr user config failed\n");
		return -1;
	}

	printf("------------------------------------\n");
	printf("print new misc para:\n");
	print_misc_config(config->misc_cfg);
	printf("------------------------------------\n");
	return 0;
}

static void hrut_ddr_print_ddr_misc_config(void)
{
	int ret = 0;
	struct ddr_user_config config;

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return;
	}

	print_misc_config(config.misc_cfg);
}

static int32_t
set_ddr_misc_bit(struct ddr_user_config *config, unsigned int bit_idx,
		 unsigned int value)
{
	if (bit_idx >= 32U) {
		printf("Error: invalid bit index %d\n", bit_idx);
		return -1;
	}

	if (value != 0U && value != 1U) {
		printf("Error: invalid value %d\n", value);
		return -1;
	}

	if (value)
	{
		config->misc_cfg |= ((uint32_t)1U << bit_idx);
	}
	else
	{
		config->misc_cfg &= ~((uint32_t)1U << bit_idx);
	}

	return 0;
}


static int32_t hrut_ddr_misc_argc_5_handle(char *name, char **argv)
{
	int ret = 0;
	struct ddr_user_config config;
	unsigned int bit_idx, val;
	char *endptr;

	if (strcmp(name, "bit") != 0) {
		printf("Error: invalid argument %s !\n", name);
		return -1;
	}

	errno = 0;
	bit_idx = (unsigned int)strtoul(argv[3], &endptr, 0);
	if (errno != 0 || *endptr != '\0') {
		printf("Error converting string\n");
		return -1;
	}

	val = (unsigned int)strtoul(argv[4], &endptr, 0);
	if (errno != 0 || *endptr != '\0') {
		printf("Error converting string\n");
		return -1;
	}

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return -1;
	}

	ret = set_ddr_misc_bit(&config, bit_idx, val);
	if (ret) {
		printf("set ddr misc bit failed\n");
		return -1;
	}

	ret = write_misc_ddr_user_config(&config);
	if (ret) {
		printf("write ddr user config failed\n");
		return -1;
	}

	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(int argc, char **argv)
{
	char data[32] = { 0 };
	int ret = 0;
	size_t argv_len;

	ddr_para_fd = open(PARTNAME,
#if defined(__QNX__) && defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			  (unsigned int)O_RDWR);
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			  (unsigned int)O_RDWR | (unsigned int)O_SYNC);
#endif
	if (ddr_para_fd < 0) {
		printf("Error: open %s fail\n", PARTNAME);
		return -1;
	}

	if (argc < 2) {
		help();
		return -1;
	}

	switch(argv[1][0]) {
	case 'g':
		if(argc != 2) {
			printf("hrut_ddr_misc: parameter not support -- 'g'\n");
			help();
			break;
		}

		hrut_ddr_print_ddr_misc_config();
		break;
	case 's':
		if (argc != 5) {
			printf("hrut_ddr_misc: option requires argument -- 's'\n");
			help();
			break;
		}

		argv_len = (size_t)strlen(argv[2]);
		if (argv_len > sizeof(data) - 1U) {
			printf("Error: paramter %s is illegal !\n", argv[2]);
			return -1;
		}
		strncpy(data, argv[2], sizeof(data) - 1U);
		data[sizeof(data) - 1U] = '\0';

		ret = hrut_ddr_misc_argc_5_handle(data, argv);
		if (ret) {
			return -1;
		}
		break;
	case 'h':
		help();
		break;
	default:
		help();
		break;
	}

	return 0;
}
