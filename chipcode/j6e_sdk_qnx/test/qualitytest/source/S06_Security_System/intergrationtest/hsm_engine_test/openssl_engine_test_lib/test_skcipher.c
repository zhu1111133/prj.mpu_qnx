#include "openssl_engine_test_lib.h"


int test_skcipher_encrypt(ENGINE *e, const EVP_CIPHER *cipher,
								unsigned char *src, int src_len,
								const unsigned char *key,
								const unsigned char *iv, int iv_len,
								unsigned char *out, int *out_len,
								int pad)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;
	unsigned char block[32];
	int ciphertext_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher encrypt init fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_set_padding(ctx, pad);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher set padding fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptUpdate(ctx, out, &len, src, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update msg fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len = len;
	out = out + len;
	//Log_Debug("%s %d: skcipher update src len %d out len %d\n", __func__, __LINE__, src_len, len);
	len = sizeof(block);
    ret = EVP_EncryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher final fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: skcipher final out len %d\n", __func__, __LINE__, len);
	ciphertext_len += len;

	//check 
	if (*out_len < ciphertext_len) {
		Log_Error("%s %d: skcipher encrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, *out_len, ciphertext_len);
		ret = -1;
		goto err;
	} else {
		memcpy(out, block, len);
		*out_len = ciphertext_len;
		ret = 0;
	}

err:
	
    EVP_CIPHER_CTX_free(ctx);
    return ret;
}

int test_skcipher_encrypt_stream(ENGINE *e, const EVP_CIPHER *cipher,
									unsigned char *src, int src_len,
									const unsigned char *key,
									const unsigned char *iv, int iv_len,
									unsigned char *out, int *out_len,
									int pad)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;
	unsigned char block[32];
	int tmp_out_len = *out_len;
	int left_len;
	int update_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_set_padding(ctx, pad);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher set padding fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	if (src_len > 3) {
		update_len = get_random_number(1, src_len - 2);
		//update_len = 2;
		//Log_Debug("%s %d: skcipher update %d len src\n", __func__, __LINE__, update_len);
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: skcipher update msg 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
		left_len = src_len - update_len;
		*out_len = len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: skcipher update src len %d out len %d total len %d\n", __func__, __LINE__, update_len, len, *out_len);

		update_len = get_random_number(1, left_len);
		//update_len = 4;
		//Log_Debug("%s %d: skcipher update %d len src\n", __func__, __LINE__, update_len);
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm update msg 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}

		left_len -= update_len;
		*out_len += len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: skcipher update src len %d out len %d total len %d\n", __func__, __LINE__, update_len, len, *out_len);
		
		if (left_len > 0) {
			//Log_Debug("%s %d: skcipher update %d len src\n", __func__, __LINE__, left_len);
		    ret = EVP_EncryptUpdate(ctx, out, &len, src, left_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: skcipher update msg 0x%x\n", __func__, __LINE__, ret);
				ret = -1;
				goto err;
			}
			*out_len += len;
			out = out + len;
			//Log_Debug("%s %d: skcipher update src len %d out len %d total len %d\n", __func__, __LINE__, update_len, len, *out_len);
		}

	}else {
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: skcipher update msg fail %d\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
		*out_len = len;
		out = out + len;
	}

	len = sizeof(block);
    ret = EVP_EncryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update second part aad fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	*out_len += len;

	//Log_Debug("%s %d: skcipher final out len %d total %d\n", __func__, __LINE__, len, *out_len);

	//check 
	if (tmp_out_len < *out_len) {
		Log_Error("%s %d: skcipher encrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, tmp_out_len, *out_len);
		ret = -1;
		goto err;
	} else {
		memcpy(out, block, len);
		ret = 0;
	}

err:
	
    EVP_CIPHER_CTX_free(ctx);
    return ret;
}


