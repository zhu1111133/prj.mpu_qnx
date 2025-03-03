#include "openssl_engine_test_lib.h"

int test_eddsa_sign(EVP_PKEY *pkey, ENGINE *e, int ph_flag, 
						const unsigned char *context, size_t context_len,
						const unsigned char *message, size_t message_len, 
						unsigned char *signature, size_t *signature_len, int openssl_soft)
{
    int ret = 0;
    EVP_MD_CTX *md_ctx = NULL;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || message == NULL || message_len < 1 || signature_len == NULL) {
		Log_Error("%s %d: input parameters error\n", __func__, __LINE__);
        return -1;
    }

    md_ctx = EVP_MD_CTX_new();
    if (md_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_MD_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
    }

    if (EVP_DigestSignInit(md_ctx, &pkey_ctx, NULL, e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: eddsa sign init 0x%x\n", __func__, __LINE__, ret);
		ret = -3;
		goto err;
    }

	if (!openssl_soft) {
	    if (EVP_PKEY_CTX_set_eddsa_ph_flag(pkey_ctx, ph_flag) != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: eddsa set ph fail 0x%x\n", __func__, __LINE__, ret);
			ret = -4;
			goto err;
	    }

	    if (EVP_PKEY_CTX_set_eddsa_context(pkey_ctx, context, context_len) != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: eddsa set context fail 0x%x\n", __func__, __LINE__, ret);
			ret = -5;
			goto err;
	    }
	}

    if (EVP_DigestSign(md_ctx, signature, signature_len, message, message_len) != 1){
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: eddsa sign fail 0x%x\n", __func__, __LINE__, ret);
		ret = -6;
		goto err;
	}

    ret = 0;

err:
    EVP_MD_CTX_free(md_ctx);
    return ret;
}

int test_eddsa_verify(EVP_PKEY *pkey, ENGINE *e, int ph_flag, 
						const unsigned char *context, size_t context_len,
						const unsigned char *message, size_t message_len, 
						unsigned char *signature, size_t signature_len, int openssl_soft)
{
    int ret = 0;
    EVP_MD_CTX *md_ctx = NULL;
    EVP_PKEY_CTX *pkey_ctx = NULL;

    if (pkey == NULL || message == NULL || message_len == 0 || signature == NULL || signature_len == 0) {
		Log_Error("%s %d: input parameters error\n", __func__, __LINE__);
        return -1;
    }

    md_ctx = EVP_MD_CTX_new();
    if (md_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_MD_CTX_new fail 0x%x\n", __func__, __LINE__, ret);
		return -2;
    }

    if (EVP_DigestVerifyInit(md_ctx, &pkey_ctx, NULL, e, pkey) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: eddsa verify init 0x%x\n", __func__, __LINE__, ret);
		ret = -6;
		goto err;
    }

	if (!openssl_soft) {
	    if (EVP_PKEY_CTX_set_eddsa_ph_flag(pkey_ctx, ph_flag) != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: eddsa set ph falg 0x%x\n", __func__, __LINE__, ret);
			ret = -4;
			goto err;
	    }

	    if (EVP_PKEY_CTX_set_eddsa_context(pkey_ctx, context, context_len) != 1) {
			ERR_print_errors_fp(stderr);
			Log_Error("%s %d: eddsa set context fail 0x%x\n", __func__, __LINE__, ret);
			ret = -5;
			goto err;
	    }
	}

    if (EVP_DigestVerify(md_ctx, signature, signature_len, message, message_len) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: eddsa verify fail 0x%x\n", __func__, __LINE__, ret);
		ret = -7;
		goto err;
    }

    ret = 0;

err:
    EVP_MD_CTX_free(md_ctx);
    return ret;
}

