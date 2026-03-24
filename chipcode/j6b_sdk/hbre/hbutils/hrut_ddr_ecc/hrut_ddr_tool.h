//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HRUT_DDR_TOOL_H_
#define HRUT_DDR_TOOL_H_
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include <stdbool.h>
#include <fcntl.h>
#include <errno.h>

#ifdef __linux__
#define PARTNAME		"/dev/block/platform/by-name/quickboot"
#endif

#ifdef __QNX__
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		#define PARTNAME "/userdata/block/platform/by-name/noota"
		#define QUICKBOOT_OFFSET	(0x20000)
		#define WRITE_SIZE		(64U * 1024U)
	#else
		#define PARTNAME "/userdata/block/platform/by-name/quickboot"
	#endif
#endif

#define OFFSET_ECC_MODE				0
#define OFFSET_ECC_REGION_MAP			8U
#define OFFSET_ECC_REGION_MAP_OTHER		29U
#define OFFSET_ECC_REGION_MAP_GRANU		30U

#define MASK_ECC_MODE				(0x7U)
#define MASK_ECC_REGION_MAP			(0x7fU)
#define MASK_ECC_REGION_MAP_OTHER		(0x1U)
#define MASK_ECC_REGION_MAP_GRANU		(0x3U)

#define DDR_USER_CONFIG_MAGIC (0xdeadbade)

union ddr_ssmod_cfg {
	uint32_t config;
	struct {
		uint32_t status: 2;	/* see enum ddr_ssmod_cfg_status */
		uint32_t downspread: 1; /* 0: central spread; 1: down spread */
		uint32_t divval: 6;
		uint32_t spread: 5;
		uint32_t reserved: 18;
	} bits;
};

union ddr_ecc_cfg {
	uint32_t config;
	struct {
		uint32_t ecc_mode                  : 3;
		uint32_t reserved_0                : 5;
		uint32_t ecc_region_map            : 7;
		uint32_t reserved_1                : 14;
		uint32_t ecc_region_map_other      : 1;
		uint32_t ecc_region_map_granu      : 2;
	} bits;
};

struct ddr_user_config
{
	uint32_t 		magic;
	uint32_t 		crc;
	uint32_t		inline_ecc;
	union ddr_ssmod_cfg	ssmod_cfg;
	uint32_t 		misc_cfg;
	uint32_t 		reserved[11];
};

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int hrut_ddr_check(struct ddr_user_config *config);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int32_t read_ddr_user_config(int ddr_para_fd, struct ddr_user_config *config);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int32_t write_ddr_user_config(int ddr_para_fd, struct ddr_user_config *config);

#endif // HRUT_DDR_TOOL_H_