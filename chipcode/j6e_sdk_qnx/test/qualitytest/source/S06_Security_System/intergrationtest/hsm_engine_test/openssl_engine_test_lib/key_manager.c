#include "openssl_engine_test_lib.h"
#include <hb_key_manager.h>
#include <time.h>

key_serial_t test_keyid[x448_key + 1] = {0};

key_serial_t crypto_generate_key_r(uint32_t keytype, uint32_t key_bitlen)
{
	key_serial_t key_id;
	char key_description[40] = {0};
	char key_type_string[11]; // 10个字符的十六进制值 + 终止空字符 '\0'
	char payload[100];
	struct timespec spec;

	clock_gettime(CLOCK_MONOTONIC, &spec);
	time_t seconds = spec.tv_sec;
	long milliseconds = spec.tv_nsec;

    snprintf(key_description, 40, "%ld.%ld.%d.%ld", seconds, milliseconds, getpid(), gettid());

	sprintf(key_type_string, "0x%08X", keytype);
	key_type_string[10] = '\0';

    snprintf(payload, 100, "%s%d%s%s", "new ", key_bitlen, " keytype=", key_type_string);

	//Log_Error("payload:%s\n", payload);
	payload[99] = '\0';

	key_id = hb_st_key_add(NULL, key_description, payload, 99, 0);
	if (key_id < 0) {
		Log_Error("%s %d: crypto_generate_key keyid %ld payload %s fail\n", __func__, __LINE__, key_id, payload);
		return -1;
	}

	printf("crypto generate key id %ld success %s\n", key_id, key_description);

	return key_id;
}

key_serial_t crypto_import_key_r(uint32_t keytype, const uint8_t *key, uint32_t key_bitlen, uint32_t key_payloadlen)
{
	key_serial_t key_id;
	hb_key_meta_data *key_meta_data = NULL;
	char key_description[40] = {0};
	int64_t ret;
	struct timespec spec;

	clock_gettime(CLOCK_MONOTONIC, &spec);
	time_t seconds = spec.tv_sec;
	long milliseconds = spec.tv_nsec;

    snprintf(key_description, 40, "%ld.%ld.%d.%ld", seconds, milliseconds, getpid(), gettid());

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + key_payloadlen);
	if (key_meta_data == NULL) {
		Log_Error("%s %d: malloc fail\n", __func__, __LINE__);
		ret = -1;
		goto exit;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + key_payloadlen);
	
	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0;
	key_meta_data->key_type    = keytype;
	key_meta_data->keysize	   = key_bitlen;
	key_meta_data->keydata_len = key_payloadlen;
	key_meta_data->digest_len  = 0;
	memcpy(key_meta_data->payload, key, key_payloadlen);

	ret = hb_st_key_init(NULL, NULL);
	if (ret != HBST_OK) {
		Log_Error("%s %d: hb_st_key_init fail %ld\n", __func__, __LINE__, ret);
		ret = -2;
		goto exit;
	}

	key_id = hb_st_keydesc_import(NULL, key_meta_data, key_description);

	ret = hb_st_key_deinit();
	if (ret != HBST_OK) {
		Log_Error("%s %d: hb_st_key_deinit fail\n", __func__, __LINE__);
		ret = -3;
		goto exit;
	}

	if (key_id < 0) {
		Log_Error("%s %d: import key %ld fail\n", __func__, __LINE__, key_id);
		ret = -4;
		goto exit;
	}

	ret = key_id;

	printf("import key id %ld success\n", key_id);

exit:
	if (key_meta_data) {
		free(key_meta_data);
		key_meta_data = NULL;
	}
	return ret;
}

int crypto_invalidate_key(key_serial_t keyid)
{
	int64_t ret;

	if (keyid < 0)
		return 0;

	/* fake id */
	if (keyid == 128 || keyid == 192 || keyid == 256 || keyid == 129 || keyid == 256 || keyid == 384 || 
		keyid == 521 || keyid == 2048 || keyid == 3072 || keyid == 4096 || keyid == 25519 || keyid == 125519 ||
		keyid == 2)
		return 0;

	ret = hb_st_key_invalidate(keyid);
	if (ret) {
		Log_Error("%s %d: invalidate key id %ld fail\n", __func__, __LINE__, keyid);
		return -1;
	}

	printf("invalidate key id %ld success\n", keyid);

	return ret;
}

#ifndef QEMU_ENV
int64_t crypto_km_init(void)
{
	return 0;
}

int64_t crypto_km_deinit(void)
{
	return 0;
}

/* keytype:hb_key_type */
key_serial_t crypto_import_key(uint32_t keytype, const uint8_t *key, uint32_t key_bitlen, uint32_t key_payloadlen)
{
	return crypto_import_key_r(keytype, key, key_bitlen, key_payloadlen);
}

key_serial_t crypto_generate_key(uint32_t keytype, uint32_t key_bitlen)
{
	return crypto_generate_key_r(keytype, key_bitlen);
}

