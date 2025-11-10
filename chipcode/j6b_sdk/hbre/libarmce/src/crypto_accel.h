/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

#ifndef __CRYPTO_CRYPTO_ACCEL_H
#define __CRYPTO_CRYPTO_ACCEL_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief 
 * 
 * @param[in/out] key: the expand key
 * @param[in/out] key_len: the key length
 * @param[in/out] enc_key: encryption key
 * @param[in/out] dec_key: decryption key
 * @param[in/out] expanded_key_len: the expanded key length
 * @param[in/out] round_count: the round count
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
int crypto_accel_aes_expand_keys(const void *key, size_t key_len,
					void *enc_key, void *dec_key,
					size_t expanded_key_len,
					int *round_count);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes ecb encryption
 * 
 * @param[out] out: the output data 
 * @param[in] in: the input data
 * @param[in] key: encryption key
 * @param[in] round_count: the round count
 * @param[in] block_count: the block count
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
void crypto_accel_aes_ecb_enc(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes ecb decryption
 * 
 * @param[out] out: the output data 
 * @param[in] in: the input data
 * @param[in] key: decryption key
 * @param[in] round_count: the round count
 * @param[in] block_count: the block count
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
void crypto_accel_aes_ecb_dec(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes ecb encryption
 * 
 * @param[out] out: the output data 
 * @param[in] in: the input data
 * @param[in] key: encryption key
 * @param[in] round_count: the round count
 * @param[in] block_count: the block count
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
void crypto_accel_aes_cbc_enc(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count, void *iv);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes ecb decryption
 * 
 * @param[out] out: the output data 
 * @param[in] in: the input data
 * @param[in] key: decryption key
 * @param[in] round_count: the round count
 * @param[in] block_count: the block count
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
void crypto_accel_aes_cbc_dec(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count, void *iv);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes ctr encryption
 * 
 * @param[out] out: the output data 
 * @param[in] in: the input data
 * @param[in] key: encryption key
 * @param[in] round_count: the round count
 * @param[in] block_count: the block count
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
void crypto_accel_aes_ctr_be_enc(void *out, const void *in, const void *key,
				 int round_count,
				 int block_count, void *iv);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes xts encryption
 * 
 * @param[out] out: the output data 
 * @param[in] in: the input data
 * @param[in] key1: encryption key1
 * @param[in] round_count: the round count
 * @param[in] block_count: the block count
 * @param[in] key2: encryption key2
 * @param[in] tweak: the tweak count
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
void crypto_accel_aes_xts_enc(void *out, const void *in, const void *key1,
			      int round_count,
			      int block_count, const void *key2,
			      void *tweak);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes xts decryption
 * 
 * @param[out] out: the output data 
 * @param[in] in: the input data
 * @param[in] key1: decryption key1
 * @param[in] round_count: the round count
 * @param[in] block_count: the block count
 * @param[in] key2: decryption key2
 * @param[in] tweak: the tweak count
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
void crypto_accel_aes_xts_dec(void *out, const void *in, const void *key1,
			      int round_count,
			      int block_count, const void *key2,
			      void *tweak);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief sha256 compress
 * 
 * @param[in] state: the state data
 * @param[in] src:  the src data
 * @param[in] block_count: the block count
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
void crypto_accel_sha256_compress(uint32_t state[8], const void *src,
				  unsigned int block_count);

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief 
 * 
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
/* static inline uint32_t thread_kernel_enable_vfp(void) { return 0; } */

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief 
 * 
 * @param[in/out] state: the state data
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
/* static inline void thread_kernel_disable_vfp(uint32_t state) {} */
#endif /*__CRYPTO_CRYPTO_ACCEL_H*/
