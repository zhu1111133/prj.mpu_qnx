/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */
 
/**
 * @file hsm_trng_drv.c
 *
 * @NO{S06E08C07I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/cache.h>

#include <rng_support.h>

#include <hsm_crypto_ipc.h>
#include <hsm_crypto_drv.h>

static TEE_Result hw_get_random_bytes_dummy(void *buf, size_t len)
{
	size_t i = 0;
	static uint8_t a = 0;

	for (i = 0; i < len; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		((uint8_t *)buf)[i] = a;
		a++;
	}

	return TEE_SUCCESS;
}

/**
 * @brief get trng data from HSM
 *
 * @param[in] buf trng buffer
 * @param[in] len length of the trng data
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hw_get_random_bytes(void *buf, size_t len)
{
	Hsm_MsgSrvType *trng_msg = NULL;
	Hsm_TrngSrv  *trng_req = NULL;
	TEE_Result res = TEE_ERROR_GENERIC;
	paddr_t buf_phys = 0;

	if (buf == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	res = hsm_check_ipc_ready();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return hw_get_random_bytes_dummy(buf, len);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	trng_msg = calloc(1, sizeof(Hsm_MsgSrvType));
	if (trng_msg == NULL) {
		EMSG("malloc len %ld fail", sizeof(Hsm_MsgSrvType));
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	trng_req = &trng_msg->HsmSrv.TrngReq;

	buf_phys = virt_to_phys(buf);

	trng_req->addr_trng = (uint32_t)buf_phys;
	trng_req->length_trng = (uint32_t)len;

	cache_operation(TEE_CACHEINVALIDATE, buf, len);

	res = hsm_trng_ipc(trng_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		IMSG("trng ipc fail with code 0x%x", res);
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(trng_msg);

	return res;
}

