#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>

#include "openssl_provider_sample.h"

key_serial_t generate_key(uint32_t keytype, uint32_t key_bitlen, char *key_description)
{
	key_serial_t key_id;
	char key_type_string[11]; // 10个字符的十六进制值 + 终止空字符 '\0'
	char payload[100];

	sprintf(key_type_string, "0x%08X", keytype);
	key_type_string[10] = '\0';

	snprintf(payload, 100, "%s%d%s%s", "new ", key_bitlen, " keytype=", key_type_string);

	payload[99] = '\0';

	key_id = hb_st_key_search(0, NULL, key_description, 0);
	if (key_id < 0) {
		key_id = hb_st_key_add(NULL, key_description, payload, 99, 0);
		if (key_id < 0) {
			printf("generate key keyid %ld payload %s fail\n", key_id, payload);
			return -1;
		}
	} else {
		printf("search key keyid %ld payload %s\n", key_id, payload);
	}

	return key_id;
}

int invalidate_key(key_serial_t keyid)
{
	int64_t ret;

	if (keyid < 0) {
		return 0;
	}

	ret = hb_st_key_invalidate(keyid);
	if (ret) {
		printf("invalidate key id %ld fail\n", keyid);
		return -1;
	}

	return ret;
}

int hash_sample(void)
{
	const unsigned char msg[] = "Testing Hash functions";
	unsigned char hash[64];
	unsigned int hash_len;
	int ret;

	hash_len = sizeof(hash);

	ret = digest_message(HSM_PROVIDER_DGST_SHA256, msg, strlen((char *)msg), hash, &hash_len);
	if (ret) {
		printf("sha256 failed\n");
		return -1;
	}

	return 0;
}

int skcipher_sample(void)
{
	key_serial_t keyid;
	unsigned char *key;
	unsigned char *iv = (unsigned char *)"0123456789012345";
	unsigned char *plaintext = (unsigned char *)"The quick brown fox jumps over the lazy dog";
	unsigned char ciphertext[128];
	unsigned char decryptedtext[128];
	int decryptedtext_len, ciphertext_len;

	/* generate aes128 keyid */
	keyid = generate_key(TEE_TYPE_AES, 128, "skcipher-key");
	if (keyid < 0) {
		printf("generate aes128 keyid fail\n");
		return -1;
	}

	key = (unsigned char *)&keyid;

	/* Encrypt the plaintext */
	ciphertext_len = skcipher_encrypt(key, sizeof(keyid), plaintext, strlen((char *)plaintext),
	                                  iv, strlen((char *)iv), ciphertext, HSM_PROVIDER_CIPHER_CBC_AES_128);
	if (ciphertext_len < 0) {
		printf("skcipher encrypt failed\n");
		invalidate_key(keyid);
		return -2;
	}

	/* Decrypt the ciphertext */
	decryptedtext_len = skcipher_decrypt(key, sizeof(keyid), ciphertext, ciphertext_len,
	                                     iv, strlen((char *)iv), decryptedtext, HSM_PROVIDER_CIPHER_CBC_AES_128);
	if (decryptedtext_len < 0) {
		printf("skcipher decrypt failed\n");
		invalidate_key(keyid);
		return -3;
	}

	decryptedtext[decryptedtext_len] = '\0';
	printf("Decrypted text is:\n");
	printf("%s\n", decryptedtext);

	invalidate_key(keyid);

	return 0;
}

int ccm_sample(void)
{
	key_serial_t keyid;
	unsigned char *key;
	unsigned char *iv = (unsigned char *)"012345678901";
	size_t iv_len = 12;
	unsigned char *plaintext = (unsigned char *)"The quick brown fox jumps over the lazy dog";
	unsigned char *additional = (unsigned char *)"The five boxing wizards jump quickly.";
	unsigned char ciphertext[128];
	unsigned char decryptedtext[128];
	unsigned char tag[16];
	int decryptedtext_len, ciphertext_len;
	int tag_len;

	/* generate aes128 keyid */
	keyid = generate_key(TEE_TYPE_AES, 128, "ccm-key");
	if (keyid < 0) {
		printf("generate aes128 keyid fail\n");
		return -1;
	}

	key = (unsigned char *)&keyid;
	tag_len = sizeof(tag);

	/* Encrypt the plaintext */
	ciphertext_len = ccm_encrypt(plaintext, strlen((char *)plaintext),
	                             additional, strlen((char *)additional),
	                             key, sizeof(keyid),
	                             iv, iv_len,
	                             ciphertext, tag, tag_len, HSM_PROVIDER_CCM_AES_128);
	if (ciphertext_len < 0) {
		printf("Ccm encrypt failed\n");
		invalidate_key(keyid);
		return -2;
	}

	/* Decrypt the ciphertext */
	decryptedtext_len = ccm_decrypt(ciphertext, ciphertext_len,
	                                additional, strlen((char *)additional),
	                                key, sizeof(keyid),
	                                iv, iv_len,
	                                decryptedtext, tag, tag_len, HSM_PROVIDER_CCM_AES_128);
	if (decryptedtext_len < 0) {
		printf("Ccm decrypt failed\n");
		invalidate_key(keyid);
		return -3;
	}

	decryptedtext[decryptedtext_len] = '\0';
	printf("Decrypted text is:\n");
	printf("%s\n", decryptedtext);

	invalidate_key(keyid);

	return 0;
}

