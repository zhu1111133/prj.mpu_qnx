// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2022, Technology Innovation Institute (TII)
 */

/**
 * @file hsm_x25519_drv.c
 *
 * @NO{S06E08C06I}
 * @ASIL{B}
 */

#include <crypto/crypto.h>
#include <stdlib.h>
#include <string.h>
#include <string_ext.h>
#include <tee_api_types.h>
#include <mm/core_mmu.h>
#include <mm/core_memprot.h>
#include <trace.h>
#include <utee_defines.h>

#include <hsm_crypto_ipc.h>
#include <hsm_crypto_drv.h>

#include <hb_km_secure_key.h>


static TEE_Result crypto_x25519_shared_secret_ipc(Hsm_MsgSrvType *x25519_msg, Hsm_CryptoReply **reply_msg,
							uint32_t local_keyid, uint32_t peer_keyid, uint32_t derive_keylen)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_KppReq *x25519_req = NULL;

	x25519_msg->HsmSrv.CryptoReq.Cmd = HSM_CRYPT_CMD_KPP;

	x25519_req = &x25519_msg->HsmSrv.CryptoReq.Srv.KppReq;
	x25519_req->KppAlgo = HSM_ALGO_X25519;
	x25519_req->OwnKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(local_keyid);
	x25519_req->PeerKeyId = (uint32_t)hobot_km_trans_opteekeyid2hsmkeyid(peer_keyid);
	x25519_req->DeriveKeyLen = derive_keylen;

	ret = hsm_crypto_ipc(x25519_msg, reply_msg);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("x25519 ipc fail with code 0x%x", ret);
	}

	return ret;
}

/**
 * @brief x25519 key exchange operation
 *
 * @param[in] private_key own private key
 * @param[in] public_key friend public key
 * @param[out] secret derive key data
 * @param[out] secret_len length of derive key
 *
 * @return TEE_SUCCESS: success; others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_x25519_shared_secret_hsm(struct montgomery_keypair
					       *private_key,
					       void *public_key,
					       void *secret,
					       unsigned long *secret_len)
{
	TEE_Result ret = TEE_ERROR_GENERIC;
	Hsm_MsgSrvType x25519_msg;
	Hsm_CryptoReply *reply_msg = NULL;
	uint32_t local_keyid;
	uint32_t peer_keyid;
	uint32_t derive_keylen;
	int64_t secret_keyid = -1;
	uint32_t key_bit_len = 0;

	if (private_key == NULL || public_key == NULL || secret == NULL || secret_len == NULL)
		return TEE_ERROR_BAD_PARAMETERS;

	if (*secret_len < HSM_KEY_ID_LENGTH) {
		*secret_len = HSM_KEY_ID_LENGTH;
		EMSG("secret len is too short");
		return TEE_ERROR_SHORT_BUFFER;
	}

	local_keyid = (uint32_t)private_key->keyid;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	peer_keyid = (uint32_t)*((int64_t *)(void *)public_key);
	derive_keylen = (uint32_t)(*secret_len);

	memset((void*)&x25519_msg, 0, sizeof(Hsm_MsgSrvType));

	//IPC
	ret = crypto_x25519_shared_secret_ipc(&x25519_msg, &reply_msg, local_keyid, peer_keyid, derive_keylen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		EMSG("x25519 ipc fail with code 0x%x", ret);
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
	memcpy(secret, (void *)&secret_keyid, HSM_KEY_ID_LENGTH);
	*secret_len = HSM_KEY_ID_LENGTH;

	return ret;

}


