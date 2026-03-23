#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#include "libhb_crypto_sample.h"

int sm9_encrypt_test(key_serial_t masterkeyid, uint8_t *pt, size_t pt_len)
{
	int ret = 0;
	struct hb_crypto_st context;
	hb_sm9_config sm9_enc_config;
	unsigned char *id = (unsigned char *)"Sm9 encrypt test id";
	size_t id_len;
	uint8_t *ct = NULL;
	size_t ct_len;
	uint8_t *dec_pt = NULL;
	size_t dec_pt_len;

	id_len = strlen((const char *)id);

	/* encrypt */
	memset(&sm9_enc_config, 0, sizeof(sm9_enc_config));
	sm9_enc_config.algo = TA_ALGO_SM9_PKE;
	sm9_enc_config.mode = EN_MODE_ENCRYPT;
	sm9_enc_config.master_key = (uint8_t *)&masterkeyid;
	sm9_enc_config.master_keylen = sizeof(masterkeyid);
	sm9_enc_config.id = id;
	sm9_enc_config.id_len = id_len;

	ct_len = pt_len + 96;
	ct = (uint8_t *)malloc(ct_len);
	if (ct == NULL) {
		printf("sm9 malloc %ld memory fail\n", ct_len);
		return -1;
	}

	ret = hb_crypto_sm9_init(&context, &sm9_enc_config);
	if (ret != 0) {
		printf("sm9 encrypt init fail 0x%x\n", ret);
		goto err;
	}

	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
	if (ret != 0) {
		printf("sm9 encrypt fail 0x%x\n", ret);
		hb_crypto_sm9_destroy(&context);
		goto err;
	}

	hb_crypto_sm9_destroy(&context);

	/* decrypt */
	memset(&sm9_enc_config, 0, sizeof(sm9_enc_config));
	sm9_enc_config.algo = TA_ALGO_SM9_PKE;
	sm9_enc_config.mode = EN_MODE_DECRYPT;
	sm9_enc_config.master_key = (uint8_t *)&masterkeyid;
	sm9_enc_config.master_keylen = sizeof(masterkeyid);
	sm9_enc_config.id = id;
	sm9_enc_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_enc_config);
	if (ret != 0) {
		printf("sm9 decrypt init fail 0x%x\n", ret);
		goto err;
	}

	dec_pt_len = pt_len;
	dec_pt = (uint8_t *)malloc(pt_len);
	if (dec_pt == NULL) {
		printf("sm9 malloc %ld memory fail\n", pt_len);
		goto err;
	}

	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
	if (ret != 0) {
		printf("sm9 decrypt fail 0x%x\n", ret);
		hb_crypto_sm9_destroy(&context);
		goto err;
	}

	hb_crypto_sm9_destroy(&context);

	if ((dec_pt_len != pt_len) || (memcmp(pt, dec_pt, pt_len) != 0)) {
		printf("sm9 plain text check fail %ld %ld\n", pt_len, dec_pt_len);
		goto err;
	}

	dec_pt[dec_pt_len] = '\0';
	printf("sm9 decrypted text is:\n");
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

int sm9_sign_test(key_serial_t masterkeyid, uint8_t *msg, size_t msg_len)
{
	int ret = 0;
	struct hb_crypto_st context;
	hb_sm9_config sm9_sig_config;
	uint8_t sig[97] = {0};
	size_t sig_len = sizeof(sig);
	uint8_t result;
	unsigned char *id = (unsigned char *)"Sm9 sign test id";
	size_t id_len = strlen((const char *)id);

	/* sign */
	memset(&sm9_sig_config, 0, sizeof(sm9_sig_config));
	sm9_sig_config.algo = TA_ALGO_SM9_DSA;
	sm9_sig_config.mode = EN_MODE_SIGN;
	sm9_sig_config.master_key = (uint8_t *)&masterkeyid;
	sm9_sig_config.master_keylen = sizeof(masterkeyid);
	sm9_sig_config.id = id;
	sm9_sig_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_sig_config);
	if (ret != 0) {
		printf("sm9 sign init fail\n");
		return ret;
	}

	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sig, &sig_len);
	if (ret != 0) {
		printf("sm9 sign fail\n");
		hb_crypto_sm9_destroy(&context);
		return ret;
	}

	hb_crypto_sm9_destroy(&context);

	/* VERIFY */
	memset(&sm9_sig_config, 0, sizeof(sm9_sig_config));
	sm9_sig_config.algo = TA_ALGO_SM9_DSA;
	sm9_sig_config.mode = EN_MODE_VERIFY;
	sm9_sig_config.master_key = (uint8_t *)&masterkeyid;
	sm9_sig_config.master_keylen = sizeof(masterkeyid);
	sm9_sig_config.id = id;
	sm9_sig_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_sig_config);
	if (ret != 0) {
		printf("sm9 verify init fail\n");
		return ret;
	}

	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sig, sig_len, &result);
	if (ret != 0 || result != 0) {
		printf("sm9 verify fail %d %d\n", ret, result);
		hb_crypto_sm9_destroy(&context);
		return ret;
	}

	hb_crypto_sm9_destroy(&context);

	return ret;
}

