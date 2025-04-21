#include "crypto_handle.hpp"

namespace SecManager {

int64_t hsm_crypto_pkey_rsa_pss_verify(key_serial_t kms_key_id,
                                       const uint8_t *data, size_t data_len,
                                       const uint8_t *sig, size_t sig_len) {

    hb_akcipher_config akcipher_config;
    struct hb_akcipher_params akcipher_param;
    struct hb_crypto_st context;
    TEEC_Result ret = 1;
    SECM_LOG_I() << "hsm_crypto_pkey_rsa_pss_verify";

    memset(&akcipher_config, 0, sizeof(hb_akcipher_config));
    memset(&akcipher_param, 0, sizeof(hb_akcipher_params));
    akcipher_config.key = (uint8_t *)&kms_key_id;
    akcipher_config.keylen = (uint32_t)sizeof(kms_key_id);
    akcipher_config.mode = EN_MODE_VERIFY;
    akcipher_config.algo = TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256;
    akcipher_param.algo = TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256;
    akcipher_param.param_type.rsa_pss.saltlen = -1;
    ret = hb_akcipher_init(&context, &akcipher_config);
    if (ret != TEEC_SUCCESS) {
        SECM_LOG_E() << "hb_akcipher_init failed with eror code" << ret;
        return -1;
    }
    SECM_LOG_I() << "data_len " << data_len;
    SECM_LOG_I() << "sig_len " << sig_len;
    ret = hb_akcipher_verify(&context, &akcipher_param, data, data_len, sig,
                             sig_len);
    if (ret != TEEC_SUCCESS) {
        SECM_LOG_E() << "pss rsa verify fail with error code" << ret;
        return -2;
    }
    SECM_LOG_I() << "pss rsa verify success";
    return 0;
}

int64_t GenerateCMAC(key_serial_t kms_key_id, const unsigned char *message,
                     size_t message_len, unsigned char *mac, size_t *mac_len) {
    hb_md_config md_config;
    struct hb_crypto_st context;
    TEEC_Result ret = 1;
    SECM_LOG_I() << "GenerateCMAC";

    memset(&md_config, 0, sizeof(hb_md_config));
    md_config.key = (uint8_t *)&kms_key_id;
    md_config.algo = TA_ALGO_AES_CMAC;
    md_config.keylen = (uint32_t)sizeof(kms_key_id);

    ret = hb_md_init(&context, &md_config);
    if (ret != TEEC_SUCCESS) {
        SECM_LOG_E() << "hb_md_init failed with eror code" << ret;
        return -1;
    }

    ret = hb_md_update(&context, message, message_len);
    if (ret != TEEC_SUCCESS) {
        SECM_LOG_E() << "hb_md_update fail with error code" << ret;
        return -2;
    }
    ret = hb_md_final(&context, nullptr, 0, mac, mac_len);
    if (ret != TEEC_SUCCESS) {
        SECM_LOG_E() << "hb_md_final failed!";
        return -3;
    }
    SECM_LOG_I() << "GenerateCMAC success";
    return 0;
}

}  // namespace SecManager
