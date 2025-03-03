// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <assert.h>

/* OP-TEE TEE client API (built by optee_client) */
#include <tee_client_api.h>

#include <hb_st_key_manager.h>
#include <logging.h>

#include <hsm_crypto_interface.h>
//#include <hb_crypto.h>

#include "key_manager.h"
#include "utils.h"
#include "crypto_ta_test.h"

#define TA_ALGO_AES_GMAC		0x100U
#define TA_ALGO_SM4_GMAC		0x101U

TEEC_Result hash_test(uint32_t algo);
TEEC_Result hmac_test(uint32_t algo, uint32_t keyid);
TEEC_Result cmac_test(uint32_t algo, uint32_t keyid);
TEEC_Result gmac_test(uint32_t algo, uint32_t keyid);
TEEC_Result aead_test(uint32_t algo, uint32_t keyid);
TEEC_Result skcipher_test(uint32_t algo, uint32_t keyid1, uint32_t keyid2);
TEEC_Result rsa_sign_test(uint32_t algo, uint32_t keyid);


