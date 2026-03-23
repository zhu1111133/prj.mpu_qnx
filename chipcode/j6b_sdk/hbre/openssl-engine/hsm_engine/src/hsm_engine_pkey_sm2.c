/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

#include <crypto/sm2.h>
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>

struct SM2_Ciphertext_st {
    BIGNUM *C1x;
    BIGNUM *C1y;
    ASN1_OCTET_STRING *C3;
    ASN1_OCTET_STRING *C2;
};

typedef struct SM2_Ciphertext_st SM2_Ciphertext;
DECLARE_ASN1_FUNCTIONS(SM2_Ciphertext)

ASN1_SEQUENCE(SM2_Ciphertext) = {
    ASN1_SIMPLE(SM2_Ciphertext, C1x, BIGNUM),
    ASN1_SIMPLE(SM2_Ciphertext, C1y, BIGNUM),
    ASN1_SIMPLE(SM2_Ciphertext, C3, ASN1_OCTET_STRING),
    ASN1_SIMPLE(SM2_Ciphertext, C2, ASN1_OCTET_STRING),
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
} ASN1_SEQUENCE_END(SM2_Ciphertext)

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
IMPLEMENT_ASN1_FUNCTIONS(SM2_Ciphertext)

static size_t ec_field_size(const EC_GROUP *group)
{
    /* Is there some simpler way to do this? */
	BIGNUM *p = BN_new();
    BIGNUM *a = BN_new();
    BIGNUM *b = BN_new();
    size_t field_size = 0;

    if (p == NULL || a == NULL || b == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;

    if (EC_GROUP_get_curve(group, p, a, b, NULL) == 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;

    field_size = ((size_t)BN_num_bits(p) + 7U) / 8U;

err1:
    BN_free(p);
    BN_free(a);
    BN_free(b);

    return field_size;
}

static int check_sm2_plaintext_size(const unsigned char *ct, size_t ct_size, size_t *pt_size, 
									struct SM2_Ciphertext_st **sm2_cipher)
{
	struct SM2_Ciphertext_st *cipher;

    cipher = d2i_SM2_Ciphertext(NULL, &ct, (long)ct_size);

    if (cipher == NULL) {
        Log_Error("null sm2 cipher\n");
        return 0;
    }

    *pt_size = (size_t)cipher->C2->length;
	*sm2_cipher = cipher;

    return 1;
}

static int check_sm2_ciphertext_size(const EC_KEY *key, const EVP_MD *digest, size_t msg_len,
                        size_t *ct_size)
{
    const int field_size = (int)ec_field_size(EC_KEY_get0_group(key));
    const int md_size = EVP_MD_size(digest);
    int sz;

    if (ct_size == NULL)
        return 0;

    if (field_size == 0 || md_size < 0)
        return 0;

    /* Integer and string are simple type; set constructed = 0, means primitive and definite length encoding. */
    sz = 2 * ASN1_object_size(0, field_size + 1, V_ASN1_INTEGER)
         + ASN1_object_size(0, md_size, V_ASN1_OCTET_STRING)
         + ASN1_object_size(0, (int)msg_len, V_ASN1_OCTET_STRING);
    /* Sequence is structured type; set constructed = 1, means constructed and definite length encoding. */
    *ct_size = (size_t)ASN1_object_size(1, sz, V_ASN1_SEQUENCE);

    return 1;
}

static int hsm_engine_pkey_sm2_encdec_init(EVP_PKEY_CTX *ctx, uint32_t mode)
{
	hsm_asym_ec *hsm_sm2;
	EVP_PKEY *pkey;
	EC_KEY* ec;
	uint32_t sm2_algo;
	hb_akcipher_config akcipher_config;
	key_serial_t keyid;
	int ret;

	hsm_sm2 = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_sm2 == NULL) {
		Log_Error("null sm2 ctx\n");
		return 0;
	}

	sm2_algo = TA_ALG_SM2_PKE;

	keyid = hsm_sm2->keyid;
	hsm_sm2->algo = sm2_algo;

	memset(&akcipher_config, 0, sizeof(akcipher_config));
	akcipher_config.key = (uint8_t *)&keyid;
	akcipher_config.keylen = (uint32_t)sizeof(keyid);
	akcipher_config.mode = mode;
	akcipher_config.algo = sm2_algo;

	ret = (int)hb_akcipher_init(&hsm_sm2->context, &akcipher_config);
	if (ret) {
		Log_Error("init sm2 encrypt/decrypt fail with error code 0x%x\n", ret);
		return -1;
	}

	hsm_sm2->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_pkey_sm2_enc_init(EVP_PKEY_CTX *ctx)
{
	return hsm_engine_pkey_sm2_encdec_init(ctx, EN_MODE_ENCRYPT);
}

static int hsm_engine_pkey_sm2_dec_init(EVP_PKEY_CTX *ctx)
{
	return hsm_engine_pkey_sm2_encdec_init(ctx, EN_MODE_DECRYPT);
}

static int hsm_engine_pkey_sm2_cipher_bin_to_c1(struct SM2_Ciphertext_st *sm2_cipher, const uint8_t *C1)
{
	int ret;

	sm2_cipher->C1x = BN_bin2bn(C1, SM2_KEY_BYTE_LEN, NULL);
	if (sm2_cipher->C1x == NULL) {
		Log_Error("convert c1x to bignum fail\n");
		return -1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	sm2_cipher->C1y = BN_bin2bn(C1 + SM2_KEY_BYTE_LEN, SM2_KEY_BYTE_LEN, NULL);
	if (sm2_cipher->C1y == NULL) {
		Log_Error("convert c1y to bignum fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

static int hsm_engine_pkey_sm2_cipher_bin_to_c3(struct SM2_Ciphertext_st *sm2_cipher, const uint8_t *C3, int C3_size)
{
	int ret;

	sm2_cipher->C3 = ASN1_OCTET_STRING_new();
	if (sm2_cipher->C3 == NULL) {
		Log_Error("fail to new C3 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = ASN1_OCTET_STRING_set(sm2_cipher->C3, C3, C3_size);
	if (ret == 0) {
		Log_Error("fail to set C3 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

static int hsm_engine_pkey_sm2_cipher_bin_to_c2(struct SM2_Ciphertext_st *sm2_cipher, const uint8_t *C2, int C2_size)
{
	int ret;

	sm2_cipher->C2 = ASN1_OCTET_STRING_new();
	if (sm2_cipher->C2 == NULL) {
		Log_Error("fail to new C2 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = ASN1_OCTET_STRING_set(sm2_cipher->C2, C2, C2_size);
	if (ret == 0) {
		Log_Error("fail to set C2 asn1 octet string\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

/* free resoure in caller */
static int hsm_engine_pkey_sm2_cipher_bin_to_der(struct SM2_Ciphertext_st *sm2_cipher, 
										const EVP_MD *md, const uint8_t *raw_in, size_t raw_in_length)
{
	const uint8_t *C1;
	const uint8_t *C2;
	const uint8_t *C3;
	int C1_size;
	int C2_size;
	int C3_size;
	int ret;

	if (sm2_cipher == NULL || md == NULL || raw_in == NULL || raw_in_length == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", sm2_cipher, md, raw_in, raw_in_length);
		return -1;
	}

	memset(sm2_cipher, 0, sizeof(struct SM2_Ciphertext_st));

	/* sm2 cipher: C1C3C2 */

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C1 = raw_in + 1;
	C1_size = 1 + SM2_KEY_BYTE_LEN * 2;

	ret = hsm_engine_pkey_sm2_cipher_bin_to_c1(sm2_cipher, C1);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C3 = raw_in + C1_size;
    C3_size = EVP_MD_size(md);

	ret = hsm_engine_pkey_sm2_cipher_bin_to_c3(sm2_cipher, C3, C3_size);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C2 = raw_in + C1_size + C3_size;
	C2_size = (int)raw_in_length - C1_size - C3_size;

	ret = hsm_engine_pkey_sm2_cipher_bin_to_c2(sm2_cipher, C2, C2_size);
	if (ret != 1) {
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hsm_engine_pkey_sm2_free_res(struct SM2_Ciphertext_st *sm2_cipher)
{
    BIGNUM *C1x = NULL;
    BIGNUM *C1y = NULL;
    ASN1_OCTET_STRING *C3 = NULL;
    ASN1_OCTET_STRING *C2 = NULL;

	C2 = sm2_cipher->C2;
	if (C2 != NULL) {
    	ASN1_OCTET_STRING_free(C2);
		sm2_cipher->C2 = NULL;
	}

	C3 = sm2_cipher->C3;
	if (C3 != NULL) {
    	ASN1_OCTET_STRING_free(C3);
		sm2_cipher->C3 = NULL;
	}

	C1y = sm2_cipher->C1y;
	if (C1y != NULL) {
		BN_free(C1y);
		sm2_cipher->C1y = NULL;
	}

	C1x = sm2_cipher->C1x;
	if (C1x != NULL) {
		BN_free(C1x);
		sm2_cipher->C1x = NULL;
	}

    return;
}

//in: raw signature C1C3C2
//out: der signature
static int hsm_engine_pkey_sm2_encode_cipher(const EVP_MD *md, const             uint8_t *raw_in, size_t raw_in_length,
										        	uint8_t *der_out, size_t *der_out_length)
{
	struct SM2_Ciphertext_st sm2_cipher;
	int der_length;
	int ret;

	if (md == NULL || raw_in == NULL || raw_in_length == 0U || der_out == NULL || der_out_length == NULL) {
		Log_Error("null parameter %p %p %ld %p %p\n", md, raw_in, raw_in_length, der_out, der_out_length);
		return -1;
	}

	memset(&sm2_cipher, 0, sizeof(sm2_cipher));

	//print_buf_U8(raw_in, raw_in_length, "sm2 enc raw ct");

    if (raw_in[0] != SM2_POINT_UNCOMPRESSED) {
		Log_Error("cipher is not compatible with hsm %d\n", raw_in[0]);
		return -1;
    }

	ret = hsm_engine_pkey_sm2_cipher_bin_to_der(&sm2_cipher, md, raw_in, raw_in_length);
    if (ret != 1) {
		Log_Error("fail to encode sm2 cipher\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
    }

    der_length = i2d_SM2_Ciphertext(&sm2_cipher, &der_out);
    /* Ensure cast to size_t is safe */
    if (der_length < 0) {
		Log_Error("fail to convert sm2 cipher to der\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
    }

	if (*der_out_length < (size_t)der_length) {
		Log_Error("out_length %ld is shorter than %d\n", *der_out_length, der_length);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
    }

	*der_out_length = (size_t)der_length;
	ret = 1;

err1:
	hsm_engine_pkey_sm2_free_res(&sm2_cipher);
    return ret;
}

static int hsm_engine_pkey_sm2_encrypt_prepare(EVP_PKEY_CTX *ctx, hsm_asym_ec **hsm_sm2, unsigned char *out, size_t *outlen,
														size_t inlen, size_t *der_ctlen)
{
	hsm_asym_ec *sm2_ctx;
	const EVP_MD *md = EVP_sm3();
	EVP_PKEY *pkey;
	EC_KEY* ec;
	int ret;

	sm2_ctx = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (sm2_ctx == NULL) {
		Log_Error("null sm2 ctx\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = check_sm2_ciphertext_size(ec, md, inlen, der_ctlen);
	if (ret != 1) {
		Log_Error("check sm2 cipher length fail\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (out != NULL && (*outlen < *der_ctlen)) {
	   Log_Error("out size %ld is shorter than %ld\n", *outlen, *der_ctlen);
	   *outlen = *der_ctlen;
	   ret = 0;
	   //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	   goto err1;
   }

	*hsm_sm2 = sm2_ctx;

err1:
	return ret;
}

static int hsm_engine_pkey_sm2_encrypt_r(hsm_asym_ec *hsm_sm2,
                                                 unsigned char **raw_out,
                                                 size_t *raw_outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	struct hb_akcipher_params akcipher_param;
	size_t raw_ct_len;
	unsigned char *raw_ct = NULL;
	int ret;

	raw_ct_len = *raw_outlen;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	raw_ct = malloc(raw_ct_len);
	if (raw_ct == NULL) {
		Log_Error("malloc len %ld memory fail\n", raw_ct_len);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = hsm_sm2->algo;
	ret = (int)hb_akcipher_encrypt(&hsm_sm2->context, &akcipher_param, in, inlen, raw_ct, &raw_ct_len);
	if (ret) {
		Log_Error("sm2 encrypt fail with error code 0x%x\n", ret);
		ret = -1;
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(raw_ct);
		raw_ct = NULL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	*raw_out = raw_ct;
	*raw_outlen = raw_ct_len;
	ret = 1;

err1:	
	return ret;
}

static int hsm_engine_pkey_sm2_encrypt(EVP_PKEY_CTX *ctx,
                                                 unsigned char *out,
                                                 size_t *outlen,
                                                 const unsigned char *in,
                                                 size_t inlen)
{
	hsm_asym_ec *hsm_sm2;
	const EVP_MD *md = EVP_sm3();
	size_t der_ctlen = 0;
	unsigned char *raw_ct = NULL;
	size_t raw_ct_len;
	int ret;

	if (ctx == NULL || outlen == NULL || in == NULL || inlen == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", ctx, outlen, in, inlen);
		return -1;
	}

	ret = hsm_engine_pkey_sm2_encrypt_prepare(ctx, &hsm_sm2, out, outlen, inlen, &der_ctlen);
	if (ret != 1) {
		Log_Error("sm2 encrypt prepare fail\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (out == NULL) {
		*outlen = der_ctlen;
		ret = 1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err1;
	}

	/* der length > raw length */
	raw_ct_len = der_ctlen;

	ret = hsm_engine_pkey_sm2_encrypt_r(hsm_sm2, &raw_ct, &raw_ct_len, in, inlen);
	if (ret != 1) {
		Log_Error("sm2 encryptfail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_engine_pkey_sm2_encode_cipher(md, raw_ct, raw_ct_len, out, outlen);
	if (ret != 1) {
		Log_Error("sm2 encode cipher fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(raw_ct);
	raw_ct = NULL;

err1:
	return ret;
}

static int hsm_engine_pkey_sm2_cipher_der_to_c1(struct SM2_Ciphertext_st *sm2_cipher, uint8_t *C1)
{
	int ret;
	int C1x_size;
	int C1y_size;
	int pad_len;

	/* padding zero to satisfy hsm 32 length */
	C1x_size = BN_num_bytes(sm2_cipher->C1x);
	pad_len = SM2_KEY_BYTE_LEN - C1x_size;
	if (pad_len < 0) {
		Log_Error("check bignum c1x len error %d %d\n", SM2_KEY_BYTE_LEN, C1x_size);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(sm2_cipher->C1x, C1 + pad_len) <= 0) {
		Log_Error("convert bignum c1x to bin fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C1 = C1 + SM2_KEY_BYTE_LEN;

	/* padding zero to satisfy hsm 32 length */
	C1y_size = BN_num_bytes(sm2_cipher->C1y);
	pad_len = SM2_KEY_BYTE_LEN - C1y_size;
	if (pad_len < 0) {
		Log_Error("check bignum c1y len error %d %d\n", SM2_KEY_BYTE_LEN, C1y_size);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (BN_bn2bin(sm2_cipher->C1y, C1 + pad_len) <= 0) {
		Log_Error("convert bignum c1y to bin fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = 1;

err1:
    return ret;
}

static int hsm_engine_pkey_sm2_decode_check_param(struct SM2_Ciphertext_st *sm2_cipher, uint8_t *raw_out, size_t *raw_out_length)
{
	if (sm2_cipher == NULL || raw_out == NULL || raw_out_length == NULL) {
		Log_Error("null parameter %p %p %p\n", sm2_cipher, raw_out, raw_out_length);
		return -1;
	}

	return 1;
}

//in: der signature
//out: raw signature C1C3C2
static int hsm_engine_pkey_sm2_decode_cipher(struct SM2_Ciphertext_st *sm2_cipher, uint8_t *raw_out, size_t *raw_out_length)
{
	uint8_t *C1;
	uint8_t *C2;
	uint8_t *C3;
	int C1_size;
	int C2_size;
	int C3_size;
	int total_size = 0;
	int ret;

	ret = hsm_engine_pkey_sm2_decode_check_param(sm2_cipher, raw_out, raw_out_length);
	if (ret != 1) {
		Log_Error("sm2 decode check fail\n");
		return -1;
    }

	C1_size = 1 + SM2_KEY_BYTE_LEN * 2;
	C3_size = sm2_cipher->C3->length;
	C2_size = sm2_cipher->C2->length;

	total_size = C1_size + C3_size + C2_size;

	if (*raw_out_length < (size_t)total_size) {
		Log_Error("out length %ld is shorter than %d\n", *raw_out_length, total_size);
		return -1;
    }

	*raw_out_length = (size_t)total_size;

	OPENSSL_cleanse(raw_out, *raw_out_length);

	raw_out[0] = SM2_POINT_UNCOMPRESSED;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C1 = raw_out + 1;

	ret = hsm_engine_pkey_sm2_cipher_der_to_c1(sm2_cipher, C1);
	if (ret != 1) {
		ret = 0;
		Log_Error("convert der to c1 fail\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C3 = C1 + SM2_KEY_BYTE_LEN * 2;
	memcpy(C3, sm2_cipher->C3->data, (uint32_t)sm2_cipher->C3->length);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	C2 = raw_out + C1_size + C3_size;
	memcpy(C2, sm2_cipher->C2->data, (uint32_t)sm2_cipher->C2->length);

	ret = 1;

err1:
	return ret;
}

static int hsm_engine_pkey_sm2_decrypt_prepare(EVP_PKEY_CTX *ctx, hsm_asym_ec **hsm_sm2, struct SM2_Ciphertext_st **sm2_cipher,
														unsigned char *out, size_t *outlen, const unsigned char *in, size_t inlen, size_t *pt_len)
{
	hsm_asym_ec *sm2_ctx;	
	EVP_PKEY *pkey;
	EC_KEY* ec;
	int ret;

	sm2_ctx = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (sm2_ctx == NULL) {
		Log_Error("null sm2 ctx\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = check_sm2_plaintext_size(in, inlen, pt_len, sm2_cipher);
	if (ret != 1) {
		Log_Error("check sm2 cipher length fail\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (out != NULL && (*outlen < *pt_len)) {
	   Log_Error("out size %ld is shorter than %ld\n", *outlen, *pt_len);
	   *outlen = *pt_len;
	   ret = 0;
	   //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	   goto err1;
   }

	*hsm_sm2 = sm2_ctx;

err1:
	return ret;
}

static int hsm_engine_pkey_sm2_decrypt_r(hsm_asym_ec *hsm_sm2,
                                               unsigned char *out,
                                               size_t *outlen,
                                               const unsigned char *in,
                                               size_t inlen)
{
	int ret;
	struct hb_akcipher_params akcipher_param;

	memset(&akcipher_param, 0, sizeof(akcipher_param));
	akcipher_param.algo = hsm_sm2->algo;
	ret = (int)hb_akcipher_decrypt(&hsm_sm2->context, &akcipher_param, in, inlen, out, outlen);
	if (ret) {
		Log_Error("sm2 decrypt fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;

}

static void hsm_engine_pkey_sm2_decrypt_free(struct SM2_Ciphertext_st *sm2_cipher, unsigned char *raw_ct)
{
	if (raw_ct != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(raw_ct);
		raw_ct = NULL;
	}
	if (sm2_cipher != NULL) {
		SM2_Ciphertext_free(sm2_cipher);
		sm2_cipher = NULL;
	}

    return;
}

static int hsm_engine_pkey_sm2_decrypt(EVP_PKEY_CTX *ctx,
                                               unsigned char *out,
                                               size_t *outlen,
                                               const unsigned char *in,
                                               size_t inlen)
{
	hsm_asym_ec *hsm_sm2;
	struct SM2_Ciphertext_st *sm2_cipher = NULL;
	unsigned char *raw_ct = NULL;
	size_t raw_ct_len;
	size_t pt_len;
	int ret;

	if (ctx == NULL || outlen == NULL || in == NULL || inlen == 0U) {
		Log_Error("null parameter %p %p %p %ld\n", ctx, outlen, in, inlen);
		return -1;
	}

	ret = hsm_engine_pkey_sm2_decrypt_prepare(ctx, &hsm_sm2, &sm2_cipher, out, outlen, in, inlen, &pt_len);
	if (ret != 1) {
		Log_Error("sm2 encrypt prepare fail\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	if (out == NULL) {
		*outlen = pt_len;
		ret = 1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err1;
	 }

	/* der in length > raw length */
	raw_ct_len = inlen;
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	raw_ct = malloc(raw_ct_len);
	if (raw_ct == NULL) {
		Log_Error("malloc len %ld memory fail\n", raw_ct_len);
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_engine_pkey_sm2_decode_cipher(sm2_cipher, raw_ct, &raw_ct_len);
	if (ret != 1) {
		Log_Error("sm2 decode cipher fail\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	ret = hsm_engine_pkey_sm2_decrypt_r(hsm_sm2, out, outlen, raw_ct, raw_ct_len);

err1:
	hsm_engine_pkey_sm2_decrypt_free(sm2_cipher, raw_ct);

	return ret;
}

static int hsm_engine_pkey_sm2_derive_init(hsm_asym_ec *hsm_sm2, size_t *keylen)
{
	uint32_t algo;
	hb_kpp_config kpp_config;
    key_serial_t local_keyid;
    key_serial_t local_eph_keyid;
	int ret;

	algo = TA_ALG_SM2_KEP;

	if (*keylen < sizeof(local_keyid)) {
		Log_Error("keylen %ld is shorter than %ld\n", *keylen, sizeof(local_keyid));
		*keylen = sizeof(local_keyid);
		return -1;
	}

	local_keyid = hsm_sm2->keyid;
	local_eph_keyid = hsm_sm2->sm2_ctx.local_eph_keyid;

	memset(&kpp_config, 0, sizeof(kpp_config));
	kpp_config.own_key = (uint8_t *)&local_keyid;
	kpp_config.own_keylen = (uint32_t)sizeof(local_keyid);
	kpp_config.own_eph_key = (uint8_t *)&local_eph_keyid;
	kpp_config.own_eph_keylen = (uint32_t)sizeof(local_eph_keyid);
	kpp_config.algo = algo;

	ret = (int)hb_kpp_init(&hsm_sm2->context, &kpp_config);
	if (ret) {
		Log_Error("init sm2 derive fail with error code 0x%x\n", ret);
		return -1;
	}

	hsm_sm2->flag = HSM_CRYPTO_CTX_FLAG_INIT_DONE;

	return 1;
}

static int hsm_engine_pkey_sm2_derive_setparam(hsm_asym_ec *hsm_sm2)
{
	struct hb_sm2_kep_param params;
	struct hb_asym_sm2_ctx	*sm2_ctx;
    key_serial_t peer_eph_keyid;
	int ret;

	memset(&params, 0, sizeof(struct hb_sm2_kep_param));

	sm2_ctx = &hsm_sm2->sm2_ctx;

	peer_eph_keyid = sm2_ctx->peer_eph_keyid;

	params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
	params.peer_eph_keylen = (uint32_t)sizeof(peer_eph_keyid);
	params.role = sm2_ctx->role;
	params.initiatorid = sm2_ctx->initiator_id;
	params.initiatoridlen = sm2_ctx->initiator_id_len;
	params.responderid = sm2_ctx->responder_id;
	params.responderidlen = sm2_ctx->responder_id_len;
	ret = (int)hb_kpp_sm2_set_param(&hsm_sm2->context, &params);
	if (ret) {
		Log_Error("sm2 derive set params fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_sm2_derive(EVP_PKEY_CTX *ctx, unsigned char *key, size_t *keylen)
{
	hsm_asym_ec *hsm_sm2;
	EVP_PKEY *pkey;
    EC_KEY* ec;
    key_serial_t peer_keyid;
	int ret;

	if (ctx == NULL || key == NULL || keylen == NULL) {
		Log_Error("null parameter %p %p %p\n", ctx, key, keylen);
		return 0;
	}

	hsm_sm2 = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);
	if (hsm_sm2 == NULL) {
		Log_Error("null sm2 ctx\n");
		return 0;
	}

	ret = hsm_engine_pkey_sm2_derive_init(hsm_sm2, keylen);
	if (ret != 1) {
		Log_Error("init sm2 derive fail with error code 0x%x\n", ret);
		return -1;
	}

	ret = hsm_engine_pkey_sm2_derive_setparam(hsm_sm2);
	if (ret != 1) {
		Log_Error("sm2 derive set params fail with error code 0x%x\n", ret);
		return -1;
	}

	peer_keyid = hsm_sm2->peer_keyid;
	ret = (int)hb_kpp_derive_key(&hsm_sm2->context, (uint8_t *)&peer_keyid, (uint32_t)sizeof(peer_keyid), key, (uint32_t *)keylen);
	if (ret) {
		Log_Error("sm2 derive fail with error code 0x%x\n", ret);
		return -1;
	}

	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_md(hsm_asym_ec *hsm_sm2, void *ptr)
{
	int md_nid;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	md_nid = EVP_MD_type((const EVP_MD *)ptr);
	if (md_nid != NID_sm3) {
		Log_Error("invalid digest: %d\n", md_nid);
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hsm_sm2->md = ptr;
	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_peerkey(hsm_asym_ec *hsm_sm2, int num, void *ptr)
{
    EC_KEY* tmp_ec;
	EVP_PKEY *tmp;
	hsm_asym_ec *tmp_hsm_sm2;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	tmp = (EVP_PKEY *)ptr;
	tmp_ec = EVP_PKEY_get0_EC_KEY(tmp);
	if (tmp_ec == NULL) {
		Log_Error("null peer sm2 key\n");
		return 0;
	}
	
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	tmp_hsm_sm2 = (hsm_asym_ec *)EC_KEY_get_ex_data(tmp_ec, ec_ex_index);
	if (tmp_hsm_sm2 == NULL) {
		Log_Error("null peer sm2 ctx\n");
		return 0;
	}
	
	hsm_sm2->peer_keyid = tmp_hsm_sm2->keyid;

	if (num == 1) {
	    OPENSSL_free(tmp_hsm_sm2);
		tmp_hsm_sm2 = NULL;
	}

	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_ephkey(hsm_asym_ec *hsm_sm2, int num, void *ptr, int ephtype)
{
	int ephkey_len;

	if (ephtype == 0) {
		ephkey_len = (int)sizeof(hsm_sm2->sm2_ctx.local_eph_keyid);
	} else {
		ephkey_len = (int)sizeof(hsm_sm2->sm2_ctx.peer_eph_keyid);
	}

	if (num <= 0 || num != ephkey_len) {
		Log_Error("check key len %d fail\n", num);
		return -2;
	}

	if (ephtype == 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		hsm_sm2->sm2_ctx.local_eph_keyid = *(key_serial_t *)ptr;
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		hsm_sm2->sm2_ctx.peer_eph_keyid = *(key_serial_t *)ptr;
	}

	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_setrole(hsm_asym_ec *hsm_sm2, int num)
{
	if (num != SM2_INITIATOR && num != SM2_RESPONDER) {
		return -2;
	}

	hsm_sm2->sm2_ctx.role = (int)num;

	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_set_initiatorid(hsm_asym_ec *hsm_sm2, int num, void *ptr)
{
	uint8_t *tmp_id;

	if (num > 0) {
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		tmp_id = OPENSSL_malloc((size_t)num);
		if (tmp_id == NULL) {
			Log_Error("malloc len %d buffer fail\n", num);
			return 0;
		}
	
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		memcpy(tmp_id, (uint8_t *)ptr, (size_t)num);
		OPENSSL_free(hsm_sm2->sm2_ctx.initiator_id);
		hsm_sm2->sm2_ctx.initiator_id = tmp_id;
	} else {
		/* set null-ID */
		OPENSSL_free(hsm_sm2->sm2_ctx.initiator_id);
		hsm_sm2->sm2_ctx.initiator_id = NULL;
	}

	hsm_sm2->sm2_ctx.initiator_id_len = (uint32_t)num;
	
	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_set_responderid(hsm_asym_ec *hsm_sm2, int num, void *ptr)
{
	uint8_t *tmp_id;

	if (num > 0) {
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		tmp_id = OPENSSL_malloc((size_t)num);
		if (tmp_id == NULL) {
			Log_Error("malloc len %d buffer fail\n", num);
			return 0;
		}
	
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		memcpy(tmp_id, (uint8_t *)ptr, (size_t)num);
		OPENSSL_free(hsm_sm2->sm2_ctx.responder_id);
		hsm_sm2->sm2_ctx.responder_id = tmp_id;
	} else {
		/* set null-ID */
		OPENSSL_free(hsm_sm2->sm2_ctx.responder_id);
		hsm_sm2->sm2_ctx.responder_id = NULL;
	}

	hsm_sm2->sm2_ctx.responder_id_len = (uint32_t)num;
	
	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_set_id(hsm_asym_ec *hsm_sm2, int num, void *ptr)
{
	uint8_t *tmp_id;

	if (num > 0) {
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		tmp_id = OPENSSL_malloc((size_t)num);
		if (tmp_id == NULL) {
			Log_Error("malloc len %d buffer fail\n", num);
			return 0;
		}
	
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		memcpy(tmp_id, (uint8_t *)ptr, (size_t)num);
		OPENSSL_free(hsm_sm2->sm2_ctx.id);
		hsm_sm2->sm2_ctx.id = tmp_id;
		hsm_sm2->sm2_ctx.id_set = 1;
	} else {
		/* set null-ID */
		OPENSSL_free(hsm_sm2->sm2_ctx.id);
		hsm_sm2->sm2_ctx.id = NULL;
	}

	hsm_sm2->sm2_ctx.id_len = (uint32_t)num;
	
	return 1;
}

static int hsm_engine_pkey_sm2_ctrl(EVP_PKEY_CTX *ctx, int type, int num, void *ptr)
{
	hsm_asym_ec *hsm_sm2;	
    EC_KEY* ec;
	int ret;
	EVP_PKEY *tmp;

	hsm_sm2 = hsm_engine_pkey_ec_get_data(ctx, &tmp, &ec);
	if (hsm_sm2 == NULL) {
		Log_Error("null sm2 ctx\n");
		return 0;
	}

    switch (type) {
    case EVP_PKEY_CTRL_MD:
		return hsm_engine_pkey_sm2_ctrl_md(hsm_sm2, ptr);

	case EVP_PKEY_CTRL_PEER_KEY:
		return hsm_engine_pkey_sm2_ctrl_peerkey(hsm_sm2, num, ptr);

	case EVP_PKEY_CTRL_SET_OWN_EPH_KEY:
		return hsm_engine_pkey_sm2_ctrl_ephkey(hsm_sm2, num, ptr, 0);

	case EVP_PKEY_CTRL_SET_PEER_EPH_KEY:
		return hsm_engine_pkey_sm2_ctrl_ephkey(hsm_sm2, num, ptr, 1);

	case EVP_PKEY_CTRL_SET_ROLE:
		return hsm_engine_pkey_sm2_ctrl_setrole(hsm_sm2, num);

    case EVP_PKEY_CTRL_SET_INITIATOR_ID:
		return hsm_engine_pkey_sm2_ctrl_set_initiatorid(hsm_sm2, num, ptr);

    case EVP_PKEY_CTRL_SET_RESPONDER_ID:
		return hsm_engine_pkey_sm2_ctrl_set_responderid(hsm_sm2, num, ptr);

    case EVP_PKEY_CTRL_SET1_ID:
		return hsm_engine_pkey_sm2_ctrl_set_id(hsm_sm2, num, ptr);

    case EVP_PKEY_CTRL_GET1_ID:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        memcpy((uint8_t *)ptr, hsm_sm2->sm2_ctx.id, hsm_sm2->sm2_ctx.id_len);
        ret = (int)hsm_sm2->sm2_ctx.id_len;
		break;

    case EVP_PKEY_CTRL_GET1_ID_LEN:
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        *(uint32_t *)ptr = hsm_sm2->sm2_ctx.id_len;
		ret = 1;
		break;

    case EVP_PKEY_CTRL_DIGESTINIT:
		ret = 1;
		break;

    default:
		Log_Error("unsupport ctl cmd %d\n", type);
		ret = -2;
		break;
    }

	return ret;
}

/* set digest_custom function to set id in EVP_PKEY_CTX_ctrl before pkey init */
static int hsm_engine_pkey_sm2_digest_custom(EVP_PKEY_CTX *ctx, EVP_MD_CTX *mctx)
{
	(void)ctx;
	(void)mctx;

	return 1;
}

static int hsm_engine_pkey_sm2_ctrl_str(EVP_PKEY_CTX *ctx, const char *type, const char *value)
{
	unsigned char *id;
	int32_t id_len;
	int ret = -1;

    if (value == NULL) {
		Log_Error("null sm2 ctl str value %p\n", value);
        return 0;
    }

    if (strcmp(type, "sm2_id") == 0) {
        id = OPENSSL_hexstr2buf(value, (long *)&id_len);
        if (id == NULL)
            return 0;
        ret = EVP_PKEY_CTX_set1_id(ctx, id, id_len);
        if (ret <= 0)
            OPENSSL_free(id);
        return ret;
    }

	Log_Error("unsupport ctl str %s\n", type);
    return -2;
}

static void hsm_engine_pkey_sm2_cleanup(EVP_PKEY_CTX *ctx)
{
	hsm_asym_ec *hsm_sm2;
	EVP_PKEY *pkey;
    EC_KEY* ec;
	int operation;

	hsm_sm2 = hsm_engine_pkey_ec_get_data(ctx, &pkey, &ec);

	if (hsm_sm2 == NULL) {
		Log_Error("null sm2 ctx\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	operation = EVP_PKEY_CTX_get_operation(ctx);

	if (hsm_sm2->flag & HSM_CRYPTO_CTX_FLAG_INIT_DONE) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (operation == EVP_PKEY_OP_DERIVE) {
			hb_kpp_destroy(&hsm_sm2->context);
		} else {
			hb_akcipher_destroy(&hsm_sm2->context);
		}
		hsm_sm2->flag = 0;
	}

	hsm_sm2->keyid = -1;
	if (hsm_sm2->sm2_ctx.id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.id);
	}

	if (hsm_sm2->sm2_ctx.initiator_id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.initiator_id);
	}

	if (hsm_sm2->sm2_ctx.responder_id != NULL) {
    	OPENSSL_free(hsm_sm2->sm2_ctx.responder_id);
	}

    OPENSSL_free(hsm_sm2);
	hsm_sm2 = NULL;
	//EC_KEY_set_ex_data(ec, ec_ex_index, NULL);

error:
	return;
}

int hsm_pkey_create_sm2(void)
{
	EVP_PKEY_METHOD *pkey_method;
	int nid = EVP_PKEY_SM2;

    pkey_method = EVP_PKEY_meth_new(nid, 0);
    if (pkey_method == NULL) {
		Log_Error("new %s pkey meth fail\n", OBJ_nid2sn(nid));
		return 0;
	}

	EVP_PKEY_meth_set_init(pkey_method, hsm_engine_pkey_ec_init);
	EVP_PKEY_meth_set_copy(pkey_method, hsm_engine_pkey_ec_copy);
	EVP_PKEY_meth_set_cleanup(pkey_method, hsm_engine_pkey_sm2_cleanup);
	EVP_PKEY_meth_set_keygen(pkey_method, NULL, NULL);
	EVP_PKEY_meth_set_sign(pkey_method, hsm_engine_pkey_ec_sign_init, hsm_engine_pkey_ec_sign);
	EVP_PKEY_meth_set_verify(pkey_method, hsm_engine_pkey_ec_verify_init, hsm_engine_pkey_ec_verify);
	EVP_PKEY_meth_set_derive(pkey_method, NULL, hsm_engine_pkey_sm2_derive);
	EVP_PKEY_meth_set_encrypt(pkey_method, hsm_engine_pkey_sm2_enc_init, hsm_engine_pkey_sm2_encrypt);
	EVP_PKEY_meth_set_decrypt(pkey_method, hsm_engine_pkey_sm2_dec_init, hsm_engine_pkey_sm2_decrypt);
	EVP_PKEY_meth_set_ctrl(pkey_method, hsm_engine_pkey_sm2_ctrl, hsm_engine_pkey_sm2_ctrl_str);
	EVP_PKEY_meth_set_digest_custom(pkey_method, hsm_engine_pkey_sm2_digest_custom);

	pkey_meth.sm2 = pkey_method;

    return 1;
}

