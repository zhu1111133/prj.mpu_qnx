/*
 * fch_nonce_iv.hpp
 * FCH NONCE and IV Generation API
 *
 * Generates a 128-bit NONCE and a 96-bit IV for AES-GCM sensor authentication
 * using the Horizon hardware TRNG (hb_get_hwrng) available via hb_crypto.
 *
 * Security Flow Reference:
 *   Phase 2: NONCE/IV Generation and Sensor Configuration
 *   - Security Component generates NONCE/IV using hardware TRNG
 *   - Camera application receives and writes them to the sensor
 *
 * @see sa_fch_api.hpp  for error codes and buffer size constants
 * @see hb_crypto.h     for hb_get_hwrng() hardware TRNG API
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_NONCE_IV_HPP
#define FCH_NONCE_IV_HPP

/* FCH_FUTURE_MODULE: Reserved for future use. Excluded from active build -- see lib/CMakeLists.txt. */
#if 0

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Generate NONCE and IV using Horizon hardware TRNG for AES-GCM.
 *
 * Both buffers are filled with cryptographically random bytes sourced from
 * the Horizon HSM TRNG (hb_get_hwrng). The camera application is responsible
 * for delivering the returned values to the sensor.
 *
 * @param[out] nonce_buffer  Output buffer, at least SA_FCH_NONCE_SIZE (16) bytes.
 * @param[out] iv_buffer     Output buffer, at least SA_FCH_IV_SIZE    (12) bytes.
 *
 * @return SA_FCH_SUCCESS           (0)  on success
 * @return SA_FCH_ERR_INVALID_PARAM (-1)  if either pointer is NULL
 * @return SA_FCH_ERR_TRNG_FAILED   (-2)  if the hardware TRNG call fails
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_05
 */
int32_t SA_FCH_GenerateNonceAndIV(uint8_t *nonce_buffer, uint8_t *iv_buffer);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* FCH_FUTURE_MODULE */

#endif /* FCH_NONCE_IV_HPP */
