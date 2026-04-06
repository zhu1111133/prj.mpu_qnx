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
 * Called by camera application via libfchsec.so API. No direct sensor access.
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
#define FCH_ECDH_PRIVKEY_SIZE        32U

/* TEE_TYPE_ECDSA_KEYPAIR: Horizon HSM key type for P-256 / SECP256R1 keypair
 * generation. Value comes from the J6B TEE internal API specification. */
#define FCH_TEE_TYPE_ECDSA_KEYPAIR   0xA0000011U

/* -----------------------------------------------------------------------
 * Module-internal state — HSM key handle stored for fch_ssk.cpp use
 * ----------------------------------------------------------------------- */

/** HSM key_serial_t for the host P-256 keypair generated last */
static key_serial_t g_host_keypair_id = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);

/**
 * @brief Return the HSM key handle for the host ECDH keypair (inter-module only).
 *        Not exposed in any public header.
 */
extern "C" key_serial_t fch_get_host_keypair_id(void)
{
    return g_host_keypair_id;
}

/*---------------------------------------------------------------------------
 * Print helpers — compiled only when BUILD_FCH_TEST is ON.
 * Guarded to avoid unused-function warnings in production builds.
 *---------------------------------------------------------------------------*/
#ifdef BUILD_FCH_TEST
static void fch_print_pubkey(const uint8_t *pubkey)
{
    uint32_t i;
    fprintf(stdout, "[FCH ECDH] Host Public Key (P-256, 64 bytes):\n");
    fprintf(stdout, "  X[32]: ");
    for (i = 0U; i < SA_FCH_P256_SCALAR_SIZE; i++) {
        fprintf(stdout, "%02X%s", pubkey[i],
                (i < (SA_FCH_P256_SCALAR_SIZE - 1U)) ? " " : "\n");
    }
    fprintf(stdout, "  Y[32]: ");
    for (i = SA_FCH_P256_SCALAR_SIZE; i < SA_FCH_ECDH_PUBKEY_SIZE; i++) {
        fprintf(stdout, "%02X%s", pubkey[i],
                (i < (SA_FCH_ECDH_PUBKEY_SIZE - 1U)) ? " " : "\n");
    }
    fflush(stdout);
}

static void fch_print_privkey(const uint8_t *privkey)
{
    uint32_t i;
    fprintf(stdout, "[FCH ECDH] Host Private Key (P-256 scalar, 32 bytes):\n");
    fprintf(stdout, "  d[32]: ");
    for (i = 0U; i < FCH_ECDH_PRIVKEY_SIZE; i++) {
        fprintf(stdout, "%02X%s", privkey[i],
                (i < (FCH_ECDH_PRIVKEY_SIZE - 1U)) ? " " : "\n");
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
 * the caller camera application. It is only read via hb_st_skey_read() and
 * printed when BUILD_FCH_TEST is ON.
 *
 * clock_gettime(CLOCK_MONOTONIC) is used to build a unique HSM key
 * description string, preventing collisions if this function is called
 * multiple times in the same session.
 *
 * @param[out] pubkey_out  Caller buffer >= SA_FCH_ECDH_PUBKEY_SIZE (64) bytes.
 *
 * @return SA_FCH_SUCCESS       on success.
 * @return SA_FCH_ERR_HSM_FAILED on null input or any HSM operation failure.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_04
 */
extern "C" int32_t SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out)
{
    int32_t      ret               = SA_FCH_ERR_HSM_FAILED;
    key_serial_t id                = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);
    int64_t      rd_ret            = 0;
    char         key_description[32];
    char         key_type_string[11]; /* "0xAAAAAAAA\0" */
    char         payload[100];
    struct timespec spec;

    if (pubkey_out == nullptr) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateECDHKeypair: NULL output buffer\n");
        goto done;
    }

    /* Unique key description via monotonic clock — avoids HSM key ID collisions
     * when called multiple times. */
    (void)memset(key_description, 0, sizeof(key_description));
    clock_gettime(CLOCK_MONOTONIC, &spec);
    snprintf(key_description, sizeof(key_description), "%ld.%ld",
             (long)spec.tv_sec, spec.tv_nsec);

    snprintf(key_type_string, sizeof(key_type_string), "0x%08X", FCH_TEE_TYPE_ECDSA_KEYPAIR);
    snprintf(payload, sizeof(payload), "new %u keytype=%s",
             (unsigned int)SA_FCH_P256_KEYBITLEN, key_type_string);
    payload[sizeof(payload) - 1U] = '\0';

    /* Generate key pair in HSM */
    id = hb_st_key_add(NULL, key_description, payload, (int)(strlen(payload)), 0);
    if (id < 0) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                "hb_st_key_add failed (payload: %s, ret: %ld)\n",
                payload, (long)id);
        goto done;
    }

    /* Store key handle for fch_ssk.cpp inter-module use */
    g_host_keypair_id = id;

    /* Export public key: X[32]||Y[32] (uncompressed, big-endian) */
    rd_ret = hb_st_pubkey_read(id, (char *)pubkey_out, SA_FCH_ECDH_PUBKEY_SIZE);
    if (rd_ret < 0) {
        fprintf(stderr, "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                "hb_st_pubkey_read failed (hsm_id: %ld, ret: %ld)\n",
                (long)id, (long)rd_ret);
        hb_st_key_invalidate(id);
        g_host_keypair_id = static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);
        goto done;
    }

#ifdef BUILD_FCH_TEST
    {
        /* In test builds: read private key and print both keys for SSK traceability.
         * Private key is local to this block — it is never returned to the caller. */
        uint8_t privkey_buf[FCH_ECDH_PRIVKEY_SIZE] = {0};
        int64_t priv_ret = hb_st_skey_read(id, (char *)privkey_buf, FCH_ECDH_PRIVKEY_SIZE);
        if (priv_ret >= 0) {
            fch_print_pubkey(pubkey_out);
            fch_print_privkey(privkey_buf);
        } else {
            fprintf(stderr, "[FCH TEST] hb_st_skey_read failed (ret: %ld) — skipping key print\n",
                    (long)priv_ret);
        }
        /* Zero out private key buffer immediately after use */
        memset(privkey_buf, 0, sizeof(privkey_buf));
    }
#endif /* BUILD_FCH_TEST */

    ret = SA_FCH_SUCCESS;
done:
    return ret;
}

