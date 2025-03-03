#include "openssl_engine_test_lib.h"

/**
 * 使用《GMT 0003.5-2012 SM2椭圆曲线公钥密码算法第5部分：参数定义》附录A的签名示例数据来验证
 * 待签名消息：message digest，对应ASCII码的16进制表示：6D65737361676520646967657374
 * 私钥： 3945208F 7B2144B1 3F36E38A C6D39F95 88939369 2860B51A 42FB81EF 4DF7C5B8
 * 公钥x：09F9DF31 1E5421A1 50DD7D16 1E4BC5C6 72179FAD 1833FC07 6BB08FF3 56F35020
 * 公钥y：CCEA490C E26775A5 2DC6EA71 8CC1AA60 0AED05FB F35E084A 6632F607 2DA9AD13
 * 用户ID：16进制表示 31323334 35363738 31323334 35363738
 * 
 * 杂凑值H：F0B43E94 BA45ACCA ACE692ED 534382EB 17E6AB5A 19CE7B31 F4486FDF C0D28640
 * 签名(r, s)
 * 值r：F5A03B06 48D2C463 0EEAC513 E1BB81A1 5944DA38 27D5B741 43AC7EAC EEE720B3
 * 值s：B1B6AA29 DF212FD8 763182BC 0D421CA1 BB9038FD 1F7F42D4 840B69C4 85BBC1AA
 */
static const unsigned char s_message[] = {
    0x6D, 0x65, 0x73, 0x73, 0x61, 0x67, 0x65, 0x20, 0x64, 0x69, 0x67, 0x65, 0x73, 0x74
};

//static const unsigned char s_prikey_buff[] = {
//    0x39, 0x45, 0x20, 0x8F, 0x7B, 0x21, 0x44, 0xB1, 0x3F, 0x36, 0xE3, 0x8A, 0xC6, 0xD3, 0x9F, 0x95, 
//    0x88, 0x93, 0x93, 0x69, 0x28, 0x60, 0xB5, 0x1A, 0x42, 0xFB, 0x81, 0xEF, 0x4D, 0xF7, 0xC5, 0xB8
//};

static const unsigned char s_pubkey_buff[] = {
    /* 04：非压缩格式 */
    0x04, 
    /* 公钥x */
    0x09, 0xF9, 0xDF, 0x31, 0x1E, 0x54, 0x21, 0xA1, 0x50, 0xDD, 0x7D, 0x16, 0x1E, 0x4B, 0xC5, 0xC6, 
    0x72, 0x17, 0x9F, 0xAD, 0x18, 0x33, 0xFC, 0x07, 0x6B, 0xB0, 0x8F, 0xF3, 0x56, 0xF3, 0x50, 0x20,
    /* 公钥y */
    0xCC, 0xEA, 0x49, 0x0C, 0xE2, 0x67, 0x75, 0xA5, 0x2D, 0xC6, 0xEA, 0x71, 0x8C, 0xC1, 0xAA, 0x60, 
    0x0A, 0xED, 0x05, 0xFB, 0xF3, 0x5E, 0x08, 0x4A, 0x66, 0x32, 0xF6, 0x07, 0x2D, 0xA9, 0xAD, 0x13
};

static const unsigned char s_user_id[] = {
    0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38
};

static const unsigned char s_digest_H[] = {
    0XF0, 0XB4, 0X3E, 0X94, 0XBA, 0X45, 0XAC, 0XCA, 0XAC, 0XE6, 0X92, 0XED, 0X53, 0X43, 0X82, 0XEB, 
    0X17, 0XE6, 0XAB, 0X5A, 0X19, 0XCE, 0X7B, 0X31, 0XF4, 0X48, 0X6F, 0XDF, 0XC0, 0XD2, 0X86, 0X40
};

