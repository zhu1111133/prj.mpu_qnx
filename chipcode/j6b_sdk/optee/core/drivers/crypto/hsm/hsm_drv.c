// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright 2013-2025 SIGI
 *
 * Brief   HSM Global .
 */
#include <mm/core_mmu.h>
#include <initcall.h>
#include <kernel/panic.h>
#include <tee_api_types.h>
#include <platform_config.h>
#include "hsm_ipc_service.h"


/* Crypto driver initialization */
static TEE_Result hsm_driver_init(void)
{
	TEE_Result res = TEE_ERROR_GENERIC;

#ifndef CFG_QEMU_EMU
/*
	res = hsm_ram_init();
	if (res != 0) {
		res = -1;
		goto exit_init;
	}
*/
#endif
	res = hsm_ipc_service_init();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("HSM Driver initialization fail(0x%" PRIx32 ")", res);
		panic();
	}

	return res;
}

service_init(hsm_driver_init);
