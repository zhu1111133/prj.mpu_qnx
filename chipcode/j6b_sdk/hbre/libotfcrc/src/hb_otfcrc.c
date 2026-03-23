/**
 * @file hobot_otfcrc.c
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

#include "hb_otfcrc_pta.h"
#include "hb_otfcrc.h"
#include "logging.h"

/**
 * @struct optee_ctx
 * Define optee context struct.
 * @NO{S06E03C04}
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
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
	TEEC_UUID   uuid = HB_OTFCRC_UUID;
	uint32_t    origin;
	TEEC_Result res;

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &ctx->ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("TEEC_InitializeContext failed with code 0x%x\n", res);
		return res;
	}
	/* Open a session with the TA */
	res = TEEC_OpenSession(&ctx->ctx, &ctx->sess, &uuid, TEEC_LOGIN_PUBLIC,
			       NULL, NULL, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("TEEC_Opensession failed with code 0x%x origin 0x%x\n",
		       res, origin);
		TEEC_FinalizeContext(&ctx->ctx);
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

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_otfcrc_init(uint32_t input_reflect, uint32_t result_reflect,
			hb_otfcrc_polymode poly_mode, uint32_t ini_val,
			uint32_t xor_outval, uint32_t data_len)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if (data_len > OTFCRC_MAX_DATA_LEN) {
		pr_err("crc data len should be less than 0x%x, data len 0x%x\n",
		       OTFCRC_MAX_DATA_LEN, data_len);
		res = TEEC_ERROR_EXCESS_DATA;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

	if (poly_mode >= MAX_CRC_MODE) {
		pr_err("crc mode should be less than 0x%x\n",
		       MAX_CRC_MODE);
		res = TEEC_ERROR_EXCESS_DATA;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

	res = prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_VALUE_INPUT,
					 TEEC_VALUE_INPUT, TEEC_NONE);
	op.params[0].value.a = input_reflect;
	op.params[0].value.b = result_reflect;
	op.params[1].value.a = (uint32_t)poly_mode;
	op.params[1].value.b = ini_val;
	op.params[2].value.a = xor_outval;
	op.params[2].value.b = data_len;

	pr_info("Invoking TA_OTFCRC_CMD_INIT\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_OTFCRC_CMD_INIT, &op,
				 &err_origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
exit:
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_otfcrc_fini_getcrc(uint32_t *otfcrc)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);
	pr_info("Invoking TA_OTFCRC_CMD_GETCRC\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_OTFCRC_CMD_GETCRC, &op,
				 &err_origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*otfcrc = op.params[0].value.a;
	}

	terminate_tee_session(&ctx);
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_otfcrc_fini_checkcrc(uint32_t otfcrc)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	op.params[0].value.a = otfcrc;
	pr_info("Invoking TA_OTFCRC_CMD_CHECKCRC\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_OTFCRC_CMD_CHECKCRC, &op,
				 &err_origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}
