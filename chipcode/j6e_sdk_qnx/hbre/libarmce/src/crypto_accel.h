/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

#ifndef __CRYPTO_CRYPTO_ACCEL_H
#define __CRYPTO_CRYPTO_ACCEL_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

int crypto_accel_aes_expand_keys(const void *key, size_t key_len,
					void *enc_key, void *dec_key,
					size_t expanded_key_len,
					int *round_count);

void crypto_accel_aes_ecb_enc(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count);
void crypto_accel_aes_ecb_dec(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count);

void crypto_accel_aes_cbc_enc(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count, void *iv);
void crypto_accel_aes_cbc_dec(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count, void *iv);

void crypto_accel_aes_ctr_be_enc(void *out, const void *in, const void *key,
				 int round_count,
				 int block_count, void *iv);

void crypto_accel_aes_xts_enc(void *out, const void *in, const void *key1,
			      int round_count,
			      int block_count, const void *key2,
			      void *tweak);
void crypto_accel_aes_xts_dec(void *out, const void *in, const void *key1,
			      int round_count,
			      int block_count, const void *key2,
			      void *tweak);

void crypto_accel_sha256_compress(uint32_t state[8], const void *src,
				  unsigned int block_count);

static inline uint32_t thread_kernel_enable_vfp(void) { return 0; }
static inline void thread_kernel_disable_vfp(uint32_t state) {}
#endif /*__CRYPTO_CRYPTO_ACCEL_H*/
