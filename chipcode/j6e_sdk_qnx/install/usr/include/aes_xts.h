/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020, Linaro Limited
 */

#ifndef __AES_XTS_H
#define __AES_XTS_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "aes_com_armv8a_ce.h"

struct rijndael_key {
   uint32_t eK[60], dK[60];
   int Nr;
};

typedef union Symmetric_key {
   struct rijndael_key rijndael;
} symmetric_key;

typedef struct {
   symmetric_key  key1, key2;
   int            cipher;
} symmetric_xts;


struct armce_aes_xts_ctx {
	int cipher_idx;
	symmetric_xts state;
	uint8_t tweak[ARMCE_AES_BLOCK_SIZE];
};

int armce_aes_xts_init(struct armce_aes_xts_ctx *c, const uint8_t *key1,
			       size_t key1_len, const uint8_t *key2,
			       size_t key2_len,
			       const uint8_t *iv,
			       size_t iv_len);
int armce_aes_xts_update(struct armce_aes_xts_ctx *c, int mode,
				 const uint8_t *data, size_t len, uint8_t *dst);
void armce_aes_xts_final(struct armce_aes_xts_ctx *ctx);
int armce_aes_xts_alloc_ctx(struct armce_aes_xts_ctx **ctx_ret);
void armce_aes_xts_free_ctx(struct armce_aes_xts_ctx *ctx);
void armce_aes_xts_copy_state(struct armce_aes_xts_ctx *dst,
			       struct armce_aes_xts_ctx *src);

#ifdef __cplusplus
}
#endif

#endif /*__AES_XTS_H*/