static const unsigned char s_signature[] = {
    /* Tag Len */
    0x30, 0x46, 
    /* Tag Len */
    0x02, 0x21, 
    /* 签名值r，由于ASN.1编码Integer时最高bit为1表示负数，而r实际是正整数，所以添加0x00表示正数 */
    0x00,
    0xF5, 0xA0, 0x3B, 0x06, 0x48, 0xD2, 0xC4, 0x63, 0x0E, 0xEA, 0xC5, 0x13, 0xE1, 0xBB, 0x81, 0xA1,
    0x59, 0x44, 0xDA, 0x38, 0x27, 0xD5, 0xB7, 0x41, 0x43, 0xAC, 0x7E, 0xAC, 0xEE, 0xE7, 0x20, 0xB3,
    /* Tag Len */
    0x02, 0x21,
    /* 签名值s，添加0x00原因同r */
    0x00,
    0xB1, 0xB6, 0xAA, 0x29, 0xDF, 0x21, 0x2F, 0xD8, 0x76, 0x31, 0x82, 0xBC, 0x0D, 0x42, 0x1C, 0xA1, 
    0xBB, 0x90, 0x38, 0xFD, 0x1F, 0x7F, 0x42, 0xD4, 0x84, 0x0B, 0x69, 0xC4, 0x85, 0xBB, 0xC1, 0xAA
};

EVP_PKEY * generate_sm2_key_by_openssl(void)
{
    EVP_PKEY_CTX *pctx = NULL;
	EVP_PKEY *sm2_pkey = NULL;

    /* SM2 keys are generated as normal EC keys with a special curve */
    if (((pctx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, NULL)) == NULL) || 
		(EVP_PKEY_keygen_init(pctx) <= 0) || 
		(EVP_PKEY_CTX_set_ec_paramgen_curve_nid(pctx, NID_sm2) <= 0) || 
		EVP_PKEY_keygen(pctx, &sm2_pkey) <= 0) {

		EVP_PKEY_CTX_free(pctx);
		return NULL;
    }

    EVP_PKEY_CTX_free(pctx);
	return sm2_pkey;
}

