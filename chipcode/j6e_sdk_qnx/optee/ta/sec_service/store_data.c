/************************************************************************
 * FILE         : store_data.c
 * SW-COMPONENT : sec_service
 * DESCRIPTION  : interface for data storage
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#include "store_data.h"
#include "certificate.h"
#include "error_info.h"
#include <string.h>
#include "mbedtls/rsa.h"
#include "mbedtls/pem.h"
#include "mbedtls/pk.h"
#include "hb_secure_save_ta.h"
#include "hobot_customer_key.h"
#include "akcipher_ta.h"
#include "hb_lifecycle_pta.h"
#include "crypto_ta_api.h"

TEE_Result CheckSecFileExists(uint32_t storage_type, const char *label) {
    TEE_Result res;
    TEE_ObjectHandle object;
    uint32_t storage = TEE_STORAGE_PRIVATE_RPMB;

    if (storage_type == USE_REE_STORAGE) {
        storage = TEE_STORAGE_PRIVATE_REE;
    }
    /* sanity check */
    if (NULL == label) {
        EMSG("Invalid Params (Label is NULL)");
        res = TEE_ERROR_BAD_PARAMETERS;
    } else {
        /* check If object already exists */
        res = TEE_OpenPersistentObject(storage, (void *)label,  // NOLINT
                                       strlen(label), TEE_DATA_FLAG_ACCESS_READ,
                                       &object);
        if (TEE_SUCCESS != res) {
            // EMSG("TEE_OpenPersistentObject failed for '%s' [0x%08X]", label,
            //  res);
        } else {
            // IMSG("File '%s' Read Successfully", label);
            TEE_CloseObject(object);
            object = NULL;
        }
    }

    return res;
}

TEE_Result GetSecFileSize(uint32_t storage_type, const char *lable,
                          uint32_t *file_size) {
    TEE_Result res;
    TEE_ObjectHandle object;
    uint32_t storage = TEE_STORAGE_PRIVATE_RPMB;

    if (storage_type == USE_REE_STORAGE) {
        storage = TEE_STORAGE_PRIVATE_REE;
    }
    /* sanity check */
    if (NULL == lable) {
        EMSG("Invalid Params (Label is NULL)");
        res = TEE_ERROR_BAD_PARAMETERS;
    } else {
        /* check If object already exists */
        TEE_ObjectInfo object_info;
        res = TEE_OpenPersistentObject(storage, (void *)lable,  // NOLINT
                                       strlen(lable), TEE_DATA_FLAG_ACCESS_READ,
                                       &object);
        if (TEE_SUCCESS != res) {
            EMSG("Error Opening '%s' [0x08%X] ", lable, res);
        } else {
            /* Check the file size */
            res = TEE_GetObjectInfo1(object, &object_info);
            if (TEE_SUCCESS != res) {
                EMSG("Error Get File Object '%s' [0x08%X] ", lable, res);
            } else {
                *file_size = object_info.dataSize;
                IMSG("Read Info for '%s', Size = %u", lable, *file_size);
            }
            TEE_CloseObject(object);
            object = NULL;
        }
    }

    return res;
}

#if 0
TEE_Result EraseSFSFile(const char *label) {
    TEE_Result res;
    TEE_ObjectHandle object;
    /* sanity check */
    if (NULL == label) {
        EMSG("invalid params (label is NULL)");
        res = TEE_ERROR_BAD_PARAMETERS;
    } else {
        res = TEE_OpenPersistentObject(
            TEE_STORAGE_PRIVATE, (void *)label, strlen(label),
            TEE_DATA_FLAG_ACCESS_WRITE_META, &object);
        if (TEE_SUCCESS != res) {
            EMSG("Error opening '%s' [0x%08X]", label, res);
            res = TEE_ERROR_ITEM_NOT_FOUND;
        } else {
            /* Close and delete object */
            res = TEE_CloseAndDeletePersistentObject1(object);
            object = NULL;
            IMSG("Deleted '%s'", label);
        }
    }

    return res;
}
#endif

TEE_Result ReadSecDataInternal(uint32_t storage_type, const char *label,
                               void *data, uint32_t *data_len) {
    TEE_Result res = TEE_ERROR_GENERIC;
    TEE_ObjectHandle object;
    TEE_ObjectInfo object_info;
    uint32_t bytes_read = 0;
    uint32_t storage = TEE_STORAGE_PRIVATE_RPMB;

    if (storage_type == USE_REE_STORAGE) {
        storage = TEE_STORAGE_PRIVATE_REE;
    }
    /* sanity check */
    if ((NULL == label) || (NULL == data)) {
        EMSG("Invalid Params (Label = %p, data = %p)", label, data);
        res = TEE_ERROR_BAD_PARAMETERS;
    } else {
        IMSG("Label = %s, Storage_type=[0x%08X]", label, storage);
        res = TEE_OpenPersistentObject(
            storage, (void *)label, strlen(label),  // NOLINT
            TEE_DATA_FLAG_ACCESS_READ | TEE_DATA_FLAG_SHARE_READ, &object);
        if (res != TEE_SUCCESS) {
            EMSG("Error Opening '%s' [0x%08X]", label, res);
        } else {
            res = TEE_GetObjectInfo1(object, &object_info);
            if (TEE_SUCCESS != res) {
                EMSG("TEE_GetObjectInfo1 Failed [0x%08X]", res);
            } else {
                if (object_info.dataSize > SEC_SERVICE_MAX_BUFFER_SIZE) {
                    EMSG("Provided Buffer Too Short (File Size = %d)",
                         object_info.dataSize);
                    *data_len = object_info.dataSize;
                    res = TEE_ERROR_SHORT_BUFFER;
                } else {
                    /* Read from the object */
                    res = TEE_ReadObjectData(object, data, object_info.dataSize,
                                             &bytes_read);
                    if (TEE_SUCCESS != res) {
                        EMSG("TEE_ReadObjectData Failed for '%s' [0x%08X]",
                             label, res);
                    } else {
                        if (bytes_read != object_info.dataSize) {
                            EMSG("Error Reading '%s' (Bytes Read = %u, "
                                 "File Size = %d)",
                                 label, bytes_read, object_info.dataSize);
                            res = TEE_ERROR_GENERIC;
                        } else {
                            *data_len = bytes_read;
                            IMSG("File '%s'(Size = %u) Read Successfully",
                                 label, *data_len);
                        }
                    }
                }
            }
            /* close the object */
            TEE_CloseObject(object);
        }
    }

    return res;
}

