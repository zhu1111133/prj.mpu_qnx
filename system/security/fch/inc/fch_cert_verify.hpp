/*
 * fch_cert_verify.hpp
 * Front Camera Head X.509 Certificate Signature Verification
 *
 * Provides API to verify the sensor's X.509v3 certificate signature using the
 * OmniVision global public key fetched from keyimage.
 * The sensor certificate is passed as a binary DER buffer (read from sensor OTP
 * by the camera application).
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_CERT_VERIFY_HPP
#define FCH_CERT_VERIFY_HPP

#include <cstddef>
#include <stdint.h>
#ifdef __QNX__
typedef long key_serial_t;
#else
#include <sys/types.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief PRIMARY API — Verify sensor X.509v3 certificate against OmniVision Global CA
 *                       whose public key is fetched from the platform keyimage.
 *
 * Called by the camera application after reading the sensor certificate DER bytes
 * from sensor OTP.
 *
 * Internally:
 *   1. Fetches OmniVision global CA public key from platform keyimage.
 *   2. Parses the supplied binary DER as X.509v3 (max 344 bytes).
 *   3. Imports the CA public key into Horizon HSM for verification.
 *   4. Verifies sensor cert ECDSA-SHA256 signature using HSM accelerator.
 *
 * @param[in] cert_der      Binary DER buffer from sensor OTP (read by camera application).
 *                          Must not be NULL.  Maximum supported size: SA_FCH_CERT_MAX_SIZE.
 * @param[in] cert_der_len  Length of cert_der in bytes (= DER byte length, not hex chars).
 *
 * @return SA_FCH_SUCCESS       on success (certificate signature valid).
 * @return SA_FCH_ERR_CERT_INVALID on parse error or signature mismatch.
 * @return SA_FCH_ERR_KEYIMAGE_FAILED if the OmniVision CA cert cannot be fetched.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_01
 */
int32_t fch_verify_sensor_certificate_from_buffer(const uint8_t *cert_der,
                                                   size_t cert_der_len);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* FCH_CERT_VERIFY_HPP */

