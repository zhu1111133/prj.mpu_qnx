/*
 * fch_nonce_iv.cpp
 * FCH NONCE and IV Generation for AES-GCM Sensor Authentication
 *
 * Implements SA_FCH_GenerateNonceAndIV() using the Horizon hardware TRNG
 * (hb_get_hwrng) sourced from libhb_crypto.
 *
 * Security Flow Reference (sa_fch_api.hpp Phase 2):
 *   - NONCE : 128-bit (16 bytes) — Stage1 Camera App writes to sensor via SCCB
 *   - IV    :  96-bit (12 bytes) — Stage1 Camera App writes to sensor via SCCB
 *
 * NOTE: This Security Component does NOT access sensor registers directly.
 * Stage1 receives the generated buffers and performs all SCCB writes.
 *
 * TRNG API:
 *   int hb_get_hwrng(void *buf, size_t len);
 *   Returns  0 on success, -1 on failure.
 *   Source: chipcode/j6b_sdk/hbre/libhb_crypto/include/hb_crypto.h
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#include "fch_nonce_iv.hpp"
#include <sa_fch_api.hpp>

#include <stdio.h>
#include <string.h>

/* Hardware TRNG and crypto API */
#include <hb_crypto.h>

/* -----------------------------------------------------------------------
 * Internal helper
 * ----------------------------------------------------------------------- */

/**
 * @brief Fill a buffer with cryptographically random bytes from Horizon TRNG.
 *
 * @param[out] buf  Destination buffer.
 * @param[in]  len  Number of random bytes to generate.
 *
 * @return  0 on success, -1 if the TRNG call fails.
 */
static int fch_trng_fill(uint8_t *buf, size_t len)
{
    /* hb_get_hwrng: reads TRNG data from Horizon HSM
     * Prototype: int hb_get_hwrng(void *buf, size_t len);
     * Returns 0 on success, -1 on failure
     */
    int ret = hb_get_hwrng(buf, len);
    if (ret != 0) {
        fprintf(stderr, "[FCH ERROR] hb_get_hwrng failed (requested %zu bytes, ret=%d)\n",
                len, ret);
        return -1;
    }
    return 0;
}

/* -----------------------------------------------------------------------
 * Public API
 * ----------------------------------------------------------------------- */

/**
 * @brief Generate NONCE (128-bit) and IV (48-bit) using Horizon hardware TRNG.
 *
 * Uses the Horizon J6B HSM TRNG via hb_get_hwrng() to produce
 * cryptographically random values for AES-GCM sensor authentication:
 *   - NONCE : SA_FCH_NONCE_SIZE = 16 bytes (128-bit)
 *   - IV    : SA_FCH_IV_SIZE    = 12 bytes ( 96-bit, standard AES-GCM IV)
 *
 * Two independent TRNG calls are made so that nonce and IV are derived from
 * independent entropy pools in the HSM.
 *
 * Data flow (Security Component → Camera App → SCCB → Sensor):
 *   1. hb_get_hwrng fills nonce_buffer[16]
 *   2. hb_get_hwrng fills iv_buffer[12]
 *   3. Camera App writes nonce_buffer to sensor @ SA_FCH_REG_NONCE_START
 *   4. Camera App writes iv_buffer    to sensor @ SA_FCH_REG_IV_START
 *
 * @param[out] nonce_buffer  Caller-allocated buffer, >= SA_FCH_NONCE_SIZE bytes.
 * @param[out] iv_buffer     Caller-allocated buffer, >= SA_FCH_IV_SIZE bytes.
 *
 * @return SA_FCH_SUCCESS           on success
 * @return SA_FCH_ERR_INVALID_PARAM if nonce_buffer or iv_buffer is NULL
 * @return SA_FCH_ERR_TRNG_FAILED   if the hardware TRNG call fails
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_05
 */
extern "C" int32_t SA_FCH_GenerateNonceAndIV(uint8_t *nonce_buffer, uint8_t *iv_buffer)
{
    /* -----------------------------------------------------------------
     * 1. Parameter validation
     * ----------------------------------------------------------------- */
    if ((nonce_buffer == nullptr) || (iv_buffer == nullptr)) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateNonceAndIV: NULL pointer argument\n");
        return SA_FCH_ERR_INVALID_PARAM;
    }

    /* Zero-initialise outputs so callers never see uninitialised data
     * even in partial-failure paths.                                  */
    memset(nonce_buffer, 0, SA_FCH_NONCE_SIZE);
    memset(iv_buffer,    0, SA_FCH_IV_SIZE);

    /* -----------------------------------------------------------------
     * 2. Generate NONCE: 128-bit (16 bytes) via Horizon TRNG
     * ----------------------------------------------------------------- */
    if (fch_trng_fill(nonce_buffer, SA_FCH_NONCE_SIZE) != 0) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateNonceAndIV: TRNG failed for NONCE\n");
        return SA_FCH_ERR_TRNG_FAILED;
    }

    /* -----------------------------------------------------------------
     * 3. Generate IV: 96-bit (12 bytes) via Horizon TRNG
     *    Note: Standard AES-GCM 96-bit IV for frame authentication
     * ----------------------------------------------------------------- */
    if (fch_trng_fill(iv_buffer, SA_FCH_IV_SIZE) != 0) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateNonceAndIV: TRNG failed for IV\n");
        /* Clear nonce on partial failure to prevent reuse with no IV */
        memset(nonce_buffer, 0, SA_FCH_NONCE_SIZE);
        return SA_FCH_ERR_TRNG_FAILED;
    }

    return SA_FCH_SUCCESS;
}
