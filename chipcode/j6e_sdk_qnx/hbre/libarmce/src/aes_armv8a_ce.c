// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2015, 2020 Linaro Limited
 * Copyright (C) 2013 Linaro Ltd <ard.biesheuvel@linaro.org>
 * Copyright (c) 2001-2007, Tom St Denis
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/* LibTomCrypt, modular cryptographic library -- Tom St Denis
 *
 * LibTomCrypt is a library that provides various cryptographic
 * algorithms in a highly modular and flexible manner.
 *
 * The library is free for all purposes without any express
 * guarantee it works.
 *
 * Tom St Denis, tomstdenis@gmail.com, http://libtom.org
 */

/*
 * AES cipher for ARMv8 with Crypto Extensions
 */

#include <crypto_accel.h>
#include <string.h>

#include "aes_armv8a_ce.h"

#define TEE_AES_BLOCK_SIZE  16UL

#define AES_SUCCESS                       (0)
#define AES_ERROR_BAD_PARAMETERS          (-1)

#define IS_ALIGNED(x, a)   (((x) & ((typeof(x))(a) - 1)) == 0)
#define IS_ALIGNED_WITH_TYPE(x, type) \
        (__extension__({ \
                type __is_aligned_y; \
                IS_ALIGNED((uintptr_t)(x), __alignof__(__is_aligned_y)); \
        }))

struct aes_block {
	uint8_t b[TEE_AES_BLOCK_SIZE];
};

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief ror32 operation
 * 
 * @param[in] val: the val data 
 * @param[in] shift: the  shift data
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
static uint32_t ror32(uint32_t val, unsigned int shift)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return (val >> shift) | (val << (32 - shift));
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  expand encryption key
 * 
 * @param[in] enc_key: the encryption key
 * @param[in] key_len: the key length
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void expand_enc_key(uint32_t *enc_key, size_t key_len)
{
	/* The AES key schedule round constants */
	static uint8_t const rcon[] = {
		0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36,
	};
	unsigned int kwords = (unsigned int)(key_len / sizeof(uint32_t));
	unsigned int i = 0;

	for (i = 0; i < sizeof(rcon); i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		uint32_t *rki = enc_key + i * kwords;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		uint32_t *rko = rki + kwords;

        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		rko[0] = ror32(ce_aes_sub(rki[kwords - 1]), 8) ^
			 rcon[i] ^ rki[0];
		rko[1] = rko[0] ^ rki[1];
		rko[2] = rko[1] ^ rki[2];
		rko[3] = rko[2] ^ rki[3];

        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (key_len == 24) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (i >= 7)
				break;
			rko[4] = rko[3] ^ rki[4];
			rko[5] = rko[4] ^ rki[5];
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		} else if (key_len == 32) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (i >= 6)
				break;
			rko[4] = ce_aes_sub(rko[3]) ^ rki[4];
			rko[5] = rko[4] ^ rki[5];
			rko[6] = rko[5] ^ rki[6];
			rko[7] = rko[6] ^ rki[7];
        } else {
            //nothing
        }
	}
}
/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  make decryption key
 * 
 * @param[in] round_count: the round count
 * @param[in] key_enc: the encryption key
 * @param[in] key_dec: the decryption key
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
static void make_dec_key(unsigned int round_count,
			 const struct aes_block *key_enc,
			 struct aes_block *key_dec)
{
	unsigned int i = 0;
	unsigned int j = round_count;

	/*
	 * Generate the decryption keys for the Equivalent Inverse Cipher.
	 * This involves reversing the order of the round keys, and applying
	 * the Inverse Mix Columns transformation on all but the first and
	 * the last ones.
	 */
	j = round_count;

	key_dec[0] = key_enc[j];
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 1, j--; j > 0; i++, j--)
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ce_aes_invert(key_dec + i, key_enc + j);
	key_dec[i] = key_enc[0];
}

