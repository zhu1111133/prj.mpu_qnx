#include "crypto_handle.hpp"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif

namespace SecManager {

// static ara::log::Logger  = ara::log::CreateLogger(
//     "SecM", "SecManager", ara::log::LogLevel::kVerbose);

int DynamicLoadHSMEngine(ENGINE **e) {
    int ret = 0;
    ENGINE *engine = nullptr;

    OpenSSL_add_all_algorithms();
    ERR_load_crypto_strings();

    engine = ENGINE_by_id(engine_hsm_id);
    if (engine) {
        SECM_LOG_D() << ("Engine already loaded.\n");
    } else {
        ENGINE_load_dynamic();
        engine = ENGINE_by_id(engine_hsm_id);
        /* the engine isn't available */
        if (engine == nullptr) {
            ERR_print_errors_fp(stderr);
            SECM_LOG_E() << ("failed to find hsm engine!\n");
            return -1;
        }
    }

    if (ENGINE_init(engine) != 1) {
        ERR_print_errors_fp(stderr);
        SECM_LOG_E() << ("failed to init hsm engine!\n");
        ENGINE_free(engine);
        return -1;
    }

    *e = engine;
    return ret;
}

void DynamicFreeHSMEngine(ENGINE *e) {
    ENGINE_finish(e);
    ENGINE_free(e);
}

int GenerateCMAC(ENGINE *e, key_serial_t key_id, const unsigned char *message,
                 size_t message_len, unsigned char *mac, size_t *mac_len) {
    EVP_MD_CTX *mdctx = nullptr;
    EVP_PKEY *pkey = nullptr;
    EVP_PKEY_CTX *pkey_ctx = nullptr;
    unsigned char *key;
    int key_len;
    int res = -1;

    key = (unsigned char *)&key_id;
    key_len = sizeof(key_id);

    if ((mdctx = EVP_MD_CTX_new()) == nullptr) {
        SECM_LOG_E() << ("EVP_MD_CTX_new failed!\n");
        goto err_handle;
    }

    if ((pkey_ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_CMAC, e)) == nullptr) {
        SECM_LOG_E() << ("EVP_PKEY_CTX_new_id failed!\n");
        goto err_handle;
    }

    if (1 != EVP_PKEY_keygen_init(pkey_ctx)) {
        SECM_LOG_E() << ("EVP_PKEY_CTX_new_id failed!\n");
        goto err_handle;
    }

    if (1 != EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN,
                               EVP_PKEY_CTRL_CIPHER, 0,
                               (void *)EVP_aes_128_cbc())) {
        SECM_LOG_E() << ("EVP_PKEY_CTX_ctrl failed!\n");
        goto err_handle;
    }

    if (1 != EVP_PKEY_CTX_ctrl(pkey_ctx, -1, EVP_PKEY_OP_KEYGEN,
                               EVP_PKEY_CTRL_SET_MAC_KEY, key_len, key)) {
        SECM_LOG_E() << ("EVP_PKEY_CTX_ctrl failed!\n");
        goto err_handle;
    }

    if (1 != EVP_PKEY_keygen(pkey_ctx, &pkey)) {
        SECM_LOG_E() << ("EVP_PKEY_keygen failed!\n");
        goto err_handle;
    }

    if (1 != EVP_DigestSignInit(mdctx, nullptr, nullptr, e, pkey)) {
        SECM_LOG_E() << ("EVP_DigestSignInit failed!\n");
        goto err_handle;
    }

    if (1 != EVP_DigestSignUpdate(mdctx, message, message_len)) {
        SECM_LOG_E() << ("EVP_DigestSignUpdate failed!\n");
        goto err_handle;
    }

    if (1 != EVP_DigestSignFinal(mdctx, mac, mac_len)) {
        SECM_LOG_E() << ("EVP_DigestSignFinal failed!\n");
        goto err_handle;
    }

    res = 0;
err_handle:
    if (mdctx)
        EVP_MD_CTX_free(mdctx);
    if (pkey_ctx)
        EVP_PKEY_CTX_free(pkey_ctx);
    if (pkey)
        EVP_PKEY_free(pkey);
    return res;
}

} // namespace SecManager
