/*
 * fch_ecdh_keygen.hpp
 * ECDH P-256 Key Pair Generation API
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#ifndef FCH_ECDH_KEYGEN_HPP
#define FCH_ECDH_KEYGEN_HPP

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
 * @brief Generate a P-256 ECDH key pair in HSM and return the public key.
 *
 * The keypair is generated via hb_st_key_add() inside the Horizon HSM.
 * Only the public key (64 bytes, X[32]||Y[32]) is returned to the caller.
 * The private key never leaves the Security Component.
 *
 * When built with BUILD_FCH_TEST=ON, both keys are printed to stdout
 * for diagnostics and SSK derivation traceability.
 *
 * @param[out] pubkey_out  Caller-allocated buffer >= SA_FCH_ECDH_PUBKEY_SIZE (64) bytes.
 * @return SA_FCH_SUCCESS on success, SA_FCH_ERR_HSM_FAILED on failure.
 *
 * @req REQ_SW_SECMANAGER_SECURITY_FCH_04
 */
int32_t SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // FCH_ECDH_KEYGEN_HPP
