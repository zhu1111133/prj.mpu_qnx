/*
 * fch_ecdh_keygen.cpp
 * ECDH P-256 Key Pair Generation using HSM
 *
 * Generates an ECDH P-256 key pair and returns the key handle (key_serial_t).
 *
 * Copyright (c) 2026 Robert Bosch GmbH
 */

#include "fch_ecdh_keygen.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <hb_st_key_manager.h>

// This implementation assumes the HSM key manager API can generate a key and export the public part
int SA_FCH_GenerateECDHKeypair(uint8_t *pubkey_out) {
    if (!pubkey_out) return -1;
    char key_description[32] = {0};
    char key_type_string[11];
    char payload[100];
    struct timespec spec;

    clock_gettime(CLOCK_MONOTONIC, &spec);
    time_t seconds = spec.tv_sec;
    long milliseconds = spec.tv_nsec;
    snprintf(key_description, 32, "%ld.%ld", seconds, milliseconds);

    // TEE_TYPE_ECDSA_KEYPAIR is usually 0xA0000011 for P-256
    uint32_t keytype = 0xA0000011;
    uint32_t key_bitlen = 256;
    sprintf(key_type_string, "0x%08X", keytype);
    key_type_string[10] = '\0';
    snprintf(payload, 100, "%s%d%s%s", "new ", key_bitlen, " keytype=", key_type_string);
    payload[99] = '\0';

    key_serial_t id = hb_st_key_add(NULL, key_description, payload, 99, 0);
    if (id < 0) {
        fprintf(stderr, "[FCH ERROR] ECDH key pair generation failed (payload: %s)\n", payload);
        return -1;
    }

    // Export the public key (returns number of bytes read on success, negative on error)
    int64_t ret = hb_st_pubkey_read(id, (char *)pubkey_out, 64);
    if (ret < 0) {
        fprintf(stderr, "[FCH ERROR] Failed to export ECDH public key (id: %ld)\n", (long)id);
        hb_st_key_invalidate(id); // Clean up key if export fails
        return -1;
    }

    // Private key remains in HSM, only public key is returned
    return 0;
}
