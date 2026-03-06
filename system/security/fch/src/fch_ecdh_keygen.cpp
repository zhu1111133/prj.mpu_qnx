/*
 * fch_ecdh_keygen.cpp
 * ECDH P-256 Key Pair Generation using HSM
 *
 * Generates an ECDH P-256 key pair via the Horizon HSM key manager.
 * Only the public key (64 bytes, uncompressed X||Y) is returned to the caller.
 * The private key never leaves the Security Component.
 *
 * When BUILD_FCH_TEST is defined (set by CMake when BUILD_FCH_TEST=ON),
 * both public and private key bytes are printed to stdout for diagnostic
 * and SSK derivation traceability purposes. In production builds this
 * output is suppressed entirely.
 *
 * Called by Stage1 Camera App via libfchsec_app.so API. No direct sensor access.
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#include "fch_ecdh_keygen.hpp"
#include <sa_fch_api.hpp>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <hb_st_key_manager.h>

/* Private key size: P-256 scalar = 32 bytes (used only in test builds) */
#define FCH_ECDH_PRIVKEY_SIZE  32U

/*---------------------------------------------------------------------------
 * Print helpers — compiled only when BUILD_FCH_TEST is ON.
 * Guarded to avoid unused-function warnings in production builds.
 *---------------------------------------------------------------------------*/
#ifdef BUILD_FCH_TEST
static void fch_print_pubkey(const uint8_t *pubkey)
{
    fprintf(stdout, "[FCH ECDH] Host Public Key (P-256, 64 bytes):\n");
    fprintf(stdout, "  X[32]: ");
    for (int i = 0; i < 32; i++) {
        fprintf(stdout, "%02X%s", pubkey[i], (i < 31) ? " " : "\n");
    }
    fprintf(stdout, "  Y[32]: ");
    for (int i = 32; i < 64; i++) {
        fprintf(stdout, "%02X%s", pubkey[i], (i < 63) ? " " : "\n");
    }
    fflush(stdout);
}

static void fch_print_privkey(const uint8_t *privkey)
{
    fprintf(stdout, "[FCH ECDH] Host Private Key (P-256 scalar, 32 bytes):\n");
    fprintf(stdout, "  d[32]: ");
    for (int i = 0; i < 32; i++) {
        fprintf(stdout, "%02X%s", privkey[i], (i < 31) ? " " : "\n");
    }
    fflush(stdout);
}
#endif /* BUILD_FCH_TEST */

/*---------------------------------------------------------------------------
 * Public API
 *---------------------------------------------------------------------------*/

/**
 * @brief Generate a P-256 ECDH key pair in HSM and return the public key.
 *
 * Uses hb_st_key_add() to generate the keypair inside the Horizon HSM.
 * Public key (64 bytes, X[32]||Y[32]) is exported via hb_st_pubkey_read().
 * Private key stays inside the Security Component and is never passed to
 * the caller Camera App. It is only read via hb_st_skey_read() and printed
 * when BUILD_FCH_TEST is ON.
 *
 * clock_gettime(CLOCK_MONOTONIC) is used to build a unique HSM key
 * description string, preventing collisions if this function is called
 * multiple times in the same session (same pattern as S83E08 sample).
 *
 * @param[out] pubkey_out  Caller buffer >= SA_FCH_ECDH_PUBKEY_SIZE (64) bytes.
 * @return 0 on success, -1 on failure.
 */
extern "C" int SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out)
{
    if (pubkey_out == nullptr) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateECDHKeypair: NULL output buffer\n");
        return -1;
    }

    /* Unique key description via monotonic clock — avoids HSM key ID collisions
     * when called multiple times (same approach as S83E08_Crypto/main.c). */
    char key_description[32] = {0};
    char key_type_string[11];  /* "0xA0000011\0" */
    char payload[100];
    struct timespec spec;

    clock_gettime(CLOCK_MONOTONIC, &spec);
    snprintf(key_description, sizeof(key_description), "%ld.%ld",
             (long)spec.tv_sec, spec.tv_nsec);

    /* TEE_TYPE_ECDSA_KEYPAIR = 0xA0000011 (P-256 / SECP256R1) */
    const uint32_t keytype    = 0xA0000011U;
    const uint32_t key_bitlen = 256U;

    snprintf(key_type_string, sizeof(key_type_string), "0x%08X", keytype);
    snprintf(payload, sizeof(payload), "new %u keytype=%s", key_bitlen, key_type_string);
    payload[sizeof(payload) - 1] = '\0';

    /* Generate key pair in HSM */
    key_serial_t id = hb_st_key_add(NULL, key_description, payload,
                                    (int)(strlen(payload)), 0);
    if (id < 0) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                "hb_st_key_add failed (payload: %s, ret: %ld)\n",
                payload, (long)id);
        return -1;
    }

    /* Export public key: X[32]||Y[32] (uncompressed, big-endian) */
    int64_t ret = hb_st_pubkey_read(id, (char *)pubkey_out,
                                    SA_FCH_ECDH_PUBKEY_SIZE);
    if (ret < 0) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                "hb_st_pubkey_read failed (hsm_id: %ld, ret: %ld)\n",
                (long)id, (long)ret);
        hb_st_key_invalidate(id);
        return -1;
    }

#ifdef BUILD_FCH_TEST
    /* In test builds: read private key and print both keys for SSK traceability.
     * Private key is local to this block — it is never returned to the caller. */
    uint8_t privkey_buf[FCH_ECDH_PRIVKEY_SIZE] = {0};
    ret = hb_st_skey_read(id, (char *)privkey_buf, FCH_ECDH_PRIVKEY_SIZE);
    if (ret >= 0) {
        fch_print_pubkey(pubkey_out);
        fch_print_privkey(privkey_buf);
    } else {
        fprintf(stderr, "[FCH TEST] hb_st_skey_read failed (ret: %ld) — skipping key print\n",
                (long)ret);
    }
    /* Zero out private key buffer immediately after use */
    memset(privkey_buf, 0, sizeof(privkey_buf));
#endif /* BUILD_FCH_TEST */

    return 0;
}


#include "fch_ecdh_keygen.hpp"
#include <sa_fch_api.hpp>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <hb_st_key_manager.h>

/*---------------------------------------------------------------------------
 * File-scope helpers: print public and private key as hex to stdout/log
 *
 * Called once after successful key generation so that both key components
 * are visible in build/integration logs for SSK derivation traceability.
 *---------------------------------------------------------------------------*/
static void fch_print_pubkey(const uint8_t *pubkey)
{
    fprintf(stdout, "[FCH ECDH] Host Public Key (P-256, 64 bytes):\n");
    fprintf(stdout, "  X[32]: ");
    for (int i = 0; i < 32; i++) {
        fprintf(stdout, "%02X%s", pubkey[i], (i < 31) ? " " : "\n");
    }
    fprintf(stdout, "  Y[32]: ");
    for (int i = 32; i < 64; i++) {
        fprintf(stdout, "%02X%s", pubkey[i], (i < 63) ? " " : "\n");
    }
    fflush(stdout);
}

static void fch_print_privkey(const uint8_t *privkey)
{
    fprintf(stdout, "[FCH ECDH] Host Private Key (P-256 scalar, 32 bytes):\n");
    fprintf(stdout, "  d[32]: ");
    for (int i = 0; i < 32; i++) {
        fprintf(stdout, "%02X%s", privkey[i], (i < 31) ? " " : "\n");
    }
    fflush(stdout);
}