TEE_Result ReadSecDataInternalWithoutLog(uint32_t storage_type,
                                         const char *label, void *data,
                                         uint32_t *data_len) {
    TEE_Result res = TEE_ERROR_GENERIC;
    TEE_ObjectHandle object;
    TEE_ObjectInfo object_info;
    uint32_t bytes_read = 0;
    uint32_t storage = TEE_STORAGE_PRIVATE_RPMB;

    if (storage_type == USE_REE_STORAGE) {
        storage = TEE_STORAGE_PRIVATE_REE;
    }
    /* sanity check */
    if ((NULL == label) || (NULL == data)) {
        res = TEE_ERROR_BAD_PARAMETERS;
    } else {
        res = TEE_OpenPersistentObject(
            storage, (void *)label, strlen(label),  // NOLINT
            TEE_DATA_FLAG_ACCESS_READ | TEE_DATA_FLAG_SHARE_READ, &object);
        if (res == TEE_SUCCESS) {
            res = TEE_GetObjectInfo1(object, &object_info);
            if (TEE_SUCCESS == res) {
                if (object_info.dataSize > SEC_SERVICE_MAX_BUFFER_SIZE) {
                    *data_len = object_info.dataSize;
                    res = TEE_ERROR_SHORT_BUFFER;
                } else {
                    /* Read from the object */
                    res = TEE_ReadObjectData(object, data, object_info.dataSize,
                                             &bytes_read);
                    if (TEE_SUCCESS == res) {
                        if (bytes_read != object_info.dataSize) {
                            res = TEE_ERROR_GENERIC;
                        } else {
                            *data_len = bytes_read;
                        }
                    }
                }
            }
            /* close the object */
            TEE_CloseObject(object);
        }
    }

    return res;
}

TEE_Result WriteSecDataInternal(uint32_t storage_type, const char *label,
                                const void *raw_data, const uint32_t data_sz) {
    TEE_Result res = TEE_ERROR_GENERIC;
    TEE_ObjectHandle object = NULL;
    uint32_t storage = TEE_STORAGE_PRIVATE_RPMB;
    uint8_t *data = NULL;

    if (storage_type == USE_REE_STORAGE) {
        storage = TEE_STORAGE_PRIVATE_REE;
    }
    /* sanity check */
    if ((NULL == label) || (NULL == raw_data) || (0U == data_sz) ||
        (data_sz > SEC_SERVICE_MAX_BUFFER_SIZE)) {
        EMSG("Invalid Params (Label = %s, Data_len = %d)", label, data_sz);
        res = TEE_ERROR_BAD_PARAMETERS;
    } else {
        data = (uint8_t *)TEE_Malloc(data_sz, TEE_MALLOC_FILL_ZERO);
        if (data == NULL) {
            EMSG("TEE_Malloc failed");
            return TEE_ERROR_OUT_OF_MEMORY;
        }
        TEE_MemMove(data, raw_data, data_sz);

        IMSG("Label = %s, Storage Type=[0x%08X], Data Size = %d", label,
             storage, data_sz);
        res = TEE_CreatePersistentObject(
            storage, (void *)label, strlen(label),  // NOLINT
            TEE_DATA_FLAG_ACCESS_READ | TEE_DATA_FLAG_ACCESS_WRITE |
                TEE_DATA_FLAG_OVERWRITE,
            TEE_HANDLE_NULL, NULL, 0, &object);
        if (TEE_SUCCESS != res) {
            EMSG("Error Creating '%s' [0x%08X]", label, res);
        } else {
            res = TEE_WriteObjectData(object, (uint8_t *)data,
                                      data_sz);  // NOLINT
            if (TEE_SUCCESS != res) {
                EMSG("TEE_WriteObjectData Failed for '%s' [0x%08X]", label,
                     res);
                TEE_CloseAndDeletePersistentObject1(object);
            } else {
                TEE_CloseObject(object);
                IMSG("Wrote File '%s' (Size = %u)", label, data_sz);
            }
        }
        TEE_Free(data);
    }

    return res;
}

TEE_Result GetSecData(uint32_t storage_type, uint32_t key_id, void *data,
                      uint32_t *data_len) {
    char label[24] = {'\0'};
    TEE_Result res = TEE_ERROR_GENERIC;
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;
    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);

    if (key_id == DEV_ROOT_CA_ID) {
        TEE_MemMove(data, DEV_ROOT_CA, strlen(DEV_ROOT_CA) + 1);
        *data_len = strlen(DEV_ROOT_CA) + 1;
        return TEE_SUCCESS;
    } else if (key_id == PROD_ROOT_CA_ID) {
        TEE_MemMove(data, PROD_ROOT_CA, strlen(PROD_ROOT_CA) + 1);
        *data_len = strlen(PROD_ROOT_CA) + 1;
        return TEE_SUCCESS;
    }

    res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
    if (res != TEE_SUCCESS) {
        EMSG("Error reading data (%s) [0x%08X]", label, res);
        return res;
    } else {
        TEE_MemMove(data, temp_data, temp_len);
        *data_len = temp_len;
        return TEE_SUCCESS;
    }
}

