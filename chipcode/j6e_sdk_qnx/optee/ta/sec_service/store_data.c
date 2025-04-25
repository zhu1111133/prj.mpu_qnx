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
#include "error_info.h"
#include <string.h>

#define KEY_STORAGE_LABLE "SEC_KEY_"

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
            EMSG("TEE_OpenPersistentObject failed for '%s' [0x%08X]", label,
                 res);
        } else {
            IMSG("File '%s' Read Successfully", label);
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
    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);

    return ReadSecDataInternal(storage_type, label, data, data_len);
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
        } else {
            *inout_value = TEE_SUCCESS;
        }
        return TEE_SUCCESS;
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

// TEE_Result VerifySignature(uint32_t storage_type, uint32_t key_id,
//                            const void *data, uint32_t data_len) {
//     return TEE_SUCCESS;
// }
