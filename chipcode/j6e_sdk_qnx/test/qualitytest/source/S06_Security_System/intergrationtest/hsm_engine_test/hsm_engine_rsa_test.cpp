#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}
using namespace ::testing;

static ENGINE *testEngine = NULL;

EVP_PKEY	*openssl_pkey_2048 = NULL;
EVP_PKEY	*openssl_pkey_3072 = NULL;
EVP_PKEY	*openssl_pkey_4096 = NULL;

static void openssl_generate_rsa_key(void)
{
	int ret;

	ret = openssl_generate_rsa_pkey_key(2048, &openssl_pkey_2048);
	EXPECT_EQ(ret, 0);
	ret = openssl_generate_rsa_pkey_key(3072, &openssl_pkey_3072);
	EXPECT_EQ(ret, 0);
	ret = openssl_generate_rsa_pkey_key(4096, &openssl_pkey_4096);
	EXPECT_EQ(ret, 0);
}

static void openssl_free_rsa_key(void)
{
	EVP_PKEY_free(openssl_pkey_2048);
	openssl_pkey_2048 = NULL;
	EVP_PKEY_free(openssl_pkey_3072);
	openssl_pkey_3072 = NULL;
	EVP_PKEY_free(openssl_pkey_4096);
	openssl_pkey_4096 = NULL;
}

class HsmRsaTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp Hsm RSA API Test case\n");
		test_dynamic_load_hsm_engine(&testEngine);
		openssl_generate_rsa_key();
	}
	static void TearDownTestCase(){
		printf("TearDown Hsm RSA API Test case\n");
		test_dynamic_free_hsm_engine(testEngine);
		testEngine = NULL;
		openssl_free_rsa_key();
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
		printf("*****************************************************\n");
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};


#define 	SHA256	0X101
#define 	SHA384	0X102
#define 	SHA512	0X103

size_t key_length[] = {2048, 3072, 4096};

typedef struct {
	int 	msg_len;
	int 	digest_len;
	int    	diest_algo;
	int 	salt_len;
} rsa_sign_test_vector;

rsa_sign_test_vector rsa_sign_vector[] = {
	//{2, 		32,		SHA256,		RSA_PSS_SALTLEN_MAX},
	//{16, 		32,		SHA256,		RSA_PSS_SALTLEN_AUTO},
	{256, 		48,		SHA384,		RSA_PSS_SALTLEN_MAX},
	{1000, 		64,		SHA512,		RSA_PSS_SALTLEN_DIGEST},
	{3000, 		32,		SHA256,		RSA_PSS_SALTLEN_AUTO},
	{4096, 		64,		SHA512,		0},
	{16384, 	48,		SHA384,		30},
};

typedef struct {
	int 	key_len;
	int 	plain_len;
} rsa_pkcsv1_5_enc_test_vector;

rsa_pkcsv1_5_enc_test_vector rsa_1_5_enc_vector[] = {
	{2048, 		2},
	//{2048, 		65},
	//{2048, 		130},
	{2048, 		245},
	{3072, 		1},
	//{3072, 		64},
	//{3072, 		218},
	{3072, 		373},	
	//{4096, 		1},
	{4096, 		128},	
	//{4096, 		380},
	{4096, 		501},
};

typedef struct {
	int 	key_len;
	int 	plain_len;
	int 	label_len;
} rsa_oaep_enc_test_vector;

rsa_oaep_enc_test_vector rsa_oaep_sha256_enc_vector[] = {
	{2048, 		1,		0},
	//{2048, 		64,		16},
	//{2048, 		130,	156},
	{2048, 		190,	224},
	//{3072, 		1,		256},
	//{3072, 		64,		300},
	{3072, 		218,	512},
	{3072, 		318,	600},	
	//{4096, 		1,		700},
	{4096, 		128,	800},	
	//{4096, 		380,	900},
	{4096, 		446,	1024},
};

rsa_oaep_enc_test_vector rsa_oaep_sha384_enc_vector[] = {
	{2048, 		1,		0},
	//{2048, 		65,		128},
	//{2048, 		111,	156},
	{2048, 		158,	224},
	//{3072, 		1,		256},
	//{3072, 		64,		300},
	{3072, 		218,	512},
	{3072, 		286,	600},	
	{4096, 		1,		700},
	//{4096, 		128,	800},	
	{4096, 		380,	900},
	//{4096, 		414,	1024},
};