int test_skcipher_decrypt(ENGINE *e, const EVP_CIPHER *cipher,
								unsigned char *src, int src_len,
								const unsigned char *key,
								const unsigned char *iv, int iv_len,
								unsigned char *out, int *out_len,
								int pad)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;
	unsigned char block[32];
	int plaintext_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, cipher, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher decrypt init fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_set_padding(ctx, pad);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher set padding fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptUpdate(ctx, out, &len, src, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update msg fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	plaintext_len = len;
	out = out + len;
	//Log_Debug("%s %d: skcipher update src len %d out len %d\n", __func__, __LINE__, src_len, len);

	len = sizeof(block);
    ret = EVP_DecryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher final fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: skcipher final out len %d\n", __func__, __LINE__, len);
	plaintext_len += len;

	//check 
	if (*out_len < plaintext_len) {
		Log_Error("%s %d: skcipher encrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, *out_len, plaintext_len);
		ret = -1;
		goto err;
	} else {
		memcpy(out, block, len);
		*out_len = plaintext_len;
		ret = 0;
	}

err:
	
    EVP_CIPHER_CTX_free(ctx);
    return ret;
}


int test_skcipher_decrypt_stream(ENGINE *e, const EVP_CIPHER *cipher,
								unsigned char *src, int src_len,
								const unsigned char *key,
								const unsigned char *iv, int iv_len,
								unsigned char *out, int *out_len,
								int pad)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;	
	unsigned char block[32];
	int tmp_out_len = *out_len;
	int left_len;
	int update_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, cipher, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_set_padding(ctx, pad);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher set padding fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	if (src_len > 3) {
		update_len = get_random_number(1, src_len - 2);
		//update_len = 2;
		//Log_Debug("%s %d: skcipher update %d len src\n", __func__, __LINE__, update_len);
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: skcipher update msg 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
		left_len = src_len - update_len;
		*out_len = len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: skcipher first update src len %d out len %d total len %d\n", __func__, __LINE__, update_len, len, *out_len);

		update_len = get_random_number(1, left_len);
		//update_len = 4;
		//Log_Debug("%s %d: skcipher second update %d len src\n", __func__, __LINE__, update_len);
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: skcipher second update msg 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
		left_len -= update_len;
		*out_len += len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: skcipher second update src len %d out len %d total len %d\n", __func__, __LINE__, update_len, len, *out_len);
		
		if (left_len > 0) {
			//Log_Debug("%s %d: skcipher LAST update %d len src\n", __func__, __LINE__, left_len);
		    ret = EVP_DecryptUpdate(ctx, out, &len, src, left_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: skcipher update msg 0x%x\n", __func__, __LINE__, ret);
				ret = -1;
				goto err;
			}
			*out_len += len;
			out = out + len;
			//Log_Debug("%s %d: skcipher LAST update src len %d out len %d total len %d\n", __func__, __LINE__, left_len, len, *out_len);
		}
	} else {
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: skcipher update msg fail %d\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
		*out_len = len;
		out = out + len;
	}
		
	len = 16;	
    ret = EVP_DecryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update second part aad fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	*out_len += len;
	//Log_Debug("%s %d: skcipher final out len %d total len %d\n", __func__, __LINE__, len, *out_len);

	//check 
	if (tmp_out_len < *out_len) {
		Log_Error("%s %d: skcipher encrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, tmp_out_len, *out_len);
		ret = -1;
	} else {
		memcpy(out, block, len);
	}

	if (ret == 1) {
		//PRINT_BUFFER("Decrypted", out, *out_len);
		//PRINT_BUFFER("Tag", tag, tag_len);
		ret = 0;
	}

err:
	
    EVP_CIPHER_CTX_free(ctx);
    return ret;
}

int test_skcipher_aes_128(ENGINE *e, const EVP_CIPHER *cipher, int padding)
{
    int ret = -1;
    EVP_CIPHER_CTX *ctx = NULL;
    int len;
	unsigned char *key;
	key_serial_t 	keyid = -1;
	int update_len;
	unsigned char 	re_plain_text[100];
	int				re_plain_len = 0;
	unsigned char 	src[100];
	int src_len = 	32;
	unsigned char 	cipher_text[100];
	int				ciphertext_len = 0;
	unsigned char	iv[16] = {0};
	unsigned char openssl_key[32];

	printf("********************************************************************************\n");
	printf("%s %s test: padding %d \n", EVP_CIPHER_name(cipher), e == NULL ? "openssl" : "hsm", padding);
	printf("********************************************************************************\n");

	RAND_bytes(src, src_len);
	//PRINT_BUFFER("src", src, src_len);

	if (e == NULL) {
		RAND_bytes(openssl_key, sizeof(openssl_key));
		key = openssl_key;
	} else {
		keyid = crypto_generate_key(TEE_TYPE_AES, 128);
		if (keyid < 0) {
			Log_Error("%s %d: import key fail\n", __func__, __LINE__);
			goto err;
		}
		key = (unsigned char *)&keyid;
	}

	/* encrypt */

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher encrypt init fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_set_padding(ctx, padding);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher set padding fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ciphertext_len = 0;
	update_len = 10;

    ret = EVP_EncryptUpdate(ctx, cipher_text, &len, src, update_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update first msg fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len = len;
	//Log_Debug("%s %d: skcipher first update src len %d out len %d\n", __func__, __LINE__, update_len, len);

    ret = EVP_EncryptUpdate(ctx, cipher_text+ciphertext_len, &len, src + update_len, update_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update first msg fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len += len;
	//Log_Debug("%s %d: skcipher second update src len %d out len %d\n", __func__, __LINE__, update_len, len);

    ret = EVP_EncryptUpdate(ctx, cipher_text+ciphertext_len, &len, src + update_len*2, src_len - update_len*2);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update second msg fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len += len;
	//Log_Debug("%s %d: skcipher third update src len %d out len %d\n", __func__, __LINE__, src_len - update_len*2, len);

    ret = EVP_EncryptFinal_ex(ctx, cipher_text+ciphertext_len, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher final fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len += len;
	//Log_Debug("%s %d: skcipher final out len %d ct len %d\n", __func__, __LINE__, len, ciphertext_len);

	EVP_CIPHER_CTX_free(ctx);
	ctx = NULL;

	/* decrypt */
	ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	ret = EVP_DecryptInit_ex(ctx, cipher, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher decrypt init fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_CIPHER_CTX_set_padding(ctx, padding);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher set padding fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_DecryptUpdate(ctx, re_plain_text, &len, cipher_text, ciphertext_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update msg fail %d %p %p\n", __func__, __LINE__, ret, re_plain_text, cipher_text);
		ret = -1;
		goto err;
	}
	re_plain_len = len;
	//Log_Debug("%s %d: skcipher update src len %d out len %d\n", __func__, __LINE__, ciphertext_len, len);

	ret = EVP_DecryptFinal_ex(ctx, re_plain_text+re_plain_len, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher final fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: skcipher final out len %d\n", __func__, __LINE__, len);
	re_plain_len += len;

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -2;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		//PRINT_BUFFER("src pt", src, src_len);
		//PRINT_BUFFER("decrypt pt", re_plain_text, re_plain_len);
		ret = -3;
		goto err;
	}

	ret = 0;

err:
	if (keyid >= 0) {
		crypto_invalidate_key(keyid);
	}
	if (ctx) {
    	EVP_CIPHER_CTX_free(ctx);
		ctx = NULL;
	}
    return ret;
}

/* pad = 0 :no padding */
int test_skcipher_compare_with_openssl(ENGINE *e, const EVP_CIPHER *cipher,
											unsigned char *src, int src_len, int keylen,
											const unsigned char *iv, int iv_len,
											int pad, int stream)
{
    int 			ret = -1;	
	uint32_t		keytype = TEE_TYPE_AES;
	unsigned char 	*hsm_key = NULL;
	unsigned char 	*xts_key = NULL;
	key_serial_t 	keyid1 = -1;
	key_serial_t 	keyid2 = -1;
	unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;
	unsigned char 	key[64] = {0};

	printf("********************************************************************************\n");
	printf("%s compare with openssl test: keylen %d srclen %d ivlen %d stream %d\n", 
			EVP_CIPHER_name(cipher), keylen, src_len, iv_len, stream);
	printf("********************************************************************************\n");

	if (cipher == EVP_aes_128_ecb() || cipher == EVP_aes_128_cbc() || cipher == EVP_aes_128_cfb() ||
		cipher == EVP_aes_128_ofb() || cipher == EVP_aes_128_ctr() || cipher == EVP_aes_128_xts() ||
		cipher == EVP_aes_192_ecb() || cipher == EVP_aes_192_cbc() || cipher == EVP_aes_192_cfb() ||
		cipher == EVP_aes_192_ofb() || cipher == EVP_aes_192_ctr() || cipher == EVP_aes_256_ecb() ||
		cipher == EVP_aes_256_cbc() || cipher == EVP_aes_256_cfb() || cipher == EVP_aes_256_ofb() ||
		cipher == EVP_aes_256_ctr() || cipher == EVP_aes_256_xts()) {
		keytype = TEE_TYPE_AES;
	} else if (cipher == EVP_sm4_ecb() || cipher == EVP_sm4_cbc() || cipher == EVP_sm4_cfb() ||
		cipher == EVP_sm4_ofb() ||cipher == EVP_sm4_ctr() || cipher == EVP_sm4_xts()) {
		keytype = TEE_TYPE_SM4;
	} else {
		Log_Error("%s %d: unsupport key type\n", __func__, __LINE__);
		return -2;
	}

	RAND_bytes(key, 64);

    printf("Encrypt with OpenSSL\n");
	cipher_len = src_len + 16;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
	ret = test_skcipher_encrypt(NULL, cipher, src, src_len, key, iv, iv_len, cipher_text, &cipher_len, pad);
	if (ret != 0) {
		Log_Error("%s %d: skcipher encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
	}

	if (cipher == EVP_aes_128_xts() || cipher == EVP_aes_256_xts()) {
		keyid1 = crypto_import_key(keytype, (uint8_t *)key, (keylen * 4), keylen / 2);
		if (keyid1 < 0) {
			Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -1;
			goto err;
		}

		keyid2 = crypto_import_key(keytype, (uint8_t *)(key + (keylen / 2)), (keylen * 4), keylen / 2);
		if (keyid2 < 0) {
			Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -2;
			goto err;
		}

		xts_key = (unsigned char *)malloc(sizeof(keyid1) + sizeof(keyid2));
		if (xts_key == NULL) {
			Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, src_len);
			ret = -3;
			goto err;
		}

		memcpy(xts_key, &keyid1, sizeof(keyid1));
		memcpy(xts_key + sizeof(keyid1), &keyid2, sizeof(keyid2));
		hsm_key = xts_key;
	} else {
		keyid1 = crypto_import_key(keytype, (uint8_t *)key, (keylen * 8), keylen);
		if (keyid1 < 0) {
			Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -4;
			goto err;
	    }
		hsm_key = (unsigned char *)&keyid1;
	}

    printf("Decrypt with hsmengine\n");
	re_plain_len = cipher_len;
	re_plain_text = (unsigned char *)malloc(re_plain_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
	
	if (stream) {
	    ret = test_skcipher_decrypt_stream(e, cipher, cipher_text, cipher_len, hsm_key, iv, iv_len, re_plain_text, &re_plain_len, pad);	
	    if (ret != 0) {
			Log_Error("%s %d: stream decrypt with hsm engine fail\n", __func__, __LINE__);
			goto err;
	    }
	} else {
		ret = test_skcipher_decrypt(e, cipher, cipher_text, cipher_len, hsm_key, iv, iv_len, re_plain_text, &re_plain_len, pad);	
		if (ret != 0) {
			Log_Error("%s %d: decrypt with hsm engine fail\n", __func__, __LINE__);
			goto err;
		}
	}

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -5;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		//PRINT_BUFFER("re_plain", re_plain_text, re_plain_len);
		//PRINT_BUFFER("src", src, src_len);
		ret = -6;
		goto err;
	}

	free(cipher_text);
	cipher_text = NULL;
	free(re_plain_text);
	re_plain_text = NULL;

    printf("Encrypt with hsmengine\n");
	cipher_len = src_len + 16;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
	
	if (stream) {
	    ret = test_skcipher_encrypt(e, cipher, src, src_len, hsm_key, iv, iv_len, cipher_text, &cipher_len, pad);	
	    if (ret != 0) {
			Log_Error("%s %d: encrypt with hsm engine fail\n", __func__, __LINE__);
			goto err;
	    }
	} else {
		ret = test_skcipher_encrypt_stream(e, cipher, src, src_len, hsm_key, iv, iv_len, cipher_text, &cipher_len, pad);	
		if (ret != 0) {
			Log_Error("%s %d: stream encrypt with hsm engine fail\n", __func__, __LINE__);
			goto err;
		}
	}

    printf("Decrypt with OpenSSL\n");
	re_plain_len = cipher_len;
	re_plain_text = (unsigned char *)malloc(re_plain_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
	
	ret = test_skcipher_decrypt(NULL, cipher, cipher_text, cipher_len, key, iv, iv_len, re_plain_text, &re_plain_len, pad);
	if (ret != 0) {
		Log_Error("%s %d: skcipher decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
	}

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -7;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		ret = -8;
		goto err;
	}

err:
	/* 注销密钥 */
	if (keyid1 >= 0)
		crypto_invalidate_key(keyid1);
	if (keyid2 >= 0)
		crypto_invalidate_key(keyid2);

	if (cipher_text) {
		free(cipher_text);
		cipher_text = NULL;
	}
	if (re_plain_text) {
		free(re_plain_text);
		re_plain_text = NULL;
	}
	if (xts_key) {
		free(xts_key);
		xts_key = NULL;
	}

    return ret;
}

int test_skcipher_no_openssl_test(ENGINE *e, const EVP_CIPHER *cipher, unsigned char *keyid_data,
						unsigned char *src, int src_len, 
						const unsigned char *iv, int iv_len,
						int pad, int stream)
{
    int 			ret = -1;	
	unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;

	cipher_len = src_len + 16;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		ret = -8;
		goto err;
	}

	printf("Encrypt with hsmengine\n");

	if (stream) {
		ret = test_skcipher_encrypt_stream(e, cipher, src, src_len, keyid_data, iv, iv_len, cipher_text, &cipher_len, pad);
	} else {
		ret = test_skcipher_encrypt(e, cipher, src, src_len, keyid_data, iv, iv_len, cipher_text, &cipher_len, pad);
	}
	if (ret != 0) {
		Log_Error("%s %d: test_skcipher_encrypt with hsm engine fail\n", __func__, __LINE__);
		ret = -9;
		goto err;
	}

	printf("Decrypt with hsmengine\n");
	re_plain_len = cipher_len;
	re_plain_text = (unsigned char *)malloc(re_plain_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		ret = -10;
		goto err;
	}

	if (stream) {
		ret = test_skcipher_decrypt_stream(e, cipher, cipher_text, cipher_len, keyid_data, iv, iv_len, re_plain_text, &re_plain_len, pad);
	} else {
		ret = test_skcipher_decrypt(e, cipher, cipher_text, cipher_len, keyid_data, iv, iv_len, re_plain_text, &re_plain_len, pad);
	}
	if (ret != 0) {
		Log_Error("%s %d: test_skcipher_decrypt with hsm engine fail\n", __func__, __LINE__);
		ret = -11;
		goto err;
	}

	if (re_plain_len != src_len) {
		Log_Error("%s %d: re_plain len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -12;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		//PRINT_BUFFER("src", src, src_len);
		//PRINT_BUFFER("re_plain", re_plain_text, re_plain_len);
		Log_Error("%s %d: pt not match ERROR\n", __func__, __LINE__);
		ret = -13;
		goto err;
	}

err:
	if (cipher_text) {
		free(cipher_text);
		cipher_text = NULL;
	}
	if (re_plain_text) {
		free(re_plain_text);
		re_plain_text = NULL;
	}

	return ret;
}

int test_skcipher_no_openssl(ENGINE *e, const EVP_CIPHER *cipher,
						unsigned char *src, int src_len, int keylen,
						const unsigned char *iv, int iv_len,
						int pad, int stream)
{
    int 			ret = -1;	
	uint32_t		keytype;	
	unsigned char 	*hsm_key = NULL;
	unsigned char 	*xts_key = NULL;
	key_serial_t 	keyid1 = -1;
	key_serial_t 	keyid2 = -1;

	printf("********************************************************************************\n");
	printf("%s hsm test: keylen %d srclen %d ivlen %d stream %d\n", EVP_CIPHER_name(cipher), keylen, src_len, iv_len, stream);
	printf("********************************************************************************\n");

	if (cipher == EVP_aes_128_ecb() || cipher == EVP_aes_128_cbc() || cipher == EVP_aes_128_cfb() ||
		cipher == EVP_aes_128_ofb() || cipher == EVP_aes_128_ctr() || cipher == EVP_aes_128_xts() ||
		cipher == EVP_aes_192_ecb() || cipher == EVP_aes_192_cbc() || cipher == EVP_aes_192_cfb() ||
		cipher == EVP_aes_192_ofb() || cipher == EVP_aes_192_ctr() || cipher == EVP_aes_256_ecb() ||
		cipher == EVP_aes_256_cbc() || cipher == EVP_aes_256_cfb() || cipher == EVP_aes_256_ofb() ||
		cipher == EVP_aes_256_ctr() || cipher == EVP_aes_256_xts()) {
		keytype = TEE_TYPE_AES;
	} else if (cipher == EVP_sm4_ecb() || cipher == EVP_sm4_cbc() || cipher == EVP_sm4_cfb() ||
		cipher == EVP_sm4_ofb() ||cipher == EVP_sm4_ctr() || cipher == EVP_sm4_xts()) {
		keytype = TEE_TYPE_SM4;
	} else {
		Log_Error("%s %d: unsupport key type\n", __func__, __LINE__);
		return -3;
	}

	if (cipher == EVP_aes_128_xts() || cipher == EVP_aes_256_xts() || cipher == EVP_sm4_xts()) {
		keyid1 = crypto_generate_key(keytype, keylen * 4);
		if (keyid1 < 0) {
			Log_Error("%s %d: generate key type 0x%x len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -4;
			goto err;
		}

		keyid2 = crypto_generate_key(keytype, keylen * 4);
		if (keyid2 < 0) {
			Log_Error("%s %d: generate key type 0x%x len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -5;
			goto err;
		}

		xts_key = (unsigned char *)malloc(sizeof(keyid1) + sizeof(keyid2));
		if (xts_key == NULL) {
			Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, src_len);
			ret = -6;
			goto err;
		}

		memcpy(xts_key, &keyid1, sizeof(keyid1));
		memcpy(xts_key + sizeof(keyid1), &keyid2, sizeof(keyid2));
		hsm_key = xts_key;
	} else {
		keyid1 = crypto_generate_key(keytype, keylen * 8);
		if (keyid1 < 0) {
			Log_Error("%s %d: generate key type 0x%x len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -7;
			goto err;
	    }
		hsm_key = (unsigned char *)&keyid1;
	}

	ret = test_skcipher_no_openssl_test(e, cipher, hsm_key, src, src_len, iv, iv_len, pad, stream);
	
err:
	/* 注销密钥 */
	if (keyid1 >= 0) {
		crypto_invalidate_key(keyid1);
	}
	if (keyid2 >= 0) {
		crypto_invalidate_key(keyid2);
	}
	if (xts_key) {
		free(xts_key);
		xts_key = NULL;
	}

	return ret;
}

int test_skcipher_by_keyid(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
						unsigned char *src, int src_len, 
						const unsigned char *iv, int iv_len,
						int pad)
{

	//printf("********************************************************************************\n");
	//printf("%s hsm test by keyid: keyid %ld srclen %d ivlen %d\n", EVP_CIPHER_name(cipher), keyid, src_len, iv_len);
	//printf("********************************************************************************\n");

	return test_skcipher_no_openssl_test(e, cipher, (unsigned char *)&keyid, src, src_len, iv, iv_len, pad, 0);
}

const uint8_t std_xts_plain[]      = {
            0x81,0x70,0x99,0x44,0xE0,0xCB,0x2E,0x1D,0xB5,0xB0,0xA4,0x77,0xD1,0xA8,0x53,0x9B,
            0x0A,0x87,0x86,0xE3,0x4E,0xAA,0xED,0x99,0x30,0x3E,0xA6,0x97,0x55,0x95,0xB2,0x45,
            0x4D,0x5D,0x7F,0x91,0xEB,0xBD,0x4A,0xCD,0x72,0x6C,0x0E,0x0E,0x5E,0x3E,0xB5,0x5E,
            0xF6,0xB1,0x5A,0x13,0x8E,0x22,0x6E,0xCD,0x1B,0x23,0x5A,0xB5,0xBB,0x52,0x51,0xC1,
            0x33,0x76,0xB2,0x64,0x48,0xA9,0xAC,0x1D,0xE8,0xBD,0x52,0x64,0x8C,0x0B,0x5F,0xFA,
            0x94,0x44,0x86,0x82,0xE3,0xCB,0x4D,0xE9,0xCB,0x8A,0xE7,0xF4,0xBD,0x41,0x0E,0xD5,
            0x02,0xB1,0x25,0x3A,0xD0,0x8B,0xB2,0x79,0x69,0xB5,0xF0,0x2B,0x10,0x02,0x9D,0x67,
            0xD0,0x7E,0x18,0x64,0xD9,0x4D,0x4F,0xCA,0x20,0x81,0x51,0xE2,0x6F,0x5F,0xEE,0x26,//
            0x7B,0xC6,0x74,0x21,0x86,0xC4,0x2E,0x28,0x3A,0xA5,0xBA,0xD5,0x4A,0x18,0xEC,0x14,
            0x3B,0xAF,0x1E,0x6C,0x85,0x7F,0x32,0xEC,0x5D,0x92,0xB1,0x96,0xCF,0x7E,0x31,0x13,
            0x71,0xBD,0xA2,0xEA,0xE8,0xDF,0xD0,0x82,0xCF,0xEB,0x58,0x3A,0x41,0xCF,0xCE,0xAA,
            0x78,0x0F,0xD1,0x7F,0xBA,0xE9,0x31,0xDE,0xF7,0x17,0xB4,0x5B,0xB8,0x6F,0x15,0xD6,
            0x01,0xF5,0x44,0xFB,0xCC,0xB2,0x43,0x5F,0x80,0xE8,0x9D,0x6F,0x21,0x87,0x06,0x37,
            0x86,0x01,0xEA,0x99,0x15,0x6E,0x8A,0x88,0xAA,0xED,0x8C,0xE6,0x14,0x2F,0xB6,0x65,
            0xB6,0xEE,0xEB,0x6F,0x06,0xEA,0x9D,0x45,0xB0,0x14,0x04,0x00,0x59,0xB4,0x26,0x77,
            0x32,0xD7,0x33,0xB2,0xF0,0x92,0xE8,0x5E,0x40,0xF2,0x21,0x04,0xC4,0xF0,0x9C,0x80,};
const uint8_t std_xts_key[64]      = {
            0xE0,0x70,0x99,0xF1,0xBF,0xAF,0xFD,0x7F,0x24,0x0C,0xD7,0x90,0xCA,0x4F,0xE1,0x34,
            0xB4,0x42,0x60,0xE1,0x56,0x8D,0x9E,0x85,0x0A,0x0C,0x95,0x37,0x44,0x02,0xDE,0x28,
            0xF0,0x79,0xA5,0x85,0xEC,0x84,0x36,0x90,0xC8,0x15,0x0A,0x31,0x47,0x24,0xE4,0x88,
            0x5F,0xD0,0x3B,0x37,0x9D,0xF7,0x0C,0x8E,0x4C,0x4F,0x77,0x26,0x17,0x4F,0x75,0xF7,};
const uint8_t std_xts_i[]          = {
            0xC7,0x2B,0x65,0x91,0xA0,0xD7,0xDE,0x8F,0x6B,0x40,0x72,0x33,0xAD,0x35,0x81,0xD6};

const uint8_t std_aes128_xts_256_cipher[256] =  {
            0x15,0xB9,0x63,0x88,0x26,0x0B,0x79,0x7A,0xEE,0xBD,0xD8,0xDC,0x30,0xA3,0x9B,0x49,
            0xCC,0xA5,0xF7,0x21,0x2D,0x33,0x70,0xA1,0x92,0xD2,0x5C,0x62,0x36,0x51,0xD9,0xB5,
            0x52,0x49,0xD7,0x36,0x6C,0x18,0x62,0x1C,0x3D,0x76,0x1A,0x85,0x2E,0xA3,0x5D,0x73,
            0xF3,0xF5,0x98,0xF2,0xD9,0xBC,0x48,0x0C,0x1C,0x64,0xD8,0x8C,0x30,0xAA,0x06,0xFF,
            0x01,0xB6,0xF4,0xA2,0x03,0x38,0xF3,0xCE,0xDB,0xF8,0x90,0x41,0x1C,0x7B,0xEA,0xC8,
            0x22,0x87,0x2D,0x15,0x40,0x59,0xFE,0x2C,0x39,0x4E,0x99,0x78,0x3C,0x8B,0x17,0x52,
            0x1F,0xE7,0x2E,0x17,0xF4,0xD8,0xC1,0x5F,0x97,0x2E,0x66,0x7B,0xAE,0xEF,0xCB,0x97,
            0xCF,0xBC,0xF6,0xE8,0xC0,0x96,0xD8,0x5C,0x08,0xA4,0x40,0xF7,0xC2,0x8C,0x28,0xAB,
            0x0A,0x18,0x24,0x15,0x38,0xCC,0xA1,0xFC,0x34,0xA9,0xCE,0x55,0x51,0xD6,0x15,0x12,
            0x80,0x4E,0x8D,0x09,0x1C,0x35,0x65,0xEB,0x60,0xFF,0xE2,0xA8,0x29,0x68,0x9C,0x6B,
            0xFD,0xAA,0x78,0x21,0xE0,0xCB,0xAF,0x2B,0x6D,0x68,0x31,0x07,0xD7,0x0B,0xC3,0x46,
            0x11,0xA4,0x5A,0x6E,0x0C,0x44,0xB3,0x88,0xC9,0x93,0x64,0xF3,0x18,0x55,0x7B,0x2B,
            0x81,0x27,0x3D,0x2D,0x46,0x5C,0x88,0x8D,0x46,0x5C,0xD4,0xA8,0xEF,0x67,0x3C,0xDB,
            0xA6,0x9E,0x1D,0x20,0x30,0xAF,0xD1,0x17,0x7E,0xD2,0x0A,0xF6,0xE0,0x1B,0x13,0xCC,
            0x73,0xA8,0x6A,0x5C,0x98,0x3F,0x0E,0x6B,0x01,0xD9,0x42,0x75,0xB2,0xE5,0xF7,0x7C,
            0xCB,0x15,0x25,0x02,0x44,0xCD,0x8A,0x87,0x36,0xC0,0x81,0xA3,0xC4,0x5A,0xB4,0xA7,};

/* pad = 0 :no padding */
int test_skcipher_xts_with_openssl(const EVP_CIPHER *cipher, int src_len)
{
    int 			ret = -1;	
	unsigned char 	cipher_text[256];
	int				cipher_len = 0;
	unsigned char 	re_plain_text[256];
	int				re_plain_len = 0;

	printf("********************************************************************************\n");
	printf("xts std compare with openssl test: src len %d\n", src_len);
	printf("********************************************************************************\n");

    printf("Encrypt with OpenSSL\n");
	cipher_len = sizeof(cipher_text);
    ret = test_skcipher_encrypt(NULL, cipher, (unsigned char *)std_xts_plain, src_len, std_xts_key, std_xts_i, sizeof(std_xts_i), 
    							cipher_text, &cipher_len, 1);
    if (ret != 0) {
		Log_Error("%s %d: skcipher encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }
	//PRINT_BUFFER("cipher_text", cipher_text, cipher_len);

    printf("Decrypt with OpenSSL\n");
	re_plain_len = sizeof(re_plain_text);
    ret = test_skcipher_decrypt(NULL, cipher, cipher_text, cipher_len, std_xts_key, std_xts_i, sizeof(std_xts_i),
    							re_plain_text, &re_plain_len, 1);
    if (ret != 0) {
		Log_Error("%s %d: skcipher decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }
	//PRINT_BUFFER("re_plain", re_plain_text, re_plain_len);

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -7;
		goto err;
	}
	if (memcmp(re_plain_text, std_xts_plain, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		ret = -8;
		goto err;
	}

err:
    return ret;
}

/* pad = 0 :no padding */
int test_skcipher_xts_with_hsm(ENGINE *e, const EVP_CIPHER *cipher, int src_len)
{
    int 			ret = -1;
	
	uint32_t		keytype = TEE_TYPE_AES;
	unsigned char 	*hsm_key = NULL;
	key_serial_t 	keyid1 = -1;
	key_serial_t 	keyid2 = -1;
	uint32_t		keylen = 0;
	unsigned char 	cipher_text[256];
	int				cipher_len = 0;
	unsigned char 	re_plain_text[256];
	int				re_plain_len = 0;

	printf("********************************************************************************\n");
	printf("xts std compare with hsm test: src len %d\n", src_len);
	printf("********************************************************************************\n");

	if (cipher == EVP_aes_128_xts()) {
		keylen = 32;
    } else if (cipher == EVP_aes_256_xts()) {
		keylen = 64;
    }

	keyid1 = crypto_import_key(keytype, (uint8_t *)std_xts_key, (keylen * 4), keylen / 2);
	if (keyid1 < 0) {
		Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		ret = -1;
		goto err;
	}

	keyid2 = crypto_import_key(keytype, (uint8_t *)(std_xts_key + (keylen / 2)), (keylen * 4), keylen / 2);
	if (keyid2 < 0) {
		Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		ret = -2;
		goto err;
	}

	hsm_key = (unsigned char *)malloc(sizeof(keyid1) + sizeof(keyid2));
	if (hsm_key == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, src_len);
		ret = -3;
		goto err;
	}

	memcpy(hsm_key, &keyid1, sizeof(keyid1));
	memcpy(hsm_key + sizeof(keyid1), &keyid2, sizeof(keyid2));

	printf("Encrypt with hsmengine\n");
	cipher_len = sizeof(cipher_text);
	ret = test_skcipher_encrypt(e, cipher, (unsigned char *)std_xts_plain, src_len, hsm_key, std_xts_i, sizeof(std_xts_i), cipher_text, &cipher_len, 1); 
	if (ret != 0) {
		Log_Error("%s %d: skcipher encrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
	}
	//PRINT_BUFFER("cipher_text", cipher_text, cipher_len);

	printf("Decrypt with hsmengine\n");
	re_plain_len = sizeof(re_plain_text);
	ret = test_skcipher_decrypt(e, cipher, cipher_text, cipher_len, hsm_key, std_xts_i, sizeof(std_xts_i), re_plain_text, &re_plain_len, 1);	
	if (ret != 0) {
		Log_Error("%s %d: skcipher decrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
	}
	//PRINT_BUFFER("re_plain", re_plain_text, re_plain_len);

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -7;
		goto err;
	}
	if (memcmp(re_plain_text, std_xts_plain, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		ret = -8;
		goto err;
	}

	ret = 0;

err:
	/* 注销密钥 */
	if (keyid1 >= 0)
		crypto_invalidate_key(keyid1);
	if (keyid2 >= 0)
		crypto_invalidate_key(keyid2);
	if (hsm_key) {
		free(hsm_key);
		hsm_key = NULL;
	}

    return ret;
}

/* pad = 0 :no padding */
int test_skcipher_openssl_keyid(ENGINE *e, const EVP_CIPHER *cipher,
											unsigned char *src, int src_len, unsigned char *key, int keylen,
											key_serial_t keyid,
											const unsigned char *iv, int iv_len,
											int pad)
{
    int 			ret = -1;	
	//unsigned char 	*hsm_key = NULL;
	unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;

	printf("********************************************************************************\n");
	printf("%s compare with openssl test: keyid %ld keylen %d srclen %d ivlen %d \n", 
			EVP_CIPHER_name(cipher), keyid, keylen, src_len, iv_len);
	printf("********************************************************************************\n");

	//hsm_key = (unsigned char *)&keyid;

    printf("Encrypt with OpenSSL\n");
	cipher_len = src_len + 16;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
    ret = test_skcipher_encrypt(NULL, cipher, src, src_len, key, iv, iv_len, cipher_text, &cipher_len, pad);
    if (ret != 0) {
		Log_Error("%s %d: skcipher encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	//print_buffer("openssl cipher_text", cipher_text, cipher_len);

    printf("Decrypt with OpenSSL\n");
	re_plain_len = cipher_len;
	re_plain_text = (unsigned char *)malloc(re_plain_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
    ret = test_skcipher_decrypt(NULL, cipher, cipher_text, cipher_len, key, iv, iv_len, re_plain_text, &re_plain_len, pad);
    if (ret != 0) {
		Log_Error("%s %d: skcipher decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -7;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match len %d\n", __func__, __LINE__, src_len);
		print_buffer("src", src, src_len);
		print_buffer("re_plain_text", re_plain_text, src_len);
		ret = -8;
		goto err;
	}

	//print_buffer("openssl src", src, src_len);
	//print_buffer("openssl re_plain_text", re_plain_text, src_len);

err:

	if (cipher_text) {
		free(cipher_text);
		cipher_text = NULL;
	}
	if (re_plain_text) {
		free(re_plain_text);
		re_plain_text = NULL;
	}

    return ret;
}


/* pad = 0 :no padding */
int test_skcipher_compare_with_openssl_keyid(ENGINE *e, const EVP_CIPHER *cipher,
											unsigned char *src, int src_len, 
											unsigned char *key1, unsigned char *key2, int keylen,
											key_serial_t keyid1, key_serial_t keyid2,
											const unsigned char *iv, int iv_len,
											int pad)
{
    int 			ret = -1;	
	unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;
	unsigned char	openssl_key[64] = {0};
	unsigned char	hsm_key[16] = {0};
	int mode;

//	printf("********************************************************************************\n");
//	printf("%s compare with openssl test: keyid %ld-%ld keylen %d srclen %d ivlen %d \n", 
//			EVP_CIPHER_name(cipher), keyid1, keyid2, keylen, src_len, iv_len);
//	printf("********************************************************************************\n");

	mode = EVP_CIPHER_mode(cipher);

	if (mode == EVP_CIPH_XTS_MODE) {
		memcpy(hsm_key, &keyid1, sizeof(keyid1));
		memcpy(hsm_key + sizeof(keyid1), &keyid2, sizeof(keyid2));
		memcpy(openssl_key, key1, keylen);
		memcpy(openssl_key+keylen, key2, keylen);
	} else {
		memcpy(hsm_key, &keyid1, sizeof(keyid1));
		memcpy(openssl_key, key1, keylen);
	}

    //printf("Encrypt with OpenSSL\n");
	cipher_len = src_len + 16;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
    ret = test_skcipher_encrypt(NULL, cipher, src, src_len, openssl_key, iv, iv_len, cipher_text, &cipher_len, pad);
    if (ret != 0) {
		Log_Error("%s %d: skcipher encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	//print_buffer("openssl cipher_text", cipher_text, cipher_len);

    //printf("Decrypt with hsmengine\n");
	re_plain_len = cipher_len;
	re_plain_text = (unsigned char *)malloc(re_plain_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
    ret = test_skcipher_decrypt_stream(e, cipher, cipher_text, cipher_len, hsm_key, iv, iv_len, re_plain_text, &re_plain_len, pad);	
    if (ret != 0) {
		Log_Error("%s %d: decrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -5;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match len %d\n", __func__, __LINE__, src_len);
		print_buffer("src", src, 100);
		print_buffer("re_plain_text", re_plain_text, 100);
		ret = -6;
		goto err;
	}

	free(cipher_text);
	cipher_text = NULL;
	free(re_plain_text);
	re_plain_text = NULL;

    //printf("Encrypt with hsmengine\n");
	cipher_len = src_len + 16;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
    ret = test_skcipher_encrypt_stream(e, cipher, src, src_len, hsm_key, iv, iv_len, cipher_text, &cipher_len, pad);	
    if (ret != 0) {
		Log_Error("%s %d: encrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

    //printf("Decrypt with OpenSSL\n");
	re_plain_len = cipher_len;
	re_plain_text = (unsigned char *)malloc(re_plain_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
    ret = test_skcipher_decrypt(NULL, cipher, cipher_text, cipher_len, openssl_key, iv, iv_len, re_plain_text, &re_plain_len, pad);
    if (ret != 0) {
		Log_Error("%s %d: skcipher decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -7;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match len %d\n", __func__, __LINE__, src_len);
		print_buffer("src", src, 100);
		print_buffer("re_plain_text", re_plain_text, 100);
		ret = -8;
		goto err;
	}
	//print_buffer("openssl src", src, src_len);
	//print_buffer("openssl re_plain_text", re_plain_text, src_len);

err:

	if (cipher_text) {
		free(cipher_text);
		cipher_text = NULL;
	}
	if (re_plain_text) {
		free(re_plain_text);
		re_plain_text = NULL;
	}

    return ret;
}

/* pad = 0 :no padding */
int test_skcipher_compare_with_openssl_keyid_samebuffer(ENGINE *e, const EVP_CIPHER *cipher,
											unsigned char *src, int src_len, 
											unsigned char *key1, unsigned char *key2, int keylen,
											key_serial_t keyid1, key_serial_t keyid2,
											const unsigned char *iv, int iv_len,
											int pad)
{
    int 			ret = -1;	
	//unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	//unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;
	unsigned char	openssl_key[64] = {0};
	unsigned char	hsm_key[16] = {0};
	int mode;
	unsigned char *test_buffer;

	printf("******************************************************************************************\n");
	printf("%s compare with openssl test same buffer: keyid %ld-%ld keylen %d srclen %d ivlen %d \n", 
			EVP_CIPHER_name(cipher), keyid1, keyid2, keylen, src_len, iv_len);
	printf("******************************************************************************************\n");

	mode = EVP_CIPHER_mode(cipher);

	if (mode == EVP_CIPH_XTS_MODE) {
		memcpy(hsm_key, &keyid1, sizeof(keyid1));
		memcpy(hsm_key + sizeof(keyid1), &keyid2, sizeof(keyid2));
		memcpy(openssl_key, key1, keylen);
		memcpy(openssl_key+keylen, key2, keylen);
	} else {
		memcpy(hsm_key, &keyid1, sizeof(keyid1));
		memcpy(openssl_key, key1, keylen);
	}

	test_buffer = (unsigned char *)malloc(src_len+16);
	if (test_buffer == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
	memcpy(test_buffer, src, src_len);

    printf("Encrypt with OpenSSL\n");
	cipher_len = src_len + 16;
    ret = test_skcipher_encrypt(NULL, cipher, test_buffer, src_len, openssl_key, iv, iv_len, test_buffer, &cipher_len, pad);
    if (ret != 0) {
		Log_Error("%s %d: skcipher encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	//print_buffer("openssl cipher_text", cipher_text, cipher_len);

    printf("Decrypt with hsmengine\n");
	re_plain_len = cipher_len;
    ret = test_skcipher_decrypt(e, cipher, test_buffer, cipher_len, hsm_key, iv, iv_len, test_buffer, &re_plain_len, pad);	
    if (ret != 0) {
		Log_Error("%s %d: decrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -5;
		goto err;
	}
	if (memcmp(test_buffer, src, src_len)) {
		Log_Error("%s %d: pt not match len %d\n", __func__, __LINE__, src_len);
		print_buffer("src", src, 100);
		print_buffer("test_buffer", test_buffer, 100);
		ret = -6;
		goto err;
	}

    printf("Encrypt with hsmengine\n");
	cipher_len = src_len + 16;
    ret = test_skcipher_encrypt(e, cipher, test_buffer, src_len, hsm_key, iv, iv_len, test_buffer, &cipher_len, pad);	
    if (ret != 0) {
		Log_Error("%s %d: encrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

    printf("Decrypt with OpenSSL\n");
	re_plain_len = cipher_len;
    ret = test_skcipher_decrypt(NULL, cipher, test_buffer, cipher_len, openssl_key, iv, iv_len, test_buffer, &re_plain_len, pad);
    if (ret != 0) {
		Log_Error("%s %d: skcipher decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -7;
		goto err;
	}
	if (memcmp(test_buffer, src, src_len)) {
		Log_Error("%s %d: pt not match len %d\n", __func__, __LINE__, src_len);
		print_buffer("src", src, 100);
	
		print_buffer("test_buffer", test_buffer, 100);
		ret = -8;
		goto err;
	}
	//print_buffer("openssl src", src, src_len);
	//print_buffer("openssl re_plain_text", re_plain_text, src_len);

err:

	if (test_buffer) {
		free(test_buffer);
		test_buffer = NULL;
	}

    return ret;
}

