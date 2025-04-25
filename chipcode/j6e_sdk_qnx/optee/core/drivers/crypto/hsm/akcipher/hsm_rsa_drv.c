/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_rsa_drv.c
 *
 * @NO{S06E08C02I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <initcall.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <tee/tee_cryp_utl.h>

#include <tee_api_types.h>
#include <hsm_crypto_drv.h>
#include <drvcrypt_acipher.h>

#include <hsm_interface.h>
#include "hsm_akcipher_internal.h"

/**
 * @brief free rsa keypair
 *
 * @param[in] s rsa keypair
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void hsm_rsa_free_keypair(struct rsa_keypair *s)
{
	if (s != NULL) {
		if (s->e != NULL)
			crypto_bignum_free(s->e);
		if (s->d != NULL)
			crypto_bignum_free(s->d);
		if (s->n != NULL)
			crypto_bignum_free(s->n);
		if (s->p != NULL)
			crypto_bignum_free(s->p);
		if (s->q != NULL)
			crypto_bignum_free(s->q);
		if (s->qp != NULL)
			crypto_bignum_free(s->qp);
		if (s->dp != NULL)
			crypto_bignum_free(s->dp);
		if (s->dq != NULL)
			crypto_bignum_free(s->dq);
	}
}

/**
 * @brief allocate memory for rsa keypair
 *
 * @param[in] s rsa keypair
 * @param[in] key_size_bits key size, not used
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static TEE_Result hsm_rsa_alloc_keypair(struct rsa_keypair *s,
				   size_t key_size_bits __unused)
{
	memset(s, 0, sizeof(*s));

	s->e = crypto_bignum_allocate(1024);
	if (s->e == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->d = crypto_bignum_allocate(1024);
	if (s->d == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->n = crypto_bignum_allocate(1024);
	if (s->n == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->p = crypto_bignum_allocate(1024);
	if (s->p == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->q = crypto_bignum_allocate(1024);
	if (s->q == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->dp = crypto_bignum_allocate(1024);
	if (s->dp == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->dq = crypto_bignum_allocate(1024);
	if (s->dq == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->qp = crypto_bignum_allocate(1024);
	if (s->qp == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	return TEE_SUCCESS;
err:
	hsm_rsa_free_keypair(s);

	return TEE_ERROR_OUT_OF_MEMORY;
}

/**
 * @brief free rsa public key
 *
 * @param[in] s rsa public key
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_rsa_free_publickey(struct rsa_public_key *s)
{
	if (s != NULL) {
		if (s->n != NULL)
			crypto_bignum_free(s->n);
		if (s->e != NULL)
			crypto_bignum_free(s->e);
	}
}

/**
 * @brief allocate memory for rsa public key
 *
 * @param[in] s rsa public key
 * @param[in] key_size_bits key size, not used
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_rsa_allocate_publickey(struct rsa_public_key *s,
					size_t key_size_bits __unused)
{
	memset(s, 0, sizeof(*s));

	s->e = crypto_bignum_allocate(1024);
	if (s->e == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->n = crypto_bignum_allocate(1024);
	if (s->n == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	return TEE_SUCCESS;

err:
	hsm_rsa_free_publickey(s);

	return TEE_ERROR_OUT_OF_MEMORY;
}

/**
 * @NO{S06E08C02U}
 * @ASIL{B}
 * @brief set rsa encrypt request params according to the encrypt context
 *
 * @param[in] rsa_enc_data rsa encrypt context
 * @param[out] rsa_req rsa encrypt request
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result tee2hsm_rsa_enc(struct drvcrypt_rsa_ed *rsa_enc_data, Hsm_AcipherReq *rsa_req)
{
	enum drvcrypt_rsa_id rsa_id = rsa_enc_data->rsa_id;
	Hsm_AlgoType rsa_algo;
	uint32_t hash_algo = HSM_HASH_SHA256;
	uint8_t *label_data;
	size_t label_length;
	Hsm_RsaEsCtx *es_ctx;

	if (rsa_id == DRVCRYPT_RSA_OAEP) {
		rsa_algo = HSM_ALGO_RSAES_OAEP;

		switch (rsa_enc_data->hash_algo) {
		case TEE_ALG_SHA256:
			hash_algo = HSM_HASH_SHA256;
			break;
		case TEE_ALG_SHA384:
			hash_algo = HSM_HASH_SHA384;
			break;
		case TEE_ALG_SHA512:
			hash_algo = HSM_HASH_SHA512;
			break;
		default:
			EMSG("unsupport rsa oaep hash mode 0x%x", rsa_enc_data->hash_algo);
			return TEE_ERROR_BAD_PARAMETERS;
		}

		es_ctx = &rsa_req->Ctx.RsaEs;
		label_data = rsa_enc_data->label.data;
		label_length = rsa_enc_data->label.length;

		es_ctx->AsymHash = hash_algo;

		if ((label_data != NULL) && (label_length != 0U)) {
			es_ctx->LabelPhyaddr = virt_to_phys(label_data);
			es_ctx->LabelLength = (uint32_t)label_length;
			cache_operation(TEE_CACHECLEAN, label_data, label_length);
		} else {
			es_ctx->LabelPhyaddr = 0;
			es_ctx->LabelLength = 0;
		}
	} else if (rsa_id == DRVCRYPT_RSA_PKCS_V1_5) {
		rsa_algo = HSM_ALGO_RSAES_PKCS1_V15;
	} else {
		EMSG("unsupport rsa encrypt id %u", rsa_id);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	rsa_req->AcipherAlgo = rsa_algo;

	return TEE_SUCCESS;
}

/**
 * @brief RSA encrypt data
 *
 * @param[in] rsa_enc_data rsa encrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_rsa_encrypt(struct drvcrypt_rsa_ed *rsa_enc_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType rsa_msg;
	Hsm_AcipherReq *rsa_req;
	struct rsa_public_key *public_key;

	if (rsa_enc_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&rsa_msg, 0, sizeof(Hsm_MsgSrvType));

	rsa_req = &rsa_msg.HsmSrv.CryptoReq.Srv.AcipherReq;

	res = tee2hsm_rsa_enc(rsa_enc_data, rsa_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;
	
	rsa_req->EncryptDir = HSM_CIPHER_DIR_ENCRYPT;

	assert(rsa_enc_data->key.isprivate == false);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	public_key = (struct rsa_public_key *)rsa_enc_data->key.key;
	rsa_req->KeyId = (uint32_t)public_key->keyid;

	res = hsm_akcipher_encrypt(&rsa_msg, rsa_enc_data->message.data, rsa_enc_data->message.length,
								rsa_enc_data->cipher.data, &rsa_enc_data->cipher.length);
	return res;

}

/**
 * @brief RSA decrypt data
 *
 * @param[in] rsa_dec_data rsa decrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_rsa_decrypt(struct drvcrypt_rsa_ed *rsa_dec_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType rsa_msg;
	Hsm_AcipherReq *rsa_req;
	struct rsa_keypair *keypair;

	if (rsa_dec_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&rsa_msg, 0, sizeof(Hsm_MsgSrvType));

	rsa_req = &rsa_msg.HsmSrv.CryptoReq.Srv.AcipherReq;

	res = tee2hsm_rsa_enc(rsa_dec_data, rsa_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;
	
	rsa_req->EncryptDir = HSM_CIPHER_DIR_DECRYPT;

	assert(rsa_dec_data->key.isprivate == true);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	keypair = (struct rsa_keypair *)rsa_dec_data->key.key;
	rsa_req->KeyId = (uint32_t)keypair->keyid;

	res = hsm_akcipher_decrypt(&rsa_msg, rsa_dec_data->cipher.data, rsa_dec_data->cipher.length,
								rsa_dec_data->message.data, &rsa_dec_data->message.length);
	return res;

}

/**
 * @NO{S06E08C02U}
 * @ASIL{B}
 * @brief set rsa sign request params according to the sign context
 *
 * @param[in] rsa_sign_data rsa sign context
 * @param[out] rsa_req rsa sign request
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result tee2hsm_rsa_sign(struct drvcrypt_rsa_ssa *rsa_sign_data, Hsm_SignReq *rsa_req)
{
	Hsm_RsaSsaCtx *rsa_ctx;
	Hsm_AlgoType rsa_algo;
	uint32_t hash_algo;
	int32_t saltlen = 0;

	rsa_ctx = &rsa_req->Ctx.RsaSsa;
	saltlen = (int32_t)rsa_sign_data->salt_len;

	switch (rsa_sign_data->algo) {
	case TEE_ALG_RSASSA_PKCS1_V1_5_SHA256:
		hash_algo = HSM_HASH_SHA256;
		rsa_algo = HSM_ALGO_RSASSA_PKCS1_V15;
		break;
	case TEE_ALG_RSASSA_PKCS1_V1_5_SHA384:
		hash_algo = HSM_HASH_SHA384;
		rsa_algo = HSM_ALGO_RSASSA_PKCS1_V15;
		break;
	case TEE_ALG_RSASSA_PKCS1_V1_5_SHA512:
		hash_algo = HSM_HASH_SHA512;
		rsa_algo = HSM_ALGO_RSASSA_PKCS1_V15;
		break;
	case TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA256:
		hash_algo = HSM_HASH_SHA256;
		rsa_algo = HSM_ALGO_RSASSA_PSS;
		//rsa_ctx->SaltLength = saltlen;
		break;
	case TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA384:
		hash_algo = HSM_HASH_SHA384;
		rsa_algo = HSM_ALGO_RSASSA_PSS;
		//rsa_ctx->SaltLength = saltlen;
		break;
	case TEE_ALG_RSASSA_PKCS1_PSS_MGF1_SHA512:
		hash_algo = HSM_HASH_SHA512;
		rsa_algo = HSM_ALGO_RSASSA_PSS;
		//rsa_ctx->SaltLength = saltlen;
		break;
	default:
		EMSG("unsupport rsa sign algo 0x%x", rsa_sign_data->algo);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	rsa_ctx->AsymHash = hash_algo;
	rsa_ctx->SaltLength = saltlen;
	rsa_req->SignAlgo = rsa_algo;

	return TEE_SUCCESS;
}

/**
 * @brief RSA sign operation
 *
 * @param[in] rsa_sign_data rsa sign context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_rsa_sign(struct drvcrypt_rsa_ssa *rsa_sign_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType rsa_msg;
	Hsm_SignReq *rsa_req;
	struct rsa_keypair *key_pair;

	if (rsa_sign_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&rsa_msg, 0, sizeof(Hsm_MsgSrvType));

	rsa_req = &rsa_msg.HsmSrv.CryptoReq.Srv.SignReq;

	res = tee2hsm_rsa_sign(rsa_sign_data, rsa_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	rsa_req->SignDir = HSM_SIGN_DIR_SIGN;

	assert(rsa_sign_data->key.isprivate == true);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_pair = (struct rsa_keypair *)rsa_sign_data->key.key;
	rsa_req->KeyId = (uint32_t)key_pair->keyid;

	res = hsm_akcipher_sign(&rsa_msg, rsa_sign_data->message.data, rsa_sign_data->message.length, 
								rsa_sign_data->signature.data, &rsa_sign_data->signature.length);

	return res;

}

/**
 * @brief RSA verify operation
 *
 * @param[in] rsa_verify_data rsa verify context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_rsa_verify(struct drvcrypt_rsa_ssa *rsa_verify_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType rsa_msg;
	Hsm_SignReq *rsa_req;
	struct rsa_public_key *public_key;

	if (rsa_verify_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&rsa_msg, 0, sizeof(Hsm_MsgSrvType));

	rsa_req = &rsa_msg.HsmSrv.CryptoReq.Srv.SignReq;

	res = tee2hsm_rsa_sign(rsa_verify_data, rsa_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	rsa_req->SignDir = HSM_SIGN_DIR_VERIFY;

	assert(rsa_verify_data->key.isprivate == false);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	public_key = (struct rsa_public_key *)rsa_verify_data->key.key;
	rsa_req->KeyId = (uint32_t)public_key->keyid;


	res = hsm_akcipher_verify(&rsa_msg, rsa_verify_data->message.data, rsa_verify_data->message.length, 
									rsa_verify_data->signature.data, rsa_verify_data->signature.length);

	return res;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result crypto_acipher_rsaes_encrypt_hsm(uint32_t algo,
					struct rsa_public_key *key,
					const uint8_t *label, size_t label_len,
					const uint8_t *msg, size_t msg_len,
					uint8_t *cipher, size_t *cipher_len)
{
	TEE_Result ret = TEE_ERROR_NOT_IMPLEMENTED;
	struct drvcrypt_rsa *rsa = NULL;
	struct drvcrypt_rsa_ed rsa_data = { 0 };

	if (key == NULL || msg == NULL || cipher_len == NULL || (label == NULL && label_len != 0U)) {
		CRYPTO_TRACE("Parameters error (key @%p\n"
			     "(msg @%p size %zu bytes)\n"
			     "(cipher @%p size %zu bytes)\n"
			     "(label @%p size %zu bytes)",
			     key, msg, msg_len,
			     cipher, cipher_len ? *cipher_len : 0,
			     label, label_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	rsa_data.key.key = key;
	rsa_data.key.isprivate = false;

	if (cipher == NULL) {
		CRYPTO_TRACE("Parameter \"cipher\" reference error");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rsa = drvcrypt_get_ops(CRYPTO_RSA);
	if (rsa != NULL) {
		/* Prepare the encryption data parameters */
		if (algo == (uint32_t)TEE_ALG_RSAES_PKCS1_V1_5) {
			rsa_data.rsa_id = DRVCRYPT_RSA_PKCS_V1_5;
		} else {
			rsa_data.rsa_id = DRVCRYPT_RSA_OAEP;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			rsa_data.hash_algo = TEE_INTERNAL_HASH_TO_ALGO(algo);

			/* Message length <= (modulus_size - 2 * hLength - 2) */
			ret = tee_alg_get_digest_size(rsa_data.hash_algo,
						      &rsa_data.digest_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (ret != TEE_SUCCESS)
				return ret;
		}

		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_data.message.data = (uint8_t *)msg;
		rsa_data.message.length = msg_len;
		rsa_data.cipher.data = cipher;
		//rsa_data.cipher.length = rsa_data.key.n_size;
		rsa_data.cipher.length = *cipher_len;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_data.label.data = (label_len > 0U) ? (uint8_t *)label : NULL;
		rsa_data.label.length = label_len;

		ret = rsa->encrypt(&rsa_data);

		/* Set the cipher size */
		*cipher_len = rsa_data.cipher.length;
	}

	CRYPTO_TRACE("RSAES Encrypt ret = 0x%" PRIx32, ret);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result crypto_acipher_rsaes_decrypt_hsm(uint32_t algo, struct rsa_keypair *key,
					const uint8_t *label, size_t label_len,
					const uint8_t *cipher,
					size_t cipher_len, uint8_t *msg,
					size_t *msg_len)
{
	TEE_Result ret = TEE_ERROR_NOT_IMPLEMENTED;
	struct drvcrypt_rsa *rsa = NULL;
	struct drvcrypt_rsa_ed rsa_data = { 0 };

	if (key == NULL || msg == NULL || cipher == NULL || msg_len == NULL || (label == NULL && label_len != 0U)) {
		CRYPTO_TRACE("Parameters error (key @%p)\n"
			     "(msg @%p size %zu bytes)\n"
			     "(cipher @%p size %zu bytes)\n"
			     "(label @%p size %zu bytes)",
			     key, msg, msg_len ? *msg_len : 0,
			     cipher, cipher_len, label, label_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rsa = drvcrypt_get_ops(CRYPTO_RSA);
	if (rsa != NULL) {
		/* Prepare the encryption data parameters */
		if (algo == (uint32_t)TEE_ALG_RSAES_PKCS1_V1_5) {
			rsa_data.rsa_id = DRVCRYPT_RSA_PKCS_V1_5;
		} else {
			rsa_data.rsa_id = DRVCRYPT_RSA_OAEP;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			rsa_data.hash_algo = TEE_INTERNAL_HASH_TO_ALGO(algo);

			ret = tee_alg_get_digest_size(rsa_data.hash_algo,
						      &rsa_data.digest_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (ret != TEE_SUCCESS)
				return ret;

			//rsa_data.mgf = &drvcrypt_rsa_mgf1;
		}

		rsa_data.key.key = key;
		rsa_data.key.isprivate = true;
		//rsa_data.key.n_size = crypto_bignum_num_bytes(key->n);

		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_data.message.data = msg;
		rsa_data.message.length = *msg_len;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_data.cipher.data = (uint8_t *)cipher;
		rsa_data.cipher.length = cipher_len;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_data.label.data = ((label_len > 0U) ? (uint8_t *)label : NULL);
		rsa_data.label.length = label_len;

		ret = rsa->decrypt(&rsa_data);

		/* Set the message size */
		*msg_len = rsa_data.message.length;
	}

	CRYPTO_TRACE("RSAES Decrypt ret = 0x%" PRIx32, ret);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result crypto_acipher_rsassa_sign_hsm(uint32_t algo, struct rsa_keypair *key,
				      int salt_len, const uint8_t *msg,
				      size_t msg_len, uint8_t *sig,
				      size_t *sig_len)
{
	TEE_Result ret = TEE_ERROR_BAD_PARAMETERS;
	struct drvcrypt_rsa *rsa = NULL;
	struct drvcrypt_rsa_ssa rsa_ssa = { 0 };

	if (key == NULL || msg == NULL || sig_len == NULL) {
		CRYPTO_TRACE("Input parameters reference error");
		return ret;
	}

	/* Prepare the Digest */
	rsa_ssa.hash_algo = TEE_DIGEST_HASH_TO_ALGO(algo);

	/* Prepare the Key */
	rsa_ssa.key.key = key;
	rsa_ssa.key.isprivate = true;

	if (sig == NULL) {
		CRYPTO_TRACE("Parameter \"sig\" reference error");
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rsa = drvcrypt_get_ops(CRYPTO_RSA);
	if (rsa != NULL) {
		/* Prepare the Encoded Signature structure data */
		rsa_ssa.algo = algo;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_ssa.message.data = (uint8_t *)msg;
		rsa_ssa.message.length = msg_len;
		rsa_ssa.signature.data = (uint8_t *)sig;
		//rsa_ssa.signature.length = rsa_ssa.key.n_size;
		rsa_ssa.signature.length = *sig_len;
		rsa_ssa.salt_len = (size_t)salt_len;
		//rsa_ssa.mgf = &drvcrypt_rsa_mgf1;

		if (rsa->optional.ssa_sign != NULL)
			ret = rsa->optional.ssa_sign(&rsa_ssa);

		/* Set the signature length */
		*sig_len = rsa_ssa.signature.length;
	} else {
		ret = TEE_ERROR_NOT_IMPLEMENTED;
	}

	CRYPTO_TRACE("Encode signature algo (0x%" PRIx32
		     ") returned 0x%" PRIx32,
		     algo, ret);
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
TEE_Result crypto_acipher_rsassa_verify_hsm(uint32_t algo,
					struct rsa_public_key *key,
					int salt_len, const uint8_t *msg,
					size_t msg_len, const uint8_t *sig,
					size_t sig_len)
{
	TEE_Result ret = TEE_ERROR_BAD_PARAMETERS;
	struct drvcrypt_rsa *rsa = NULL;
	struct drvcrypt_rsa_ssa rsa_ssa = { 0 };

	if (key == NULL || msg == NULL || sig == NULL) {
		CRYPTO_TRACE("Input parameters reference error");
		return ret;
	}

	if (algo != TEE_ALG_RSASSA_PKCS1_V1_5) {
		/* Prepare the Digest */
		rsa_ssa.hash_algo = TEE_DIGEST_HASH_TO_ALGO(algo);

		/* Check if the message length is digest hash size */
		ret = tee_alg_get_digest_size(TEE_DIGEST_HASH_TO_ALGO(algo),
					      &rsa_ssa.digest_size);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret != TEE_SUCCESS)
			return ret;

		if (msg_len != rsa_ssa.digest_size) {
			CRYPTO_TRACE("Input msg length (%zu expected %zu)",
				     msg_len, rsa_ssa.digest_size);
			return TEE_ERROR_BAD_PARAMETERS;
		}
	} else {
		rsa_ssa.hash_algo = 0;
		rsa_ssa.digest_size = 0;
	}

	/* Prepare the Key */
	rsa_ssa.key.key = key;
	rsa_ssa.key.isprivate = false;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	rsa = drvcrypt_get_ops(CRYPTO_RSA);
	if (rsa != NULL) {
		/* Prepare the Encoded Signature structure data */
		rsa_ssa.algo = algo;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_ssa.message.data = (uint8_t *)msg;
		rsa_ssa.message.length = msg_len;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		rsa_ssa.signature.data = (uint8_t *)sig;
		rsa_ssa.signature.length = sig_len;
		rsa_ssa.salt_len = (size_t)salt_len;
		//rsa_ssa.mgf = &drvcrypt_rsa_mgf1;

		ret = TEE_ERROR_NOT_IMPLEMENTED;
		if (rsa->optional.ssa_verify != NULL)
			ret = rsa->optional.ssa_verify(&rsa_ssa);

	} else {
		ret = TEE_ERROR_NOT_IMPLEMENTED;
	}

	CRYPTO_TRACE("Signature verif algo (0x%" PRIx32 ") returned 0x%" PRIx32,
		     algo, ret);

	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct drvcrypt_rsa hsm_driver_rsa = {
	.alloc_keypair = hsm_rsa_alloc_keypair,
	.alloc_publickey = hsm_rsa_allocate_publickey,
	.free_publickey = hsm_rsa_free_publickey,
	.free_keypair = hsm_rsa_free_keypair,
	.gen_keypair = NULL,
	.encrypt = hsm_rsa_encrypt,
	.decrypt = hsm_rsa_decrypt,
	.optional.ssa_sign = hsm_rsa_sign,
	.optional.ssa_verify = hsm_rsa_verify,
};

static TEE_Result hsm_register_rsa(void)
{
	return drvcrypt_register_rsa(&hsm_driver_rsa);
}

driver_init_late(hsm_register_rsa);

