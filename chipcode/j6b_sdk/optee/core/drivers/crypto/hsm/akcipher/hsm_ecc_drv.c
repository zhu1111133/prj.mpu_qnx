/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */

/**
 * @file hsm_ecc_drv.c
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

#include <hsm_crypto_drv.h>
#include <drvcrypt_acipher.h>

#include <hsm_crypto_ipc.h>
#include "hsm_akcipher_internal.h"

#include <hb_km_secure_key.h>

/**
 * @brief free ecc keypair
 *
 * @param[in] s ecc keypair
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_ecc_free_keypair(struct ecc_keypair *s)
{
	if (s != NULL) {
		if (s->d != NULL)
			crypto_bignum_free(s->d);
		if (s->x != NULL)
			crypto_bignum_free(s->x);
		if (s->y != NULL)
			crypto_bignum_free(s->y);
		s->keyid = -1;
	}
}

/**
 * @brief allocate memory for ecc keypair
 *
 * @param[in] s ecc keypair
 * @param[in] key_size_bits key size, not used
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_ecc_alloc_keypair(struct ecc_keypair *s,
					 		size_t key_size_bits __unused)
{
	memset(s, 0, sizeof(*s));

	//实际未使用s用作key,申请256固定大小来适配crypto框架
	s->d = crypto_bignum_allocate(256);
	if (s->d == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->x = crypto_bignum_allocate(256);
	if (s->x == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->y = crypto_bignum_allocate(256);
	if (s->y == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	return TEE_SUCCESS;
err:
	hsm_ecc_free_keypair(s);

	return TEE_ERROR_OUT_OF_MEMORY;
}

/**
 * @brief free ecc keypair
 *
 * @param[in] s ecc keypair
 *
 * @return NA
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hsm_ecc_free_publickey(struct ecc_public_key *s)
{
	if (s != NULL) {
		if (s->x != NULL)
			crypto_bignum_free(s->x);
		if (s->y != NULL)
			crypto_bignum_free(s->y);
		s->keyid = -1;
	}
}

/**
 * @brief allocate memory for ecc public key
 *
 * @param[in] s ecc public key
 * @param[in] key_size_bits key size, not used
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_ecc_allocate_publickey(struct ecc_public_key *s,
					size_t key_size_bits __unused)
{
	memset(s, 0, sizeof(*s));

	s->x = crypto_bignum_allocate(256);
	if (s->x == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	s->y = crypto_bignum_allocate(256);
	if (s->y == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;

	return TEE_SUCCESS;

err:
	hsm_ecc_free_publickey(s);

	return TEE_ERROR_OUT_OF_MEMORY;
}


/**
 * @brief ECIES encrypt data
 *
 * @param[in] ecc_enc_data ecies encrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_sm2_encrypt(struct drvcrypt_ecc_ed *ecc_enc_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ecc_msg;
	Hsm_AcipherReq *ecc_req;
	struct ecc_public_key *public_key;

	if (ecc_enc_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&ecc_msg, 0, sizeof(Hsm_MsgSrvType));

	ecc_req = &ecc_msg.HsmSrv.CryptoReq.Srv.AcipherReq;

	switch (ecc_enc_data->algo) {
	case TEE_ALG_SM2_PKE:
		ecc_req->AcipherAlgo = HSM_ALGO_SM2_PKE;
		break;
	default:
		EMSG("unsupport algo 0x%x", ecc_enc_data->algo);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	ecc_req->EncryptDir = HSM_CIPHER_DIR_ENCRYPT;
	ecc_req->Ctx.Sm2Pke.Order = HSM_SM2_C1C3C2;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	public_key = (struct ecc_public_key *)ecc_enc_data->key;
	ecc_req->KeyId = (uint32_t)public_key->keyid;

	res = hsm_akcipher_encrypt(&ecc_msg, ecc_enc_data->plaintext.data, ecc_enc_data->plaintext.length,
								ecc_enc_data->ciphertext.data, &ecc_enc_data->ciphertext.length);

	return res;
}

/**
 * @brief ECIES decrypt data
 *
 * @param[in] ecc_dec_data ecies decrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_sm2_decrypt(struct drvcrypt_ecc_ed *ecc_dec_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ecc_msg;
	Hsm_AcipherReq *ecc_req;
	struct ecc_keypair *key_pair;

	if (ecc_dec_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&ecc_msg, 0, sizeof(Hsm_MsgSrvType));

	ecc_req = &ecc_msg.HsmSrv.CryptoReq.Srv.AcipherReq;

	switch (ecc_dec_data->algo) {
	case TEE_ALG_SM2_PKE:
		ecc_req->AcipherAlgo = HSM_ALGO_SM2_PKE;
		break;
	default:
		EMSG("unsupport algo 0x%x", ecc_dec_data->algo);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	ecc_req->EncryptDir = HSM_CIPHER_DIR_DECRYPT;
	ecc_req->Ctx.Sm2Pke.Order = HSM_SM2_C1C3C2;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_pair = (struct ecc_keypair *)ecc_dec_data->key;
	ecc_req->KeyId = (uint32_t)key_pair->keyid;

	res = hsm_akcipher_decrypt(&ecc_msg, ecc_dec_data->ciphertext.data, ecc_dec_data->ciphertext.length,
								ecc_dec_data->plaintext.data, &ecc_dec_data->plaintext.length);

	return res;

}

static void hsm_ecies_set_shareinfo(Hsm_EciesCtx *ecies_req_ctx, uint8_t *kdf_share_info_data, uint32_t kdf_share_info_len,
										uint8_t *hmac_share_info_data, uint32_t hmac_share_info_len)
{
	ecies_req_ctx->KdfShareinfoPhyaddr = virt_to_phys(kdf_share_info_data);
	ecies_req_ctx->KdfShareinfoLen = kdf_share_info_len;
	ecies_req_ctx->HmacShareinfoPhyaddr = virt_to_phys(hmac_share_info_data);
	ecies_req_ctx->HmacShareinfoLen = hmac_share_info_len;

	cache_operation(TEE_CACHECLEAN, kdf_share_info_data, kdf_share_info_len);
	cache_operation(TEE_CACHECLEAN, hmac_share_info_data, hmac_share_info_len);
	return;
}

static TEE_Result hsm_ecies_prepare(struct ecies_ctx *ctx, Hsm_AcipherReq *req)
{
	Hsm_EciesCtx *ecies_req_ctx = NULL;
	uint32_t kdf_mode;
	uint32_t hmac_mode;
	uint32_t hmac_key_len;
	uint8_t *kdf_share_info_data;
	uint32_t kdf_share_info_len;
	uint8_t *hmac_share_info_data;
	uint32_t hmac_share_info_len;

	kdf_mode = ctx->kdf_hash_mode;
	hmac_mode = ctx->hmac_hash_mode;
	hmac_key_len = ctx->hmac_key_len;
	kdf_share_info_data = ctx->kdf_share_info_data;
	kdf_share_info_len = ctx->kdf_share_info_len;
	hmac_share_info_data = ctx->hmac_share_info_data;
	hmac_share_info_len = ctx->hmac_share_info_len;

	req->AcipherAlgo = HSM_ALGO_ECIES;

	ecies_req_ctx = &req->Ctx.Ecies;
	
	if (tee_get_hsm_hash_type(kdf_mode, &ecies_req_ctx->EciesKdfHash)) {
		EMSG("fail to get algo 0x%x hsm algo", kdf_mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (tee_get_hsm_hash_type(hmac_mode, &ecies_req_ctx->EciesHmacHash)) {
		EMSG("fail to get algo 0x%x hsm algo", hmac_mode);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (hmac_key_len == 0U || hmac_key_len > 128U) {
		EMSG("unsupport hmac key len %d", hmac_key_len);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	ecies_req_ctx->HmacKeyLen = hmac_key_len;

	hsm_ecies_set_shareinfo(ecies_req_ctx, kdf_share_info_data, kdf_share_info_len, hmac_share_info_data, hmac_share_info_len);

	return TEE_SUCCESS;
}

/**
 * @brief ECIES encrypt data
 *
 * @param[in] ecc_enc_data ecies encrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_ecies_encrypt(struct ecies_ctx *ctx)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ecc_msg;
	Hsm_AcipherReq *ecc_req;
	uint32_t algo;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&ecc_msg, 0, sizeof(Hsm_MsgSrvType));

	ecc_req = &ecc_msg.HsmSrv.CryptoReq.Srv.AcipherReq;
	algo = ctx->algo;

	switch (algo) {
	case TEE_ALG_ECIES_P256:
		ecc_req->Ctx.Ecies.Curve = HSM_ECC_CURVE_NIST_P256;
		break;
	case TEE_ALG_ECIES_P384:
		ecc_req->Ctx.Ecies.Curve = HSM_ECC_CURVE_NIST_P384;
		break;
	case TEE_ALG_ECIES_P521:
		ecc_req->Ctx.Ecies.Curve = HSM_ECC_CURVE_NIST_P521;
		break;
	default:
		EMSG("unsupport algo 0x%x", algo);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	res = hsm_ecies_prepare(ctx, ecc_req);
	if (res) {
		EMSG("algo %d set encrypt mode fail", algo);
		return res;
	}

	ecc_req->EncryptDir = HSM_CIPHER_DIR_ENCRYPT;
	ecc_req->KeyId = (uint32_t)ctx->keyid;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	res = hsm_akcipher_encrypt(&ecc_msg, ctx->src, (size_t)ctx->srclen, ctx->dst, (size_t *)(void *)ctx->dstlen);

	return res;
}

/**
 * @brief ECIES decrypt data
 *
 * @param[in] ecc_dec_data ecies decrypt context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result hsm_ecies_decrypt(struct ecies_ctx *ctx)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ecc_msg;
	Hsm_AcipherReq *ecc_req;
	uint32_t algo;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&ecc_msg, 0, sizeof(Hsm_MsgSrvType));

	ecc_req = &ecc_msg.HsmSrv.CryptoReq.Srv.AcipherReq;
	algo = ctx->algo;

	switch (algo) {
	case TEE_ALG_ECIES_P256:
		ecc_req->Ctx.Ecies.Curve = HSM_ECC_CURVE_NIST_P256;
		break;
	case TEE_ALG_ECIES_P384:
		ecc_req->Ctx.Ecies.Curve = HSM_ECC_CURVE_NIST_P384;
		break;
	case TEE_ALG_ECIES_P521:
		ecc_req->Ctx.Ecies.Curve = HSM_ECC_CURVE_NIST_P521;
		break;
	default:
		EMSG("unsupport algo 0x%x", ctx->algo);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	res = hsm_ecies_prepare(ctx, ecc_req);
	if (res) {
		EMSG("algo %d set decrypt mode fail", algo);
		return res;
	}

	ecc_req->EncryptDir = HSM_CIPHER_DIR_DECRYPT;
	ecc_req->KeyId = (uint32_t)ctx->keyid;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	res = hsm_akcipher_decrypt(&ecc_msg, ctx->src, (size_t)ctx->srclen, ctx->dst, (size_t *)(void *)ctx->dstlen);

	return res;

}

/**
 * @NO{S06E08C02U}
 * @ASIL{B}
 * @brief set ecc sign request params according to the sign context
 *
 * @param[in] ecc_sign_data ecdsa sign context
 * @param[out] ecc_req ecdsa sign request
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result tee2hsm_ecc_signverify(struct drvcrypt_sign_data *ecc_data, Hsm_SignReq *ecc_req)
{
	Hsm_AlgoType algo;
	uint32_t curve = HSM_ECC_CURVE_MAX;

	switch (ecc_data->algo) {
	case TEE_ALG_ECDSA_P256:
		curve = HSM_ECC_CURVE_NIST_P256;
		algo = HSM_ALGO_ECDSA;
		break;
	case TEE_ALG_ECDSA_P384:
		curve = HSM_ECC_CURVE_NIST_P384;
		algo = HSM_ALGO_ECDSA;
		break;
	case TEE_ALG_ECDSA_P521:
		curve = HSM_ECC_CURVE_NIST_P521;
		algo = HSM_ALGO_ECDSA;
		break;
	case TEE_ALG_SM2_DSA_SM3:
		algo = HSM_ALGO_SM2_DSA;
		ecc_req->Ctx.Sm2Sm9Dsa.IdPhyaddr = virt_to_phys(ecc_data->identity.data);
		ecc_req->Ctx.Sm2Sm9Dsa.IdLength = (uint32_t)ecc_data->identity.length;
		cache_operation(TEE_CACHECLEAN, ecc_data->identity.data, ecc_data->identity.length);
		break;
	default:
		EMSG("unsupport algo %u", ecc_data->algo);
		return TEE_ERROR_NOT_SUPPORTED;
	}

	if (algo != HSM_ALGO_SM2_DSA) {
		ecc_req->Ctx.Ecdsa.Curve = curve;
	}
	ecc_req->SignAlgo = algo;

	return TEE_SUCCESS;
}

/**
 * @brief ECDSA/SM2 sign operation
 *
 * @param[in] ecc_sign_data ecdsa sign context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_ecc_sign(struct drvcrypt_sign_data *ecc_sign_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ecc_msg;
	Hsm_SignReq *ecc_req;
	struct ecc_keypair *key_pair;
	size_t *sig_len;

	if (ecc_sign_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&ecc_msg, 0, sizeof(Hsm_MsgSrvType));

	ecc_req = &ecc_msg.HsmSrv.CryptoReq.Srv.SignReq;

	res = tee2hsm_ecc_signverify(ecc_sign_data, ecc_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	ecc_req->SignDir = HSM_SIGN_DIR_SIGN;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_pair = (struct ecc_keypair *)ecc_sign_data->key;
	ecc_req->KeyId = (uint32_t)key_pair->keyid;
	sig_len = &ecc_sign_data->signature.length;
	res = hsm_akcipher_sign(&ecc_msg, ecc_sign_data->message.data, ecc_sign_data->message.length, 
							ecc_sign_data->signature.data, sig_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("ecc sign ipc fail with code 0x%x", res);
		return res;
	}

	ecc_sign_data->signature.length = *sig_len;
	
	return res;
}

/**
 * @brief ECDSA/SM2 verify operation
 *
 * @param[in] ecc_verify_data ecdsa verify context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_ecc_verify(struct drvcrypt_sign_data *ecc_verify_data)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType ecc_msg;
	Hsm_SignReq *ecc_req;
	struct ecc_public_key *public_key;

	if (ecc_verify_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	memset((void*)&ecc_msg, 0, sizeof(Hsm_MsgSrvType));

	ecc_req = &ecc_msg.HsmSrv.CryptoReq.Srv.SignReq;

	res = tee2hsm_ecc_signverify(ecc_verify_data, ecc_req);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS)
		return res;

	ecc_req->SignDir = HSM_SIGN_DIR_VERIFY;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	public_key = (struct ecc_public_key *)ecc_verify_data->key;
	ecc_req->KeyId = (uint32_t)public_key->keyid;
	res = hsm_akcipher_verify(&ecc_msg, ecc_verify_data->message.data, ecc_verify_data->message.length, 
									ecc_verify_data->signature.data, ecc_verify_data->signature.length);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("ecc verify ipc fail with code 0x%x", res);
		return res;
	}

	return res;
}

static TEE_Result hsm_ecc_shared_secret_preapre(Hsm_KppReq *kpp_req, struct drvcrypt_secret_data *ecc_data)
{
	struct ecc_keypair *key_pair;
	struct ecc_public_key *public_key;
	uint32_t tee_curve;
	uint32_t hsm_curve;

	tee_curve = ecc_data->curve;

	switch (tee_curve) {
	case TEE_ECC_CURVE_NIST_P256:
		hsm_curve = HSM_ECC_CURVE_NIST_P256;
		break;
	case TEE_ECC_CURVE_NIST_P384:
		hsm_curve = HSM_ECC_CURVE_NIST_P384;
		break;
	case TEE_ECC_CURVE_NIST_P521:
		hsm_curve = HSM_ECC_CURVE_NIST_P521;
		break;
	default:
		EMSG("unsupport algo %u", tee_curve);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	key_pair = (struct ecc_keypair *)ecc_data->key_priv;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	public_key = (struct ecc_public_key *)ecc_data->key_pub;

	kpp_req->KppAlgo = HSM_ALGO_ECDH;
	kpp_req->OwnKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)key_pair->keyid);
	kpp_req->PeerKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)public_key->keyid);
	kpp_req->DeriveKeyLen = (uint32_t)ecc_data->secret.length;
	kpp_req->Ctx.Ecdh.Curve = hsm_curve;

	return TEE_SUCCESS;
}

/**
 * @NO{S06E08C06I}
 * @ASIL{B}
 * @brief ECDH operation
 *
 * @param[in] ecc_data ecdh context
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
static TEE_Result hsm_ecc_shared_secret(struct drvcrypt_secret_data *ecc_data)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType kpp_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_KppReq *kpp_req;
	int64_t secret_keyid = -1;
	uint32_t key_bit_len = 0;

	if (ecc_data == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (ecc_data->secret.length < HSM_KEY_ID_LENGTH) {
		ecc_data->secret.length = HSM_KEY_ID_LENGTH;
		return TEE_ERROR_SHORT_BUFFER;
	}

	memset((void*)&kpp_msg, 0, sizeof(Hsm_MsgSrvType));

	kpp_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_KPP;

	kpp_req = &kpp_msg.HsmSrv.CryptoReq.Srv.KppReq;

	ret = hsm_ecc_shared_secret_preapre(kpp_req, ecc_data);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("ecc kpp prepare fail 0x%x", ret);
		return ret;
	}

	ret = hsm_crypto_ipc(&kpp_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("ecdh ipc fail with code 0x%x", ret);
		return ret;
	}

	key_bit_len = reply_msg->OutLen * 8U;

	secret_keyid = (int64_t)reply_msg->DeriveKeyId;

	ret = hsm_add_share_secret_keyid(secret_keyid, key_bit_len, &secret_keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("add secret key fail with code 0x%x", ret);
		return ret;
	}

	memcpy(ecc_data->secret.data, (uint8_t *)&secret_keyid, HSM_KEY_ID_LENGTH);
	ecc_data->secret.length = HSM_KEY_ID_LENGTH;

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void crypto_acipher_sm2_kep_derive_prepare(Hsm_KppReq *kpp_req, struct ecc_keypair *my_key,
					 struct ecc_keypair *my_eph_key,
					 struct ecc_public_key *peer_key,
					 struct ecc_public_key *peer_eph_key,
					 struct sm2_kep_parms *p)
{
	Hsm_Sm2Sm9KepCtx *sm2_kep_ctx;
	const uint8_t *own_id;
	uint32_t own_id_len;
	const uint8_t *peer_id;
	uint32_t peer_id_len;

	kpp_req->KppAlgo = HSM_ALGO_SM2_KEP;
	kpp_req->OwnKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)my_key->keyid);
	kpp_req->PeerKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)peer_key->keyid);
	kpp_req->DeriveKeyLen = (uint32_t)p->out_len;

	sm2_kep_ctx = &kpp_req->Ctx.Sm2Kep;

	sm2_kep_ctx->OwnEphemeralKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)my_eph_key->keyid);
	sm2_kep_ctx->PeerEphemeralKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)peer_eph_key->keyid);

	sm2_kep_ctx->Role = p->is_initiator ? ROLE_INITIATOR : ROLE_RESPONDER;

	if (p->is_initiator) {
		own_id = p->initiator_id;
		own_id_len = (uint32_t)p->initiator_id_len;
		peer_id = p->responder_id;
		peer_id_len = (uint32_t)p->responder_id_len;
	} else {
		own_id = p->responder_id;
		own_id_len = (uint32_t)p->responder_id_len;
		peer_id = p->initiator_id;
		peer_id_len = (uint32_t)p->initiator_id_len;
	}

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	sm2_kep_ctx->OwnIdPhyaddr = virt_to_phys((void *)own_id);
	sm2_kep_ctx->OwnIdLength = own_id_len;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	sm2_kep_ctx->PeerIdPhyaddr = virt_to_phys((void *)peer_id);
	sm2_kep_ctx->PeerIdLength = peer_id_len;

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	cache_operation(TEE_CACHECLEAN, (void *)own_id, own_id_len);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	cache_operation(TEE_CACHECLEAN, (void *)peer_id, peer_id_len);

}

/**
 * @NO{S06E08C06I}
 * @ASIL{B}
 * @brief sm2 key exchange operation
 *
 * @param[in] my_key my private key id
 * @param[in] my_eph_key my ephemeral private key id
 * @param[in] peer_key friend private key id
 * @param[in] peer_eph_key friend ephemeral private key id
 * @param[in] p sm2 keyexchange params
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_acipher_sm2_kep_derive_hsm(struct ecc_keypair *my_key,
					 struct ecc_keypair *my_eph_key,
					 struct ecc_public_key *peer_key,
					 struct ecc_public_key *peer_eph_key,
					 struct sm2_kep_parms *p)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType kpp_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_KppReq *kpp_req;
	int64_t secret_keyid = -1;
	uint32_t key_bit_len = 0;

	if (my_key == NULL || my_eph_key == NULL || peer_key == NULL || peer_eph_key == NULL || p == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (p->out_len < HSM_KEY_ID_LENGTH) {
		p->out_len = HSM_KEY_ID_LENGTH;
		return TEE_ERROR_SHORT_BUFFER;
	}

	memset((void*)&kpp_msg, 0, sizeof(Hsm_MsgSrvType));

	kpp_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_KPP;
	kpp_req = &kpp_msg.HsmSrv.CryptoReq.Srv.KppReq;

	crypto_acipher_sm2_kep_derive_prepare(kpp_req, my_key, my_eph_key, peer_key, peer_eph_key, p);

	ret = hsm_crypto_ipc(&kpp_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("sm2 kep ipc fail with code 0x%x", ret);
		return ret;
	}

	key_bit_len = reply_msg->OutLen * 8U;

	secret_keyid = (int64_t)reply_msg->DeriveKeyId;

	ret = hsm_add_share_secret_keyid(secret_keyid, key_bit_len, &secret_keyid);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("add secret key fail with code 0x%x", ret);
		return ret;
	}

	memcpy(p->out, (uint8_t *)&secret_keyid, HSM_KEY_ID_LENGTH);
	p->out_len = HSM_KEY_ID_LENGTH;

	return ret;
}

/*
 * Registration of the ECC Driver
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct drvcrypt_ecc hsm_driver_ecc = {
	.alloc_keypair = hsm_ecc_alloc_keypair,
	.alloc_publickey = hsm_ecc_allocate_publickey,
	.free_publickey = hsm_ecc_free_publickey,
	.gen_keypair = NULL,
	.sign = hsm_ecc_sign,
	.verify = hsm_ecc_verify,
	.encrypt = hsm_sm2_encrypt,
	.decrypt = hsm_sm2_decrypt,
	.shared_secret = hsm_ecc_shared_secret,
};

static TEE_Result hsm_register_ecc(void)
{
	return drvcrypt_register_ecc(&hsm_driver_ecc);
}

driver_init_late(hsm_register_ecc);
