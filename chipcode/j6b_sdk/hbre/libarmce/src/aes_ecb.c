// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2019, Linaro Limited
 * Copyright (C) 2021, Huawei Technologies Co., Ltd
 */

#include "aes_com_armv8a_ce.h"
#include "crypto_accel.h"
#include "aes_ecb.h"

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief ecb encryption and decryption
 * 
 * @param[in] ctx: aes context
 * @param[in] mode: aes encryption or decryption mode 
 * @param[in] input: the intput data
 * @param[out] output: the output data
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int armce_aes_crypt_ecb(armce_aes_context *ctx, int mode,
			  const unsigned char input[16],
			  unsigned char output[16])

{
	if (mode == ARMCE_AES_ENCRYPT)
		crypto_accel_aes_ecb_enc(output, input, ctx->key,
					 ctx->round_count, 1);
	else
		crypto_accel_aes_ecb_dec(output, input, ctx->key,
					 ctx->round_count, 1);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_ecb_init(struct armce_aes_ecb_ctx *c,
				    int mode, const uint8_t *key1,
				    size_t key1_len)
{
	int armce_res = 0;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (key1_len != 16 && key1_len != 24 && key1_len != 32) {
        printf("The input key1_len must be 16/24/32\n");
		return -1;
    }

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
int armce_aes_ecb_update(struct armce_aes_ecb_ctx *c,
				      const uint8_t *data, size_t len,
				      uint8_t *dst)
{
	size_t block_size = ARMCE_AES_BLOCK_SIZE;
	size_t offs = 0;

	if (len % block_size) {
        printf("The input len is invaild\n");
		return -1;
    }

	for (offs = 0; offs < len; offs += block_size) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (armce_aes_crypt_ecb(&c->aes_ctx, c->armce_mode,
					  data + offs, dst + offs)) {
            printf("aes ecb update failed\n");
			return -1;
        }
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_ecb_final(struct armce_aes_ecb_ctx *ctx)
{
    memset(ctx, 0, sizeof(*ctx));
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_ecb_free_ctx(struct armce_aes_ecb_ctx *ctx)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ctx);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_ecb_alloc_ctx(struct armce_aes_ecb_ctx **ctx_ret)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	*ctx_ret = (struct armce_aes_ecb_ctx *)calloc(1, sizeof(struct armce_aes_ecb_ctx));
	if (NULL == (*ctx_ret))
		return -1;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_ecb_copy_state(struct armce_aes_ecb_ctx *dst,
				    struct armce_aes_ecb_ctx *src)
{
	dst->armce_mode = src->armce_mode;
	armce_copy_armce_aes_context(&dst->aes_ctx, &src->aes_ctx);
}

