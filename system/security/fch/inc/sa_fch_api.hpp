/*
 * sa_fch_api.hpp
 * FCH (Front Camera Head) Security API -- Constants, Error Codes, and API Declarations
 *
 * This header defines all shared constants, return codes, and public API prototypes
 * for the FCH security library (libfchsec.so).
 *
 * OmniVision global CA public key source: platform keyimage (not hardcoded).
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef SA_FCH_API_HPP
#define SA_FCH_API_HPP

#include <cstdint>
#include <cstddef>

/* -------------------------------------------------------------------------
 * Buffer size constants
 * ------------------------------------------------------------------------- */

/** Maximum sensor X.509v3 certificate DER size (OmniVision OX08D10 OTP) */
#define SA_FCH_CERT_MAX_SIZE        344U

/** Sensor UID size: 48-bit (6 bytes) */
#define SA_FCH_UID_SIZE             6U

/** NONCE size: 128-bit (16 bytes) */
#define SA_FCH_NONCE_SIZE           16U

/** IV size: 96-bit (12 bytes) -- standard AES-GCM IV length */
#define SA_FCH_IV_SIZE              12U

/** ECDH public key size: 64 bytes (P-256 uncompressed X[32]||Y[32], big-endian) */
#define SA_FCH_ECDH_PUBKEY_SIZE     64U

/** ECDH signature size: 64 bytes (ECDSA-SHA256 r[32]||s[32]) */
#define SA_FCH_ECDH_SIGNATURE_SIZE  64U

/** SSK (Shared Session Key) size: 32 bytes -- ECDH P-256 shared secret */
#define SA_FCH_SSK_SIZE             32U

/** AKEY (AES-256 GMAC authentication key) size: 32 bytes */
#define SA_FCH_AKEY_SIZE            32U

/** RSKEY (Row-select key) size: 32 bytes */
#define SA_FCH_RSKEY_SIZE           32U

/** GMAC tag size: 128-bit (16 bytes) */
#define SA_FCH_GMAC_TAG_SIZE        16U

/** P-256 raw coordinate size in bytes (X or Y) and private key scalar size */
#define SA_FCH_P256_SCALAR_SIZE     32U

/** P-256 key length in bits -- used in HSM key metadata */
#define SA_FCH_P256_KEYBITLEN       256

/** AES-256 key length in bits -- used in HSM metadata when importing AKEY / RSKEY */
#define SA_FCH_AES256_KEYBITLEN     256

/** KDF diversifier byte for AKEY: AKEY = SHA-256(SSK || UID || NONCE || SA_FCH_KDF_DIV_AKEY) */
#define SA_FCH_KDF_DIV_AKEY         0x01U

/** KDF diversifier byte for RSKEY: RSKEY = SHA-256(SSK || UID || NONCE || SA_FCH_KDF_DIV_RSKEY) */
#define SA_FCH_KDF_DIV_RSKEY        0x02U

/** Sentinel value indicating an invalid or unset HSM key serial handle */
#define SA_FCH_HSM_INVALID_KEY_ID   (-1L)

/* -------------------------------------------------------------------------
 * Error code infrastructure
 *
 * 16-bit status word layout  (embedded in the lower half of int32_t):
 *
 *   Nibble:  [3]  [2]  [1][0]
 *            0x3   1    C  EE
 *                  |    |   |
 *      fixed prefix    |   └── error id  (bits  7:0)
 *               fixed  └────── error class (bits 11:8)
 *
 *   Middle nibble (class field) meaning:
 *     0x0  Success
 *     0x1  HSM status codes
 *     0x3  Security status codes
 *
 *   Positive value → success  (SA_FCH_MAKE_SUCCESS)
 *   Negative value → error    (SA_FCH_MAKE_ERROR)
 * ------------------------------------------------------------------------- */

/** Base prefix for all SA_FCH status values */
static constexpr int32_t SA_FCH_BASE = 0x3100;

/**
 * Build a negative (error) SA_FCH status code.
 * Value = -(SA_FCH_BASE | ((cls) << 8) | (id))
 */
#define SA_FCH_MAKE_ERROR(cls, id) \
    (-(static_cast<int32_t>(static_cast<uint32_t>(SA_FCH_BASE)     \
                            | (static_cast<uint32_t>(cls) << 8U)   \
                            | static_cast<uint32_t>(id))))

/**
 * Build a non-negative (success) SA_FCH status code.
 * Value = SA_FCH_BASE | (id)
 */
#define SA_FCH_MAKE_SUCCESS(id) \
    (static_cast<int32_t>(static_cast<uint32_t>(SA_FCH_BASE) \
                          | static_cast<uint32_t>(id)))