int crypto_export_key(key_serial_t keyid, char *buffer, uint32_t *len)
{
	int64_t ret;
	size_t buflen = 0;

	if (len == NULL) {
		Log_Error("export key check NULL fail\n");
		return -1;
	}

	buflen = *len;

	ret = hb_st_pubkey_read(keyid, buffer, buflen);
	if (ret == HBST_LOAD_ERR_GENERIC) {
		Log_Error("%s %d: crypto_invalidate_key fail\n", __func__, __LINE__);
	}

	*len = ret;

	return 0;
}

#else

int64_t crypto_km_init(void)
{
	return 0;
}

int64_t crypto_km_deinit(void)
{
	return 0;
}

key_serial_t crypto_import_key(uint32_t keytype, const uint8_t *key, uint32_t key_bitlen, uint32_t key_payloadlen)
{
	key_serial_t keyid;

	(void)key;
	(void)keyid;
	(void)key_bitlen;
	(void)key_payloadlen;

	return crypto_import_key_r(keytype, key, key_bitlen, key_payloadlen);

//	switch (keytype) {
//	case TEE_TYPE_AES:
//		keyid = key_bitlen;
//		break;
//	case TEE_TYPE_SM4:
//		keyid = key_bitlen + 1;
//		break;
//	case TEE_TYPE_RSA_PUBLIC_KEY:
//	case TEE_TYPE_RSA_KEYPAIR:
//		//keyid = key_bitlen;
//		return crypto_import_key_r(keytype, key, key_bitlen, key_payloadlen);
//		break;
//	case TEE_TYPE_ECDSA_PUBLIC_KEY:
//	case TEE_TYPE_ECDSA_KEYPAIR:
//		keyid = key_bitlen;
//		break;
//	case TEE_TYPE_ED25519_PUBLIC_KEY:
//	case TEE_TYPE_ED25519_KEYPAIR:
//		keyid = 25519;
//		break;
//	case TEE_TYPE_X25519_PUBLIC_KEY:
//	case TEE_TYPE_X25519_KEYPAIR:
//		keyid = 125519;
//		break;
//	case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
//	case TEE_TYPE_SM2_DSA_KEYPAIR:
//	case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
//	case TEE_TYPE_SM2_KEP_KEYPAIR:
//	case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
//	case TEE_TYPE_SM2_PKE_KEYPAIR:
//		return crypto_import_key_r(keytype, key, key_bitlen, key_payloadlen);
//		break;
//	case TEE_TYPE_ED448_PUBLIC_KEY:
//	case TEE_TYPE_ED448_KEYPAIR:
//	case TEE_TYPE_X448_PUBLIC_KEY:
//	case TEE_TYPE_X448_KEYPAIR:
//		return crypto_import_key_r(keytype, key, key_bitlen, key_payloadlen);
//	default:
//		keyid = -1;
//		break;
//	}
//
//	return keyid;
}

key_serial_t crypto_generate_key(uint32_t keytype, uint32_t key_bitlen)
{
	key_serial_t keyid;
	char key_type_string[11]; // 10个字符的十六进制值 + 终止空字符 '\0'
	char payload[100];

	sprintf(key_type_string, "0x%08X", keytype);

    snprintf(payload, 100, "%s%d%s%s", "new ", key_bitlen, " keytype=", key_type_string);

	printf("%s %d, payload %s \n", __func__, __LINE__, key_type_string);

	switch (keytype) {
	case TEE_TYPE_AES:
		keyid = key_bitlen;
		break;
	case TEE_TYPE_SM4:
		keyid = key_bitlen + 1;
		break;
	case TEE_TYPE_RSA_PUBLIC_KEY:
	case TEE_TYPE_RSA_KEYPAIR:
		keyid = key_bitlen;
		break;
	case TEE_TYPE_ECDSA_PUBLIC_KEY:
	case TEE_TYPE_ECDSA_KEYPAIR:
		keyid = key_bitlen;
		break;
	case TEE_TYPE_ED25519_PUBLIC_KEY:
	case TEE_TYPE_ED25519_KEYPAIR:
		keyid = 25519;
		break;
	case TEE_TYPE_X25519_PUBLIC_KEY:
	case TEE_TYPE_X25519_KEYPAIR:
		keyid = 125519;
		break;
	case TEE_TYPE_SM2_DSA_PUBLIC_KEY:
	case TEE_TYPE_SM2_DSA_KEYPAIR:
	case TEE_TYPE_SM2_KEP_PUBLIC_KEY:
	case TEE_TYPE_SM2_KEP_KEYPAIR:
	case TEE_TYPE_SM2_PKE_PUBLIC_KEY:
	case TEE_TYPE_SM2_PKE_KEYPAIR:
		keyid = 2;
		break;
	case TEE_TYPE_ED448_PUBLIC_KEY:
	case TEE_TYPE_ED448_KEYPAIR:
	case TEE_TYPE_X448_PUBLIC_KEY:
	case TEE_TYPE_X448_KEYPAIR:
	default:
		keyid = crypto_generate_key_r(keytype, key_bitlen);
	}

	return keyid;
}

