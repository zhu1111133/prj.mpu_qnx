#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>

#include "libhb_crypto_sample.h"

int ecies_encrypt_test(uint32_t algo, key_serial_t keyid, uint8_t *pt, size_t pt_len)
{
	int ret = 0;
	hb_ecies_config ecies_config;
	unsigned char *share_info1 = (unsigned char *)"The ECIES share info 1";
	uint32_t share_info1_len;
	unsigned char *share_info2 = (unsigned char *)"The ECIES share info 2";
	uint32_t share_info2_len;
	uint8_t *ct = NULL;
	size_t ct_len;
	uint8_t *dec_pt = NULL;
	size_t dec_pt_len;

	memset(&ecies_config, 0, sizeof(ecies_config));
	ecies_config.key = (uint8_t *)&keyid;
	ecies_config.keylen = sizeof(keyid);
	ecies_config.algo = algo;
	ecies_config.mode = EN_MODE_ENCRYPT;

	ecies_config.ecies_param.hmac_key_len = 128;
	ecies_config.ecies_param.hmac_hash_mode = TA_ALGO_SHA256;
	ecies_config.ecies_param.kdf_hash_mode = TA_ALGO_SHA256;

	share_info1_len = strlen((const char *)share_info1);
	share_info2_len = strlen((const char *)share_info2);
	ecies_config.ecies_param.kdf_share_info_data = share_info1;
	ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
	ecies_config.ecies_param.hmac_share_info_data = share_info2;
	ecies_config.ecies_param.hmac_share_info_len = share_info2_len;

	ct_len = pt_len + 200;
	ct = (uint8_t *)malloc(ct_len);
	if (ct == NULL) {
		printf("ecies malloc %ld memory fail\n", ct_len);
		return -1;
	}

	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
	if (ret != 0) {
		printf("ecies encrypt fail\n");
		goto err;
	}

	dec_pt = (uint8_t *)malloc(pt_len);
	if (dec_pt == NULL) {
		printf("ecies malloc %ld memory fail\n", pt_len);
		ret = -2;
		goto err;
	}
	dec_pt_len = pt_len;

	memset(&ecies_config, 0, sizeof(ecies_config));
	ecies_config.key = (uint8_t *)&keyid;
	ecies_config.keylen = sizeof(keyid);
	ecies_config.algo = algo;
	ecies_config.mode = EN_MODE_DECRYPT;

	ecies_config.ecies_param.hmac_key_len = 128;
	ecies_config.ecies_param.hmac_hash_mode = TA_ALGO_SHA256;
	ecies_config.ecies_param.kdf_hash_mode = TA_ALGO_SHA256;

	share_info1_len = strlen((const char *)share_info1);
	share_info2_len = strlen((const char *)share_info2);
	ecies_config.ecies_param.kdf_share_info_data = share_info1;
	ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
	ecies_config.ecies_param.hmac_share_info_data = share_info2;
	ecies_config.ecies_param.hmac_share_info_len = share_info2_len;

	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
	if (ret != 0) {
		ret = -3;
		printf("ecies decrypt fail\n");
		goto err;
	}

	if ((dec_pt_len != pt_len) || (memcmp(pt, dec_pt, pt_len) != 0)) {
		printf("ecies plain text check fail %ld %ld\n", pt_len, dec_pt_len);
		ret = -4;
		goto err;
	}

	dec_pt[dec_pt_len] = '\0';
	printf("ECIES decrypted text is:\n");
	printf("%s\n", dec_pt);

err:
	if (ct) {
		free(ct);
	}
	if (dec_pt) {
		free(dec_pt);
	}
	return ret;
}


