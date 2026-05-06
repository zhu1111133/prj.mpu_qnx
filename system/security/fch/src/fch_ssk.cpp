/*
 * fch_ssk.cpp
 * SSK (Shared Session Key) Generation -- ECDH + SHA-256 KDF
 *
 * SA_FCH_TriggerSSKGeneration() computes:
 *
 *   SSK   = ECDH( host_priv(HSM) x sensor_ecdh_pubkey )           [32 bytes]
 *   AKEY  = SHA-256( SSK[32] || UID[6] || NONCE[16] || 0x01 )     [32 bytes]
 *   RSKEY = SHA-256( SSK[32] || UID[6] || NONCE[16] || 0x02 )     [32 bytes]
 *
 * On QNX:  ECDH is computed via hb_kpp_init / hb_kpp_derive_key (HSM).
 * On Linux: ECDH fallback uses hb_st_skey_read + OpenSSL ECDH (host testing).
 *
 * Inputs are drawn from internal SecComp state populated by:
 *   SA_FCH_GenerateNonceAndIV()  --> g_nonce_internal[]
 *   SA_FCH_GenerateECDHKeypair() --> g_host_keypair_id (HSM handle)
 *   SA_FCH_SetSensorUID()        --> g_sensor_uid[]   (fch_uid.cpp)
 *   SA_FCH_SetSensorECDHPubKey() --> g_sensor_ecdh_pubkey[] (fch_sensor_ecdh_pubkey.cpp)
 *
 * All derived keys remain in process memory or HSM SRAM. SSK is zeroed
 * immediately after AKEY / RSKEY are derived.
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

/* FCH_FUTURE_MODULE: Reserved for future use. Excluded from active build -- see lib/CMakeLists.txt. */
#if 0

#include "fch_ssk.hpp"
#include "fch_ecdh_keygen.hpp"
#include "fch_uid.hpp"
#include "fch_sensor_ecdh_pubkey.hpp"
#include <sa_fch_api.hpp>

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/evp.h>
#include <openssl/sha.h>
#include <hb_st_key_manager.h>

#ifdef __QNX__
#include <hsm_crypto_interface.h>
#else
#include <openssl/ec.h>
#include <openssl/ecdh.h>
#include <openssl/err.h>
#endif

/* -----------------------------------------------------------------------
 * Inter-module state -- populated by fch_nonce_iv.cpp
 * --------------------------------------------------------------------- */

/* Exposed as accessor from fch_nonce_iv.cpp */
extern "C" int32_t fch_get_stored_nonce(uint8_t *nonce_out);

/* -----------------------------------------------------------------------
 * Module-internal state
 * --------------------------------------------------------------------- */

/** True once SA_FCH_TriggerSSKGeneration() has succeeded */
static bool g_session_keys_ready = false;

/* Stored AKEY and RSKEY key_serial_t handles in HSM (for GMAC use later) */
static key_serial_t g_akey_id  = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);
static key_serial_t g_rskey_id = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);

/* -----------------------------------------------------------------------
 * Internal helpers
 * --------------------------------------------------------------------- */

/* HSM key metadata version magic value (Horizon J6B SDK convention) */
#define FCH_HSM_KEY_META_VERSION    0xbadbeefU

/**
 * @brief Compute SHA-256( data[0..data_len-1] ) into out[SA_FCH_P256_SCALAR_SIZE].
 */
static int32_t fch_sha256(const uint8_t *data, size_t data_len,
                           uint8_t out[SA_FCH_P256_SCALAR_SIZE])
{
    int32_t      ret      = SA_FCH_ERR_SSK_COMPUTE_FAILED;
    unsigned int hash_len = SA_FCH_P256_SCALAR_SIZE;
    EVP_MD_CTX  *ctx      = EVP_MD_CTX_new();

    if (ctx != nullptr) {
        int ok = (EVP_DigestInit_ex(ctx,  EVP_sha256(), nullptr) == 1) &&
                 (EVP_DigestUpdate(ctx,   data, data_len)        == 1) &&
                 (EVP_DigestFinal_ex(ctx, out, &hash_len)        == 1);
        EVP_MD_CTX_free(ctx);
        if (ok != 0) {
            ret = SA_FCH_SUCCESS;
        }
    }
    return ret;
}

