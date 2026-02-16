/*
 * fch_cert_verify.hpp
 * Front Camera Head X.509 Certificate Signature Verification
 * 
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_CERT_VERIFY_HPP
#define FCH_CERT_VERIFY_HPP

#include <cstddef>

/**
 * @brief PRIMARY FUNCTION - Verifies sensor certificate from hex buffer using hardcoded OmniVision global cert
 * 
 * This function uses the HARDCODED OmniVision global certificate embedded in firmware.
 * Per security_fch.rst: "OmniVision global public key is hardcoded in ECU software"
 * 
 * The OmniVision global CA certificate is compiled into the binary, eliminating the need
 * for file system access and preventing tampering.
 * 
 * The sensor certificate is provided as a HEX string buffer (from sensor OTP memory).
 * Format: "308201A2304D02010002..." (hex digits, automatically converted to DER)
 * 
 * @param sensor_cert_hex   Hex string buffer containing sensor certificate (from sensor OTP)
 *                          Format: "308201A2..." (hex digits only)
 *                          Example: "308201A2304D02010002204E..."
 * @param cert_hex_len      Length of hex string (number of characters, not bytes)
 * 
 * @return 0 on success (certificate signature is valid)
 * @return non-zero on failure (certificate verification failed)
 * 
 * @note Supports X.509v3 certificates with SECP256R1 public keys
 * @note Maximum sensor certificate size: 344 bytes DER (688 hex characters)
 * @note OmniVision global cert: Hardcoded in firmware (OmniVision Technologies Inc.)
 */
int fch_verify_sensor_certificate_from_buffer(const char *sensor_cert_hex, size_t cert_hex_len);

/**
 * @brief LEGACY FUNCTION - Verifies sensor certificate from file using hardcoded OmniVision global cert
 * 
 * This function is provided for file-based testing. Production code should use
 * fch_verify_sensor_certificate_from_buffer() which accepts the hex buffer directly.
 * 
 * Automatically detects and converts sensor certificate format:
 *   - HEX text format (.txt): Hex string "308201A2..." (auto-converted to DER)
 *   - DER binary format (.der, .cer): Raw ASN.1 binary
 *   - PEM text format (.pem, .crt): Base64 with BEGIN/END markers
 * 
 * @param sensor_cert_path  Path to sensor certificate file (from sensor OTP)
 *                          Examples: "sensor_cert.txt" or "sensor_cert.der"
 * 
 * @return 0 on success (certificate signature is valid)
 * @return non-zero on failure (certificate verification failed)
 * 
 * @warning Use fch_verify_sensor_certificate_from_buffer() for production
 */
int fch_verify_sensor_certificate(const char *sensor_cert_path);

/**
 * @brief LEGACY/TEST FUNCTION - Verifies certificate signature using file-based CA cert
 * 
 * This function is provided for testing purposes only. Production code should use
 * fch_verify_sensor_certificate() which uses the hardcoded OmniVision certificate.
 * 
 * Automatically detects and converts sensor certificate format:
 *   - HEX text format (.txt): Hex string "308201A2..." (auto-converted to DER)
 *   - DER binary format (.der, .cer): Raw ASN.1 binary
 *   - PEM text format (.pem, .crt): Base64 with BEGIN/END markers
 * 
 * @param cert_path     Path to sensor certificate file (from sensor OTP)
 *                      Examples: "sensor_cert.txt" or "sensor_cert.der"
 * 
 * @param ca_cert_path  Path to OmniVision global CA certificate file
 *                      Format: X.509 DER or PEM
 *                      Example: "x8d_ovt_global_cert.cer"
 * 
 * @return 0 on success (certificate signature is valid)
 * @return non-zero on failure (certificate verification failed)
 * 
 * @warning Use fch_verify_sensor_certificate() for production
 */
int fch_verify_x509_signature(const char *cert_path, const char *ca_cert_path);

#endif /* FCH_CERT_VERIFY_HPP */