/** Error class encoded in bits [11:8] of the SA_FCH status word */
enum SA_FCH_ERR_CLASS : uint8_t
{
    SA_FCH_CLASS_SUCCESS  = 0x0U,  /**< Success codes (SA_FCH_MAKE_SUCCESS) */
    SA_FCH_CLASS_HSM      = 0x1U,  /**< HSM status codes                   */
    SA_FCH_CLASS_SECURITY = 0x3U,  /**< Security status codes              */
};

/* -------------------------------------------------------------------------
 * Return codes
 * ------------------------------------------------------------------------- */

/** Operation completed successfully */
static constexpr int32_t SA_FCH_SUCCESS =
    SA_FCH_MAKE_SUCCESS(0x00U);                                      /* 0x3100 */

/** Invalid parameter (NULL pointer or out-of-range argument) */
static constexpr int32_t SA_FCH_ERR_INVALID_PARAM =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x01U);                 /* -0x3401 */

/** Hardware TRNG call failed */
static constexpr int32_t SA_FCH_ERR_TRNG_FAILED =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x02U);                 /* -0x3402 */

/** HSM key generation, import, or export failed */
static constexpr int32_t SA_FCH_ERR_HSM_FAILED =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_HSM,      0x01U);                 /* -0x3201 */

/** Certificate parse or verification failed */
static constexpr int32_t SA_FCH_ERR_CERT_INVALID =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x03U);                 /* -0x3403 */

/** Per-frame GMAC authentication tag mismatch */
static constexpr int32_t SA_FCH_ERR_FRAME_AUTH_FAILED =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x04U);                 /* -0x3404 */

/** Sensor ECDH public key signature verification failed */
static constexpr int32_t SA_FCH_ERR_ECDH_VERIFY_FAILED =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x05U);                 /* -0x3405 */

/** ECDH shared secret (SSK) computation failed */
static constexpr int32_t SA_FCH_ERR_SSK_COMPUTE_FAILED =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x06U);                 /* -0x3406 */

/** Keyimage fetch failed (OmniVision CA cert unavailable) */
static constexpr int32_t SA_FCH_ERR_KEYIMAGE_FAILED =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x07U);                 /* -0x3407 */

/** SSK key rotation is required (FN >= ssk_fc_limit) */
static constexpr int32_t SA_FCH_ERR_SSK_ROTATION_NEEDED =
    SA_FCH_MAKE_ERROR(SA_FCH_CLASS_SECURITY, 0x08U);                 /* -0x3408 */

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * Public API declarations
 *
 * extern "C" linkage is required: libfchsec.so and the camera application
 * are built with different QNX QCC toolchain versions via Conan. Using C
 * linkage ensures a stable ABI (no C++ name-mangling dependency) across
 * the Conan package boundary.
 * ------------------------------------------------------------------------- */

/**
 * @brief Generate a 128-bit NONCE and 96-bit IV using Horizon hardware TRNG.
 *
 * The Security Component generates the cryptographic material. The camera application
 * is responsible for delivering the returned values to the sensor.
 * Register addressing and transport are handled entirely by the camera application.
 *
 * @param[out] nonce_buffer  Caller-allocated buffer of >= SA_FCH_NONCE_SIZE (16) bytes.
 * @param[out] iv_buffer     Caller-allocated buffer of >= SA_FCH_IV_SIZE    (12) bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_* on failure.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_05
 */
int32_t SA_FCH_GenerateNonceAndIV(uint8_t *nonce_buffer, uint8_t *iv_buffer);

/**
 * @brief Generate a P-256 ECDH key pair in HSM and return the public key.
 *
 * The keypair is generated inside the Horizon HSM via hb_st_key_add().
 * Only the public key (64 bytes: X[32]||Y[32], uncompressed, big-endian) is
 * returned to the caller. The private key never leaves the Security Component.
 *
 * When built with BUILD_FCH_TEST=ON, both the public and private key bytes
 * are printed to stdout for integration diagnostics and SSK traceability.
 *
 * @param[out] pubkey_out  Caller-allocated buffer of >= SA_FCH_ECDH_PUBKEY_SIZE (64) bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_HSM_FAILED on failure.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_04
 */
int32_t SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out);

/**
 * @brief Verify sensor X.509v3 certificate against the OmniVision Global CA
 *        whose public key is fetched from the platform keyimage.
 *
 * The sensor certificate is provided as a binary DER buffer read from sensor OTP
 * by the camera application.
 * Expected format: X.509v3 DER (starts with 0x30 SEQUENCE tag), max SA_FCH_CERT_MAX_SIZE bytes.
 * Example (OX08D10 sensor, 299 bytes): 30 82 01 27 30 81 CE ...
 *
 * @param[in] cert_der      Binary DER buffer from sensor OTP. Must not be NULL.
 *                          Maximum size: SA_FCH_CERT_MAX_SIZE.
 * @param[in] cert_der_len  Length of cert_der in bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_CERT_INVALID or
 *         SA_FCH_ERR_KEYIMAGE_FAILED on failure.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_01
 */
