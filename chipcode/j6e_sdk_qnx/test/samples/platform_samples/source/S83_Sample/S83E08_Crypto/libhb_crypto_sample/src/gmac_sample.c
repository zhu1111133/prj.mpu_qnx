#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>

#include "libhb_crypto_sample.h"

int gmac_test(uint32_t algo, key_serial_t keyid, uint8_t *iv, uint32_t iv_len,
              uint8_t *message, size_t msg_len, uint8_t *gmac, size_t gmac_len)
{
	int ret = 0;
	hb_gmac_config gmac_config;

	gmac_config.algo = algo;
	gmac_config.key = (uint8_t *)&keyid;
	gmac_config.keylen = sizeof(keyid);
	gmac_config.iv = iv;
	gmac_config.ivlen = iv_len;

	ret = hb_crypto_gmac_generate(&gmac_config, message, msg_len, gmac, &gmac_len);
	if (ret != 0) {
		printf("gmac generate fail\n");
	}

	return ret;
}


