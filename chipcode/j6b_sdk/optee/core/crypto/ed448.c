// SPDX-License-Identifier: BSD-2-Clause
/*
 */

#include <assert.h>
#include <crypto/crypto.h>
#include <stdlib.h>
#include <string.h>
#include <string_ext.h>
#include <tee_api_types.h>
#include <trace.h>
#include <utee_defines.h>
#include <tee/tee_cryp_utl.h>

#include "hsm_key_manager.h"
#include "hb_km_secure_key.h"

#include "ed448.h"
#include "curve448_local.h"
#include <drvcrypt.h>

#define ED448_KEY_SIZE_BYTES	EDDSA_448_PUBLIC_BYTES
#define ED448_KEY_SIZE_BITS 	(ED448_KEY_SIZE_BYTES * 8U)
#define ED448_SIGNATURE_SIZE_BYTES	EDDSA_448_SIGNATURE_BYTES
#define ED448_CONTEXT_MAX_SIZE_BYTES	255U

TEE_Result crypto_acipher_alloc_ed448_keypair(struct montgomery_keypair *key,
						size_t key_size)
{
	if (key == NULL || key_size != ED448_KEY_SIZE_BITS)
		return TEE_ERROR_BAD_PARAMETERS;

	memset(key, 0, sizeof(*key));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->priv = (uint8_t *)calloc(1, key_size >> 3);
	//EMSG("key->priv %p", key->priv);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->pub = (uint8_t *)calloc(1, key_size >> 3);
	//EMSG("key->pub %p", key->pub);

	if (key->priv == NULL || key->pub == NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key->priv);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key->pub);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_alloc_ed448_public_key(struct montgomery_public_key *key,
					size_t key_size)
{
	if (key == NULL || key_size != ED448_KEY_SIZE_BITS)
		return TEE_ERROR_BAD_PARAMETERS;

	memset(key, 0, sizeof(*key));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->pub = (uint8_t *)calloc(1, key_size >> 3);

	if (key->pub == NULL)
		return TEE_ERROR_OUT_OF_MEMORY;

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_gen_ed448_key(struct montgomery_keypair *key,
					  size_t key_size)
{
	TEE_Result ret;

	if (key == NULL || key_size != ED448_KEY_SIZE_BITS)
		return TEE_ERROR_BAD_PARAMETERS;

	if (key->pub == NULL || key->priv == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	ret = crypto_rng_read(key->priv, key_size >> 3);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("rng read fail with code 0x%x", ret);
		return ret;
	}

	ret = (TEE_Result)ED448_public_from_private(key->pub, key->priv);
	if (ret != 1U) {
		EMSG("ED448 get public key fail with code 0x%x", ret);
		return TEE_ERROR_GENERIC;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_ed448_sign(struct montgomery_keypair *key,
				       const uint8_t *msg, size_t msg_len,
				       uint8_t *sig, size_t *sig_len,
				       const uint8_t *ctx, size_t ctxlen)
{
	TEE_Result ret;

	if (key == NULL || sig_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (*sig_len < ED448_SIGNATURE_SIZE_BYTES) {
		EMSG("sig len %ld is shorter than %d", *sig_len, ED448_SIGNATURE_SIZE_BYTES);
		*sig_len = ED448_SIGNATURE_SIZE_BYTES;
		return TEE_ERROR_SHORT_BUFFER;
	}

	if (sig == NULL || key->pub == NULL || key->priv == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctxlen > ED448_CONTEXT_MAX_SIZE_BYTES) {
		EMSG("context length %ld cannot be larger than %d", ctxlen, ED448_CONTEXT_MAX_SIZE_BYTES);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret = hobot_km_get_448_prikey(key, TEE_TYPE_ED448_KEYPAIR);
	if (ret) {
		EMSG("ED448 sign get private key fail %d", ret);
		return ret;
	}
	//CRYPTO_DUMPBUF("pub", key->pub, 57);
	//CRYPTO_DUMPBUF("priv", key->priv, 57);

	ret = (TEE_Result)ED448_sign(sig, msg, msg_len, key->pub, key->priv, ctx, ctxlen);
	if (ret != 1U) {
		EMSG("ED448 sign fail with code 0x%x", ret);
		return TEE_ERROR_GENERIC;
	}

	*sig_len = ED448_SIGNATURE_SIZE_BYTES;
	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_ed448ph_sign(struct montgomery_keypair *key,
					  const uint8_t *msg, size_t msg_len,
					  uint8_t *sig, size_t *sig_len,
					  const uint8_t *ctx, size_t ctxlen)
{
	uint8_t hash[64];
	size_t hashlen = 64;
	TEE_Result ret;

	if (key == NULL || sig_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (*sig_len < ED448_SIGNATURE_SIZE_BYTES) {
		EMSG("sig_len %ld is shorter than %d", *sig_len, ED448_SIGNATURE_SIZE_BYTES);
		*sig_len = ED448_SIGNATURE_SIZE_BYTES;
		return TEE_ERROR_SHORT_BUFFER;
	}

	if (sig == NULL|| key->pub == NULL || key->priv == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctxlen > ED448_CONTEXT_MAX_SIZE_BYTES) {
		EMSG("context length %ld cannot be larger than %d", ctxlen, ED448_CONTEXT_MAX_SIZE_BYTES);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ret = hobot_km_get_448_prikey(key, TEE_TYPE_ED448_KEYPAIR);
	if (ret) {
		EMSG("ED448 sign get private key fail %d", ret);
		return ret;
	}

	ret = tee_hash_createdigest(TEE_ALG_SHAKE256, msg, msg_len, hash, hashlen);
	if (ret) {
		EMSG("ED448 pre hash fail");
		return ret;
	}

	ret = (TEE_Result)ED448ph_sign(sig, hash, key->pub, key->priv, ctx, ctxlen);
	if (ret != 1U) {
		EMSG("ED448ph sign with code 0x%x", ret);
		return TEE_ERROR_GENERIC;
	}

	*sig_len = ED448_SIGNATURE_SIZE_BYTES;
	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_ed448_verify(struct montgomery_public_key *public_key,
					 const uint8_t *msg, size_t msg_len,
					 const uint8_t *sig, size_t sig_len,
					 const uint8_t *ctx, size_t ctxlen)
{
	TEE_Result ret;

	if (public_key == NULL || sig == NULL || sig_len != ED448_SIGNATURE_SIZE_BYTES)
		return TEE_ERROR_BAD_PARAMETERS;

	if (public_key->pub == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctxlen > ED448_CONTEXT_MAX_SIZE_BYTES) {
		EMSG("context length %ld cannot be larger than %d", ctxlen, ED448_CONTEXT_MAX_SIZE_BYTES);
		return TEE_ERROR_SHORT_BUFFER;
	}

	ret = hobot_km_get_448_pubkey(public_key, TEE_TYPE_ED448_PUBLIC_KEY);
	if (ret) {
		EMSG("ED448 sign get public key fail %d", ret);
		return ret;
	}
	//CRYPTO_DUMPBUF("pub", public_key->pub, 57);

	ret = (TEE_Result)ED448_verify(msg, msg_len, sig, public_key->pub, ctx, ctxlen);
	if (ret != 1U) {
		EMSG("ED448 verify fail");
		return TEE_ERROR_SIGNATURE_INVALID;
	}

	return TEE_SUCCESS;
}

TEE_Result crypto_acipher_ed448ph_verify(struct montgomery_public_key *public_key,
					    const uint8_t *msg, size_t msg_len,
					    const uint8_t *sig, size_t sig_len,
					    const uint8_t *ctx, size_t ctxlen)
{
	uint8_t hash[64];
	size_t hashlen = 64;
	TEE_Result ret;

	if (public_key == NULL || sig == NULL || sig_len != ED448_SIGNATURE_SIZE_BYTES)
		return TEE_ERROR_BAD_PARAMETERS;

	if (public_key->pub == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ctxlen > ED448_CONTEXT_MAX_SIZE_BYTES) {
		EMSG("context length %ld cannot be larger than %d", ctxlen, ED448_CONTEXT_MAX_SIZE_BYTES);
		return TEE_ERROR_SHORT_BUFFER;
	}

	ret = hobot_km_get_448_pubkey(public_key, TEE_TYPE_ED448_PUBLIC_KEY);
	if (ret) {
		EMSG("ED448 sign get public key fail %d", ret);
		return ret;
	}

	ret = tee_hash_createdigest(TEE_ALG_SHAKE256, msg, msg_len, hash, hashlen);
	if (ret) {
		EMSG("ED448 pre hash fail");
		return ret;
	}

	ret = (TEE_Result)ED448ph_verify(hash, sig, public_key->pub, ctx, ctxlen);
	if (ret != 1U) {
		EMSG("ED448ph verify fail");
		return TEE_ERROR_SIGNATURE_INVALID;
	}

	return TEE_SUCCESS;
}