int test_ed25519_std(ENGINE *e)
{
    int ret = 0;
	key_serial_t 	keyid = -1;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};
	const uint8_t	*msg;
	size_t msg_len = 0;
	uint8_t	sig[64];
	size_t sig_len;
	uint8_t	std_sig[64];
	size_t std_sig_len;
	const uint8_t	*context;
	size_t context_len;
	int ph_flag;
	int i;
	uint8_t pem[150];
	int pem_len;

	for (i = 0; i < RFC_8032_7_1_ARRAY_SIZE; i++) {
		msg = rfc_8032_7_1[i].message;
		msg_len = rfc_8032_7_1[i].message_len;
		memcpy(std_sig, rfc_8032_7_1[i].signature, 64);
		std_sig_len = 64;
		context = rfc_8032_7_1[i].context;
		context_len= rfc_8032_7_1[i].context_len;
		ph_flag = rfc_8032_7_1[i].ph_flag;
		sig_len = sizeof(sig);

		if (!msg)
			continue;

		printf("********************************************************************************\n");
		printf("ED25519 ph %d ctx len %ld sign standard test: msg len %ld\n", ph_flag, context_len, msg_len);
		printf("********************************************************************************\n");

		pem_len = sizeof(pem);
		ret = raw_key_to_pem(EVP_PKEY_ED25519, rfc_8032_7_1[i].secret_key, 32, rfc_8032_7_1[i].public_key, 32, pem, &pem_len);
		if (ret != 0) {
			Log_Error("%s %d: convert raw key to pem fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
		}

//		printf("ed25519 private key len %d:\n", pem_len);
//		printf("%s\n", pem);
//		usleep(10000);

		//导入私钥PEM
		keyid = crypto_import_key(TEE_TYPE_ED25519_KEYPAIR, pem, 256, pem_len);
		if (keyid < 0) {
			Log_Error("%s %d: import eddsa priv key fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
		}

		sprintf(key_char, "%ld", keyid);
		Log_Debug("key id %ld, key char %s\n", keyid, key_char);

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

		ret = test_eddsa_sign(pkey, e, ph_flag, context, context_len, msg, msg_len, sig, &sig_len, 0);
		if (ret) {
			Log_Error("%s %d: eddsa decrypt fail\n", __func__, __LINE__);
			ret = -3;
			goto err;
		}

		if ((sig_len != std_sig_len) || (memcmp(std_sig, sig, sig_len) != 0)) {
			Log_Error("%s %d: eddsa plain text check fail %ld, %ld\n", __func__, __LINE__, sig_len, std_sig_len);
			print_buffer("std_sig", std_sig, 64);
			print_buffer("sig", sig, 64);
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
			Log_Error("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
			ret = -2;
			goto err;
		}
		
		ret = test_eddsa_verify(pkey, e, ph_flag, context, context_len, msg, msg_len, sig, sig_len, 0);
		if (!ret) {
			Log_Debug("%s %d: test_eddsa_verify() passed.\n", __func__, __LINE__);
		} else {
			Log_Error("%s %d: test_eddsa_verify() failed.\n", __func__, __LINE__);
			goto err;
		}

		ret = crypto_invalidate_key(keyid);
		if (ret != 0) {
			Log_Error("%s %d: crypto_invalidate_key fail.\n", __func__, __LINE__);
		}
		keyid = -1;

		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

    ret = 0;
    
err:
	
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}
    if (!ret) {
        Log_Debug("test_ed25519_std passed.\n");
    } else {
        Log_Error("test_ed25519_std failed.\n");
    }
	return ret;
}

int test_eddsa_sign_verify_openssl(ENGINE *e, curve_name curve, unsigned char *msg, int msg_len)
{
	int ret = -1;	
    unsigned char signature[114];
    size_t signature_len = sizeof(signature);
	key_serial_t 	priv_keyid = -1;
	key_serial_t 	pub_keyid = -1;
    EVP_PKEY 	*openssl_pkey = NULL;	
    EVP_PKEY 	*engine_pkey = NULL;
	char 		key_char[16] = {0};
	char		*key_buffer = NULL;
	int		key_buffer_len;
	uint32_t	key_bitlen;
	int 		nid;
	uint32_t 	pub_keytype, priv_keytype;

	printf("********************************************************************************\n");
	printf("ED%s sign compare with openssl test: msg len %d\n", curve_string[curve], msg_len);
	printf("********************************************************************************\n");

	if (curve == X_CURVE_25519) {
		nid = EVP_PKEY_ED25519;
		key_bitlen = 256;
		pub_keytype = TEE_TYPE_ED25519_PUBLIC_KEY;
		priv_keytype = TEE_TYPE_ED25519_KEYPAIR;
	} else if (curve == X_CURVE_448) {
		nid = EVP_PKEY_ED448;
		key_bitlen = 456;
		pub_keytype = TEE_TYPE_ED448_PUBLIC_KEY;
		priv_keytype = TEE_TYPE_ED448_KEYPAIR;
	} else {
		Log_Error("unsupported curve %d\n", curve);
		return -1;
	}

	ret = openssl_generate_ecx_pkey_key(nid, &openssl_pkey);
    if (ret) {
		Log_Error("%s %d: openssl_generate_pkey_key fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

	printf("EDDSA Sign with OpenSSL\n");
	signature_len = sizeof(signature);
	ret = test_eddsa_sign(openssl_pkey, NULL, 0, NULL, 0, msg, msg_len, signature, &signature_len, 1);
    if (ret) {
		Log_Error("%s %d: eddsa curve %d sign fail\n", __func__, __LINE__, curve);
		ret = -2;
		goto err;
    }

	if (nid == EVP_PKEY_ED448) {
		key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
		if (key_buffer == NULL) {
			Log_Error("%s %d: read pem key from eddsa pkey key fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
	    }

		//public key导入keymaster
		pub_keyid = crypto_import_key(pub_keytype, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
		if (pub_keyid < 0) {
			Log_Error("%s %d: import eddsa pem key fail\n", __func__, __LINE__);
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

		printf("ED448 Verify with hsm engine\n");
		ret = test_eddsa_verify(engine_pkey, e, 0, NULL, 0, msg, msg_len, signature, signature_len, 0);
	    if (!ret) {
	        Log_Debug("%s %d: test_eddsa_sign_verify_openssl() passed.\n", __func__, __LINE__);
	    } else {
	        Log_Error("%s %d: test_eddsa_sign_verify_openssl() failed.\n", __func__, __LINE__);
			goto err;
	    }

		EVP_PKEY_free(engine_pkey);
		engine_pkey = NULL;
		free(key_buffer);
		key_buffer = NULL;

		key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
		if (key_buffer == NULL) {
			Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
		}

		//private key导入keymaster
		priv_keyid = crypto_import_key(priv_keytype, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
		if (priv_keyid < 0) {
			Log_Error("%s %d: import eddsa pem key fail\n", __func__, __LINE__);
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

		printf("ED448 Sign with hsm engine\n");
		signature_len = sizeof(signature);
		ret = test_eddsa_sign(engine_pkey, e, 0, NULL, 0, msg, msg_len, signature, &signature_len, 0);
		if (ret) {
			Log_Error("%s %d: eddsa curve %d sign fail\n", __func__, __LINE__, curve);
			ret = -5;
			goto err;
		}
	} else {
#ifndef QEMU_ENV
		key_buffer = pkey_public_key_to_pem(openssl_pkey, &key_buffer_len);
		if (key_buffer == NULL) {
			Log_Error("%s %d: read pem key from eddsa pkey key fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
	    }

		//public key导入keymaster
		pub_keyid = crypto_import_key(pub_keytype, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
		if (pub_keyid < 0) {
			Log_Error("%s %d: import eddsa pem key fail\n", __func__, __LINE__);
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

		printf("ED25519 Verify with hsm engine\n");
		ret = test_eddsa_verify(engine_pkey, e, 0, NULL, 0, msg, msg_len, signature, signature_len, 0);
	    if (!ret) {
	        Log_Debug("%s %d: test_eddsa_sign_verify_openssl() passed.\n", __func__, __LINE__);
	    } else {
	        Log_Error("%s %d: test_eddsa_sign_verify_openssl() failed.\n", __func__, __LINE__);
			goto err;
	    }

		EVP_PKEY_free(engine_pkey);
		engine_pkey = NULL;
		free(key_buffer);
		key_buffer = NULL;

		key_buffer = pkey_private_key_to_pem(openssl_pkey, &key_buffer_len);
		if (key_buffer == NULL) {
			Log_Error("%s %d: read pem key from ecdsa pkey key fail\n", __func__, __LINE__);
			ret = -1;
			goto err;
		}

		//private key导入keymaster
		priv_keyid = crypto_import_key(priv_keytype, (uint8_t *)key_buffer, key_bitlen, key_buffer_len);
		if (priv_keyid < 0) {
			Log_Error("%s %d: import eddsa pem key fail\n", __func__, __LINE__);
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

		printf("ED25519 Sign with hsm engine\n");
		signature_len = sizeof(signature);
		ret = test_eddsa_sign(engine_pkey, e, 0, NULL, 0, msg, msg_len, signature, &signature_len, 0);
		if (ret) {
			Log_Error("%s %d: eddsa curve %d sign fail\n", __func__, __LINE__, curve);
			ret = -5;
			goto err;
		} 
#endif
	}

	printf("EDDSA Verify with openssl\n");
	ret = test_eddsa_verify(openssl_pkey, NULL, 0, NULL, 0, msg, msg_len, signature, signature_len, 1);
    if (!ret) {
        Log_Debug("%s %d: test_eddsa_sign_verify_openssl() passed.\n", __func__, __LINE__);
    } else {
        Log_Error("%s %d: test_eddsa_sign_verify_openssl() failed.\n", __func__, __LINE__);
		goto err;
    }

err:
	/* 注销密钥 */
	if (priv_keyid >= 0)
		crypto_invalidate_key(priv_keyid);

	if (pub_keyid >= 0)
		crypto_invalidate_key(pub_keyid);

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

int test_eddsa_sign_verify_gen_test(ENGINE *e, curve_name curve, key_serial_t keyid, int ph_flag, size_t context_len, unsigned char *msg, int msg_len)
{
    unsigned char *signature = NULL;
    size_t signature_len = 0;
    int ret = 0;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};
	unsigned char context[255];
	unsigned char *eddsa_ctx = NULL;

	if (context_len) {
		RAND_bytes(context, sizeof(context));
		eddsa_ctx = context;
	}

	snprintf(key_char, 16, "%ld", keyid);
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

	printf("EDDSA Sign with hsm engine\n");

	ret = test_eddsa_sign(pkey, e, ph_flag, eddsa_ctx, context_len, msg, msg_len, NULL, &signature_len, 0);
    if (ret) {
		Log_Error("%s %d: eddsa get max sign len fail\n", __func__, __LINE__);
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

	ret = test_eddsa_sign(pkey, e, ph_flag, eddsa_ctx, context_len, msg, msg_len, signature, &signature_len, 0);
    if (ret) {
		Log_Error("%s %d: eddsa digest sign fail\n", __func__, __LINE__);
		ret = -5;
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
		ret = -2;
		goto err;
	}

	printf("EDDSA Verify with hsm engine\n");
	
	ret = test_eddsa_verify(pkey, e, ph_flag, eddsa_ctx, context_len, msg, msg_len, signature, signature_len, 0);
    if (ret) {
		Log_Error("%s %d: eddsa digest verify fail\n", __func__, __LINE__);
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
        Log_Debug("test_eddsa_sign_verify_gen() passed.\n");
    } else {
        Log_Error("test_eddsa_sign_verify_gen() failed.\n");
    }

	return ret;
}

int test_eddsa_sign_verify_gen(ENGINE *e, curve_name curve, int ph_flag, size_t context_len, unsigned char *msg, int msg_len)
{
    int ret = 0;
	key_serial_t 	keyid = -1;
	uint32_t 	key_bitlen;
	uint32_t	key_type;

	printf("********************************************************************************\n");
	printf("ED%s sign hsm test: ph %d ctx len %ld msg len %d\n", 
		curve_string[curve], ph_flag, context_len, msg_len);
	printf("********************************************************************************\n");

	if (curve == X_CURVE_25519) {
		key_type = TEE_TYPE_ED25519_KEYPAIR;
		key_bitlen = 25519;
		keyid = 25519;

#ifndef QEMU_ENV
	keyid = crypto_generate_key(key_type, key_bitlen);
#endif

	} else if (curve == X_CURVE_448) {
		key_type = TEE_TYPE_ED448_KEYPAIR;
		key_bitlen = 456;
		keyid = crypto_generate_key(key_type, key_bitlen);
	}

	if (keyid < 0) {
		Log_Error("%s %d: eddsa generate key fail\n", __func__, __LINE__);
		return -1;
    }

    ret = test_eddsa_sign_verify_gen_test(e, curve, keyid, ph_flag, context_len, msg, msg_len);
	
	/* 注销密钥 */
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	return ret;
}

int test_eddsa_sign_verify_gen_bykeyid(ENGINE *e, curve_name curve, key_serial_t keyid, int ph_flag, size_t context_len, unsigned char *msg, int msg_len)
{

	printf("********************************************************************************\n");
	printf("ED%s sign hsm test by keyid: keyid %ld ph %d ctx len %ld msg len %d\n", 
		curve_string[curve], keyid, ph_flag, context_len, msg_len);
	printf("********************************************************************************\n");

	return test_eddsa_sign_verify_gen_test(e, curve, keyid, ph_flag, context_len, msg, msg_len);
}

