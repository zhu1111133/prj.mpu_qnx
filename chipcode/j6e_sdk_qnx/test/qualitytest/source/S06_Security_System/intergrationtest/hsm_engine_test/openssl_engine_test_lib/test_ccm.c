
#include "openssl_engine_test_lib.h"

int test_ccm_encrypt(ENGINE *e, const EVP_CIPHER *cipher,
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
	int ciphertext_len = 0;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm cipher new ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -2;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set ivlen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -3;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_TAG, tag_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set taglen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -4;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, NULL, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -5;
		goto err;
	}

    ret = EVP_EncryptUpdate(ctx, NULL, &len, NULL, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set payload len fail 0x%x\n", __func__, __LINE__, ret);
		ret = -6;
		goto err;
	}

	if (aad_len != 0) {
	    ret = EVP_EncryptUpdate(ctx, NULL, &len, aad, aad_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update aad fail 0x%x\n", __func__, __LINE__, ret);
			ret = -7;
			goto err;
		}
	}

	if (src_len != 0) {
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update msg fail 0x%x\n", __func__, __LINE__, ret);
			ret = -8;
			goto err;
		}
		ciphertext_len = len;
		out = out + len;
		//Log_Debug("%s %d: ccm update src len 0x%x out len 0x%x\n", __func__, __LINE__, src_len, len);
	}
	
	len = sizeof(block);
    ret = EVP_EncryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -9;
		goto err;
	}
	//Log_Debug("%s %d: ccm final out len 0x%x\n", __func__, __LINE__, len);
	ciphertext_len += len;

	//check 
	if (*out_len < ciphertext_len) {
		Log_Error("%s %d: ccm encrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, *out_len, ciphertext_len);
		ret = -10;
		goto err;
	} else {
		memcpy(out, block, len);
		*out_len = ciphertext_len;
		ret = 0;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, tag_len, tag);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt get tag fail 0x%x\n", __func__, __LINE__, ret);
		ret = -11;
	} else {
		//PRINT_BUFFER("Encrypted", out, *out_len);
		//PRINT_BUFFER("Tag", tag, tag_len);
		ret = 0;
	}

err:
	
    EVP_CIPHER_CTX_free(ctx);
    return ret;
}

