//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file hobot_efuse.c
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

#include <hb_efuse.h>
#include "hb_efuse_pta.h"
#include "logging.h"

#define HEADER_LENGTH		192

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
	TEEC_UUID   uuid = HB_EFUSE_UUID;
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
	if (res != (uint32_t)TEEC_SUCCESS)
		pr_err("TEEC_Opensession failed with code 0x%x origin 0x%x\n",
		       res, origin);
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
 * @brief read efuse value interface
 *
 * @param[in] chip: Efuse chip number to read, default to 0, not used in J6x, just compitable j5
 *                   range: [0, 0]; default: 0
 * @param[in] bank:  Efuse bank number to read
 * @param[out] value: the value read from efuse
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
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_read(const uint32_t bank, uint32_t *value)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if(value == NULL) {
		return TEEC_ERROR_BAD_PARAMETERS;
	}
	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.params[0].value.a = bank;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_VALUE_OUTPUT,
					 TEEC_NONE, TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_READ, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*value = op.params[1].value.a;
	}

	terminate_tee_session(&ctx);
	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief write efuse value interface
 *
 * @param[in] chip: Efuse chip number to write, default to 0, not used in J6x, just compitable j5
 *                   range: [0, 0]; default: 0
 * @param[in] bank:  Efuse bank number to write
 * @param[out] value: the value write to efuse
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
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_write(const uint32_t bank, const uint32_t value)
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
	op.params[0].value.a = bank;
	op.params[0].value.b = value;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_WRITE, &op,
				 &err_origin);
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
 * @brief lock efuse bank interface
 *
 * @param[in] chip: Efuse chip number to lock, default to 0, not used in J6x, just compitable j5
 *                   range: [0, 0]; default: 0
 * @param[in] bank:  Efuse bank number to lock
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
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_lock(const uint32_t bank)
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
	op.params[0].value.a = bank;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_LOCK, &op,
				 &err_origin);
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
 * @brief get efuse permission interface
 *
 * @param[in] bank:  Efuse bank number to get permission
 * @param[out] permission: the permmission read from efuse, EFUSE_BANK_READ_PERM_MASK EFUSE_BANK_WRITE_PERM_MASK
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
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_get_permissions(const uint32_t bank, uint32_t *permission)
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
	op.params[0].value.a = bank;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_VALUE_OUTPUT,
					 TEEC_NONE, TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_GET_PERM, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*permission = op.params[1].value.a;
	}
	pr_info("%s %d: EFUSE permission 0x%x\n", __func__, __LINE__,
		op.params[1].value.a);
	terminate_tee_session(&ctx);
	return res;
}

