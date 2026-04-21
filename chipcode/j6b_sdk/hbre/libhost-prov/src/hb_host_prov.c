//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 - 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
#include <stdlib.h>
#include <stdio.h>
#include <tee_client_api.h>
#include <string.h>

#include "hb_host_prov_pta.h"
#include "hb_host_prov.h"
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
	TEEC_UUID   uuid = HOST_PROV_UUID;
	uint32_t    origin;
	TEEC_Result res;

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &ctx->ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InitializeContext failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	/* Open a session with the TA */
	res = TEEC_OpenSession(&ctx->ctx, &ctx->sess, &uuid, TEEC_LOGIN_PUBLIC,
			       NULL, NULL, &origin);
	if (res != (TEEC_Result)TEEC_SUCCESS)
		pr_err("TEEC_Opensession failed with code 0x%x origin 0x%x\n",
		       res, origin);

err:
	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief Terminate optee session
 *
 * @param[in] ctx: Optee context
 *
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

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violatiion reason SYSSW_V_HIS_VOCF_01
int32_t hb_host_prov_efusemap(uint32_t *efusemap, uint32_t efusemap_banknum)
{
	TEEC_Operation	 op = {0};
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if (efusemap == NULL || efusemap_banknum != PROV_EFUSEMAP_PACK_BANKNUM) {
		pr_err("efusemap error, efusemap_size %d\n", efusemap_banknum);
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE);
	op.params[0].tmpref.buffer = efusemap;
	op.params[0].tmpref.size = efusemap_banknum * sizeof(uint32_t);

	pr_info("Prov Host Efusemap Begin\n");
	res = TEEC_InvokeCommand(&ctx.sess, HOST_PROV_CMD_PROV_EFUSEMAP, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	}
	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violatiion reason SYSSW_V_HIS_VOCF_01
int32_t hb_host_prov_finish(uint32_t *efusemap, uint32_t efusemap_banknum)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if (efusemap == NULL || efusemap_banknum != PROV_EFUSEMAP_PACK_BANKNUM) {
		pr_err("efusemap error, efusemap_size %d\n", efusemap_banknum);
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_MEMREF_TEMP_INPUT,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE);
	op.params[0].tmpref.buffer = efusemap;
	op.params[0].tmpref.size = efusemap_banknum * sizeof(uint32_t);

	pr_info("Prov Host Efusemap Begin\n");
	res = TEEC_InvokeCommand(&ctx.sess, HOST_PROV_CMD_PROV_FINISH, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	}
	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t hb_host_prov_fw_set_mode(uint32_t mode)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE);
	op.params[0].value.a = mode;

	pr_info("Prov Set Mode Begin\n");
	res = TEEC_InvokeCommand(&ctx.sess, HOST_PROV_CMD_SET_MODE, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	}
	terminate_tee_session(&ctx);
err:
	return (int32_t)res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t hb_host_prov_get_chipmode(uint32_t *mode)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_OUTPUT,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE);
	pr_info("Get chip Mode Begin\n");
	res = TEEC_InvokeCommand(&ctx.sess, HOST_PROV_CMD_GET_CHIPMODE, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	} else {
		*mode = op.params[0].value.a;
	}
	terminate_tee_session(&ctx);
err:
	return (int32_t)res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t hb_host_prov_get_provsta(uint32_t *provsta)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_OUTPUT,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE,
									 (uint32_t)TEEC_NONE);
	pr_info("Get chip Mode Begin\n");
	res = TEEC_InvokeCommand(&ctx.sess, HOST_PROV_CMD_GET_PROVSTA, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	} else {
		*provsta = op.params[0].value.a;
	}
	terminate_tee_session(&ctx);
err:
	return (int32_t)res;
}
