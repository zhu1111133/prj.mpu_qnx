/*
 * fch_ecdh_keygen.hpp
 * ECDH P-256 Key Pair Generation API -- Horizon J6B HSM 
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_ECDH_KEYGEN_HPP
#define FCH_ECDH_KEYGEN_HPP

/* FCH_FUTURE_MODULE: Reserved for future use. Excluded from active build -- see lib/CMakeLists.txt. */
#if 0

#include <stdint.h>

/* key_serial_t: HSM key handle used by hb_st_key_add / hb_st_pubkey_read */
#ifdef __QNX__
typedef long key_serial_t;
#else
#include <sys/types.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Generate an ephemeral P-256 ECDH key pair in the Horizon J6B HSM and
 *        return the uncompressed public key (64 bytes, X[32]||Y[32]).
 *
 * Uses hb_st_key_add() with type TEE_TYPE_ECDSA_KEYPAIR (0xA1000041).
 * The HSM key handle (key_serial_t) is stored internally for fch_ssk.cpp.
 * When built with BUILD_FCH_TEST, private key bytes are also printed.
 *
 * @param[out] pubkey_out  Caller buffer >= SA_FCH_ECDH_PUBKEY_SIZE (64) bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_HSM_FAILED on failure.
 * @req REQ_SW_SYSTEM_SECURITY_FCH_04
 */
int32_t SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out);

/**
 * @brief Return the HSM key handle set by SA_FCH_GenerateECDHKeypair().
 *        Used internally by fch_ssk.cpp for ECDH shared-secret derivation.
 * @return key_serial_t handle, or SA_FCH_HSM_INVALID_KEY_ID if not set.
 */
key_serial_t fch_get_host_keypair_id(void);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* FCH_FUTURE_MODULE */

#endif /* FCH_ECDH_KEYGEN_HPP */
