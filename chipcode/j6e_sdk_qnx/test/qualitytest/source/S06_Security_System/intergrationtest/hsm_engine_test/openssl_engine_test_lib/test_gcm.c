#include "openssl_engine_test_lib.h"

int test_gcm_encrypt(ENGINE *e, const EVP_CIPHER *cipher,
							unsigned char *src, int src_len,
							const unsigned char *aad, int aad_len,
							const unsigned char *key,
							const unsigned char *iv, int iv_len,
							unsigned char *out, int *out_len,
							unsigned char *tag, int tag_len)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;
	unsigned char block[16];
	int ciphertext_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm cipher new ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm set ivlen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	/* openssl do not support EVP_CTRL_GCM_SET_TAG when encrypt */
	if (e) {
	    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, tag_len, NULL);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm set taglen fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
	}

    ret = EVP_EncryptInit_ex(ctx, NULL, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

//	if (e) {
//	    ret = EVP_EncryptUpdate(ctx, NULL, &len, NULL, src_len);
//		if (ret != 1) {
//			ERR_print_errors_fp(stderr);
//			Log_Error("%s %d: gcm set payload len fail 0x%x\n", __func__, __LINE__, ret);
//			ret = -1;
//			goto err;
//		}
//	}

	if (aad_len != 0) {
	    ret = EVP_EncryptUpdate(ctx, NULL, &len, aad, aad_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm update aad fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
	}

    ret = EVP_EncryptUpdate(ctx, out, &len, src, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm update msg 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len = len;
	out = out + len;
	//Log_Debug("%s %d: gcm update src len 0x%x out len 0x%x\n", __func__, __LINE__, src_len, len);
	
	len = sizeof(block);
    ret = EVP_EncryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: gcm final out len 0x%x\n", __func__, __LINE__, len);
	ciphertext_len += len;

	//check 
	if (*out_len < ciphertext_len) {
		Log_Error("%s %d: gcm encrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, *out_len, ciphertext_len);
		ret = -1;
		goto err;
	} else {
		memcpy(out, block, len);
		*out_len = ciphertext_len;
		ret = 0;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, tag_len, tag);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt get tag fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
	} else {
		//PRINT_BUFFER("Encrypted", out, *out_len);
		//PRINT_BUFFER("Tag", tag, tag_len);
		ret = 0;
	}

err:
	
    EVP_CIPHER_CTX_free(ctx);
    return ret;
}

int test_gcm_encrypt_stream(ENGINE *e, const EVP_CIPHER *cipher,
								unsigned char *src, int src_len,
								const unsigned char *aad, int aad_len,
								const unsigned char *key,
								const unsigned char *iv, int iv_len,
								unsigned char *out, int *out_len,
								unsigned char *tag, int tag_len)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;	
	unsigned char block[16];
	int tmp_out_len = *out_len;
	int update_len;
	int left_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm cipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	/* openssl do not support EVP_CTRL_GCM_SET_TAG when encrypt */
	if (e) {
	    /* Only CCM needs tag length set before encryption. */
	    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_TAG, tag_len, NULL);	
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm set taglen fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
	}

	/* set iv */
    ret = EVP_EncryptInit_ex(ctx, NULL, e, NULL, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	/* set key */
    ret = EVP_EncryptInit_ex(ctx, NULL, e, key, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	if (aad_len != 0) {
	    /* AAD streaming available in OpenSSL GCM mode - part 1. */
		update_len = get_random_number(1, aad_len);
	    ret = EVP_EncryptUpdate(ctx, NULL, &len, aad, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm update first part aad fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
		aad_len -= update_len;
		aad += update_len;
		update_len = aad_len;

		if (update_len > 0) {
		    /* AAD streaming available in OpenSSL GCM mode - part 2. */
		    ret = EVP_EncryptUpdate(ctx, NULL, &len, aad, update_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: gcm update second part aad fail 0x%x\n", __func__, __LINE__, ret);
				ret = -1;
				goto err;
			}
		}
	}

	if (src_len > 2) {
		update_len = get_random_number(1, src_len - 2);
		//Log_Debug("%s %d: gcm encrypt update1 src len %d\n", __func__, __LINE__, update_len);
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm encrypt update1 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len = src_len - update_len;
		*out_len = len;
		out = out + len;
		src += update_len;

		//Log_Debug("%s %d: gcm encrypt update1 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);

		update_len = get_random_number(1, left_len);
		//Log_Debug("%s %d: gcm encrypt update2 src len %d\n", __func__, __LINE__, update_len);

	    /* Update left src */
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm encrypt update2 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len -= update_len;
		*out_len += len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: gcm encrypt update2 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);
		
		if (left_len > 0) {
			//Log_Debug("%s %d: gcm encrypt update3 src len %d\n", __func__, __LINE__, left_len);
			ret = EVP_EncryptUpdate(ctx, out, &len, src, left_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: gcm encrypt update3 len %d fail 0x%x\n", __func__, __LINE__, left_len, ret);
				ret = -1;
				goto err;
			}
			*out_len += len;
			out = out + len;
			//Log_Debug("%s %d: gcm encrypt update3 src len %d out len %d total out %d\n", __func__, __LINE__, left_len, len, *out_len);
		}
	} else {
		ret = EVP_EncryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm update msg 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
		*out_len = len;
		out = out + len;
	}

	len = 16;
    ret = EVP_EncryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm update second part aad fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: gcm final out len 0x%x\n", __func__, __LINE__, len);
	*out_len += len;

	//check 
	if (tmp_out_len < *out_len) {
		Log_Error("%s %d: gcm encrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, tmp_out_len, *out_len);
		ret = -1;
		goto err;
	} else {
		memcpy(out, block, len);
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, tag_len, tag);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt get tag fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
	} else {
		//PRINT_BUFFER("Encrypted", out, *out_len);
		//PRINT_BUFFER("Tag", tag, tag_len);
		ret = 0;
	}
err:
	
    EVP_CIPHER_CTX_free(ctx);
    return ret;
}

int test_gcm_decrypt(ENGINE *e, const EVP_CIPHER *cipher,
							unsigned char *src, int src_len,
							const unsigned char *aad, int aad_len,
							const unsigned char *key,
							const unsigned char *iv, int iv_len,
							unsigned char *out, int *out_len,
							unsigned char *tag, int tag_len)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;	
	unsigned char block[16];
	int plaintext_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm cipher new ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm decrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt set ivlen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, tag_len, tag);	
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm set taglen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, NULL, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

//	if (e) {
//	    ret = EVP_DecryptUpdate(ctx, NULL, &len, NULL, src_len);
//		if (ret != 1) {
//			ERR_print_errors_fp(stderr);
//			Log_Error("%s %d: gcm set payload len fail 0x%x\n", __func__, __LINE__, ret);
//			ret = -1;
//			goto err;
//		}
//	}

	if (aad_len != 0) {
	    ret = EVP_DecryptUpdate(ctx, NULL, &len, aad, aad_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm update aad fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
	}

    ret = EVP_DecryptUpdate(ctx, out, &len, src, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm update msg 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	plaintext_len = len;
	out = out + len;
	//Log_Debug("%s %d: gcm update src len 0x%x out len 0x%x\n", __func__, __LINE__, src_len, len);
	
	len = sizeof(block);
    ret = EVP_DecryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm decrypt final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: gcm final out len 0x%x\n", __func__, __LINE__, len);
	plaintext_len += len;

	//check 
	if (*out_len < plaintext_len) {
		Log_Error("%s %d: gcm decrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, *out_len, plaintext_len);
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

int test_gcm_decrypt_stream(ENGINE *e, const EVP_CIPHER *cipher,
									unsigned char *src, int src_len,
									const unsigned char *aad, int aad_len,
									const unsigned char *key,
									const unsigned char *iv, int iv_len,
									unsigned char *out, int *out_len,
									unsigned char *tag, int tag_len)
{
    int ret;
    EVP_CIPHER_CTX *ctx;
    int len;	
	unsigned char block[16];
	int tmp_out_len = *out_len;
	int update_len;
	int left_len;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm cipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm decrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    /* Set expected tag value. Works in OpenSSL 1.0.1d and later */
    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, tag_len, tag);	
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm set taglen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, NULL, e, NULL, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm init set iv fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, NULL, e, key, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: gcm init set key fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	if (aad_len != 0) {
	    /* AAD streaming available in OpenSSL GCM mode - part 1. */
		update_len = get_random_number(1, aad_len);
	    ret = EVP_DecryptUpdate(ctx, NULL, &len, aad, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm update first part aad fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}

		aad_len -= update_len;
		aad += update_len;
		update_len = aad_len;

		if (update_len > 0) {
		    /* AAD streaming available in OpenSSL GCM mode - part 2. */
		    ret = EVP_DecryptUpdate(ctx, NULL, &len, aad, update_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: gcm update second part aad fail 0x%x\n", __func__, __LINE__, ret);
				ret = -1;
				goto err;
			}
		}
	}

	if (src_len > 2) {
		update_len = get_random_number(1, src_len - 2);
		//update_len = 3593;
		//Log_Debug("%s %d: gcm decrypt update1 src len %d\n", __func__, __LINE__, update_len);
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm decrypt update1 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len = src_len - update_len;
		*out_len = len;
		out = out + len;
		src += update_len;

		//Log_Debug("%s %d: gcm decrypt update1 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);

		update_len = get_random_number(1, left_len);
		//update_len = 352;
		//Log_Debug("%s %d: gcm decrypt update2 src len %d\n", __func__, __LINE__, update_len);

	    /* Update left src */
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm decrypt update2 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len -= update_len;
		*out_len += len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: gcm decrypt update2 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);
		
		if (left_len > 0) {
			//Log_Debug("%s %d: gcm decrypt update3 src len %d\n", __func__, __LINE__, left_len);
			ret = EVP_DecryptUpdate(ctx, out, &len, src, left_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: gcm decrypt update3 len %d fail 0x%x\n", __func__, __LINE__, left_len, ret);
				ret = -1;
				goto err;
			}
			*out_len += len;
			out = out + len;
			//Log_Debug("%s %d: gcm decrypt update3 src len %d out len %d total out %d\n", __func__, __LINE__, left_len, len, *out_len);
		}
	} else {
		ret = EVP_DecryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: gcm update msg %d\n", __func__, __LINE__, ret);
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
		Log_Error("%s %d: gcm decrypt final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: gcm final out len 0x%x\n", __func__, __LINE__, len);
	*out_len += len;

	//check 
	if (tmp_out_len < *out_len) {
		Log_Error("%s %d: gcm encrypt out len 0x%x is shorter than requires len 0x%x\n", __func__, __LINE__, tmp_out_len, *out_len);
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

int test_gcm_compare_with_openssl(ENGINE *e, const EVP_CIPHER *cipher,
						unsigned char *src, int src_len,
						const unsigned char *aad, int aad_len,
						const unsigned char *key, int keylen,
						const unsigned char *iv, int iv_len,
						const unsigned char *tag, int tag_len, int stream)
{
    int 			ret = -1;	
	uint32_t		keytype;
	key_serial_t 	keyid = -1;
	unsigned char 	c_tag[16] = { 0 };
	unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;

	(void)tag;

	printf("********************************************************************************\n");
	printf("%s compare with openssl test: srclen %d aad_len %d ivlen %d taglen %d stream %d\n", 
		EVP_CIPHER_name(cipher), src_len, aad_len, iv_len, tag_len, stream);
	printf("********************************************************************************\n");

	if (cipher == EVP_aes_128_gcm() || cipher == EVP_aes_192_gcm() || cipher == EVP_aes_256_gcm()) {
		keytype = TEE_TYPE_AES;
	} else if (cipher == EVP_sm4_gcm()) {
		keytype = TEE_TYPE_SM4;
	} else {
		Log_Error("%s %d: unsupport key type\n", __func__, __LINE__);
		return -2;
	}

    printf("Encrypt with OpenSSL\n");
	cipher_len = src_len;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
    ret = test_gcm_encrypt(NULL, cipher, src, src_len, aad, aad_len, key, iv, iv_len, 
							cipher_text, &cipher_len, c_tag, tag_len);
    if (ret != 0) {
		Log_Error("%s %d: gcm encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	keyid = crypto_import_key(keytype, (uint8_t *)key, (keylen * 8), keylen);
	//keyid = keylen;
	if (keyid < 0) {
		Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		goto err;
    }

    printf("Decrypt with hsmengine\n");
	re_plain_len = src_len;
	re_plain_text = (unsigned char *)malloc(cipher_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
	if (!stream) {
	    ret = test_gcm_decrypt(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	} else {
		ret = test_gcm_decrypt_stream(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	}
    if (ret != 0) {
		Log_Error("%s %d: gcm decrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		goto err;
	}

	free(cipher_text);
	free(re_plain_text);

    printf("Encrypt with hsmengine\n");
	cipher_len = src_len;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
	
	if (!stream) {
	    ret = test_gcm_encrypt(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);	
	} else {
	    ret = test_gcm_encrypt_stream(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);	
	}
    if (ret != 0) {
		Log_Error("%s %d: gcm encrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

    printf("Decrypt with OpenSSL\n");
	re_plain_len = src_len;
	re_plain_text = (unsigned char *)malloc(cipher_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
    ret = test_gcm_decrypt(NULL, cipher, cipher_text, cipher_len, aad, aad_len, key, iv, iv_len,
							re_plain_text, &re_plain_len, c_tag, tag_len);
    if (ret != 0) {
		Log_Error("%s %d: gcm decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		goto err;
	}

err:
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	if (cipher_text)
		free(cipher_text);
	if (re_plain_text)
		free(re_plain_text);
    return ret;
}

static int test_gcm_no_openssl_test(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len, int stream)
{
    int 			ret = -1;	
	unsigned char 	c_tag[16] = { 0 };
	unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;

	(void)tag;

	cipher_len = src_len;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
	if (!stream) {
	    ret = test_gcm_encrypt(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);
	} else {
		ret = test_gcm_encrypt_stream(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);
	}
    if (ret != 0) {
		Log_Error("%s %d: gcm encrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }


	re_plain_len = src_len;
	re_plain_text = (unsigned char *)malloc(cipher_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
	if (!stream) {
	    ret = test_gcm_decrypt(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	} else {
		ret = test_gcm_decrypt_stream(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	}
    if (ret != 0) {
		Log_Error("%s %d: gcm decrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		goto err;
	}

	ret = 0;
err:

	if (cipher_text)
		free(cipher_text);
	if (re_plain_text)
		free(re_plain_text);
    return ret;
}

int test_gcm_no_openssl(ENGINE *e, const EVP_CIPHER *cipher,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *key, int keylen,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len, int stream)
{
    int 			ret = -1;	
	uint32_t		keytype;
	key_serial_t 	keyid = -1;

	(void)tag;

	printf("********************************************************************************\n");
	printf("%s hsm test: srclen %d aad_len %d ivlen %d taglen %d stream %d\n", 
		EVP_CIPHER_name(cipher), src_len, aad_len, iv_len, tag_len, stream);
	printf("********************************************************************************\n");

	if (cipher == EVP_aes_128_gcm() || cipher == EVP_aes_192_gcm() || cipher == EVP_aes_256_gcm()) {
		keytype = TEE_TYPE_AES;
	} else if (cipher == EVP_sm4_gcm()) {
		keytype = TEE_TYPE_SM4;
	} else {
		Log_Error("%s %d: unsupport key type\n", __func__, __LINE__);
		return -2;
	}

	keyid = crypto_generate_key(keytype, keylen * 8);
	//keyid = 14;
	if (keyid < 0) {
		Log_Error("%s %d: generate key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		goto err;
    }

	ret = test_gcm_no_openssl_test(e, cipher, keyid, src, src_len, aad, aad_len, iv, iv_len, tag, tag_len, stream);
err:
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

    return ret;
}

int test_gcm_no_openssl_test_bykeyid(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len)
{
	printf("********************************************************************************\n");
	printf("%s hsm test by keyid: keyid %ld, srclen %d aad_len %d ivlen %d taglen %d\n", 
		EVP_CIPHER_name(cipher), keyid, src_len, aad_len, iv_len, tag_len);
	printf("********************************************************************************\n");

	return test_gcm_no_openssl_test(e, cipher, keyid, src, src_len, aad, aad_len, iv, iv_len, tag, tag_len, 0);
}
