// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2019, Linaro Limited
 * Copyright (C) 2021, Huawei Technologies Co., Ltd
 */

#include "aes_com_armv8a_ce.h"
#include "crypto_accel.h"
#include "aes_ctr.h"

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief update ctr data
 * 
 * @param[in] stream_block: the stream block
 * @param[in] ctx: aes context 
 * @param[in] nonce_counter: nonce counter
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
static void next_ctr(unsigned char stream_block[16], armce_aes_context *ctx,
		     unsigned char nonce_counter[16])
{
	const unsigned char zeroes[16] = { 0 };

	crypto_accel_aes_ctr_be_enc(stream_block, zeroes, ctx->key,
				    ctx->round_count, 1, nonce_counter);
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief ctr encryption and decryption
 * 
 * @param[in] ctx: aes context 
 * @param[in] length: the data length
 * @param[in] nc_off: the nonce offset
 * @param[in] nonce_counter: the nonce counter
 * @param[in] stream_block: the stream_block
 * @param[in] input: the input data
 * @param[out] output: the out data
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
static int armce_aes_crypt_ctr(armce_aes_context *ctx, size_t length,
			  size_t *nc_off, unsigned char nonce_counter[16],
			  unsigned char stream_block[16],
			  const unsigned char *input, unsigned char *output)
{
	size_t offs = 0;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (*nc_off >= 16)
		return -1;

	/*
	 * If the stream_block is in use, continue until done or
	 * stream_block is consumed.
	 */
	while (*nc_off) {
		output[offs] = stream_block[*nc_off] ^ input[offs];
		offs++;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		*nc_off = (*nc_off + 1) % 16;
		if (offs == length)
			return 0;
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((length - offs) >= 16) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		size_t block_count = (length - offs) / 16;

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		crypto_accel_aes_ctr_be_enc(output + offs, input + offs,
					    ctx->key, ctx->round_count,
					    (int)block_count, nonce_counter);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		offs += block_count * 16;
	}

	while (offs < length) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (0 == *nc_off)
			next_ctr(stream_block, ctx, nonce_counter);
		output[offs] = stream_block[*nc_off] ^ input[offs];
		offs++;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		*nc_off = (*nc_off + 1) % 16;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_ctr_init(struct armce_aes_ctr_ctx *c, int mode,
				    const uint8_t *key1, size_t key1_len,
				    const uint8_t *iv, size_t iv_len,
                    const uint8_t *bv, size_t bv_len)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (key1_len != 16 && key1_len != 24 && key1_len != 32) {
        printf("The input key1_len must be 16/24/32\n");
		return -1;
    }

    if (iv_len != sizeof(c->counter)) {
        printf("The input iv/iv_len is invaild\n");
		return -1;
    }
	memcpy(c->counter, iv, sizeof(c->counter));

    if (bv_len != sizeof(c->block)) {
        printf("The input bv/bv_len is invaild\n");
		return -1;
    }
	memcpy(c->block, bv, sizeof(c->block));

	armce_aes_init(&c->aes_ctx);
	c->nc_off = 0;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (armce_aes_setkey_enc(&c->aes_ctx, key1, key1_len * 8)) {
        printf("aes set key enc failed\n");
		return -1;
    }

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_ctr_update(struct armce_aes_ctr_ctx *c,
				      const uint8_t *data, size_t len,
				      uint8_t *dst)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (armce_aes_crypt_ctr(&c->aes_ctx, len, &c->nc_off, c->counter,
                c->block, data, dst)) {
        printf("aes ctr update failed\n");
		return -1;
    }

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_ctr_final(struct armce_aes_ctr_ctx *ctx)
{
	memset(ctx, 0, sizeof(*ctx));
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_ctr_free_ctx(struct armce_aes_ctr_ctx *ctx)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ctx);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_ctr_alloc_ctx(struct armce_aes_ctr_ctx **ctx_ret)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	*ctx_ret = (struct armce_aes_ctr_ctx *)calloc(1, sizeof(struct armce_aes_ctr_ctx));
	if (NULL == (*ctx_ret))
		return -1;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_ctr_copy_state(struct armce_aes_ctr_ctx *dst,
				    struct armce_aes_ctr_ctx *src)
{
	memcpy(dst->counter, src->counter, sizeof(dst->counter));
	memcpy(dst->block, src->block, sizeof(dst->block));
	dst->nc_off = src->nc_off;
	armce_copy_armce_aes_context(&dst->aes_ctx, &src->aes_ctx);
}


