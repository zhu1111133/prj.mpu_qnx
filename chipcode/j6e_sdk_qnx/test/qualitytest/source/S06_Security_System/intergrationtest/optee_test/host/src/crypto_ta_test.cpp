#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>

extern "C" {
#include "crypto_ta_test_lib.h"
}
using namespace ::testing;

class OpteeTaCryptoTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase(){
		printf("SetUp OP-TEE Ta Crypto Test case\n");
	}
	static void TearDownTestCase(){
		printf("TearDown OP-TEE Ta Crypto Test case\n");
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
		printf("****************************************************\n");
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};


TEST_F (OpteeTaCryptoTest, hashtest)
{
	int ret;
	uint32_t algo;

	algo = get_random_number(TA_ALGO_SHA224, TA_ALGO_SM3);

	printf("********************************************************************************\n");
	printf("hash ta to ta test algo %d\n", algo);
	printf("********************************************************************************\n");

	ret = hash_test(algo);
	EXPECT_EQ(ret, 0);

	return;
}

TEST_F (OpteeTaCryptoTest, hmactest)
{
	int ret;
	uint32_t algo;
	uint32_t keytype;
	uint32_t keybitlen;
	key_serial_t keyid;

	algo = get_random_number(TA_ALGO_HMAC_SHA224, TA_ALGO_HMAC_SM3);

	if (algo == TA_ALGO_HMAC_SHA224) {
		keytype = 0xA0000003;
		keybitlen = 28;
	} else if (algo == TA_ALGO_HMAC_SHA256) {
		keytype = 0xA0000004;
		keybitlen = 32;
	} else if (algo == TA_ALGO_HMAC_SHA384) {
		keytype = 0xA0000005;
		keybitlen = 48;
	} else if (algo == TA_ALGO_HMAC_SHA512) {
		keytype = 0xA0000006;
		keybitlen = 64;
	} else if (algo == TA_ALGO_HMAC_SHA3_224) {
		keytype = 0xA0000007;
		keybitlen = 28;
	} else if (algo == TA_ALGO_HMAC_SHA3_256) {
		keytype = 0xA0000008;
		keybitlen = 32;
	} else if (algo == TA_ALGO_HMAC_SHA3_384) {
		keytype = 0xA0000009;
		keybitlen = 48;
	} else if (algo == TA_ALGO_HMAC_SHA3_512) {
		keytype = 0xA000000A;
		keybitlen = 64;
	} else if (algo == TA_ALGO_HMAC_SM3) {
		keytype = 0xA000000B;
		keybitlen = 32;
	} else {
		Log_Error("%s %d: Unknown algo %d\n", __func__, __LINE__, algo);
		goto err;
	}

	keyid = crypto_generate_key(keytype, keybitlen);
	EXPECT_GT(keyid, 0);

	printf("********************************************************************************\n");
	printf("hmac ta to ta test algo %d keyid %ld\n", algo, keyid);
	printf("********************************************************************************\n");

	ret = hmac_test(algo, (uint32_t)keyid);
	EXPECT_EQ(ret, 0);

	crypto_invalidate_key(keyid);

err:
	return;
}

TEST_F (OpteeTaCryptoTest, cmactest)
{
	int ret;
	uint32_t algo;
	uint32_t keytype;
	uint32_t keybitlen;
	key_serial_t keyid;

	algo = get_random_number(TA_ALGO_AES_CMAC, TA_ALGO_SM4_CMAC);

	if (algo == TA_ALGO_AES_CMAC) {
		keytype = TEE_TYPE_AES;
		keybitlen = get_random_number(2, 4) * 64;
	} else if (algo == TA_ALGO_SM4_CMAC) {
		keytype = TEE_TYPE_SM4;
		keybitlen = 128;
	} else {
		Log_Error("%s %d: Unknown algo %d\n", __func__, __LINE__, algo);
		goto err;
	}

	keyid = crypto_generate_key(keytype, keybitlen);
	EXPECT_GT(keyid, 0);

	printf("********************************************************************************\n");
	printf("cmac ta to ta test algo %d keyid %ld\n", algo, keyid);
	printf("********************************************************************************\n");

	ret = cmac_test(algo, (uint32_t)keyid);
	EXPECT_EQ(ret, 0);

	crypto_invalidate_key(keyid);

err:
	return;
}