rsa_oaep_enc_test_vector rsa_oaep_sha512_enc_vector[] = {
	{2048, 		1,		0},
	//{2048, 		65,		128},
	//{2048, 		111,	156},
	{2048, 		126,	224},
	//{3072, 		1,		256},
	{3072, 		64,		300},
	//{3072, 		218,	512},
	{3072, 		254,	600},	
	{4096, 		1,		700},
	//{4096, 		128,	800},	
	//{4096, 		380,	900},
	{4096, 		382,	1024},
};

unsigned char rsa_label[1024];

static const EVP_MD* get_evp_md(int digest_algorithm)
{
    switch (digest_algorithm) {
        case SHA256:
            return EVP_sha256();

        case SHA384:
            return EVP_sha384();

        case SHA512:
            return EVP_sha512();

        default:
            printf("Unknown digest encountered");
            return NULL;
    }
}

#ifndef SHORT_CICD_TEST_TIME

TEST_F (HsmRsaTest, RsaPkcsV15DigestSignVerifyGenTest)
{
	int ret;
	int i;
	int j;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		keyid = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, key_bitlen);
		EXPECT_GT(keyid, 0);

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			msg_len = rsa_sign_vector[i].msg_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);
		
			msg = (unsigned char *)malloc(msg_len);
			ASSERT_NE(msg, (unsigned char *)NULL);
		
			RAND_bytes(msg, msg_len);
			ret = test_rsa_digest_sign_verify_gen(testEngine, key_bitlen, keyid, md, RSA_PKCS1_PADDING, 0, msg, msg_len);

			EXPECT_EQ(ret, 0);

			free(msg);
			msg = NULL;
		}

		/* 注销密钥 */
		if (keyid >= 0)
			crypto_invalidate_key(keyid);
	}

	return;
}

TEST_F (HsmRsaTest, RsaPkcsV15SignVerifyGenTest)
{
	int ret;
	int i;
	int j;
	unsigned char digest[64];
	int digest_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		keyid = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, key_bitlen);
		EXPECT_GT(keyid, 0);

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			digest_len = rsa_sign_vector[i].digest_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);

			RAND_bytes(digest, digest_len);

			ret = test_rsa_pkey_sign_verify_gen(testEngine, key_bitlen, keyid, md, RSA_PKCS1_PADDING, 0, digest, digest_len);

			EXPECT_EQ(ret, 0);
		}

		/* 注销密钥 */
		if (keyid >= 0)
			crypto_invalidate_key(keyid);
		}

	return;
}

TEST_F (HsmRsaTest, RsaPssDigestSignVerifyGenTest)
{
	int ret;
	int i;
	int j;
	unsigned char *msg = NULL;
	int msg_len;
	int salt_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		keyid = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, key_bitlen);
		EXPECT_GT(keyid, 0);

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			msg_len = rsa_sign_vector[i].msg_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);

			msg = (unsigned char *)malloc(msg_len);
			ASSERT_NE(msg, (unsigned char *)NULL);

			RAND_bytes(msg, msg_len);

			salt_len = rsa_sign_vector[i].salt_len;

			ret = test_rsa_digest_sign_verify_gen(testEngine, key_bitlen, keyid, md, RSA_PKCS1_PSS_PADDING, salt_len, msg, msg_len);

			EXPECT_EQ(ret, 0);

			free(msg);
			msg = NULL;
		}
		
		/* 注销密钥 */
		if (keyid >= 0)
			crypto_invalidate_key(keyid);
	}

	return;
}

TEST_F (HsmRsaTest, RsaPssSignVerifyGenTest)
{
	int ret;
	int i;
	int j;
	unsigned char digest[64];
	int digest_len;
	int salt_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		keyid = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, key_bitlen);
		EXPECT_GT(keyid, 0);

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			digest_len = rsa_sign_vector[i].digest_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);

			RAND_bytes(digest, digest_len);

			salt_len = rsa_sign_vector[i].salt_len;

			ret = test_rsa_pkey_sign_verify_gen(testEngine, key_bitlen, keyid, md, RSA_PKCS1_PSS_PADDING, salt_len, digest, digest_len);

			EXPECT_EQ(ret, 0);
		}
		
		/* 注销密钥 */
		if (keyid >= 0)
			crypto_invalidate_key(keyid);
	}

	return;
}

