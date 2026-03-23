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

enum ddr_ssmod_cfg_status {
	DDR_SSMOD_CFG_INVALID = 0,
	DDR_SSMOD_CFG_OFF = 1,
	DDR_SSMOD_CFG_ON = 2,
};

static void help(void)
{
	printf("Usage:  hrut_ddr_ssmod [OPTIONS] <target> <value>\n");
	printf("Example: \n");
	printf("    hrut_ddr_ssmod g\n");
	printf("    hrut_ddr_ssmod s on|off|invalid\n");
	printf("    hrut_ddr_ssmod s down 0\n");
	printf("    hrut_ddr_ssmod s div 1\n");
	printf("    hrut_ddr_ssmod s spread 1\n");
	printf("Options:\n");
	printf("    g   Get ddr ssmod config\n");
	printf("    s   Set ddr ssmod config\n");
	printf("    h   Display this help text\n");
	printf("Target:\n");
	printf("    [ on|off|invalid]  Enable or disable or invalid downspread function, default off\n");
	printf("    [ down ]  DDR downspread option\n");
	printf("            0 : Center spread\n");
	printf("            1 : Down spread\n");
	printf("    [ div ]  Define Modulation Rate(MR), Max val is 0x3F.\n");
	printf("            MR = CLK / (DIV * 128), set div to 0 will disable ssmod.\n");
	printf("    [ spread ]  Define Modulation Amplitude, Max val is 0x1F.\n");
	printf("            Modulation Amplitude = spread * 0.1%%, set spread to 0 will disable ssmod.\n");
	printf("            e.g spread = 0.1, Amplitude = 1 * 0.1%% = 0.1%%\n");
}

static void print_ssmod_config(union ddr_ssmod_cfg ssmod_cfg)
{
	// printf("get sinfo %x\n", sinfo.ddr_cfg);
	if (ssmod_cfg.bits.status == (uint32_t)DDR_SSMOD_CFG_ON)
		printf("Ssmod status: on\n");
	else if (ssmod_cfg.bits.status ==  (uint32_t)DDR_SSMOD_CFG_OFF)
		printf("Ssmod status: off\n");
	else if (ssmod_cfg.bits.status ==  (uint32_t)DDR_SSMOD_CFG_INVALID)
		printf("Ssmod status: invalid\n");
	else
		printf("Config not support!\n");

	printf("  Ssmod spread: %s\n",
		(ssmod_cfg.bits.downspread != 0U) ? "down" : "center");
	printf("  Ssmod Modulation Rate = CLK / ((%u) * 128)\n",
		ssmod_cfg.bits.divval);
	printf("  Ssmod Modulation Amplitude = ((%u) * 0.1%%)\n",
		ssmod_cfg.bits.spread);
}

static int32_t write_ssmod_ddr_user_config(struct ddr_user_config *config)
{
	int ret = 0;

	printf("update ssmod para begin\n");

	ret = write_ddr_user_config(ddr_para_fd, config);
	if (ret) {
		printf("write ddr user config failed\n");
		return -1;
	}

	printf("------------------------------------\n");
	printf("print new ssmod para:\n");
	print_ssmod_config(config->ssmod_cfg);
	printf("------------------------------------\n");
	return 0;
}

static void hrut_ddr_print_ddr_ssmod_config(void)
{
	int ret = 0;
	struct ddr_user_config config;

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return;
	}

	if (hrut_ddr_check(&config)) {
		printf("check not ok, ddr ssmod config might corrupt\n");
		printf("may need run set config first\n");
		return;
	}

	print_ssmod_config(config.ssmod_cfg);
}

