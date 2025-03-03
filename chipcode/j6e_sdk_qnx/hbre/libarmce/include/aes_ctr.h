/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

#ifndef __AES_CTR_H
#define __AES_CTR_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "aes_com_armv8a_ce.h"

struct armce_aes_ctr_ctx {
	armce_aes_context aes_ctx;
	size_t nc_off;
	unsigned char counter[ARMCE_AES_BLOCK_SIZE];
	unsigned char block[ARMCE_AES_BLOCK_SIZE];
};


int armce_aes_ctr_init(struct armce_aes_ctr_ctx *c, int mode,
				    const uint8_t *key1, size_t key1_len,
				    const uint8_t *iv, size_t iv_len,
                    const uint8_t *bv, size_t bv_len);
int armce_aes_ctr_update(struct armce_aes_ctr_ctx *c,
				      const uint8_t *data, size_t len,
				      uint8_t *dst);
void armce_aes_ctr_final(struct armce_aes_ctr_ctx *ctx);
int armce_aes_ctr_alloc_ctx(struct armce_aes_ctr_ctx **ctx_ret);
void armce_aes_ctr_free_ctx(struct armce_aes_ctr_ctx *ctx);
void armce_aes_ctr_copy_state(struct armce_aes_ctr_ctx *dst,
				    struct armce_aes_ctr_ctx *src);

#ifdef __cplusplus
}
#endif

#endif /*__AES_CTR_H*/
