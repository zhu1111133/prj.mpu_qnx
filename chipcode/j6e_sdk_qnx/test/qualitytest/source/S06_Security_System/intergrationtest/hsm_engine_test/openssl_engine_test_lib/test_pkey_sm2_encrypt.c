#include "openssl_engine_test_lib.h"

/**
 * 使用《GMT 0003.5-2012 SM2椭圆曲线公钥密码算法第5部分：参数定义》附录C的加解密示例数据来验证
 * 待加密消息：encryption standard，对应ASCII码的16进制表示：656E6372797074696F6E207374616E64617264
 * 私钥： 3945208F 7B2144B1 3F36E38A C6D39F95 88939369 2860B51A 42FB81EF 4DF7C5B8
 * 公钥x：09F9DF31 1E5421A1 50DD7D16 1E4BC5C6 72179FAD 1833FC07 6BB08FF3 56F35020
 * 公钥y：CCEA490C E26775A5 2DC6EA71 8CC1AA60 0AED05FB F35E084A 6632F607 2DA9AD13
 * 
 * 密文
 * C1 x：04EBFC718E8D1798620432268E77FEB6415E2EDE0E073C0F4F640ECD2E149A73
 * C1 y：E858F9D81E5430A57B36DAAB8F950A3C64E6EE6A63094D99283AFF767E124DF0
 * C3：59983C18F809E262923C53AEC295D30383B54E39D609D160AFCB1908D0BD8766
 * C2：21886CA989CA9C7D58087307CA93092D651EFA
 * 
 */
static const unsigned char s_plain_text[] = {
    0x65, 0x6E, 0x63, 0x72, 0x79, 0x70, 0x74, 0x69, 0x6F, 
    0x6E, 0x20, 0x73, 0x74, 0x61, 0x6E, 0x64, 0x61, 0x72,
    0x64
};

static const unsigned char s_prikey_buff[] = {
    0x39, 0x45, 0x20, 0x8F, 0x7B, 0x21, 0x44, 0xB1, 0x3F, 0x36, 0xE3, 0x8A, 0xC6, 0xD3, 0x9F, 0x95, 
    0x88, 0x93, 0x93, 0x69, 0x28, 0x60, 0xB5, 0x1A, 0x42, 0xFB, 0x81, 0xEF, 0x4D, 0xF7, 0xC5, 0xB8
};

//static const unsigned char s_pubkey_buff[] = {
//    /* 04：非压缩格式 */
//    0x04, 
//    /* 公钥x */
//    0x09, 0xF9, 0xDF, 0x31, 0x1E, 0x54, 0x21, 0xA1, 0x50, 0xDD, 0x7D, 0x16, 0x1E, 0x4B, 0xC5, 0xC6, 
//    0x72, 0x17, 0x9F, 0xAD, 0x18, 0x33, 0xFC, 0x07, 0x6B, 0xB0, 0x8F, 0xF3, 0x56, 0xF3, 0x50, 0x20,
//    /* 公钥y */
//    0xCC, 0xEA, 0x49, 0x0C, 0xE2, 0x67, 0x75, 0xA5, 0x2D, 0xC6, 0xEA, 0x71, 0x8C, 0xC1, 0xAA, 0x60, 
//    0x0A, 0xED, 0x05, 0xFB, 0xF3, 0x5E, 0x08, 0x4A, 0x66, 0x32, 0xF6, 0x07, 0x2D, 0xA9, 0xAD, 0x13
//};

