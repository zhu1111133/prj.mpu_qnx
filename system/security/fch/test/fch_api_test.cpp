/*
 * fch_api_test.cpp
 * FCH Security Component — Diagnostic test executable
 *
 * Exercises and prints output of:
 *   • SA_FCH_GenerateNonceAndIV()    — prints NONCE[16] and IV[12]
 *   • SA_FCH_GenerateECDHKeypair()   — prints host P-256 pubkey X[32], Y[32]
 *                                      (and private key when BUILD_FCH_TEST is set)
 *   • SA_FCH_SetSensorUID()          — prints stored sensor UID
 *
 * Build with BUILD_FCH_TEST=ON (set in lib/CMakeLists.txt) to enable
 * the private-key print in SA_FCH_GenerateECDHKeypair().
 *
 * Usage:
 *   ./fch_api_test
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#include "fch_nonce_iv.hpp"
#include "fch_ecdh_keygen.hpp"
#include "fch_uid.hpp"
#include <sa_fch_api.hpp>

#include <stdio.h>
#include <string.h>
#include <hb_st_key_manager.h>

/* -----------------------------------------------------------------------
 * Print helpers
 * ----------------------------------------------------------------------- */

static void print_hex(const char *label, const uint8_t *buf, size_t len)
{
    fprintf(stdout, "  %-12s [%zu bytes]: ", label, len);
    for (size_t i = 0U; i < len; i++) {
        fprintf(stdout, "%02X%s", buf[i], (i < len - 1U) ? " " : "\n");
    }
    fflush(stdout);
}

static void print_separator(const char *title)
{
    fprintf(stdout, "\n=== %s ===\n", title);
    fflush(stdout);
}

/* -----------------------------------------------------------------------
 * Test: SA_FCH_GenerateNonceAndIV
 * ----------------------------------------------------------------------- */

static int test_generate_nonce_iv(void)
{
    print_separator("SA_FCH_GenerateNonceAndIV");

    uint8_t nonce[SA_FCH_NONCE_SIZE] = {0U};
    uint8_t iv[SA_FCH_IV_SIZE]       = {0U};

    int32_t ret = SA_FCH_GenerateNonceAndIV(nonce, iv);
    if (ret != SA_FCH_SUCCESS) {
        fprintf(stderr, "[TEST FAIL] SA_FCH_GenerateNonceAndIV returned %d\n", ret);
        return -1;
    }

    fprintf(stdout, "[TEST PASS] SA_FCH_GenerateNonceAndIV succeeded\n");
    print_hex("NONCE", nonce, SA_FCH_NONCE_SIZE);
    print_hex("IV",    iv,    SA_FCH_IV_SIZE);

    /* Verify non-zero (sanity check — all-zero output means TRNG is broken) */
    bool nonce_nonzero = false;
    bool iv_nonzero    = false;
    for (size_t i = 0U; i < SA_FCH_NONCE_SIZE; i++) {
        if (nonce[i] != 0U) { nonce_nonzero = true; }
    }
    for (size_t i = 0U; i < SA_FCH_IV_SIZE; i++) {
        if (iv[i] != 0U) { iv_nonzero = true; }
    }
    if (!nonce_nonzero) {
        fprintf(stderr, "[TEST WARN] NONCE is all zeros — TRNG may be broken!\n");
    }
    if (!iv_nonzero) {
        fprintf(stderr, "[TEST WARN] IV is all zeros — TRNG may be broken!\n");
    }

    return 0;
}

/* -----------------------------------------------------------------------
 * Test: SA_FCH_GenerateECDHKeypair
 * ----------------------------------------------------------------------- */

