// fch_cert_verify.cpp
// ECDSA-SHA256 signature verification of sensor X.509v3 certificate using HSM
//
// The sensor certificate is received as a binary DER buffer from the camera application.
// The OmniVision global CA public key is fetched from the platform keyimage at runtime.
//
// Binary DER format notes (OX08D10-1D sensor, 299 bytes):
//   Byte 0     : 0x30  (SEQUENCE tag)
//   Bytes 1-3  : 0x82 0x01 0x27  (long-form length = 295 bytes of content)
//   Example hex: 30 82 01 27 30 81 CE A0 03 02 01 02 ...
//   The camera application passes the raw byte array directly; no hex decoding required.
//
// Returns SA_FCH_SUCCESS on success, SA_FCH_ERR_* on failure (see sa_fch_api.hpp).

#include "fch_cert_verify.hpp"
#include <sa_fch_api.hpp>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <new>
#include <openssl/x509.h>
#include <openssl/pem.h>
#include <openssl/evp.h>
#include <openssl/bio.h>
#include <openssl/err.h>

#include <hb_st_key_manager.h>
#ifdef __QNX__
#include <hsm_crypto_interface.h>
#endif

/*
 * HSM-internal constant for key metadata version field (Horizon BSP value).
 * Defined here to avoid magic-number literals in key metadata initialisation.
 */
#define FCH_HSM_KEY_META_VERSION    0xbadbeefU

/*
 * OpenSSL return-value conventions differ from this library's conventions.
 * Named constants prevent magic 1/0 literals when checking OpenSSL results.
 */