TEST_F (OpteeTaCryptoTest, gmactest)
{
	int ret;
	uint32_t algo;
	uint32_t keytype;
	uint32_t keybitlen;
	key_serial_t keyid;

	algo = get_random_number(TA_ALGO_AES_GMAC, TA_ALGO_SM4_GMAC);

	if (algo == TA_ALGO_AES_GMAC) {
		keytype = TEE_TYPE_AES;
		keybitlen = get_random_number(2, 4) * 64;
	} else if (algo == TA_ALGO_SM4_GMAC) {
		keytype = TEE_TYPE_SM4;
		keybitlen = 128;
	} else {
		Log_Error("%s %d: Unknown algo %d\n", __func__, __LINE__, algo);
		goto err;
	}

	keyid = crypto_generate_key(keytype, keybitlen);
	EXPECT_GT(keyid, 0);

	printf("********************************************************************************\n");
	printf("gmac ta to ta test algo %d keyid %ld\n", algo, keyid);
	printf("********************************************************************************\n");

	ret = gmac_test(algo, (uint32_t)keyid);
	EXPECT_EQ(ret, 0);

	crypto_invalidate_key(keyid);

err:
	return;
}

TEST_F (OpteeTaCryptoTest, aeadtest)
{
	int ret;
	uint32_t algo;
	uint32_t keytype;
	uint32_t keybitlen;
	key_serial_t keyid;

	algo = get_random_number(TA_ALGO_AES_CCM, TA_ALGO_SM4_GCM);

	if (algo == TA_ALGO_AES_CCM || algo == TA_ALGO_AES_GCM) {
		keytype = TEE_TYPE_AES;
		keybitlen = get_random_number(2, 4) * 64;
	} else if (algo == TA_ALGO_SM4_CCM || algo == TA_ALGO_SM4_GCM) {
		keytype = TEE_TYPE_SM4;
		keybitlen = 128;
	} else {
		Log_Error("%s %d: Unknown algo %d\n", __func__, __LINE__, algo);
		goto err;
	}

	keyid = crypto_generate_key(keytype, keybitlen);
	EXPECT_GT(keyid, 0);

	printf("********************************************************************************\n");
	printf("aead ta to ta test algo %d keyid %ld\n", algo, keyid);
	printf("********************************************************************************\n");

	ret = aead_test(algo, (uint32_t)keyid);
	EXPECT_EQ(ret, 0);

	crypto_invalidate_key(keyid);

err:
	return;
}

TEST_F (OpteeTaCryptoTest, skciphertest)
{
	int ret;
	uint32_t algo;
	uint32_t keytype;
	uint32_t keybitlen;
	key_serial_t keyid1 = 0;
	key_serial_t keyid2 = 0;

	algo = get_random_number(TA_ALGO_AES_ECB, TA_ALGO_SM4_XTS);

	if (algo <= TA_ALGO_AES_XTS) {
		keytype = TEE_TYPE_AES;
		keybitlen = get_random_number(2, 4) * 64;
	} else if (algo >= TA_ALGO_SM4_ECB && algo <= TA_ALGO_SM4_XTS) {
		keytype = TEE_TYPE_SM4;
		keybitlen = 128;
	} else {
		Log_Error("%s %d: Unknown algo %d\n", __func__, __LINE__, algo);
		goto err;
	}

	keyid1 = crypto_generate_key(keytype, keybitlen);
	EXPECT_GT(keyid1, 0);

	if (algo == TA_ALGO_AES_XTS || algo == TA_ALGO_SM4_XTS) {
		keyid2 = crypto_generate_key(keytype, keybitlen);
		EXPECT_GT(keyid2, 0);
	}

	printf("********************************************************************************\n");
	printf("skcipher ta to ta test algo %d keyid %ld %ld\n", algo, keyid1, keyid2);
	printf("********************************************************************************\n");

	ret = skcipher_test(algo, keyid1, keyid2);
	EXPECT_EQ(ret, 0);

	crypto_invalidate_key(keyid1);
	if (algo == TA_ALGO_AES_XTS || algo == TA_ALGO_SM4_XTS) {
		crypto_invalidate_key(keyid2);
	}

err:
	return;
}

TEST_F (OpteeTaCryptoTest, rsasigntest)
{
	int ret;
	uint32_t algo;
	uint32_t keytype;
	uint32_t keybitlen;
	key_serial_t keyid;

	algo = get_random_number(TA_ALGO_RSASSA_PKCS1_V1_5_SHA256, TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512);

	keytype = TEE_TYPE_RSA_KEYPAIR;
	keybitlen = get_random_number(2, 4) * 1024;

	keyid = crypto_generate_key(keytype, keybitlen);
	EXPECT_GT(keyid, 0);

	printf("********************************************************************************\n");
	printf("rsa sign ta to ta test algo %d keybitlen %d keyid %ld\n", algo, keybitlen, keyid);
	printf("********************************************************************************\n");

	ret = rsa_sign_test(algo, (uint32_t)keyid);
	EXPECT_EQ(ret, 0);

	crypto_invalidate_key(keyid);

	return;
}

