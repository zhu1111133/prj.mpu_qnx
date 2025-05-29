/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

/**
 * @file aes_xts.h
 *
 * @NO{S06E01C04I}
 * @ASIL{B}
 */

#ifndef __AES_XTS_H
#define __AES_XTS_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "aes_com_armv8a_ce.h"

/**
 * @struct rijndael_key
 * Define the descriptor of rijndael key
 * @NO{S06E01C04}
 */
struct rijndael_key {
   uint32_t eK[60], dK[60]; /**< rijndael key */
   int Nr;					/**< rijndael key Nr */
};

/**
 * @struct Symmetric_key
 * Define the descriptor of Symmetric key
 * @NO{S06E01C04}
 */
typedef union Symmetric_key {
   struct rijndael_key rijndael; /**< Symmetric key */
} symmetric_key;

/**
 * @struct symmetric_xts
 * Define the descriptor of symmetric context
 * @NO{S06E01C04}
 */
typedef struct symmetric_xts {
   symmetric_key  key1, key2; /**< Symmetric key */
   int            cipher;     /**< Symmetric cipher */
} symmetric_xts;

/**
 * @struct armce_aes_xts_ctx
 * Define the descriptor of aes xts context
 * @NO{S06E01C04}
 */
struct armce_aes_xts_ctx {
	int cipher_idx;						/**< aes xts cipher idx */
	symmetric_xts state;				/**< symmetric xts state */
	uint8_t tweak[ARMCE_AES_BLOCK_SIZE];/**< aes xts tweak */
};

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Initialization of the encryption and decryption context
 * 
 * @param[in] c: aes context
 * @param[in] key1: encryption and decryption key 
 * @param[in] key1_len: the key length
 * @param[in] key2: encryption and decryption key 
 * @param[in] key2_len: the key length
 * @param[in] iv: the iv data
 * @param[in] iv_len: the iv length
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
int armce_aes_xts_init(struct armce_aes_xts_ctx *c, const uint8_t *key1,
			       size_t key1_len, const uint8_t *key2,
			       size_t key2_len,
			       const uint8_t *iv,
			       size_t iv_len);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Encryption and decryption
 * 
 * @param[in] c: aes context
 * @param[in] mode: aes encryption and decryption mode
 * @param[in] data: update data
 * @param[out] len: the data length 
 * @param[out] dst: output data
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
int armce_aes_xts_update(struct armce_aes_xts_ctx *c, int mode,
				 const uint8_t *data, size_t len, uint8_t *dst);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Data is released after encryption and decryption is complete.
 * 
 * @param[in] ctx: aes context
 * 
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
void armce_aes_xts_final(struct armce_aes_xts_ctx *ctx);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Request encryption and decryption context
 * 
 * @param[in] ctx_ret: aes context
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
int armce_aes_xts_alloc_ctx(struct armce_aes_xts_ctx **ctx_ret);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Release the encryption and decryption context
 * 
 * @param[in] ctx: aes context
 * 
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */

void armce_aes_xts_free_ctx(struct armce_aes_xts_ctx *ctx);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief copy aes context
 * 
 * @param[in/out] dst: destination aes context
 * @param[in/out] src: souece aes context
 * 
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
void armce_aes_xts_copy_state(struct armce_aes_xts_ctx *dst,
			       struct armce_aes_xts_ctx *src);

#ifdef __cplusplus
}
#endif

#endif /*__AES_XTS_H*/
