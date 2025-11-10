/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

/**
 * @file SHA256.h
 *
 * @NO{S06E01C04I}
 * @ASIL{B}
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

/**
 * @def armce hash macro definition
 */
#define ARMCE_SHA256_HASH_SIZE	(32u) /**< SHA256 size. */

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
 * @struct armce_sha256_context
 * The structure is used both for SHA-256 and for SHA-224
 * checksum calculations.
 * @NO{S06E01C04}
 */
typedef struct armce_sha256_context {
    uint32_t total[2];          /**< The number of Bytes processed. */
    uint32_t state[8];          /**< The intermediate digest state. */
    unsigned char buffer[64];   /**< The data block being processed. */
    int is224;                  /**< Determines which function to use:
                                     0: Use SHA-256, or 1: Use SHA-224. */
} armce_sha256_context;

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Initialization of the encryption and decryption context
 * 
 * @param[in] ctx: aes context
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
int armce_sha256_init(armce_sha256_context *ctx);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Start of the encryption and decryption context
 * 
 * @param[in] ctx: aes context
 * @param[in] is224: is 224 or 256
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
int armce_sha256_starts(armce_sha256_context *ctx,
                            int is224);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Encryption and decryption
 * 
 * @param[in] ctx: aes context
 * @param[in] input: update data
 * @param[in] ilen: the data length
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
int armce_sha256_update(armce_sha256_context *ctx,
                            const unsigned char *input,
                            size_t ilen);
                            
/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Data is released after encryption and decryption is complete.
 * 
 * @param[in] ctx: aes context 
 * @param[in] output: output data
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
int armce_sha256_final(armce_sha256_context *ctx,
                            unsigned char output[32]);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Release the encryption and decryption context
 * 
 * @param[in] ctx: aes context
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
int armce_sha256_free(armce_sha256_context *ctx);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief copy aes context
 * 
 * @param[out] dst: destination aes context
 * @param[in] src: souece aes context
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
int armce_sha256_clone(armce_sha256_context *dst,
                           const armce_sha256_context *src);
#ifdef __cplusplus
}
#endif

#endif /*__SHA_256_H*/
