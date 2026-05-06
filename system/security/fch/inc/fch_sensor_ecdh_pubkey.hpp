/*
 * fch_sensor_ecdh_pubkey.hpp
 * Sensor ECDH Public Key Receive API for FCH Security Component
 *
 * Provides SA_FCH_SetSensorECDHPubKey() — called by the camera application
 * after reading the sensor's ECDH public key and its ECDSA-SHA256 signature.
 * The Security Component:
 *   1. Verifies the signature using the cert public key from the authenticated
 *      sensor certificate (REQ_SW_SYSTEM_SECURITY_FCH_04).
 *   2. Stores the verified sensor ECDH public key for later use in
 *      SA_FCH_TriggerSSKGeneration().
 *
 * Data flow:
 *   Camera application  →  SA_FCH_SetSensorECDHPubKey(pubkey, sig, cert_pubkey)
 *                                          ↓ (stored in SecComp after sig verify)
 *                                  SA_FCH_TriggerSSKGeneration()
 *                                          uses sensor pubkey for ECDH
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_SENSOR_ECDH_PUBKEY_HPP
#define FCH_SENSOR_ECDH_PUBKEY_HPP

/* FCH_FUTURE_MODULE: Reserved for future use. Excluded from active build -- see lib/CMakeLists.txt. */
#if 0

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Receive and store the sensor ECDH public key delivered by the camera application.
 *
 * The camera application reads the sensor's ECDH public key (64 bytes, P-256 X[32]||Y[32])
 * and its ECDSA-SHA256 signature (64 bytes, r[32]||s[32]) from the sensor,
 * then passes both values here together with the certificate public key
 * extracted from the already-verified sensor certificate.
 *
 * The Security Component performs these steps internally:
 *   1. Validates all input sizes.
 *   2. Verifies ECDSA-SHA256( sensor_ecdh_pubkey, signature; cert_pubkey )
 *      using the Horizon HSM accelerator.  Returns SA_FCH_ERR_ECDH_VERIFY_FAILED
 *      on mismatch — camera application must abort the authentication sequence.
 *   3. Stores the verified sensor ECDH public key in internal state so that
 *      SA_FCH_TriggerSSKGeneration() can compute the ECDH shared secret.
 *
 * @param[in] sensor_ecdh_pubkey  64-byte P-256 public key from sensor (X[32]||Y[32]).
 *                                Size must equal SA_FCH_ECDH_PUBKEY_SIZE.
 * @param[in] pubkey_size         Byte length of sensor_ecdh_pubkey.
 * @param[in] signature           64-byte ECDSA-SHA256 signature produced by the
 *                                sensor over sensor_ecdh_pubkey.
 *                                Size must equal SA_FCH_ECDH_SIGNATURE_SIZE.
 * @param[in] sig_size            Byte length of signature.
 * @param[in] cert_pubkey         64-byte P-256 public key extracted from the
 *                                sensor's verified X.509v3 certificate.
 *                                Used to verify the ECDH pubkey signature.
 * @param[in] cert_pubkey_size    Byte length of cert_pubkey.
 *                                Must equal SA_FCH_ECDH_PUBKEY_SIZE.
 *
 * @return SA_FCH_SUCCESS              (0)  pubkey verified and stored.
 * @return SA_FCH_ERR_INVALID_PARAM   (-1) any pointer is NULL or size is wrong.
 * @return SA_FCH_ERR_ECDH_VERIFY_FAILED (-6) signature verification failed —
 *                                    sensor pubkey must not be trusted.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_04
 */
int32_t SA_FCH_SetSensorECDHPubKey(const uint8_t *sensor_ecdh_pubkey, size_t pubkey_size,
                                    const uint8_t *signature,          size_t sig_size,
                                    const uint8_t *cert_pubkey,        size_t cert_pubkey_size);

/**
 * @brief Retrieve the stored sensor ECDH public key (for diagnostics / test use).
 *
 * @param[out] pubkey_out  Caller buffer >= SA_FCH_ECDH_PUBKEY_SIZE (64) bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_INVALID_PARAM if pubkey_out is NULL
 *         or the sensor pubkey has not yet been set.
 */
int32_t SA_FCH_GetStoredSensorECDHPubKey(uint8_t *pubkey_out);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* FCH_FUTURE_MODULE */

#endif /* FCH_SENSOR_ECDH_PUBKEY_HPP */
