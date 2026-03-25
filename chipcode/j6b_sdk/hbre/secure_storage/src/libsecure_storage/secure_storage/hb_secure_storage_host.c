//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_secure_storage_host.c
 *
 * @NO{S06E03C05}
 * @ASIL{B}
 */
#include <err.h>
#include <stdio.h>
#include <string.h>

/* OP-TEE TEE client API (built by optee_client) */
#include <tee_client_api.h>

#include "hb_secure_storage_ta.h"
#include "hb_secure_storage_host.h"
#include "hb_st_key_manager.h"

#include <log.h>

#define TEE_STORAGE_PRIVATE_REE 0x80000000
#define TEE_STORAGE_PRIVATE_RPMB 0x80000100
#define TEE_STORAGE_BAD_PARAM	0xbadu

struct optee_ctx_st_host {
	int32_t inited;
	TEEC_Context ctx;    /**< TEE context */
	TEEC_Session sess;   /**< TEE session */
};

static struct optee_ctx_st_host s_ctx; //存储上下文

static uint32_t storage_type_trans(uint32_t storage_type) {
	uint32_t ret;

	if (storage_type == SECURE_STORAGE_PRIVATE_RPMB) {
		ret = TEE_STORAGE_PRIVATE_RPMB;
	}
	else if (storage_type == SECURE_STORAGE_PRIVATE_REE) {
		ret = TEE_STORAGE_PRIVATE_REE;
	} else {
		ret = TEE_STORAGE_BAD_PARAM;
	}
	return ret;
}

