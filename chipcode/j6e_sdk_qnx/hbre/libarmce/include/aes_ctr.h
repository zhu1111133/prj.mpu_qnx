/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

/**
 * @file aes_ctr.h
 *
 * @NO{S06E01C04I}
 * @ASIL{B}
 */

#ifndef __AES_CTR_H
#define __AES_CTR_H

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
 * @struct armce_aes_ctr_ctx
 * Define the descriptor of aes ctr context
 * @NO{S06E01C04}
 */
struct armce_aes_ctr_ctx {
	armce_aes_context aes_ctx;					/**< armce aes context*/
	size_t nc_off;								/**< armce aes ctr nc_off*/
	unsigned char counter[ARMCE_AES_BLOCK_SIZE];/**< armce aes ctr counter*/
	unsigned char block[ARMCE_AES_BLOCK_SIZE];  /**< armce aes ctr block*/
};

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Initialization of the encryption and decryption context
 * 
 * @param[in] c: aes context
 * @param[in] mode: aes encryption or decryption mode
 * @param[in] key1: encryption and decryption key
 * @param[in] key1_len: the key length
 * @param[in] iv: the iv data
 * @param[in] iv_len: the iv length 
 * @param[in] bv: the bv data
 * @param[in] bv_len: the bv length 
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
int armce_aes_ctr_init(struct armce_aes_ctr_ctx *c, int mode,
				    const uint8_t *key1, size_t key1_len,
				    const uint8_t *iv, size_t iv_len,
                    const uint8_t *bv, size_t bv_len);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Encryption and decryption
 * 
 * @param[in] c: aes context
 * @param[in] data: update data
 * @param[in] len: the data length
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
int armce_aes_ctr_update(struct armce_aes_ctr_ctx *c,
				      const uint8_t *data, size_t len,
				      uint8_t *dst);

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
void armce_aes_ctr_final(struct armce_aes_ctr_ctx *ctx);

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
int armce_aes_ctr_alloc_ctx(struct armce_aes_ctr_ctx **ctx_ret);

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
void armce_aes_ctr_free_ctx(struct armce_aes_ctr_ctx *ctx);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief copy aes context
 * 
 * @param[out] dst: destination aes context
 * @param[in] src: souece aes context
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
void armce_aes_ctr_copy_state(struct armce_aes_ctr_ctx *dst,
				    struct armce_aes_ctr_ctx *src);

#ifdef __cplusplus
}
#endif

#endif /*__AES_CTR_H*/
