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

static uint32_t crc32_byte(uint32_t crc, uint8_t data) {
	return __builtin_aarch64_crc32b(crc, data);
}

static uint32_t crc32_word(uint32_t crc, uint32_t data) {
	return __builtin_aarch64_crc32w(crc, data);
}

static uint32_t calculate_crc32(uint8_t *buffer, size_t len)
{
	uint32_t crc = 0xFFFFFFFF;  // 初始值
	size_t i = 0;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	for (; (i < len) && (((uintptr_t)(void *)(&buffer[i]) & 3U) != 0U); i++) {
		crc = crc32_byte(crc, buffer[i]);
	}

	for (; i + 4U <= len; i += 4U) {
		/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
		uint32_t data = *(uint32_t *)(void *)(&buffer[i]);
		crc = crc32_word(crc, data);
	}

	for (; i < len; i++) {
		crc = crc32_byte(crc, buffer[i]);
	}

	return crc ^ 0xFFFFFFFF;
}

static void hrut_ddr_prepare_write(struct ddr_user_config *config)
{
	uint32_t crc_new;

	config->magic = DDR_USER_CONFIG_MAGIC;
	config->crc = 0;
	crc_new = calculate_crc32((uint8_t*)config, sizeof(struct ddr_user_config));
	config->crc = crc_new;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int hrut_ddr_check(struct ddr_user_config *config)
{
	uint32_t crc_calc;
	uint32_t crc_orig;

	crc_orig = config->crc;
	config->crc = 0;

	crc_calc = calculate_crc32((uint8_t*)config, sizeof(struct ddr_user_config));
	config->crc = crc_orig;
	if (crc_calc != crc_orig)
		return -1;

	if (config->magic != DDR_USER_CONFIG_MAGIC)
		return -1;

	return 0;
}

#if defined(__QNX__) && defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t read_ddr_user_config(int ddr_para_fd_local, struct ddr_user_config *config)
{
	int32_t ret;
	if (config == NULL) {
		printf("config is NULL\n");
		return -1;
	}

	if (lseek(ddr_para_fd_local, QUICKBOOT_OFFSET, SEEK_SET) < 0) {
		printf("Error: lseek sector 0 fail\n");
		return -1;
	}

	ret = (int32_t)read(ddr_para_fd_local, config, sizeof(struct ddr_user_config));
	if (ret < 0) {
		printf("Error: read sector 0 fail:%s\n", strerror(errno));
		return -1;
	}

	if (hrut_ddr_check(config)) {
		memset(config, 0, sizeof(struct ddr_user_config));
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t write_ddr_user_config(int ddr_para_fd_local, struct ddr_user_config *config)
{
	int32_t ret;
	static uint8_t buffer[WRITE_SIZE];

	if (config == NULL) {
		printf("config is NULL\n");
		return -1;
	}

	hrut_ddr_prepare_write(config);

	if (lseek(ddr_para_fd_local, QUICKBOOT_OFFSET, SEEK_SET) < 0) {
		printf("Error: lseek sector 0 fail\n");
	}

	ret = (int32_t)read(ddr_para_fd_local, buffer, WRITE_SIZE);
	if (ret < 0) {
		printf("Error: read sector 0 fail:%s\n", strerror(errno));
		return -1;
	}

	memcpy((void*)buffer, (const void*)config, sizeof(struct ddr_user_config));

	if (lseek(ddr_para_fd_local, QUICKBOOT_OFFSET, SEEK_SET) < 0) {
		printf("Error: lseek sector 0 fail\n");
	}

	if ((ssize_t)write(ddr_para_fd_local, buffer, WRITE_SIZE)
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		!= (ssize_t)WRITE_SIZE) {
		printf("write %s error\n", PARTNAME);
		return -1;
	}

	return 0;
}
#else
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t read_ddr_user_config(int ddr_para_fd_local, struct ddr_user_config *config)
{
	int32_t ret;
	if (config == NULL) {
		printf("config is NULL\n");
		return -1;
	}

	if (lseek(ddr_para_fd_local, 0, SEEK_SET) < 0) {
		printf("Error: lseek sector 0 fail\n");
		return -1;
	}

	ret = (int32_t)read(ddr_para_fd_local, config, sizeof(struct ddr_user_config));
	if (ret < 0) {
		printf("Error: read sector 0 fail:%s\n", strerror(errno));
		return -1;
	}

	if (hrut_ddr_check(config)) {
		memset(config, 0, sizeof(struct ddr_user_config));
	}

	return 0;
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t write_ddr_user_config(int ddr_para_fd_local, struct ddr_user_config *config)
{
	if (config == NULL) {
		printf("config is NULL\n");
		return -1;
	}

	hrut_ddr_prepare_write(config);

	if (lseek(ddr_para_fd_local, 0, SEEK_SET) < 0) {
		printf("Error: lseek sector 0 fail\n");
	}
	if ((ssize_t)write(ddr_para_fd_local, config, sizeof(struct ddr_user_config))
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		!= (ssize_t)sizeof(struct ddr_user_config)) {
		printf("write %s error\n", PARTNAME);
		return -1;
	}

	return 0;
}
#endif