/**
 * @brief Import a raw SA_FCH_AKEY_SIZE (32) byte symmetric key into the Horizon
 *        HSM and return its key_serial_t handle.
 */
static key_serial_t fch_import_raw_key_to_hsm(const char *key_name,
                                               const uint8_t *raw_key)
{
    static const size_t KEY_DATA_LEN = SA_FCH_AKEY_SIZE;
    size_t            total_len = sizeof(hb_key_meta_data) + KEY_DATA_LEN;
    hb_key_meta_data *meta      = nullptr;
    key_serial_t      id        = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);

    meta = static_cast<hb_key_meta_data *>(malloc(total_len));
    if (meta == nullptr) {
        fprintf(stderr,
                "[FCH ERROR] fch_import_raw_key_to_hsm: malloc failed\n");
        goto done;
    }
    memset(meta, 0, total_len);
    meta->version      = FCH_HSM_KEY_META_VERSION;
    meta->key_src      = 0U;
    meta->export_type  = 0U;
    meta->key_st_type  = 0U;   /* plaintext */
    meta->key_type     = TEE_TYPE_AES;
    meta->keysize      = SA_FCH_AES256_KEYBITLEN;
    meta->keydata_len  = static_cast<int>(KEY_DATA_LEN);
    meta->digest_len   = 0U;
    memcpy(meta->payload, raw_key, KEY_DATA_LEN);

    id = hb_st_key_import(key_name, meta);
    memset(meta->payload, 0, KEY_DATA_LEN);  /* zero key material before free */
    if (id < 0) {
        fprintf(stderr,
                "[FCH ERROR] fch_import_raw_key_to_hsm: "
                "hb_st_key_import failed for '%s' (ret: %ld)\n",
                key_name, static_cast<long>(id));
        id = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);
    }

done:
    if (meta != nullptr) {
        free(meta);
    }
    return id;
}

/* -----------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------- */

extern "C" int32_t SA_FCH_TriggerSSKGeneration(void)
{
    int32_t        ret              = SA_FCH_ERR_INVALID_PARAM;
    uint8_t        nonce[SA_FCH_NONCE_SIZE]            = {0U};
    uint8_t        uid[SA_FCH_UID_SIZE]                = {0U};
    uint8_t        sensor_pub[SA_FCH_ECDH_PUBKEY_SIZE] = {0U};
    key_serial_t   host_keypair_id;
    uint8_t        ssk[SA_FCH_SSK_SIZE]                = {0U};
    uint8_t        akey[SA_FCH_AKEY_SIZE]              = {0U};
    uint8_t        rskey[SA_FCH_RSKEY_SIZE]            = {0U};
    /* KDF input: SSK[32] + UID[6] + NONCE[16] + diversifier[1] = 55 bytes */
    static const size_t KDF_INPUT_LEN = SA_FCH_SSK_SIZE + SA_FCH_UID_SIZE +
                                        SA_FCH_NONCE_SIZE + 1U;
    uint8_t kdf_input[KDF_INPUT_LEN];

    /* -----------------------------------------------------------------
     * 1. Gather prerequisite state
     * --------------------------------------------------------------- */
    if (fch_get_stored_nonce(nonce) != SA_FCH_SUCCESS) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                "NONCE not available -- call SA_FCH_GenerateNonceAndIV() first\n");
        goto cleanup;
    }
    if (SA_FCH_GetStoredUID(uid) != SA_FCH_SUCCESS) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                "UID not available -- call SA_FCH_SetSensorUID() first\n");
        goto cleanup;
    }
    if (SA_FCH_GetStoredSensorECDHPubKey(sensor_pub) != SA_FCH_SUCCESS) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                "sensor ECDH pubkey not available -- call SA_FCH_SetSensorECDHPubKey() first\n");
        goto cleanup;
    }

    host_keypair_id = fch_get_host_keypair_id();
    if (host_keypair_id == static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID)) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                "host ECDH keypair not available -- call SA_FCH_GenerateECDHKeypair() first\n");
        goto cleanup;
    }

    ret = SA_FCH_ERR_SSK_COMPUTE_FAILED;

    /* -----------------------------------------------------------------
     * 2. Compute ECDH shared secret (SSK)
     *    host_priv(HSM) x sensor_ecdh_pubkey --> SSK[32]
     * --------------------------------------------------------------- */
    fprintf(stdout, "[FCH] SA_FCH_TriggerSSKGeneration: computing ECDH...\n");

