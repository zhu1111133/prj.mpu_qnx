// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2024, Horizon
 */

/**
 * @file psci.c
 *
 * @NO{S06E07C02}
 * @ASIL{B}
 */

#include <stdint.h>
#include <trace.h>
#include <keep.h>
#include <compiler.h>
#include <types_ext.h>
#include <kernel/panic.h>
#include <kernel/thread.h>
#include <kernel/thread_private.h>
#include <kernel/delay.h>
#include "hsm_interface.h"
#include "hsm_ipc_service.h"
#include "hb_km_secure_key.h"
#include "hsm_crypto_drv.h"
#include "pm_crypto.h"
#include <hsm_log_ta.h>

/**
 * @NO{S06E07C02U}
 * @brief check thread is running
 *
 * @retval 0: thread is running
 * @retval 1: no thread is running
 * @callgraph
 * @callergraph
 * @design
 */
static bool is_no_thread_run(void)
{
	int i = 0;

	for (i = 0; i < CFG_NUM_THREADS; i++) {
		if (threads[i].state != THREAD_STATE_FREE) {
			return false;
		}
	}

	return true;
}

/**
 * @NO{S06E07C02I}
 * @brief optee suspend handler
 *
 * @retval 0: suspend success
 * @retval !=0: suspend failed
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
unsigned long thread_cpu_suspend_handler(unsigned long a0 __unused,
						unsigned long a1 __unused)
{
	uint32_t   ret_val = TEE_SUCCESS;
	uint16_t   part_type = 0;
	uint16_t   part_id = 0;
	uint32_t timeout = 2000;

	IMSG("optee cpu suspend entry .\n");
	while(1) {
		if (0U == timeout) {
			EMSG("optee busy .\n");
			return TEE_ERROR_BUSY;
		}
		if (is_no_thread_run()) {
			break;
		}
		timeout--;
		mdelay(1);
	}

	ret_val = hsm_check_ipc_ready();
	if (ret_val == (uint32_t)TEE_SUCCESS) {
		ret_val = hobot_km_suspend();
		if(ret_val != 0U) {
			EMSG("hobot_km_suspend failed .\n");
			return (unsigned long)ret_val;
		}

		hsm_log_suspend();
		ret_val = hobot_crypto_suspend();
		if(ret_val != 0U) {
			EMSG("hobot crypto suspend fail 0x%x\n", ret_val);
			return (unsigned long)ret_val;
		}
	} else {
		ret_val = TEE_SUCCESS;
	}

	ret_val = hsm_ipc_get_part(&part_type, &part_id);
	if(ret_val != 0U) {
		EMSG("get hsm ipc part ip failed .\n");
		return (unsigned long)ret_val;
	}

	ret_val = hsm_ipc_pm_setlock(part_type, 1U);
	if(ret_val != 0U) {
		EMSG("lock hsm ipc failed .\n");
	}
	IMSG("optee cpu suspend exit .\n");

	return (unsigned long)ret_val;
}
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
DECLARE_KEEP_PAGER(thread_cpu_suspend_handler);

/**
 * @NO{S06E07C02I}
 * @brief optee resume handler
 *
 * @retval 0: resume success
 * @retval !=0: resume failed
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
unsigned long thread_cpu_resume_handler(unsigned long a0 __unused,
					       unsigned long a1 __unused)
{
	uint32_t   ret_val = TEE_SUCCESS;
	uint16_t   part_type = 0;
	uint16_t   part_id = 0;

	IMSG("optee cpu resume entry .\n");
	hsm_ipc_service_reinit();
	ret_val = hsm_ipc_get_part(&part_type, &part_id);
	if(ret_val != 0U) {
		EMSG("get hsm ipc part ip failed .\n");
		return (unsigned long)ret_val;
	}

	ret_val = hsm_ipc_pm_setlock(part_type, 0U);
	if(ret_val != 0U) {
		EMSG("unlock hsm ipc failed .\n");
	}

	ret_val = hsm_check_ipc_ready();
	if (ret_val == (uint32_t)TEE_SUCCESS) {
		ret_val = hobot_km_resume();
		if(ret_val != 0U) {
			EMSG("unlock hsm ipc failed .\n");
			return (unsigned long)ret_val;
		}

		hsm_log_resume();
		ret_val = hobot_crypto_resume();
		if(ret_val != 0U) {
			EMSG("hobot crypto resume fail 0x%x\n", ret_val);
			return (unsigned long)ret_val;
		}
	} else {
		ret_val = TEE_SUCCESS;
	}

	IMSG("optee cpu resume exit .\n");
	
	return (unsigned long)ret_val;
}
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
DECLARE_KEEP_PAGER(thread_cpu_resume_handler);

/**
 * @NO{S06E07C03I}
 * @brief optee system off handler
 *
 * @retval TEE_SUCCESS: system off success
 * @retval !=TEE_SUCCESS: system off failed
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
unsigned long thread_system_off_handler(unsigned long a0 __unused,
					       unsigned long a1 __unused)
{
	return TEE_SUCCESS;
}
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
DECLARE_KEEP_PAGER(thread_system_off_handler);

/**
 * @NO{S06E07C03I}
 * @brief optee system reset handler
 *
 * @retval TEE_SUCCESS: system reset success
 * @retval !=TEE_SUCCESS: system reset failed
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
unsigned long thread_system_reset_handler(unsigned long a0 __unused,
						 unsigned long a1 __unused)
{
	return TEE_SUCCESS;
}
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
DECLARE_KEEP_PAGER(thread_system_reset_handler);
