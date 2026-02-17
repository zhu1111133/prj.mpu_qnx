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


/**
 * @brief Generate a new ECDH P-256 key pair using HSM and return the public key.
 *
 * The private key is securely stored in the HSM and never exposed. The public key is returned
 * in uncompressed 64-byte format (X || Y, big-endian).
 *
 * @param[out] pubkey_out Output buffer for public key (64 bytes)
 * @return 0 on success, non-zero on failure
 */
int SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out);

#endif // FCH_ECDH_KEYGEN_HPP