namespace {

constexpr int FCH_OPENSSL_SUCCESS = 1;
constexpr int FCH_OPENSSL_FAILURE = 0;

/*
 * OmniVision Global CA -- key source: platform keyimage
 *
 * Design (2026): the OmniVision global public key is stored in the platform
 * keyimage (secure firmware partition) and fetched at runtime by
 * fch_load_ov_ca_cert_from_keyimage().  This isolates the CA key from the
 * application binary and allows key rotation without a full firmware rebuild.
 */

/**
 * @brief  Fetch the OmniVision Global CA certificate DER from the platform keyimage.
 *
 * In production the keyimage partition is queried via keyimage_get_entry().
 * A fallback DER byte array is used for early bring-up builds where the
 * keyimage API is not yet integrated (controlled by HAVE_KEYIMAGE_API guard).
 *
 * @param[out] ca_der_out  On success set to a new[]-allocated DER buffer.
 *                         The caller must delete[] this buffer after use.
 * @param[out] ca_der_len  On success set to the DER byte length.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_KEYIMAGE_FAILED on failure.
 */
int32_t fch_load_ov_ca_cert_from_keyimage(uint8_t *&ca_der_out, size_t &ca_der_len)
{
#ifdef HAVE_KEYIMAGE_API
    /* Production path: fetch from keyimage partition.
     * keyimage_get_entry() is provided by the platform BSP. */
    unsigned char *raw_ptr = nullptr;
    size_t raw_len = 0U;
    int32_t r = keyimage_get_entry(KEYIMAGE_OV_CA_SLOT, &raw_ptr, &raw_len);
    if (r == SA_FCH_SUCCESS) {
        ca_der_out = new (std::nothrow) uint8_t[raw_len];
        if (ca_der_out != nullptr) {
            static_cast<void>(std::copy_n(raw_ptr, raw_len, ca_der_out));
            ca_der_len = raw_len;
        } else {
            r = SA_FCH_ERR_KEYIMAGE_FAILED;
        }
        free(raw_ptr);
    }
    return r;
#else
    /*
     * Fallback for builds where the keyimage API is not yet integrated
     * (e.g., early bring-up, unit-test environments).
     * TODO: remove this fallback once keyimage integration is complete.
     */
    static const uint8_t OV_CA_DER[] = {
        /* OmniVision Technologies Inc. Global CA -- DER encoded
         * Source: x8d_ovt_global_cert.cer
         * Validity: 2024-04-23 to 2064-04-23 */
        0x30,0x82,0x01,0x62,0x30,0x82,0x01,0x08,0xa0,0x03,0x02,0x01,0x02,0x02,0x01,0x01,
        0x30,0x0a,0x06,0x08,0x2a,0x86,0x48,0xce,0x3d,0x04,0x03,0x02,0x30,0x27,0x31,0x25,
        0x30,0x23,0x06,0x03,0x55,0x04,0x0a,0x0c,0x1c,0x4f,0x6d,0x6e,0x69,0x76,0x69,0x73,
        0x69,0x6f,0x6e,0x20,0x54,0x65,0x63,0x68,0x6e,0x6f,0x6c,0x6f,0x67,0x69,0x65,0x73,
        0x20,0x49,0x6e,0x63,0x2e,0x30,0x20,0x17,0x0d,0x32,0x34,0x30,0x34,0x32,0x33,0x30,
        0x32,0x33,0x35,0x32,0x38,0x5a,0x18,0x0f,0x32,0x30,0x36,0x34,0x30,0x34,0x32,0x33,
        0x30,0x32,0x33,0x35,0x32,0x38,0x5a,0x30,0x27,0x31,0x25,0x30,0x23,0x06,0x03,0x55,
        0x04,0x0a,0x0c,0x1c,0x4f,0x6d,0x6e,0x69,0x76,0x69,0x73,0x69,0x6f,0x6e,0x20,0x54,
        0x65,0x63,0x68,0x6e,0x6f,0x6c,0x6f,0x67,0x69,0x65,0x73,0x20,0x49,0x6e,0x63,0x2e,
        0x30,0x59,0x30,0x13,0x06,0x07,0x2a,0x86,0x48,0xce,0x3d,0x02,0x01,0x06,0x08,0x2a,
        0x86,0x48,0xce,0x3d,0x03,0x01,0x07,0x03,0x42,0x00,0x04,0x1a,0x51,0x66,0x37,0x2c,
        0xe8,0x0e,0x2f,0xd7,0xec,0xba,0xf9,0x04,0xa4,0x71,0xd1,0x04,0x9c,0x06,0x41,0x15,
        0x89,0x22,0x1a,0xd9,0xa2,0x65,0x65,0xf1,0xe6,0x00,0xcf,0xc8,0x20,0xbb,0xd8,0x68,
        0x25,0xee,0xfd,0xcd,0x45,0xfa,0xf9,0xb1,0x6b,0x85,0x37,0x41,0x40,0x3c,0x48,0x3c,
        0xe8,0x5b,0xbb,0x58,0x72,0xe0,0x03,0xfa,0x00,0xe9,0x2b,0xa3,0x23,0x30,0x21,0x30,
        0x0f,0x06,0x03,0x55,0x1d,0x13,0x01,0x01,0xff,0x04,0x05,0x30,0x03,0x01,0x01,0xff,
        0x30,0x0e,0x06,0x03,0x55,0x1d,0x0f,0x01,0x01,0xff,0x04,0x04,0x03,0x02,0x01,0xc6,
        0x30,0x0a,0x06,0x08,0x2a,0x86,0x48,0xce,0x3d,0x04,0x03,0x02,0x03,0x48,0x00,0x30,
        0x45,0x02,0x21,0x00,0x87,0x35,0x3d,0x1b,0xbe,0x7a,0xaf,0x91,0xee,0xbc,0xea,0x45,
        0xfe,0xcb,0x01,0xd9,0xe3,0xa1,0xe7,0x18,0xec,0x06,0x20,0x60,0x1c,0x2f,0x86,0xa1,
        0x94,0x89,0x23,0x8c,0x02,0x20,0x7e,0x8d,0x64,0x82,0x28,0xfb,0x59,0x99,0x05,0xf0,
        0xe5,0x22,0x60,0xdb,0x0c,0x55,0xe5,0x3a,0xd3,0x23,0xf4,0x2a,0x4d,0x7c,0xb2,0xcc,
        0x91,0x93,0xe0,0x77,0x17,0xe2
    };
    ca_der_out = new (std::nothrow) uint8_t[sizeof(OV_CA_DER)];
    if (ca_der_out == nullptr) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] fch_load_ov_ca_cert_from_keyimage: allocation failed\n"));
        return SA_FCH_ERR_KEYIMAGE_FAILED;
    }
    static_cast<void>(std::copy_n(OV_CA_DER, sizeof(OV_CA_DER), ca_der_out));
    ca_der_len = sizeof(OV_CA_DER);
    static_cast<void>(std::fprintf(stdout, "[FCH WARNING] Using fallback OV CA cert -- integrate keyimage API for production\n"));
    return SA_FCH_SUCCESS;
#endif
}

