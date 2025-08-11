/**
 * @file hb_secure_storage_ta.c
 *
 * @NO{S06E05C10}
 * @ASIL{B}
 */
#include <inttypes.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include "hb_secure_storage_ta.h"
#include <sys/queue.h>

#define BLOCKSIZE	(4u * 1024u)

struct obj_entry {
	TEE_ObjectHandle object;
	TAILQ_ENTRY(obj_entry) link;
};

TAILQ_HEAD(obj_entries, obj_entry);

static TEE_Result obj_add_session(struct obj_entries *session, TEE_ObjectHandle object)
{
	struct obj_entry *entry;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	entry = TEE_Malloc((uint32_t)sizeof(struct obj_entry), TEE_MALLOC_FILL_ZERO);
	if (entry == NULL) {
		IMSG("Opensession failed, No enough space");
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	entry->object = object;
	TAILQ_INSERT_TAIL(session, entry, link);

	return TEE_SUCCESS;
}

static TEE_Result obj_remove_session(struct obj_entries *session, TEE_ObjectHandle object)
{
	struct obj_entry *ptr, *ptr_tmp;

	TAILQ_FOREACH_SAFE(ptr, session, link, ptr_tmp) {
		if (ptr->object == object) {
			TAILQ_REMOVE(session, ptr, link);
			TEE_Free(ptr);
			break;
		}
	}

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C10I}
 * @brief Create and open secure storage object
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *				 params[0] (input) (value) a: storage_type, b: flag
 * 				 params[1] (input) (memref) filename
 * 				 params[2] (input) (memref) initial data
 * @param[out] params: output params
 * 				 params[3] (output) (value) a: object, b: unused
 *
 * @retval TEE_SUCCESS:Create and open success
 * @retval !=TEE_SUCCESS:Create fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_create(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_VALUE_OUTPUT);
	TEE_ObjectHandle object;
	TEE_Result res;
	char *filename;
	uint32_t filename_sz;
	char *data;
	uint32_t data_sz;
	uint32_t storage_type;
	uint32_t flag;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	filename_sz = params[1].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	filename = TEE_Malloc(filename_sz, TEE_MALLOC_FILL_ZERO);
	if (filename == NULL) {
		EMSG("malloc failed");
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	TEE_MemMove(filename, params[1].memref.buffer, filename_sz);

	data_sz = params[2].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	data = TEE_Malloc(data_sz, TEE_MALLOC_FILL_ZERO);
	if (data == NULL) {
		EMSG("malloc failed");
		TEE_Free(filename);
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	TEE_MemMove(data, params[2].memref.buffer, data_sz);

	storage_type = params[0].value.a;
	flag = params[0].value.b;

	if (TEE_STORAGE_PRIVATE_REE != storage_type && TEE_STORAGE_PRIVATE_RPMB != storage_type) {
		TEE_Free(data);
		TEE_Free(filename);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = TEE_CreatePersistentObject(storage_type, 
					filename, filename_sz,
					flag,
					NULL,
					data, data_sz,
					&object);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("TEE_CreatePersistentObject failed 0x%08x", res);
		TEE_Free(data);
		TEE_Free(filename);
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	res = obj_add_session(session, object);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("obj_add_session failed 0x%08x", res);
		TEE_CloseObject(object);
		TEE_Free(data);
		TEE_Free(filename);
		return res;
	}

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	params[3].value.a = (uint32_t)(uint64_t)object;

	TEE_Free(filename);
	TEE_Free(data);
	return res;
}

/**
 * @NO{S06E05C10I}
 * @brief Open secure storage object
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *				 params[0] (input) (value) a: storage_type, b: flag
 * 				 params[1] (input) (memref) filename
 * @param[out] params: output params
 * 				 params[2] (output) (value) a: object, b: unused
 *
 * @retval TEE_SUCCESS:Open success
 * @retval !=TEE_SUCCESS:Open fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_open(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_VALUE_OUTPUT,
				TEE_PARAM_TYPE_NONE);
	uint32_t storage_type;
	uint32_t flag;
	char *filename;
	uint32_t filename_sz;
	TEE_ObjectHandle object;
	TEE_Result res;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	storage_type = params[0].value.a;
	flag = params[0].value.b;
	filename_sz = params[1].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	filename = TEE_Malloc(filename_sz, TEE_MALLOC_FILL_ZERO);
	if (filename == NULL) {
		EMSG("malloc failed");
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	TEE_MemMove(filename, params[1].memref.buffer, filename_sz);

	if (TEE_STORAGE_PRIVATE_REE != storage_type && TEE_STORAGE_PRIVATE_RPMB != storage_type) {
		TEE_Free(filename);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = TEE_OpenPersistentObject(storage_type,
					filename, filename_sz,
					flag, &object);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		IMSG("Not open persistent object, res=0x%08x", res);
		TEE_Free(filename);
		return res;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	res = obj_add_session(session, object);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("obj_add_session failed 0x%08x", res);
		TEE_CloseObject(object);
		TEE_Free(filename);
		return res;
	}

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	params[2].value.a = (uint32_t)(uint64_t)object;

	TEE_Free(filename);
	return res;
}

/**
 * @NO{S06E05C10I}
 * @brief Close opened secure storage object
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 * 				 params[0] (input) (value) a: object, b: unused
 *
 * @retval TEE_SUCCESS:Close success
 * @retval !=TEE_SUCCESS:Close fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_close(void *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	TEE_ObjectHandle object;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	object = (TEE_ObjectHandle)(uint64_t)params[0].value.a;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	obj_remove_session(session, object);
	TEE_CloseObject(object);

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C10I}
 * @brief Read data in secure storage object
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *				 params[0] (input) (value) a: object, b: read count
 * @param[out] params: output params
 * 				 params[1] (output) (memref) buffer
 *
 * @retval TEE_SUCCESS:Read success
 * @retval TEE_ERROR_SHORT_BUFFER: Input buffer is too short, need lenth is in params[1].memref.size
 * @retval !=TEE_SUCCESS:Read fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_read(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_OUTPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	TEE_ObjectHandle object;
	TEE_ObjectInfo object_info;
	uint32_t read_count;
	char *data;
	size_t data_sz;
	TEE_Result res;
	uint32_t read_bytes = 0;
	uint32_t tmp_read_count;
	uint32_t tmp_read_bytes = 0;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	object = (TEE_ObjectHandle)(uint64_t)params[0].value.a;
	read_count = params[0].value.b;
	res = TEE_GetObjectInfo1(object, &object_info);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("Failed to create persistent object, res=0x%08x", res);
		return res;
	}

	data_sz = params[1].memref.size;
	if (0u == read_count || read_count > object_info.dataSize)
		read_count = object_info.dataSize;
	if (data_sz < read_count) {
		params[1].memref.size = read_count;
		return TEE_ERROR_SHORT_BUFFER;
	}
	for (tmp_read_bytes = 0; tmp_read_bytes < read_count; tmp_read_bytes += BLOCKSIZE) {
		tmp_read_count = (BLOCKSIZE < (read_count - tmp_read_bytes)) ?
				BLOCKSIZE : (read_count - tmp_read_bytes);
		read_bytes = 0;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		data = TEE_Malloc(tmp_read_count, TEE_MALLOC_FILL_ZERO);
		if (data == NULL) {
			EMSG("malloc failed");
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		res = TEE_ReadObjectData(object, data, tmp_read_count, &read_bytes);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS || tmp_read_count != read_bytes){
			EMSG("TEE_ReadObjectData failed 0x%08x, read %" PRIu32 " over %u",
					res, read_bytes, tmp_read_count);
			TEE_Free(data);
			return TEE_ERROR_GENERIC;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		TEE_MemMove((char *)params[1].memref.buffer + tmp_read_bytes, data, tmp_read_count);
		TEE_Free(data);
	}
	params[1].memref.size = read_count;

	return res;
}

/**
 * @NO{S06E05C10I}
 * @brief Write data in secure storage object
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *				 params[0] (input) (value) a: object, b: unused
 * 				 params[1] (input) (memref) buffer
 *
 * @retval TEE_SUCCESS:Write success
 * @retval !=TEE_SUCCESS:Write fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_write(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	TEE_ObjectHandle object;
	char *data;
	size_t data_sz;
	TEE_Result res;
	uint32_t count;
	uint32_t tmp_size;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	object = (TEE_ObjectHandle)(uint64_t)params[0].value.a;
	data_sz = params[1].memref.size;

	for (count = 0; count * BLOCKSIZE < (uint32_t)data_sz; ++count) {
		tmp_size = (BLOCKSIZE < ((uint32_t)data_sz - count * BLOCKSIZE)) ?
				BLOCKSIZE : ((uint32_t)data_sz - count * BLOCKSIZE);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		data = (char *)TEE_Malloc(tmp_size, TEE_MALLOC_FILL_ZERO);
		if (data == NULL) {
			EMSG("malloc failed");
			return TEE_ERROR_OUT_OF_MEMORY;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		TEE_MemMove(data, (char *)params[1].memref.buffer + count * BLOCKSIZE, tmp_size);
		res = TEE_WriteObjectData(object, data, tmp_size);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (res != TEE_SUCCESS) {
			EMSG("TEE_WriteObjectData failed 0x%08x", res);
			return res;
		}

		TEE_Free(data);
	}

	return res;
}

/**
 * @NO{S06E05C10I}
 * @brief Seek place in secure storage object
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (input) (value) a: object, b: offset
 * 			  params[1] (input) (value) a: whence, b: unused
 *
 * @retval TEE_SUCCESS:Seek success
 * @retval !=TEE_SUCCESS:Seek fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_seek(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	TEE_ObjectHandle object;
	int32_t offset;
	TEE_Whence whence;
	TEE_Result res;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	object = (TEE_ObjectHandle)(uint64_t)params[0].value.a;
	offset = (int32_t)params[0].value.b;
	switch (params[1].value.a) {
	case 0:
		whence = TEE_DATA_SEEK_SET;
		break;
	case 1:
		whence = TEE_DATA_SEEK_CUR;
		break;
	case 2:
		whence = TEE_DATA_SEEK_END;
		break;
	default:
		return TEE_ERROR_BAD_PARAMETERS;
	}

	res = TEE_SeekObjectData(object, offset, whence);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res)
		EMSG("TEE_SeekObjectData failed 0x%08x", res);

	return res;
}

/**
 * @NO{S06E05C10I}
 * @brief Delete object in secure storage
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (in) (value) a: object, b: unused
 *
 * @retval TEE_SUCCESS:Delete success
 * @retval !=TEE_SUCCESS:Delete fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_delete(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
		TEE_ObjectHandle object;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	object = (TEE_ObjectHandle)(uint64_t)params[0].value.a;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	obj_remove_session(session, object);
	TEE_CloseAndDeletePersistentObject1(object);

	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C10I}
 * @brief Rename data in secure storage
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (in) (value) a: object, b: unused
 * 			  params[1] (in) (memref) new filename
 *
 * @retval TEE_SUCCESS:Rename success
 * @retval !=TEE_SUCCESS:Rename fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_rename(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_MEMREF_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	TEE_ObjectHandle object;
	char *filename;
	size_t filename_sz;
	TEE_Result res;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	object = (TEE_ObjectHandle)(uint64_t)params[0].value.a;
	filename_sz = params[1].memref.size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	filename = (char *)TEE_Malloc((uint32_t)filename_sz, TEE_MALLOC_FILL_ZERO);
	if (filename == NULL) {
		EMSG("malloc failed");
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	TEE_MemMove(filename, params[1].memref.buffer, (uint32_t)filename_sz);

	res = TEE_RenamePersistentObject(object, filename, (uint32_t)filename_sz);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res) {
		EMSG("TEE_RenamePersistentObject failed 0x%08x", res);
	}

	TEE_Free(filename);
	return res;
}

/**
 * @NO{S06E05C10I}
 * @brief Truncate data in secure storage
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *			  params[0] (value) a: object, b: len
 *
 * @retval TEE_SUCCESS: Truncate success
 * @retval !=TEE_SUCCESS: Truncate fail
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result TA_secure_storage_truncate(void __unused *session, uint32_t param_types, TEE_Param params[4])
{
	const uint32_t exp_param_types =
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE,
				TEE_PARAM_TYPE_NONE);
	TEE_ObjectHandle object;
	uint32_t len;
	TEE_Result res;

	if (exp_param_types != param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	object = (TEE_ObjectHandle)(uint64_t)params[0].value.a;
	len = params[0].value.b;

	res = TEE_TruncateObjectData(object, len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEE_SUCCESS != res)
		EMSG("TEE_TruncateObjectData failed 0x%08x", res);

	return res;
}

/**
 * @NO{S06E05C10I}
 * @brief TA create entry point
 *
 * @retval TEE_SUCCESS: create success
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
TEE_Result TA_CreateEntryPoint(void)
{
	/* Nothing to do */
	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C10I}
 * @brief TA destroy entry point
 *
 * @retval none
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
void TA_DestroyEntryPoint(void)
{
	/* Nothing to do */
}

/**
 * @NO{S06E05C10I}
 * @brief TA open session entry point
 *
 * @param[in] session: using session
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *
 * @retval TEE_SUCCESS:open session success
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
				    TEE_Param __unused params[4],
				    void **session)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	*session = TEE_Malloc((uint32_t)sizeof(struct obj_entries), TEE_MALLOC_FILL_ZERO);
	if (*session == NULL) {
		IMSG("Opensession failed, No enough space");
		return TEE_ERROR_OUT_OF_MEMORY;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	TAILQ_INIT((struct obj_entries *)*session);
	return TEE_SUCCESS;
}

/**
 * @NO{S06E05C10I}
 * @brief TA close session entry point
 *
 * @param[in] session: using session
 *
 * @retval TEE_SUCCESS:open session success
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
void TA_CloseSessionEntryPoint(void *session)
{
	struct obj_entry *ptr, *ptr_tmp;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	TAILQ_FOREACH_SAFE(ptr, (struct obj_entries *)session, link, ptr_tmp) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		TAILQ_REMOVE((struct obj_entries *)session, ptr, link);
		TEE_CloseObject(ptr->object);
		TEE_Free(ptr);
	}
	TEE_Free(session);
}

/**
 * @NO{S06E05C10I}
 * @brief TA open session entry point
 *
 * @param[in] session: using session
 * @param[in] command: command id to deal
 * @param[in] param_types: using param struct
 * @param[in] params: input params
 *
 * @retval TEE_SUCCESS:open session success
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
TEE_Result TA_InvokeCommandEntryPoint(void *session,
				      uint32_t command,
				      uint32_t param_types,
				      TEE_Param params[4])
{
	switch (command) {
	case TA_SECSTOR_CMD_CREATE:
		return TA_secure_storage_create(session, param_types, params);
	case TA_SECSTOR_CMD_OPEN:
		return TA_secure_storage_open(session, param_types, params);
	case TA_SECSTOR_CMD_CLOSE:
		return TA_secure_storage_close(session, param_types, params);
	case TA_SECSTOR_CMD_READ:
		return TA_secure_storage_read(session, param_types, params);
	case TA_SECSTOR_CMD_WRITE:
		return TA_secure_storage_write(session, param_types, params);
	case TA_SECSTOR_CMD_SEEK:
		return TA_secure_storage_seek(session, param_types, params);
	case TA_SECSTOR_CMD_DELETE:
		return TA_secure_storage_delete(session, param_types, params);
	case TA_SECSTOR_CMD_RENAME:
		return TA_secure_storage_rename(session, param_types, params);
	case TA_SECSTOR_CMD_TRUNCATE:
		return TA_secure_storage_truncate(session, param_types, params);
	default:
		EMSG("Command ID 0x%x is not supported", command);
		return TEE_ERROR_NOT_SUPPORTED;
	}
}
