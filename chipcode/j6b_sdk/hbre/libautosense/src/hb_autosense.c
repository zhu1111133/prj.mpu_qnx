//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/**
 * @file hobot_autosense.c
 *
 * @NO{S06E03C04}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stdlib.h>
#include <stdio.h>
#include <tee_client_api.h>
#include <string.h>

#include <hb_autosense.h>
#include "hb_autosense_pta.h"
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
	TEEC_UUID   uuid = HB_AUTOSENSE_UUID;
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
 * @brief read autosense value interface
 *
 * @param[in] chip: Autosense chip number to read, default to 0, not used in J6x, just compitable j5
 *                   range: [0, 0]; default: 0
 * @param[in] bank:  Autosense bank number to read
 * @param[out] value: the value read from autosense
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
uint32_t hb_autosense_read(const uint32_t bank, uint32_t *value)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if(value == NULL) {
		res = TEEC_ERROR_BAD_PARAMETERS;
		return res;
	}
	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.params[0].value.a = bank;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INOUT, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_AUTOSENSE_CMD_READ, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*value = op.params[0].value.a;
	}
	terminate_tee_session(&ctx);
	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief keep autosense bank reset interface
 * @WARN: this func will cause chip reset and keep autosense value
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
//coverity[misra_c_2012_rule_8_7_violation]], ## violation reason SYSSW_V_8.7_02
uint32_t hb_autosense_keep_reset(void)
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
	op.paramTypes =
		TEEC_PARAM_TYPES(TEEC_NONE, TEEC_NONE, TEEC_NONE, TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_AUTOSENSE_CMD_KEEP_RESET, &op,
				 &err_origin);
	/*reset here and never return*/
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief flush autosense bank reset interface
 * @WARN: this func will cause chip reset and flush autosense value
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
static uint32_t hb_autosense_flush_reset(void)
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
	op.paramTypes =
		TEEC_PARAM_TYPES(TEEC_NONE, TEEC_NONE, TEEC_NONE, TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_AUTOSENSE_CMD_FLUSH_RESET, &op,
				 &err_origin);
	/*reset here and never return*/
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief write autosense value interface
 *
 * @param[in] chip: autosense chip number to write, default to 0, not used in J6x, just compitable j5
 *                   range: [0, 0]; default: 0
 * @param[in] bank:  autosense bank number to write
 * @param[out] value: the value write to autosense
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
uint32_t hb_autosense_debug_write(const uint32_t bank, const uint32_t value)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;
	pr_info("%s %d:bank %d, val 0x%x\n", __func__, __LINE__, bank, value);

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.params[0].value.a = bank;
	op.params[0].value.b = value;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_AUTOSENSE_CMD_DEBUG_WRITE, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}
__attribute__((unused)) static uint32_t hb_autosense_debug_clear(void)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;
	pr_info("%s %d\n", __func__, __LINE__);

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_NONE, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_AUTOSENSE_CMD_DEBUG_CLEAR, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);

	(void)hb_autosense_debug_write;
	(void)hb_autosense_keep_reset;
	(void)hb_autosense_flush_reset;
	return res;
}

