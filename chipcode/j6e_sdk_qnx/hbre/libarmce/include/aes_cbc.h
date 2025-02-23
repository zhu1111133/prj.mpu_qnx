/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

#ifndef __AES_CBC_H
#define __AES_CBC_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "aes_com_armv8a_ce.h"

struct armce_aes_cbc_ctx {
	int armce_mode;
	armce_aes_context aes_ctx;
	unsigned char iv[ARMCE_AES_BLOCK_SIZE];
};

int armce_aes_cbc_init(struct armce_aes_cbc_ctx *c,
				    int mode, const uint8_t *key1,
				    size_t key1_len,
				    const uint8_t *iv, size_t iv_len);
int armce_aes_cbc_update(struct armce_aes_cbc_ctx *c,
				      const uint8_t *data, size_t len,
				      uint8_t *dst);
void armce_aes_cbc_final(struct armce_aes_cbc_ctx *ctx);
int armce_aes_cbc_alloc_ctx(struct armce_aes_cbc_ctx **ctx_ret);
void armce_aes_cbc_free_ctx(struct armce_aes_cbc_ctx *ctx);
void armce_aes_cbc_copy_state(struct armce_aes_cbc_ctx *dst,
				    struct armce_aes_cbc_ctx *src);

#ifdef __cplusplus
}
#endif

#endif /*__AES_CBC_H*/
