/*
 * fch_nonce_iv.cpp
 * FCH NONCE and IV Generation for AES-GCM Sensor Authentication
 *
 * Implements SA_FCH_GenerateNonceAndIV() using the Horizon hardware TRNG
 * (hb_get_hwrng) sourced from libhb_crypto.
 *
 * Security Flow Reference (sa_fch_api.hpp Phase 2):
 *   - NONCE : 128-bit (16 bytes) — the camera application writes to the sensor
 *   - IV    :  96-bit (12 bytes) — the camera application writes to the sensor
 *
 * NOTE: This Security Component does NOT access sensor registers directly.
 * The camera application delivers the generated buffers to the sensor.
 *
 * TRNG API:
 *   int hb_get_hwrng(void *buf, size_t len);
 *   Returns  0 on success, -1 on failure.
 *   Source: chipcode/j6b_sdk/hbre/libhb_crypto/include/hb_crypto.h
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

/* FCH_FUTURE_MODULE: Reserved for future use. Excluded from active build -- see lib/CMakeLists.txt. */
#if 0

#include "fch_nonce_iv.hpp"
#include <sa_fch_api.hpp>

#include <stdio.h>
#include <string.h>

/* Hardware TRNG and crypto API */
#include <hb_crypto.h>

/* -----------------------------------------------------------------------
 * Module-internal state — NONCE is stored here for use by fch_ssk.cpp
 * ----------------------------------------------------------------------- */

/** Stored NONCE filled by SA_FCH_GenerateNonceAndIV() */
static uint8_t g_nonce_internal[SA_FCH_NONCE_SIZE] = {0U};

/** True once SA_FCH_GenerateNonceAndIV() has succeeded */
static bool g_nonce_valid = false;

/**
 * @brief Retrieve the stored NONCE for use by fch_ssk.cpp (inter-module only).
 *        Not exposed in any public header.
 *
 * @param[out] nonce_out  Destination buffer of at least SA_FCH_NONCE_SIZE (16) bytes.
 *
 * @return SA_FCH_SUCCESS           if NONCE was generated and copied to nonce_out.
 * @return SA_FCH_ERR_INVALID_PARAM if nonce_out is NULL or NONCE not yet generated.
 */
extern "C" int32_t fch_get_stored_nonce(uint8_t *nonce_out)
{
    int32_t ret = SA_FCH_ERR_INVALID_PARAM;

    if (nonce_out == nullptr) {
        goto done;
    }
    if (!g_nonce_valid) {
        fprintf(stderr, "[FCH ERROR] fch_get_stored_nonce: NONCE not yet generated\n");
        goto done;
    }
    memcpy(nonce_out, g_nonce_internal, SA_FCH_NONCE_SIZE);
    ret = SA_FCH_SUCCESS;
done:
    return ret;
}

/* -----------------------------------------------------------------------
 * Internal helper
 * ----------------------------------------------------------------------- */

/**
 * @brief Fill a buffer with cryptographically random bytes from Horizon TRNG.
 *
 * @param[out] buf  Destination buffer.
 * @param[in]  len  Number of random bytes to generate.
 *
 * @return SA_FCH_SUCCESS         on success.
 * @return SA_FCH_ERR_TRNG_FAILED if the TRNG call fails.
 */