TEE_Result GetSecDataWithoutLog(uint32_t storage_type, uint32_t key_id,
                                void *data, uint32_t *data_len) {
    char label[24] = {'\0'};
    TEE_Result res = TEE_ERROR_GENERIC;
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;
    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);

    if (key_id == DEV_ROOT_CA_ID) {
        TEE_MemMove(data, DEV_ROOT_CA, strlen(DEV_ROOT_CA) + 1);
        *data_len = strlen(DEV_ROOT_CA) + 1;
        return TEE_SUCCESS;
    } else if (key_id == PROD_ROOT_CA_ID) {
        TEE_MemMove(data, PROD_ROOT_CA, strlen(PROD_ROOT_CA) + 1);
        *data_len = strlen(PROD_ROOT_CA) + 1;
        return TEE_SUCCESS;
    }

    res = ReadSecDataInternalWithoutLog(storage_type, label, temp_data,
                                        &temp_len);
    if (res != TEE_SUCCESS) {
        return res;
    } else {
        TEE_MemMove(data, temp_data, temp_len);
        *data_len = temp_len;
        return TEE_SUCCESS;
    }
}

TEE_Result GetPubkeyCheckSum(uint32_t storage_type, uint32_t key_id, void *data,
                             uint32_t *data_len) {
    char label[24] = {'\0'};
    TEE_Result res = TEE_ERROR_GENERIC;
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;
    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);
    if (key_id != PUBLIC_KEY_ID) {
        EMSG("Error Key id mismatch [0x%08X]", key_id);
        return TEE_ERROR_BAD_PARAMETERS;
    }

    res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
    if (res != TEE_SUCCESS) {
        EMSG("Error reading data (%s) [0x%08X]", label, res);
        return res;
    }
    if (temp_len == PUBLIC_KEY_LEN) {
        TEE_MemMove(data, temp_data + PUBLIC_KEY_LEN - PUBLIC_KEY_CHECKSUM_LEN,
                    PUBLIC_KEY_CHECKSUM_LEN);
        *data_len = PUBLIC_KEY_CHECKSUM_LEN;
        return TEE_SUCCESS;
    }
    return TEE_ERR_INVALLID_PUBLIC_KEY;
}

TEE_Result StoreSecData(uint32_t *inout_value, uint32_t key_id,
                        uint32_t rewrite_flag, const void *data,
                        const uint32_t data_sz) {
    char label[24] = {'\0'};
    uint32_t storage_type = *inout_value;
    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);

    if (rewrite_flag != REWRITE_ENABLE) {
        if (CheckSecFileExists(storage_type, label) == TEE_SUCCESS) {
            *inout_value = ERR_SEC_DATA_REWRITE;
            return TEE_SUCCESS;
        } else {
            *inout_value = TEE_SUCCESS;
        }
    }
    return WriteSecDataInternal(storage_type, label, data, data_sz);
}

TEE_Result GetSecDataStatus(uint32_t *inout_value, uint32_t key_id) {
    char label[24] = {'\0'};
    uint32_t storage_type = *inout_value;
    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);

    if (CheckSecFileExists(storage_type, label) == TEE_SUCCESS) {
        *inout_value = SEC_DATA_EXISTS;
    } else {
        *inout_value = SEC_DATA_NOT_EXISTS;
    }
    return TEE_SUCCESS;
}

TEE_Result ImportRSAKey(const uint8_t *modulus, size_t modulus_len,
                        const uint8_t *exponent, size_t exponent_len,
                        TEE_ObjectHandle *pubkey) {
    TEE_Result res = TEE_SUCCESS;
    TEE_ObjectHandle key_handle = NULL;
    TEE_Attribute attributes[2];

    res = TEE_AllocateTransientObject(TEE_TYPE_RSA_PUBLIC_KEY, modulus_len * 8,
                                      &key_handle);
    if (res != TEE_SUCCESS)
        return res;

    TEE_InitRefAttribute(&attributes[0], TEE_ATTR_RSA_MODULUS, modulus,
                         modulus_len);
    TEE_InitRefAttribute(&attributes[1], TEE_ATTR_RSA_PUBLIC_EXPONENT, exponent,
                         exponent_len);

    res = TEE_PopulateTransientObject(key_handle, attributes, 2);
    if (res != TEE_SUCCESS) {
        TEE_FreeTransientObject(key_handle);
        return res;
    }

    *pubkey = key_handle;
    return TEE_SUCCESS;
}

int ConvertPubKeyToPEM(uint8_t *modulus_bin, size_t modulus_len,
                       uint8_t *exponent_bin, size_t exponent_len,
                       uint8_t *pem_buf, size_t pem_buf_size) {
    mbedtls_rsa_context rsa;
    int ret = -1;
    mbedtls_pk_context pk;
    mbedtls_rsa_init(&rsa, MBEDTLS_RSA_PKCS_V15, 0);

    mbedtls_mpi_read_binary(&rsa.N, modulus_bin, modulus_len);
    mbedtls_mpi_read_binary(&rsa.E, exponent_bin, exponent_len);
    rsa.len = mbedtls_mpi_size(&rsa.N);

    mbedtls_pk_init(&pk);
    mbedtls_pk_setup(&pk, mbedtls_pk_info_from_type(MBEDTLS_PK_RSA));
    mbedtls_rsa_copy(mbedtls_pk_rsa(pk), &rsa);

    ret = mbedtls_pk_write_pubkey_pem(&pk, pem_buf, pem_buf_size);
    if (ret == 0) {
        EMSG("PEM Public Key Length: (%lu)", strlen((char *)pem_buf));
    } else {
        EMSG("Error: Convert VBF Public key, res:%d", ret);
    }

    mbedtls_pk_free(&pk);
    mbedtls_rsa_free(&rsa);
    return ret;
}