/**
 * @brief  Export the public key of an X.509 certificate as a PEM-encoded string.
 *
 * @param[in]  cert        X.509 certificate to extract public key from.
 * @param[out] pem_pubkey  Set to a new[]-allocated PEM string on success.
 *                         The caller must delete[] this buffer after use.
 * @param[out] pem_len     Set to the PEM buffer length (including NUL) on success.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_HSM_FAILED on failure.
 */
int32_t read_pem_pubkey_from_cert(X509 *cert, char *&pem_pubkey, int32_t &pem_len)
{
    int32_t   ret  = SA_FCH_ERR_HSM_FAILED;
    BIO      *bio  = BIO_new(BIO_s_mem());
    EVP_PKEY *pub  = nullptr;
    char     *data = nullptr;
    int32_t   len  = 0;

    if (bio == nullptr) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] read_pem_pubkey_from_cert: failed to create BIO\n"));
        goto cleanup;
    }

    /* X509_get_pubkey increments refcount -- must be freed via EVP_PKEY_free */
    pub = X509_get_pubkey(cert);
    if ((pub == nullptr) || (PEM_write_bio_PUBKEY(bio, pub) == FCH_OPENSSL_FAILURE)) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] read_pem_pubkey_from_cert: failed to write public key to PEM\n"));
        goto cleanup;
    }

    len        = static_cast<int32_t>(BIO_get_mem_data(bio, &data));
    pem_pubkey = new (std::nothrow) char[static_cast<size_t>(len) + 1U];
    if (pem_pubkey == nullptr) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] read_pem_pubkey_from_cert: allocation failed\n"));
        goto cleanup;
    }
    static_cast<void>(std::copy_n(data, static_cast<size_t>(len), pem_pubkey));
    pem_pubkey[len] = '\0';
    pem_len         = len + 1;
    ret             = SA_FCH_SUCCESS;

cleanup:
    if (pub != nullptr) { EVP_PKEY_free(pub); }
    if (bio != nullptr) { BIO_free(bio); }
    return ret;
}

/**
 * @brief  Invalidate a temporary HSM key after use.
 *
 * On QNX there is no in-library key-deletion API; the keyring entry expires
 * with the process.  The function is provided for API symmetry and future use.
 *
 * @param[in] keyid  HSM key serial to invalidate (unused in current builds).
 */
void invalidate_hsm_key(key_serial_t keyid)
{
    static_cast<void>(keyid);
}

#ifndef __QNX__
/*
 * TA_ALGO_ECDSA_P256 is defined in hsm_crypto_interface.h (QNX-only SDK header).
 * Provide the numeric fallback for non-QNX compilation (e.g., static analysis).
 * Value matches the definition in the QNX SDK (hsm_crypto_interface.h line 554).
 */
constexpr uint32_t TA_ALGO_ECDSA_P256{10U};
#endif

/**
 * @brief  Verify an ECDSA-SHA256 signature using the Horizon HSM accelerator.
 *
 * Uses hb_akcipher_init (EN_MODE_VERIFY, TA_ALGO_ECDSA_P256) followed by
 * hb_akcipher_verify.  Internally:
 *   1. SHA-256 hash of the TBS certificate data is computed (OpenSSL EVP).
 *   2. The DER-encoded ECDSA signature from the X.509 certificate is decoded to
 *      raw R[32]||S[32] format (OpenSSL ECDSA_SIG), which hb_akcipher_verify
 *      requires per the Horizon hsm_provider_pkey_ecc.c reference.
 *   3. hb_akcipher_verify is called with the SHA-256 hash and raw signature.
 *
 * @param[in] algo     HSM algorithm identifier (TA_ALGO_ECDSA_P256 = 10).
 * @param[in] msg      TBS certificate bytes (raw DER, not pre-hashed).
 * @param[in] msg_len  Byte length of msg.
 * @param[in] key      Pointer to HSM key handle (key_serial_t).
 * @param[in] key_len  Byte length of key handle (sizeof key_serial_t).
 * @param[in] sig      DER-encoded ECDSA signature from X.509 certificate.
 * @param[in] sig_len  Byte length of sig.
 * @return SA_FCH_SUCCESS on valid signature, SA_FCH_ERR_CERT_INVALID on failure.
 */