int32_t fch_verify_sensor_certificate_from_buffer(const uint8_t *cert_der,
                                                   size_t cert_der_len);

/**
 * @brief Receive and store the 48-bit sensor UID read by the camera application from sensor OTP.
 *
 * The UID is stored internally and used as KDF input in SA_FCH_TriggerSSKGeneration():
 *   AKEY  = SHA-256( SSK || UID || NONCE || SA_FCH_KDF_DIV_AKEY  )
 *   RSKEY = SHA-256( SSK || UID || NONCE || SA_FCH_KDF_DIV_RSKEY )
 *
 * @param[in] uid       Pointer to SA_FCH_UID_SIZE (6) byte UID buffer.
 * @param[in] uid_size  Must equal SA_FCH_UID_SIZE (6).
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_INVALID_PARAM on failure.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_02
 */
int32_t SA_FCH_SetSensorUID(const uint8_t *uid, size_t uid_size);

/**
 * @brief Receive and store the sensor ECDH public key delivered by the camera application.
 *
 * The camera application reads the sensor ECDH public key and its ECDSA-SHA256 signature
 * and delivers them here together with the certificate public key for signature verification.
 *
 * @param[in] sensor_ecdh_pubkey  64-byte P-256 ECDH public key (X[32]||Y[32]).
 *                                Size must equal SA_FCH_ECDH_PUBKEY_SIZE.
 * @param[in] pubkey_size         Byte length of sensor_ecdh_pubkey.
 * @param[in] signature           64-byte ECDSA-SHA256 signature over sensor_ecdh_pubkey.
 *                                Size must equal SA_FCH_ECDH_SIGNATURE_SIZE.
 * @param[in] sig_size            Byte length of signature.
 * @param[in] cert_pubkey         64-byte P-256 public key from the verified sensor certificate.
 * @param[in] cert_pubkey_size    Byte length of cert_pubkey.
 * @return SA_FCH_SUCCESS on success.
 * @return SA_FCH_ERR_INVALID_PARAM if any pointer is NULL or size is wrong.
 * @return SA_FCH_ERR_ECDH_VERIFY_FAILED if signature verification fails.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_04
 */
int32_t SA_FCH_SetSensorECDHPubKey(const uint8_t *sensor_ecdh_pubkey, size_t pubkey_size,
                                    const uint8_t *signature,          size_t sig_size,
                                    const uint8_t *cert_pubkey,        size_t cert_pubkey_size);

/**
 * @brief Trigger SSK (Shared Session Key) generation and derive AKEY / RSKEY.
 *
 * Computes the ECDH shared secret using the host private key (held in HSM from
 * SA_FCH_GenerateECDHKeypair()) and the sensor ECDH public key (stored via
 * SA_FCH_SetSensorECDHPubKey()).  The resulting SSK is immediately fed into a
 * SHA-256 KDF together with the stored UID and NONCE to produce AKEY and RSKEY,
 * which are retained in HSM SRAM and never returned to the caller.
 *
 *   SSK   = ECDH( host_priv_key_HSM  x  sensor_ecdh_pubkey )
 *   AKEY  = SHA-256( SSK[32] || UID[SA_FCH_UID_SIZE] || NONCE[SA_FCH_NONCE_SIZE] || SA_FCH_KDF_DIV_AKEY  )
 *   RSKEY = SHA-256( SSK[32] || UID[SA_FCH_UID_SIZE] || NONCE[SA_FCH_NONCE_SIZE] || SA_FCH_KDF_DIV_RSKEY )
 *
 * Prerequisites (must be called in order):
 *   1. SA_FCH_GenerateNonceAndIV()    -- NONCE stored internally
 *   2. SA_FCH_GenerateECDHKeypair()   -- host private key in HSM
 *   3. SA_FCH_SetSensorUID()          -- UID stored internally
 *   4. SA_FCH_SetSensorECDHPubKey()   -- sensor pubkey stored internally
 *
 * @return SA_FCH_SUCCESS           on success (AKEY + RSKEY in HSM SRAM).
 * @return SA_FCH_ERR_INVALID_PARAM if prerequisites are not met.
 * @return SA_FCH_ERR_SSK_COMPUTE_FAILED if the ECDH or KDF computation fails.
 * @return SA_FCH_ERR_HSM_FAILED    if key storage in HSM fails.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_07
 */
int32_t SA_FCH_TriggerSSKGeneration(void);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* SA_FCH_API_HPP */