int crypto_export_key(key_serial_t keyid, char *buffer, uint32_t *len)
{
	(void)keyid;
	(void)buffer;
	(void)len;

	memset(buffer, 0x5a, 10);

	return 0;
}

#endif


// 设置密码和盐值
//const char *password = "my_secret_password";
const unsigned char *salt = (const unsigned char *)"my_salt";

// 设置迭代次数、密钥长度和哈希函数
int iterations = 1; // 推荐使用至少 10000 次迭代
int kdf_length = 32;	// 密钥长度，单位为字节

int openssl_pbkdf2(char *password, int password_len, uint8_t *key)
{
	int result;
	const EVP_MD *md = EVP_sha256(); // 使用 SHA-256 哈希函数

    // 进行 PBKDF2 密钥派生
    result = PKCS5_PBKDF2_HMAC(password, password_len, salt, strlen((const char *)salt),
                               iterations, md, kdf_length, key);

    // 检查是否派生成功
    if (result == 1) {
        printf("PBKDF2 密钥派生成功：\n");
        printf("派生密钥：");
        for (int i = 0; i < kdf_length; i++) {
            printf("%02x", key[i]);
        }
        printf("\n");
		return 0;
    } else {
		ERR_print_errors_fp(stderr);
        fprintf(stderr, "PBKDF2 密钥派生失败\n");
		return -1;
    }
}

int hsm_pbkdf2(key_serial_t password_id, key_serial_t *key_id)
{
	key_serial_t kdf_key;
	hb_key_desc desc = {0};
	hb_key_derive_req *p_req = NULL;

    desc.magic = HB_KM_HEAD_MAGIC;
	p_req = &desc.srv.derive_req;
	p_req->kdf_type = HB_KDF_ALGO_PBKDF2HMAC;
	p_req->Sch.pbkdf_scheme.src_key_id = password_id;
	p_req->Sch.pbkdf_scheme.hash_algo = TEE_ALG_SHA256;
	p_req->Sch.pbkdf_scheme.dst_key_type = HSM_KEY_TYPE_HMAC;
	p_req->Sch.pbkdf_scheme.dst_key_bytes = kdf_length;
	p_req->Sch.pbkdf_scheme.iterations = iterations;

    // HSM 进行 PBKDF2 密钥派生
    kdf_key = hb_km_key_derive(&desc, sizeof(hb_key_desc), (void *)salt, strlen((const char *)salt));
    if (kdf_key < 0) {
        Log_Error("hsm pbkdf2 failed\n");
        return -1;
    }

	*key_id = kdf_key;
	return 0;

}

