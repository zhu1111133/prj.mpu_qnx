/*
 * fch_ecdh_keygen.cpp
 * ECDH P-256 Key Pair Generation using Horizon J6B HSM
 *
 * Generates an ephemeral ECDH P-256 key pair via hb_st_key_add() using the
 * correct key type TEE_TYPE_ECDSA_KEYPAIR (0xA1000041). Only the public key
 * (64 bytes, uncompressed X[32]||Y[32]) is returned to the caller. The
 * private key stays in the HSM global key context (g_ctx, TA-global static).
 *
 * Root-cause fix: the previous failure (hb_st_pubkey_read ret: -10100,
 * HBST_LOAD_ERR_GENERIC) was caused by an incorrect key type constant
 * 0xA0000011 (adjacent to TEE_TYPE_AES=0xA0000010). The correct type is
 * TEE_TYPE_ECDSA_KEYPAIR = 0xA1000041. The TA hobot_km_open_session sets
 * *session = &g_ctx (static global), so keys persist across TEEC sessions.
 *
 * When BUILD_FCH_TEST is defined the private key is also printed to stdout.
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#include "fch_ecdh_keygen.hpp"
#include <sa_fch_api.hpp>
#include <hb_st_key_manager.h>
#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/bio.h>
#include <openssl/ec.h>
#include <openssl/bn.h>
#include <openssl/err.h>

/* Correct ECDSA key pair type (TEE_TYPE_ECDSA_KEYPAIR = 0xA1000041) */
static const uint32_t FCH_TEE_TYPE_ECDSA_KEYPAIR =
    static_cast<uint32_t>(TEE_TYPE_ECDSA_KEYPAIR);

/* HSM key description label and bit length for P-256 */
#define FCH_ECDSA_KEY_DESCRIPTION   "fch_host_ecdh_p256"
#define FCH_ECDSA_KEY_BITLEN        256U

/* PEM buffer size for hb_st_pubkey_read (Horizon S83_Sample PAY_LOAD value) */
#define FCH_HSM_PUBKEY_PEM_BUF_SIZE 4096U

/* Private key size: P-256 scalar = 32 bytes (test builds only) */
#define FCH_ECDH_PRIVKEY_SIZE       32U

/*
 * Module-internal state -- HSM key handle for the host ECDH keypair.
 * Set by SA_FCH_GenerateECDHKeypair(), read by fch_ssk.cpp via
 * fch_get_host_keypair_id().
 */
static key_serial_t g_host_keypair_id =
    static_cast<key_serial_t>(SA_FCH_HSM_INVALID_KEY_ID);

/**
 * @brief Return the module-internal HSM key handle for fch_ssk.cpp use.
 *        Not exposed in any public header.
 */
extern "C" key_serial_t fch_get_host_keypair_id(void)
{
    return g_host_keypair_id;
}

/* -------------------------------------------------------------------------
 * Test-only print helpers
 * ---------------------------------------------------------------------- */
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

static void fch_print_privkey(key_serial_t id)
{
    uint8_t  privbuf[FCH_ECDH_PRIVKEY_SIZE] = {0U};
    int64_t  rd_len;
    uint32_t i;

    rd_len = hb_st_skey_read(id, reinterpret_cast<char *>(privbuf),
                             sizeof(privbuf));
    if (rd_len < 0) {
        /* HSM refuses private key export by design (security policy).
         * Return code -10100 (HBST_LOAD_ERR_GENERIC) is expected on
         * production builds where the key is non-extractable.        */
        fprintf(stdout,
                "[FCH ECDH] Private key export not permitted by HSM "
                "(security policy, ret: %ld) -- expected in production\n",
                static_cast<long>(rd_len));
        return;
    }
    fprintf(stdout, "[FCH ECDH] Host Private Key (P-256 scalar, 32 bytes):\n");
    fprintf(stdout, "  d[32]: ");
    for (i = 0U; i < FCH_ECDH_PRIVKEY_SIZE; i++) {
        fprintf(stdout, "%02X%s", privbuf[i],
                (i < (FCH_ECDH_PRIVKEY_SIZE - 1U)) ? " " : "\n");
    }
    fflush(stdout);
    (void)memset(privbuf, 0, sizeof(privbuf));
}

#endif /* BUILD_FCH_TEST */

/* -------------------------------------------------------------------------
 * Public API
 * ---------------------------------------------------------------------- */

/**
 * @brief Generate an ephemeral P-256 ECDH key pair in the Horizon J6B HSM and
 *        return the uncompressed public key (64 bytes, X[32]||Y[32]).
 *
 * @param[out] pubkey_out  Caller buffer >= SA_FCH_ECDH_PUBKEY_SIZE (64) bytes.
 *
 * @return SA_FCH_SUCCESS       on success.
 * @return SA_FCH_ERR_HSM_FAILED on null input or any HSM operation failure.
 *
 * @req REQ_SW_SYSTEM_SECURITY_FCH_04
 */