#if 0
static int test_EVP_SM2_verify(void)
{
    /* From https://tools.ietf.org/html/draft-shen-sm2-ecdsa-02#appendix-A */
    const char *pubkey =
       "-----BEGIN PUBLIC KEY-----\n"
       "MIIBMzCB7AYHKoZIzj0CATCB4AIBATAsBgcqhkjOPQEBAiEAhULWnkwETxjouSQ1\n"
       "v2/33kVyg5FcRVF9ci7biwjx38MwRAQgeHlotPoyw/0kF4Quc7v+/y88hItoMdfg\n"
       "7GUiizk35JgEIGPkxtOyOwyEnPhCQUhL/kj2HVmlsWugbm4S0donxSSaBEEEQh3r\n"
       "1hti6rZ0ZDTrw8wxXjIiCzut1QvcTE5sFH/t1D0GgFEry7QsB9RzSdIVO3DE5df9\n"
       "/L+jbqGoWEG55G4JogIhAIVC1p5MBE8Y6LkkNb9v990pdyBjBIVijVrnTufDLnm3\n"
       "AgEBA0IABArkx3mKoPEZRxvuEYJb5GICu3nipYRElel8BP9N8lSKfAJA+I8c1OFj\n"
       "Uqc8F7fxbwc1PlOhdtaEqf4Ma7eY6Fc=\n"
       "-----END PUBLIC KEY-----\n";

    const char *msg = "message digest";
    const char *id = "ALICE123@YAHOO.COM";
	int ret;

    const uint8_t signature[] = {
       0x30, 0x44, 0x02, 0x20,

       0x40, 0xF1, 0xEC, 0x59, 0xF7, 0x93, 0xD9, 0xF4, 0x9E, 0x09, 0xDC,
       0xEF, 0x49, 0x13, 0x0D, 0x41, 0x94, 0xF7, 0x9F, 0xB1, 0xEE, 0xD2,
       0xCA, 0xA5, 0x5B, 0xAC, 0xDB, 0x49, 0xC4, 0xE7, 0x55, 0xD1,

       0x02, 0x20,

       0x6F, 0xC6, 0xDA, 0xC3, 0x2C, 0x5D, 0x5C, 0xF1, 0x0C, 0x77, 0xDF,
       0xB2, 0x0F, 0x7C, 0x2E, 0xB6, 0x67, 0xA4, 0x57, 0x87, 0x2F, 0xB0,
       0x9E, 0xC5, 0x63, 0x27, 0xA6, 0x7E, 0xC7, 0xDE, 0xEB, 0xE7
    };

    int rc = 0;
    BIO *bio = NULL;
    EVP_PKEY *pkey = NULL;
    EVP_MD_CTX *mctx = NULL;
    EVP_PKEY_CTX *pctx = NULL;

    bio = BIO_new_mem_buf(pubkey, strlen(pubkey));
    if (bio == NULL) {
		Log_Error("%s %d: BIO_new_mem_buf fail\n", __func__, __LINE__);
        return -1;
    }

    pkey = PEM_read_bio_PUBKEY(bio, NULL, NULL, NULL);
    if (pkey == NULL) {
		Log_Error("%s %d: PEM_read_bio_PUBKEY fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
    }

    ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
	if (ret != 1) {
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
	}

    mctx = EVP_MD_CTX_new();
    if (mctx == NULL) {
		Log_Error("%s %d: EVP_MD_CTX_new fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
    }

    pctx = EVP_PKEY_CTX_new(pkey, NULL);
	if (pctx == NULL) {
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
	}

    ret = EVP_PKEY_CTX_set1_id(pctx, (const uint8_t *)id, strlen(id));
	if (ret < 0) {
		Log_Error("%s %d: EVP_PKEY_CTX_set1_id fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
	}

    EVP_MD_CTX_set_pkey_ctx(mctx, pctx);

    ret = EVP_DigestVerifyInit(mctx, NULL, EVP_sm3(), NULL, pkey);
	if (ret != 1) {
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
	}
    ret = EVP_DigestVerifyUpdate(mctx, msg, strlen(msg));
	if (ret != 1) {
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
	}

    ret = EVP_DigestVerifyFinal(mctx, signature, sizeof(signature));
	if (ret != 1) {
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
        rc = -1;
		goto err;
	}
    rc = 1;

 err:
 	if (bio)
    	BIO_free(bio);
 	if (pkey)
    	EVP_PKEY_free(pkey);
 	if (pctx)
    	EVP_PKEY_CTX_free(pctx);
 	if (mctx)
    	EVP_MD_CTX_free(mctx);
    return rc;
}
#endif

int test_sm2_digest_sign(EVP_PKEY *pkey, ENGINE *e, const unsigned char *message, size_t message_len, 
							    unsigned char *signature, size_t *signature_len,
							    const unsigned char *user_id, size_t user_id_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    EVP_MD_CTX *md_ctx = NULL;

    if (pkey == NULL || message == NULL || message_len < 1 || signature_len == NULL) {
		Log_Error("%s %d: input parameters error\n", __func__, __LINE__);
        return -1;
    }

    ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
		return -1;
	}

    md_ctx = EVP_MD_CTX_new();
    if (md_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_MD_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);		
		EVP_MD_CTX_free(md_ctx);
		return -1;
    }

    EVP_MD_CTX_set_pkey_ctx(md_ctx, pkey_ctx);

    /* 设置用户ID */
    if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set id fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

//	if (user_id_len > 64) {
//		PRINT_BUFFER("test_sm2_digest_sign id", user_id, 64);
//	} else {
//		PRINT_BUFFER("test_sm2_digest_sign id", user_id, user_id_len);
//	}

    if (EVP_DigestSignInit(md_ctx, NULL, EVP_sm3(), e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest sign init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_DigestSignUpdate(md_ctx, message, message_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest sign update 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    /* EVP_DigestSignFinal内部会判断signature_len是否足够存放ASN.1编码后的签名值 */
    if (EVP_DigestSignFinal(md_ctx, signature, signature_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest sign final 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx);
    EVP_MD_CTX_free(md_ctx);
	pkey_ctx = NULL;
	md_ctx = NULL;
    return ret;
}



int test_sm2_digest_verify(EVP_PKEY *pkey, ENGINE *e, const unsigned char *message, size_t message_len, 
							    unsigned char *signature, size_t signature_len,
							    const unsigned char *user_id, size_t user_id_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    EVP_MD_CTX *md_ctx = NULL;

    if (pkey == NULL || message == NULL || message_len == 0 || signature == NULL || signature_len == 0) {
		Log_Error("%s %d: input parameters error\n", __func__, __LINE__);
        return -1;
    }

    ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
		return -1;
	}

    md_ctx = EVP_MD_CTX_new();
    if (md_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_MD_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);		
		EVP_MD_CTX_free(md_ctx);
		return -1;
    }

    EVP_MD_CTX_set_pkey_ctx(md_ctx, pkey_ctx);

    /* 设置用户ID */
    if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set id fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

//	if (user_id_len > 64) {
//		PRINT_BUFFER("test_sm2_digest_verify id", user_id, 64);
//	} else {
//		PRINT_BUFFER("test_sm2_digest_verify id", user_id, user_id_len);
//	}

    if (EVP_DigestVerifyInit(md_ctx, NULL, EVP_sm3(), e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest sign init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_DigestVerifyUpdate(md_ctx, message, message_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest verify init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_DigestVerifyFinal(md_ctx, signature, signature_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 digest verify init 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }
    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx);
    EVP_MD_CTX_free(md_ctx);
	pkey_ctx = NULL;
	md_ctx = NULL;
    return ret;
}

int test_sm2_sign(EVP_PKEY *pkey, ENGINE *e, const unsigned char *digest, size_t digest_len, 
					    unsigned char *signature, size_t *signature_len,
					    const unsigned char *user_id, size_t user_id_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || digest == NULL || digest_len != 32 || signature_len == NULL) {
        Log_Error("input parameters %p %p %ld %p error\n", pkey, digest, digest_len, signature_len);
        return ret;
    }
  
    ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
		return -1;
	}

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

    if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey sign fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

//	if (user_id_len > 64) {
//		PRINT_BUFFER("test_sm2_sign id", user_id, 64);
//	} else {
//		PRINT_BUFFER("test_sm2_sign id", user_id, user_id_len);
//	}

    /* 设置用户ID */
    if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set id fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey verify fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    ret = 0;
    
err:
    EVP_PKEY_CTX_free(pkey_ctx); 
	pkey_ctx = NULL;
    return ret;
}


int test_sm2_verify(EVP_PKEY *pkey, ENGINE *e, const unsigned char *digest, size_t digest_len, 
					    const unsigned char *signature, size_t signature_len,
					    const unsigned char *user_id, size_t user_id_len)
{
    int ret = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || digest == NULL || digest_len != 32 || signature == NULL || signature_len == 0) {
        Log_Error("input parameters %p %p %p %ld error\n", pkey, digest, signature, signature_len);
        return ret;
    }

    ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail\n", __func__, __LINE__);
		return -1;
	}

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

    if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey verify init fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

//	if (user_id_len > 64) {
//		PRINT_BUFFER("test_sm2_verify id", user_id, 64);
//	} else {
//		PRINT_BUFFER("test_sm2_verify id", user_id, user_id_len);
//	}

    /* 设置用户ID */
    if (EVP_PKEY_CTX_set1_id(pkey_ctx, user_id, user_id_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: sm2 set id fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

    if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey verify fail\n", __func__, __LINE__);
        ret = -1;
		goto err;
    }

    ret = 0;

err:
    EVP_PKEY_CTX_free(pkey_ctx); 
	pkey_ctx = NULL;
	return ret;
}

int test_sm2_digest_verify_std(ENGINE *e)
{
	int ret = -1;
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	//导入公钥，待修改成PEM
	pub_keyid = crypto_import_key(TEE_TYPE_SM2_DSA_PUBLIC_KEY, (uint8_t *)s_pubkey_buff, 256, sizeof(s_pubkey_buff));
	if (pub_keyid < 0) {
		Log_Error("%s %d: import sm2 priv key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	sprintf(key_char, "%ld", pub_keyid);
	Log_Debug("key id %ld, key char %s\n", pub_keyid, key_char);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

    ret = test_sm2_digest_verify(pkey, e, s_message, sizeof(s_message), (unsigned char *)s_signature, sizeof(s_signature),
        						 s_user_id, sizeof(s_user_id));
    if (!ret) {
        Log_Debug("sm2_digest_verify() success.\n");
    } else {
        Log_Error("sm2_digest_verify() failed.\n");
    }

err:
	/* 注销密钥 */
	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);

	EVP_PKEY_free(pkey);
	return ret;
}

int test_sm2_digest_sign_verify_gen_test(ENGINE *e, key_serial_t keyid, const unsigned char *msg, int msg_len, const unsigned char *usr, int usr_len)
{
    unsigned char *signature = NULL;
    size_t signature_len = 0;
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);
	
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Digest sign with hsm engine\n");

	ret = test_sm2_digest_sign(pkey, e, msg, msg_len, NULL, &signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 get max sign len fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

    signature = malloc(signature_len);
	if (signature == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, signature_len);
		ret = -4;
		goto err;
	}

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_sm2_digest_sign(pkey, e, msg, msg_len, signature, &signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 digest sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Digest verify with hsm engine\n");

	ret = test_sm2_digest_verify(pkey, e, msg, msg_len, signature, signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 digest verify fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
    }

    ret = 0;

err:
	
    if (signature != NULL) {
        free(signature);
		signature = NULL;
    }
	
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}
    if (!ret) {
        Log_Debug("test_sm2_digest_sign_verify() success.\n");
    } else {
        Log_Error("test_sm2_digest_sign_verify() failed.\n");
    }

	return ret;
}

int test_sm2_digest_sign_verify_gen(ENGINE *e, const unsigned char *msg, int msg_len, const unsigned char *usr, int usr_len)
{
    int ret = 0;
	key_serial_t 	keyid = -1;

	printf("********************************************************************************\n");
	printf("sm2 digest sign hsm test: msg len %d use id len %d\n", msg_len, usr_len);
	printf("********************************************************************************\n");

	keyid = crypto_generate_key(TEE_TYPE_SM2_DSA_KEYPAIR, 256);
	if (keyid < 0) {
		Log_Error("%s %d: sm2 generate key fail\n", __func__, __LINE__);
		return -1;
    }

    ret = test_sm2_digest_sign_verify_gen_test(e, keyid, msg, msg_len, usr, usr_len);
	
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	return ret;
}

int test_sm2_digest_sign_verify_gen_bykeyid(ENGINE *e, key_serial_t keyid, const unsigned char *msg, int msg_len, const unsigned char *usr, int usr_len)
{
	printf("********************************************************************************\n");
	printf("sm2 digest sign hsm test by keyid: keyid %ld msg len %d use id len %d\n", keyid, msg_len, usr_len);
	printf("********************************************************************************\n");

	return test_sm2_digest_sign_verify_gen_test(e, keyid, msg, msg_len, usr, usr_len);
}

int test_sm2_verify_std(ENGINE *e)
{
	int ret = -1;
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	//导入私钥，待修改成PEM
	pub_keyid = crypto_import_key(TEE_TYPE_SM2_DSA_PUBLIC_KEY, (uint8_t *)s_pubkey_buff, 256, sizeof(s_pubkey_buff));
	if (pub_keyid < 0) {
		Log_Error("%s %d: import sm2 priv key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	sprintf(key_char, "%ld", pub_keyid);
	Log_Debug("key id %ld, key char %s\n", pub_keyid, key_char);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

    ret = test_sm2_verify(pkey, e, s_digest_H, sizeof(s_digest_H), s_signature, sizeof(s_signature),
    						s_user_id, sizeof(s_user_id));

    if (!ret) {
        Log_Debug("sm2_verify() success.\n");
    } else {
        Log_Error("sm2_verify() failed.\n");
    }

err:
	/* 注销密钥 */
	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);

	EVP_PKEY_free(pkey);
	return ret;
}

int test_sm2_sign_verify_gen_test(ENGINE *e, key_serial_t keyid, const unsigned char *digest, int digest_len, const unsigned char *usr, int usr_len)
{
    unsigned char *signature = NULL;
    size_t signature_len = 0;
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	ret = test_sm2_sign(pkey, e, digest, digest_len, NULL, &signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 get max sign len fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }
	
	EVP_PKEY_free(pkey);
	pkey = NULL;
	Log_Debug("%s %d: test_sm2_sign get data %ld\n", __func__, __LINE__, signature_len);

    signature = malloc(signature_len);
	if (signature == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, signature_len);
		ret = -4;
		goto err;
	}

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Sign with hsm engine\n");

	ret = test_sm2_sign(pkey, e, digest, digest_len, signature, &signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 sign fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }
	EVP_PKEY_free(pkey);
	pkey = NULL;

	Log_Debug("%s %d: test_sm2_sign sign data %ld\n", __func__, __LINE__, signature_len);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -2;
		goto err;
	}

	printf("Verify with hsm engine\n");

	ret = test_sm2_verify(pkey, e, digest, digest_len, signature, signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 verify fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
    }

    ret = 0;

err:
	
    if (signature != NULL) {
        free(signature);
		signature = NULL;
    }
	
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}
    if (!ret) {
        Log_Debug("test_sm2_sign_verify() success.\n");
    } else {
        Log_Error("test_sm2_sign_verify() failed.\n");
    }

	return ret;
}