static key_serial_t sm9_generate_tmp_key(key_serial_t masterkey_id, uint8_t *id, uint32_t id_len)
{
	key_serial_t eph_keyid;
	char sm9_kep_tmp_key_payload[100];
	char key_description[32] = {0};

	struct timespec spec;

	clock_gettime(CLOCK_MONOTONIC, &spec);
	time_t seconds = spec.tv_sec;
	long milliseconds = spec.tv_nsec;

	snprintf(key_description, 32, "%ld.%ld", seconds, milliseconds);

	memset(sm9_kep_tmp_key_payload, 0, sizeof(sm9_kep_tmp_key_payload));

	snprintf(sm9_kep_tmp_key_payload, 100, "%s%s0x%lx%s0x%lx%s0x%x", "new 256 keytype=0xA100004d",
	         " masterkeyid=", masterkey_id, " idaddr=", (int64_t)&id[0], " idsize=", id_len);
	sm9_kep_tmp_key_payload[99] = '\0';

	eph_keyid = hb_st_key_add(NULL, key_description, sm9_kep_tmp_key_payload, strlen(sm9_kep_tmp_key_payload), 0);

	if (eph_keyid < 0) {
		printf("sm9 generate tmp keyid 0x%lx fail\n", eph_keyid);
		return -1;
	}

	return eph_keyid;
}

int sm9_keyexchange_test(key_serial_t masterkeyid)
{
	int ret = 0;
	struct hb_crypto_st context;
	hb_sm9_config sm9_kpp_config;
	sm9_kep_param sm9_params;
	key_serial_t own_eph_keyid = -1;
	key_serial_t peer_eph_keyid = -1;
	key_serial_t eph_keyid1 = -1;
	key_serial_t eph_keyid2 = -1;
	key_serial_t derived_key1 = -1;
	key_serial_t derived_key2 = -1;
	uint32_t out_len1;
	uint32_t out_len2;
	unsigned char *id1 = (unsigned char *)"Sm9 sign test id1";
	size_t id1_len = strlen((const char *)id1);
	unsigned char *id2 = (unsigned char *)"Sm9 sign test id2";
	size_t id2_len = strlen((const char *)id2);

	/* generate sm9 temporary keyid */
	eph_keyid1 = sm9_generate_tmp_key(masterkeyid, id2, id2_len);
	eph_keyid2 = sm9_generate_tmp_key(masterkeyid, id1, id1_len);

	if (eph_keyid1 < 0 || eph_keyid2 < 0) {
		printf("sm9 kep generate tmp key fail\n");
		return -1;
	}

	/* initiator */
	memset(&sm9_kpp_config, 0, sizeof(sm9_kpp_config));
	sm9_kpp_config.algo = TA_ALGO_SM9_KEP;
	sm9_kpp_config.mode = EN_MODE_DERIVE;
	sm9_kpp_config.master_key = (uint8_t *)&masterkeyid;
	sm9_kpp_config.master_keylen = sizeof(masterkeyid);
	sm9_kpp_config.id = id1;
	sm9_kpp_config.id_len = id1_len;

	ret = hb_crypto_sm9_init(&context, &sm9_kpp_config);
	if (ret != 0) {
		printf("sm9 exchange init fail\n");
		goto err;
	}

	own_eph_keyid = eph_keyid1;
	peer_eph_keyid = eph_keyid2;

	sm9_params.role = SM9_INITIATOR;
	sm9_params.peer_id = id2;
	sm9_params.peer_idlen = id2_len;
	sm9_params.own_eph_key = (uint8_t *)&own_eph_keyid;
	sm9_params.own_eph_keylen = sizeof(own_eph_keyid);
	sm9_params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
	sm9_params.peer_eph_keylen = sizeof(peer_eph_keyid);

	out_len1 = 32;

	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key1, &out_len1);
	if (ret != 0) {
		printf("sm9 exchange fail\n");
		hb_crypto_sm9_destroy(&context);
		goto err;
	}

	hb_crypto_sm9_destroy(&context);
	printf("sm9 exchange success key1 id %ld\n", derived_key1);

	/* responder */
	memset(&sm9_kpp_config, 0, sizeof(sm9_kpp_config));
	sm9_kpp_config.algo = TA_ALGO_SM9_KEP;
	sm9_kpp_config.mode = EN_MODE_DERIVE;
	sm9_kpp_config.master_key = (uint8_t *)&masterkeyid;
	sm9_kpp_config.master_keylen = sizeof(masterkeyid);
	sm9_kpp_config.id = id2;
	sm9_kpp_config.id_len = id2_len;

	ret = hb_crypto_sm9_init(&context, &sm9_kpp_config);
	if (ret != 0) {
		printf("sm9 exchange init fail\n");
		goto err;
	}

	own_eph_keyid = eph_keyid2;
	peer_eph_keyid = eph_keyid1;

	sm9_params.role = SM9_RESPONDER;
	sm9_params.peer_id = id1;
	sm9_params.peer_idlen = id1_len;
	sm9_params.own_eph_key = (uint8_t *)&own_eph_keyid;
	sm9_params.own_eph_keylen = sizeof(own_eph_keyid);
	sm9_params.peer_eph_key = (uint8_t *)&peer_eph_keyid;
	sm9_params.peer_eph_keylen = sizeof(peer_eph_keyid);

	out_len2 = 32;

	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, (unsigned char *)&derived_key2, &out_len2);
	if (ret != 0) {
		printf("sm9 exchange fail\n");
		hb_crypto_sm9_destroy(&context);
		goto err;
	}

	hb_crypto_sm9_destroy(&context);
	printf("sm9 exchange success key2 id %ld\n", derived_key2);

err:

	if (eph_keyid1 >= 0) {
		invalidate_key(eph_keyid1);
	}

	if (eph_keyid2 >= 0) {
		invalidate_key(eph_keyid2);
	}

	if (derived_key1 >= 0) {
		invalidate_key(derived_key1);
	}

	if (derived_key2 >= 0) {
		invalidate_key(derived_key2);
	}

	return ret;
}


