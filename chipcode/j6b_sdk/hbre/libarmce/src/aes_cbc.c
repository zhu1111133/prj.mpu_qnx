// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2019, Linaro Limited
 * Copyright (C) 2021, Huawei Technologies Co., Ltd
 */

#include "aes_com_armv8a_ce.h"
#include "crypto_accel.h"
#include "aes_cbc.h"

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief Cbc encryption and decryption
 * 
 * @param[in] ctx: aes context
 * @param[in] mode: aes encryption and decryption mode
 * @param[in] length:  the data length
 * @param[in] iv: the iv data
 * @param[in] input: the input data
 * @param[out] output: the output data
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
static int armce_aes_crypt_cbc(armce_aes_context *ctx, int mode, size_t length,
			  unsigned char iv[16], const unsigned char *input,
			  unsigned char *output)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (length % 16)
		return -1;

	if (mode == ARMCE_AES_ENCRYPT)
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		crypto_accel_aes_cbc_enc(output, input, ctx->key,
					 ctx->round_count, (int)(length / 16), iv);
	else
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		crypto_accel_aes_cbc_dec(output, input, ctx->key,
					 ctx->round_count, (int)(length / 16), iv);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_cbc_init(struct armce_aes_cbc_ctx *c,
				    int mode, const uint8_t *key1,
				    size_t key1_len,
				    const uint8_t *iv, size_t iv_len)
{
	int armce_res = 0;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (key1_len != 16 && key1_len != 24 && key1_len != 32) {
        printf("The input key1_len must be 16/24/32\n");
		return -1;
    }

    if (iv_len != sizeof(c->iv)) {
        printf("The input iv/iv_len is invaild\n");
		return -1;
    }
	memcpy(c->iv, iv, sizeof(c->iv));

	armce_aes_init(&c->aes_ctx);

	if (mode == ARMCE_AES_ENCRYPT) {
		c->armce_mode = ARMCE_AES_ENCRYPT;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		armce_res = armce_aes_setkey_enc(&c->aes_ctx, key1,
						  key1_len * 8);
	} else if (mode == ARMCE_AES_DECRYPT) {
		c->armce_mode = ARMCE_AES_DECRYPT;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		armce_res = armce_aes_setkey_dec(&c->aes_ctx, key1,
						  key1_len * 8);
    } else {
        printf("The input mode must be ARMCE_AES_ENCRYPT or ARMCE_AES_DECRYPT\n");
        return -1;
    }

	if (armce_res) {
        printf("aes set key enc/dec failed\n");
		return -1;
    }

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_cbc_update(struct armce_aes_cbc_ctx *c,
				      const uint8_t *data, size_t len,
				      uint8_t *dst)
{
	if (armce_aes_crypt_cbc(&c->aes_ctx, c->armce_mode, len, c->iv,
                data, dst)) {

        printf("aes ctr update failed\n");
		return -1;
    }

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_cbc_final(struct armce_aes_cbc_ctx *ctx)
{
	memset(ctx, 0, sizeof(*ctx));
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_cbc_free_ctx(struct armce_aes_cbc_ctx *ctx)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ctx);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_cbc_alloc_ctx(struct armce_aes_cbc_ctx **ctx_ret)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	*ctx_ret = (struct armce_aes_cbc_ctx *)calloc(1, sizeof(struct armce_aes_cbc_ctx));
	if (NULL == (*ctx_ret))
		return -1;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_cbc_copy_state(struct armce_aes_cbc_ctx *dst,
				    struct armce_aes_cbc_ctx *src)
{
	memcpy(dst->iv, src->iv, sizeof(dst->iv));
	dst->armce_mode = src->armce_mode;
	armce_copy_armce_aes_context(&dst->aes_ctx, &src->aes_ctx);
}
