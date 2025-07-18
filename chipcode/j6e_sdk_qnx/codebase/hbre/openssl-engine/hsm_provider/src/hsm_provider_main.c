/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_cipher.h"
#include "hsm_provider_dgst.h"
#include "hsm_provider_aead.h"
#include "hsm_provider_pkey_hmac.h"
#include "hsm_provider_pkey_cmac.h"
#include "hsm_provider_pkey_ecc.h"
#include "hsm_provider_pkey_kmgmt.h"

#define HSM_OPENSSL_VERSION_STR "1.0.0"             /**< hsm openssl version */
#define HSM_OPENSSL_FULL_VERSION_STR "1.0.0"        /**< hsm openssl full version */

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_digests[] = {
    { HSM_PROVIDER_DGST_SHA224, "provider=libhsm_provider", hsm_dgest_sha224_functions },
    { HSM_PROVIDER_DGST_SHA256, "provider=libhsm_provider", hsm_dgest_sha256_functions },
    { HSM_PROVIDER_DGST_SHA384, "provider=libhsm_provider", hsm_dgest_sha384_functions },
    { HSM_PROVIDER_DGST_SHA512, "provider=libhsm_provider", hsm_dgest_sha512_functions },
    { HSM_PROVIDER_DGST_SHA3_224, "provider=libhsm_provider", hsm_dgest_sha3_224_functions },
    { HSM_PROVIDER_DGST_SHA3_256, "provider=libhsm_provider", hsm_dgest_sha3_256_functions },
    { HSM_PROVIDER_DGST_SHA3_384, "provider=libhsm_provider", hsm_dgest_sha3_384_functions },
    { HSM_PROVIDER_DGST_SHA3_512, "provider=libhsm_provider", hsm_dgest_sha3_512_functions },
    { HSM_PROVIDER_DGST_SM3, "provider=libhsm_provider", hsm_dgest_sm3_functions },
    { HSM_PROVIDER_HMAC_SHA224, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SHA256, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SHA384, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SHA512, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SHA3_224, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SHA3_256, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SHA3_384, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SHA3_512, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_HMAC_SM3, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_CMAC_AES_128, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_CMAC_AES_192, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_CMAC_AES_256, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_CMAC_AES_SM4, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_ECC_ECDSA_P256, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_ECC_ECDSA_P384, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_ECC_ECDSA_P521, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_EDDSA_ED25519, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_EDDSA_ED448, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_RSA, "provider=libhsm_provider", hsm_dgest_mac_functions },
    { HSM_PROVIDER_ECC_SM2, "provider=libhsm_provider", hsm_dgest_mac_functions },
    {NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_ciphers[] = {
    { HSM_PROVIDER_GCM_AES_128, "provider=libhsm_provider", hsm_cipher_gcm128_cipher_functions },
    { HSM_PROVIDER_GCM_AES_192, "provider=libhsm_provider", hsm_cipher_gcm192_cipher_functions },
    { HSM_PROVIDER_GCM_AES_256, "provider=libhsm_provider", hsm_cipher_gcm256_cipher_functions },
    { HSM_PROVIDER_GCM_AES_SM4, "provider=libhsm_provider", hsm_cipher_gcmsm4_cipher_functions },
    { HSM_PROVIDER_CCM_AES_128, "provider=libhsm_provider", hsm_cipher_ccm128_cipher_functions },
    { HSM_PROVIDER_CCM_AES_192, "provider=libhsm_provider", hsm_cipher_ccm192_cipher_functions },
    { HSM_PROVIDER_CCM_AES_256, "provider=libhsm_provider", hsm_cipher_ccm256_cipher_functions },
    { HSM_PROVIDER_CCM_AES_SM4, "provider=libhsm_provider", hsm_cipher_ccmsm4_cipher_functions },
    { HSM_PROVIDER_CIPHER_ECB_AES_128, "provider=libhsm_provider", hsm_cipher_ecb_cipher_functions },
    { HSM_PROVIDER_CIPHER_ECB_AES_192, "provider=libhsm_provider", hsm_cipher_ecb_cipher_functions },
    { HSM_PROVIDER_CIPHER_ECB_AES_256, "provider=libhsm_provider", hsm_cipher_ecb_cipher_functions },
    { HSM_PROVIDER_CIPHER_CBC_AES_128, "provider=libhsm_provider", hsm_cipher_cbc_cipher_functions },
    { HSM_PROVIDER_CIPHER_CBC_AES_192, "provider=libhsm_provider", hsm_cipher_cbc_cipher_functions },
    { HSM_PROVIDER_CIPHER_CBC_AES_256, "provider=libhsm_provider", hsm_cipher_cbc_cipher_functions },
    { HSM_PROVIDER_CIPHER_CTR_AES_128, "provider=libhsm_provider", hsm_cipher_ctr_cipher_functions },
    { HSM_PROVIDER_CIPHER_CTR_AES_192, "provider=libhsm_provider", hsm_cipher_ctr_cipher_functions },
    { HSM_PROVIDER_CIPHER_CTR_AES_256, "provider=libhsm_provider", hsm_cipher_ctr_cipher_functions },
    { HSM_PROVIDER_CIPHER_CFB_AES_128, "provider=libhsm_provider", hsm_cipher_cfb_cipher_functions },
    { HSM_PROVIDER_CIPHER_CFB_AES_192, "provider=libhsm_provider", hsm_cipher_cfb_cipher_functions },
    { HSM_PROVIDER_CIPHER_CFB_AES_256, "provider=libhsm_provider", hsm_cipher_cfb_cipher_functions },
    { HSM_PROVIDER_CIPHER_OFB_AES_128, "provider=libhsm_provider", hsm_cipher_ofb_cipher_functions },
    { HSM_PROVIDER_CIPHER_OFB_AES_192, "provider=libhsm_provider", hsm_cipher_ofb_cipher_functions },
    { HSM_PROVIDER_CIPHER_OFB_AES_256, "provider=libhsm_provider", hsm_cipher_ofb_cipher_functions },
    { HSM_PROVIDER_CIPHER_XTS_AES_128, "provider=libhsm_provider", hsm_cipher_xts_cipher_functions },
    { HSM_PROVIDER_CIPHER_XTS_AES_256, "provider=libhsm_provider", hsm_cipher_xts_cipher_functions },
    { HSM_PROVIDER_CIPHER_CBC_SM4, "provider=libhsm_provider", hsm_cipher_cbcsm4_cipher_functions },
    { HSM_PROVIDER_CIPHER_ECB_SM4, "provider=libhsm_provider", hsm_cipher_ecbsm4_cipher_functions },
    { HSM_PROVIDER_CIPHER_CTR_SM4, "provider=libhsm_provider", hsm_cipher_ctrsm4_cipher_functions },
    { HSM_PROVIDER_CIPHER_CFB_SM4, "provider=libhsm_provider", hsm_cipher_cfbsm4_cipher_functions },
    { HSM_PROVIDER_CIPHER_OFB_SM4, "provider=libhsm_provider", hsm_cipher_ofbsm4_cipher_functions },
    { HSM_PROVIDER_CIPHER_XTS_SM4, "provider=libhsm_provider", hsm_cipher_xtssm4_cipher_functions },
    {NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_macs[] = {{NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_kdfs[] = {{NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_rands[] = {{NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_keymgmt[] = {
    { HSM_PROVIDER_HMAC_SHA224, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SHA256, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SHA384, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SHA512, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SHA3_224, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SHA3_256, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SHA3_384, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SHA3_512, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_HMAC_SM3, "provider=libhsm_provider", ossl_mac_legacy_keymgmt_functions },
    { HSM_PROVIDER_CMAC_AES_128, "provider=libhsm_provider", ossl_cmac_legacy_keymgmt_functions },
    { HSM_PROVIDER_CMAC_AES_192, "provider=libhsm_provider", ossl_cmac_legacy_keymgmt_functions },
    { HSM_PROVIDER_CMAC_AES_256, "provider=libhsm_provider", ossl_cmac_legacy_keymgmt_functions },
    { HSM_PROVIDER_CMAC_AES_SM4, "provider=libhsm_provider", ossl_cmac_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECC_ECDSA_P256, "provider=libhsm_provider", ossl_ecc_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECC_ECDSA_P384, "provider=libhsm_provider", ossl_ecc_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECC_ECDSA_P521, "provider=libhsm_provider", ossl_ecc_legacy_keymgmt_functions },
    { HSM_PROVIDER_EDDSA_ED25519, "provider=libhsm_provider", ossl_ecx_legacy_keymgmt_functions },
    { HSM_PROVIDER_EDDSA_ED448, "provider=libhsm_provider", ossl_ecx_legacy_keymgmt_functions },
    { HSM_PROVIDER_RSA, "provider=libhsm_provider", ossl_rsa_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECX_X25519, "provider=libhsm_provider", ossl_ecx_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECX_X448, "provider=libhsm_provider", ossl_ecx_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECC_ECDH_P256, "provider=libhsm_provider", ossl_ecc_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECC_ECDH_P384, "provider=libhsm_provider", ossl_ecc_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECC_ECDH_P521, "provider=libhsm_provider", ossl_ecc_legacy_keymgmt_functions },
    { HSM_PROVIDER_ECC_SM2, "provider=libhsm_provider", ossl_sm2_legacy_keymgmt_functions },
    {NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_keyexch[] = {
    { HSM_PROVIDER_ECX_X25519, "provider=libhsm_provider", ossl_x25519_keyexch_functions },
    { HSM_PROVIDER_ECX_X448, "provider=libhsm_provider", ossl_x448_keyexch_functions },
    { HSM_PROVIDER_ECC_ECDH_P256, "provider=libhsm_provider", ossl_ecdh_keyexch_functions },
    { HSM_PROVIDER_ECC_ECDH_P384, "provider=libhsm_provider", ossl_ecdh_keyexch_functions },
    { HSM_PROVIDER_ECC_ECDH_P521, "provider=libhsm_provider", ossl_ecdh_keyexch_functions },
    { HSM_PROVIDER_ECC_SM2, "provider=libhsm_provider", ossl_sm2_keyexch_functions },
    {NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_signature[] = {
    { HSM_PROVIDER_HMAC_SHA224, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SHA256, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SHA384, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SHA512, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SHA3_224, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SHA3_256, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SHA3_384, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SHA3_512, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_HMAC_SM3, "provider=libhsm_provider", ossl_mac_legacy_hmac_signature_functions },
    { HSM_PROVIDER_CMAC_AES_128, "provider=libhsm_provider", ossl_mac_legacy_cmac_signature_functions },
    { HSM_PROVIDER_CMAC_AES_192, "provider=libhsm_provider", ossl_mac_legacy_cmac_signature_functions },
    { HSM_PROVIDER_CMAC_AES_256, "provider=libhsm_provider", ossl_mac_legacy_cmac_signature_functions },
    { HSM_PROVIDER_CMAC_AES_SM4, "provider=libhsm_provider", ossl_mac_legacy_cmac_signature_functions },
    { HSM_PROVIDER_ECC_ECDSA_P256, "provider=libhsm_provider", ossl_ecdsa_signature_functions },
    { HSM_PROVIDER_ECC_ECDSA_P384, "provider=libhsm_provider", ossl_ecdsa_signature_functions },
    { HSM_PROVIDER_ECC_ECDSA_P521, "provider=libhsm_provider", ossl_ecdsa_signature_functions },
    { HSM_PROVIDER_EDDSA_ED25519, "provider=libhsm_provider", ossl_eddsa_signature_functions },
    { HSM_PROVIDER_EDDSA_ED448, "provider=libhsm_provider", ossl_eddsa_signature_functions },
    { HSM_PROVIDER_RSA, "provider=libhsm_provider", ossl_rsa_signature_functions },
    { HSM_PROVIDER_ECC_SM2, "provider=libhsm_provider", ossl_sm2_signature_functions },
    {NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_asym_cipher[] = {
    { HSM_PROVIDER_RSA, "provider=libhsm_provider", ossl_rsa_asym_cipher_functions },
    { HSM_PROVIDER_ECC_SM2, "provider=libhsm_provider", ossl_sm2_asym_cipher_functions },
    {NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_asym_kem[] = {{NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_encoder[] = {{NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_decoder[] = {{NULL, NULL, NULL}};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_ALGORITHM hsm_provider_store[] = {{NULL, NULL, NULL}};

static const OSSL_ALGORITHM *hsm_provider_query(void *provctx,
                                                 int operation_id,
                                                 int *no_cache) {
    *no_cache = 0;

    switch (operation_id) {
    case OSSL_OP_DIGEST:
        return hsm_provider_digests;
    case OSSL_OP_CIPHER:
        return hsm_provider_ciphers;
    case OSSL_OP_MAC:
        return hsm_provider_macs;
    case OSSL_OP_KDF:
        return hsm_provider_kdfs;
    case OSSL_OP_RAND:
        return hsm_provider_rands;
    case OSSL_OP_KEYMGMT:
        return hsm_provider_keymgmt;
    case OSSL_OP_KEYEXCH:
        return hsm_provider_keyexch;
    case OSSL_OP_SIGNATURE:
        return hsm_provider_signature;
    case OSSL_OP_ASYM_CIPHER:
        return hsm_provider_asym_cipher;
    case OSSL_OP_KEM:
        return hsm_provider_asym_kem;
    case OSSL_OP_ENCODER:
        return hsm_provider_encoder;
    case OSSL_OP_DECODER:
        return hsm_provider_decoder;
    case OSSL_OP_STORE:
        return hsm_provider_store;
    default:
        return NULL;
    }
}

static OSSL_FUNC_provider_get_params_fn hsm_provider_get_params;
/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get params
 *
 * @param[in] provctx: The context of new provider
 * @param[in] params: The input params
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int hsm_provider_get_params(void *provctx, OSSL_PARAM params[]) {
    OSSL_PARAM *p;

    p = OSSL_PARAM_locate(params, OSSL_PROV_PARAM_NAME);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_utf8_ptr(p, "OpenSSL HSM Provider"))
        return 0;
    p = OSSL_PARAM_locate(params, OSSL_PROV_PARAM_VERSION);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_utf8_ptr(p, HSM_OPENSSL_VERSION_STR))
        return 0;
    p = OSSL_PARAM_locate(params, OSSL_PROV_PARAM_BUILDINFO);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_utf8_ptr(p, HSM_OPENSSL_FULL_VERSION_STR))
        return 0;
    p = OSSL_PARAM_locate(params, OSSL_PROV_PARAM_STATUS);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (p != NULL && !OSSL_PARAM_set_int(p, 1))
        return 0;
    return 1;
}

static OSSL_FUNC_provider_gettable_params_fn hsm_provider_gettable_params;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const OSSL_PARAM hsm_provider_param_types[] = {
    OSSL_PARAM_DEFN(OSSL_PROV_PARAM_NAME, OSSL_PARAM_UTF8_PTR, NULL, 0),
    OSSL_PARAM_DEFN(OSSL_PROV_PARAM_VERSION, OSSL_PARAM_UTF8_PTR, NULL, 0),
    OSSL_PARAM_DEFN(OSSL_PROV_PARAM_BUILDINFO, OSSL_PARAM_UTF8_PTR, NULL, 0),
    OSSL_PARAM_DEFN(OSSL_PROV_PARAM_STATUS, OSSL_PARAM_INTEGER, NULL, 0),
    OSSL_PARAM_END
};

static const OSSL_PARAM *hsm_provider_gettable_params(void *provctx) {
    return hsm_provider_param_types;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static OSSL_FUNC_core_get_libctx_fn *c_get_libctx = NULL;


/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Provider teardown
 *
 * @param[in] provctx: The context of new provider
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
 //coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static void hsm_provider_teardown(void *provctx)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_PROVIDER_CTX *ctx = (HSM_PROVIDER_CTX *)provctx;
    OPENSSL_free(ctx);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static OSSL_DISPATCH hsm_provider_dispatch_table[] = {
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_PROVIDER_TEARDOWN, (void (*)(void))hsm_provider_teardown},
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_PROVIDER_GETTABLE_PARAMS, (void (*)(void))hsm_provider_gettable_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_PROVIDER_GET_PARAMS, (void (*)(void))hsm_provider_get_params },
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    { OSSL_FUNC_PROVIDER_QUERY_OPERATION, (void (*)(void))hsm_provider_query },
    { 0, NULL }
};

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Provider init
 *
 * @param[in] handle: The core handle
 * @param[in] in: Dispatch input data
 * @param[out] out: Dispatch output data
 * @param[in] provctx: The context of new provider
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int OSSL_provider_init(const OSSL_CORE_HANDLE *handle,
                       const OSSL_DISPATCH *in,
                       const OSSL_DISPATCH **out,
                       void **provctx)
{
    for (; in->function_id != 0; in++) {
        switch (in->function_id) {
        case OSSL_FUNC_CORE_GET_LIBCTX:
            c_get_libctx = OSSL_FUNC_core_get_libctx(in);
            break;
        default:
            //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
            break;
        }
    }

    if (c_get_libctx == NULL) {
        Log_Error("[%s:%d] Failed to get core_get_libctx\n", __func__, __LINE__);
        return 0;
    }

    //coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    HSM_PROVIDER_CTX *ctx = OPENSSL_zalloc(sizeof(*ctx));
    if (ctx == NULL) {
        Log_Error("[%s:%d] Failed to allocate HSM_PROVIDER_CTX\n", __func__, __LINE__);
        return 0;
    }

    ctx->core_handle = handle;
    ctx->libctx = (OSSL_LIB_CTX *)c_get_libctx(handle);

    *provctx = ctx;
    *out = hsm_provider_dispatch_table;

    return 1;
}