/* C1 || C3 || C2 */
static const unsigned char s_cipher_text[97 + 19] = {
    /* C1：x*/
    0x04, 0x04, 0xEB, 0xFC, 0x71, 0x8E, 0x8D, 0x17, 0x98, 0x62, 0x04, 0x32, 0x26, 0x8E, 0x77, 0xFE, 
    0xB6, 0x41, 0x5E, 0x2E, 0xDE, 0x0E, 0x07, 0x3C, 0x0F, 0x4F, 0x64, 0x0E, 0xCD, 0x2E, 0x14, 0x9A, 
    0x73,
    /* C1：y*/
    0xE8, 0x58, 0xF9, 0xD8, 0x1E, 0x54, 0x30, 0xA5, 0x7B, 0x36, 0xDA, 0xAB, 0x8F, 0x95, 0x0A, 0x3C, 
    0x64, 0xE6, 0xEE, 0x6A, 0x63, 0x09, 0x4D, 0x99, 0x28, 0x3A, 0xFF, 0x76, 0x7E, 0x12, 0x4D, 0xF0, 
    /* C3：hash */
    0x59, 0x98, 0x3C, 0x18, 0xF8, 0x09, 0xE2, 0x62, 0x92, 0x3C, 0x53, 0xAE, 0xC2, 0x95, 0xD3, 0x03, 
    0x83, 0xB5, 0x4E, 0x39, 0xD6, 0x09, 0xD1, 0x60, 0xAF, 0xCB, 0x19, 0x08, 0xD0, 0xBD, 0x87, 0x66, 
    /* C2：cipher text*/
    0x21, 0x88, 0x6C, 0xA9, 0x89, 0xCA, 0x9C, 0x7D, 0x58, 0x08, 0x73, 0x07, 0xCA, 0x93, 0x09, 0x2D, 
    0x65, 0x1E, 0xFA
};

int test_sm2_encrypt(EVP_PKEY *pkey, ENGINE *e, const unsigned char *plain_text, size_t plain_text_len, 
						  unsigned char *cipher_text, size_t *cipher_text_len) 
{
	int ret = 0;
	EVP_PKEY_CTX *ctx = NULL;

	if ((plain_text == NULL) || (plain_text_len < 1) || (cipher_text_len == NULL)) {
		Log_Error("%s %d: check NULL\n", __func__, __LINE__);
		return -1;
	}

    ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

	ctx = EVP_PKEY_CTX_new(pkey, e);
	if (!ctx) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	ret = EVP_PKEY_encrypt_init(ctx);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_PKEY_encrypt(ctx, cipher_text, cipher_text_len, plain_text, plain_text_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey encrypt fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

//	if (cipher_text) {
//		if (*cipher_text_len > 128) {
//			PRINT_BUFFER("test_sm2_encrypt ct", cipher_text, 128);
//		} else {
//			PRINT_BUFFER("test_sm2_encrypt ct", cipher_text, *cipher_text_len);
//		}
//	}

    ret = 0;

err:
    EVP_PKEY_CTX_free(ctx);
    return ret;
}

int test_sm2_decrypt(EVP_PKEY *pkey, ENGINE *e, const unsigned char *cipher_text, size_t cipher_text_len,
				    	unsigned char *plain_text, size_t *plain_text_len)
{
    int ret = 0;
    EVP_PKEY_CTX *ctx = NULL;
    if ((cipher_text == NULL) || (cipher_text_len < 1) || (plain_text_len == NULL)) {
			Log_Error("%s %d: check NULL\n", __func__, __LINE__);
			return -1;
		}

    ret = EVP_PKEY_set_alias_type(pkey, EVP_PKEY_SM2);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_set_alias_type fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

    ctx = EVP_PKEY_CTX_new(pkey, e);
    if (!ctx) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

	ret = EVP_PKEY_decrypt_init(ctx);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey decrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

	ret = EVP_PKEY_decrypt(ctx, plain_text, plain_text_len, cipher_text, cipher_text_len);
    if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey decrypt fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
    }

//	if (plain_text) {
//		if (*plain_text_len > 128) {
//			PRINT_BUFFER("test_sm2_decrypt pt", plain_text, 128);
//		} else {
//			PRINT_BUFFER("test_sm2_decrypt pt", plain_text, *plain_text_len);
//		}
//	}

    ret = 0;

err:
    EVP_PKEY_CTX_free(ctx);
    return ret;
}