TEST_F (HsmRsaTest, RsaPkcsV15EncDecGenTest)
{
	int ret;
	int i;
	unsigned char plain[512];
	int plain_len;
	int key_len;
	key_serial_t keyid_2048 = -1;
	key_serial_t keyid_3072 = -1;
	key_serial_t keyid_4096 = -1;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	keyid_2048 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 2048);
	EXPECT_GT(keyid_2048, 0);

	keyid_3072 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 3072);
	EXPECT_GT(keyid_3072, 0);

	keyid_4096 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 4096);
	EXPECT_GT(keyid_4096, 0);

	for(i = 0; i < ARRAY_SIZE(rsa_1_5_enc_vector); i++) {
		key_len = rsa_1_5_enc_vector[i].key_len;

		if (key_len == 2048)
			keyid = keyid_2048;
		else if (key_len == 3072)
			keyid = keyid_3072;
		else if (key_len == 4096)
			keyid = keyid_4096;

		plain_len = rsa_1_5_enc_vector[i].plain_len;

		RAND_bytes(plain, plain_len);

		ret = test_rsa_encrypt_decrypt_gen(testEngine, key_len, keyid, NULL, plain, plain_len, RSA_PKCS1_PADDING, NULL, 0);

		EXPECT_EQ(ret, 0);
	}

	/* 注销密钥 */
	if (keyid_2048 >= 0)
		crypto_invalidate_key(keyid_2048);
	if (keyid_3072 >= 0)
		crypto_invalidate_key(keyid_3072);
	if (keyid_4096 >= 0)
		crypto_invalidate_key(keyid_4096);

	return;
}


TEST_F (HsmRsaTest, RsaOaepSha256EncDecGenTest)
{
	int ret;
	int i;
	unsigned char plain[512];	
	int plain_len;
	int label_len;
	int key_len;
	key_serial_t keyid_2048 = -1;
	key_serial_t keyid_3072 = -1;
	key_serial_t keyid_4096 = -1;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	keyid_2048 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 2048);
	EXPECT_GT(keyid_2048, 0);

	keyid_3072 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 3072);
	EXPECT_GT(keyid_3072, 0);

	keyid_4096 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 4096);
	EXPECT_GT(keyid_4096, 0);

	for(i = 0; i < ARRAY_SIZE(rsa_oaep_sha256_enc_vector); i++) {
		key_len = rsa_oaep_sha256_enc_vector[i].key_len;
		
		if (key_len == 2048)
			keyid = keyid_2048;
		else if (key_len == 3072)
			keyid = keyid_3072;
		else if (key_len == 4096)
			keyid = keyid_4096;

		plain_len = rsa_oaep_sha256_enc_vector[i].plain_len;
		label_len = rsa_oaep_sha256_enc_vector[i].label_len;

		RAND_bytes(plain, plain_len);
		if (label_len > 0) {
			RAND_bytes(rsa_label, label_len);
		}

		ret = test_rsa_encrypt_decrypt_gen(testEngine, key_len, keyid, EVP_sha256(), plain, plain_len, RSA_PKCS1_OAEP_PADDING, rsa_label, label_len);

		EXPECT_EQ(ret, 0);
	}

	/* 注销密钥 */
	if (keyid_2048 >= 0)
		crypto_invalidate_key(keyid_2048);
	if (keyid_3072 >= 0)
		crypto_invalidate_key(keyid_3072);
	if (keyid_4096 >= 0)
		crypto_invalidate_key(keyid_4096);

	return;
}