int hmac_sample(void)
{
	const unsigned char msg[] = "Testing HAMC functions with EVP_DigestSign";
	key_serial_t keyid;
	unsigned char hmac[64];
	size_t hmac_len;
	int ret;

	/* generate sha256 hmac keyid */
	keyid = generate_key(TEE_TYPE_HMAC_SHA256, 256, "hmac-key");
	if (keyid < 0) {
		printf("generate hmac(sha256) keyid fail\n");
		return -1;
	}

	hmac_len = sizeof(hmac);

	ret = hmac_message(keyid, msg, strlen((char *)msg), hmac, &hmac_len, HSM_PROVIDER_HMAC_SHA256);
	if (ret) {
		printf("hmac(sha256) failed\n");
		invalidate_key(keyid);
		return -2;
	}

	invalidate_key(keyid);
	return 0;
}

int rsa_sample(void)
{
	key_serial_t keyid;
	int ret;

	/* generate rsa 2048 keyid */
	keyid = generate_key(TEE_TYPE_RSA_KEYPAIR, 2048, "rsa-key");
	if (keyid < 0) {
		printf("generate rsa 2048 keyid fail\n");
		return -1;
	}

	ret = rsa_enc_test(keyid);
	if (ret) {
		printf("rsa enc test failed\n");
		invalidate_key(keyid);
		return -1;
	}

	ret = rsa_sign_test(keyid);
	if (ret) {
		printf("rsa sign test failed\n");
		invalidate_key(keyid);
		return -1;
	}

	invalidate_key(keyid);
	return 0;
}

int ed25519_sample(void)
{
	key_serial_t keyid;
	int ret;

	/* generate ed25519 keyid */
	keyid = generate_key(TEE_TYPE_ED25519_KEYPAIR, 256, "ed25519-key");
	if (keyid < 0) {
		printf("generate ed25519 keyid fail\n");
		return -1;
	}

	ret = ed25519_sign_test(keyid);
	if (ret) {
		printf("rsa encrypt failed\n");
		invalidate_key(keyid);
		return -1;
	}

	invalidate_key(keyid);
	return 0;
}

int x25519_sample(void)
{
	key_serial_t keyid1 = -1;
	key_serial_t keyid2 = -1;
	key_serial_t derive_keyid1 = -1;
	key_serial_t derive_keyid2 = -1;
	int ret;

	/* generate x25519 keyid */
	keyid1 = generate_key(TEE_TYPE_X25519_KEYPAIR, 256, "x25519-key1");
	if (keyid1 < 0) {
		printf("generate x25519 keyid fail\n");
		return -1;
	}

	keyid2 = generate_key(TEE_TYPE_X25519_KEYPAIR, 256, "x25519-key2");
	if (keyid2 < 0) {
		printf("generate x25519 keyid fail\n");
		ret = -1;
		goto err;
	}

	ret = x25519_test(keyid1, keyid2, &derive_keyid1, HSM_PROVIDER_ECX_X25519);
	if (ret) {
		printf("x25519 failed\n");
		ret = -2;
		goto err;
	}

	printf("x25519 exchange success key1 id %ld\n", derive_keyid1);

	ret = x25519_test(keyid2, keyid1, &derive_keyid2, HSM_PROVIDER_ECX_X25519);
	if (ret) {
		printf("x25519 failed\n");
		ret = -3;
		goto err;
	}

	printf("x25519 exchange success key2 id %ld\n", derive_keyid2);

	ret = 0;

err:
	invalidate_key(keyid1);
	invalidate_key(keyid2);
	invalidate_key(derive_keyid1);
	invalidate_key(derive_keyid2);
	return 0;
}

int main(int argc, char *argv[])
{
	int ret;

    ret = test_provider_load(&g_libctx);
    if (ret != 1) {
        printf("Load provider failed\n");
    }

	ret = hash_sample();
	if (ret) {
		printf("hash sample fail\n");
		ret = -1;
		goto err;
	} else {
		printf("hash sample success\n");
	}

	ret = hmac_sample();
	if (ret) {
		printf("hmac sample fail\n");
		ret = -1;
		goto err;
	} else {
		printf("hmac sample success\n");
	}

	ret = skcipher_sample();
	if (ret) {
		printf("skcipher sample fail\n");
		ret = -1;
		goto err;
	} else {
		printf("skcipher sample success\n");
	}

	ret = ccm_sample();
	if (ret) {
		printf("ccm sample fail\n");
		ret = -1;
		goto err;
	} else {
		printf("ccm sample success\n");
	}

	ret = rsa_sample();
	if (ret) {
		printf("rsa sample fail\n");
		ret = -1;
		goto err;
	} else {
		printf("rsa sample success\n");
	}

	ret = ed25519_sample();
	if (ret) {
		printf("ed25519 sample fail\n");
		ret = -1;
		goto err;
	} else {
		printf("ed25519 sample success\n");
	}

	ret = x25519_sample();
	if (ret) {
		printf("x25519 sample fail\n");
		ret = -1;
		goto err;
	} else {
		printf("x25519 sample success\n");
	}

	printf("openssl provider sample all success\n");

	ret = 0;

err:
    test_provider_free(&g_libctx);

	return ret;
}