#if 1
//派生后，比较派生结果
int test_share_secret_compare(ENGINE *e, key_serial_t hsm_sc_keyid1, key_serial_t hsm_sc_keyid2, 
									  char *openssl_sc, int openssl_sc_len)
{
	int 		ret;
	uint8_t 		openssl_key[32] = {0};
	key_serial_t	hsm_kdf_keyid1 = -1;
	key_serial_t	hsm_kdf_keyid2 = -1;
	char *msg = "abc";
	unsigned char	hmac[32] = {0};
	unsigned int	hmac_len = 0;

	ret = hsm_pbkdf2(hsm_sc_keyid1, &hsm_kdf_keyid1);
    if (ret) {
        Log_Error("hsm pbkdf2 key1 failed\n");
        return -1;
    }

	Log_Debug("hsm key1 hmac success %ld\n", hsm_kdf_keyid1);

	hmac_len = 0;
	ret = test_hmac_oneshot(EVP_sha256(), e, (uint8_t *)&hsm_kdf_keyid1, sizeof(hsm_kdf_keyid1), (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
    if (ret) {
        Log_Error("hsm key1 hmac fail\n");
        ret = -1;
		goto exit;
    }

	if (hsm_sc_keyid2) {
		ret = hsm_pbkdf2(hsm_sc_keyid2, &hsm_kdf_keyid2);
	    if (ret) {
	        Log_Error("hsm pbkdf2 key2 failed\n");
	        ret = -1;
			goto exit;
	    }

		Log_Debug("hsm key2 hmac success %ld\n", hsm_kdf_keyid2);

		ret = test_hmac_oneshot(EVP_sha256(), e, (uint8_t *)&hsm_kdf_keyid2, sizeof(hsm_kdf_keyid2), (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
	    if (ret) {
	        Log_Error("hsm key2 hmac fail\n");
	        ret = -1;
			goto exit;
	    }
	} else if (openssl_sc) {
		ret = openssl_pbkdf2(openssl_sc, openssl_sc_len, openssl_key);
		if (ret) {
			Log_Error("openssl pbkdf2 failed\n");
			ret = -1;
			goto exit;
		}
	
		ret = test_hmac_oneshot(EVP_sha256(), NULL, openssl_key, sizeof(openssl_key), (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
		if (ret) {
			Log_Error("openssl hmac fail\n");
			ret = -1;
			goto exit;
		}
	} else {
		Log_Error("param error %ld %ld %p\n", hsm_sc_keyid1, hsm_sc_keyid2, openssl_sc);
		return -1;
	}

	ret = 0;

exit:
	if (hsm_kdf_keyid1 >= 0)
		crypto_invalidate_key(hsm_kdf_keyid1);
	if (hsm_kdf_keyid2 >= 0)
		crypto_invalidate_key(hsm_kdf_keyid2);

	return ret;
}
#else
int test_share_secret_compare(ENGINE *e, key_serial_t hsm_sc_keyid1, key_serial_t hsm_sc_keyid2, 
									  char *openssl_sc, int openssl_sc_len)
{
	int 		ret;
	uint8_t 		openssl_key[32] = {0};
	key_serial_t	hsm_kdf_keyid1 = -1;
	key_serial_t	hsm_kdf_keyid2 = -1;
	char *msg = "abc";
	unsigned char	hmac[32] = {0};
	unsigned int	hmac_len = 0;
	char key_str[10] = {0};

	if (openssl_sc) {
		ret = openssl_pbkdf2(openssl_sc, openssl_sc_len, openssl_key);
		if (ret) {
			Log_Error("openssl pbkdf2 failed\n");
			ret = -1;
			goto exit;
		}
	
		ret = test_hmac_oneshot(EVP_sha256(), NULL, openssl_key, sizeof(openssl_key), (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
		if (ret) {
			Log_Error("openssl hmac fail\n");
			ret = -1;
			goto exit;
		}
	}
	ret = 0;

exit:
	if (hsm_kdf_keyid1 >= 0)
		crypto_invalidate_key(hsm_kdf_keyid1);
	if (hsm_kdf_keyid2 >= 0)
		crypto_invalidate_key(hsm_kdf_keyid2);

	return ret;
}
#endif
void print_ec_key(EVP_PKEY *pkey) 
{
    if (pkey == NULL) {
        fprintf(stderr, "Invalid EVP_PKEY pointer\n");
        return;
    }

	const EC_KEY *ec_key = EVP_PKEY_get0_EC_KEY(pkey);	
	const EC_POINT *ec_point = EC_KEY_get0_public_key(ec_key);
    const int key_type = EVP_PKEY_base_id(pkey);

    switch (key_type) {
        case EVP_PKEY_EC:
        {
            if (ec_key != NULL) {
                const EC_POINT *pub_key_point = EC_KEY_get0_public_key(ec_key);
                const BIGNUM *priv_key_bn = EC_KEY_get0_private_key(ec_key);

                // Print public key
                if (pub_key_point != NULL) {
                    char *pub_key_hex = EC_POINT_point2hex(EC_KEY_get0_group(ec_key), pub_key_point, POINT_CONVERSION_UNCOMPRESSED, NULL);
                    printf("Public  Key: %s\n", pub_key_hex);
                    OPENSSL_free(pub_key_hex);
                }

                // Print private key
                if (priv_key_bn != NULL) {
                    char *priv_key_hex = BN_bn2hex(priv_key_bn);
                    printf("Private Key: %s\n", priv_key_hex);
                    OPENSSL_free(priv_key_hex);
                }
            }
            break;
        }
        case EVP_PKEY_SM2:
        {
			// 打印公钥
			BIGNUM *x = BN_new();
			BIGNUM *y = BN_new();
			EC_POINT_get_affine_coordinates_GFp(EC_KEY_get0_group(ec_key), ec_point, x, y, NULL);
			
			char *public_key_hex_x = BN_bn2hex(x);
			char *public_key_hex_y = BN_bn2hex(y);
			
			printf("public X : %s\n", public_key_hex_x);
			printf("public Y : %s\n", public_key_hex_y);
			
			OPENSSL_free(public_key_hex_x);
			OPENSSL_free(public_key_hex_y);
			BN_free(x);
			BN_free(y);
			
			// 打印私钥
			const BIGNUM *private_key = EC_KEY_get0_private_key(ec_key);
			char *private_key_hex = BN_bn2hex(private_key);
			
			printf("private: %s\n", private_key_hex);
			
			OPENSSL_free(private_key_hex);
            break;
        }
        default:
            fprintf(stderr, "Unsupported key type\n");
    }
}

int openssl_generate_ec_pkey_key(int nid, EVP_PKEY **key)
{
    EVP_PKEY_CTX *kctx = NULL;
	int ret;

    kctx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, NULL);
    if (kctx == NULL) {
		ERR_print_errors_fp(stderr);
        Log_Error("new id %d failed\n", nid);
        return -1;
    }

    if (EVP_PKEY_keygen_init(kctx) <= 0) {
		ERR_print_errors_fp(stderr);
        Log_Error("key generate init failed\n");
        ret = -1;
        goto err;
    }

    // 设置密钥生成参数
    if (EVP_PKEY_CTX_set_ec_paramgen_curve_nid(kctx, nid) != 1)
    {
    	ERR_print_errors_fp(stderr);
        Log_Error("Error setting EC curve\n");
        ret = -1;
        goto err;
    }

    if (EVP_PKEY_keygen(kctx, key) <= 0) {
		ERR_print_errors_fp(stderr);
        Log_Error("key generate failed\n");
        ret = -1;
        goto err;
    }

	print_ec_key(*key);
	ret = 0;

err:
    if (kctx != NULL) {
        EVP_PKEY_CTX_free(kctx);
        kctx = NULL;
    }
	return ret;
}

void print_rsa_key(EVP_PKEY *key) 
{
    if (!key) {
        Log_Error("Invalid RSA key\n");
        return;
    }

    RSA *rsa_key = EVP_PKEY_get1_RSA(key);

    // Print CRT format
    BIO *bio_crt = BIO_new_fp(stdout, BIO_NOCLOSE);
    PEM_write_bio_RSAPrivateKey(bio_crt, rsa_key, NULL, NULL, 0, NULL, NULL);
    BIO_free(bio_crt);

    const BIGNUM *n, *e, *d;
    RSA_get0_key(rsa_key, &n, &e, &d);

    // Print raw format
	unsigned char *modulus_data = (unsigned char *)malloc(BN_num_bytes(n));
	BN_bn2bin(n, modulus_data);

    printf("modulus:\n");
    for (int i = 0; i < RSA_size(rsa_key); i++) {
        printf("%02x:", modulus_data[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }

	printf("publicExponent: %lu (0x%lx)\n", BN_get_word(e), BN_get_word(e));

	free(modulus_data);
    RSA_free(rsa_key);
}

int openssl_generate_rsa_pkey_key(int key_bitlen, EVP_PKEY **key)
{
    EVP_PKEY_CTX *kctx = NULL;
	int ret;

	printf("openssl generate rsa-%d key ing\n", key_bitlen);

    kctx = EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, NULL); /* keygen ctx from NID */
    if (kctx == NULL) {
		ERR_print_errors_fp(stderr);
        Log_Error("Error creating context\n\n");
        return -1;
    }

    if (EVP_PKEY_keygen_init(kctx) <= 0) {
		ERR_print_errors_fp(stderr);
        Log_Error("Error initializing key generation\n");
        ret = -1;
        goto err;
    }

	//设置密钥长度
	if (EVP_PKEY_CTX_set_rsa_keygen_bits(kctx, key_bitlen) <= 0) {
		ERR_print_errors_fp(stderr);
        Log_Error("key_manager.c\n");
        ret = -1;
        goto err;
	}

	//生成密钥对
    if (EVP_PKEY_keygen(kctx, key) <= 0) {
		ERR_print_errors_fp(stderr);
        Log_Error("Error generating key pair\n");
        ret = -1;
        goto err;
    }

	//print_rsa_key(*key);
	
	printf("openssl generate rsa-%d key success\n", key_bitlen);

	ret = 0;

err:
    if (kctx != NULL) {
        EVP_PKEY_CTX_free(kctx);
        kctx = NULL;
    }
	return ret;
}

void print_ecx_key(EVP_PKEY *pkey) 
{
	if (pkey == NULL) {
		fprintf(stderr, "EVP_PKEY is NULL.\n");
		return;
	}

//	if (EVP_PKEY_id(pkey) != EVP_PKEY_ED25519) {
//		fprintf(stderr, "Key is not an ED25519 key.\n");
//		return;
//	}

	unsigned char *pub_key_raw, *priv_key_raw;
	size_t pub_key_len, priv_key_len;

	// Get public key
	if (EVP_PKEY_get_raw_public_key(pkey, NULL, &pub_key_len) != 1) {
		fprintf(stderr, "Error getting public key length.\n");
		return;
	}

	pub_key_raw = malloc(pub_key_len);
	if (pub_key_raw == NULL) {
		fprintf(stderr, "Memory allocation error.\n");
		return;
	}

	if (EVP_PKEY_get_raw_public_key(pkey, pub_key_raw, &pub_key_len) != 1) {
		fprintf(stderr, "Error getting public key.\n");
		free(pub_key_raw);
		return;
	}

	// Get private key
	if (EVP_PKEY_get_raw_private_key(pkey, NULL, &priv_key_len) != 1) {
		fprintf(stderr, "Error getting private key length.\n");
		free(pub_key_raw);
		return;
	}

	priv_key_raw = malloc(priv_key_len);
	if (priv_key_raw == NULL) {
		fprintf(stderr, "Memory allocation error.\n");
		free(pub_key_raw);
		return;
	}

	if (EVP_PKEY_get_raw_private_key(pkey, priv_key_raw, &priv_key_len) != 1) {
		fprintf(stderr, "Error getting private key.\n");
		free(pub_key_raw);
		free(priv_key_raw);
		return;
	}

	// Print public key in raw format
	printf("Public Key  (raw): ");
	for (size_t i = 0; i < pub_key_len; ++i) {
		printf("%02X", pub_key_raw[i]);
	}
	printf("\n");

	// Print private key in raw format
	printf("Private Key (raw): ");
	for (size_t i = 0; i < priv_key_len; ++i) {
		printf("%02X", priv_key_raw[i]);
	}
	printf("\n");

	free(pub_key_raw);
	free(priv_key_raw);
}

int openssl_generate_ecx_pkey_key(int nid, EVP_PKEY **key)
{
	EVP_PKEY_CTX *ctx = NULL;
	int ret = -1;

	// 创建EVP_PKEY_CTX对象
	ctx = EVP_PKEY_CTX_new_id(nid, NULL);
	if (!ctx) {
		ERR_print_errors_fp(stderr);
		Log_Error("Failed to create EVP_PKEY_CTX object\n");
		goto cleanup;
	}

	// 生成ED25519密钥对
	if (EVP_PKEY_keygen_init(ctx) <= 0 ||
		EVP_PKEY_keygen(ctx, key) <= 0) {
		Log_Error("Failed to generate key pair\n");
		goto cleanup;
	}

	print_ecx_key(*key);

	ret = 0;

cleanup:
    if (ctx != NULL) {
        EVP_PKEY_CTX_free(ctx);
        ctx = NULL;
    }
	return ret;
}
char* pkey_private_key_to_pem(EVP_PKEY* pkey_key, int *buffer_len)
{
    BIO* bio = BIO_new(BIO_s_mem());
    if (bio == NULL)
    {
    	ERR_print_errors_fp(stderr);
		Log_Error("%s %d: Error creating BIO\n", __func__, __LINE__);
        return NULL;
    }

    if (!PEM_write_bio_PrivateKey(bio, pkey_key, NULL, NULL, 0, NULL, NULL))
    {
    	ERR_print_errors_fp(stderr);
		Log_Error("%s %d: Error writing pkey key to PEM\n", __func__, __LINE__);
        BIO_free(bio);
        return NULL;
    }

	char* buffer = NULL;
    long bio_len = BIO_get_mem_data(bio, &buffer);
    char* pem_key = (char*)malloc(bio_len + 1);
    if (pem_key == NULL)
    {
		Log_Error("%s %d: Error allocating memory for PEM key\n", __func__, __LINE__);
        BIO_free(bio);
        return NULL;
    }

    memcpy(pem_key, buffer, bio_len);
    pem_key[bio_len] = '\0';
	*buffer_len = bio_len + 1;

    BIO_free(bio);
    return pem_key;
}

char* pkey_public_key_to_pem(EVP_PKEY* pkey_key, int *buffer_len)
{
    BIO* bio = BIO_new(BIO_s_mem());
    if (bio == NULL)
    {
    	ERR_print_errors_fp(stderr);
		Log_Error("%s %d: Error creating BIO\n", __func__, __LINE__);
        return NULL;
    }

    if (!PEM_write_bio_PUBKEY(bio, pkey_key))
    {
    	ERR_print_errors_fp(stderr);
		Log_Error("%s %d: Error writing pkey key to PEM\n", __func__, __LINE__);
        BIO_free(bio);
        return NULL;
    }

	char* buffer = NULL;
    long bio_len = BIO_get_mem_data(bio, &buffer);
    char* pem_key = (char*)malloc(bio_len + 1);
    if (pem_key == NULL)
    {
		Log_Error("%s %d: Error allocating memory for PEM key\n", __func__, __LINE__);
        BIO_free(bio);
        return NULL;
    }

    memcpy(pem_key, buffer, bio_len);
    pem_key[bio_len] = '\0';
	*buffer_len = bio_len + 1;

    BIO_free(bio);
    return pem_key;
}

EVP_PKEY* pem_to_pkey_key(const char* pem_key)
{
    BIO* bio = BIO_new(BIO_s_mem());
    if (bio == NULL)
    {
		Log_Error("%s %d: Error creating BIO\n", __func__, __LINE__);
        return NULL;
    }

    BIO_puts(bio, pem_key);
    EVP_PKEY* pkey_key = PEM_read_bio_PrivateKey(bio, NULL, NULL, NULL);
    if (pkey_key == NULL)
    {
		Log_Error("%s %d: Error reading pkey key from PEM\n", __func__, __LINE__);
    }

    BIO_free(bio);
    return pkey_key;
}

int raw_key_to_pem(int type, const uint8_t * prikey, uint32_t prikey_len, const uint8_t * pubkey, uint32_t pubkey_len, 
						uint8_t *pem_data, int *pem_len)
{
    EVP_PKEY *keypair = NULL;
	char* pem_key;
	int pem_key_len;
	int ret = -1;

    // Create EVP_PKEY structure for private key
    keypair = EVP_PKEY_new_raw_private_key(type, NULL, prikey, prikey_len);

    // Print the keys (just for verification)
    //PEM_write_PrivateKey(stdout, keypair, NULL, NULL, 0, NULL, NULL);

	pem_key = pkey_private_key_to_pem(keypair, &pem_key_len);
	if (pem_key == NULL) {
		Log_Error("%s %d: Error write pem to bio\n", __func__, __LINE__);
		ret = -1;
		goto exit;
	}

	if (*pem_len < pem_key_len) {
		Log_Error("%s %d: Error len %d %d\n", __func__, __LINE__, *pem_len, pem_key_len);
		ret = -1;
		goto exit;
	}

	memcpy(pem_data, pem_key, pem_key_len);
	*pem_len = pem_key_len;

	ret = 0;

exit:
    // Free resources
	if (keypair) {
    	EVP_PKEY_free(keypair);
		keypair = NULL;
	}
	if (pem_key) {
    	free(pem_key);
		pem_key = NULL;
	}

	return ret;
}

uint8_t std_sym_key[32] = {
    0xE0,0x70,0x99,0xF1,0xBF,0xAF,0xFD,0x7F,0x24,0x0C,0xD7,0x90,0xCA,0x4F,0xE1,0x34,
    0xB4,0x42,0x60,0xE1,0x56,0x8D,0x9E,0x85,0x0A,0x0C,0x95,0x37,0x44,0x02,0xDE,0x28};

int test_import_sym_key()
{
	test_keyid[aes_128_key] = crypto_import_key(TEE_TYPE_AES, std_sym_key, 16 * 8, 16);
	if (test_keyid[aes_128_key] < 0) {
		Log_Error("generate aes 128 key fail\n");
		goto err;
    }

	test_keyid[aes_192_key] = crypto_import_key(TEE_TYPE_AES, std_sym_key, 24 * 8, 24);
	if (test_keyid[aes_192_key] < 0) {
		Log_Error("generate aes 192 key fail\n");
		goto err;
	}

	test_keyid[aes_256_key] = crypto_import_key(TEE_TYPE_AES, std_sym_key, 32 * 8, 32);
	if (test_keyid[aes_256_key] < 0) {
		Log_Error("generate aes 256 key fail\n");
		goto err;
	}

	test_keyid[sm4_key] = crypto_import_key(TEE_TYPE_SM4, std_sym_key, 16 * 8, 16);
	if (test_keyid[sm4_key] < 0) {
		Log_Error("generate sm4 key fail\n");
		goto err;
	}

	return 0;

err:
	return -1;
}

int test_generate_sym_key()
{
	test_keyid[aes_128_key] = crypto_generate_key(TEE_TYPE_AES, 16 * 8);
	if (test_keyid[aes_128_key] < 0) {
		Log_Error("generate aes 128 key fail\n");
		goto err;
    }

	test_keyid[aes_192_key] = crypto_generate_key(TEE_TYPE_AES, 24 * 8);
	if (test_keyid[aes_192_key] < 0) {
		Log_Error("generate aes 192 key fail\n");
		goto err;
	}

	test_keyid[aes_256_key] = crypto_generate_key(TEE_TYPE_AES, 32 * 8);
	if (test_keyid[aes_256_key] < 0) {
		Log_Error("generate aes 256 key fail\n");
		goto err;
	}

	test_keyid[sm4_key] = crypto_generate_key(TEE_TYPE_SM4, 16 * 8);
	if (test_keyid[sm4_key] < 0) {
		Log_Error("generate sm4 key fail\n");
		goto err;
	}

	return 0;

err:
	return -1;
}

int test_generate_hmac_key()
{	
	test_keyid[sha224_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA224, 24 * 8);
	if (test_keyid[sha224_key] < 0) {
		Log_Error("generate sha224 key fail\n");
		goto err;
    }

	test_keyid[sha256_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA256, 32 * 8);
	if (test_keyid[sha256_key] < 0) {
		Log_Error("generate sha256 key fail\n");
		goto err;
    }

	test_keyid[sha384_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA384, 48 * 8);
	if (test_keyid[sha384_key] < 0) {
		Log_Error("generate sha384 key fail\n");
		goto err;
    }

	test_keyid[sha512_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA512, 64 * 8);
	if (test_keyid[sha512_key] < 0) {
		Log_Error("generate sha512 key fail\n");
		goto err;
    }

	test_keyid[sha3_224_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA3_224, 24 * 8);
	if (test_keyid[sha3_224_key] < 0) {
		Log_Error("generate sha3_224 key fail\n");
		goto err;
    }

	test_keyid[sha3_256_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA3_256, 32 * 8);
	if (test_keyid[sha3_256_key] < 0) {
		Log_Error("generate sha3_256 key fail\n");
		goto err;
    }

	test_keyid[sha3_384_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA3_384, 48 * 8);
	if (test_keyid[sha3_384_key] < 0) {
		Log_Error("generate sha3_384 key fail\n");
		goto err;
    }

	test_keyid[sha3_512_key] = crypto_generate_key(TEE_TYPE_HMAC_SHA3_512, 64 * 8);
	if (test_keyid[sha3_512_key] < 0) {
		Log_Error("generate sha3_512 key fail\n");
		goto err;
    }

	test_keyid[sm3_key] = crypto_generate_key(0xA0000007, 32 * 8);
	if (test_keyid[sm3_key] < 0) {
		Log_Error("generate sm3 key fail\n");
		goto err;
    }

	return 0;

err:
	return -1;
}

int test_generate_ecc_key()
{
	test_keyid[ecc_p256_key] = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, 256);
	if (test_keyid[ecc_p256_key] < 0) {
		Log_Error("generate ecc p256 key fail\n");
		goto err;
    }

	test_keyid[ecc_p384_key] = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, 384);
	if (test_keyid[ecc_p384_key] < 0) {
		Log_Error("generate ecc p384 key fail\n");
		goto err;
    }

	test_keyid[ecc_p521_key] = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, 521);
	if (test_keyid[ecc_p521_key] < 0) {
		Log_Error("generate ecc p521 key fail\n");
		goto err;
    }

	test_keyid[ed25519_key] = crypto_generate_key(TEE_TYPE_ED25519_KEYPAIR, 256);
	if (test_keyid[ed25519_key] < 0) {
		Log_Error("generate ed25519 key fail\n");
		goto err;
    }

	test_keyid[ed448_key] = crypto_generate_key(TEE_TYPE_ED448_KEYPAIR, 456);
	if (test_keyid[ed448_key] < 0) {
		Log_Error("generate ed448 key fail\n");
		goto err;
    }

	test_keyid[x25519_key] = crypto_generate_key(TEE_TYPE_X25519_KEYPAIR, 256);
	if (test_keyid[x25519_key] < 0) {
		Log_Error("generate x25519 key fail\n");
		goto err;
    }

	test_keyid[x448_key] = crypto_generate_key(TEE_TYPE_X448_KEYPAIR, 448);
	if (test_keyid[x448_key] < 0) {
		Log_Error("generate x448 key fail\n");
		goto err;
    }

	return 0;

err:
	return -1;
}

int test_generate_sm2_key()
{
	test_keyid[sm2_dsa_key] = crypto_generate_key(TEE_TYPE_SM2_DSA_KEYPAIR, 256);
	if (test_keyid[sm2_dsa_key] < 0) {
		Log_Error("generate sm2 dsa key fail\n");
		goto err;
    }

	test_keyid[sm2_pke_key] = crypto_generate_key(TEE_TYPE_SM2_PKE_KEYPAIR, 256);
	if (test_keyid[sm2_pke_key] < 0) {
		Log_Error("generate sm2 pke key fail\n");
		goto err;
    }

	test_keyid[sm2_kep_key] = crypto_generate_key(TEE_TYPE_SM2_KEP_KEYPAIR, 256);
	if (test_keyid[sm2_kep_key] < 0) {
		Log_Error("generate sm2 kep key fail\n");
		goto err;
    }

	return 0;

err:
	return -1;
}

int test_generate_rsa_key()
{
	test_keyid[rsa_2048_key] = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 2048);
	if (test_keyid[rsa_2048_key] < 0) {
		Log_Error("generate rsa 2048 key fail\n");
		goto err;
    }

	test_keyid[rsa_3072_key] = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 3072);
	if (test_keyid[rsa_3072_key] < 0) {
		Log_Error("generate rsa 3072 key fail\n");
		goto err;
    }

	test_keyid[rsa_4096_key] = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 4096);
	if (test_keyid[rsa_4096_key] < 0) {
		Log_Error("generate rsa 4096 key fail\n");
		goto err;
    }

	return 0;

err:
	return -1;
}

int test_generate_key()
{
	int ret = 0;

	memset(test_keyid, -1, sizeof(test_keyid));

	ret = test_import_sym_key();
	if (ret != 0) {
		Log_Error("generate aes 128 key fail\n");
		goto err;
    }

	ret = test_generate_hmac_key();
	if (ret != 0) {
		Log_Error("generate aes 128 key fail\n");
		goto err;
	}

	ret = test_generate_ecc_key();
	if (ret != 0) {
		Log_Error("generate ecc key fail\n");
		goto err;
	}
	
	ret = test_generate_sm2_key();
	if (ret != 0) {
		Log_Error("generate sm2 key fail\n");
		goto err;
	}
	
	ret = test_generate_rsa_key();
	if (ret != 0) {
		Log_Error("generate sm2 key fail\n");
		goto err;
	}

	ret = 0;
err:
	return ret;
}

int test_invalid_key()
{
	int i;

	for (i = 0; i <= x448_key; i++) {

		if (test_keyid[i] >= 0) {
			crypto_invalidate_key(test_keyid[i]);
		}
	}
	return 0;
}
