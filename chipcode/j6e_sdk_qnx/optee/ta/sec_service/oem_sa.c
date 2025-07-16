#include "oem_sa.h"
#include "store_data.h"
#include "error_info.h"

uint8_t defalut_constant[OEM_SA_CONSTANT_SIZE] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
uint8_t constant_05[OEM_SA_CONSTANT_SIZE] = {0x7C, 0x91, 0x43, 0xF1, 0xBA};
uint8_t lk_sa_key[OEM_SA_KEY_SIZE] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                      0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                      0xFF, 0xFF, 0xFF, 0xFF};
uint8_t lk_sa_05[OEM_SA_KEY_SIZE] = {0x51, 0x90, 0x2E, 0x1A, 0xD9, 0x02,
                                     0xAF, 0x40, 0x11, 0x94, 0x86, 0xA8,
                                     0xDF, 0xA7, 0x17, 0x08};

void GetSecurityConstant(uint32_t storage_type, uint32_t key_id,
                         uint8_t constant_buf[]) {
    char label[24] = {'\0'};
    TEE_Result res = TEE_ERROR_GENERIC;
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;

    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);

    if (key_id == CONSTANT_05) {
        IMSG("Use Default Constant of (%08x)", key_id);
        TEE_MemMove(constant_buf, constant_05, OEM_SA_CONSTANT_SIZE);
        return;
    }
    if (CheckSecFileExists(storage_type, label) == TEE_SUCCESS) {
        res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
        if (res == TEE_SUCCESS && temp_len == OEM_SA_CONSTANT_SIZE) {
            IMSG("Use Constant of (%08x) in TEE", key_id);
            TEE_MemMove(constant_buf, temp_data, OEM_SA_CONSTANT_SIZE);
            return;
        }
    }
    IMSG("Use Default Constant of (%08x)", key_id);
    TEE_MemMove(constant_buf, defalut_constant, OEM_SA_CONSTANT_SIZE);
}

void LoadChallengeBits(uint8_t seed[], uint8_t constant[], uint8_t CB[]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 1; j <= 8; j++) {
            CB[j + 8 * i] = (seed[i] >> (j - 1)) & 0x01;
        }
    }
    for (int m = 0; m < 5; m++) {
        for (int n = 1; n <= 8; n++) {
            CB[n + 8 * m + 24] = (constant[m] >> (n - 1)) & 0x01;
        }
    }
}

void LoadInitialValue(uint32_t init_value, uint8_t A[]) {
    uint32_t mInitValue = init_value & 0xffffff;
    for (int i = 1; i <= 24; i++) {
        A[i] = (mInitValue >> (i - 1)) & 0x01;
    }
}

void GenerateResponseByte(uint8_t C[], uint8_t key[]) {
    uint8_t response_byte1[8] = {0};
    uint8_t response_byte2[8] = {0};
    uint8_t response_byte3[8] = {0};
    uint8_t byte1 = 0;
    uint8_t byte2 = 0;
    uint8_t byte3 = 0;
    response_byte1[7] = C[12];
    response_byte1[6] = C[11];
    response_byte1[5] = C[10];
    response_byte1[4] = C[9];
    response_byte1[3] = C[8];
    response_byte1[2] = C[7];
    response_byte1[1] = C[6];
    response_byte1[0] = C[5];
    response_byte2[7] = C[16];
    response_byte2[6] = C[15];
    response_byte2[5] = C[14];
    response_byte2[4] = C[13];
    response_byte2[3] = C[24];
    response_byte2[2] = C[23];
    response_byte2[1] = C[22];
    response_byte2[0] = C[21];
    response_byte3[7] = C[4];
    response_byte3[6] = C[3];
    response_byte3[5] = C[2];
    response_byte3[4] = C[1];
    response_byte3[3] = C[20];
    response_byte3[2] = C[19];
    response_byte3[1] = C[18];
    response_byte3[0] = C[17];
    for (int i = 0; i < 8; i++) {
        byte1 += (response_byte1[i] << i);
        byte2 += (response_byte2[i] << i);
        byte3 += (response_byte3[i] << i);
    }
    key[0] = byte1;
    key[1] = byte2;
    key[2] = byte3;
}

