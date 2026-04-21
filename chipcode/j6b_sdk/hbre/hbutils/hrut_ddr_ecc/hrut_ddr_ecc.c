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

#define OFFSET_ECC_MODE				0
#define OFFSET_ECC_REGION_MAP			8U
#define OFFSET_ECC_REGION_MAP_OTHER		29U
#define OFFSET_ECC_REGION_MAP_GRANU		30U

#define MASK_ECC_MODE				(0x7U)
#define MASK_ECC_REGION_MAP			(0x7fU)
#define MASK_ECC_REGION_MAP_OTHER		(0x1U)
#define MASK_ECC_REGION_MAP_GRANU		(0x3U)
#define DEFAULT_OPTION_NUM				3U

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int ddr_para_fd;

static void help(void)
{
	printf("Usage:  hrut_ddr_ecc [OPTIONS] <target> <value>\n");
	printf("Example: \n");
	printf("    hrut_ddr_ecc g\n");
	printf("    hrut_ddr_ecc s on|off\n");
	printf("    hrut_ddr_ecc s option 0\n");
	printf("Options:\n");
	printf("    g   get ddr ecc config\n");
	printf("    s   set ddr ecc config\n");
	printf("    h   display this help text\n");
	printf("Target:\n");
	printf("    [ on|off|invalid]  enable or disable or invalid ecc function, default off\n");
	printf("    [ option ]  ddr ecc option\n");
	printf("            0  option0: gran 0(1/8)  map 127(11111111) map_other = 0\n");
	printf("            1  option1: gran 1(1/16) map 127(11111111) map_other = 0\n");
	printf("            2  option2: gran 2(1/32) map 127(11111111) map_other = 0\n");
	printf("    [ gran ]  config ddr ecc granularity\n");
	printf("	    0  1/8 of memory space\n");
	printf("            1  1/16 of memory space\n");
	printf("            2  1/32 of memory space\n");
	printf("            3  1/64 of memory space\n");
	printf("    [ map ]  config ddr ecc map\n");
	printf("            1-127, 7bit, each bit represents a protected" \
		" memory area\n");
	printf("    [ map_other ]  config ddr ecc map_other \n");
	printf("            0-1, 1bit:\n");
	printf("	    0 represents ecc unprotected for other regions\n");
	printf("	    1 represents ecc protected for other regions\n");
}

static void print_ecc_config(uint32_t ecc_config)
{
	uint32_t ecc_mode = 0;

	// printf("get sinfo %x\n", sinfo.ddr_cfg);
	ecc_mode = ecc_config & 0x7U;

	if (ecc_mode == 4U)
		printf("ECC status: on\n");
	else if (ecc_mode == 0U)
		printf("ECC status: off\n");
	else if (ecc_mode == 7U)
		printf("ECC status: invalid\n");
	else
		printf("Config not support!\n");

	printf("  ECC gran: 0x%x\n", (ecc_config & (0x3U <<  OFFSET_ECC_REGION_MAP_GRANU)) >> OFFSET_ECC_REGION_MAP_GRANU);
	printf("  ECC map: 0x%x\n", (ecc_config & (0x7fU <<  OFFSET_ECC_REGION_MAP)) >> OFFSET_ECC_REGION_MAP);
	printf("  ECC map other: 0x%x\n",
			(ecc_config & (0x1U << OFFSET_ECC_REGION_MAP_OTHER)) >> OFFSET_ECC_REGION_MAP_OTHER);
}


static void hrut_ddr_print_ddr_ecc_config(void)
{
	int ret = 0;
	struct ddr_user_config config;

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return;
	}

	if (hrut_ddr_check(&config)) {
		printf("check not ok, ddr ecc config might corrupt\n");
		printf("may need run set config first\n");
		return;
	}

	print_ecc_config(config.inline_ecc);
}

static int32_t write_ecc_ddr_user_config(struct ddr_user_config *config)
{
	int ret = 0;

	printf("update ecc para begin\n");

	ret = write_ddr_user_config(ddr_para_fd, config);
	if (ret) {
		printf("write ddr user config failed\n");
		return -1;
	}

	printf("------------------------------------\n");
	printf("print new ecc para:\n");
	print_ecc_config(config->inline_ecc);
	printf("------------------------------------\n");
	return 0;
}


static void set_ddr_ecc_config(struct ddr_user_config *config, unsigned int ecc_para, uint32_t mask)
{
	if (config == NULL) {
		printf("config is NULL\n");
		return;
	}

	config->inline_ecc &= ~mask;
	config->inline_ecc |= (ecc_para & mask);
}

static int32_t set_ddr_ecc_granularity(struct ddr_user_config *config, unsigned int granularity)
{
	if (granularity >= 4U) {
		printf("Error: invalid granularity %d\n", granularity);
		return -1;
	}

	set_ddr_ecc_config(config, granularity << OFFSET_ECC_REGION_MAP_GRANU,
			MASK_ECC_REGION_MAP_GRANU <<  OFFSET_ECC_REGION_MAP_GRANU);
	return 0;
}

static int32_t set_ddr_ecc_map(struct ddr_user_config *config, unsigned int map)
{
	if ((map < 1U) || (map > MASK_ECC_REGION_MAP)) {
		printf("Error: invalid map %d\n", map);
		return -1;
	}
	set_ddr_ecc_config(config, map << OFFSET_ECC_REGION_MAP,
			MASK_ECC_REGION_MAP << OFFSET_ECC_REGION_MAP);
	return 0;
}

