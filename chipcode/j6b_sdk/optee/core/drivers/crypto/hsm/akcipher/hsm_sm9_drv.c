/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2023, Horizon.ai - All Rights Reserved
 */
 
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>

#include <hsm_crypto_drv.h>

#include <hsm_crypto_ipc.h>
#include "hsm_akcipher_internal.h"

#include <hb_km_secure_key.h>

static TEE_Result hsm_sm9_check(struct sm9_ctx *ctx)
{
	uint8_t *src;
	uint32_t srclen;
	uint8_t *dst;
	uint32_t *dstlen;
	uint8_t *id;
	uint32_t idlen;

	if (ctx == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	src = ctx->src;
	srclen = ctx->srclen;
	dst = ctx->dst;
	dstlen = ctx->dstlen;

	if (src == NULL || srclen == 0U || dst == NULL || dstlen == NULL) {
		EMSG("sm9 encrypt check param fail %p %d %p %p", src, srclen, dst, dstlen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	id = ctx->id;
	idlen = ctx->idlen;

	if (id == NULL || idlen == 0U) {
		EMSG("sm9 encrypt check id fail %p %d", id, idlen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	return TEE_SUCCESS;
}

static void hsm_sm9_enc_set_id(Hsm_Sm9PkeCtx *pke_ctx, uint8_t *id, uint32_t idlen)
{
	pke_ctx->IdPhyaddr = virt_to_phys((void *)id);
	pke_ctx->IdLength = idlen;

	cache_operation(TEE_CACHECLEAN, id, idlen);

	return;
}

TEE_Result hsm_sm9_encrypt(struct sm9_ctx *enc_ctx)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType sm9_msg;
	Hsm_AcipherReq *sm9_req;
	Hsm_Sm9PkeCtx *pke_ctx;
	uint8_t *id;
	uint32_t idlen;

	res = hsm_sm9_check(enc_ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	memset((void*)&sm9_msg, 0, sizeof(Hsm_MsgSrvType));

	sm9_req = &sm9_msg.HsmSrv.CryptoReq.Srv.AcipherReq;

	sm9_req->AcipherAlgo = HSM_ALGO_SM9_PKE;
	sm9_req->EncryptDir = HSM_CIPHER_DIR_ENCRYPT;
	sm9_req->KeyId = (uint32_t)enc_ctx->master_keyid;

	pke_ctx = &sm9_req->Ctx.Sm9Pke;
	id = enc_ctx->id;
	idlen = enc_ctx->idlen;

	hsm_sm9_enc_set_id(pke_ctx, id, idlen);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	res = hsm_akcipher_encrypt(&sm9_msg, enc_ctx->src, enc_ctx->srclen, enc_ctx->dst, (size_t *)(void *)enc_ctx->dstlen);

	return res;
}

TEE_Result hsm_sm9_decrypt(struct sm9_ctx *dec_ctx)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType sm9_msg;
	Hsm_AcipherReq *sm9_req;
	Hsm_Sm9PkeCtx *pke_ctx;
	uint8_t *id;
	uint32_t idlen;

	res = hsm_sm9_check(dec_ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	memset((void*)&sm9_msg, 0, sizeof(Hsm_MsgSrvType));

	sm9_req = &sm9_msg.HsmSrv.CryptoReq.Srv.AcipherReq;

	sm9_req->AcipherAlgo = HSM_ALGO_SM9_PKE;
	sm9_req->EncryptDir = HSM_CIPHER_DIR_DECRYPT;
	sm9_req->KeyId = (uint32_t)dec_ctx->master_keyid;

	pke_ctx = &sm9_req->Ctx.Sm9Pke;
	id = dec_ctx->id;
	idlen = dec_ctx->idlen;

	hsm_sm9_enc_set_id(pke_ctx, id, idlen);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	res = hsm_akcipher_decrypt(&sm9_msg, dec_ctx->src, dec_ctx->srclen, dec_ctx->dst, (size_t *)(void *)dec_ctx->dstlen);
	return res;
}

TEE_Result hsm_sm9_sign(struct sm9_ctx *sign_ctx)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType sm9_msg;
	Hsm_SignReq *sm9_req;
	Hsm_Sm2Sm9DsaCtx *dsa_ctx;
	uint8_t *id;
	uint32_t idlen;

	res = hsm_sm9_check(sign_ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	if (*sign_ctx->dstlen < 97U) {
		EMSG("sm9 sign check dstlen fail %d", *sign_ctx->dstlen);
		*sign_ctx->dstlen = 97U;
		return TEE_ERROR_SHORT_BUFFER;
	}

	memset((void*)&sm9_msg, 0, sizeof(Hsm_MsgSrvType));

	sm9_req = &sm9_msg.HsmSrv.CryptoReq.Srv.SignReq;

	sm9_req->SignAlgo = HSM_ALGO_SM9_DSA;
	sm9_req->SignDir = HSM_SIGN_DIR_SIGN;
	sm9_req->KeyId = (uint32_t)sign_ctx->master_keyid;

	dsa_ctx = &sm9_req->Ctx.Sm2Sm9Dsa;
	id = sign_ctx->id;
	idlen = sign_ctx->idlen;

	dsa_ctx->IdPhyaddr = virt_to_phys((void *)id);
	dsa_ctx->IdLength = idlen;

	cache_operation(TEE_CACHECLEAN, id, idlen);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	res = hsm_akcipher_sign(&sm9_msg, sign_ctx->src, sign_ctx->srclen, sign_ctx->dst, (size_t *)(void *)sign_ctx->dstlen);

	return res;
}

TEE_Result hsm_sm9_verify(struct sm9_ctx *verify_ctx)
{
	TEE_Result res = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType sm9_msg;
	Hsm_SignReq *sm9_req;
	Hsm_Sm2Sm9DsaCtx *dsa_ctx;
	uint8_t *id;
	uint32_t idlen;

	res = hsm_sm9_check(verify_ctx);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		return res;
	}

	if (*verify_ctx->dstlen != 97U) {
		EMSG("sm9 verify check dstlen fail %d", *verify_ctx->dstlen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	memset((void*)&sm9_msg, 0, sizeof(Hsm_MsgSrvType));

	sm9_req = &sm9_msg.HsmSrv.CryptoReq.Srv.SignReq;

	sm9_req->SignAlgo = HSM_ALGO_SM9_DSA;
	sm9_req->SignDir = HSM_SIGN_DIR_VERIFY;
	sm9_req->KeyId = (uint32_t)verify_ctx->master_keyid;

	dsa_ctx = &sm9_req->Ctx.Sm2Sm9Dsa;
	id = verify_ctx->id;
	idlen = verify_ctx->idlen;

	dsa_ctx->IdPhyaddr = virt_to_phys((void *)id);
	dsa_ctx->IdLength = idlen;

	cache_operation(TEE_CACHECLEAN, id, idlen);

	res = hsm_akcipher_verify(&sm9_msg, verify_ctx->src, verify_ctx->srclen, verify_ctx->dst, *verify_ctx->dstlen);

	return res;
}

static TEE_Result hsm_sm9_kep_check(struct sm9_ctx *ctx, uint8_t *derive_keyid, uint32_t *derive_keylen)
{
	uint8_t *own_id;
	uint32_t own_idlen;
	uint8_t *peer_id;
	uint32_t peer_idlen;

	if (ctx == NULL || derive_keyid == NULL || derive_keylen == NULL) {
		EMSG("sm9 key exchange check param fail %p %p %p", ctx, derive_keyid, derive_keylen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	own_id = ctx->id;
	own_idlen = ctx->idlen;
	peer_id = ctx->peer_id;
	peer_idlen = ctx->peer_idlen;

	if (own_id == NULL || own_idlen == 0U || peer_id == NULL || peer_idlen == 0U) {
		EMSG("sm9 key exchange check id fail %p %d %p %d", own_id, own_idlen, peer_id, peer_idlen);
		return TEE_ERROR_BAD_PARAMETERS;
	}

	if (*derive_keylen < HSM_KEY_ID_LENGTH) {
		*derive_keylen = (uint32_t)HSM_KEY_ID_LENGTH;
		return TEE_ERROR_SHORT_BUFFER;
	}

	return TEE_SUCCESS;

}

static void hsm_sm9_kep_set_id(struct sm9_ctx *ctx, Hsm_Sm2Sm9KepCtx *kep_ctx)
{
	uint8_t *own_id;
	uint32_t own_idlen;
	uint8_t *peer_id;
	uint32_t peer_idlen;

	own_id = ctx->id;
	own_idlen = ctx->idlen;

	kep_ctx->OwnIdPhyaddr = virt_to_phys((void *)own_id);
	kep_ctx->OwnIdLength = own_idlen;

	peer_id = ctx->peer_id;
	peer_idlen = ctx->peer_idlen;

	kep_ctx->PeerIdPhyaddr = virt_to_phys((void *)peer_id);
	kep_ctx->PeerIdLength = peer_idlen;

	cache_operation(TEE_CACHECLEAN, own_id, own_idlen);
	cache_operation(TEE_CACHECLEAN, peer_id, peer_idlen);

	return;
}

TEE_Result hsm_sm9_keyexchange(struct sm9_ctx *ctx, uint8_t *derive_keyid, uint32_t *derive_keylen)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType sm9_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	Hsm_KppReq *sm9_req;
	Hsm_Sm2Sm9KepCtx *kep_ctx;
	int64_t secret_keyid = -1;
	uint32_t key_bit_len = 0;
	int64_t master_keyid;
	int64_t own_eph_keyid;
	int64_t peer_eph_keyid;
	Hsm_KeyExchangeRole Role;

	ret = hsm_sm9_kep_check(ctx, derive_keyid, derive_keylen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		return ret;
	}

	memset((void*)&sm9_msg, 0, sizeof(Hsm_MsgSrvType));

	sm9_msg.HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_KPP;
	sm9_req = &sm9_msg.HsmSrv.CryptoReq.Srv.KppReq;
	kep_ctx = &sm9_req->Ctx.Sm9Kep;

	master_keyid = ctx->master_keyid;
	own_eph_keyid = ctx->own_eph_keyid;
	peer_eph_keyid = ctx->peer_eph_keyid;

	sm9_req->KppAlgo = HSM_ALGO_SM9_KEP;
	sm9_req->OwnKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)master_keyid);
	sm9_req->DeriveKeyLen = *derive_keylen;
	kep_ctx->OwnEphemeralKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)own_eph_keyid);
	kep_ctx->PeerEphemeralKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid((uint32_t)peer_eph_keyid);

	Role = (ctx->role == 0U) ? ROLE_INITIATOR : ROLE_RESPONDER;
	kep_ctx->Role = Role;

	hsm_sm9_kep_set_id(ctx, kep_ctx);

	ret = hsm_crypto_ipc(&sm9_msg, &reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("sm9 kep ipc fail with code 0x%x", ret);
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
	memcpy(derive_keyid, (uint8_t *)&secret_keyid, HSM_KEY_ID_LENGTH);
	*derive_keylen = (uint32_t)HSM_KEY_ID_LENGTH;

	return ret;
}