/**
 * @NO{S06E03C05I}
 * @brief establish connection between CA and secure storage TA
 *
 * @param[in] ctx: Represent the connection with TA
 *
 * @retval TEEC_SUCCESS:Session open success
 * @retval !=TEEC_SUCCESS:Session open fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_prepare_tee_session()
{
	TEEC_UUID uuid = TA_SECSTOR_UUID;
	uint32_t origin;
	TEEC_Result res;

	if (s_ctx.inited == 1)
		return TEEC_SUCCESS;

	res = TEEC_InitializeContext(NULL, &s_ctx.ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("TEEC_InitializeContext failed with code 0x %x", res);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	res = TEEC_OpenSession(&s_ctx.ctx, &s_ctx.sess, &uuid,
			TEEC_LOGIN_PUBLIC, NULL, NULL, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("TEEC_Opensession failed with code 0x%x origin 0x%x",
			res, origin);
		TEEC_FinalizeContext(&s_ctx.ctx);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	s_ctx.inited = 1;

err_exit:
	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief free resources and close the connection with TEE
 *
 * @param[in] ctx: Represent the connection with TA
 *
 * @return None
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_terminate_tee_session()
{
	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	TEEC_CloseSession(&s_ctx.sess);
	TEEC_FinalizeContext(&s_ctx.ctx);

	s_ctx.inited = 0;

	return TEEC_SUCCESS;
}

/**
 * @NO{S06E03C05I}
 * @brief secure storage object create
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] storage_type: indicates which Trusted Storage Space to access, SECURE_STORAGE_PRIVATE_REE or SECURE_STORAGE_PRIVATE_RPMB
 * @param[in] filename: name of the file
 * @param[in] len: length of the file name
 * @param[in] data: initial data of the created file
 * @param[in] data_size: initial data length of the created file
 * @param[in] flag: determine the settings of the created file, see DataFlag
 * @param[out] obj: contains the opened handle upon successful completion
 *
 * @retval TEEC_SUCCESS: obj create success
 * @retval !=TEEC_SUCCESS: obj create fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_create(uint32_t storage_type, 
			const char *filename, uint32_t len, 
			uint8_t *data, size_t data_size,
			uint32_t flag, uint32_t *obj)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t tee_storage_type;

	if (s_ctx.inited != 1) {
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	tee_storage_type = storage_type_trans(storage_type);
	if (TEE_STORAGE_BAD_PARAM == tee_storage_type) {
		res = TEEC_ERROR_BAD_PARAMETERS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_MEMREF_TEMP_INPUT,
				TEEC_VALUE_OUTPUT);
	op.params[0].value.a = tee_storage_type;
	op.params[0].value.b = flag;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[1].tmpref.buffer = (void *)filename;
	op.params[1].tmpref.size = len;
	op.params[2].tmpref.buffer = (void *)data;
	op.params[2].tmpref.size = data_size;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_CREATE, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_CREATE);
	else
		*obj = op.params[3].value.a;
err_exit:
	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief open the file, shoule be called before any operation
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] storage_type: indicates which Trusted Storage Space to access, SECURE_STORAGE_PRIVATE_REE or SECURE_STORAGE_PRIVATE_RPMB
 * @param[in] filename: name of the file
 * @param[in] len: length of the file name
 * @param[in] flag: determine the settings of the opened file, see DataFlag. if flag contains TEE_DATA_FLAG_CREATE, the file will be created
 * @param[out] obj: contains the opened handle upon successful completion
 *
 * @retval TEEC_SUCCESS:obj open success
 * @retval !=TEEC_SUCCESS:obj open fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_open(uint32_t storage_type,
			const char *filename, uint32_t len,
			uint32_t flag, uint32_t *obj)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;
	uint32_t tee_storage_type;

	if (s_ctx.inited != 1) {
		res = TEEC_ERROR_ITEM_NOT_FOUND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	memset(&op, 0, sizeof(op));
	if ((flag & DATA_FLAG_CREATE) != 0u) {
		res = hb_secstor_create(storage_type, filename, len, 
					NULL, 0, flag & (~DATA_FLAG_CREATE), obj);
	}
	else {
		tee_storage_type = storage_type_trans(storage_type);
		if (TEE_STORAGE_BAD_PARAM == tee_storage_type) {
			res = TEEC_ERROR_BAD_PARAMETERS;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_MEMREF_TEMP_INPUT,
					TEEC_VALUE_OUTPUT,
					TEEC_NONE);
		op.params[0].value.a = tee_storage_type;
		op.params[0].value.b = flag;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		op.params[1].tmpref.buffer = (void *)filename;
		op.params[1].tmpref.size = len;

		res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_OPEN, &op, &origin);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (TEEC_SUCCESS != res)
			ALOGI("TEEC_InvokeCommand return with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_OPEN);
		else
			*obj = op.params[2].value.a;
	}
err_exit:
	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief close the file, shoule be called after completing the operation
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] obj: Represent the opened file
 *
 * @retval TEEC_SUCCESS:obj close success
 * @retval !=TEEC_SUCCESS:obj close fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_close(uint32_t obj)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_NONE,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = obj;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_CLOSE, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_CLOSE);

	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief read data
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] obj: Represent the opened file
 * @param[out] data: store the read data
 * @param[in] datalen: length to be read
 * @param[in] count: the lenth of data can store and the number of bytes read
 * @param[out] count: the lenth of data can store and the number of bytes read
 *
 * @retval TEEC_SUCCESS:obj read success
 * @retval !=TEEC_SUCCESS:obj read fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_read(uint32_t obj, void *data, 
			size_t datalen, size_t *count)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_MEMREF_TEMP_OUTPUT,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = obj;
	op.params[0].value.b = (uint32_t)datalen;
	op.params[1].tmpref.buffer = data;
	op.params[1].tmpref.size = *count;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_READ, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res && TEEC_ERROR_SHORT_BUFFER != res) {
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_READ);
	}
	else
		*count = op.params[1].tmpref.size;

	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief write data
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] obj: Represent the opened file
 * @param[in] data: store the data to be writen
 * @param[in] datalen: length of the data to be writen
 *
 * @retval TEEC_SUCCESS:obj write success
 * @retval !=TEEC_SUCCESS:obj write fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_write(uint32_t obj, void *data, size_t datalen)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_MEMREF_TEMP_INPUT,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = obj;
	op.params[1].tmpref.buffer = data;
	op.params[1].tmpref.size = datalen;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_WRITE, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_WRITE);

	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief sets the data position
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] obj: Represent the opened file
 * @param[in] offset: The number of bytes to move the data position.
 * @param[in] origin: The position in the data stream from which to calculate the new position, see DATA_Whence
 *
 * @retval TEEC_SUCCESS:obj seek success
 * @retval !=TEEC_SUCCESS:obj seek fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_seek(uint32_t obj, ssize_t offset, int32_t origin)
{
	TEEC_Operation op;
	uint32_t origin_err;
	TEEC_Result res;

	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_VALUE_INPUT,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = obj;
	op.params[0].value.b = (uint32_t)offset;
	op.params[1].value.a = (uint32_t)origin;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_SEEK, &op, &origin_err);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin_err, TA_SECSTOR_CMD_SEEK);

	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief delete the file and closes the object
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] obj: Represent the opened file
 *
 * @retval TEEC_SUCCESS:obj delete success
 * @retval !=TEEC_SUCCESS:obj delete fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_secstor_delete(uint32_t obj)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_NONE,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = obj;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_DELETE, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_DELETE);

	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief change the file name
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] obj: contains the opened handle upon successful completion
 * @param[in] filename: new name of the file
 * @param[in] len: length of the new file name
 *
 * @retval TEEC_SUCCESS:obj rename success
 * @retval !=TEEC_SUCCESS:obj rename fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_secstor_rename(uint32_t obj, const char *filename, uint32_t len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_MEMREF_TEMP_INPUT,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = obj;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	op.params[1].tmpref.buffer = (void *)filename;
	op.params[1].tmpref.size = len;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_RENAME, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_RENAME);

	return res;
}

/**
 * @NO{S06E03C05I}
 * @brief changes the size of a data stream. If size is less than the current size of the data stream then all bytes beyond size are removed. 
 * If size is greater than the current size of the data stream then the data stream is extended by adding zero bytes at the end of the stream
 *
 * @param[in] ctx: Represent the connection with TA
 * @param[in] obj: contains the opened handle upon successful completion
 * @param[in] len: length of the new file name
 *
 * @retval TEEC_SUCCESS:obj truncate success
 * @retval !=TEEC_SUCCESS:obj truncate fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEEC_Result hb_secstor_truncate(uint32_t obj, size_t len)
{
	TEEC_Operation op;
	uint32_t origin;
	TEEC_Result res;

	if (s_ctx.inited != 1)
		return TEEC_ERROR_ITEM_NOT_FOUND;

	memset(&op, 0, sizeof(op));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT,
					TEEC_NONE,
					TEEC_NONE,
					TEEC_NONE);
	op.params[0].value.a = obj;
	op.params[0].value.b = (uint32_t)len;

	res = TEEC_InvokeCommand(&s_ctx.sess, TA_SECSTOR_CMD_TRUNCATE, &op, &origin);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res)
		ALOGE("TEEC_InvokeCommand failed with code 0x%x origin 0x%x command 0x%x\n",
				res, origin, TA_SECSTOR_CMD_TRUNCATE);

	return res;
}