int crypto_accel_aes_expand_keys(const void *key, size_t key_len,
					void *enc_key, void *dec_key,
					size_t expanded_key_len,
					int *round_count)
{
	size_t num_rounds = 0;
	/* uint32_t vfp_state = 0; */

	if (NULL == key || NULL == enc_key)
		return AES_ERROR_BAD_PARAMETERS;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (key_len != 16 && key_len != 24 && key_len != 32)
		return AES_ERROR_BAD_PARAMETERS;
#if 0
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (0 == IS_ALIGNED_WITH_TYPE((uintptr_t)enc_key, struct aes_block) ||
	    0 == IS_ALIGNED_WITH_TYPE((uintptr_t)dec_key, struct aes_block))
		return AES_ERROR_BAD_PARAMETERS;
#endif

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	num_rounds = 10 + ((key_len / 8) - 2) * 2;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (expanded_key_len < (num_rounds + 1) * sizeof(struct aes_block))
		return AES_ERROR_BAD_PARAMETERS;

	*round_count = (int)num_rounds;
	memset(enc_key, 0, expanded_key_len);
	memcpy(enc_key, key, key_len);

	/* vfp_state = thread_kernel_enable_vfp(); */

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	expand_enc_key(enc_key, key_len);
	if (NULL != dec_key)
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		make_dec_key((unsigned int)num_rounds, enc_key, dec_key);

	/* thread_kernel_disable_vfp(vfp_state); */

	return AES_SUCCESS;
}

void crypto_accel_aes_ecb_enc(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count)
{
	/* uint32_t vfp_state = 0; */

	assert(out && in && key);

	/* vfp_state = thread_kernel_enable_vfp(); */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ce_aes_ecb_encrypt(out, in, key, round_count, block_count, 1);
	/* thread_kernel_disable_vfp(vfp_state); */
}

void crypto_accel_aes_ecb_dec(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count)
{
	/* uint32_t vfp_state = 0; */

	assert(out && in && key);

	/* vfp_state = thread_kernel_enable_vfp(); */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ce_aes_ecb_decrypt(out, in, key, round_count, block_count, 1);
	/* thread_kernel_disable_vfp(vfp_state); */
}

void crypto_accel_aes_cbc_enc(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count, void *iv)
{
	/* uint32_t vfp_state = 0; */

	assert(out && in && key && iv);

	/* vfp_state = thread_kernel_enable_vfp(); */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ce_aes_cbc_encrypt(out, in, key, round_count, block_count, (uint8_t *)iv);
	/* thread_kernel_disable_vfp(vfp_state); */
}

void crypto_accel_aes_cbc_dec(void *out, const void *in, const void *key,
			      int round_count,
			      int block_count, void *iv)
{
	/* uint32_t vfp_state = 0; */

	assert(out && in && key && iv);

	/* vfp_state = thread_kernel_enable_vfp(); */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ce_aes_cbc_decrypt(out, in, key, round_count, block_count, iv);
	/* thread_kernel_disable_vfp(vfp_state); */
}

void crypto_accel_aes_ctr_be_enc(void *out, const void *in, const void *key,
				 int round_count,
				 int block_count, void *iv)
{
	/* uint32_t vfp_state = 0; */

	assert(out && in && key && iv);

	/* vfp_state = thread_kernel_enable_vfp(); */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ce_aes_ctr_encrypt(out, in, key, round_count, block_count, iv, 1);
	/* thread_kernel_disable_vfp(vfp_state); */
}

void crypto_accel_aes_xts_enc(void *out, const void *in, const void *key1,
			      int round_count,
			      int block_count, const void *key2,
			      void *tweak)
{
	/* uint32_t vfp_state = 0; */

	assert(out && in && key1 && key2 && tweak);

	/* vfp_state = thread_kernel_enable_vfp(); */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ce_aes_xts_encrypt(out, in, key1, round_count, block_count, key2, tweak);
	/* thread_kernel_disable_vfp(vfp_state); */
}

void crypto_accel_aes_xts_dec(void *out, const void *in, const void *key1,
			      int round_count,
			      int block_count, const void *key2,
			      void *tweak)
{
	/* uint32_t vfp_state = 0; */

	assert(out && in && key1 && key2 && tweak);

	/* vfp_state = thread_kernel_enable_vfp(); */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ce_aes_xts_decrypt(out, in, key1, round_count, block_count, key2, tweak);
	/* thread_kernel_disable_vfp(vfp_state); */
}