extern "C" int32_t SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out)
{
    int32_t      ret = SA_FCH_ERR_HSM_FAILED;
    key_serial_t id;
    int64_t      rd_ret;
    char         payload[100];

    if (pubkey_out == nullptr) {
        fprintf(stderr,
                "[FCH ERROR] SA_FCH_GenerateECDHKeypair: NULL output buffer\n");
        goto done;
    }

    /*
     * Build the hb_st_key_add payload: "new <bitlen> keytype=0x<type_hex>"
     * Buffer is 100 bytes; plen = sizeof(payload)-1 = 99, matching the
     * Horizon S83_Sample libhb_crypto_sample/src/main.c convention.
     */
    (void)snprintf(payload, sizeof(payload), "new %u keytype=0x%08x",
                   FCH_ECDSA_KEY_BITLEN, FCH_TEE_TYPE_ECDSA_KEYPAIR);
    payload[sizeof(payload) - 1U] = '\0';

    fprintf(stdout,
            "[FCH] SA_FCH_GenerateECDHKeypair: generating P-256 keypair "
            "in HSM (type=0x%08x)...\n", FCH_TEE_TYPE_ECDSA_KEYPAIR);

    /* Generate keypair -- TA global key store persists across TEEC sessions */
    id = hb_st_key_add(nullptr, FCH_ECDSA_KEY_DESCRIPTION,
                       payload, sizeof(payload) - 1U, 0);
    if (id < 0) {
        fprintf(stderr,
                "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                "hb_st_key_add failed (ret: %ld)\n",
                static_cast<long>(id));
        goto done;
    }

    /*
     * Export public key — the Horizon J6B HSM returns the key in PEM format.
     * Use a 4096-byte buffer (same as Horizon S83_Sample PAY_LOAD constant).
     * The buffer is static to avoid a large stack frame on embedded targets.
     * Parse the PEM to extract raw X[32]||Y[32] required by the camera app.
     */
    {
        static char pem_buf[FCH_HSM_PUBKEY_PEM_BUF_SIZE];
        (void)memset(pem_buf, 0, FCH_HSM_PUBKEY_PEM_BUF_SIZE);

        rd_ret = hb_st_pubkey_read(id, pem_buf, FCH_HSM_PUBKEY_PEM_BUF_SIZE - 1U);
        if (rd_ret < 0) {
            fprintf(stderr,
                    "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                    "hb_st_pubkey_read failed (hsm_id: %ld, ret: %ld)\n",
                    static_cast<long>(id), static_cast<long>(rd_ret));
            (void)hb_st_key_invalidate(id);
            goto done;
        }
        pem_buf[rd_ret] = '\0'; /* ensure NUL-terminated */

        /* Parse PEM-encoded public key to extract raw X[32]||Y[32] */
        BIO      *bio  = BIO_new_mem_buf(pem_buf, static_cast<int>(rd_ret));
        EVP_PKEY *pkey = (bio != nullptr)
                             ? PEM_read_bio_PUBKEY(bio, nullptr, nullptr, nullptr)
                             : nullptr;
        if (bio != nullptr) { BIO_free(bio); }

        if (pkey == nullptr) {
            ERR_print_errors_fp(stderr);
            fprintf(stderr,
                    "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                    "PEM parse failed for HSM-exported pubkey\n");
            (void)hb_st_key_invalidate(id);
            goto done;
        }

        EC_KEY         *ec   = EVP_PKEY_get1_EC_KEY(pkey);
        const EC_GROUP *grp  = (ec != nullptr) ? EC_KEY_get0_group(ec) : nullptr;
        const EC_POINT *pt   = (ec != nullptr) ? EC_KEY_get0_public_key(ec) : nullptr;
        BIGNUM         *x_bn = BN_new();
        BIGNUM         *y_bn = BN_new();
        int32_t coord_ok = ((grp != nullptr) && (pt != nullptr) &&
                            (x_bn != nullptr) && (y_bn != nullptr) &&
                            (EC_POINT_get_affine_coordinates_GFp(
                                 grp, pt, x_bn, y_bn, nullptr) == 1)) ? 1 : 0;

        if (coord_ok != 0) {
            int xb = BN_num_bytes(x_bn);
            int yb = BN_num_bytes(y_bn);
            if ((xb <= static_cast<int>(SA_FCH_P256_SCALAR_SIZE)) &&
                (yb <= static_cast<int>(SA_FCH_P256_SCALAR_SIZE))) {
                int xb_written;
                int yb_written;
                (void)memset(pubkey_out, 0, SA_FCH_ECDH_PUBKEY_SIZE);
                /* right-align each coordinate in its 32-byte field */
                xb_written = BN_bn2bin(x_bn,
                    pubkey_out + (SA_FCH_P256_SCALAR_SIZE -
                                  static_cast<size_t>(xb)));
                yb_written = BN_bn2bin(y_bn,
                    pubkey_out + SA_FCH_ECDH_PUBKEY_SIZE -
                                  static_cast<size_t>(yb));
                if ((xb_written == xb) && (yb_written == yb)) {
                    g_host_keypair_id = id;
                    ret = SA_FCH_SUCCESS;
                } else {
                    fprintf(stderr,
                            "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                            "BN_bn2bin failed (xb_written=%d xb=%d "
                            "yb_written=%d yb=%d)\n",
                            xb_written, xb, yb_written, yb);
                }
            } else {
                fprintf(stderr,
                        "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                        "unexpected EC coordinate size X=%d Y=%d\n", xb, yb);
            }
        } else {
            ERR_print_errors_fp(stderr);
            fprintf(stderr,
                    "[FCH ERROR] SA_FCH_GenerateECDHKeypair: "
                    "failed to extract EC coordinates\n");
        }

        if (x_bn != nullptr) { BN_free(x_bn); }
        if (y_bn != nullptr) { BN_free(y_bn); }
        if (ec   != nullptr) { EC_KEY_free(ec); }
        EVP_PKEY_free(pkey);

        if (ret != SA_FCH_SUCCESS) {
            (void)hb_st_key_invalidate(id);
            goto done;
        }
    }

#ifdef BUILD_FCH_TEST
    fch_print_pubkey(pubkey_out);
    fch_print_privkey(id);
#endif

    fprintf(stdout,
            "[FCH SUCCESS] SA_FCH_GenerateECDHKeypair: "
            "P-256 keypair in HSM (id=%ld), pubkey exported (64 bytes X||Y)\n",
            static_cast<long>(id));

done:
    return ret;
}