static int test_generate_ecdh_keypair(void)
{
    print_separator("SA_FCH_GenerateECDHKeypair");

    uint8_t pubkey[SA_FCH_ECDH_PUBKEY_SIZE] = {0U};

    /*
     * SA_FCH_GenerateECDHKeypair() internally calls hb_st_key_add and stores
     * the key in HSM.  When BUILD_FCH_TEST is defined, the function itself
     * prints both the public key and the private key to stdout.
     * Here we print the public key independently for test traceability.
     */
    int ret = SA_FCH_GenerateECDHKeypair(pubkey);
    if (ret != 0) {
        fprintf(stderr, "[TEST FAIL] SA_FCH_GenerateECDHKeypair returned %d\n", ret);
        return -1;
    }

    fprintf(stdout, "[TEST PASS] SA_FCH_GenerateECDHKeypair succeeded\n");

    fprintf(stdout, "  Host P-256 ECDH Public Key (64 bytes):\n");
    fprintf(stdout, "    X[32]: ");
    for (int i = 0; i < 32; i++) {
        fprintf(stdout, "%02X%s", pubkey[i], (i < 31) ? " " : "\n");
    }
    fprintf(stdout, "    Y[32]: ");
    for (int i = 32; i < 64; i++) {
        fprintf(stdout, "%02X%s", pubkey[i], (i < 63) ? " " : "\n");
    }
    fflush(stdout);

#ifndef BUILD_FCH_TEST
    fprintf(stdout, "  [NOTE] Rebuild with BUILD_FCH_TEST=ON to also print the "
            "private key for SSK traceability\n");
#endif

    return 0;
}

/* -----------------------------------------------------------------------
 * Test: SA_FCH_SetSensorUID
 * ----------------------------------------------------------------------- */

static int test_set_sensor_uid(void)
{
    print_separator("SA_FCH_SetSensorUID");

    /* Example UID — in production the camera application reads this from sensor OTP */
    uint8_t test_uid[SA_FCH_UID_SIZE] = {0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U};

    int32_t ret = SA_FCH_SetSensorUID(test_uid, SA_FCH_UID_SIZE);
    if (ret != SA_FCH_SUCCESS) {
        fprintf(stderr, "[TEST FAIL] SA_FCH_SetSensorUID returned %d\n", ret);
        return -1;
    }

    fprintf(stdout, "[TEST PASS] SA_FCH_SetSensorUID succeeded\n");

    uint8_t uid_readback[SA_FCH_UID_SIZE] = {0U};
    if (SA_FCH_GetStoredUID(uid_readback) == SA_FCH_SUCCESS) {
        print_hex("UID(stored)", uid_readback, SA_FCH_UID_SIZE);
    }

    /* Mismatch test */
    if (memcmp(test_uid, uid_readback, SA_FCH_UID_SIZE) != 0) {
        fprintf(stderr, "[TEST FAIL] UID readback mismatch!\n");
        return -1;
    }
    fprintf(stdout, "  UID readback matches input \u2014 PASS\n");

    return 0;
}

/* -----------------------------------------------------------------------
 * main
 * ----------------------------------------------------------------------- */

int main(void)
{
    fprintf(stdout, "=====================================\n");
    fprintf(stdout, "  FCH Security Component API Tests  \n");
    fprintf(stdout, "=====================================\n");

    /* Initialise Horizon HSM key manager (required before any hb_st_* calls) */
    int init_ret = hb_st_key_init(nullptr, nullptr);
    if (init_ret != 0) {
        fprintf(stderr, "[FCH ERROR] hb_st_key_init failed — HSM not available?\n");
        fprintf(stderr, "            Tests requiring HSM will likely fail.\n");
        /* Continue: non-HSM tests (e.g., TRNG) may still pass */
    }

    int overall = 0;

    overall |= test_generate_nonce_iv();
    overall |= test_generate_ecdh_keypair();
    overall |= test_set_sensor_uid();

    fprintf(stdout, "\n=====================================\n");
    if (overall == 0) {
        fprintf(stdout, "  All FCH API tests PASSED\n");
    } else {
        fprintf(stderr, "  One or more FCH API tests FAILED\n");
    }
    fprintf(stdout, "=====================================\n");

    hb_st_key_deinit();
    return overall;
}