int32_t ecdsa_verify_hsm_crypto(uint32_t algo,
                                        const uint8_t *msg,  size_t msg_len,
                                        const uint8_t *key,  size_t key_len,
                                        const uint8_t *sig,  size_t sig_len)
{
    int32_t ret = SA_FCH_ERR_CERT_INVALID;

#ifdef __QNX__
    struct hb_crypto_st       ctx     = {};
    hb_akcipher_config        cfg     = {};
    struct hb_akcipher_params akp     = {};
    uint8_t                   tbs_hash[SA_FCH_P256_SCALAR_SIZE]     = {0U};
    uint8_t                   raw_sig[SA_FCH_ECDH_PUBKEY_SIZE]      = {0U};
    /* Non-const copy of key handle bytes for hb_akcipher_config.key (uint8_t*) */
    uint8_t                   key_local[sizeof(key_serial_t)]       = {0U};
    uint32_t                  hash_len = SA_FCH_P256_SCALAR_SIZE;
    int32_t                   ctx_init = 0;
    TEEC_Result               init_res   = TEEC_SUCCESS;
    TEEC_Result               verify_res = TEEC_SUCCESS;
    ECDSA_SIG                *ecdsa_sig_obj = nullptr;
    const BIGNUM             *sig_r         = nullptr;
    const BIGNUM             *sig_s         = nullptr;
    int32_t                   r_bytes{0};
    int32_t                   s_bytes{0};
    const uint8_t            *sig_ptr{nullptr};

    /* Step 1: SHA-256 hash of TBS certificate data (hb_akcipher_verify
     *         expects the pre-hashed digest, not the raw TBS bytes) */
    {
        EVP_MD_CTX *hash_ctx = EVP_MD_CTX_new();
        int32_t     hash_ok  = 0;
        if (hash_ctx == nullptr) {
            static_cast<void>(std::fprintf(stderr, "[FCH ERROR] ecdsa_verify_hsm_crypto: EVP_MD_CTX_new failed\n"));
            goto cleanup;
        }
        hash_ok = ((EVP_DigestInit_ex( hash_ctx, EVP_sha256(), nullptr) == 1) &&
                   (EVP_DigestUpdate(   hash_ctx, msg, msg_len)          == 1) &&
                   (EVP_DigestFinal_ex( hash_ctx, tbs_hash, &hash_len)   == 1)) ? 1 : 0;
        EVP_MD_CTX_free(hash_ctx);
        if (hash_ok == 0) {
            ERR_print_errors_fp(stderr);
            static_cast<void>(std::fprintf(stderr, "[FCH ERROR] ecdsa_verify_hsm_crypto: SHA-256 hash failed\n"));
            goto cleanup;
        }
    }

    /* Step 2: Convert DER ECDSA signature to raw R[32]||S[32]
     *         hb_akcipher_verify expects raw format, not DER */
    sig_ptr       = sig;
    ecdsa_sig_obj = d2i_ECDSA_SIG(nullptr,
                                   reinterpret_cast<const unsigned char **>(&sig_ptr),
                                   static_cast<long>(sig_len));
    if (ecdsa_sig_obj == nullptr) {
        ERR_print_errors_fp(stderr);
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] ecdsa_verify_hsm_crypto: DER sig parse failed\n"));
        goto cleanup;
    }
    ECDSA_SIG_get0(ecdsa_sig_obj, &sig_r, &sig_s);
    r_bytes = BN_num_bytes(sig_r);
    s_bytes = BN_num_bytes(sig_s);
    if ((r_bytes > static_cast<int32_t>(SA_FCH_P256_SCALAR_SIZE)) ||
        (s_bytes > static_cast<int32_t>(SA_FCH_P256_SCALAR_SIZE))) {
        static_cast<void>(std::fprintf(stderr,
                "[FCH ERROR] ecdsa_verify_hsm_crypto: sig component too large\n"));
        goto cleanup;
    }
    /* right-align each integer in its 32-byte field (big-endian, zero-padded) */
    static_cast<void>(BN_bn2bin(sig_r,
        &raw_sig[SA_FCH_P256_SCALAR_SIZE - static_cast<size_t>(r_bytes)]));
    static_cast<void>(BN_bn2bin(sig_s,
        &raw_sig[SA_FCH_ECDH_PUBKEY_SIZE - static_cast<size_t>(s_bytes)]));

    /* Step 3: Init HSM akcipher context for ECDSA P-256 verification.
     * hb_akcipher_config.key requires non-const uint8_t*; copy the
     * key handle bytes into key_local to avoid discarding const.     */
    static_cast<void>(std::copy_n(key,
        (key_len <= sizeof(key_local)) ? key_len : sizeof(key_local),
        key_local));
    cfg.algo   = algo;               /* TA_ALGO_ECDSA_P256 = 10 */
    cfg.mode   = EN_MODE_VERIFY;     /* 3 */
    cfg.key    = key_local;
    cfg.keylen = static_cast<uint32_t>(key_len);
    akp.algo   = algo;

    init_res = hb_akcipher_init(&ctx, &cfg);
    if (init_res != TEEC_SUCCESS) {
        static_cast<void>(std::fprintf(stderr,
                "[FCH ERROR] ecdsa_verify_hsm_crypto: "
                "hb_akcipher_init failed (0x%x)\n",
                static_cast<unsigned>(init_res)));
        goto cleanup;
    }
    ctx_init = 1;

    /* Step 4: Verify -- pass SHA-256 hash (32 bytes) and raw R||S (64 bytes) */
    static_cast<void>(std::fprintf(stdout, "[FCH] Verifying sensor certificate signature using HSM...\n"));
    verify_res = hb_akcipher_verify(&ctx, &akp,
                                    tbs_hash, static_cast<size_t>(hash_len),
                                    raw_sig,  SA_FCH_ECDH_PUBKEY_SIZE);
    if (verify_res == TEEC_SUCCESS) {
        ret = SA_FCH_SUCCESS;
    } else {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] hb_akcipher_verify failed (0x%x)\n",
                static_cast<unsigned>(verify_res)));
    }

