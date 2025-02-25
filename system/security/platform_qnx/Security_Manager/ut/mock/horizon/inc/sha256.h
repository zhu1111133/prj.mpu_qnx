#pragma once

#include <cstdint>
#include <iterator>

/**
 * \brief          The SHA-256 context structure.
 *
 *                 The structure is used both for SHA-256 and for SHA-224
 *                 checksum calculations. The choice between these two is
 *                 made in the call to armce_sha256_starts_ret().
 */
typedef struct armce_sha256_context {
    uint32_t total[2];        /*!< The number of Bytes processed.  */
    uint32_t state[8];        /*!< The intermediate digest state.  */
    unsigned char buffer[64]; /*!< The data block being processed. */
    int is224;                /*!< Determines which function to use:
                                   0: Use SHA-256, or 1: Use SHA-224. */
} armce_sha256_context;

int armce_sha256_init(armce_sha256_context *ctx);
int armce_sha256_starts(armce_sha256_context *ctx, int is224);
int armce_sha256_update(armce_sha256_context *ctx, const unsigned char *input,
                        size_t ilen);
int armce_sha256_final(armce_sha256_context *ctx, unsigned char output[32]);
int armce_sha256_free(armce_sha256_context *ctx);
int armce_sha256_clone(armce_sha256_context *dst,
                       const armce_sha256_context *src);