//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file hobot_lifecycle.c
 *
 * @NO{S06E03C04}
 *
 * @ASIL{B}
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <tee_client_api.h>
#include <string.h>

#include "hb_lifecycle_pta.h"
#include "hb_lifecycle.h"
#include "logging.h"

/**
 * @struct optee_ctx
 * Define optee context struct.
 * @NO{S06E03C04}
 */
struct optee_ctx {
	TEEC_Context ctx; /**< Optee context */
	TEEC_Session sess; /**< Optee session */
};

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief Build optee session
 *
 * @param[out] ctx: Optee context to be initialize
 *
 * @retval =0: success
 * @retval !=0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEEC_Result prepare_tee_session(struct optee_ctx *ctx)
{
	TEEC_UUID   uuid = HB_LIFECYCLE_UUID;
	uint32_t    origin;
	TEEC_Result res;

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &ctx->ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InitializeContext failed with code 0x%x\n", res);
		return res;
	}
	/* Open a session with the TA */
	res = TEEC_OpenSession(&ctx->ctx, &ctx->sess, &uuid, TEEC_LOGIN_PUBLIC,
			       NULL, NULL, &origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_Opensession failed with code 0x%x origin 0x%x\n",
		       res, origin);
	}

	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief Terminate optee session
 *
 * @param[in] ctx: Optee context to be deinit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void terminate_tee_session(struct optee_ctx *ctx)
{
	TEEC_CloseSession(&ctx->sess);
	TEEC_FinalizeContext(&ctx->ctx);
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief Read lifecycle state
 *
 * @param[out] state: lifecycle state
 *
 * @retval =0: success
 * @retval !=0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hb_lifecycle_read(uint32_t *state)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);
	pr_info("Invoking TA_LIFECYCLE_CMD_READ\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_LIFECYCLE_CMD_READ, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*state = op.params[0].value.a;
	}

	pr_info("%s %d: read value 0x%x\n", __func__, __LINE__,
		op.params[0].value.a);
	terminate_tee_session(&ctx);
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
uint32_t hb_debugctrl_read(uint32_t *state)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);
	pr_info("Invoking TA_DEBUGCTRL_READ\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_DEBUGCTRL_READ, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*state = op.params[0].value.a;
	}

	pr_info("%s %d: read value 0x%x\n", __func__, __LINE__,
		op.params[0].value.a);
	terminate_tee_session(&ctx);
	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief Write lifecycle state
 *
 * @param[in] state: lifecycle state to be write
 *
 * @retval =0: success
 * @retval !=0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hb_lifecycle_write(const uint32_t state)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if (state > (uint32_t)LIFECYCLE_IFD) {
		pr_err("please use auth write api to write\n");
		return TEEC_ERROR_ACCESS_DENIED;
	}

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.params[0].value.a = state;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	pr_info("Invoking TA_LIFECYCLE_CMD_WRITE\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_LIFECYCLE_CMD_WRITE, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}

	terminate_tee_session(&ctx);
	return res;
}
// coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hb_lifecycle_auth_write(const uint32_t state, uint8_t *nouce,
				 uint32_t nouce_size, uint8_t *iv,
				 uint32_t iv_size, uint8_t *gmac,
				 uint32_t gmac_size)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if ((nouce_size != LIFECYCLE_AUTH_NOUCE_SIZE) ||
	    (iv_size != LIFECYCLE_AUTH_IV_SIZE) ||
	    (gmac_size != LIFECYCLE_AUTH_GMAC_SIZE)) {
		pr_err("input size error, nouce size %d, iv size %d, gmac size %d\n",
		       nouce_size, iv_size, gmac_size);
		return TEEC_ERROR_BAD_PARAMETERS;
	}

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.params[0].value.a = state;
	op.params[1].tmpref.buffer = (void *)nouce;
	op.params[1].tmpref.size = nouce_size;
	op.params[2].tmpref.buffer = (void *)iv;
	op.params[2].tmpref.size = iv_size;
	op.params[3].tmpref.buffer = (void *)gmac;
	op.params[3].tmpref.size = gmac_size;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					 TEEC_MEMREF_TEMP_INPUT,
					 TEEC_MEMREF_TEMP_INPUT,
					 TEEC_MEMREF_TEMP_INPUT);
	pr_info("Invoking TA_LIFECYCLE_CMD_AUTH_WRITE\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_LIFECYCLE_CMD_AUTH_WRITE, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}
