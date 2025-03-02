/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

#ifndef __SHA256_H
#define __SHA256_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define ARMCE_SHA256_HASH_SIZE	(32u)

/** Byte Reading Macros
 *
 * Given a multi-byte integer \p x, ARMCE_BYTE_n retrieves the n-th
 * byte from x, where byte 0 is the least significant byte.
 */
#define ARMCE_BYTE_0( x ) ( (uint8_t) (   ( x )         & 0xff ) )
#define ARMCE_BYTE_1( x ) ( (uint8_t) ( ( ( x ) >> 8  ) & 0xff ) )
#define ARMCE_BYTE_2( x ) ( (uint8_t) ( ( ( x ) >> 16 ) & 0xff ) )
#define ARMCE_BYTE_3( x ) ( (uint8_t) ( ( ( x ) >> 24 ) & 0xff ) )

#define ARMCE_PUT_UINT32_BE( n, data, offset )                \
{                                                               \
    ( data )[( offset )    ] = ARMCE_BYTE_3( n );             \
    ( data )[( offset ) + 1] = ARMCE_BYTE_2( n );             \
    ( data )[( offset ) + 2] = ARMCE_BYTE_1( n );             \
    ( data )[( offset ) + 3] = ARMCE_BYTE_0( n );             \
}

/**
 * \brief          The SHA-256 context structure.
 *
 *                 The structure is used both for SHA-256 and for SHA-224
 *                 checksum calculations. The choice between these two is
 *                 made in the call to armce_sha256_starts_ret().
 */
typedef struct armce_sha256_context {
    uint32_t total[2];          /*!< The number of Bytes processed.  */
    uint32_t state[8];          /*!< The intermediate digest state.  */
    unsigned char buffer[64];   /*!< The data block being processed. */
    int is224;                  /*!< Determines which function to use:
                                     0: Use SHA-256, or 1: Use SHA-224. */
} armce_sha256_context;

int armce_sha256_init(armce_sha256_context *ctx);
int armce_sha256_starts(armce_sha256_context *ctx,
                            int is224);
int armce_sha256_update(armce_sha256_context *ctx,
                            const unsigned char *input,
                            size_t ilen);
int armce_sha256_final(armce_sha256_context *ctx,
                            unsigned char output[32]);
int armce_sha256_free(armce_sha256_context *ctx);
int armce_sha256_clone(armce_sha256_context *dst,
                           const armce_sha256_context *src);
#ifdef __cplusplus
}
#endif

#endif /*__SHA_256_H*/