TEST_F (HsmRsaTest, RsaOaepSha384EncDecGenTest)
{
	int ret;
	int i;
	unsigned char plain[512];	
	int plain_len;
	int label_len;
	int key_len;
	key_serial_t keyid_2048 = -1;
	key_serial_t keyid_3072 = -1;
	key_serial_t keyid_4096 = -1;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	keyid_2048 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 2048);
	EXPECT_GT(keyid_2048, 0);

	keyid_3072 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 3072);
	EXPECT_GT(keyid_3072, 0);

	keyid_4096 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 4096);
	EXPECT_GT(keyid_4096, 0);

	for(i = 0; i < ARRAY_SIZE(rsa_oaep_sha384_enc_vector); i++) {
		key_len = rsa_oaep_sha384_enc_vector[i].key_len;

		if (key_len == 2048)
			keyid = keyid_2048;
		else if (key_len == 3072)
			keyid = keyid_3072;
		else if (key_len == 4096)
			keyid = keyid_4096;

		plain_len = rsa_oaep_sha384_enc_vector[i].plain_len;
		label_len = rsa_oaep_sha384_enc_vector[i].label_len;

		RAND_bytes(plain, plain_len);
		if (label_len > 0) {
			RAND_bytes(rsa_label, label_len);
		}

		ret = test_rsa_encrypt_decrypt_gen(testEngine, key_len, keyid, EVP_sha384(), plain, plain_len, RSA_PKCS1_OAEP_PADDING, rsa_label, label_len);
		EXPECT_EQ(ret, 0);
	}

	/* 注销密钥 */
	if (keyid_2048 >= 0)
		crypto_invalidate_key(keyid_2048);
	if (keyid_3072 >= 0)
		crypto_invalidate_key(keyid_3072);
	if (keyid_4096 >= 0)
		crypto_invalidate_key(keyid_4096);

	return;
}

TEST_F (HsmRsaTest, RsaOaepSha512EncDecGenTest)
{
	int ret;
	int i;
	unsigned char plain[512];	
	int plain_len;
	int label_len;
	int key_len;
	key_serial_t keyid_2048 = -1;
	key_serial_t keyid_3072 = -1;
	key_serial_t keyid_4096 = -1;
	key_serial_t keyid = -1;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	keyid_2048 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 2048);
	EXPECT_GT(keyid_2048, 0);

	keyid_3072 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 3072);
	EXPECT_GT(keyid_3072, 0);

	keyid_4096 = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, 4096);
	EXPECT_GT(keyid_4096, 0);

	for(i = 0; i < ARRAY_SIZE(rsa_oaep_sha512_enc_vector); i++) {
		key_len = rsa_oaep_sha512_enc_vector[i].key_len;

		if (key_len == 2048)
			keyid = keyid_2048;
		else if (key_len == 3072)
			keyid = keyid_3072;
		else if (key_len == 4096)
			keyid = keyid_4096;

		plain_len = rsa_oaep_sha512_enc_vector[i].plain_len;
		label_len = rsa_oaep_sha512_enc_vector[i].label_len;

		RAND_bytes(plain, plain_len);
		if (label_len > 0) {
			RAND_bytes(rsa_label, label_len);
		}

		ret = test_rsa_encrypt_decrypt_gen(testEngine, key_len, keyid, EVP_sha512(), plain, plain_len, RSA_PKCS1_OAEP_PADDING, rsa_label, label_len);
		EXPECT_EQ(ret, 0);
	}

	/* 注销密钥 */
	if (keyid_2048 >= 0)
		crypto_invalidate_key(keyid_2048);
	if (keyid_3072 >= 0)
		crypto_invalidate_key(keyid_3072);
	if (keyid_4096 >= 0)
		crypto_invalidate_key(keyid_4096);

	return;
}
#endif


#ifdef COMPARE_WITH_OPENSSL_TEST
TEST_F (HsmRsaTest, RsaPkcsV15DigestSignVerifyOpensslTest)
{
	int ret;
	int i;
	int j;
	unsigned char *msg = NULL;
	int msg_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		if (key_bitlen == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_bitlen == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_bitlen == 4096)
			openssl_pkey = openssl_pkey_4096;

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			msg_len = rsa_sign_vector[i].msg_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);
		
			msg = (unsigned char *)malloc(msg_len);
			ASSERT_NE(msg, (unsigned char *)NULL);
		
			RAND_bytes(msg, msg_len);
			ret = test_rsa_digest_sign_verify_openssl(testEngine, openssl_pkey, key_bitlen, md, RSA_PKCS1_PADDING, 0, msg, msg_len);
			
			EXPECT_EQ(ret, 0);

			free(msg);
			msg = NULL;
		}
	}

	return;
}