#ifdef __QNX__
    {
        /* QNX: use Horizon hb_kpp_derive_key (TA_ALGO_ECDH_P256).
         * own_key points to the key_serial_t ID stored in the HSM. */
        struct hb_crypto_st kpp_ctx;
        hb_kpp_config       kpp_cfg;
        TEEC_Result         kpp_res;
        uint32_t            ssk_len = SA_FCH_SSK_SIZE;

        (void)memset(&kpp_ctx, 0, sizeof(kpp_ctx));
        (void)memset(&kpp_cfg, 0, sizeof(kpp_cfg));
        kpp_cfg.algo        = TA_ALGO_ECDH_P256;
        kpp_cfg.own_key     = reinterpret_cast<uint8_t *>(&host_keypair_id);
        kpp_cfg.own_keylen  = static_cast<uint32_t>(sizeof(host_keypair_id));

        kpp_res = hb_kpp_init(&kpp_ctx, &kpp_cfg);
        if (kpp_res != TEEC_SUCCESS) {
            fprintf(stderr,
                    "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                    "hb_kpp_init failed (0x%x)\n",
                    static_cast<unsigned>(kpp_res));
            goto cleanup;
        }

        kpp_res = hb_kpp_derive_key(&kpp_ctx,
                                    sensor_pub, SA_FCH_ECDH_PUBKEY_SIZE,
                                    ssk, &ssk_len);
        hb_kpp_destroy(&kpp_ctx);

        if (kpp_res != TEEC_SUCCESS || ssk_len != SA_FCH_SSK_SIZE) {
            fprintf(stderr,
                    "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                    "hb_kpp_derive_key failed (0x%x, len=%u)\n",
                    static_cast<unsigned>(kpp_res), ssk_len);
            goto cleanup;
        }
    }
#else
    {
        /* Non-QNX host build: read private key from HSM then derive with OpenSSL */
        uint8_t   host_priv[SA_FCH_P256_SCALAR_SIZE] = {0U};
        int64_t   rd_len;
        EC_KEY   *host_ec   = nullptr;
        EC_KEY   *peer_ec   = nullptr;
        EC_POINT *peer_pt   = nullptr;
        BIGNUM   *px        = nullptr;
        BIGNUM   *py        = nullptr;
        int       ecdh_len  = 0;
        bool      ok        = false;

        rd_len = hb_st_skey_read(host_keypair_id,
                                 reinterpret_cast<char *>(host_priv),
                                 sizeof(host_priv));
        if (rd_len < 0) {
            fprintf(stderr,
                    "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                    "hb_st_skey_read failed (ret: %ld)\n",
                    static_cast<long>(rd_len));
            goto cleanup;
        }

        host_ec  = EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);
        peer_ec  = EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);
        px       = BN_bin2bn(sensor_pub, static_cast<int>(SA_FCH_P256_SCALAR_SIZE), nullptr);
        py       = BN_bin2bn(sensor_pub + SA_FCH_P256_SCALAR_SIZE,
                             static_cast<int>(SA_FCH_P256_SCALAR_SIZE), nullptr);

        if (host_ec != nullptr && peer_ec != nullptr &&
            px != nullptr && py != nullptr) {
            BIGNUM *priv_bn = BN_bin2bn(host_priv,
                                        static_cast<int>(SA_FCH_P256_SCALAR_SIZE),
                                        nullptr);
            peer_pt = EC_POINT_new(EC_KEY_get0_group(peer_ec));
            ok = (priv_bn != nullptr) && (peer_pt != nullptr) &&
                 (EC_KEY_set_private_key(host_ec, priv_bn) == 1) &&
                 (EC_POINT_set_affine_coordinates_GFp(
                     EC_KEY_get0_group(peer_ec), peer_pt, px, py, nullptr) == 1) &&
                 (EC_KEY_set_public_key(peer_ec, peer_pt) == 1);
            if (priv_bn != nullptr) { BN_free(priv_bn); }
        }

        if (ok) {
            ecdh_len = ECDH_compute_key(ssk, SA_FCH_SSK_SIZE,
                                        EC_KEY_get0_public_key(peer_ec),
                                        host_ec, nullptr);
            ok = (ecdh_len == static_cast<int>(SA_FCH_SSK_SIZE));
        }

        if (px      != nullptr) { BN_free(px); }
        if (py      != nullptr) { BN_free(py); }
        if (peer_pt != nullptr) { EC_POINT_free(peer_pt); }
        if (host_ec != nullptr) { EC_KEY_free(host_ec); }
        if (peer_ec != nullptr) { EC_KEY_free(peer_ec); }
        (void)memset(host_priv, 0, sizeof(host_priv));

        if (!ok) {
            ERR_print_errors_fp(stderr);
            fprintf(stderr,
                    "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                    "ECDH computation failed\n");
            goto cleanup;
        }
    }
