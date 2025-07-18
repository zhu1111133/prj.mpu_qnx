// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2019, Linaro Limited
 * Copyright (C) 2021, Huawei Technologies Co., Ltd
 */

#include "crypto_accel.h"
#include "aes_com_armv8a_ce.h"

void armce_aes_init(armce_aes_context *ctx)
{
	memset(ctx, 0, sizeof(*ctx));
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_free(armce_aes_context *ctx)
{
	memset(ctx, 0, sizeof(*ctx));
}

void armce_copy_armce_aes_context(armce_aes_context *dst,
						 armce_aes_context *src)
{
	*dst = *src;
}

int armce_aes_setkey_enc(armce_aes_context *ctx, const unsigned char *key,
			   size_t keybits)
{
	assert(ctx && key);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (keybits != 128 && keybits != 192 && keybits != 256)
		return -1;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (crypto_accel_aes_expand_keys(key, keybits / 8, ctx->key, NULL,
					 sizeof(ctx->key), &ctx->round_count))
		return -1;

	return 0;
}

int armce_aes_setkey_dec(armce_aes_context *ctx, const unsigned char *key,
			   size_t keybits)
{
	uint32_t enc_key[sizeof(ctx->key)] = { 0 };

	assert(ctx && key);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (keybits != 128 && keybits != 192 && keybits != 256)
		return -1;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (crypto_accel_aes_expand_keys(key, keybits / 8, enc_key, ctx->key,
					 sizeof(ctx->key), &ctx->round_count))
		return -1;

	return 0;
}