TEST_F (HsmRsaTest, RsaPkcsV15SignVerifyOpensslTest)
{
	int ret;
	int i;
	int j;
	unsigned char digest[64];
	int digest_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		if (key_bitlen == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_bitlen == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_bitlen == 4096)
			openssl_pkey = openssl_pkey_4096;

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			digest_len = rsa_sign_vector[i].digest_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);

			RAND_bytes(digest, digest_len);

			ret = test_rsa_pkey_sign_verify_openssl(testEngine, openssl_pkey, key_bitlen, md, RSA_PKCS1_PADDING, 0, digest, digest_len);

			EXPECT_EQ(ret, 0);
		}
	}

	return;
}

TEST_F (HsmRsaTest, RsaPssDigestSignVerifyOpensslTest)
{
	int ret;
	int i;
	int j;
	unsigned char *msg = NULL;
	int msg_len;
	int salt_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		if (key_bitlen == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_bitlen == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_bitlen == 4096)
			openssl_pkey = openssl_pkey_4096;

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			msg_len = rsa_sign_vector[i].msg_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);

			msg = (unsigned char *)malloc(msg_len);
			ASSERT_NE(msg, (unsigned char *)NULL);

			RAND_bytes(msg, msg_len);

			salt_len = rsa_sign_vector[i].salt_len;

			ret = test_rsa_digest_sign_verify_openssl(testEngine, openssl_pkey, key_bitlen, md, RSA_PKCS1_PSS_PADDING, salt_len, msg, msg_len);

			EXPECT_EQ(ret, 0);

			free(msg);
			msg = NULL;
		}
	}

	return;
}

TEST_F (HsmRsaTest, RsaPssSignVerifyOpensslTest)
{
	int ret;
	int i;
	int j;
	unsigned char digest[64];
	int digest_len;
	int salt_len;
	const EVP_MD* md = NULL;
	size_t key_bitlen;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for (j = 0; j < ARRAY_SIZE(key_length); j++) {
		key_bitlen = key_length[j];

		if (key_bitlen == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_bitlen == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_bitlen == 4096)
			openssl_pkey = openssl_pkey_4096;

		for(i = 0; i < ARRAY_SIZE(rsa_sign_vector); i++) {
			digest_len = rsa_sign_vector[i].digest_len;
			md = get_evp_md(rsa_sign_vector[i].diest_algo);
			EXPECT_NE(md, (EVP_MD*)NULL);

			RAND_bytes(digest, digest_len);

			salt_len = rsa_sign_vector[i].salt_len;

			ret = test_rsa_pkey_sign_verify_openssl(testEngine, openssl_pkey, key_bitlen, md, RSA_PKCS1_PSS_PADDING, salt_len, digest, digest_len);

			EXPECT_EQ(ret, 0);
		}
		
	}

	return;
}

