/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020 Linaro Limited
 */

/**
 * @file aes_cbc.h
 *
 * @NO{S06E01C04}
 * @ASIL{B}
 */

#ifndef __AES_ARMV8_CE_H
#define __AES_ARMV8_CE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>

/* Prototypes for assembly functions */

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief ce aes sub
 * 
 * @param[in/out] in: input data 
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
uint32_t ce_aes_sub(uint32_t in);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes sub
 * 
 * @param[out] dst: destination data
 * @param[in] src: souece data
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
void ce_aes_invert(void *dst, const void *src);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  aes ecb encrypt
 * 
 * @param[out] out: tht output data
 * @param[in] in: the input data
 * @param[in] rk: the rk data
 * @param[in] rounds: the rounds data
 * @param[in] blocks: the blocks data
 * @param[in] first: is first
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
void ce_aes_ecb_encrypt(uint8_t out[], uint8_t const in[], uint8_t const rk[],
			int rounds, int blocks, int first);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  aes ecb decrypt
 * 
 * @param[out] out: tht output data
 * @param[in] in: the input data
 * @param[in] rk: the rk data
 * @param[in] rounds: the rounds data
 * @param[in] blocks: the blocks data
 * @param[in] first: is first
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
void ce_aes_ecb_decrypt(uint8_t out[], uint8_t const in[], uint8_t const rk[],
			int rounds, int blocks, int first);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  aes cbc encrypt
 * 
 * @param[out] out: tht output data
 * @param[in] in: the input data
 * @param[in] rk: the rk data
 * @param[in] rounds: the rounds data
 * @param[in] blocks: the blocks data
 * @param[in] iv: the iv data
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
void ce_aes_cbc_encrypt(uint8_t out[], uint8_t const in[], uint8_t const rk[],
			int rounds, int blocks, uint8_t iv[]);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  aes cbc decrypt
 * 
 * @param[out] out: tht output data
 * @param[in] in: the input data
 * @param[in] rk: the rk data
 * @param[in] rounds: the rounds data
 * @param[in] blocks: the blocks data
 * @param[in] iv: the iv data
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
void ce_aes_cbc_decrypt(uint8_t out[], uint8_t const in[], uint8_t const rk[],
			int rounds, int blocks, uint8_t iv[]);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  aes ctr encrypt
 * 
 * @param[out] out: tht output data
 * @param[in] in: the input data
 * @param[in] rk: the rk data
 * @param[in] rounds: the rounds data
 * @param[in] blocks: the blocks data
 * @param[in] ctr: the ctr data
 * @param[in] first: is first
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
void ce_aes_ctr_encrypt(uint8_t out[], uint8_t const in[], uint8_t const rk[],
			int rounds, int blocks, uint8_t ctr[], int first);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes xts encrypt
 * 
 * @param[out] out: tht output data
 * @param[in] in: the input data
 * @param[in] rk1: the rk1 data
 * @param[in] rounds: the rounds data
 * @param[in] blocks: the blocks data
 * @param[in] rk2: the rk2 data
 * @param[in] iv: the iv data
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
void ce_aes_xts_encrypt(uint8_t out[], uint8_t const in[], uint8_t const rk1[],
			int rounds, int blocks, uint8_t const rk2[],
			uint8_t iv[]);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes xts decrypt
 * 
 * @param[out] out: tht output data
 * @param[in] in: the input data
 * @param[in] rk1: the rk1 data
 * @param[in] rounds: the rounds data
 * @param[in] blocks: the blocks data
 * @param[in] rk2: the rk2 data
 * @param[in] iv: the iv data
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
void ce_aes_xts_decrypt(uint8_t out[], uint8_t const in[], uint8_t const rk1[],
			int rounds, int blocks, uint8_t const rk2[],
			uint8_t iv[]);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief 
 * 
 * @param[out] out: tht output data
 * @param[in] op1: tht op1 data
 * @param[in] op2: tht op2 data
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
void ce_aes_xor_block(uint8_t out[], uint8_t const op1[], uint8_t const op2[]);
#endif /*__AES_ARMV8_CE_H*/