int test_sm2_decrypt_data_std(ENGINE *e)
{
    int ret = 0;
    size_t plain_text_len = sizeof(s_plain_text);
    unsigned char *plain_text = malloc(sizeof(plain_text_len));
	key_serial_t 	priv_keyid = -1;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	//导入私钥，待修改成PEM
	priv_keyid = crypto_import_key(TEE_TYPE_SM2_PKE_KEYPAIR, (uint8_t *)s_prikey_buff, 256, sizeof(s_prikey_buff));
	if (priv_keyid < 0) {
		Log_Error("%s %d: import sm2 priv key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	sprintf(key_char, "%ld", priv_keyid);
	Log_Debug("key id %ld, key char %s\n", priv_keyid, key_char);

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

	ret = test_sm2_decrypt(pkey, e, s_cipher_text, sizeof(s_cipher_text), plain_text, &plain_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 decrypt fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

    if ((plain_text_len != sizeof(s_plain_text))
        || (memcmp(plain_text, s_plain_text, plain_text_len) != 0)) {
		Log_Error("%s %d: sm2 plain text check fail %ld %ld\n", __func__, __LINE__, plain_text_len, sizeof(s_plain_text));
		ret = -4;
		goto err;
    }
    ret = 0;
    
err:
	
	/* 注销密钥 */
	if (priv_keyid >= 0)
		crypto_invalidate_key(priv_keyid);
    if (plain_text) {
        free(plain_text);
    }
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
	}
    if (!ret) {
        Log_Debug("test_decrypt_data_in_standard passed.\n");
    } else {
        Log_Error("test_decrypt_data_in_standard failed.\n");
    }
	return ret;
}

int test_sm2_encrypt_decrypt_import(ENGINE *e, char *pem_pubkey, int pem_pubkey_len, 
											const unsigned char *pem_prikey, int pem_prikey_len,
											unsigned char *plain_text, size_t plain_text_len)
{
    int ret = 0;
    unsigned char *dec_text = NULL;
    unsigned char *enc_text = NULL;
    size_t dec_text_len = 0;
    size_t enc_text_len = 0;
	key_serial_t 	priv_keyid = -1;
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	pub_keyid = crypto_import_key(TEE_TYPE_SM2_PKE_PUBLIC_KEY, (uint8_t *)pem_pubkey, 256, pem_pubkey_len);
	if (pub_keyid < 0) {
		Log_Error("%s %d: import sm2 pub key len %d fail\n", __func__, __LINE__, pem_pubkey_len);
		return -1;
    }

	sprintf(key_char, "%ld", pub_keyid);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		return -2;
	}

    /* get maximum size of the output buffer */
	ret = test_sm2_encrypt(pkey, e, plain_text, plain_text_len, NULL, &enc_text_len);
    if (ret) {
		Log_Error("%s %d: get max cipher len fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

    enc_text = malloc(enc_text_len);
	if (enc_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, enc_text_len);
		ret = -4;
		goto err;
	}

	ret = test_sm2_encrypt(pkey, e, plain_text, plain_text_len, enc_text, &enc_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 encrypt fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

	priv_keyid = crypto_import_key(TEE_TYPE_SM2_PKE_KEYPAIR, (uint8_t *)pem_prikey, 256, pem_prikey_len);
	if (priv_keyid < 0) {
		Log_Error("%s %d: import sm2 priv key len %d fail\n", __func__, __LINE__, pem_prikey_len);
		ret = -6;
		goto err;
    }

	memset(key_char, 0, sizeof(key_char));
	sprintf(key_char, "%ld", priv_keyid);
	Log_Debug("key id %ld, key char %s\n", priv_keyid, key_char);

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		ret = -7;
		goto err;
	}

	ret = test_sm2_decrypt(pkey, e, enc_text, enc_text_len, NULL, &dec_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 encrypt fail\n", __func__, __LINE__);
		ret = -8;
		goto err;
    }

	EVP_PKEY_free(pkey);
	pkey = NULL;

    dec_text = malloc(dec_text_len);
	if (dec_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, dec_text_len);
		ret = -9;
		goto err;
	}

	ret = test_sm2_decrypt(pkey, e, enc_text, enc_text_len, dec_text, &dec_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 decrypt fail\n", __func__, __LINE__);
		ret = -10;
		goto err;
    }

    if ((plain_text_len != dec_text_len) || (memcmp(plain_text, dec_text, plain_text_len) != 0)) {
		Log_Error("%s %d: sm2 plain text check fail %ld %ld\n", __func__, __LINE__, plain_text_len, dec_text_len);
		ret = -11;
		goto err;
    }

    ret = 0;

err:
	
	/* 注销密钥 */
	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);
	
	if (priv_keyid >= 0)
		crypto_invalidate_key(priv_keyid);
    if (plain_text != NULL) {
        free(plain_text);
    }
    if (dec_text != NULL) {
        free(dec_text);
    }
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
	}

	return ret;
}