#endif /* __QNX__ */

    /* -----------------------------------------------------------------
     * 3. Derive AKEY and RSKEY via SHA-256 KDF
     * --------------------------------------------------------------- */
    fprintf(stdout,
            "[FCH] SA_FCH_TriggerSSKGeneration: deriving AKEY and RSKEY...\n");

    memcpy(kdf_input,                                     ssk,   SA_FCH_SSK_SIZE);
    memcpy(kdf_input + SA_FCH_SSK_SIZE,                   uid,   SA_FCH_UID_SIZE);
    memcpy(kdf_input + SA_FCH_SSK_SIZE + SA_FCH_UID_SIZE, nonce, SA_FCH_NONCE_SIZE);

    kdf_input[KDF_INPUT_LEN - 1U] = SA_FCH_KDF_DIV_AKEY;
    if (fch_sha256(kdf_input, KDF_INPUT_LEN, akey) != SA_FCH_SUCCESS) {
        fprintf(stderr,
                "[FCH ERROR] SA_FCH_TriggerSSKGeneration: AKEY SHA-256 failed\n");
        ret = SA_FCH_ERR_SSK_COMPUTE_FAILED;
        goto cleanup;
    }

    kdf_input[KDF_INPUT_LEN - 1U] = SA_FCH_KDF_DIV_RSKEY;
    if (fch_sha256(kdf_input, KDF_INPUT_LEN, rskey) != SA_FCH_SUCCESS) {
        fprintf(stderr,
                "[FCH ERROR] SA_FCH_TriggerSSKGeneration: RSKEY SHA-256 failed\n");
        ret = SA_FCH_ERR_SSK_COMPUTE_FAILED;
        goto cleanup;
    }

    /* -----------------------------------------------------------------
     * 4. Import AKEY and RSKEY into HSM SRAM
     * --------------------------------------------------------------- */
    g_akey_id  = fch_import_raw_key_to_hsm("fch_akey",  akey);
    g_rskey_id = fch_import_raw_key_to_hsm("fch_rskey", rskey);

    if ((g_akey_id < 0) || (g_rskey_id < 0)) {
        fprintf(stderr,
                "[FCH ERROR] SA_FCH_TriggerSSKGeneration: "
                "failed to import derived keys into HSM\n");
        ret = SA_FCH_ERR_HSM_FAILED;
        goto cleanup;
    }

    g_session_keys_ready = true;
    fprintf(stdout,
            "[FCH SUCCESS] SA_FCH_TriggerSSKGeneration: "
            "AKEY (hsm_id=%ld) and RSKEY (hsm_id=%ld) ready in HSM SRAM\n",
            static_cast<long>(g_akey_id), static_cast<long>(g_rskey_id));

    ret = SA_FCH_SUCCESS;

cleanup:
    /* Zero all sensitive local buffers */
    memset(ssk,       0, SA_FCH_SSK_SIZE);
    memset(kdf_input, 0, KDF_INPUT_LEN);
    memset(akey,      0, SA_FCH_AKEY_SIZE);
    memset(rskey,     0, SA_FCH_RSKEY_SIZE);
    return ret;
}

extern "C" bool SA_FCH_IsSessionKeyReady(void)
{
    return g_session_keys_ready;
}

#endif /* FCH_FUTURE_MODULE */