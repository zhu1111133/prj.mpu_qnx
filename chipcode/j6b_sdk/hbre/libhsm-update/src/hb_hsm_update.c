//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 - 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hobot_fw_update.c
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
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "hb_hsm_update_pta.h"
#include "hb_hsm_update.h"
#include "logging.h"

#define RCA_LENGTH_MAX		1024u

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
	TEEC_UUID   uuid = HSM_FW_UPDATE_UUID;
	uint32_t    origin;
	TEEC_Result res;

	/* Initialize a context connecting us to the TEE */
	res = TEEC_InitializeContext(NULL, &ctx->ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InitializeContext failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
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

static int32_t read_rootca(u_int8_t *rootca, size_t rca_len)
{
	int fd;
	int32_t ret = -1;

	fd = open("/dev/mtd5", O_RDONLY);
	if (fd < 0) {
		pr_err("%s:open /dev/mtd5 failed %d\n",
			__func__, fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = (int32_t)lseek(fd, 0, SEEK_SET);
	if (ret < 0) {
		pr_err("%s:lseek /dev/mtd5 failed\n",
			__func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	ret = (int32_t)read(fd, rootca, rca_len);
	if (ret < 0) {
		pr_err("%s:read /dev/mtd5 failed\n",
			__func__);
	}

err:
	close(fd);
err1:
	return ret;
}

static uint32_t hb_load_rca2hsm(void)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;
	TEEC_TempMemoryReference *tmpref;
	uint8_t rca[RCA_LENGTH_MAX];
	uint32_t rca_len = RCA_LENGTH_MAX;

	if (read_rootca(rca, rca_len) < 0) {
		pr_err("%s read_hsmfw_header failed\n", __func__);
		res = TEEC_ERROR_STORAGE_NO_SPACE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("%s:prepare_tee_session failed with code 0x%x\n",
			__func__, res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	memset(&op, 0, sizeof(op));
	tmpref = &op.params[1].tmpref;
	tmpref->buffer = rca;
	tmpref->size = rca_len;
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_NONE,
				(uint32_t)TEEC_MEMREF_TEMP_INPUT,
				(uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);

	res = TEEC_InvokeCommand(&ctx.sess, TA_FW_UPDATE_CMD_LOAD_RCA, NULL,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("%s TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
			__func__, res, err_origin);
	}

	terminate_tee_session(&ctx);

err:
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violatiion reason SYSSW_V_HIS_VOCF_01
int32_t hb_hsm_fw_init(uint32_t fw_type, uint8_t *cert_addr, uint32_t cert_size,
		       uint8_t *hsm_fw_addr, uint32_t hsm_fw_size,
		       uint8_t *nouce)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;
	printf("%s: hbre Compile Time %s %s\n", __FILE__, __DATE__, __TIME__);

	/* load rca into hsm from flash */
	res = hb_load_rca2hsm();
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("%s hb_load_rca2hsm failed 0x%x\n", __func__, res);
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
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_OUTPUT);
	op.params[0].value.a = fw_type;
	op.params[1].tmpref.buffer = cert_addr;
	op.params[1].tmpref.size = cert_size;
	op.params[2].tmpref.buffer = hsm_fw_addr;
	op.params[2].tmpref.size = hsm_fw_size;
	op.params[3].tmpref.buffer = nouce;
	op.params[3].tmpref.size = NOUCE_SIZE;

	pr_info("Invoking TA_FWUPDATE_CMD_UPDATE\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_FW_UPDATE_CMD_INIT, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}

	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violatiion reason SYSSW_V_8.7_02
int32_t hb_hsm_fw_auth(uint32_t fw_type, uint8_t *signature)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/*shm api:TEEC_AllocateSharedMemory*/
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INPUT,
					 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);
	op.params[0].value.a = fw_type;
	op.params[1].tmpref.buffer = signature;
	op.params[1].tmpref.size = SIGNATURE_SIZE;

	pr_info("Invoking TA_FWUPDATE_CMD_UPDATE\n");
	res = TEEC_InvokeCommand(&ctx.sess, TA_FW_UPDATE_CMD_AUTH, &op,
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
int32_t hb_hsm_fw_recrypt(uint32_t fw_type, uint8_t *fw_buf, uint32_t fw_size)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/*shm api:TEEC_AllocateSharedMemory*/
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES((uint32_t)TEEC_VALUE_INPUT,
					 (uint32_t)TEEC_MEMREF_TEMP_INOUT,
					 (uint32_t)TEEC_NONE, (uint32_t)TEEC_NONE);
	op.params[0].value.a = fw_type;
	op.params[1].tmpref.buffer = fw_buf;
	op.params[1].tmpref.size = fw_size;

	res = TEEC_InvokeCommand(&ctx.sess, TA_FW_UPDATE_CMD_RECRYPT, &op,
				 &err_origin);
	if (res != (TEEC_Result)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin)
	}
	terminate_tee_session(&ctx);

err:
	return (int32_t)res;
}