int test_sm2_encrypt_decrypt_gen_test(ENGINE *e, key_serial_t keyid, unsigned char *plain_text, size_t plain_text_len)
{
    int ret = 0;
    unsigned char *dec_text = NULL;
    unsigned char *enc_text = NULL;
    size_t dec_text_len = 0;
    size_t enc_text_len = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		return -2;
	}

	printf("Encrypt with hsm engine\n");

    /* get maximum size of the output buffer */
	ret = test_sm2_encrypt(pkey, e, plain_text, plain_text_len, NULL, &enc_text_len);
    if (ret) {
		Log_Error("%s %d: get max cipher len fail\n", __func__, __LINE__);
		ret = -3;
		goto err;
    }

    enc_text = malloc(enc_text_len);
	if (enc_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, enc_text_len);
		ret = -4;
		goto err;
	}

	EVP_PKEY_free(pkey);
	pkey = NULL;

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: engine load public key %s fail\n", __func__, __LINE__, key_char);
		ret = -5;
		goto err;
	}

	ret = test_sm2_encrypt(pkey, e, plain_text, plain_text_len, enc_text, &enc_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 encrypt fail\n", __func__, __LINE__);
		ret = -6;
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
		ret = -7;
		goto err;
	}

	printf("Decrypt with hsm engine\n");

	ret = test_sm2_decrypt(pkey, e, enc_text, enc_text_len, NULL, &dec_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 encrypt fail\n", __func__, __LINE__);
		ret = -8;
		goto err;
    }

    dec_text = malloc(dec_text_len);
	if (dec_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, dec_text_len);
		ret = -9;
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
		ret = -11;
		goto err;
	}

	ret = test_sm2_decrypt(pkey, e, enc_text, enc_text_len, dec_text, &dec_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 decrypt fail\n", __func__, __LINE__);
		ret = -11;
		goto err;
    }

    if ((plain_text_len != dec_text_len) || (memcmp(plain_text, dec_text, plain_text_len) != 0)) {
		Log_Error("%s %d: sm2 plain text check fail %ld %ld\n", __func__, __LINE__, plain_text_len, dec_text_len);
		ret = -12;
		goto err;
    }

    ret = 0;

err:

    if (enc_text != NULL) {
        free(enc_text);
		enc_text = NULL;
    }
    if (dec_text != NULL) {
        free(dec_text);
		dec_text = NULL;
    }
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

	return ret;
}

int test_sm2_encrypt_decrypt_gen(ENGINE *e, unsigned char *plain_text, size_t plain_text_len)
{
    int ret = 0;
	key_serial_t 	keyid = -1;

	printf("********************************************************************************\n");
	printf("sm2 encrypt hsm test: plain len %ld\n", plain_text_len);
	printf("********************************************************************************\n");

#ifndef QEMU_ENV
	keyid = crypto_generate_key(TEE_TYPE_SM2_PKE_KEYPAIR, 256);
#else
	keyid = 2;
#endif
	if (keyid < 0) {
		Log_Error("%s %d: sm2 generate key fail\n", __func__, __LINE__);
		return -1;
    }

    ret = test_sm2_encrypt_decrypt_gen_test(e, keyid, plain_text, plain_text_len);;

	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	return ret;
}

int test_sm2_encrypt_decrypt_gen_bykeyid(ENGINE *e, key_serial_t 	keyid, unsigned char *plain_text, size_t plain_text_len)
{

	printf("********************************************************************************\n");
	printf("sm2 encrypt hsm test by keyid: keyid %ld plain len %ld\n", keyid, plain_text_len);
	printf("********************************************************************************\n");

	return test_sm2_encrypt_decrypt_gen_test(e, keyid, plain_text, plain_text_len);
}

