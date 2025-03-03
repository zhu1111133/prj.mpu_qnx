#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <gtest/gtest.h>
#include <pthread.h>

extern "C" {
#include "openssl_engine_test_lib/openssl_engine_test_lib.h"
}

using namespace ::testing;
class HsmEngineConcurrentTest:public testing::Test {
protected:
	// TestCase only enter once
	static void SetUpTestCase() {
		printf("SetUp Hobot Hsm Engine Concurrent Test case\n");
		test_generate_key();
	}
	static void TearDownTestCase(){
		printf("TearDown Hobot Hsm Engine Concurrent Test case\n");
		test_invalid_key();
	}
	// Every TEST_F macro will enter once
	virtual void SetUp(){
	}
	virtual void TearDown(){
	}
public:
	void *nop;
};

#define NUM_FUNCTIONS 	15
#define TEST_COUNT 		50

typedef struct {
	ENGINE *e;
	key_serial_t keyid;
	int func_num;
} concurrent_test;

uint8_t key[32];

const EVP_MD *md_list[] = {EVP_sha224(), EVP_sha256(), EVP_sha384(), EVP_sha512(), EVP_sha3_224(),
				EVP_sha3_256(), EVP_sha3_384(), EVP_sha3_512(), EVP_sm3()};
key_serial_t md_key[] = {sha224_key, sha256_key, sha384_key, sha512_key, 
			sha3_224_key, sha3_256_key, sha3_384_key, sha3_512_key, sm3_key};

const EVP_CIPHER *ccm_list[] = {EVP_aes_128_ccm(), EVP_aes_192_ccm(), EVP_aes_256_ccm(), EVP_sm4_ccm()};

const EVP_CIPHER *gcm_list[] = {EVP_aes_128_gcm(), EVP_aes_192_gcm(), EVP_aes_256_gcm(), EVP_sm4_gcm()};

const EVP_CIPHER *cmac_list[] = {EVP_aes_128_cbc(), EVP_aes_192_cbc(), EVP_aes_256_cbc(), EVP_sm4_cbc()};

key_serial_t aead_key[] = {aes_128_key, aes_192_key, aes_256_key, sm4_key};

const EVP_CIPHER *skcipher_list[] = {EVP_aes_128_ecb(), EVP_aes_192_ecb(), EVP_aes_256_ecb(), EVP_aes_128_cbc(), 
			EVP_aes_192_cbc(), EVP_aes_256_cbc(), EVP_aes_128_ctr(), EVP_aes_192_ctr(), EVP_aes_256_ctr(),
			EVP_aes_128_cfb(), EVP_aes_192_cfb(), EVP_aes_256_cfb(), EVP_aes_128_ofb(), EVP_aes_192_ofb(),
			EVP_aes_256_ofb(), EVP_aes_128_xts(), EVP_aes_256_xts(), EVP_sm4_ecb(), EVP_sm4_cbc(), EVP_sm4_ctr(),
			EVP_sm4_cfb(), EVP_sm4_ofb(), EVP_sm4_xts()};
key_serial_t skcipher_key[] = {aes_128_key, aes_192_key, aes_256_key, aes_128_key, 
			aes_192_key, aes_256_key, aes_128_key, aes_192_key, aes_256_key,
			aes_128_key, aes_192_key, aes_256_key, aes_128_key, aes_192_key,
			aes_256_key, aes_128_key, aes_256_key, sm4_key, sm4_key, sm4_key,
			sm4_key, sm4_key, sm4_key};

const EVP_CIPHER* get_random_ccm(key_serial_t *keyid) {
	uint32_t num;
	num = get_random_number(0, sizeof(ccm_list) / sizeof(ccm_list[0]) - 1);

	*keyid = test_keyid[aead_key[num]];

	return ccm_list[num];
}

const EVP_CIPHER* get_random_gcm(key_serial_t *keyid) {
	uint32_t num;
	num = get_random_number(0, sizeof(gcm_list) / sizeof(gcm_list[0]) - 1);

	*keyid = test_keyid[aead_key[num]];

	return gcm_list[num];
}

const EVP_CIPHER* get_random_cmac(key_serial_t *keyid) {
	uint32_t num;
	num = get_random_number(0, sizeof(cmac_list) / sizeof(cmac_list[0]) - 1);

	*keyid = test_keyid[aead_key[num]];

	return cmac_list[num];
}