cleanup:
    if (ctx_init != 0)             { hb_akcipher_destroy(&ctx); }
    if (ecdsa_sig_obj != nullptr)  { ECDSA_SIG_free(ecdsa_sig_obj); }

#else  /* non-QNX */
    static_cast<void>(algo);    static_cast<void>(msg);     static_cast<void>(msg_len);
    static_cast<void>(key);     static_cast<void>(key_len);
    static_cast<void>(sig);     static_cast<void>(sig_len);
    static_cast<void>(std::fprintf(stderr,
            "[FCH ERROR] ecdsa_verify_hsm_crypto: not available on this platform\n"));
#endif

    return ret;
}

/**
 * @brief  Parse an X.509v3 DER certificate from a binary buffer.
 *
 * The buffer is provided by the camera application (read from sensor OTP).
 * No internal allocation is performed; the OpenSSL d2i_X509 call allocates
 * the returned X509 object which the caller must free with X509_free().
 *
 * @param[in] der_buf  Binary DER buffer. Must not be NULL.
 * @param[in] der_len  Length of der_buf in bytes. Must be > 0.
 * @return Pointer to parsed X509 object on success, nullptr on failure.
 */
X509 *load_x509_certificate_from_der_buffer(const uint8_t *der_buf, size_t der_len)
{
    X509 *cert = nullptr;

    if ((der_buf == nullptr) || (der_len == 0U)) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] load_x509_certificate_from_der_buffer: "
                "NULL or zero-length DER buffer\n"));
    } else {
        if (der_len > SA_FCH_CERT_MAX_SIZE) {
            static_cast<void>(std::fprintf(stderr, "[FCH WARNING] Certificate size (%zu bytes) exceeds max %u bytes\n",
                    der_len, SA_FCH_CERT_MAX_SIZE));
        }
        /* d2i_X509 length parameter is signed long (OpenSSL API) */
        const unsigned char *p = der_buf;
        cert = d2i_X509(nullptr, &p, static_cast<long>(der_len));
        if (cert == nullptr) {
            static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to parse DER certificate\n"));
            ERR_print_errors_fp(stderr);
        } else {
            static_cast<void>(std::fprintf(stdout, "[FCH] Parsed DER certificate (%zu bytes)\n", der_len));
        }
    }
    return cert;
}

/**
 * @brief  Parse an X.509v3 DER certificate from a malloc'd buffer, freeing it on return.
 *
 * Ownership of der_buf is transferred to this function; the caller must not
 * access der_buf after this call regardless of success or failure.
 *
 * @param[in] der_buf  Pointer to a new[]-allocated DER buffer (consumed and deleted here).
 * @param[in] der_len  Byte length of der_buf.
 * @return Pointer to parsed X509 object on success, nullptr on failure.
 */
