/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

/**
 * @file aes_ecb.h
 *
 * @NO{S06E01C04I}
 * @ASIL{B}
 */

#ifndef __AES_ECB_H
#define __AES_ECB_H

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
 * @struct armce_aes_ecb_ctx
 * Define the descriptor of aes ecb context
 * @NO{S06E01C04}
 */
struct armce_aes_ecb_ctx {
	int armce_mode;					  /**< armce aes mode*/
	struct armce_aes_context aes_ctx; /**< armce aes context*/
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
int armce_aes_ecb_init(struct armce_aes_ecb_ctx *c,
				    int mode, const uint8_t *key1,
				    size_t key1_len);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief Encryption and decryption
 * 
 * @param[in] c: aes context 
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
int armce_aes_ecb_update(struct armce_aes_ecb_ctx *c,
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
void armce_aes_ecb_final(struct armce_aes_ecb_ctx *ctx);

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
int armce_aes_ecb_alloc_ctx(struct armce_aes_ecb_ctx **ctx_ret);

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
void armce_aes_ecb_free_ctx(struct armce_aes_ecb_ctx *ctx);

/**
 * @NO{S06E01C04I}
 * @ASIL{B}
 * @brief copy aes context
 * 
 * @param[in] dst: destination aes context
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
void armce_aes_ecb_copy_state(struct armce_aes_ecb_ctx *dst,
				    struct armce_aes_ecb_ctx *src);

#ifdef __cplusplus
}
#endif

#endif /*__AES_ECB_H*/