/**
 * @NO{S06E03C04}
 * @ASIL{B}
 * @brief get efuse lock status interface
 *
 * @param[in] chip: Efuse chip number to get status, default to 0, not used in J6x, just compitable j5
 *                   range: [0, 0]; default: 0
 * @param[in] bank:  Efuse bank number to get status
 * @param[out] status: the lock status read from efuse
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
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_get_lock_status(const uint32_t bank, uint32_t *islocked)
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
	op.params[0].value.a = bank;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_VALUE_OUTPUT,
					 TEEC_NONE, TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_GET_LOCK_STATUS, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*islocked = op.params[1].value.a;
	}
	terminate_tee_session(&ctx);
	return res;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_destroy_key(uint8_t *nouce, uint32_t nouce_size,
			    uint8_t *iv, uint32_t iv_size,
			    uint8_t *gmac, uint32_t gmac_size)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if ((nouce_size != EFUSE_AUTH_NOUCE_SIZE) ||
	    (iv_size != EFUSE_AUTH_IV_SIZE) ||
	    (gmac_size != EFUSE_AUTH_GMAC_SIZE)) {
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
	op.params[1].tmpref.buffer = (void *)nouce;
	op.params[1].tmpref.size = nouce_size;
	op.params[2].tmpref.buffer = (void *)iv;
	op.params[2].tmpref.size = iv_size;
	op.params[3].tmpref.buffer = (void *)gmac;
	op.params[3].tmpref.size = gmac_size;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_NONE, TEEC_MEMREF_TEMP_INPUT,
					 TEEC_MEMREF_TEMP_INPUT,
					 TEEC_MEMREF_TEMP_INPUT);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_DESTROY_KEY, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_host_anti_write(const uint32_t anti_num, uint8_t *nouce,
				  uint32_t nouce_size, uint8_t *iv,
				  uint32_t iv_size, uint8_t *gmac,
				  uint32_t gmac_size)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if ((nouce_size != EFUSE_AUTH_NOUCE_SIZE) ||
	    (iv_size != EFUSE_AUTH_IV_SIZE) ||
	    (gmac_size != EFUSE_AUTH_GMAC_SIZE)) {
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
	op.params[0].value.a = anti_num;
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
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_HOST_ANTI_WRITE, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_host_anti_read(uint32_t *anti_num)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;

	if(anti_num == NULL)
	{
		return TEEC_ERROR_BAD_PARAMETERS;
	}
	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_HOST_ANTI_READ, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	} else {
		*anti_num = op.params[0].value.a;
	}
	terminate_tee_session(&ctx);
	return res;
}

static int32_t read_hsmfw_header(uint8_t *header, size_t header_length)
{
	int fd;
	int ret = 0;

	fd = open("/dev/mtd3", O_RDONLY);
	if (fd < 0) {
		pr_err("%s:open /dev/mtd3 failed %d\n", __func__, fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = lseek(fd, 0, SEEK_SET);
	if (ret < 0) {
		pr_err("%s:lseek /dev/mtd3 failed\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violatiion reason SYSSW_V_15.1_01
		goto err;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = read(fd, header, header_length);
	if (ret < 0)
		pr_err("%s:read /dev/mtd3 failed\n",__func__);

err:
	if (fd >= 0) {
		close(fd);
	}

	return ret;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_hsm_anti_update(void)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res;
	struct optee_ctx ctx;
	uint8_t header[HEADER_LENGTH];

	if (read_hsmfw_header(header, sizeof(header)) < 0) {
		pr_err("%s read_hsmfw_header failed\n", __func__);
		res = TEEC_ERROR_STORAGE_NO_SPACE;
		return res;
	}

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("%s:prepare_tee_session failed with code 0x%x\n",__func__, res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	op.params[1].tmpref.buffer = header;
	op.params[1].tmpref.size = HEADER_LENGTH;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_NONE, TEEC_MEMREF_TEMP_INPUT,
				TEEC_NONE, TEEC_NONE);

	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_HSM_ANTI_UPDATE, NULL,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("%s TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
			__func__, res, err_origin);
	}

	terminate_tee_session(&ctx);

	return res;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violatiion reason SYSSW_V_HIS_VOCF_01
uint32_t hb_efuse_hsm_anti_read(uint32_t *anti_num, bool efuse)
{
	TEEC_Operation	 op;
	uint32_t	 err_origin;
	TEEC_Result	 res = TEEC_SUCCESS;
	struct optee_ctx ctx;
	uint8_t header[HEADER_LENGTH];

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("%s:prepare_tee_session failed with code 0x%x\n",
			__func__, res);
		return res;
	}
	memset(&op, 0, sizeof(op));

	if (efuse) { // read anti number from efuse
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_NONE,
			TEEC_NONE, TEEC_NONE);

		res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_HSM_ANTI_READ, &op,
					&err_origin);
	} else { // read anti number from Hsmfw
		if (read_hsmfw_header(header, sizeof(header)) < 0) {
			pr_err("%s read_hsmfw_header failed\n", __func__);
			res = TEEC_ERROR_STORAGE_NO_SPACE;
			terminate_tee_session(&ctx);
			return res;
		}

		op.params[1].tmpref.buffer = header;
		op.params[1].tmpref.size = HEADER_LENGTH;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_MEMREF_TEMP_INPUT,
					TEEC_NONE, TEEC_NONE);
		res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_HSM_ANTI_READ_FW, &op,
					&err_origin);
	}

	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("%s TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
			__func__, res, err_origin);
	} else {
		*anti_num = op.params[0].value.a;
	}

	terminate_tee_session(&ctx);

	return res;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_set_autodebug_mode(void)
{
	TEEC_Operation op;
	uint32_t err_origin;
	TEEC_Result res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_NONE, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_SET_AUTODEBUG, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_set_normal_mode(void)
{
	TEEC_Operation op;
	uint32_t err_origin;
	TEEC_Result res;
	struct optee_ctx ctx;

	res = prepare_tee_session(&ctx);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("prepare_tee_session failed with code 0x%x\n", res);
		return res;
	}

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_NONE, TEEC_NONE, TEEC_NONE,
					 TEEC_NONE);
	res = TEEC_InvokeCommand(&ctx.sess, TA_EFUSE_CMD_SET_NORMAL, &op,
				 &err_origin);
	if (res != (uint32_t)TEEC_SUCCESS) {
		pr_err("TEEC_InvokeCommand failed with code 0x%x origin 0x%x\n",
		       res, err_origin);
	}
	terminate_tee_session(&ctx);
	return res;
}
// coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t hb_efuse_get_uid(uint8_t *uid_buf, uint8_t uid_buf_len)
{
	TEEC_Result res = TEEC_SUCCESS;
	uint8_t  uid_banks = 3;
	uint32_t i = 0;
	uint32_t value_tmp;

	if (uid_buf == NULL) {
		res = TEEC_ERROR_BAD_PARAMETERS;
		pr_err("%s parameter err\n", __func__);
		return res;
	}

	if (uid_buf_len < uid_banks * sizeof(uint32_t)) {
		res = TEEC_ERROR_BAD_PARAMETERS;
		pr_err("%s length of uid_buf should >= %lu bytes\n",
			__func__, uid_banks * sizeof(uint32_t));
		return res;
	}

	for (i = 0; i < uid_banks; i++) {
		res = hb_efuse_read(i, &value_tmp);
		if (res != (uint32_t)TEEC_SUCCESS) {
			pr_err("%s read efuse error, i = %d\n", __func__, i);
			return res;
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			memcpy(uid_buf + i * sizeof(uint32_t), (uint8_t*)&value_tmp, sizeof(uint32_t));
		}
	}

	return res;
}
