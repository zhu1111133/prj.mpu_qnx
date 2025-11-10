// SPDX-License-Identifier: BSD-2-Clause
/*
* Copyright (c) 2024, Horizon
*/

/**
 * @file pm_crypto.h
 *
 * @NO{S06E07C02}
 * @ASIL{B}
 */

typedef struct 
{
	uint8_t		*ctx;
	uint32_t	ctx_length;
	uint32_t	ske_num;
	uint32_t	ske_size;
	uint32_t	hfe_num;
	uint32_t	hfe_size;
} Hsm_CryptoPmContext;

TEE_Result hobot_crypto_resume(void);
TEE_Result hobot_crypto_suspend(void);
