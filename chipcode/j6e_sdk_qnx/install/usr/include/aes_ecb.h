/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

#ifndef __AES_ECB_H
#define __AES_ECB_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "aes_com_armv8a_ce.h"

struct armce_aes_ecb_ctx {
	int armce_mode;
	struct armce_aes_context aes_ctx;
};

int armce_aes_ecb_init(struct armce_aes_ecb_ctx *c,
				    int mode, const uint8_t *key1,
				    size_t key1_len);
int armce_aes_ecb_update(struct armce_aes_ecb_ctx *c,
				      const uint8_t *data, size_t len,
				      uint8_t *dst);
void armce_aes_ecb_final(struct armce_aes_ecb_ctx *ctx);
int armce_aes_ecb_alloc_ctx(struct armce_aes_ecb_ctx **ctx_ret);
void armce_aes_ecb_free_ctx(struct armce_aes_ecb_ctx *ctx);
void armce_aes_ecb_copy_state(struct armce_aes_ecb_ctx *dst,
				    struct armce_aes_ecb_ctx *src);

#ifdef __cplusplus
}
#endif

#endif /*__AES_ECB_H*/
