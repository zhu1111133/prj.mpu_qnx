// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2018, Linaro Limited
 * Copyright (c) 2021, EPAM Systems. All rights reserved.
 *
 * Based on plat-synquacer/rng_pta.c
 *
 */

#include <assert.h>
#include <config.h>
#include <kernel/pseudo_ta.h>
#include <kernel/delay.h>
#include <kernel/unwind.h>
#include <mm/core_memprot.h>
#include "sdei_backtrace.h"
#include <tee/entry_fast.h>
#include "sm/optee_smc.h"
#include <kernel/misc.h>

#define PTA_NAME "pta.backtrace"
#define PTA_SDEI_BT_UUID { 0x159eefb9, 0x4b4d, 0x43cf, \
		{ 0xa2, 0x72, 0x9a, 0x11, 0xa8, 0x46, 0x8c, 0x81 } }


#define PTA_CMD_DELAY 0x0
#define PTA_CMD_SDEI_BACKTRACE_INIT 0x1
#define PTA_CMD_SDEI_BACKTRACE_ENTRY 0x2

static TEE_Result sdei_bt_delay(uint32_t types,
			       TEE_Param params[TEE_NUM_PARAMS])
{
	if (types != TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_VALUE_INPUT,
				     (uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE)) {
		EMSG("bad parameters types: 0x%" PRIx32, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	IMSG("%s: optee will delay for %d ms at cpu %zu\n", \
		 __func__, params[0].value.a, __get_core_pos());
	mdelay(params[0].value.a);
	IMSG("%s: optee delay done at cpu %zu\n", __func__, __get_core_pos());

	return TEE_SUCCESS;
}

static TEE_Result sdei_optee_backtrace_init(uint32_t types,
				  TEE_Param params[TEE_NUM_PARAMS])
{
	paddr_t optee_ctx_paddr;
	paddr_t optee_entry_paddr;
	unsigned long ret = 0;

	if (types != TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE)) {
		DMSG("bad parameters types: 0x%" PRIx32, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	(void) params;

	optee_ctx_paddr = virt_to_phys(optee_ctx);
	optee_entry_paddr = virt_to_phys(sdei_backtrace_entry);

	IMSG("%s: optee sdei_backtrace_entry vaddr = %lx, paddr = %lx, ctx addr = %lx\n",
		 __func__, (paddr_t)sdei_backtrace_entry, optee_entry_paddr, optee_ctx_paddr);

	ret = thread_smc(HB_SIP_BACKTRACE_CONTROL, HB_SIP_CMD_BACKTRACE_INIT,
			 optee_entry_paddr, optee_ctx_paddr);
	IMSG("%s: HB_SIP_BACKTRACE_CONTROL init return %lu\n", __func__, ret);

	return (TEE_Result)ret;
}

static TEE_Result sdei_optee_backtrace_entry(uint32_t types,
				  TEE_Param params[TEE_NUM_PARAMS])
{
	if (types != TEE_PARAM_TYPES((uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE,
				     (uint32_t)TEE_PARAM_TYPE_NONE)) {
		DMSG("bad parameters types: 0x%" PRIx32, types);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	(void) params;
	IMSG("%s: %d\n", __func__, __LINE__);
	print_kernel_stack();
	IMSG("Saved secure trace:\n");
	sdei_backtrace(1);

	return TEE_SUCCESS;
}

static TEE_Result invoke_command(void *session __unused,
				 uint32_t cmd, uint32_t ptypes,
				 TEE_Param params[TEE_NUM_PARAMS])
{
	FMSG(PTA_NAME" command %#"PRIx32" ptypes %#"PRIx32, cmd, ptypes);

	switch (cmd) {
	case PTA_CMD_DELAY:
		return sdei_bt_delay(ptypes, params);
	case PTA_CMD_SDEI_BACKTRACE_INIT:
		return sdei_optee_backtrace_init(ptypes, params);
	case PTA_CMD_SDEI_BACKTRACE_ENTRY:
		return sdei_optee_backtrace_entry(ptypes, params);
	default:
		EMSG("%s: Invalid cmd %d\n", __func__, cmd);
		break;
	}

	return TEE_ERROR_NOT_IMPLEMENTED;
}

pseudo_ta_register(.uuid = PTA_SDEI_BT_UUID, .name = PTA_NAME,
		   .flags = PTA_ALLOWED_FLAGS,
		   .invoke_command_entry_point = invoke_command);