TEST_F (HsmRsaTest, RsaPkcsV15EncDecOpensslTest)
{
	int ret;
	int i;
	unsigned char plain[512];
	int plain_len;
	int key_len;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for(i = 0; i < ARRAY_SIZE(rsa_1_5_enc_vector); i++) {
		key_len = rsa_1_5_enc_vector[i].key_len;

		if (key_len == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_len == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_len == 4096)
			openssl_pkey = openssl_pkey_4096;

		plain_len = rsa_1_5_enc_vector[i].plain_len;

		RAND_bytes(plain, plain_len);

		ret = test_rsa_encrypt_decrypt_openssl(testEngine, openssl_pkey, key_len, NULL, plain, plain_len, RSA_PKCS1_PADDING, NULL, 0);

		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmRsaTest, RsaOaepSha256EncDecOpensslTest)
{
	int ret;
	int i;
	unsigned char plain[512];
	int plain_len;
	int label_len;
	int key_len;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for(i = 0; i < ARRAY_SIZE(rsa_oaep_sha256_enc_vector); i++) {
		key_len = rsa_oaep_sha256_enc_vector[i].key_len;

		if (key_len == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_len == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_len == 4096)
			openssl_pkey = openssl_pkey_4096;

		plain_len = rsa_oaep_sha256_enc_vector[i].plain_len;
		label_len = rsa_oaep_sha256_enc_vector[i].label_len;

		RAND_bytes(plain, plain_len);
		if (label_len > 0) {			
			RAND_bytes(rsa_label, label_len);
		}

		ret = test_rsa_encrypt_decrypt_openssl(testEngine, openssl_pkey, key_len, EVP_sha256(), plain, plain_len, RSA_PKCS1_OAEP_PADDING, rsa_label, label_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmRsaTest, RsaOaepSha384EncDecOpensslTest)
{
	int ret;
	int i;
	unsigned char plain[512];
	int plain_len;
	int label_len;
	int key_len;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for(i = 0; i < ARRAY_SIZE(rsa_oaep_sha384_enc_vector); i++) {
		key_len = rsa_oaep_sha384_enc_vector[i].key_len;

		if (key_len == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_len == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_len == 4096)
			openssl_pkey = openssl_pkey_4096;

		plain_len = rsa_oaep_sha384_enc_vector[i].plain_len;
		label_len = rsa_oaep_sha384_enc_vector[i].label_len;

		RAND_bytes(plain, plain_len);
		if (label_len > 0) {			
			RAND_bytes(rsa_label, label_len);
		}

		ret = test_rsa_encrypt_decrypt_openssl(testEngine, openssl_pkey, key_len, EVP_sha384(), plain, plain_len, RSA_PKCS1_OAEP_PADDING, rsa_label, label_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}

TEST_F (HsmRsaTest, RsaOaepSha512EncDecOpensslTest)
{
	int ret;
	int i;
	unsigned char plain[512];
	int plain_len;
	int label_len;
	int key_len;
	EVP_PKEY	*openssl_pkey = NULL;

	EXPECT_NE(testEngine, (ENGINE *)NULL);

	if (openssl_pkey_2048 == NULL || openssl_pkey_3072 == NULL || openssl_pkey_4096 == NULL) {
		openssl_generate_rsa_key();
	}

	for(i = 0; i < ARRAY_SIZE(rsa_oaep_sha512_enc_vector); i++) {
		key_len = rsa_oaep_sha512_enc_vector[i].key_len;

		if (key_len == 2048)
			openssl_pkey = openssl_pkey_2048;
		else if (key_len == 3072)
			openssl_pkey = openssl_pkey_3072;
		else if (key_len == 4096)
			openssl_pkey = openssl_pkey_4096;

		plain_len = rsa_oaep_sha512_enc_vector[i].plain_len;
		label_len = rsa_oaep_sha512_enc_vector[i].label_len;

		RAND_bytes(plain, plain_len);
		if (label_len > 0) {			
			RAND_bytes(rsa_label, label_len);
		}

		ret = test_rsa_encrypt_decrypt_openssl(testEngine, openssl_pkey, key_len, EVP_sha512(), plain, plain_len, RSA_PKCS1_OAEP_PADDING, rsa_label, label_len);
		EXPECT_EQ(ret, 0);
	}

	return;
}

#endif
//TEST_F (HsmRsaTest, RsaKeyTest)
//{
//	int ret;
//	int i;
//	int j;
//	unsigned char digest[64];
//	int digest_len;
//	const EVP_MD* md = NULL;
//	size_t key_bitlen;
//	key_serial_t keyid = -1;
//
//	EXPECT_NE(testEngine, (ENGINE *)NULL);
//
//	key_bitlen = 2048;
//
//	keyid = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, key_bitlen);
//	EXPECT_GT(keyid, 0);
//
//	for(i = 0; i < 1; i++) {
//		digest_len = rsa_sign_vector[i].digest_len;
//		md = get_evp_md(rsa_sign_vector[i].diest_algo);
//		EXPECT_NE(md, (EVP_MD*)NULL);
//
//		RAND_bytes(digest, digest_len);
//
//		ret = test_rsa_key(testEngine, keyid, md, RSA_PKCS1_PADDING, 0, digest, digest_len);
//
//		EXPECT_EQ(ret, 0);
//	}
//
//	/* 注销密钥 */
//	if (keyid >= 0)
//		crypto_invalidate_key(keyid);
//
//	return;
//}