static int32_t fch_trng_fill(uint8_t *buf, size_t len)
{
    int32_t ret;
    /* hb_get_hwrng: reads TRNG data from Horizon HSM
     * Prototype: int hb_get_hwrng(void *buf, size_t len);
     * Returns 0 on success, -1 on failure
     */
    int trng_ret = hb_get_hwrng(buf, len);
    if (trng_ret != 0) {
        fprintf(stderr, "[FCH ERROR] hb_get_hwrng failed (requested %zu bytes, ret=%d)\n",
                len, trng_ret);
        ret = SA_FCH_ERR_TRNG_FAILED;
    } else {
        ret = SA_FCH_SUCCESS;
    }
    return ret;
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
 * Data flow (Security Component → Camera Application → Sensor):
 *   1. hb_get_hwrng fills nonce_buffer[16]
 *   2. hb_get_hwrng fills iv_buffer[12]
 *   3. Camera application writes nonce_buffer to the sensor
 *   4. Camera application writes iv_buffer    to the sensor
 *
 * @param[out] nonce_buffer  Caller-allocated buffer, >= SA_FCH_NONCE_SIZE bytes.
 * @param[out] iv_buffer     Caller-allocated buffer, >= SA_FCH_IV_SIZE bytes.
 *
 * @return SA_FCH_SUCCESS           on success
 * @return SA_FCH_ERR_INVALID_PARAM if nonce_buffer or iv_buffer is NULL
 * @return SA_FCH_ERR_TRNG_FAILED   if the hardware TRNG call fails
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_05
 */
extern "C" int32_t SA_FCH_GenerateNonceAndIV(uint8_t *nonce_buffer, uint8_t *iv_buffer)
{
    int32_t ret = SA_FCH_ERR_INVALID_PARAM;

    /* -----------------------------------------------------------------
     * 1. Parameter validation
     * ----------------------------------------------------------------- */
    if ((nonce_buffer == nullptr) || (iv_buffer == nullptr)) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateNonceAndIV: NULL pointer argument\n");
        goto done;
    }

    /* Zero-initialise outputs so callers never see uninitialised data
     * even in partial-failure paths.                                  */
    memset(nonce_buffer, 0, SA_FCH_NONCE_SIZE);
    memset(iv_buffer,    0, SA_FCH_IV_SIZE);

    /* -----------------------------------------------------------------
     * 2. Generate NONCE: 128-bit (16 bytes) via Horizon TRNG
     * ----------------------------------------------------------------- */
    if (fch_trng_fill(nonce_buffer, SA_FCH_NONCE_SIZE) != SA_FCH_SUCCESS) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateNonceAndIV: TRNG failed for NONCE\n");
        ret = SA_FCH_ERR_TRNG_FAILED;
        goto done;
    }

    /* -----------------------------------------------------------------
     * 3. Generate IV: 96-bit (12 bytes) via Horizon TRNG
     *    Note: Standard AES-GCM 96-bit IV for frame authentication
     * ----------------------------------------------------------------- */
    if (fch_trng_fill(iv_buffer, SA_FCH_IV_SIZE) != SA_FCH_SUCCESS) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateNonceAndIV: TRNG failed for IV\n");
        /* Clear nonce on partial failure to prevent reuse with no IV */
        memset(nonce_buffer, 0, SA_FCH_NONCE_SIZE);
        ret = SA_FCH_ERR_TRNG_FAILED;
        goto done;
    }

    /* Store NONCE internally so fch_ssk.cpp can consume it without re-generating */
    memcpy(g_nonce_internal, nonce_buffer, SA_FCH_NONCE_SIZE);
    g_nonce_valid = true;

#ifdef BUILD_FCH_TEST
    /* Diagnostic print — compiled only when BUILD_FCH_TEST=ON */
    fprintf(stdout, "[FCH NONCE/IV TEST] Generated values:\n");
    fprintf(stdout, "  NONCE[16]: ");
    for (size_t i = 0U; i < SA_FCH_NONCE_SIZE; i++) {
        fprintf(stdout, "%02X%s", nonce_buffer[i],
                (i < (SA_FCH_NONCE_SIZE - 1U)) ? " " : "\n");
    }
    fprintf(stdout, "  IV[12]:    ");
    for (size_t i = 0U; i < SA_FCH_IV_SIZE; i++) {
        fprintf(stdout, "%02X%s", iv_buffer[i],
                (i < (SA_FCH_IV_SIZE - 1U)) ? " " : "\n");
    }
    fflush(stdout);
#endif /* BUILD_FCH_TEST */

    ret = SA_FCH_SUCCESS;
done:
    return ret;
}

#endif /* FCH_FUTURE_MODULE */
