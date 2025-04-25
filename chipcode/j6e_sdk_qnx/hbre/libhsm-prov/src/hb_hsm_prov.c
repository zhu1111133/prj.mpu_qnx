
#include <stdlib.h>
#include <stdio.h>
#include <tee_client_api.h>
#include <string.h>

#include "hb_hsm_prov_pta.h"
#include "hb_hsm_prov.h"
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
	TEEC_UUID   uuid = HSM_PROV_UUID;
	uint32_t    origin;
	TEEC_Result res;

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &ctx->ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InitializeContext failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS]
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
int32_t hb_hsm_prov_key(void)
{
#if 0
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

	/*shm api:TEEC_AllocateSharedMemory*/
	memset(&op, 0, sizeof(op));
	op.paramTypes =
		TEEC_PARAM_TYPES((uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE,
			(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	res = TEEC_InvokeCommand(&ctx.sess, HSM_PROV_CMD_PROV_KEY, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	}
	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
#endif
	return 0;
}
/**
 * @NO{S06E11C08}
 * @ASIL{B}
 * @brief prov hsm fw interface, unuse and reseverd
 *
 * @param[in] type: fw type
 * @param[in] fw_addr: fw addr to be prov
 * @param[in] fw_size: fw size
 *
 * @retval =0: success
 * @retval !=0: failure
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t hb_hsm_prov_fw(uint32_t type, uint8_t *fw_addr, uint32_t fw_size)
{
	/*for compitible*/
	return 0;
}

//disable fake efuse
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t hb_hsm_prov_disable_fakemode(void)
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

	/*shm api:TEEC_AllocateSharedMemory*/
	memset(&op, 0, sizeof(op));
	op.paramTypes =
		TEEC_PARAM_TYPES((uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE,
			(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	pr_info("Prov Fw Disable fake mode Begin\n");
	res = (TEEC_Result)TEEC_InvokeCommand(&ctx.sess, HSM_PROV_CMD_DIS_FAKEMODE, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	}
	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
}

//update lifecycle
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t hb_hsm_prov_fw_finish(void)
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

	/*shm api:TEEC_AllocateSharedMemory*/
	memset(&op, 0, sizeof(op));
	op.paramTypes =
		TEEC_PARAM_TYPES((uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE,
			(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	pr_info("Prov Fw Finish Begin\n");
	res = (TEEC_Result)TEEC_InvokeCommand(&ctx.sess, HSM_PROV_CMD_PROV_FW_FINISH, &op,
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
int32_t hb_hsm_prov_fw_set_mode(uint32_t mode)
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

	/*shm api:TEEC_AllocateSharedMemory*/
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
		(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);
	op.params[0].value.a = mode;

	pr_info("Prov Set Mode Begin\n");
	res = TEEC_InvokeCommand(&ctx.sess, HSM_PROV_CMD_SET_MODE, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	}
	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
}