void CalculateSAKey(uint8_t seed[], uint8_t constant[], uint8_t key[]) {
    uint8_t CB[65] = {0};
    uint8_t A[25] = {0};
    uint8_t B[25] = {0};
    uint8_t C[25] = {0};
    LoadChallengeBits(seed, constant, CB);
    LoadInitialValue(0xc541a9, A);
    for (int k = 1; k <= 64; k++) {
        B[24] = A[1] ^ CB[k];
        for (int i = 23; i >= 1; i--) {
            B[i] = A[i + 1];
        }
        for (int j = 24; j >= 1; j--) {
            C[j] = B[j];
        }
        C[21] = B[21] ^ B[24];
        C[16] = B[16] ^ B[24];
        C[13] = B[13] ^ B[24];
        C[6] = B[6] ^ B[24];
        C[4] = B[4] ^ B[24];
        for (int m = 1; m <= 24; m++) {
            A[m] = C[m];
        }
    }
    GenerateResponseByte(C, key);
}

TEE_Result VerifyOemSAKey(uint32_t storage_type, uint32_t key_id,
                          uint32_t oem_id, uint8_t *data_input,
                          uint32_t data_len) {
    if (oem_id == OEM_ZK) {
        return VerifyZKSAKey(storage_type, key_id, data_input, data_len);
    } else if (oem_id == OEM_LK) {
        return VerifyAesCmacResponse(storage_type, key_id, data_input,
                                     data_len);
    } else {
        return TEE_ERR_UNSUPPORTED_OEM_ID;
    }
}

uint8_t GetSecurityAccessKey(uint32_t storage_type, uint32_t key_id,
                             uint8_t *key, uint32_t key_len,
                             const char *label) {
    TEE_Result res = TEE_ERROR_GENERIC;
    uint8_t temp_data[SEC_SERVICE_MAX_BUFFER_SIZE] = {'\0'};
    uint32_t temp_len = SEC_SERVICE_MAX_BUFFER_SIZE;

    if (key_id == CONSTANT_05) {
        IMSG("Use Default Constant of (%08x)", key_id);
        TEE_MemMove(key, lk_sa_05, key_len);
        return 0;
    }
    if (CheckSecFileExists(storage_type, label) == TEE_SUCCESS) {
        res = ReadSecDataInternal(storage_type, label, temp_data, &temp_len);
        if (res == TEE_SUCCESS && temp_len == key_len) {
            IMSG("Use Constant of (%08x) in TEE", key_id);
            TEE_MemMove(key, temp_data, key_len);
            return 0;
        }
    }
    IMSG("Use Default Constant of (%08x)", key_id);
    TEE_MemMove(key, lk_sa_key, key_len);
    return 1;
}

int GenerateAesCmac(uint8_t *seed, uint32_t seed_len, uint8_t *key,
                    uint32_t key_len, uint8_t *cmac, uint32_t *cmac_size) {
    TEE_Result res;
    TEE_OperationHandle op = NULL;
    TEE_ObjectHandle key_handle = NULL;
    TEE_Attribute attr;

    res = TEE_AllocateOperation(&op, TEE_ALG_AES_CMAC, TEE_MODE_MAC,
                                key_len * 8);
    if (res != TEE_SUCCESS) {
        IMSG("TEE_AllocateOperation Failed");
        return res;
    }

    res = TEE_AllocateTransientObject(TEE_TYPE_AES, key_len * 8, &key_handle);
    if (res != TEE_SUCCESS) {
        IMSG("TEE_AllocateTransientObject Failed");
        goto cleanup;
    }

    TEE_InitRefAttribute(&attr, TEE_ATTR_SECRET_VALUE, key, key_len);
    res = TEE_PopulateTransientObject(key_handle, &attr, 1);
    if (res != TEE_SUCCESS) {
        IMSG("TEE_PopulateTransientObject Failed");
        goto cleanup;
    }

    res = TEE_SetOperationKey(op, key_handle);
    if (res != TEE_SUCCESS) {
        IMSG("TEE_SetOperationKey Failed");
        goto cleanup;
    }

    TEE_MACInit(op, NULL, 0);
    TEE_MACUpdate(op, seed, seed_len);
    res = TEE_MACComputeFinal(op, NULL, 0, cmac, cmac_size);

cleanup:
    if (key_handle)
        TEE_FreeTransientObject(key_handle);
    if (op)
        TEE_FreeOperation(op);
    return res;
}

