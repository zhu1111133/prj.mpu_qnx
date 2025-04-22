/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2020 Linaro Limited
 */

#ifndef __COM_ARMV8_CE_H
#define __COM_ARMV8_CE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/* padlock.c and aesni.c rely on these values! */
#define ARMCE_AES_ENCRYPT     1 /**< AES encryption. */
#define ARMCE_AES_DECRYPT     0 /**< AES decryption. */
#define ARMCE_AES_BLOCK_SIZE  16UL

typedef struct armce_aes_context {
	uint32_t key[60];
	int round_count;
} armce_aes_context;

void armce_aes_init(armce_aes_context *ctx);
void armce_aes_free(armce_aes_context *ctx);
void armce_copy_armce_aes_context(armce_aes_context *dst,
						 armce_aes_context *src);
int armce_aes_setkey_enc(armce_aes_context *ctx, const unsigned char *key,
			   size_t keybits);
int armce_aes_setkey_dec(armce_aes_context *ctx, const unsigned char *key,
			   size_t keybits);
#endif /*__COM_ARMV8_CE_H*/