int test_sm2_encrypt_decrypt_openssl(ENGINE *e, unsigned char *plain_text, size_t plain_text_len)
{
    int ret = 0;
    unsigned char *dec_text = NULL;
    unsigned char *enc_text = NULL;
    size_t dec_text_len = 0;
    size_t enc_text_len = 0;
	key_serial_t 	priv_keyid = -1;	
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*openssl_pkey = NULL;	
    EVP_PKEY 	*engine_pkey = NULL;
	char		*key_buffer = NULL;
	int		key_buffer_len;
	char 		key_char[16] = {0};

	printf("********************************************************************************\n");
	printf("sm2 encrypt compare with openssl test: plain len %ld\n", plain_text_len);
	printf("********************************************************************************\n");

	ret = openssl_generate_ec_pkey_key(EVP_PKEY_SM2, &openssl_pkey);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	printf("Encrypt with OpenSSL\n");

	enc_text_len = plain_text_len + 120;
    enc_text = malloc(enc_text_len);
	if (enc_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, enc_text_len);
		ret = -4;
		goto err;
	}

	ret = test_sm2_encrypt(openssl_pkey, NULL, plain_text, plain_text_len, enc_text, &enc_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 encrypt with openssl fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }


	key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	//printf("private pem key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	priv_keyid = crypto_import_key(TEE_TYPE_SM2_PKE_KEYPAIR, (uint8_t *)key_buffer, 256, key_buffer_len);
	if (priv_keyid < 0 || priv_keyid > 0xffff) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -1;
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
		ret = -2;
		goto err;
	}

	printf("Decrypt with hsm engine\n");

	dec_text_len = plain_text_len;
    dec_text = malloc(dec_text_len);
	if (dec_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, dec_text_len);
		ret = -9;
		goto err;
	}

	ret = test_sm2_decrypt(engine_pkey, e, enc_text, enc_text_len, dec_text, &dec_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 decrypt with hsm fail\n", __func__, __LINE__);
		ret = -10;
		goto err;
    }

	free(key_buffer);
	key_buffer = NULL;

	EVP_PKEY_free(engine_pkey);
	engine_pkey = NULL;

    if ((plain_text_len != dec_text_len) || (memcmp(plain_text, dec_text, plain_text_len) != 0)) {
		Log_Error("%s %d: sm2 plain text check fail %ld %ld\n", __func__, __LINE__, plain_text_len, dec_text_len);
		ret = -11;
		goto err;
    }

    free(enc_text);
	enc_text = NULL;
    free(dec_text);
	dec_text = NULL;

	key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
	if (key_buffer == NULL) {
		Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }
	//printf("public pem key:\n");
	//printf("%s\n", key_buffer);

	//导入keymaster
	pub_keyid = crypto_import_key(TEE_TYPE_SM2_PKE_PUBLIC_KEY, (uint8_t *)key_buffer, 256, key_buffer_len);
	if (pub_keyid < 0 || pub_keyid > 0xffff) {
		Log_Error("%s %d: import ecdsa pem key fail\n", __func__, __LINE__);
		ret = -1;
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
		ret = -2;
		goto err;
	}

	printf("Encrypt with hsm engine\n");

	enc_text_len = plain_text_len + 120;
    enc_text = malloc(enc_text_len);
	if (enc_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, enc_text_len);
		ret = -4;
		goto err;
	}

	ret = test_sm2_encrypt(engine_pkey, e, plain_text, plain_text_len, enc_text, &enc_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 encrypt with hsm engine fail\n", __func__, __LINE__);
		ret = -5;
		goto err;
    }

	printf("Decrypt with Openssl\n");

	dec_text_len = plain_text_len;
    dec_text = malloc(dec_text_len);
	if (dec_text == NULL) {
		Log_Error("%s %d: malloc len %ld fail\n", __func__, __LINE__, dec_text_len);
		ret = -9;
		goto err;
	}

	ret = test_sm2_decrypt(openssl_pkey, NULL, enc_text, enc_text_len, dec_text, &dec_text_len);
    if (ret) {
		Log_Error("%s %d: sm2 decrypt with opnessl fail\n", __func__, __LINE__);
		ret = -10;
		goto err;
    }

    if ((plain_text_len != dec_text_len) || (memcmp(plain_text, dec_text, plain_text_len) != 0)) {
		Log_Error("%s %d: sm2 plain text check fail %ld %ld\n", __func__, __LINE__, plain_text_len, dec_text_len);
		ret = -11;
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

    if (enc_text != NULL) {
        free(enc_text);
		enc_text = NULL;
    }
    if (dec_text != NULL) {
        free(dec_text);
		dec_text = NULL;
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