TEE_Result VerifyAesCmacResponse(uint32_t storage_type, uint32_t key_id,
                                 uint8_t *data_input, uint32_t data_len) {
    TEE_Result res = TEE_ERROR_GENERIC;
    uint8_t seed[OEM_SA_KEY_SIZE];
    uint8_t response[OEM_SA_KEY_SIZE];
    uint8_t expected_key[OEM_SA_KEY_SIZE];
    uint8_t constant[OEM_SA_KEY_SIZE];
    uint8_t use_ff = 0;
    char label[24] = {'\0'};
    const char *temp_label = "SEC_KEY_FFFF";
    uint32_t cmac_len = OEM_SA_KEY_SIZE;
    int64_t kms_key_id = -1;
    int32_t temp_key_id = -1;
    snprintf(label, sizeof(label), "%s%08x", KEY_STORAGE_LABLE, key_id);
    IMSG("OEM SA on key(%d)", key_id);

    if (data_len != OEM_SA_KEY_SIZE + OEM_SA_KEY_SIZE) {
        IMSG("OEM SA on key(%d) with Wrong parameter!", key_id);
        return TEE_ERROR_BAD_PARAMETERS;
    }

    TEE_MemMove(seed, data_input, OEM_SA_KEY_SIZE);
    TEE_MemMove(response, data_input + OEM_SA_KEY_SIZE, OEM_SA_KEY_SIZE);

    use_ff = GetSecurityAccessKey(storage_type, key_id, constant,
                                  OEM_SA_KEY_SIZE, label);
    if (use_ff == 0) {
        temp_label = label;
    }
    res = SearchKeyFromKMS(temp_label, &kms_key_id);
    if (res != TEE_SUCCESS && res != TEE_ERROR_ITEM_NOT_FOUND) {
        EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
        return TEE_ERR_SEARCH_HSM_KEY;
    }
    if (kms_key_id < 0) {
        EMSG("Start To load key to KMS");
        res = LoadAESKeyToHSM(constant, OEM_SA_KEY_SIZE, &temp_key_id,
                              temp_label);
        if (res != TEE_SUCCESS) {
            EMSG("SearchKeyFromKMS failed! ret 0x%x", res);
            return TEE_ERR_SEARCH_HSM_KEY;
        }
        kms_key_id = temp_key_id;
    }

    GenerateAesCmac(seed, OEM_SA_KEY_SIZE, (uint8_t *)&kms_key_id,
                    sizeof(kms_key_id), expected_key, &cmac_len);

    if (TEE_MemCompare(expected_key, response, OEM_SA_KEY_SIZE) == 0) {
        IMSG("OEM SA on key(%d) Verification Success", key_id);
        res = TEE_SUCCESS;
    } else {
        EMSG("OEM SA on key(%d) Verification Failed", key_id);
        res = TEE_ERROR_GENERIC;
    }
    return res;
}

TEE_Result VerifyZKSAKey(uint32_t storage_type, uint32_t key_id,
                         uint8_t *data_input, uint32_t data_len) {
    TEE_Result res = TEE_ERROR_GENERIC;
    uint8_t seed[OEM_SA_SEED_SIZE];
    uint8_t response[OEM_SA_RESPONSE_SIZE];
    uint8_t expected_key[OEM_SA_RESPONSE_SIZE];
    uint8_t constant[OEM_SA_CONSTANT_SIZE];
    IMSG("OEM SA on key(%d)", key_id);

    if (data_len != OEM_SA_SEED_SIZE + OEM_SA_RESPONSE_SIZE) {
        IMSG("OEM SA on key(%d) with Wrong parameter!", key_id);
        return TEE_ERROR_BAD_PARAMETERS;
    }

    TEE_MemMove(seed, data_input, OEM_SA_SEED_SIZE);
    TEE_MemMove(response, data_input + OEM_SA_SEED_SIZE, OEM_SA_RESPONSE_SIZE);

    GetSecurityConstant(storage_type, key_id, constant);
    CalculateSAKey(seed, constant, expected_key);
    // EMSG("OEM SA constant %02x%02x%02x%02x%02x", constant[0], constant[1],
    //      constant[2], constant[3], constant[4]);
    // EMSG("OEM SA seed %02x%02x%02x", seed[0], seed[1], seed[2]);
    // EMSG("OEM SA expected key %02x%02x%02x", expected_key[0],
    // expected_key[1],
    //      expected_key[2]);
    // EMSG("OEM SA response key %02x%02x%02x", response[0], response[1],
    //      response[2]);
    if (TEE_MemCompare(expected_key, response, OEM_SA_RESPONSE_SIZE) == 0) {
        IMSG("OEM SA on key(%d) Verification Success", key_id);
        res = TEE_SUCCESS;
    } else {
        EMSG("OEM SA on key(%d) Verification Failed", key_id);
    }
    return res;
}