TEE_Result LoadKeyToKMS(char *pubkey_pem_buffer, uint32_t pubkey_pem_len,
                        int32_t *keyid) {
    hb_key_meta_data *key_meta_data = NULL;
    TEE_Result res = TEE_SUCCESS;
    const TEE_UUID secsav_uuid = TA_SECSAV_UUID;
    uint32_t ret_orig = 0;
    TEE_Param params[4];
    TEE_TASessionHandle session;
    char description[16] = "ZK_PUB_KEY";
    uint32_t param_types;

    key_meta_data = TEE_Malloc((uint32_t)sizeof(hb_key_meta_data) +
                                   pubkey_pem_len,
                               TEE_MALLOC_FILL_ZERO);
    if (key_meta_data == NULL) {
        EMSG("TEE_Malloc Failed");
        return TEE_ERROR_OUT_OF_MEMORY;
    }

    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;
    key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
    key_meta_data->keysize = 2048;
    key_meta_data->keydata_len = pubkey_pem_len;
    key_meta_data->digest_len = 0;
    memcpy(key_meta_data->payload, pubkey_pem_buffer, pubkey_pem_len);

    res = TEE_OpenTASession(&secsav_uuid, TEE_TIMEOUT_INFINITE, 0, params,
                            &session, &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        TEE_Free(key_meta_data);
        return res;
    }

    param_types = TEE_PARAM_TYPES(
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_MEMREF_INPUT,
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_OUTPUT);
    params[0].memref.buffer = key_meta_data;
    params[0].memref.size = sizeof(hb_key_meta_data);
    params[1].memref.buffer = key_meta_data->payload;
    params[1].memref.size = key_meta_data->keydata_len +
                            key_meta_data->digest_len;
    params[2].memref.buffer = (void *)description;
    params[2].memref.size = strlen(description) + 1;

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              HOBOT_SECSAVE_CMD_IMPORT_RAW, param_types, params,
                              NULL);
    if (TEE_SUCCESS != res) {
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW failed! ret 0x%x", res);
    } else {
        *keyid = (int32_t)params[3].value.a;
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW Success, key id is (%d)", *keyid);
    }

    TEE_CloseTASession(session);
    TEE_Free(key_meta_data);
    return res;
}

TEE_Result LoadECPrivKeyToKMS(char *prikey_pem_buffer, uint32_t prikey_pem_len,
                              int32_t *keyid) {
    hb_key_meta_data *key_meta_data = NULL;
    TEE_Result res = TEE_SUCCESS;
    const TEE_UUID secsav_uuid = TA_SECSAV_UUID;
    uint32_t ret_orig = 0;
    TEE_Param params[4];
    TEE_TASessionHandle session;
    char description[16] = TLS_KEY_NAME;
    uint32_t param_types;

    key_meta_data = TEE_Malloc((uint32_t)sizeof(hb_key_meta_data) +
                                   prikey_pem_len,
                               TEE_MALLOC_FILL_ZERO);
    if (key_meta_data == NULL) {
        EMSG("TEE_Malloc Failed");
        return TEE_ERROR_OUT_OF_MEMORY;
    }

    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;
    key_meta_data->key_type = TEE_TYPE_ECDSA_KEYPAIR;
    key_meta_data->keysize = 256;
    key_meta_data->keydata_len = prikey_pem_len;
    key_meta_data->digest_len = 0;
    memcpy(key_meta_data->payload, prikey_pem_buffer, prikey_pem_len);

    res = TEE_OpenTASession(&secsav_uuid, TEE_TIMEOUT_INFINITE, 0, params,
                            &session, &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        TEE_Free(key_meta_data);
        return res;
    }

    param_types = TEE_PARAM_TYPES(
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_MEMREF_INPUT,
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_OUTPUT);
    params[0].memref.buffer = key_meta_data;
    params[0].memref.size = sizeof(hb_key_meta_data);
    params[1].memref.buffer = key_meta_data->payload;
    params[1].memref.size = key_meta_data->keydata_len +
                            key_meta_data->digest_len;
    params[2].memref.buffer = (void *)description;
    params[2].memref.size = strlen(description) + 1;

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              HOBOT_SECSAVE_CMD_IMPORT_RAW, param_types, params,
                              NULL);
    if (TEE_SUCCESS != res) {
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW failed! ret 0x%x", res);
    } else {
        *keyid = (int32_t)params[3].value.a;
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW Success, key id is (%d)", *keyid);
    }

    TEE_CloseTASession(session);
    TEE_Free(key_meta_data);
    return res;
}