const EVP_MD* get_random_md(key_serial_t *keyid) 
{
	uint32_t num;
	num = get_random_number(0, sizeof(md_list) / sizeof(md_list[0]) - 1);

	*keyid = test_keyid[md_key[num]];

	return md_list[num];
}

const EVP_CIPHER* get_random_skcipher(key_serial_t *keyid)
{
	uint32_t num;
	num = get_random_number(0, sizeof(skcipher_list) / sizeof(skcipher_list[0]) - 1);

	*keyid = test_keyid[skcipher_key[num]];

	return skcipher_list[num];
}

void * ccm_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *pt;
	size_t pt_len;
	uint8_t aad[100];
	uint8_t *c_aad;
	int		aad_len;
	int 	iv_len;
	int 	tag_len;
	uint8_t ccm_iv[16] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88,0xfe,0xff,0xe9,0x92};
	uint8_t ccm_tag[16]= { 0 };
	const EVP_CIPHER *cipher = NULL;
	key_serial_t keyid;
	size_t tmp;
	int len = 0;

	get_random((void *)aad, sizeof(aad_len));

	pt = (uint8_t *)malloc(1024*1024);
	if (pt == NULL) {
		Log_Error("%s %d: malloc ccm pt fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		cipher = get_random_ccm(&keyid);
		if (cipher == NULL) {
			Log_Error("%s %d: get ccm cipher fail\n", __func__, __LINE__);
			free(pt);
			return 0;
		}

		pt_len = get_random_number(1, 1024*1024);
		aad_len = get_random_number(0, 100);
		iv_len = get_random_number(7, 13);
		tag_len = get_random_number(2, 8) * 2;

		len = 0;
		tmp = pt_len;
		while(0U != tmp) {
			len++;
			tmp >>= 8;
		}

		if(len > (15-iv_len)) {
			printf("warning: ccm payload_len %ld L(%d)\n", pt_len, 15-iv_len);
			continue;
		}

		c_aad = aad_len ? aad : NULL;
		get_random((void *)pt, pt_len);

		ret = test_ccm_no_openssl_bykeyid(t->e, cipher, keyid, pt, pt_len, c_aad, aad_len,
									ccm_iv, iv_len, ccm_tag, tag_len);
		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	free(pt);

	return 0;
}

void * gcm_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *pt;
	size_t pt_len;
	uint8_t aad[100];
	uint8_t *c_aad;
	int		aad_len;
	int 	tag_len;
	uint8_t gcm_iv[16] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88,0xfe,0xff,0xe9,0x92};
	uint8_t gcm_tag[16]= { 0 };
	const EVP_CIPHER *cipher = NULL;
	key_serial_t keyid;

	get_random((void *)aad, sizeof(aad_len));

	pt = (uint8_t *)malloc(1024*1024);
	if (pt == NULL) {
		Log_Error("%s %d: malloc ccm pt fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		cipher = get_random_gcm(&keyid);
		if (cipher == NULL) {
			Log_Error("%s %d: get gcm cipher fail\n", __func__, __LINE__);
			free(pt);
			return 0;
		}

		pt_len = get_random_number(1, 1024*1024);
		aad_len = get_random_number(0, 100);
		tag_len = get_random_number(12, 16);

		c_aad = aad_len ? aad : NULL;
		get_random((void *)pt, pt_len);

		ret = test_gcm_no_openssl_test_bykeyid(t->e, cipher, keyid, pt, pt_len, c_aad, aad_len,
									gcm_iv, 12, gcm_tag, tag_len);
		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	free(pt);

	return 0;
}

void * cmac_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	size_t pt_len;
	const EVP_CIPHER *cipher = NULL;
	key_serial_t keyid;

	while(loop_cnt--) {
		cipher = get_random_cmac(&keyid);
		if (cipher == NULL) {
			Log_Error("%s %d: get cmac cipher fail\n", __func__, __LINE__);
			return 0;
		}

		pt_len = get_random_number(1, 1024*1024);

		ret = test_cmac_with_keyid(cipher, t->e, pt_len, keyid);
		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * digest_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	size_t pt_len;
	const EVP_MD *md = NULL;
	key_serial_t keyid;

	while(loop_cnt--) {
		md = get_random_md(&keyid);
		if (md == NULL) {
			Log_Error("%s %d: get md fail\n", __func__, __LINE__);
			return 0;
		}

		pt_len = get_random_number(0, 1024*1024);

		ret = test_digest(md, t->e, pt_len);
		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * hmac_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	size_t pt_len;
	uint8_t key[32];
	const EVP_MD *md = NULL;
	key_serial_t keyid;

	get_random((void *)key, sizeof(key));

	while(loop_cnt--) {
		md = get_random_md(&keyid);
		if (md == NULL) {
			Log_Error("%s %d: get md fail\n", __func__, __LINE__);
			return 0;
		}

		pt_len = get_random_number(1, 1024*1024);

		ret = test_hmac_bykeyid(md, t->e, pt_len, keyid);
		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * skcipher_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *pt;
	size_t pt_len;
	int		key_len;
	uint8_t iv[16] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88,0xfe,0xff,0xe9,0x92};
	const EVP_CIPHER *cipher = NULL;
	key_serial_t keyid;
	key_serial_t keyid2 = 0;
	int mode;
	uint8_t *key2 = NULL;

	pt = (uint8_t *)malloc((1024*1024));
	if (pt == NULL) {
		Log_Error("%s %d: malloc ccm pt fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		cipher = get_random_skcipher(&keyid);
		if (cipher == NULL) {
			Log_Error("%s %d: get ccm cipher fail\n", __func__, __LINE__);
			free(pt);
			return 0;
		}

		mode = EVP_CIPHER_mode(cipher);

		if (mode == EVP_CIPH_XTS_MODE) {
			keyid2 = keyid;
			key2 = std_sym_key;
			continue;
		} else {
			keyid2 = 0;
			key2 = NULL;
		}

		key_len = EVP_CIPHER_key_length(cipher);

		//Log_Debug("%s key len %d nid %d\n", EVP_CIPHER_name(cipher), key_len, EVP_CIPHER_nid(cipher));

		pt_len = get_random_number(1, (1024*1024));
		//pt_len = 3071;
		get_random((void *)pt, pt_len);

//		if (mode == EVP_CIPH_CTR_MODE)
//			pt_len = pt_len % 4096;

		ret = test_skcipher_compare_with_openssl_keyid(t->e, cipher, pt, pt_len, std_sym_key, key2, key_len, keyid, keyid2, iv, 16, 1);
		EXPECT_EQ(ret, 0);
		//printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	free(pt);

	return 0;
}

void * skcipher_multithread_2(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *pt;
	size_t pt_len;
	int		key_len;
	uint8_t iv[16] = {0xca,0xfe,0xba,0xbe,0xfa,0xce,0xdb,0xad,0xde,0xca,0xf8,0x88,0xfe,0xff,0xe9,0x92};
	const EVP_CIPHER *cipher = NULL;
	key_serial_t keyid;
	key_serial_t keyid2 = 0;
	int mode;
	uint8_t *key2 = NULL;

	pt = (uint8_t *)malloc((1024*1024));
	if (pt == NULL) {
		Log_Error("%s %d: malloc ccm pt fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		cipher = get_random_skcipher(&keyid);
		if (cipher == NULL) {
			Log_Error("%s %d: get ccm cipher fail\n", __func__, __LINE__);
			free(pt);
			return 0;
		}

		mode = EVP_CIPHER_mode(cipher);

		if (mode == EVP_CIPH_XTS_MODE) {
			keyid2 = keyid;
			key2 = std_sym_key;
			continue;
		} else {
			keyid2 = 0;
			key2 = NULL;
		}

		key_len = EVP_CIPHER_key_length(cipher);

		//Log_Debug("%s key len %d nid %d\n", EVP_CIPHER_name(cipher), key_len, EVP_CIPHER_nid(cipher));

		pt_len = get_random_number(1, (1024*1024));
		//pt_len = 3071;
		get_random((void *)pt, pt_len);

//		if (mode == EVP_CIPH_CTR_MODE)
//			pt_len = pt_len % 4096;

		ret = test_skcipher_compare_with_openssl_keyid(t->e, cipher, pt, pt_len, std_sym_key, key2, key_len, keyid, keyid2, iv, 16, 1);
		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	free(pt);

	return 0;
}


void * rsa_encrypt_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t pt[100];
	size_t pt_len;
	uint8_t label[32];
	int		label_len;
	key_serial_t keyid = -1;
	uint32_t padding;
	const EVP_MD *md = NULL;
	uint8_t *label_r;
	int keyindex;
	int key_bitlen;

	get_random((void *)label, sizeof(label));

	while(loop_cnt--) {
		padding = get_random_number(0, 1) ? RSA_PKCS1_PADDING : RSA_PKCS1_OAEP_PADDING;
		//padding = RSA_PKCS1_OAEP_PADDING;

		keyindex = get_random_number(rsa_2048_key, rsa_4096_key);
		keyid = test_keyid[keyindex];
		key_bitlen = (keyindex - rsa_2048_key + 2) * 1024;

		pt_len = get_random_number(1, 100);
		get_random((void *)pt, pt_len);

		if (padding == RSA_PKCS1_OAEP_PADDING) {
			md = md_list[get_random_number(1, 3)];
			label_r = label;
			label_len = sizeof(label);
		} else {
			md = NULL;
			label_r = NULL;
			label_len = 0;
		}

		ret = test_rsa_encrypt_decrypt_gen(t->e, key_bitlen, keyid, md, pt, pt_len, padding, label_r, label_len);

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * rsa_sign_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t pt[100];
	size_t pt_len;
	size_t digest_len;
	int		keyindex;
	key_serial_t keyid = -1;
	uint32_t padding;
	const EVP_MD *md = NULL;
	uint32_t digest_sign; 
	int key_bitlen;

	while(loop_cnt--) {
		digest_sign = get_random_number(0, 1);
		padding = get_random_number(0, 1) ? RSA_PKCS1_PADDING : RSA_PKCS1_PSS_PADDING;

		keyindex = get_random_number(rsa_2048_key, rsa_4096_key);
		keyid = test_keyid[keyindex];
		key_bitlen = (keyindex - rsa_2048_key + 2) * 1024;

		md = md_list[get_random_number(1, 3)];
		digest_len = EVP_MD_size(md);

		pt_len = get_random_number(1, 100);
		get_random((void *)pt, pt_len);

		if (digest_sign) {
		 	ret = test_rsa_digest_sign_verify_gen(t->e, key_bitlen, keyid, md, padding, 0, pt, pt_len);
		} else {
			ret = test_rsa_pkey_sign_verify_gen(t->e, key_bitlen, keyid, md, padding, 0, pt, digest_len);
		}

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * ecdsa_sign_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t pt[100];
	size_t pt_len;
	size_t digest_len;
	curve_name curve;
	const EVP_MD *md = NULL;
	uint32_t digest_sign; 
	key_serial_t keyid = -1;

	while(loop_cnt--) {
		digest_sign = get_random_number(0, 1);
		curve = (curve_name)get_random_number(P_CURVE_256, P_CURVE_521);

		keyid = test_keyid[ecc_p256_key + (int)curve];

		md = md_list[get_random_number(0, 3)];
		digest_len = EVP_MD_size(md);

		pt_len = get_random_number(1, 100);
		get_random((void *)pt, pt_len);

		if (digest_sign) {
			ret = test_ecdsa_digest_sign_verify_gen_bykeyid(t->e, curve, keyid, md, pt, pt_len);
		} else {
			ret = test_ecdsa_pkey_sign_verify_gen_bykeyid(t->e, curve, keyid, pt, digest_len);
		}

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * eddsa_sign_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t pt[100];
	size_t pt_len;
	size_t context_len;
	curve_name curve;
	key_serial_t keyid = -1;

	while(loop_cnt--) {
		curve = (curve_name)get_random_number(X_CURVE_25519, X_CURVE_448);
		keyid = test_keyid[ed25519_key + (int)curve - (int)X_CURVE_25519];

		pt_len = get_random_number(1, 100);
		get_random((void *)pt, pt_len);

		context_len = get_random_number(1, 255);

		ret = test_eddsa_sign_verify_gen_bykeyid(t->e, curve, keyid, 1, context_len, pt, pt_len);

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * sm2_sign_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t pt[100];
	size_t pt_len;
	uint8_t id[100];
	size_t id_len;
	uint32_t digest_sign; 
	key_serial_t keyid = test_keyid[sm2_dsa_key];

	while(loop_cnt--) {
		digest_sign = get_random_number(0, 1);

		pt_len = get_random_number(1, 100);
		get_random((void *)pt, pt_len);

		id_len = get_random_number(1, 100);
		get_random((void *)id, id_len);

		if (digest_sign) {
			ret = test_sm2_digest_sign_verify_gen_bykeyid(t->e, keyid, pt, pt_len, id, id_len);
		} else {
			ret = test_sm2_sign_verify_gen_bykeyid(t->e, keyid, pt, 32, id, id_len);
		}

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * sm2_encrypt_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t *pt;
	size_t pt_len;
	key_serial_t keyid = test_keyid[sm2_pke_key];

	pt = (uint8_t *)malloc(1024);
	if (pt == NULL) {
		Log_Error("%s %d: malloc ccm pt fail\n", __func__, __LINE__);
		return 0;
	}

	while(loop_cnt--) {
		pt_len = get_random_number(1, 1024);
		get_random((void *)pt, pt_len);

		ret = test_sm2_encrypt_decrypt_gen_bykeyid(t->e, keyid, pt, pt_len);

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	free(pt);

	return 0;
}

void * sm2_keyexchange_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	uint8_t initiator_id[100];
	size_t initiator_id_len;
	uint8_t responder_id[100];
	size_t responder_id_len;

	while(loop_cnt--) {
		initiator_id_len = get_random_number(1, 100);
		get_random((void *)initiator_id, initiator_id_len);

		responder_id_len = get_random_number(1, 100);
		get_random((void *)responder_id, responder_id_len);

		ret = test_sm2_derive_gen(t->e, initiator_id, initiator_id_len, responder_id, responder_id_len, 32);

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * ecdh_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	curve_name curve;
	int keylen;

	while(loop_cnt--) {
		curve = (curve_name)get_random_number(P_CURVE_256, P_CURVE_521);
		keylen = get_random_number(1, 4) * 8;

		ret = test_ecdh_derive_gen(t->e, curve, keylen);

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void * ecx_multithread(concurrent_test *t)
{
	int ret;
	int loop_cnt = TEST_COUNT;
	int nid;
	int keylen;

	while(loop_cnt--) {
		nid = get_random_number(0, 1) ? EVP_PKEY_X448 : EVP_PKEY_X25519;
		keylen = get_random_number(2, 4) * 8;

		ret = test_ecx_derive_gen(t->e, nid, keylen);

		EXPECT_EQ(ret, 0);
		printf("%s %d: loop %d\n", __func__, __LINE__, loop_cnt);
	}

	return 0;
}

void* (*functions[NUM_FUNCTIONS])(concurrent_test *t) = {ccm_multithread, gcm_multithread, cmac_multithread, digest_multithread,
											hmac_multithread, skcipher_multithread, rsa_encrypt_multithread, rsa_sign_multithread,
											ecdsa_sign_multithread, eddsa_sign_multithread, sm2_sign_multithread,
											sm2_encrypt_multithread, sm2_keyexchange_multithread, 
											ecdh_multithread, ecx_multithread};

void* test_entry(void* arg)
{
	uint32_t func_num;
	concurrent_test *t = (concurrent_test *)arg;
	int pflag = 0;

	if (t->e == NULL) {
		test_dynamic_load_hsm_engine(&t->e);
		pflag = 1;
	}

	func_num = get_random_number(0, NUM_FUNCTIONS - 4);
    printf("thread_entry %d\n", func_num);
	functions[func_num](t);
	//skcipher_multithread(t);

	if (pflag == 1) {
		test_dynamic_free_hsm_engine(t->e);
	}

    return NULL;
}

void* func_entry(void* arg)
{
	uint32_t func_num;
	concurrent_test *t = (concurrent_test *)arg;
	int pflag = 0;

	if (t->e == NULL) {
		test_dynamic_load_hsm_engine(&t->e);
		pflag = 1;
	}

	func_num = t->func_num;

	functions[func_num](t);

	if (pflag == 1) {
		test_dynamic_free_hsm_engine(t->e);
	}

    return NULL;
}

void* test_entry_2(void* arg)
{
	uint32_t func_num;
	concurrent_test *t = (concurrent_test *)arg;
	int pflag = 0;

	if (t->e == NULL) {
		test_dynamic_load_hsm_engine(&t->e);
		pflag = 1;
	}

	func_num = get_random_number(0, NUM_FUNCTIONS - 4);
    printf("thread_entry %d\n", func_num);
	skcipher_multithread_2(t);

	if (pflag == 1) {
		test_dynamic_free_hsm_engine(t->e);
	}

    return NULL;
}


TEST_F (HsmEngineConcurrentTest, Multi6Thread)
{
	int ret;
	int i;
    pthread_t threads[6];
	void* thread_return_value;
	//ENGINE *testEngine = NULL;
	concurrent_test t;

	test_dynamic_load_hsm_engine(&t.e);

    // 创建4个线程
	for (int i = 0; i < 6; ++i) {
	    ret = pthread_create(&threads[i], NULL, test_entry, (void *)&t);
	    if (ret != 0) {
	        Log_Error("Error creating thread %d\n", i);
			EXPECT_EQ(ret, 0);
	    }
	}

    // 等待所有线程完成并获取返回值
    for (i = 0; i < 6; ++i) {
        ret = pthread_join(threads[i], &thread_return_value);
        if (ret != 0) {
            Log_Error("Error joining thread %d\n", i);
            EXPECT_EQ(ret, 0);
        }
        if (thread_return_value != NULL) {
            Log_Error("Thread %d returned an error\n", i);
			EXPECT_EQ(thread_return_value, (void*)NULL);
        }
    }

	test_dynamic_free_hsm_engine(t.e);

    printf("All threads have finished.\n");

	return;
}


TEST_F (HsmEngineConcurrentTest, Multi10Thread)
{
	int ret;
	int i;
    pthread_t threads[10];
	void* thread_return_value;
	//ENGINE *testEngine = NULL;
	concurrent_test t;

	test_dynamic_load_hsm_engine(&t.e);

	t.func_num = get_random_number(0, NUM_FUNCTIONS - 4);
	printf("thread_entry %d\n", t.func_num);

    // 创建4个线程
	for (int i = 0; i < 10; ++i) {
	    ret = pthread_create(&threads[i], NULL, func_entry, (void *)&t);
	    if (ret != 0) {
	        Log_Error("Error creating thread %d\n", i);
			EXPECT_EQ(ret, 0);
	    }
	}

    // 等待所有线程完成并获取返回值
    for (i = 0; i < 10; ++i) {
        ret = pthread_join(threads[i], &thread_return_value);
        if (ret != 0) {
            Log_Error("Error joining thread %d\n", i);
            EXPECT_EQ(ret, 0);
        }
        if (thread_return_value != NULL) {
            Log_Error("Thread %d returned an error\n", i);
			EXPECT_EQ(thread_return_value, (void*)NULL);
        }
    }

	test_dynamic_free_hsm_engine(t.e);

    printf("All threads have finished.\n");

	return;
}

TEST_F (HsmEngineConcurrentTest, aes10Thread)
{
	int ret;
	int i;
    pthread_t threads[10];
	void* thread_return_value;
	//ENGINE *testEngine = NULL;
	concurrent_test t;

	test_dynamic_load_hsm_engine(&t.e);

    // 创建8个线程
	for (int i = 0; i < 10; ++i) {
	    ret = pthread_create(&threads[i], NULL, test_entry_2, (void *)&t);
	    if (ret != 0) {
	        Log_Error("Error creating thread %d\n", i);
			EXPECT_EQ(ret, 0);
	    }
	}

    // 等待所有线程完成并获取返回值
    for (i = 0; i < 10; ++i) {
        ret = pthread_join(threads[i], &thread_return_value);
        if (ret != 0) {
            Log_Error("Error joining thread %d\n", i);
            EXPECT_EQ(ret, 0);
        }
        if (thread_return_value != NULL) {
            Log_Error("Thread %d returned an error\n", i);
			EXPECT_EQ(thread_return_value, (void*)NULL);
        }
    }

	test_dynamic_free_hsm_engine(t.e);

    printf("All threads have finished.\n");

	return;
}

TEST_F (HsmEngineConcurrentTest, Multi8Process)
{
	int i;
    int status;
    pid_t wpid;
	concurrent_test t;
	t.e = NULL;

    // 创建8个进程
    for (i = 0; i < 8; ++i) {
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
			// 子进程
			printf("threads %d:\n", i);
			test_entry(&t);
			exit(EXIT_SUCCESS);
        }
    }

    // 等待所有子进程结束
    while ((wpid = wait(&status)) > 0);

    printf("All process have finished.\n");

	return;
}

TEST_F (HsmEngineConcurrentTest, randomtest)
{
	concurrent_test t;
	ENGINE *testEngine = NULL;

	test_dynamic_load_hsm_engine(&testEngine);

	t.e = testEngine;

	ccm_multithread(&t);
	cmac_multithread(&t);
	skcipher_multithread(&t);
	//skcipher_multithread_2(&t);
	rsa_encrypt_multithread(&t);
	digest_multithread(&t);
	rsa_sign_multithread(&t);
	gcm_multithread(&t);
	ecdsa_sign_multithread(&t);
	eddsa_sign_multithread(&t);
	sm2_sign_multithread(&t);
	hmac_multithread(&t);
	sm2_encrypt_multithread(&t);
	sm2_keyexchange_multithread(&t);
	ecdh_multithread(&t);
	ecx_multithread(&t);

	test_dynamic_free_hsm_engine(testEngine);

    printf("All test have finished.\n");

	return;
}

