/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020 Linaro Limited
 */

/**
 * @file aes_com_armv8a_ce.h
 *
 * @NO{S06E01C04I}
 * @ASIL{B}
 */

#ifndef __COM_ARMV8_CE_H
#define __COM_ARMV8_CE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/**
 * @def armce hash macro definition
 */
#define ARMCE_AES_ENCRYPT     1 /**< AES encryption */
#define ARMCE_AES_DECRYPT     0 /**< AES decryption */
#define ARMCE_AES_BLOCK_SIZE  16UL /**< AES block size */

/**
 * @struct armce_aes_context
 * Define the descriptor of aes  context
 * @NO{S06E01C04}
 */
typedef struct armce_aes_context {
	uint32_t key[60];	/**< AES key. */
	int round_count;    /**< AES round count. */
} armce_aes_context;

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief armce aes init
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
void armce_aes_init(armce_aes_context *ctx);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief armce aes free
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
void armce_aes_free(armce_aes_context *ctx);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief copy armce aes context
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
void armce_copy_armce_aes_context(armce_aes_context *dst,
						 armce_aes_context *src);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes set encryption key
 * 
 * @param[in] ctx: aes context 
 * @param[in] key: the aes key
 * @param[in] keybits: the  keybits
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
int armce_aes_setkey_enc(armce_aes_context *ctx, const unsigned char *key,
			   size_t keybits);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes set decryption key
 * 
 * @param[in] ctx: aes context 
 * @param[in] key: the aes key
 * @param[in] keybits: the  keybits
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
int armce_aes_setkey_dec(armce_aes_context *ctx, const unsigned char *key,
			   size_t keybits);
#endif /*__COM_ARMV8_CE_H*/