TEE_Result LoadRSAPrivKeyToKMS(char *prikey_pem_buffer, uint32_t prikey_pem_len,
                               int32_t *keyid) {
    hb_key_meta_data *key_meta_data = NULL;
    TEE_Result res = TEE_SUCCESS;
    const TEE_UUID secsav_uuid = TA_SECSAV_UUID;
    uint32_t ret_orig = 0;
    TEE_Param params[4];
    TEE_TASessionHandle session;
    char description[16] = TLS_KEY_NAME;
    uint32_t param_types;

    key_meta_data = TEE_Malloc((uint32_t)sizeof(hb_key_meta_data) +
                                   prikey_pem_len,
                               TEE_MALLOC_FILL_ZERO);
    if (key_meta_data == NULL) {
        EMSG("TEE_Malloc Failed");
        return TEE_ERROR_OUT_OF_MEMORY;
    }

    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;
    key_meta_data->key_type = TEE_TYPE_RSA_KEYPAIR;
    key_meta_data->keysize = 2048;
    key_meta_data->keydata_len = prikey_pem_len;
    key_meta_data->digest_len = 0;
    memcpy(key_meta_data->payload, prikey_pem_buffer, prikey_pem_len);

    res = TEE_OpenTASession(&secsav_uuid, TEE_TIMEOUT_INFINITE, 0, params,
                            &session, &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        TEE_Free(key_meta_data);
        return res;
    }

    param_types = TEE_PARAM_TYPES(
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_MEMREF_INPUT,
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_OUTPUT);
    params[0].memref.buffer = key_meta_data;
    params[0].memref.size = sizeof(hb_key_meta_data);
    params[1].memref.buffer = key_meta_data->payload;
    params[1].memref.size = key_meta_data->keydata_len +
                            key_meta_data->digest_len;
    params[2].memref.buffer = (void *)description;
    params[2].memref.size = strlen(description) + 1;

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              HOBOT_SECSAVE_CMD_IMPORT_RAW, param_types, params,
                              NULL);
    if (TEE_SUCCESS != res) {
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW failed! ret 0x%x", res);
    } else {
        *keyid = (int32_t)params[3].value.a;
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW Success, key id is (%d)", *keyid);
    }

    TEE_CloseTASession(session);
    TEE_Free(key_meta_data);
    return res;
}

TEE_Result SearchKeyFromKMS(const char *description, int64_t *keyid) {
    TEE_Result res = TEE_SUCCESS;
    const TEE_UUID secsav_uuid = TA_SECSAV_UUID;
    uint32_t ret_orig = 0;
    TEE_Param params[4];
    TEE_TASessionHandle session;

    uint32_t param_types;
    uint32_t part_id = HSM_CORE_TYPE_MAIN_A78;
    hb_key_desc key_info = {0};

    TEE_MemMove(key_info.srv.search_req.key_name, description,
                strlen(description) + 1);
    key_info.srv.search_req.key_id_target = 0;

    res = TEE_OpenTASession(&secsav_uuid, TEE_TIMEOUT_INFINITE, 0, params,
                            &session, &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        return res;
    }

    param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
                                  TEE_PARAM_TYPE_MEMREF_INPUT,
                                  TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
    params[0].value.a = part_id;
    params[1].memref.buffer = &key_info;
    params[1].memref.size = sizeof(key_info);

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              HOBOT_KM_CMD_SEARCH_KEY, param_types, params,
                              NULL);
    if (TEE_SUCCESS != res) {
        EMSG("HOBOT_KM_CMD_SEARCH_KEY failed! ret 0x%x", res);
    } else {
        *keyid = (int64_t)params[0].value.a;
        EMSG("HOBOT_KM_CMD_SEARCH_KEY KEY id is (%lu)", *keyid);
    }

    TEE_CloseTASession(session);
    return res;
}

TEE_Result HSMDigestVerify(uint32_t algo, uint8_t *keyid_buf,
                           uint32_t keyid_size, uint8_t *msg, uint32_t msg_len,
                           uint8_t *sig, uint32_t sig_len) {
    TEE_Param params[4];
    uint32_t type[4] = {TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE,
                        TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE};
    TEE_Result res;
    TEE_TASessionHandle session;
    TEE_UUID uuid = TA_AKCIPHER_UUID;
    uint32_t param_types;
    uint32_t ret_orig = 0;
    int count;

    res = TEE_OpenTASession(&uuid, TEE_TIMEOUT_INFINITE, 0, params, &session,
                            &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        return res;
    }

    param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
                                  TEE_PARAM_TYPE_MEMREF_INPUT,
                                  TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

    params[0].value.a = algo;
    params[0].value.b = EN_MODE_VERIFY;
    params[1].memref.buffer = keyid_buf;
    params[1].memref.size = keyid_size;

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              TA_AKCIPHER_CMD_INIT, param_types, params,
                              &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TA_AKCIPHER_CMD_INIT failed! ret 0x%x origin 0x%x", res,
             ret_orig);
        goto _exit;
    }

    if (algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256 ||
        algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384 ||
        algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512) {
        params[0].value.a = (uint32_t)-1;
        type[0] = TEE_PARAM_TYPE_VALUE_INPUT;
        count = 1;
    } else {
        count = 0;
    }

    params[count].memref.buffer = msg;
    params[count].memref.size = msg_len;
    type[count] = TEE_PARAM_TYPE_MEMREF_INPUT;
    count++;
    params[count].memref.buffer = sig;
    params[count].memref.size = sig_len;
    type[count] = TEE_PARAM_TYPE_MEMREF_INPUT;

    param_types = TEE_PARAM_TYPES(type[0], type[1], type[2], type[3]);

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              TA_AKCIPHER_CMD_VERIFY, param_types, params,
                              &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TA_AKCIPHER_CMD_VERIFY failed! ret 0x%x origin 0x%x", res,
             ret_orig);
        goto _exit;
    }

_exit:
    TEE_CloseTASession(session);

    return res;
}

