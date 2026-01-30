#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#include "libhb_crypto_sample.h"

key_serial_t generate_key(uint32_t keytype, uint32_t key_bitlen)
{
	key_serial_t key_id;
	char key_description[32] = {0};
	char key_type_string[11]; // 10个字符的十六进制值 + 终止空字符 '\0'
	char payload[100];
	struct timespec spec;

	clock_gettime(CLOCK_MONOTONIC, &spec);
	time_t seconds = spec.tv_sec;
	long milliseconds = spec.tv_nsec;

	snprintf(key_description, 32, "%ld.%ld", seconds, milliseconds);

	sprintf(key_type_string, "0x%08X", keytype);
	key_type_string[10] = '\0';

	snprintf(payload, 100, "%s%d%s%s", "new ", key_bitlen, " keytype=", key_type_string);

	payload[99] = '\0';

	key_id = hb_st_key_add(NULL, key_description, payload, 99, 0);
	if (key_id < 0) {
		printf("generate_key keyid %ld payload %s fail\n", key_id, payload);
		return -1;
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

int gmac_sample(void)
{
	key_serial_t keyid;
	unsigned char *iv = (unsigned char *)"0123456789012345";
	unsigned char *plaintext = (unsigned char *)"The quick brown fox jumps over the lazy dog";
	unsigned char mac[16];
	size_t mac_len;
	uint32_t algo;
	uint32_t iv_len;
	int ret;

	/* generate aes128 keyid */
	keyid = generate_key(TEE_TYPE_AES, 128);
	if (keyid < 0) {
		printf("generate aes128 keyid fail\n");
		return -1;
	}

	algo = TA_ALGO_AES_GMAC;
	iv_len = 12;
	mac_len = sizeof(mac);

	ret = gmac_test(algo, keyid, iv, iv_len, plaintext, strlen((char *)plaintext), mac, mac_len);
	if (ret != 0) {
		printf("gmac test failed\n");
	}

	invalidate_key(keyid);

	return ret;
}

int ecies_sample(void)
{
	uint32_t algo;
	key_serial_t keyid;
	int ret;
	unsigned char *plaintext = (unsigned char *)"The quick brown fox jumps over the lazy dog";

	/* generate ecc 256 keyid */
	keyid = generate_key(TEE_TYPE_ECDSA_KEYPAIR, 256);
	if (keyid < 0) {
		printf("generate ecc 256 keyid fail\n");
		return -1;
	}

	algo = TA_ALGO_ECIES_P256;

	ret = ecies_encrypt_test(algo, keyid, plaintext, strlen((char *)plaintext));
	if (ret) {
		printf("ecies test fail\n");
	}

	invalidate_key(keyid);
	return ret;
}


#ifndef CONFIG_HB_SM9_NOT_SUPPORT
int sm9_sample(void)
{
	key_serial_t masterkeyid;
	int ret;
	unsigned char *plaintext = (unsigned char *)"The quick brown fox jumps over the lazy dog";

	/* generate sm9 pke keyid */
	masterkeyid = generate_key(TEE_TYPE_SM9_PKE_KEYPAIR, 256);
	if (masterkeyid < 0) {
		printf("generate sm9 pke keyid fail\n");
		return -1;
	}

	ret = sm9_encrypt_test(masterkeyid, plaintext, strlen((char *)plaintext));
	if (ret) {
		printf("sm9 enc test failed\n");
		invalidate_key(masterkeyid);
		return -1;
	}

	invalidate_key(masterkeyid);

	/* generate sm9 dsa keyid */
	masterkeyid = generate_key(TEE_TYPE_SM9_DSA_KEYPAIR, 256);
	if (masterkeyid < 0) {
		printf("generate sm9 dsa keyid fail\n");
		return -1;
	}

	ret = sm9_sign_test(masterkeyid, plaintext, strlen((char *)plaintext));
	if (ret) {
		printf("sm9 sign test failed\n");
		invalidate_key(masterkeyid);
		return -1;
	}

	invalidate_key(masterkeyid);

	/* generate sm9 kep keyid */
	masterkeyid = generate_key(TEE_TYPE_SM9_KEP_KEYPAIR, 256);
	if (masterkeyid < 0) {
		printf("generate sm9 kep keyid fail\n");
		return -1;
	}

	ret = sm9_keyexchange_test(masterkeyid);
	if (ret) {
		printf("sm9 keyexchange test failed\n");
		invalidate_key(masterkeyid);
		return -1;
	}

	invalidate_key(masterkeyid);

	return 0;
}
#endif /* CONFIG_HB_SM9_NOT_SUPPORT */

int main(int argc, char *argv[])
{
	int ret;

	ret = gmac_sample();
	if (ret) {
		printf("gmac sample fail\n");
		return -1;
	} else {
		printf("gmac sample success\n");
	}

	ret = ecies_sample();
	if (ret) {
		printf("ecies sample fail\n");
		return -1;
	} else {
		printf("ecies sample success\n");
	}

#ifndef CONFIG_HB_SM9_NOT_SUPPORT
	ret = sm9_sample();
	if (ret) {
		printf("sm9 sample fail\n");
		return -1;
	} else {
		printf("sm9 sample success\n");
	}
#endif /* CONFIG_HB_SM9_NOT_SUPPORT */

	printf("libhb_crypto sample all success\n");

	ret = 0;

	return ret;
}


