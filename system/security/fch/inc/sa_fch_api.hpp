/*
 * sa_fch_api.hpp
 * FCH (Front Camera Head) Security API — Constants, Error Codes, and API Declarations
 *
 * This header defines all shared constants, return codes, and public API prototypes
 * for the FCH security library (libfchsec_app.so).
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef SA_FCH_API_HPP
#define SA_FCH_API_HPP

#include <stdint.h>
#include <stddef.h>

/* -------------------------------------------------------------------------
 * Buffer size constants
 * ------------------------------------------------------------------------- */

/** NONCE size: 128-bit (16 bytes) */
#define SA_FCH_NONCE_SIZE           16U

/** IV size: 96-bit (12 bytes) — standard AES-GCM IV length */
#define SA_FCH_IV_SIZE              12U

/** ECDH public key size: 64 bytes (P-256 uncompressed X[32]||Y[32], big-endian) */
#define SA_FCH_ECDH_PUBKEY_SIZE     64U

/* -------------------------------------------------------------------------
 * Return codes
 * ------------------------------------------------------------------------- */

/** Operation completed successfully */
#define SA_FCH_SUCCESS               (0)

/** Invalid parameter (NULL pointer or out-of-range argument) */
#define SA_FCH_ERR_INVALID_PARAM     (-1)

/** Hardware TRNG call failed */
#define SA_FCH_ERR_TRNG_FAILED       (-2)

/** HSM key generation or export failed */
#define SA_FCH_ERR_HSM_FAILED        (-3)

/** Certificate parse or verification failed */
#define SA_FCH_ERR_CERT_INVALID      (-4)

/** Per-frame GMAC authentication tag mismatch */
#define SA_FCH_ERR_FRAME_AUTH_FAILED (-5)

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * Public API declarations
 *
 * extern "C" linkage is required: libfchsec_app.so and Stage1 Camera App
 * are built with different QNX QCC toolchain versions via Conan. Using C
 * linkage ensures a stable ABI (no C++ name-mangling dependency) across
 * the Conan package boundary.
 * ------------------------------------------------------------------------- */

/**
 * @brief Generate a 128-bit NONCE and 96-bit IV using Horizon hardware TRNG.
 *
 * The Security Component generates the cryptographic material; the Stage1
 * Camera App is responsible for writing the returned values to the sensor
 * via SCCB (register addresses are managed by Stage1, not by this library).
 *
 * @param[out] nonce_buffer  Caller-allocated buffer of >= SA_FCH_NONCE_SIZE (16) bytes.
 * @param[out] iv_buffer     Caller-allocated buffer of >= SA_FCH_IV_SIZE    (12) bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_* on failure.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_05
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
 * @return 0 on success, -1 on failure.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_04
 */
int SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out);

/**
 * @brief Verify sensor X.509v3 certificate against hardcoded OmniVision Global CA.
 *
 * @param[in] sensor_cert_hex   Hex string from sensor OTP, e.g. "308201A2..."
 * @param[in] cert_hex_len      Number of hex characters (= 2 × DER byte length)
 * @return 0 on success (signature valid), -1 on failure.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_01
 */
int fch_verify_sensor_certificate_from_buffer(const char *sensor_cert_hex,
                                               size_t cert_hex_len);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* SA_FCH_API_HPP */