static int32_t set_ddr_ecc_mode(struct ddr_user_config *config, unsigned int mode)
{
	if ((mode != 0U) && (mode != 4U) && (mode != 7U)) {
		printf("Error: invalid mode %d\n", mode);
		return -1;
	}

	set_ddr_ecc_config(config, mode << OFFSET_ECC_MODE, MASK_ECC_MODE << OFFSET_ECC_MODE);
	return 0;
}

static int32_t set_ddr_ecc_map_other(struct ddr_user_config *config, unsigned int map_other)
{
	if ((map_other != 0U) && (map_other != 1U)) {
		printf("Error: invalid map_other %d\n", map_other);
		return -1;
	}

	set_ddr_ecc_config(config, map_other << OFFSET_ECC_REGION_MAP_OTHER,
			MASK_ECC_REGION_MAP_OTHER << OFFSET_ECC_REGION_MAP_OTHER);
	return 0;
}



static void set_ddr_ecc_option_config(struct ddr_user_config *config, unsigned int opt_idx)
{
	uint32_t option_choose[DEFAULT_OPTION_NUM][3] = {
		{4, 0, 0x7f},
		{4, 1, 0x7f},
		{4, 2, 0x7f},
	};

	set_ddr_ecc_mode(config, option_choose[opt_idx][0]);
	set_ddr_ecc_granularity(config, option_choose[opt_idx][1]);
	set_ddr_ecc_map(config, option_choose[opt_idx][2]);
	set_ddr_ecc_map_other(config, 0);
}

static int32_t hrut_ddr_ecc_on_off(char *usr_input)
{
	int ret = 0;
	struct ddr_user_config config;

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return -1;
	}

	if (strcmp(usr_input, "on") == 0)
		ret = set_ddr_ecc_mode(&config, 4);
	else if (strcmp(usr_input, "off") == 0)
		ret = set_ddr_ecc_mode(&config, 0);
	else if (strcmp(usr_input, "invalid") == 0)
		ret = set_ddr_ecc_mode(&config, 0x7);
	else {
		printf("Error: invalid argument %s !\n", usr_input);
		return -1;
	}

	if (ret) {
		printf("set ddr ecc mode failed\n");
		return -1;
	}

	ret = write_ecc_ddr_user_config(&config);
	if (ret) {
		printf("write ddr ecc config failed\n");
		return -1;
	}

	return 0;

}

static int32_t hrut_ddr_ecc_argc_4_handle(char *name, uint32_t val)
{
	int ret = 0;
	struct ddr_user_config config;

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return -1;
	}

	if (strcmp(name, "option") == 0) {
		if (val > (DEFAULT_OPTION_NUM - 1U)) {
			printf("Error: the parameter of option %d not support !\n", val);
			return -1;
		}

		set_ddr_ecc_option_config(&config, val);
	} else if (strcmp(name, "gran") == 0) {
		if (val > 3U) {
			printf("Error: the parameter of granularity %d not support !\n", val);
			return -1;
		}

		set_ddr_ecc_granularity(&config, val);
	} else if (strcmp(name, "map") == 0) {
		if (val < 1U || val > 127U) {
			printf("Error: the parameter of map %d not support !\n", val);
			return -1;
		}

		set_ddr_ecc_map(&config, val);
	} else if (strcmp(name, "map_other") == 0) {
		if (val > 1U) {
			printf("Error: the parameter of map_other %d not support !\n", val);
			return -1;
		}

		set_ddr_ecc_map_other(&config, val);
	} else {
		printf("Error: invalid argument %s !\n", name);
		return -1;
	}

	ret = write_ecc_ddr_user_config(&config);
	if (ret) {
		printf("write ddr ecc config failed\n");
		return -1;
	}

	return 0;
}


//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int main(int argc, char **argv)
{
	char data[32] = { 0 };
	unsigned int value = 0;
	size_t argv_len;
	int ret = 0;
	char *endptr;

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
			printf("hrut_ddr_ecc: parameter not support -- 'g'\n");
			help();
			break;
		}

		hrut_ddr_print_ddr_ecc_config();
		break;
	case 's':
		if (argc < 3) {
			printf("hrut_ddr_ecc: option requires argument -- 's'\n");
			help();
			break;
		}

		/* enable/disable ecc function */
		argv_len = (size_t)strlen(argv[2]);
		if (argv_len > sizeof(data) - 1U) {
			printf("Error: paramter %s is illegal !\n", argv[2]);
			return -1;
		}
		strncpy(data, argv[2], sizeof(data) - 1U);
		data[sizeof(data) - 1U] = '\0';

		if (argc == 3) {
			ret = hrut_ddr_ecc_on_off(data);
			if (ret) {
				printf("set ddr ecc on/off failed\n");
				return -1;
			}
			break;
		}

		if(argc != 4) {
			printf("hrut_ddr_ecc: parameter not support -- 's'\n");
			help();
			break;
		}

		errno = 0;
		value = (unsigned int)strtol(argv[3], &endptr, 0);
		if (errno != 0 || *endptr != '\0') {
			printf("Error converting string\n");
			return -1;
		}

		ret = hrut_ddr_ecc_argc_4_handle(data, value);
		if (ret) {
			printf("set ddr ecc config failed\n");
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