TEE_Result VerifyVBFSignatureByKMS(uint32_t storage_type, uint32_t key_id,
                                   uint32_t __unused algo, const void *data,
                                   uint32_t data_len) {
    TEE_Result res = TEE_ERROR_GENERIC;
    char label[24] = {'\0'};
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint8_t hash[VBF_DIGEST_LEN] = {'\0'};
    uint8_t signature[VBF_SIG_LEN] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;
    char description[16] = "ZK_PUB_KEY";
    char pem_buf[2048];
    int64_t kms_key_id = -1;
    int32_t temp_key_id = 0;

    if (data_len != VBF_VERIFY_DATA_LEN) {
        EMSG("Error Invalid Data Length [0x%08X]", data_len);
        return TEE_ERROR_BAD_PARAMETERS;
    }

    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);
    res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
    if (res != TEE_SUCCESS) {
        EMSG("Error reading data (%s) [0x%08X]", label, res);
        return res;
    }
    if (temp_len != PUBLIC_KEY_LEN) {
        EMSG("Error Invalid Public Key Length [0x%08X]", temp_len);
        return TEE_ERR_INVALLID_PUBLIC_KEY;
    }

    TEE_MemMove(hash, data, VBF_DIGEST_LEN);
    TEE_MemMove(signature, ((uint8_t *)data + VBF_DIGEST_LEN), VBF_SIG_LEN);

    if (ConvertPubKeyToPEM(temp_data, RSA_MODULUS_SIZE,
                           temp_data + RSA_MODULUS_SIZE, RSA_EXPONENT_SIZE,
                           (uint8_t *)pem_buf, sizeof(pem_buf)) != 0) {
        EMSG("Error Convert Public Key to PEM");
        return TEE_ERR_CONVERT_PUBLIC_KEY_PEM;
    }

    res = SearchKeyFromKMS(description, &kms_key_id);
    if (res != TEE_SUCCESS && res != TEE_ERROR_ITEM_NOT_FOUND) {
        EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
        return TEE_ERR_SEARCH_HSM_KEY;
    }
    if (kms_key_id < 0) {
        EMSG("Start To load key to KMS");
        res = LoadKeyToKMS(pem_buf, strlen(pem_buf), &temp_key_id);
        if (res != TEE_SUCCESS) {
            EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
            return TEE_ERR_SEARCH_HSM_KEY;
        }
        kms_key_id = temp_key_id;
    }

    res = HSMDigestVerify(TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256,
                          (uint8_t *)&kms_key_id, sizeof(kms_key_id), hash,
                          VBF_DIGEST_LEN, signature, VBF_SIG_LEN);
    if (res != TEE_SUCCESS) {
        EMSG("HSMDigestVerify failed! ret 0x%x", res);
    } else {
        EMSG("HSMDigestVerify success!");
    }
    return res;
}

TEE_Result VerifyVBFSignature(uint32_t storage_type, uint32_t key_id,
                              uint32_t __unused algo, const void *data,
                              uint32_t data_len) {
    TEE_Result res = TEE_ERROR_GENERIC;
    char label[24] = {'\0'};
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint8_t hash[VBF_DIGEST_LEN] = {'\0'};
    uint8_t signature[VBF_SIG_LEN] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;
    TEE_OperationHandle op = NULL;
    TEE_ObjectHandle pubkey = NULL;

    if (data_len != VBF_VERIFY_DATA_LEN) {
        EMSG("Error Invalid Data Length [0x%08X]", data_len);
        return TEE_ERROR_BAD_PARAMETERS;
    }

    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);
    res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
    if (res != TEE_SUCCESS) {
        EMSG("Error reading data (%s) [0x%08X]", label, res);
        return res;
    }
    if (temp_len != PUBLIC_KEY_LEN) {
        EMSG("Error Invalid Public Key Length [0x%08X]", temp_len);
        return TEE_ERR_INVALLID_PUBLIC_KEY;
    }

    TEE_MemMove(hash, data, VBF_DIGEST_LEN);
    TEE_MemMove(signature, ((uint8_t *)data + VBF_DIGEST_LEN), VBF_SIG_LEN);

    res = ImportRSAKey(temp_data, RSA_MODULUS_SIZE,
                       temp_data + RSA_MODULUS_SIZE, RSA_EXPONENT_SIZE,
                       &pubkey);
    if (res != TEE_SUCCESS) {
        EMSG("Error Import RSA Key Failed [0x%08X]", res);
        return res;
    }

    res = TEE_AllocateOperation(&op, TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256,
                                TEE_MODE_VERIFY, 2048);
    if (res != TEE_SUCCESS) {
        TEE_FreeTransientObject(pubkey);
        EMSG("Error TEE_AllocateOperation Failed [0x%08X]", res);
        return res;
    }

    res = TEE_SetOperationKey(op, pubkey);
    if (res != TEE_SUCCESS) {
        TEE_FreeOperation(op);
        TEE_FreeTransientObject(pubkey);
        EMSG("Error TEE_SetOperationKey Failed [0x%08X]", res);
        return res;
    }

    res = TEE_AsymmetricVerifyDigest(op, NULL, 0, hash, VBF_DIGEST_LEN,
                                     signature, VBF_SIG_LEN);

    TEE_FreeOperation(op);
    TEE_FreeTransientObject(pubkey);

    return res;
}

