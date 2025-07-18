/**
 * @file        hobot_ddr_para.c
 * @brief       hobot ddr parameter module implementation
 * @details     Provides DDR parameter external module interface definition and related interface data
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-5-5
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <string.h>
#include <assert.h>
#include <ddr/ddr_engine.h>
#include <interface/sys_console.h>
#include <ld/sections.h>
#include <boot/hb_module.h>
#include <io/sys_io.h>
#include <drivers/ddr/ddr_para.h>
#include "ddrp_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define DECLARE_HB_MODULE(_name, _sha_id, _version, _init)                         \
	static hb_module_t hb_module_##_name __attribute__((used, section(".hb_module"))) = { \
		.magic = HB_MODULE_MAGIC,                                                  \
		.name = #_name,                                                            \
		.sha_id = _sha_id,                                                         \
		.version = _version,                                                       \
		.init = _init,                                                             \
		.start_addr = &(hb_module_##_name),                                        \
		.inited = 0,                                                               \
	}

/*
* if DDR_IMPL_GIT_SHA1 undefined, explicitly set to 0
*/
#ifndef DDR_IMPL_GIT_SHA1
#define DDR_IMPL_GIT_SHA1 0x0
#endif

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

static int32_t get_version(struct ddr_version_info* info);
static void print_debug_info(void);

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct ddr_para_head g_ddr_para_init = {
	.version = DDR_SW_VERSION,
	.p_ddr_register_ops = hobot_ddr_register_ops,
	.p_get_version = get_version,
	.p_ddr_get_para = ddrp_get_para,
	.p_print_debug_info = print_debug_info,
};

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/

static void print_debug_info(void) {
	DDR_LOG(DDR_LOG_INFO, "%s %s - %s %s %s\n",
				DDR_SW_VERSION,
				__DATE__, __TIME__,
				__stringify(DDR_IMPL_GIT_SHA1),
				__stringify(DDR_COMPILE_STATUS));
}

// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t get_version(struct ddr_version_info* info)
{
	if (info == NULL) {
		return -1;
	}

	size_t to_copy = strlen(DDR_SW_VERSION) + 1U;  // +1 for null terminator
	if (to_copy > sizeof(info->sw_version)) {
		DDR_LOG(DDR_LOG_ERR, "DDR sw version is too long\n");
		return -1;
	}
	memcpy((void *)info->sw_version, (const void *)DDR_SW_VERSION, to_copy);
	info->sw_version[sizeof(info->sw_version) - 1U] = (uint8_t)'\0';  // Ensure null termination

	const char* date = __DATE__;
	const char* time = __TIME__;
	const char* split_str = " - ";
	size_t date_len = strlen(date);
	size_t time_len = strlen(time);
	size_t split_len = strlen(split_str);
	to_copy = date_len + split_len + time_len + 1U; // for " - " and null termination

	if (to_copy > sizeof(info->build_time)) {
		DDR_LOG(DDR_LOG_ERR, "DDR build time is too long\n");
		return -1;
	}

	memcpy((void *)info->build_time, (const void *)date, date_len);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memcpy((void *)info->build_time + date_len, (const void *)split_str, split_len);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memcpy((void *)info->build_time + date_len + split_len, (const void *)time, time_len);
	info->build_time[to_copy - 1U] = (uint8_t)'\0';  // Ensure null termination

	const char* sha1_str = __stringify(DDR_IMPL_GIT_SHA1);
	const char* compile_status_str = __stringify(DDR_COMPILE_STATUS);
	const char* split_str2 = " ";
	size_t sha1_str_len = strlen(sha1_str);
	size_t compile_status_str_len = strlen(compile_status_str);
	size_t split_len2 = strlen(split_str2);

	to_copy = sha1_str_len + split_len2 + compile_status_str_len + 1U;
	if (to_copy > sizeof(info->commit_info)) {
		DDR_LOG(DDR_LOG_ERR, "DDR version info is too long\n");
		return -1;
	}
	memcpy((void *)info->commit_info, (const void *)sha1_str, sha1_str_len);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memcpy((void *)info->commit_info + sha1_str_len, (const void *)split_str2, split_len2);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	memcpy((void *)info->commit_info + sha1_str_len + split_len2, (const void *)compile_status_str, compile_status_str_len);
	info->commit_info[to_copy - 1U] = (uint8_t)'\0';  // Ensure null termination

	return 0;
}

static int32_t hb_ddr_para_module_init(hb_module_t *module, void** para)
{
	if (module == NULL) {
		return HB_MODULE_ERROR_INVAL;
	}

	if (module->inited) {
		return HB_MODULE_OK;
	}

	// Setup - Bss Clear
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	*para = (void*)&g_ddr_para_init;
	module->inited = 0;

	return HB_MODULE_OK;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
DECLARE_HB_MODULE(hb_para_init, 0, DDR_SW_VERSION_HEX, hb_ddr_para_module_init);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
__weak const void *hb_ddr_get_module_addr()
{
	return &hb_module_hb_para_init;
}
