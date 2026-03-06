/*
 * fch_cert_verify.hpp
 * Front Camera Head X.509 Certificate Signature Verification
 * 
* Provides API to verify the sensor's X.509v3 certificate signature using the OmniVision global public key.
* The sensor certificate is read from the sensor OTP as a hex string, converted to DER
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
 * @brief PRIMARY API — Verify sensor X.509v3 certificate against hardcoded OmniVision Global CA.
 *
 * Called by Camera App after reading the sensor certificate bytes from sensor OTP 
 *
 * Internally:
 *   1. Converts hex string → DER binary.
 *   2. Parses DER as X.509v3 (max 344 bytes).
 *   3. Imports hardcoded OmniVision global CA public key into Horizon HSM.
 *   4. Verifies sensor cert ECDSA-SHA256 signature using HSM accelerator.
 *
 * @param[in] sensor_cert_hex   Hex string from sensor OTP, e.g. "308201A2..."
 * @param[in] cert_hex_len      Number of hex characters (= 2 × DER byte length)
 *
 * @return 0  on success (certificate signature valid)
 * @return -1 on failure (invalid param, parse error, or signature mismatch)
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_01
 */
int fch_verify_sensor_certificate_from_buffer(const char *sensor_cert_hex,
                                               size_t cert_hex_len);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* FCH_CERT_VERIFY_HPP */

