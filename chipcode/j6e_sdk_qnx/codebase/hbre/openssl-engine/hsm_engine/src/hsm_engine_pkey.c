/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

struct hsm_pkey_meth pkey_meth;
struct hsm_pkey_ans1_meth pkey_ans1_meth;

int hsm_engine_pkeys(ENGINE *e, EVP_PKEY_METHOD **pkey, const int **nids, int nid)
{
	int ret = 1;
	/** List of supported pkeys algorithms as numeric ids. */
	static const int hsm_pkey_nids[] = {
		EVP_PKEY_HMAC,
		EVP_PKEY_CMAC,
		EVP_PKEY_HSM_ENGINE_CMAC,
		EVP_PKEY_RSA,
		EVP_PKEY_EC,
		EVP_PKEY_SM2,
		EVP_PKEY_X25519,
		EVP_PKEY_ED25519,
		EVP_PKEY_X448,
		EVP_PKEY_ED448,
	};

	if (pkey == NULL) {
		/* Return a list of supported NIDs (Numerical IDentifiers) */
		*nids = hsm_pkey_nids;
		ret = (int)(sizeof(hsm_pkey_nids) / sizeof(hsm_pkey_nids[0]));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	switch (nid) {
	case EVP_PKEY_HMAC:
		*pkey = pkey_meth.hmac;
		break;
	case EVP_PKEY_CMAC:
		*pkey = pkey_meth.cmac;
		break;
	case EVP_PKEY_HSM_ENGINE_CMAC:
		*pkey = pkey_meth.hsm_engine_cmac;
		break;
	case EVP_PKEY_RSA:
		*pkey = pkey_meth.rsa;
		break;
	case EVP_PKEY_EC:
		*pkey = pkey_meth.ecc;
		break;
	case EVP_PKEY_SM2:
		*pkey = pkey_meth.sm2;
		break;
	case EVP_PKEY_ED25519:
		*pkey = pkey_meth.ed25519;
		break;
	case EVP_PKEY_ED448:
		*pkey = pkey_meth.ed448;
		break;
	case EVP_PKEY_X25519:
		*pkey = pkey_meth.x25519;
		break;
	case EVP_PKEY_X448:
		*pkey = pkey_meth.x448;
		break;
	default:
		Log_Error("unsupported pkey nid: %d\n", nid);
		*pkey = NULL;
		ret = 0;
		break;
	}

error:
	return ret;
}

int hsm_engine_pkey_asn1_meths(ENGINE *e, EVP_PKEY_ASN1_METHOD **asn1_meths, const int **nids, int nid)
{
	int ret = 1;
	static const int hsm_pkey_ans1_meth_nids[] = {
		EVP_PKEY_CMAC,
		EVP_PKEY_HSM_ENGINE_CMAC,
	};

	if (asn1_meths == NULL) {
		/* Return a list of supported NIDs (Numerical IDentifiers) */
		*nids = hsm_pkey_ans1_meth_nids;
		ret = (int)(sizeof(hsm_pkey_ans1_meth_nids) / sizeof(hsm_pkey_ans1_meth_nids[0]));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	switch (nid) {
	case EVP_PKEY_CMAC:
		*asn1_meths = pkey_ans1_meth.ans1_cmac;
		break;
	case EVP_PKEY_HSM_ENGINE_CMAC:
		*asn1_meths = pkey_ans1_meth.hsm_engine_ans1_cmac;
		break;
	default:
		Log_Error("unsupported pkey nid: %d", nid);
		*asn1_meths = NULL;
		ret = 0;
		break;
	}

error:
	return ret;
}

hb_hsm_mac_ctx *hsm_engine_get_mac(EVP_MD_CTX *ctx)
{
	EVP_PKEY_CTX *pkey_ctx;
	hb_hsm_mac_ctx *mctx;

	pkey_ctx = EVP_MD_CTX_pkey_ctx(ctx);
	if (pkey_ctx == NULL) {
		Log_Error("null pkey ctx\n");
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx = (hb_hsm_mac_ctx *)EVP_PKEY_CTX_get_data(pkey_ctx);
	if (mctx == NULL) {
		Log_Error("null cmac ctx\n");
		return NULL;
	}

	return mctx;
}

int hsm_engine_mac_update_block_data(hb_hsm_mac_ctx *mctx, const void *data, size_t update_len, size_t *actual_len)
{
	TEEC_Result ret;
	size_t block_size;

	block_size = mctx->block_size;

	*actual_len = 0;

	if (mctx->buflen != 0U) {
		/* update first block */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy(mctx->buf + mctx->buflen, (const uint8_t *)data, block_size - mctx->buflen);
		ret = hb_md_update(&mctx->tee_ctx.context, mctx->buf, block_size);
		if (ret) {
			Log_Error("cmac update len %ld failed error code 0x%x\n", block_size, ret);
			return 0;
		}
		update_len -= block_size;
		*actual_len += (block_size - mctx->buflen);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		data += (block_size - mctx->buflen);
		mctx->buflen = 0;
	}

	/* update following block */
	if (update_len) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = hb_md_update(&mctx->tee_ctx.context, data, update_len);
		if (ret)  {
			Log_Error("cmac update failed error code 0x%x update len %ld\n", ret, update_len);
			return 0;
		}
		*actual_len += update_len;
	}

    return 1;
}

int hsm_engine_mac_ctrl_setkey(hb_hsm_mac_ctx *mctx, int num, void *ptr)
{
	if (num == -1) {
		num = HSM_KEYID_SIZE;
	}

	if (ptr == NULL || (num != HSM_KEYID_SIZE)) {
		Log_Error("ptr %p or num %d check failed\n", ptr, num);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mctx->keyid = *(key_serial_t *)ptr;

	return 1;
}

int hsm_engine_mac_copy(EVP_PKEY_CTX *dst, const EVP_PKEY_CTX *src)
{
	hb_hsm_mac_ctx *ctx_s, *ctx_d;

	if (dst == NULL || src == NULL) {
		Log_Error("null parameter %p %p\n", dst, src);
		return 0;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if ((ctx_d = (hb_hsm_mac_ctx *)OPENSSL_zalloc(sizeof(hb_hsm_mac_ctx))) == NULL) {
		Log_Error("malloc len %ld memory fail\n", sizeof(hb_hsm_mac_ctx));
		return 0;
    }

	EVP_PKEY_CTX_set_data(dst, ctx_d);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx_s = (hb_hsm_mac_ctx *) EVP_PKEY_CTX_get_data(src);
	if (ctx_s == NULL) {
		Log_Error("get src private data fail\n");
		return 0;
	}

	memcpy(ctx_d, ctx_s, sizeof(hb_hsm_mac_ctx));

    return 1;

}

static int hsm_engine_create_mac(void)
{
	int ret;

	ret = hsm_pkey_create_hmac();
	if (ret != 1) {
		Log_Error("create hmac pkey meth failed %d\n", ret);
		return 0;
	}

	ret = hsm_pkey_create_cmac();
	if (ret != 1) {
		Log_Error("create cmac pkey meth failed %d\n", ret);
		return 0;
	}

	ret = hsm_pkey_create_cmac_ans1_meth();
	if (ret != 1) {
		Log_Error("create cmac pkey ans1 meth failed %d\n", ret);
		return 0;
	}

	return 1;
}

int hsm_engine_create_pkey(void)
{
	int ret;

	ret = hsm_engine_create_mac();
	if (ret != 1) {
		return ret;
	}

	ret = hsm_pkey_create_ecc();
	if (ret != 1) {
		return 0;
	}

	ret = hsm_pkey_create_eddsa();
	if (ret != 1) {
		Log_Error("create eddsa pkey meth failed %d\n", ret);
		return 0;
	}

	ret = hsm_pkey_create_ecxdh();
	if (ret != 1) {
		Log_Error("create ecxdh pkey meth failed %d\n", ret);
		return 0;
	}

	ret = hsm_pkey_create_sm2();
	if (ret != 1) {
		Log_Error("create sm2 pkey meth failed %d\n", ret);
		return 0;
	}

	ret = hsm_pkey_create_rsa();
	if (ret != 1) {
		Log_Error("create rsa pkey meth failed %d\n", ret);
		return 0;
	}

	return 1;
}