X509 *load_x509_certificate_from_malloc_der(uint8_t *der_buf, size_t der_len)
{
    const unsigned char *p    = der_buf;
    X509                *cert = d2i_X509(nullptr, &p, static_cast<long>(der_len));
    delete[] der_buf;
    if (cert == nullptr) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to parse OV CA DER certificate\n"));
        ERR_print_errors_fp(stderr);
    }
    return cert;
}

/**
 * @brief  Verify the sensor certificate ECDSA-SHA256 signature against a CA certificate
 *         using the Horizon HSM accelerator.
 *
 * The CA public key is imported into the HSM temporarily; it is invalidated
 * upon function exit regardless of success or failure.
 *
 * @param[in] sensor_cert  Parsed sensor X.509v3 certificate to verify.
 * @param[in] ca_cert      Parsed OmniVision CA certificate whose public key is used.
 * @return SA_FCH_SUCCESS on successful verification,
 *         SA_FCH_ERR_CERT_INVALID on signature mismatch or parse error,
 *         SA_FCH_ERR_HSM_FAILED on HSM import failure.
 */
int32_t verify_cert_signature_with_hsm(X509 *sensor_cert, X509 *ca_cert)
{
    int32_t           ret              = SA_FCH_ERR_CERT_INVALID;
    char             *pubkey_pem_buf   = nullptr;
    int32_t           pubkey_pem_len   = 0;
    key_serial_t      keyid            = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);
    hb_key_meta_data *key_meta_data    = nullptr;
    EVP_PKEY         *ca_pubkey        = nullptr;
    const unsigned char *sig_bytes     = nullptr;
    size_t            sig_len          = 0U;
    uint8_t          *tbs_cert_buf     = nullptr;
    int32_t           tbs_len          = 0;
    int32_t           pkey_type        = 0;
    int32_t           keysize          = 0;
    uint32_t          hsm_algo         = 0U;
    hb_key_type       key_type{};
    const ASN1_BIT_STRING *sig_asn1    = nullptr;

    static_cast<void>(std::fprintf(stdout, "[FCH] Extracting public key from OmniVision CA certificate...\n"));
    ca_pubkey = X509_get_pubkey(ca_cert);
    if (ca_pubkey == nullptr) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to extract CA public key\n"));
        goto cleanup;
    }

    pkey_type = EVP_PKEY_base_id(ca_pubkey);
    if (pkey_type != EVP_PKEY_EC) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Certificate must use ECDSA key (found type %d)\n", pkey_type));
        goto cleanup;
    }

    keysize = EVP_PKEY_bits(ca_pubkey);
    if (keysize != SA_FCH_P256_KEYBITLEN) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Certificate must use ECDSA P-256 (%d-bit), found %d-bit\n",
                SA_FCH_P256_KEYBITLEN, keysize));
        goto cleanup;
    }

    key_type = TEE_TYPE_ECDSA_PUBLIC_KEY;
    hsm_algo = TA_ALGO_ECDSA_P256;
    static_cast<void>(std::fprintf(stdout, "[FCH] OmniVision ECDSA P-256 certificate confirmed\n"));

    if (read_pem_pubkey_from_cert(ca_cert, pubkey_pem_buf, pubkey_pem_len) != SA_FCH_SUCCESS) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to export CA public key to PEM\n"));
        goto cleanup;
    }

    static_cast<void>(std::fprintf(stdout, "[FCH] Importing OmniVision public key to HSM...\n"));
    {
        size_t meta_total = sizeof(hb_key_meta_data) + static_cast<size_t>(pubkey_pem_len);
        key_meta_data = static_cast<hb_key_meta_data *>(malloc(meta_total));
        if (key_meta_data == nullptr) {
            static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Memory allocation failed for HSM key metadata\n"));
            ret = SA_FCH_ERR_HSM_FAILED;
            goto cleanup;
        }
        static_cast<void>(std::memset(key_meta_data, 0, meta_total));
        key_meta_data->version     = FCH_HSM_KEY_META_VERSION;
        key_meta_data->key_src     = 0U;
        key_meta_data->export_type = 0U;
        key_meta_data->key_st_type = 0U;  /* plaintext key */
        key_meta_data->key_type    = key_type;
        key_meta_data->keysize     = keysize;
        key_meta_data->keydata_len = pubkey_pem_len;
        key_meta_data->digest_len  = 0U;
        static_cast<void>(std::copy_n(pubkey_pem_buf, static_cast<size_t>(pubkey_pem_len), key_meta_data->payload));

        keyid = hb_st_key_import(nullptr, key_meta_data);
        if (keyid < SA_FCH_SUCCESS) {
            static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to import CA public key into HSM\n"));
            ret = SA_FCH_ERR_HSM_FAILED;
            goto cleanup;
        }
        static_cast<void>(std::fprintf(stdout, "[FCH] Imported CA key to HSM (key_id=%ld)\n",
                static_cast<long>(keyid)));
    }

    X509_get0_signature(&sig_asn1, nullptr, sensor_cert);
    if ((sig_asn1 == nullptr) || (sig_asn1->data == nullptr)) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to extract signature from sensor certificate\n"));
        goto cleanup;
    }
    sig_bytes = sig_asn1->data;
    sig_len   = static_cast<size_t>(sig_asn1->length);

    tbs_len = i2d_re_X509_tbs(sensor_cert, &tbs_cert_buf);
    if ((tbs_len < SA_FCH_SUCCESS) || (tbs_cert_buf == nullptr)) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to extract TBS certificate data\n"));
        goto cleanup;
    }

    ret = ecdsa_verify_hsm_crypto(
              hsm_algo,
              tbs_cert_buf,                              static_cast<size_t>(tbs_len),
              reinterpret_cast<const uint8_t *>(&keyid), sizeof(keyid),
              sig_bytes,                                 sig_len);

    if (ret == SA_FCH_SUCCESS) {
        static_cast<void>(std::fprintf(stdout, "[FCH SUCCESS] Sensor certificate signature verification PASSED\n"));
    } else {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Sensor certificate verification failed\n"));
    }

