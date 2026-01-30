/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_ed25519_drv.c
 *
 * @NO{S06E08C02I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>

#include <hsm_crypto_drv.h>
#include <drvcrypt_acipher.h>

#include <hsm_interface.h>
#include "hsm_akcipher_internal.h"

#define HSM_ED25519_KEY_SIZE UL(256)

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
TEE_Result crypto_acipher_gen_ed25519_key_hsm(struct montgomery_keypair *key __unused,
					  size_t key_size __unused)
{
	return TEE_ERROR_NOT_IMPLEMENTED;
}

/**
 * @brief allocate memory for ed22519 keypair
 *
 * @param[in] key ed25519 keypair
 * @param[in] key_size_bits key size, must be 256
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
TEE_Result crypto_acipher_alloc_ed25519_keypair_hsm(struct montgomery_keypair *key,
						size_t key_size_bits)
{
	if (key == NULL || key_size_bits != HSM_ED25519_KEY_SIZE)
		return TEE_ERROR_BAD_PARAMETERS;

	memset(key, 0, sizeof(*key));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->priv = calloc(1, key_size_bits >> 3);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->pub = calloc(1, key_size_bits >> 3);

	if (key->priv == NULL || key->pub == NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key->priv);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key->pub);
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	return TEE_SUCCESS;
}

/**
 * @brief allocate memory for ed22519 keypair
 *
 * @param[in] key ed25519 keypair
 * @param[in] key_size_bits key size, must be 256
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
TEE_Result crypto_acipher_alloc_ed25519_public_key_hsm(struct montgomery_public_key *key,
						size_t key_size_bits)
{
	if (key == NULL || key_size_bits != HSM_ED25519_KEY_SIZE)
		return TEE_ERROR_BAD_PARAMETERS;

	memset(key, 0, sizeof(*key));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key->pub = calloc(1, key_size_bits >> 3);
	if (key->pub == NULL) {
		return TEE_ERROR_OUT_OF_MEMORY;
	}

	return TEE_SUCCESS;
}

static TEE_Result hsm_acipher_ed25519_sign(Hsm_EddsaMode mode,
					  struct montgomery_keypair *key,
					  const uint8_t *msg, size_t msg_len,
					  uint8_t *sig, size_t *sig_len,
					  const uint8_t *ctx, size_t ctxlen)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ed25519_msg;
	Hsm_SignReq *ed25519_req;

	memset((void*)&ed25519_msg, 0, sizeof(Hsm_MsgSrvType));

	ed25519_req = &ed25519_msg.HsmSrv.CryptoReq.Srv.SignReq;

	if (ctxlen > HSM_MAX_CONTEXT_LENGTH) {
		EMSG("ed25519 context length larger than 255");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (mode == HSM_EDDSA_DEFAULT || (ctx == NULL || ctxlen == 0U)) {
		ed25519_req->Ctx.Eddsa.ContextPhyaddr = 0;
		ed25519_req->Ctx.Eddsa.ContextLength = 0;
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		ed25519_req->Ctx.Eddsa.ContextPhyaddr = virt_to_phys((void *)ctx);
		ed25519_req->Ctx.Eddsa.ContextLength = (uint32_t)ctxlen;

		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		cache_operation(TEE_CACHECLEAN, (void *)ctx, ctxlen);
	}

	ed25519_req->SignAlgo = HSM_ALGO_ED25519;
	ed25519_req->SignDir = HSM_SIGN_DIR_SIGN;
	ed25519_req->KeyId = (uint32_t)key->keyid;
	ed25519_req->Ctx.Eddsa.Mode = mode;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	res = hsm_akcipher_sign(&ed25519_msg, (uint8_t *)msg, msg_len, sig, sig_len);
	return res;
}

/**
 * @brief ed25519ctx or ed25519ph sign operation
 *
 * @param[in] key: ed25519 keypair
 * @param[in] msg message data
 * @param[in] msg_len length of input data in bytes
 * @param[out] sig signature data
 * @param[out] sig_len length of returned sig data in bytes
 * @param[in] ph_flag ed25519ph or not
 * @param[in] ctx context data for ed25519ph and ed25519ctx
 * @param[in] ctxlen length of context data
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_acipher_ed25519ctx_sign_hsm(struct montgomery_keypair *key,
					  const uint8_t *msg, size_t msg_len,
					  uint8_t *sig, size_t *sig_len,
					  bool ph_flag,
					  const uint8_t *ctx, size_t ctxlen)
{
	if (ph_flag) {
		//ED25519PH
		return hsm_acipher_ed25519_sign(HSM_EDDSA_PH, key, msg, msg_len, sig, sig_len, ctx, ctxlen);
	} else {
		//ED25519CTX
		return hsm_acipher_ed25519_sign(HSM_EDDSA_CTX, key, msg, msg_len, sig, sig_len, ctx, ctxlen);
	}
}

/**
 * @brief ED25519 sign operation
 *
 * @param[in] key: ed25519 keypair
 * @param[in] msg message data
 * @param[in] msg_len length of input data in bytes
 * @param[out] sig signature data
 * @param[out] sig_len length of returned sig data in bytes
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_acipher_ed25519_sign_hsm(struct montgomery_keypair *key,
				       const uint8_t *msg, size_t msg_len,
				       uint8_t *sig, size_t *sig_len)
{
	//ED25519DEFAULT
	return hsm_acipher_ed25519_sign(HSM_EDDSA_DEFAULT, key, msg, msg_len, sig, sig_len, NULL, 0);
}

static TEE_Result hsm_acipher_ed25519_verify(Hsm_EddsaMode mode,
					  	struct montgomery_public_key *key,
					  	const uint8_t *msg, size_t msg_len,
					  	const uint8_t *sig, size_t sig_len,
						const uint8_t *ctx, size_t ctxlen)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ed25519_msg;
	Hsm_SignReq *ed25519_req;

	memset((void*)&ed25519_msg, 0, sizeof(Hsm_MsgSrvType));

	ed25519_req = &ed25519_msg.HsmSrv.CryptoReq.Srv.SignReq;

	if (ctxlen > HSM_MAX_CONTEXT_LENGTH) {
		EMSG("ed25519 context length larger than 255");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (mode == HSM_EDDSA_DEFAULT || (ctx == NULL || ctxlen == 0U)) {
		ed25519_req->Ctx.Eddsa.ContextPhyaddr = 0;
		ed25519_req->Ctx.Eddsa.ContextLength = 0;
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		ed25519_req->Ctx.Eddsa.ContextPhyaddr = virt_to_phys((void *)ctx);
		ed25519_req->Ctx.Eddsa.ContextLength = (uint32_t)ctxlen;

		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		cache_operation(TEE_CACHECLEAN, (void *)ctx, ctxlen);
	}

	ed25519_req->SignAlgo = HSM_ALGO_ED25519;

	ed25519_req->SignDir = HSM_SIGN_DIR_VERIFY;
	ed25519_req->KeyId = (uint32_t)key->keyid;
	ed25519_req->Ctx.Eddsa.Mode = mode;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	res = hsm_akcipher_verify(&ed25519_msg, (uint8_t *)msg, msg_len, (uint8_t *)sig, sig_len);

	return res;
}

/**
 * @brief ed25519ctx or ed25519ph verify operation
 *
 * @param[in] key: ed25519 keypair
 * @param[in] msg message data
 * @param[in] msg_len length of input data in bytes
 * @param[in] sig signature data
 * @param[in] sig_len length of sig buffer
 * @param[in] ph_flag ed25519ph or not
 * @param[in] ctx context data for ed25519ph and ed25519ctx
 * @param[in] ctxlen length of context data
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
TEE_Result crypto_acipher_ed25519ctx_verify_hsm(struct montgomery_public_key *key,
					    const uint8_t *msg, size_t msg_len,
					    const uint8_t *sig, size_t sig_len,
					    bool ph_flag,
					    const uint8_t *ctx, size_t ctxlen)
{
	if (ph_flag) {
		//ED25519PH
		return hsm_acipher_ed25519_verify(HSM_EDDSA_PH, key, msg, msg_len, sig, sig_len, ctx, ctxlen);
	} else {
		//ED25519CTX
		return hsm_acipher_ed25519_verify(HSM_EDDSA_CTX, key, msg, msg_len, sig, sig_len, ctx, ctxlen);
	}
}

/**
 * @brief ed25519 verify operation
 *
 * @param[in] key: ed25519 keypair
 * @param[in] msg message data
 * @param[in] msg_len length of input data in bytes
 * @param[in] sig signature data
 * @param[in] sig_len length of sig buffer
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_acipher_ed25519_verify_hsm(struct montgomery_public_key *key,
					 const uint8_t *msg, size_t msg_len,
					 const uint8_t *sig, size_t sig_len)
{
	return hsm_acipher_ed25519_verify(HSM_EDDSA_DEFAULT, key, msg, msg_len, sig, sig_len, NULL, 0);
}