int test_sm2_sign_verify_gen(ENGINE *e, const unsigned char *digest, int digest_len, const unsigned char *usr, int usr_len)
{
    int ret = 0;
	key_serial_t 	keyid = -1;

	printf("********************************************************************************\n");
	printf("sm2 pkey sign hsm test: msg len %d use id len %d\n", digest_len, usr_len);
	printf("********************************************************************************\n");

	keyid = crypto_generate_key(TEE_TYPE_SM2_DSA_KEYPAIR, 256);
	if (keyid < 0) {
		Log_Error("%s %d: sm2 generate key fail\n", __func__, __LINE__);
		return -1;
    }

    ret = test_sm2_sign_verify_gen_test(e, keyid, digest, digest_len, usr, usr_len);
    
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	return ret;
}

int test_sm2_sign_verify_gen_bykeyid(ENGINE *e, key_serial_t keyid, const unsigned char *digest, int digest_len, const unsigned char *usr, int usr_len)
{
	printf("********************************************************************************\n");
	printf("sm2 pkey sign hsm test by keyid: keyid %ld msg len %d use id len %d\n", keyid, digest_len, usr_len);
	printf("********************************************************************************\n");

	return test_sm2_sign_verify_gen_test(e, keyid, digest, digest_len, usr, usr_len);
}

