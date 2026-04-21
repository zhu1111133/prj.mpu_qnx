/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

#include <assert.h>
#include <crypto/crypto.h>
#include <stdlib.h>
#include <string.h>
#include <string_ext.h>
#include <tee_api_types.h>
#include <trace.h>
#include <utee_defines.h>

#include "hsm_key_manager.h"
#include "hb_km_secure_key.h"

#include "curve448_local.h"
#include "field.h"

#include <hsm_crypto_drv.h>

#include <drvcrypt.h>

#define X448_KEY_SIZE_BYTES 	(uint32_t)X_PUBLIC_BYTES
#define X448_KEY_SIZE_BITS 		(uint32_t)X_PRIVATE_BITS

TEE_Result crypto_acipher_alloc_x448_keypair(struct montgomery_keypair *key,
					       size_t key_size)
{
	size_t key_size_bytes = key_size / 8U;

	if (key == NULL || key_size_bytes != X448_KEY_SIZE_BYTES) {
		EMSG("key %p, key_size_bytes %ld ", key, key_size_bytes);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset(key, 0, sizeof(*key));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->priv = (uint8_t *)calloc(1, key_size_bytes);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->pub = (uint8_t *)calloc(1, key_size_bytes);

	if (key->priv == NULL || key->pub == NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key->priv);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key->pub);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_alloc_x448_public_key(struct montgomery_public_key *key,
					       size_t key_size)
{
	size_t key_size_bytes = key_size / 8U;

	if (key == NULL || key_size_bytes != X448_KEY_SIZE_BYTES) {
		EMSG("key %p, key_size_bytes %ld ", key, key_size_bytes);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset(key, 0, sizeof(*key));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->pub = (uint8_t *)calloc(1, key_size_bytes);

	if (key->pub == NULL) {
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_free_x448_public_key(struct montgomery_public_key *key)
{
	if (key == NULL) {
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(key->pub);
	memset(key, 0, sizeof(*key));

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_gen_x448_key(struct montgomery_keypair *key,
					 size_t key_size)
{
	TEE_Result ret;

	if (key_size != X448_KEY_SIZE_BITS) {
		EMSG("key_size %ld not equal with 448", key_size);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (key->pub == NULL || key->priv == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	ret = crypto_rng_read(key->priv, X448_KEY_SIZE_BYTES);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("rng read fail with code 0x%x", ret);
		return ret;
	}

	X448_public_from_private(key->pub, key->priv);

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_x448_shared_secret(struct montgomery_keypair *private_key,
					       void *public_key,
					       void *secret,
					       unsigned long *secret_len)
{
	TEE_Result ret;
	uint8_t shared_secret[56];
	uint32_t keylen = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct montgomery_public_key *peer_key = (struct montgomery_public_key *)public_key;

	if (private_key == NULL || peer_key == NULL || secret == NULL || secret_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (private_key->priv == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	ret = hobot_km_get_448_prikey(private_key, TEE_TYPE_X448_KEYPAIR);
	if (ret) {
		EMSG("X448 key exchange get private key fail %d", ret);
		return ret;
	}

	ret = hobot_km_get_448_pubkey(peer_key, TEE_TYPE_X448_PUBLIC_KEY);
	if (ret) {
		EMSG("X448 key exchange get public key fail %d", ret);
		return ret;
	}

	ret = (TEE_Result)X448(shared_secret, private_key->priv, peer_key->pub);
	if (ret != 1U) {
		EMSG("x448 calcuate share secret fail with code 0x%x", ret);
		return TEE_ERROR_SECURITY;
	}

	memzero_explicit(&peer_key, sizeof(peer_key));

	if (*secret_len > X448_KEY_SIZE_BYTES) {
		keylen = X448_KEY_SIZE_BYTES;
	} else {
		keylen = (uint32_t)*secret_len;
	}

	//密钥导入
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = crypto_import_share_secret(1, shared_secret, keylen, (int64_t *)secret);
	*secret_len = HSM_KEY_ID_LENGTH;

	return TEE_SUCCESS;
}