int test_ccm_encrypt_stream(ENGINE *e, const EVP_CIPHER *cipher,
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
		Log_Error("%s %d: ccm cipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    /* Only CCM needs tag length set before encryption. */
    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_TAG, tag_len, NULL);	
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set taglen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	/* set iv */
    ret = EVP_EncryptInit_ex(ctx, NULL, e, NULL, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	/* set key */
    ret = EVP_EncryptInit_ex(ctx, NULL, e, key, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptUpdate(ctx, NULL, &len, NULL, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set payload len fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    /* AAD streaming available in OpenSSL GCM mode - part 1. */
	if (aad_len != 0) {
		update_len = get_random_number(1, aad_len);
	    ret = EVP_EncryptUpdate(ctx, NULL, &len, aad, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update first part aad fail 0x%x\n", __func__, __LINE__, ret);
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
				Log_Error("%s %d: ccm update second part aad fail 0x%x\n", __func__, __LINE__, ret);
				ret = -1;
				goto err;
			}
		}
	}

	if (src_len > 2) {
		update_len = get_random_number(1, src_len - 2);
		//Log_Debug("%s %d: ccm encrypt update1 src len %d\n", __func__, __LINE__, update_len);
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm encrypt update1 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len = src_len - update_len;
		*out_len = len;
		out = out + len;
		src += update_len;

		//Log_Debug("%s %d: ccm encrypt update1 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);

		update_len = get_random_number(1, left_len);
		//Log_Debug("%s %d: ccm encrypt update2 src len %d\n", __func__, __LINE__, update_len);

	    /* Update left src */
	    ret = EVP_EncryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm encrypt update2 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len -= update_len;
		*out_len += len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: ccm encrypt update2 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);
		
		if (left_len > 0) {
			//Log_Debug("%s %d: ccm encrypt update3 src len %d\n", __func__, __LINE__, left_len);
			ret = EVP_EncryptUpdate(ctx, out, &len, src, left_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: ccm encrypt update3 len %d fail 0x%x\n", __func__, __LINE__, left_len, ret);
				ret = -1;
				goto err;
			}
			*out_len += len;
			out = out + len;
			//Log_Debug("%s %d: ccm encrypt update3 src len %d out len %d total out %d\n", __func__, __LINE__, left_len, len, *out_len);
		}
	} else {
		ret = EVP_EncryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update msg 0x%x\n", __func__, __LINE__, ret);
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
		Log_Error("%s %d: ccm update second part aad fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: ccm final out len 0x%x\n", __func__, __LINE__, len);
	*out_len += len;

	//check 
	if (tmp_out_len < *out_len) {
		Log_Error("%s %d: ccm encrypt out len 0x%x is shorter than requires len 0x%x\n", __func__, __LINE__, tmp_out_len, *out_len);
		ret = -1;
		goto err;
	} else {
		memcpy(out, block, len);
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, tag_len, tag);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt get tag fail 0x%x\n", __func__, __LINE__, ret);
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

int test_ccm_decrypt(ENGINE *e, const EVP_CIPHER *cipher,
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
	int plaintext_len = 0;

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm cipher new ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm decrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -2;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt set ivlen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -3;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_TAG, tag_len, tag);	
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set taglen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -4;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, NULL, e, key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -5;
		goto err;
	}

    ret = EVP_DecryptUpdate(ctx, NULL, &len, NULL, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set payload len fail 0x%x\n", __func__, __LINE__, ret);
		ret = -6;
		goto err;
	}

	if (aad_len != 0) {
	    ret = EVP_DecryptUpdate(ctx, NULL, &len, aad, aad_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update aad fail 0x%x\n", __func__, __LINE__, ret);
			ret = -7;
			goto err;
		}
	}

	if (src_len != 0) {
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update msg 0x%x\n", __func__, __LINE__, ret);
			ret = -8;
			goto err;
		}
		plaintext_len = len;
		out = out + len;
		//Log_Debug("%s %d: ccm update src len 0x%x out len 0x%x\n", __func__, __LINE__, src_len, len);
	}
	
	len = sizeof(block);
    ret = EVP_DecryptFinal_ex(ctx, block, &len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm decrypt final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -9;
		goto err;
	}
	//Log_Debug("%s %d: ccm final out len 0x%x\n", __func__, __LINE__, len);
	plaintext_len += len;

	//check 
	if (*out_len < plaintext_len) {
		Log_Error("%s %d: ccm decrypt out len %d is shorter than requires len %d\n", __func__, __LINE__, *out_len, plaintext_len);
		ret = -10;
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

int test_ccm_decrypt_stream(ENGINE *e, const EVP_CIPHER *cipher,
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
		Log_Error("%s %d: ccm cipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, cipher, e, NULL, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm decrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_IVLEN, iv_len, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    /* Set expected tag value. Works in OpenSSL 1.0.1d and later */
    ret = EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_CCM_SET_TAG, tag_len, tag);	
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set taglen fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, NULL, e, NULL, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm init set iv fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptInit_ex(ctx, NULL, e, key, NULL);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm init set key fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    ret = EVP_DecryptUpdate(ctx, NULL, &len, NULL, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: ccm set payload len fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    /* AAD streaming available in OpenSSL GCM mode - part 1. */
	if (aad_len != 0) {
		update_len = get_random_number(1, aad_len);
	    ret = EVP_DecryptUpdate(ctx, NULL, &len, aad, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update first part aad fail 0x%x len %d\n", __func__, __LINE__, ret, update_len);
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
				Log_Error("%s %d: ccm update second part aad fail 0x%x len %d\n", __func__, __LINE__, ret, update_len);
				ret = -1;
				goto err;
			}
		}
	}

	if (src_len > 2) {
		update_len = get_random_number(1, src_len - 2);
		//update_len = 3593;
		//Log_Debug("%s %d: ccm decrypt update1 src len %d\n", __func__, __LINE__, update_len);
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm decrypt update1 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len = src_len - update_len;
		*out_len = len;
		out = out + len;
		src += update_len;

		//Log_Debug("%s %d: ccm decrypt update1 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);

		update_len = get_random_number(1, left_len);
		//update_len = 352;
		//Log_Debug("%s %d: ccm decrypt update2 src len %d\n", __func__, __LINE__, update_len);

	    /* Update left src */
	    ret = EVP_DecryptUpdate(ctx, out, &len, src, update_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm decrypt update2 len %d fail 0x%x\n", __func__, __LINE__, update_len, ret);
			ret = -1;
			goto err;
		}

		left_len -= update_len;
		*out_len += len;
		out = out + len;
		src += update_len;
		//Log_Debug("%s %d: ccm decrypt update2 src len %d out len %d total out %d\n", __func__, __LINE__, update_len, len, *out_len);
		
		if (left_len > 0) {
			//Log_Debug("%s %d: ccm decrypt update3 src len %d\n", __func__, __LINE__, left_len);
			ret = EVP_DecryptUpdate(ctx, out, &len, src, left_len);
			if (ret != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: ccm decrypt update3 len %d fail 0x%x\n", __func__, __LINE__, left_len, ret);
				ret = -1;
				goto err;
			}
			*out_len += len;
			out = out + len;
			//Log_Debug("%s %d: ccm decrypt update3 src len %d out len %d total out %d\n", __func__, __LINE__, left_len, len, *out_len);
		}
	} else {
		ret = EVP_DecryptUpdate(ctx, out, &len, src, src_len);
		if (ret != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: ccm update msg %d\n", __func__, __LINE__, ret);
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
		Log_Error("%s %d: ccm update second part aad fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	//Log_Debug("%s %d: ccm final out len 0x%x\n", __func__, __LINE__, len);
	*out_len += len;

	//check 
	if (tmp_out_len < *out_len) {
		Log_Error("%s %d: ccm encrypt out len 0x%x is shorter than requires len 0x%x\n", __func__, __LINE__, tmp_out_len, *out_len);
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

int test_ccm_compare_with_openssl(ENGINE *e, const EVP_CIPHER *cipher,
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
	unsigned char  *zero_src = (unsigned char *)"\0";
	unsigned char 	*cipher_text = NULL;
	int				cipher_len = 0;
	unsigned char 	*re_plain_text = NULL;
	int				re_plain_len = 0;

	(void)tag;

	printf("********************************************************************************\n");
	printf("%s compare with openssl test: src len %d aad len %d iv len %d tag len %d\n", 
		EVP_CIPHER_name(cipher), src_len, aad_len, iv_len, tag_len);
	printf("********************************************************************************\n");

	if (cipher == EVP_aes_128_ccm() || cipher == EVP_aes_192_ccm() || cipher == EVP_aes_256_ccm()) {
		keytype = TEE_TYPE_AES;
	} else if (cipher == EVP_sm4_ccm()) {
		keytype = TEE_TYPE_SM4;
	} else {
		Log_Error("%s %d: unsupport key type\n", __func__, __LINE__);
		return -2;
	}

	if ((cipher == EVP_aes_128_ccm() && (keylen != 16)) ||
		(cipher == EVP_aes_192_ccm() && (keylen != 24)) ||
		(cipher == EVP_aes_256_ccm() && (keylen != 32))) {
		Log_Error("%s %d: key len error\n", __func__, __LINE__);
		goto err;
    }

    printf("Encrypt with OpenSSL\n");
	cipher_len = src_len;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}

	if (src_len == 0) {
		src = zero_src;
	}
    ret = test_ccm_encrypt(NULL, cipher, src, src_len, aad, aad_len, key, iv, iv_len, 
							cipher_text, &cipher_len, c_tag, tag_len);
    if (ret != 0) {
		Log_Error("%s %d: ccm encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	keyid = crypto_import_key(keytype, key, (keylen * 8), keylen);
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
	    ret = test_ccm_decrypt(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	} else {
		ret = test_ccm_decrypt_stream(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	}
    if (ret != 0) {
		Log_Error("%s %d: ccm decrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -2;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		ret = -3;
		goto err;
	}

	free(cipher_text);
	cipher_text = NULL;
	free(re_plain_text);
	re_plain_text = NULL;

    printf("Encrypt with hsmengine\n");
	cipher_len = src_len;
	cipher_text = (unsigned char *)malloc(cipher_len);
	if (cipher_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, cipher_len);
		goto err;
	}
	
	if (!stream) {
	    ret = test_ccm_encrypt(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);
	} else {
		ret = test_ccm_encrypt_stream(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);
	}
    if (ret != 0) {
		Log_Error("%s %d: ccm encrypt with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

    printf("Decrypt with OpenSSL\n");
	re_plain_len = src_len;
	re_plain_text = (unsigned char *)malloc(cipher_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
    ret = test_ccm_decrypt(NULL, cipher, cipher_text, cipher_len, aad, aad_len, key, iv, iv_len,
							re_plain_text, &re_plain_len, c_tag, tag_len);
    if (ret != 0) {
		Log_Error("%s %d: ccm decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -4;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		ret = -5;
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

int test_ccm_no_openssl_test(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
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
	printf("Encrypt with hsmengine\n");
	if (!stream) {
	    ret = test_ccm_encrypt(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);
	} else {
		ret = test_ccm_encrypt_stream(e, cipher, src, src_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								cipher_text, &cipher_len, c_tag, tag_len);
	}
    if (ret != 0) {
		Log_Error("%s %d: test_ccm_encrypt fail\n", __func__, __LINE__);
		goto err;
    }


	re_plain_len = src_len;
	re_plain_text = (unsigned char *)malloc(cipher_len);
	if (re_plain_text == NULL) {
		Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, re_plain_len);
		goto err;
	}
	printf("Decrypt with hsmengine\n");
	
	if (!stream) {
	    ret = test_ccm_decrypt(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	} else {
		ret = test_ccm_decrypt_stream(e, cipher, cipher_text, cipher_len, aad, aad_len, (unsigned char *)&keyid, iv, iv_len, 
								re_plain_text, &re_plain_len, c_tag, tag_len);
	}
    if (ret != 0) {
		Log_Error("%s %d: test_ccm_decrypt fail\n", __func__, __LINE__);
		goto err;
    }

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		ret = -1;
		goto err;
	}
	if (memcmp(re_plain_text, src, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		ret = -2;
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

int test_ccm_no_openssl(ENGINE *e, const EVP_CIPHER *cipher,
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
	printf("%s hsm test: src len %d aad len %d iv len %d tag len %d\n", 
		EVP_CIPHER_name(cipher), src_len, aad_len, iv_len, tag_len);
	printf("********************************************************************************\n");

	if (cipher == EVP_aes_128_ccm() || cipher == EVP_aes_192_ccm() || cipher == EVP_aes_256_ccm()) {
		keytype = TEE_TYPE_AES;
	} else if (cipher == EVP_sm4_ccm()) {
		keytype = TEE_TYPE_SM4;
	} else {
		Log_Error("%s %d: unsupport key type\n", __func__, __LINE__);
		return -2;
	}

	if ((cipher == EVP_aes_128_ccm() && (keylen != 16)) ||
		(cipher == EVP_aes_192_ccm() && (keylen != 24)) ||
		(cipher == EVP_aes_256_ccm() && (keylen != 32)) ||
		(cipher == EVP_sm4_ccm() && (keylen != 16))) {
		Log_Error("%s %d: key len error\n", __func__, __LINE__);
		goto err;
    }

	//PRINT_BUFFER("ccm aad", aad, aad_len);

	keyid = crypto_generate_key(keytype, keylen * 8);
	if (keyid < 0) {
		Log_Error("%s %d: generate key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
		goto err;
    }


	ret = test_ccm_no_openssl_test(e, cipher, keyid, src, src_len, aad, aad_len, iv, iv_len, tag, tag_len, stream);
err:
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

    return ret;
}

int test_ccm_no_openssl_bykeyid(ENGINE *e, const EVP_CIPHER *cipher, key_serial_t keyid,
				unsigned char *src, int src_len,
				const unsigned char *aad, int aad_len,
				const unsigned char *iv, int iv_len,
				const unsigned char *tag, int tag_len)
{
	printf("********************************************************************************\n");
	printf("%s hsm test by keyid: keyid %ld src len %d aad len %d iv len %d tag len %d, e %p\n", 
		EVP_CIPHER_name(cipher), keyid, src_len, aad_len, iv_len, tag_len, e);
	printf("********************************************************************************\n");

	return test_ccm_no_openssl_test(e, cipher, keyid, src, src_len, aad, aad_len, iv, iv_len, tag, tag_len, 0);
}

const uint8_t std_ccm_plain[]= {0x81,0x70,0x99,0x44,0xE0,0xCB,0x2E,0x1D,0xB5,0xB0,0xA4,0x77,0xD1,0xA8,0x53,0x9B,
                                0x0A,0x87,0x86,0xE3,0x4E,0xAA,0xED,0x99,0x30,0x3E,0xA6,0x97,0x55,0x95,0xB2,0x45,
                                0x4D,0x5D,0x7F,0x91,0xEB,0xBD,0x4A,0xCD,0x72,0x6C,0x0E,0x0E,0x5E,0x3E,0xB5,0x5E,
                                0xF6,0xB1,0x5A,0x13,0x8E,0x22,0x6E,0xCD,0x1B,0x23,0x5A,0xB5,0xBB,0x52,0x51,0xC1,
                                0x33,0x76,0xB2,0x64,0x48,0xA9,0xAC,0x1D,0xE8,0xBD,0x52,0x64,0x8C,0x0B,0x5F,0xFA,
                                0x94,0x44,0x86,0x82,0xE3,0xCB,0x4D,0xE9,0xCB,0x8A,0xE7,0xF4,0xBD,0x41,0x0E,0xD5,
                                0x02,0xB1,0x25,0x3A,0xD0,0x8B,0xB2,0x79,0x69,0xB5,0xF0,0x2B,0x10,0x02,0x9D,0x67,
                                0xD0,0x7E,0x18,0x64,0xD9,0x4D,0x4F,0xCA,0x20,0x81,0x51,0xE2,0x6F,0x5F,0xEE,0x26,
                                0x7B,0xC6,0x74,0x21,0x86,0xC4,0x2E,0x28,0x3A,0xA5,0xBA,0xD5,0x4A,0x18,0xEC,0x14,
                                0x3B,0xAF,0x1E,0x6C,0x85,0x7F,0x32,0xEC,0x5D,0x92,0xB1,0x96,0xCF,0x7E,0x31,0x13,
                                0x71,0xBD,0xA2,0xEA,0xE8,0xDF,0xD0,0x82,0xCF,0xEB,0x58,0x3A,0x41,0xCF,0xCE,0xAA,
                                0x78,0x0F,0xD1,0x7F,0xBA,0xE9,0x31,0xDE,0xF7,0x17,0xB4,0x5B,0xB8,0x6F,0x15,0xD6,
                                0x01,0xF5,0x44,0xFB,0xCC,0xB2,0x43,0x5F,0x80,0xE8,0x9D,0x6F,0x21,0x87,0x06,0x37,
                                0x86,0x01,0xEA,0x99,0x15,0x6E,0x8A,0x88,0xAA,0xED,0x8C,0xE6,0x14,0x2F,0xB6,0x65,
                                0xB6,0xEE,0xEB,0x6F,0x06,0xEA,0x9D,0x45,0xB0,0x14,0x04,0x00,0x59,0xB4,0x26,0x77,
                                0x32,0xD7,0x33,0xB2,0xF0,0x92,0xE8,0x5E,0x40,0xF2,0x21,0x04,0xC4,0xF0,0x9C,0x80,};

const uint8_t std_ccm_key[32]= {0xE0,0x70,0x99,0xF1,0xBF,0xAF,0xFD,0x7F,0x24,0x0C,0xD7,0x90,0xCA,0x4F,0xE1,0x34,
                                0xB4,0x42,0x60,0xE1,0x56,0x8D,0x9E,0x85,0x0A,0x0C,0x95,0x37,0x44,0x02,0xDE,0x28};

const uint8_t std_ccm_nonce[]= {0xC7,0x2B,0x65,0x91,0xA0,0xD7,0xDE,0x8F,0x6B,0x40,0x72,0x33,0xAD,0x35,0x81,0xD6};

const uint8_t std_aes128_ccm_L2_cipher[256] =  {
            0xAC,0x5B,0xCC,0x7B,0xE3,0x4C,0x4A,0x1A,0x4E,0xF2,0x34,0x8B,0x9A,0x95,0xCE,0x6C,
            0xEB,0x96,0x15,0xA0,0x96,0xE9,0xA2,0x1F,0xEB,0xB9,0x35,0x87,0x0C,0x77,0x53,0xC6,
            0xFE,0x57,0xBD,0x48,0x49,0xD7,0xE9,0x28,0xED,0x9D,0xA3,0x5B,0x0A,0xE0,0x81,0x76,
            0x6E,0xD9,0x71,0x6A,0x19,0x06,0xB0,0x56,0x01,0xD6,0x66,0x70,0xFD,0xB3,0x62,0xCB,
            0x65,0xEE,0x0D,0xCC,0x25,0xEE,0x99,0x42,0x95,0x91,0x92,0x05,0x87,0x82,0x1A,0xD9,
            0xF5,0x4A,0xCB,0xD6,0x3D,0xD5,0x43,0xFC,0x59,0x50,0xB7,0xE2,0x6E,0x56,0xB2,0xEF,
            0x4A,0xDB,0xF2,0xE4,0x60,0xB0,0x1E,0xFB,0x12,0x99,0xF8,0x58,0x6C,0xE8,0x70,0xEB,
            0xC9,0x11,0x2E,0xD5,0xA7,0xCB,0x0F,0xE4,0x53,0x31,0x89,0xAD,0xA6,0x75,0x1E,0xA8,
            0x29,0xD8,0x99,0x89,0x88,0x9C,0x8D,0x6F,0x2C,0x11,0xE6,0x54,0x06,0x16,0x40,0xF0,
            0x6C,0xC2,0x7C,0xF6,0x83,0xBD,0xFD,0x48,0xDB,0x15,0xB8,0x5D,0xCD,0x2B,0x17,0xC6,
            0x56,0xB4,0x76,0x02,0x50,0x68,0x85,0x60,0x59,0xB9,0x80,0x69,0x8E,0xE5,0xB4,0xAE,
            0x43,0x8E,0x63,0x2E,0xDE,0xAC,0x0D,0x47,0xF9,0xED,0xB0,0xEA,0x05,0xBA,0xDB,0x96,
            0x2C,0xD2,0x88,0x05,0x6C,0xF6,0xD6,0x5D,0x50,0x73,0x0F,0x14,0xF2,0x15,0xE8,0x25,
            0x43,0x6A,0x5A,0x63,0x9C,0x50,0x4F,0x5C,0xA3,0x2F,0x39,0x10,0x2D,0x58,0x3A,0x01,
            0x92,0x6A,0xBE,0x26,0x58,0xED,0x94,0x45,0x04,0xB3,0x99,0xB5,0x63,0x67,0x32,0x3E,
            0xF7,0x7A,0x1A,0x33,0xF2,0x7E,0xA0,0x2E,0x5A,0xD3,0xD1,0x32,0x95,0x3D,0x6A,0x71,};
			
const uint8_t std_aes128_ccm_mac_M16_L2_aad0_p256[]  = {
	0x55,0xEA,0x2A,0x8F,0x0A,0x72,0x1F,0x7D,0xFA,0xD4,0xB9,0x77,0xC1,0x0D,0xB3,0x8A};

int test_ccm_openssl_aad_0(const EVP_CIPHER *cipher)
{
    int 			ret = -1;
	unsigned char 	c_tag[16] = { 0 };
	int				src_len = 0;
	unsigned char 	cipher_text[256];
	int				cipher_len = 0;
	unsigned char 	re_plain_text[256];
	int				re_plain_len = 0;

	src_len = 256;

    printf("Encrypt with OpenSSL\n");
	cipher_len = sizeof(cipher_text);
    ret = test_ccm_encrypt(NULL, cipher, (uint8_t *)std_ccm_plain, src_len, NULL, 0, std_ccm_key, std_ccm_nonce, 13, 
							cipher_text, &cipher_len, c_tag, 16);
    if (ret != 0) {
		Log_Error("%s %d: ccm encrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }

	PRINT_BUFFER("cipher", cipher_text, cipher_len);
	PRINT_BUFFER("tag", c_tag, 16);

    printf("Decrypt with OpenSSL\n");
	re_plain_len = src_len;
    ret = test_ccm_decrypt(NULL, cipher, cipher_text, cipher_len, NULL, 0, std_ccm_key, std_ccm_nonce, 13,
							re_plain_text, &re_plain_len, c_tag, 16);
    if (ret != 0) {
		Log_Error("%s %d: ccm decrypt with OpenSSL fail\n", __func__, __LINE__);
		goto err;
    }
	PRINT_BUFFER("re_plain_text", re_plain_text, re_plain_len);

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d\n", __func__, __LINE__, re_plain_len, src_len);
		goto err;
	}
	if (memcmp(re_plain_text, std_ccm_plain, src_len)) {
		Log_Error("%s %d: pt not match\n", __func__, __LINE__);
		goto err;
	}

err:
    return ret;
}