int test_sm2_sign_verify_openssl(ENGINE *e, const unsigned char *msg, int msg_len, const unsigned char *usr, int usr_len)
{
    unsigned char signature[72];
    size_t signature_len = 0;
    int ret = 0;
	key_serial_t 	priv_keyid = -1;	
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*openssl_pkey = NULL;	
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;

	printf("********************************************************************************\n");
	printf("sm2 sign compare with openssl test: msg len %d use id len %d\n", msg_len, usr_len);
	printf("********************************************************************************\n");

	ret = openssl_generate_ec_pkey_key(EVP_PKEY_SM2, &openssl_pkey);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	printf("Digest Sign with OpenSSL\n");

	signature_len = sizeof(signature);

	ret = test_sm2_digest_sign(openssl_pkey, NULL, msg, msg_len, signature, &signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 sign with openssl fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }

	Log_Debug("%s %d: sign data length %ld\n", __func__, __LINE__, signature_len);


	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from sm2 pkey key fail\n", __func__, __LINE__);
		ret = -2;
		goto err;
    }
	//printf("public pem key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	pub_keyid = crypto_import_key(TEE_TYPE_SM2_DSA_PUBLIC_KEY, (uint8_t *)key_buffer, 256, key_buffer_len);
	if (pub_keyid < 0 || pub_keyid > 0xffff) {
		Log_Error("%s %d: import sm2 pem key fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	sprintf(key_char, "%ld", pub_keyid);
	Log_Debug("key id %ld, key char %s\n", pub_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -4;
		goto err;
	}

	printf("Verify with hsm engine\n");

	ret = test_sm2_verify(engine_pkey, e, msg, msg_len, signature, signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 verify with hsm engine fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }
    if (!ret) {
        Log_Debug("%s %d: test_sm2_sign_verify_openssl() success.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_sm2_sign_verify_openssl() failed.\n", __func__, __LINE__);
		goto err;
    }

	free(key_buffer);
	key_buffer = NULL;

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

	key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from sm2 pkey key fail\n", __func__, __LINE__);
		ret = -6;
		goto err;
	}

	//printf("private pem key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	priv_keyid = crypto_import_key(TEE_TYPE_SM2_DSA_KEYPAIR, (uint8_t *)key_buffer, 256, key_buffer_len);
	if (priv_keyid < 0 || priv_keyid > 0xffff) {
		Log_Error("%s %d: import sm2 pem key fail\n", __func__, __LINE__);
		ret = -7;
		goto err;
	}

	sprintf(key_char, "%ld", priv_keyid);
	Log_Debug("key id %ld, key char %s\n", priv_keyid, key_char);

	if (ENGINE_init(e)) {
		engine_pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (engine_pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -8;
		goto err;
	}

	printf("Sign with hsm engine\n");
	memset(signature, 0, sizeof(signature));
	signature_len = sizeof(signature);
	ret = test_sm2_sign(engine_pkey, e, msg, msg_len, signature, &signature_len, usr, usr_len);
	if (ret) {
		Log_Error("%s %d: sm2 sign with hsm engine fail\n", __func__, __LINE__);
		ret = -9;
		goto err;
	}

	printf("Digest Verify with OpenSSL\n");

	ret = test_sm2_digest_verify(openssl_pkey, NULL, msg, msg_len, signature, signature_len, usr, usr_len);
    if (ret) {
		Log_Error("%s %d: sm2 verify with openssl fail\n", __func__, __LINE__);
		ret = -10;
		goto err;
    }
    if (!ret) {
        Log_Debug("%s %d: test_sm2_sign_verify_openssl() success.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_sm2_sign_verify_openssl() failed.\n", __func__, __LINE__);
		goto err;
    }

    ret = 0;

err:
	
	/* 注销密钥 */
	if (priv_keyid >= 0 && priv_keyid < 0xffff) {
		crypto_invalidate_key(priv_keyid);
	}

	if (pub_keyid >= 0 && priv_keyid < 0xffff) {
		crypto_invalidate_key(pub_keyid);
	}

	if (openssl_pkey != NULL) {
		EVP_PKEY_free(openssl_pkey);
		openssl_pkey = NULL;
	}
	
	if (engine_pkey != NULL) {
		EVP_PKEY_free(engine_pkey);
		engine_pkey = NULL;
	}
	
	if (key_buffer != NULL) {
		free(key_buffer);
		key_buffer = NULL;
	}

	return ret;
}

