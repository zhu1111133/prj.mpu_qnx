#include "openssl_engine_test_lib.h"

uint8_t std_sha256[32] =  {0x6A,0x25,0x9D,0xA4,0xDA,0xCD,0xFB,0x0F,0x51,0x36,0x96,0x49,0xCB,0xF8,0x86,0x4D,
                                0x8E,0x2D,0x67,0x54,0x62,0xC8,0x62,0x5A,0x70,0x33,0x4B,0xFC,0x2C,0x50,0xD1,0xAF};

int system_suspend(void) 
{
	printf("systemctl suspend\n");
	sleep(3);

    // 执行 systemctl suspend 命令
    int ret = system("systemctl suspend");
    
    // 检查命令是否成功执行
    if (ret == -1) {
        // system() 调用失败
        perror("system");
        return 1;
    }
	sleep(3);

	printf("systemctl suspend success\n");

    return 0;
}

int hsm_crypto_suspend_test(ENGINE *e)
{
    int ret = -1;
	int i;
    EVP_CIPHER_CTX *ctx = NULL;
    int len = 128;
	key_serial_t 	aes_keyid = -1;
	int aes_len;
	unsigned char 	re_plain_text[100];
	int				re_plain_len = 0;
	unsigned char 	src[100];
	int src_len = 	64;
	unsigned char 	cipher_text[100];
	int				ciphertext_len = 0;
	int 			update_len;
	unsigned char	iv[16] = {0};
	const EVP_CIPHER *cipher = EVP_aes_128_cbc();

	unsigned char digest1[64];
	unsigned int dLen1;
	unsigned char mac[64] = {0};
	size_t mac_len = sizeof(mac);
	uint8_t msg[128];
	key_serial_t hmac_keyid = -1;
	uint32_t	keytype = 0xA0000004;
	const EVP_MD *md = EVP_sha256();
	unsigned char hmac_key[32];
	uint32_t hmac_keylen = 32;
	unsigned char *aes_key;
    EVP_MD_CTX *hmac_ctx;
	EVP_PKEY   *pkey = NULL;
	EVP_MD_CTX *hash_ctx;
	unsigned char hash_msg[500];
	uint32_t msg_bytes;
	unsigned char hash[64];
	unsigned int hashlen;

	RAND_bytes(hmac_key, hmac_keylen);
	RAND_bytes(msg, len);
	RAND_bytes(src, src_len);

	printf("import hmac key\n");

	hmac_keyid = crypto_import_key(keytype, hmac_key, (hmac_keylen * 8), hmac_keylen);
	if (hmac_keyid < 0) {
		Log_Error("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, hmac_keylen);
		goto err;
	}

	printf("generate aes key\n");

	aes_keyid = crypto_generate_key(TEE_TYPE_AES, 128);
	if (aes_keyid < 0) {
		Log_Error("%s %d: import key fail\n", __func__, __LINE__);
		goto err;
	}

	printf("hmac with openssl\n");
	dLen1 = 0;
	ret = test_hmac_steps(md, NULL, hmac_key, hmac_keylen, msg, len, digest1, &dLen1);
	if (ret != 0) {
		Log_Error("%s %d: steps hmac with openssl fail\n", __func__, __LINE__);
		goto err;
	}

	printf("aes encrypt\n");

	aes_key = (unsigned char *)&aes_keyid;

	/* encrypt */

    ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_EncryptInit_ex(ctx, cipher, e, aes_key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher encrypt init fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_CIPHER_CTX_set_padding(ctx, 0);

    ret = EVP_EncryptUpdate(ctx, cipher_text, &aes_len, src, src_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update first msg fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len = aes_len;
	//Log_Debug("%s %d: skcipher first update src len %d out len %d\n", __func__, __LINE__, update_len, len);

    ret = EVP_EncryptFinal_ex(ctx, cipher_text+ciphertext_len, &aes_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher final fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	ciphertext_len += aes_len;
	//Log_Debug("%s %d: skcipher final out len %d ct len %d\n", __func__, __LINE__, len, ciphertext_len);

	EVP_CIPHER_CTX_free(ctx);
	ctx = NULL;

	printf("hmac with hsm engine key %ld\n", hmac_keyid);

	hmac_ctx = EVP_MD_CTX_new();
	if (hmac_ctx == NULL) {
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	pkey = EVP_PKEY_new_mac_key(EVP_PKEY_HMAC, e, (uint8_t *)&hmac_keyid, sizeof(hmac_keyid));
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new hmac pkey ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	ret = EVP_DigestSignInit(hmac_ctx, NULL, md, e, pkey);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	printf("aes decrypt cipher len %d\n", ciphertext_len);

	/* decrypt */
	ctx = EVP_CIPHER_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: skcipher ctx init fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	ret = EVP_DecryptInit_ex(ctx, cipher, e, aes_key, iv);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher decrypt init fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	ret = EVP_CIPHER_CTX_set_padding(ctx, 0);

	update_len = 32;

	ret = EVP_DecryptUpdate(ctx, re_plain_text, &aes_len, cipher_text, update_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update msg fail %d %p %p\n", __func__, __LINE__, ret, re_plain_text, cipher_text);
		ret = -1;
		goto err;
	}
	printf("%s %d: skcipher update1 src len %d out len %d\n", __func__, __LINE__, update_len, aes_len);
	re_plain_len = aes_len;
	ciphertext_len -= update_len;

	printf("sha256 start\n");

    hash_ctx = EVP_MD_CTX_new();
	if (hash_ctx == NULL) {
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DigestInit_ex(hash_ctx, md, e);
	if (ret != 1) {
		Log_Error("%s %d: digest init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    msg_bytes = 500;
    for(i = 0; i < msg_bytes; i++)
    {
        hash_msg[i] = i;
    }

	ret = EVP_DigestUpdate(hash_ctx, hash_msg, msg_bytes);
	if (ret != 1) {
		Log_Error("%s %d: digest update the left fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	//sleep(1);
	
	system_suspend();
	
	//sleep(2);
	printf("resume success\n");

    ret = EVP_DigestFinal_ex(hash_ctx, hash, &hashlen);
	if (ret != 1) {
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	EVP_MD_CTX_free(hash_ctx);
	if (memcmp(hash, std_sha256, sizeof(std_sha256)) != 0) {
		Log_Error("%s %d:hash result mismatch\n", __func__, __LINE__);
		//PRINT_BUFFER("expect", digest1, dLen1);
		//PRINT_BUFFER("actual", digest2, dLen2);
		return -1;
	}
	printf("hsm hash success\n");

	ret = EVP_DigestSign(hmac_ctx, mac, (size_t *)&mac_len, msg, len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	EVP_MD_CTX_free(hmac_ctx);
	EVP_PKEY_free(pkey);

	if (memcmp(digest1, mac, mac_len) != 0) {
		Log_Error("%s %d:hmac result mismatch\n", __func__, __LINE__);
		//PRINT_BUFFER("expect", digest1, dLen1);
		//PRINT_BUFFER("actual", digest2, dLen2);
		return -1;
	}
	printf("hsm hmac success\n");

	ret = EVP_DecryptUpdate(ctx, re_plain_text+re_plain_len, &aes_len, cipher_text+update_len, ciphertext_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher update msg fail %d %p %p\n", __func__, __LINE__, ret, re_plain_text, cipher_text);
		ret = -1;
		goto err;
	}
	
	printf("%s %d: skcipher update2 src len %d out len %d\n", __func__, __LINE__, ciphertext_len, aes_len);
	re_plain_len += aes_len;

	ret = EVP_DecryptFinal_ex(ctx, re_plain_text+re_plain_len, &aes_len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: skcipher final fail %d\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}
	printf("%s %d: skcipher final out len %d\n", __func__, __LINE__, aes_len);
	re_plain_len += aes_len;

	if (re_plain_len != src_len) {
		Log_Error("%s %d: decrypt len %d src len %d error\n", __func__, __LINE__, re_plain_len, src_len);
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
	printf("aes test success\n");

	ret = 0;

err:
	if (aes_keyid >= 0) {
		crypto_invalidate_key(aes_keyid);
	}
	crypto_invalidate_key(hmac_keyid);
	if (ctx) {
    	EVP_CIPHER_CTX_free(ctx);
		ctx = NULL;
	}
    return ret;
}