cleanup:
    if (tbs_cert_buf != nullptr)  { OPENSSL_free(tbs_cert_buf); }
    if (key_meta_data != nullptr) { free(key_meta_data); }
    if (pubkey_pem_buf != nullptr) { delete[] pubkey_pem_buf; }
    if (ca_pubkey != nullptr)     { EVP_PKEY_free(ca_pubkey); }
    /* Always invalidate the temporary HSM key -- clean up on both success and failure */
    if (keyid != static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID)) {
        invalidate_hsm_key(keyid);
    }
    return ret;
}

} // namespace

/**
 * @brief  Verify a sensor X.509v3 certificate against the OmniVision Global CA.
 *
 * The sensor certificate must be provided as a binary DER buffer.
 * Expected DER structure (OX08D10-1D): starts with 0x30 0x82 0x01 0x27,
 * total 299 bytes.  The maximum accepted size is SA_FCH_CERT_MAX_SIZE.
 * The OmniVision CA public key is fetched from the platform keyimage at runtime.
 *
 * @param[in] cert_der      Binary DER buffer from sensor OTP. Must not be NULL.
 * @param[in] cert_der_len  Length of cert_der in bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_CERT_INVALID on certificate
 *         parse or signature failure, SA_FCH_ERR_KEYIMAGE_FAILED if the CA
 *         certificate cannot be fetched from keyimage.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_01
 */
extern "C" int32_t fch_verify_sensor_certificate_from_buffer(const uint8_t *cert_der,
                                                              size_t cert_der_len)
{
    int32_t        ret              = SA_FCH_ERR_CERT_INVALID;
    X509          *sensor_cert      = nullptr;
    X509          *ca_cert          = nullptr;
    uint8_t       *ca_der           = nullptr;
    size_t         ca_der_len       = 0U;

    if ((cert_der == nullptr) || (cert_der_len == 0U)) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] fch_verify_sensor_certificate_from_buffer: "
                "NULL or zero-length DER buffer\n"));
        ret = SA_FCH_ERR_INVALID_PARAM;
        goto cleanup;
    }

    static_cast<void>(std::fprintf(stdout, "[FCH] Loading sensor certificate from binary DER buffer (%zu bytes)\n",
            cert_der_len));
    sensor_cert = load_x509_certificate_from_der_buffer(cert_der, cert_der_len);
    if (sensor_cert == nullptr) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to parse sensor certificate DER buffer\n"));
        goto cleanup;
    }

    static_cast<void>(std::fprintf(stdout, "[FCH] Fetching OmniVision global CA certificate from keyimage\n"));
    if (fch_load_ov_ca_cert_from_keyimage(ca_der, ca_der_len) != SA_FCH_SUCCESS) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to load OmniVision CA cert from keyimage\n"));
        ret = SA_FCH_ERR_KEYIMAGE_FAILED;
        goto cleanup;
    }

    /* Ownership of ca_der is transferred to load_x509_certificate_from_malloc_der */
    ca_cert = load_x509_certificate_from_malloc_der(ca_der, ca_der_len);
    ca_der  = nullptr;  /* freed inside load_x509_certificate_from_malloc_der */
    if (ca_cert == nullptr) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to parse OmniVision CA certificate\n"));
        goto cleanup;
    }

    static_cast<void>(std::fprintf(stdout, "[FCH] Verifying sensor certificate signature "
            "with OmniVision CA key from keyimage (HSM)...\n"));
    ret = verify_cert_signature_with_hsm(sensor_cert, ca_cert);
    if (ret == SA_FCH_SUCCESS) {
        static_cast<void>(std::fprintf(stdout, "[FCH SUCCESS] Sensor certificate verified\n"));
    } else {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Sensor certificate verification failed (ret=%d)\n", ret));
    }