TEE_Result GenerateSignatureByKMS(uint32_t algo, uint32_t salt, void *data,
                                  uint32_t *data_len) {
    TEE_Result res = TEE_ERROR_GENERIC;
    char label[24] = {'\0'};
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint8_t hash[TLS_DIGEST_LEN] = {'\0'};
    uint8_t signature[TLS_SIG_LEN] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;
    char description[16] = TLS_KEY_NAME;
    char pem_buf[2048];
    int64_t kms_key_id = -1;
    int32_t temp_key_id = 0;
    uint32_t signature_len = TLS_SIG_LEN;
    uint32_t lifecycle = 0;
    uint32_t storage_type = 0;
    uint32_t internal_algo = 0;
    uint8_t use_rsa = 0;

    if (*data_len != TLS_DIGEST_LEN) {
        EMSG("Error Invalid Data Length [0x%08X]", *data_len);
        return TEE_ERROR_BAD_PARAMETERS;
    }

    if (algo == TEE_ALG_ECDSA_P256) {
        internal_algo = TA_ALGO_ECDSA_P256;
        IMSG("Use ECDSA");
        use_rsa = 0;
    } else if (algo == TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256) {
        IMSG("Use RSA");
        use_rsa = 1;
        internal_algo = TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256;
    } else {
        EMSG("Unsupported Algo (%08x)", algo);
        return TEE_ERROR_NOT_SUPPORTED;
    }

    res = GetCurrentLifecycle(&lifecycle);
    if (res != TEE_SUCCESS) {
        EMSG("Get Lifecycle failed");
        return res;
    }
    if (lifecycle < HSM_LIFECYCLE_OHP) {
        storage_type = USE_REE_STORAGE;
    }

    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, TLS_KEY_ID);
    res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
    if (res != TEE_SUCCESS) {
        EMSG("Error reading data (%s) [0x%08X]", label, res);
        return res;
    }

    TEE_MemMove(hash, data, *data_len);
    TEE_MemMove(signature, ((uint8_t *)data + VBF_DIGEST_LEN), VBF_SIG_LEN);

    if (ConvertPrivateKeyToPEM(temp_data, temp_len, (uint8_t *)pem_buf,
                               sizeof(pem_buf)) != 0) {
        EMSG("Error Convert Private Key to PEM");
        return TEE_ERR_CONVERT_PRIVATE_KEY_PEM;
    }

    res = SearchKeyFromKMS(description, &kms_key_id);
    if (res != TEE_SUCCESS && res != TEE_ERROR_ITEM_NOT_FOUND) {
        EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
        return TEE_ERR_SEARCH_HSM_KEY;
    }
    if (kms_key_id < 0) {
        EMSG("Start To load key to KMS");
        if (use_rsa == 1) {
            res = LoadRSAPrivKeyToKMS(pem_buf, strlen(pem_buf), &temp_key_id);
        } else {
            res = LoadECPrivKeyToKMS(pem_buf, strlen(pem_buf), &temp_key_id);
        }

        if (res != TEE_SUCCESS) {
            EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
            return TEE_ERR_SEARCH_HSM_KEY;
        }
        kms_key_id = temp_key_id;
    }

    res = HSMDigestSign(internal_algo, (uint8_t *)&kms_key_id,
                        sizeof(kms_key_id), salt, hash, TLS_DIGEST_LEN,
                        signature, &signature_len);
    if (res != TEE_SUCCESS) {
        EMSG("HSMDigestSign failed! ret 0x%x", res);
    } else {
        TEE_MemMove(data, signature, signature_len);
        *data_len = signature_len;
        EMSG("HSMDigestSign success!");
    }
    return res;
}

int ConvertPrivateKeyToPEM(const uint8_t *der_key, size_t der_key_len,
                           uint8_t *pem_buf, size_t pem_buf_size) {
    int ret = 0;
    mbedtls_pk_context pk;

    mbedtls_pk_init(&pk);

    ret = mbedtls_pk_parse_key(&pk, der_key, der_key_len, NULL, 0);
    if (ret != 0) {
        EMSG("Failed to parse DER key");
        mbedtls_pk_free(&pk);
        return ret;
    }

    ret = mbedtls_pk_write_key_pem(&pk, pem_buf, pem_buf_size);
    if (ret != 0) {
        EMSG("Failed to write PEM key");
        mbedtls_pk_free(&pk);
        return ret;
    }

    mbedtls_pk_free(&pk);
    return 0;
}

TEE_Result HSMDigestSign(uint32_t algo, uint8_t *keyid_buf, uint32_t keyid_size,
                         uint32_t __unused salt, uint8_t *msg, uint32_t msg_len,
                         uint8_t *sig, uint32_t *sig_len) {
    TEE_Param params[4];
    uint32_t type[4] = {TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE,
                        TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE};
    TEE_Result res;
    TEE_TASessionHandle session;
    TEE_UUID uuid = TA_AKCIPHER_UUID;
    uint32_t param_types;
    uint32_t ret_orig = 0;
    int count;

    res = TEE_OpenTASession(&uuid, TEE_TIMEOUT_INFINITE, 0, params, &session,
                            &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        return res;
    }

    param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
                                  TEE_PARAM_TYPE_MEMREF_INPUT,
                                  TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);

    params[0].value.a = algo;
    params[0].value.b = EN_MODE_SIGN;
    params[1].memref.buffer = keyid_buf;
    params[1].memref.size = keyid_size;

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              TA_AKCIPHER_CMD_INIT, param_types, params,
                              &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TA_AKCIPHER_CMD_INIT failed! ret 0x%x origin 0x%x", res,
             ret_orig);
        goto _exit;
    }

    if (algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256 ||
        algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384 ||
        algo == TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512) {
        params[0].value.a = 32;
        type[0] = TEE_PARAM_TYPE_VALUE_INPUT;
        count = 1;
    } else {
        count = 0;
    }

    params[count].memref.buffer = msg;
    params[count].memref.size = msg_len;
    type[count] = TEE_PARAM_TYPE_MEMREF_INPUT;
    count++;
    params[count].memref.buffer = sig;
    params[count].memref.size = *sig_len;
    type[count] = TEE_PARAM_TYPE_MEMREF_OUTPUT;

    param_types = TEE_PARAM_TYPES(type[0], type[1], type[2], type[3]);

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              TA_AKCIPHER_CMD_SIGN, param_types, params,
                              &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TA_AKCIPHER_CMD_SIGN failed! ret 0x%x origin 0x%x", res,
             ret_orig);
        goto _exit;
    }
    *sig_len = params[count].memref.size;

_exit:
    TEE_CloseTASession(session);

    return res;
}