static int32_t
set_ddr_ssmod_spread(struct ddr_user_config *config, unsigned int spread)
{
	if (spread > 0x1fU) {
		printf("Error: invalid spread %d\n", spread);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->ssmod_cfg.bits.spread = (uint32_t)spread;
	return 0;
}

static int32_t
set_ddr_ssmod_downspread(struct ddr_user_config *config,
			unsigned int downspread)
{
	if (downspread != 0U && downspread != 1U) {
		printf("Error: invalid downspread %d\n", downspread);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->ssmod_cfg.bits.downspread = (uint32_t)downspread;
	return 0;
}

static int32_t
set_ddr_ssmod_div(struct ddr_user_config *config,  unsigned int div_val)
{
	if (div_val > 0x3fU) {
		printf("Error: invalid div %d\n", div_val);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->ssmod_cfg.bits.divval = (uint32_t)div_val;
	return 0;
}

static int32_t
set_ddr_ssmod_status(struct ddr_user_config *config, unsigned int status)
{
	if (status != (uint32_t)DDR_SSMOD_CFG_INVALID
		&& status != (uint32_t)DDR_SSMOD_CFG_OFF
		&& status != (uint32_t)DDR_SSMOD_CFG_ON) {
		printf("Error: invalid status %d\n", status);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	config->ssmod_cfg.bits.status = (uint32_t)status;
	return 0;
}

static int32_t hrut_ddr_ssmod_on_off_invalid(char *usr_input)
{
	int ret = 0;
	struct ddr_user_config config;

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return -1;
	}

	if (strcmp(usr_input, "on") == 0)
		ret = set_ddr_ssmod_status(&config,
					(unsigned int)DDR_SSMOD_CFG_ON);
	else if (strcmp(usr_input, "off") == 0)
		ret = set_ddr_ssmod_status(&config,
					(unsigned int)DDR_SSMOD_CFG_OFF);
	else if (strcmp(usr_input, "invalid") == 0)
		ret = set_ddr_ssmod_status(&config,
					(unsigned int)DDR_SSMOD_CFG_INVALID);
	else {
		printf("Error: invalid argument %s !\n", usr_input);
		return -1;
	}

	if (ret) {
		printf("set ddr ssmod mode failed\n");
		return -1;
	}

	ret = write_ssmod_ddr_user_config(&config);
	if (ret) {
		printf("write ddr ssmod config failed\n");
		return -1;
	}

	return 0;

}

static int32_t hrut_ddr_ssmod_argc_4_handle(char *name, uint32_t val)
{
	int ret = 0;
	struct ddr_user_config config;

	ret = read_ddr_user_config(ddr_para_fd, &config);
	if (ret) {
		printf("get config failed\n");
		return -1;
	}

	if (strcmp(name, "spread") == 0) {
		ret = set_ddr_ssmod_spread(&config, val);
	} else if (strcmp(name, "down") == 0) {
		ret = set_ddr_ssmod_downspread(&config, val);
	} else if (strcmp(name, "div") == 0) {
		ret = set_ddr_ssmod_div(&config, val);
	} else {
		printf("Error: invalid argument %s !\n", name);
		return -1;
	}

	if (ret)
		return ret;

	ret = write_ssmod_ddr_user_config(&config);
	if (ret) {
		printf("write ddr ssmod config failed\n");
		return -1;
	}

	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(int argc, char **argv)
{
	char data[32] = { 0 };
	unsigned int value = 0;
	int ret = 0;
	char *endptr;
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
			printf("hrut_ddr_ssmod: parameter not support -- 'g'\n");
			help();
			break;
		}

		hrut_ddr_print_ddr_ssmod_config();
		break;
	case 's':
		if (argc < 3) {
			printf("hrut_ddr_ssmod: option requires argument -- 's'\n");
			help();
			break;
		}

		/* enable/disable/invalid ssmod function */
		argv_len = (size_t)strlen(argv[2]);
		if (argv_len > sizeof(data) - 1U) {
			printf("Error: paramter %s is illegal !\n", argv[2]);
			return -1;
		}
		strncpy(data, argv[2], sizeof(data) - 1U);
		data[sizeof(data) - 1U] = '\0';

		if (argc == 3) {
			ret = hrut_ddr_ssmod_on_off_invalid(data);
			if (ret) {
				printf("set ddr ssmod on/off/invalid failed\n");
				return -1;
			}
			break;
		}

		if(argc != 4) {
			printf("hrut_ddr_ssmod: parameter not support -- 's'\n");
			help();
			break;
		}

		errno = 0;
		value = (unsigned int)strtol(argv[3], &endptr, 0);
		if (errno != 0 || *endptr != '\0') {
			printf("Error converting string\n");
			return -1;
		}

		ret = hrut_ddr_ssmod_argc_4_handle(data, value);
		if (ret) {
			printf("set ddr ssmod config failed\n");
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