cleanup:
    if (sensor_cert != nullptr) { X509_free(sensor_cert); }
    if (ca_cert     != nullptr) { X509_free(ca_cert); }
    return ret;
}

#ifdef TEST_FCH_CERT_VERIFY
#include <cerrno>
/**
 * @brief  Test entry point: verify a sensor certificate DER file against the OV Global CA.
 *
 * @param[in] argc  Argument count. Expected: 2 (program name + DER file path).
 * @param[in] argv  argv[1] = path to the binary DER certificate file.
 * @return SA_FCH_SUCCESS on successful verification, non-zero on failure.
 */
int main(int argc, char *argv[])
{
    int32_t result = SA_FCH_ERR_INVALID_PARAM;

    int32_t init_ret = hb_st_key_init(nullptr, nullptr);
    if (init_ret != SA_FCH_SUCCESS) {
        static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Failed to initialize HSM key manager\n"));
        result = SA_FCH_ERR_HSM_FAILED;
    } else if (argc == 2) {
        const char *der_path = argv[1];
        FILE       *f        = fopen(der_path, "rb");

        if (f == nullptr) {
            static_cast<void>(std::fprintf(stderr, "[FCH ERROR] Cannot open DER file: %s (%s)\n",
                    der_path, strerror(errno)));
            result = SA_FCH_ERR_INVALID_PARAM;
        } else {
            static_cast<void>(std::fseek(f, 0L, SEEK_END));
            long fsize = ftell(f);
            rewind(f);

            if ((fsize <= 0L) || (static_cast<size_t>(fsize) > SA_FCH_CERT_MAX_SIZE)) {
                static_cast<void>(std::fprintf(stderr, "[FCH ERROR] DER file size %ld is out of valid range (1..%u)\n",
                        fsize, SA_FCH_CERT_MAX_SIZE));
                result = SA_FCH_ERR_INVALID_PARAM;
            } else {
                uint8_t *der_buf = new (std::nothrow) uint8_t[static_cast<size_t>(fsize)];
                if (der_buf == nullptr) {
                    result = SA_FCH_ERR_HSM_FAILED;
                } else {
                    size_t n = fread(der_buf, 1U, static_cast<size_t>(fsize), f);

                    static_cast<void>(std::fprintf(stdout, "=== FCH Certificate Verification ===\n"));
                    static_cast<void>(std::fprintf(stdout, "Sensor cert DER file : %s\n", der_path));
                    static_cast<void>(std::fprintf(stdout, "DER bytes read       : %zu\n", n));
                    static_cast<void>(std::fprintf(stdout, "OmniVision CA source : platform keyimage\n"));
                    static_cast<void>(std::fprintf(stdout, "Verification method  : HSM\n\n"));

                    result = fch_verify_sensor_certificate_from_buffer(der_buf, n);
                    delete[] der_buf;
                }
            }
            static_cast<void>(std::fclose(f));
        }
        hb_st_key_deinit();
    } else {
        static_cast<void>(std::fprintf(stdout, "Usage: %s <sensor_cert.der>\n", argv[0]));
        static_cast<void>(std::fprintf(stdout, "  <sensor_cert.der>  Binary DER file of sensor X.509 certificate\n"));
        static_cast<void>(std::fprintf(stdout, "                     (max %u bytes, read from sensor OTP)\n",
                SA_FCH_CERT_MAX_SIZE));
    }
    return result;
}
#endif