TEE_Result GetCurrentLifecycle(uint32_t *lifecyle) {
    TEE_Param params[4] = {0};
    TEE_Result res;
    TEE_TASessionHandle session;
    TEE_UUID uuid = HB_LIFECYCLE_UUID;
    uint32_t param_types;
    uint32_t ret_orig = 0;

    res = TEE_OpenTASession(&uuid, TEE_TIMEOUT_INFINITE, 0, params, &session,
                            &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        return res;
    }

    param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
                                  TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE,
                                  TEE_PARAM_TYPE_NONE);

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              TA_LIFECYCLE_CMD_READ, param_types, params,
                              &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TA_LIFECYCLE_CMD_READ failed! ret 0x%x origin 0x%x", res,
             ret_orig);
        goto _exit;
    } else {
        *lifecyle = params[0].value.a;
        EMSG("Current lifecycle is  %d", *lifecyle);
    }

_exit:
    TEE_CloseTASession(session);
    return res;
}

TEE_Result LoadAESKeyToHSM(uint8_t *key, uint32_t key_len, int32_t *keyid,
                           const char *description) {
    hb_key_meta_data *key_meta_data = NULL;
    TEE_Result res = TEE_SUCCESS;
    const TEE_UUID secsav_uuid = TA_SECSAV_UUID;
    uint32_t ret_orig = 0;
    TEE_Param params[4];
    TEE_TASessionHandle session;
    // char description[16] = "ZK_PUB_KEY";
    uint32_t param_types;

    key_meta_data = TEE_Malloc((uint32_t)sizeof(hb_key_meta_data) + key_len,
                               TEE_MALLOC_FILL_ZERO);
    if (key_meta_data == NULL) {
        EMSG("TEE_Malloc Failed");
        return TEE_ERROR_OUT_OF_MEMORY;
    }

    key_meta_data->version = 0xbadbeef;
    key_meta_data->key_src = 0;
    key_meta_data->export_type = 0;
    key_meta_data->key_st_type = 0b00000;
    key_meta_data->key_type = TEE_TYPE_AES;
    key_meta_data->keysize = 128;
    key_meta_data->keydata_len = key_len;
    key_meta_data->digest_len = 0;
    memcpy(key_meta_data->payload, key, key_len);

    res = TEE_OpenTASession(&secsav_uuid, TEE_TIMEOUT_INFINITE, 0, params,
                            &session, &ret_orig);
    if (TEE_SUCCESS != res) {
        EMSG("TEE_OpenTASession failed! ret 0x%x", res);
        TEE_Free(key_meta_data);
        return res;
    }

    param_types = TEE_PARAM_TYPES(
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_MEMREF_INPUT,
        TEE_PARAM_TYPE_MEMREF_INPUT, TEE_PARAM_TYPE_VALUE_OUTPUT);
    params[0].memref.buffer = key_meta_data;
    params[0].memref.size = sizeof(hb_key_meta_data);
    params[1].memref.buffer = key_meta_data->payload;
    params[1].memref.size = key_meta_data->keydata_len +
                            key_meta_data->digest_len;
    params[2].memref.buffer = (void *)description;
    params[2].memref.size = strlen(description) + 1;

    res = TEE_InvokeTACommand(session, TEE_TIMEOUT_INFINITE,
                              HOBOT_SECSAVE_CMD_IMPORT_RAW, param_types, params,
                              NULL);
    if (TEE_SUCCESS != res) {
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW failed! ret 0x%x", res);
    } else {
        *keyid = (int32_t)params[3].value.a;
        EMSG("HOBOT_SECSAVE_CMD_IMPORT_RAW Success, key id is (%d)", *keyid);
    }

    TEE_CloseTASession(session);
    TEE_Free(key_meta_data);
    return res;
}

TEE_Result LoadRSAPrivKeyToKMSGetKMSKeyid(uint32_t *inout_value,
                                          uint32_t key_id) {
    TEE_Result res = TEE_ERROR_GENERIC;
    char label[24] = {'\0'};
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;
    char description[16] = TLS_KEY_NAME;
    char pem_buf[2048];
    int64_t kms_key_id = -1;
    int32_t temp_key_id = -1;
    uint32_t lifecycle = 0;
    uint32_t storage_type = 0;
    res = SearchKeyFromKMS(description, &kms_key_id);
    if (res != TEE_SUCCESS && res != TEE_ERROR_ITEM_NOT_FOUND) {
        EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
        return TEE_ERR_SEARCH_HSM_KEY;
    }
    if (kms_key_id <= 0) {
        EMSG("Start To load key to KMS");
        res = GetCurrentLifecycle(&lifecycle);
        if (res != TEE_SUCCESS) {
            EMSG("Get Lifecycle failed");
            return res;
        }
        if (lifecycle < HSM_LIFECYCLE_OHP) {
            storage_type = USE_REE_STORAGE;
        }

        snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);
        res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
        if (res != TEE_SUCCESS) {
            EMSG("Error reading data (%s) [0x%08X]", label, res);
            return res;
        }
        IMSG("ConvertPrivateKeyToPEM");
        if (ConvertPrivateKeyToPEM(temp_data, temp_len, (uint8_t *)pem_buf,
                                   sizeof(pem_buf)) != 0) {
            EMSG("Error Convert Private Key to PEM");
            return TEE_ERR_CONVERT_PRIVATE_KEY_PEM;
        }
        res = LoadRSAPrivKeyToKMS(pem_buf, strlen(pem_buf), &temp_key_id);
        if (res != TEE_SUCCESS) {
            EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
            return TEE_ERR_SEARCH_HSM_KEY;
        }
        *inout_value = temp_key_id;
    } else {
        *inout_value = (uint32_t)kms_key_id;
        IMSG("SearchKeyFromKMS success! hsm_key_id is:%ld", kms_key_id);
    }
    return res;
}
