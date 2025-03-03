#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#include <openssl/evp.h>
#include <openssl/engine.h>
#include <hb_key_manager.h>
#include <hb_st_key_manager.h>
#include <hsm_engine.h>

#include "common_test.h"

const char* curve_string[] = {"P256", "P384", "P521", "SM2", "25519", "448"};
const char *engine_hsm_id = "hsm_engine";

#define TEE_ALG_SHA256                          0x50000004
#define HSM_KEY_TYPE_HMAC            			37

// 设置密码和盐值
//const char *password = "my_secret_password";
const unsigned char *salt = (const unsigned char *)"my_salt";

// 设置迭代次数、密钥长度和哈希函数
int iterations = 1; // 推荐使用至少 10000 次迭代
int kdf_length = 32;	// 密钥长度，单位为字节

int32_t get_random(void *buf, size_t len)
{
	int res = 0;
	int fd = -1;
	size_t read_len = 0;

	fd = open("/dev/urandom", O_RDONLY, 0);
	if (fd < 0) {
		printf("open /dev/urandom error\n");
		return -1;
	}

	read_len = read(fd, buf, len);
	if (read_len != len) {
		printf("read random error\n");
		res = -2;
	}

	close(fd);

	return res;
}

//get random value in [1,max_number]
uint32_t get_random_number(uint32_t max_number)
{
    uint32_t i = 34;

    get_random((uint8_t *)&i, sizeof(i));

    i = i % (max_number + 1);
    if(0 == i)
    {
        i = 1;
    }

    return i;
}

void print_buffer(const char *desc, const unsigned char *buffer, size_t len)
{
    size_t i;

    printf("%s:\n", desc);
    for (i = 0; i < len; i++) {
        printf("%02x ", buffer[i]);
        if ((i % 16) == 15) {
            printf("\n");
        }
    }
    if ((i % 16) != 0) {
        printf("\n");
    }
}

static key_serial_t crypto_import_key(uint32_t keytype, const uint8_t *key, uint32_t key_bitlen, uint32_t key_payloadlen)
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

	if (key_id > 0) {
		printf("import key id %ld success\n", key_id);
		ret = key_id;
	} else {
		printf("import key id %ld fail\n", key_id);
		ret = -6;
	}

exit:
	if (key_meta_data) {
		free(key_meta_data);
		key_meta_data = NULL;
	}
	return ret;
}

#if 0
static key_serial_t crypto_generate_key(uint32_t keytype, uint32_t key_bitlen)
{
	key_serial_t key_id;
	char key_description[16] = {0};
	char key_type_string[11]; // 10个字符的十六进制值 + 终止空字符 '\0'
	char payload[100];

	sprintf(key_type_string, "0x%08X", keytype);
	key_type_string[10] = '\0';

    snprintf(payload, 100, "%s%d%s%s", "new ", key_bitlen, " keytype=", key_type_string);

	//Log_Error("payload:%s\n", payload);

	get_random((unsigned char *)key_description, sizeof(15));
	key_description[15] = '\0';

	//Log_Error("payload:%s\n", payload);
	payload[99] = '\0';

	key_id = hb_st_key_add(NULL, key_description, payload, 99, 0);
	if (key_id < 0) {
		Log_Error("%s %d: crypto_generate_key keyid 0x%lx fail\n", __func__, __LINE__, key_id);
		return -1;
	}

	printf("crypto generate key id %ld success\n", key_id);

	return key_id;
}
#endif

static int crypto_invalidate_key(key_serial_t keyid)
{
	int64_t ret;

	ret = hb_st_key_invalidate(keyid);
	if (ret) {
		Log_Error("%s %d: invalidate key id %ld fail\n", __func__, __LINE__, keyid);
	}

	printf("invalidate key id %ld success\n", keyid);

	return ret;
}

key_serial_t crypto_generate_key(uint32_t keytype, uint32_t key_bitlen)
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

	printf("crypto generate key id %ld success\n", key_id);

	return key_id;
}

static key_serial_t sm9_generate_tmp_key(key_serial_t masterkey_id, uint8_t *id, uint32_t id_len)
{
	key_serial_t eph_keyid;
    char sm9_kep_tmp_key_payload[100];
	char key_description[40] = {0};

	struct timespec spec;

	clock_gettime(CLOCK_MONOTONIC, &spec);
	time_t seconds = spec.tv_sec;
	long milliseconds = spec.tv_nsec;

    snprintf(key_description, 40, "%ld.%ld.%d.%ld", seconds, milliseconds, getpid(), gettid());

	memset(sm9_kep_tmp_key_payload, 0, sizeof(sm9_kep_tmp_key_payload));

    snprintf(sm9_kep_tmp_key_payload, 100, "%s%s0x%lx%s0x%lx%s0x%x", "new 256 keytype=0xA100004d",
    		" masterkeyid=", masterkey_id, " idaddr=", (int64_t)&id[0], " idsize=", id_len);
	sm9_kep_tmp_key_payload[99] = '\0';

	printf("sm9_kep_tmp_key_payload %s\n", sm9_kep_tmp_key_payload);

	eph_keyid = hb_st_key_add(NULL, key_description, sm9_kep_tmp_key_payload, strlen(sm9_kep_tmp_key_payload), 0);

	if (eph_keyid < 0) {
		Log_Error("%s %d: sm9 generate tmp keyid 0x%lx fail\n", __func__, __LINE__, eph_keyid);
		return -1;
	}

	printf("sm9 generate tmp key id %ld success\n", eph_keyid);

	return eph_keyid;
}


static int hsm_pbkdf2(key_serial_t password_id, key_serial_t *key_id)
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

static int test_load_hsm_engine(ENGINE **e)
{
	int ret = 0;
	ENGINE *engine = NULL;

	OpenSSL_add_all_ciphers();
	OpenSSL_add_all_digests();

	ENGINE_load_dynamic();
	//ENGINE_load_builtin_engines();

    engine = ENGINE_by_id(engine_hsm_id);
    if (engine) {
    } else {
		ENGINE_load_dynamic();
		//ENGINE_load_builtin_engines();
		engine = ENGINE_by_id(engine_hsm_id);
		/* the engine isn't available */
		if (engine == NULL) {
			Log_Error("failed to find hsm engine!\n");
			return -1;
		}
    }

	*e = engine;

	return ret;
}

static void test_free_hsm_engine(ENGINE *e)
{
	/* Release the structural reference from ENGINE_by_id() */
	ENGINE_free(e);
}

static int test_hmac_oneshot(const EVP_MD *md, ENGINE *e, uint8_t *key, uint32_t keylen,
						 unsigned char *msg, size_t len, unsigned char *prev, unsigned int *prevLen)
{
    int ret;
    EVP_MD_CTX *ctx;
	EVP_PKEY   *pkey = NULL;
    unsigned char mac[64] = {0};
    size_t mac_len = sizeof(mac);

    ctx = EVP_MD_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	pkey = EVP_PKEY_new_mac_key(EVP_PKEY_HMAC, e, key, keylen);
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: new hmac pkey ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

	ret = EVP_DigestSignInit(ctx, NULL, md, e, pkey);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

	ret = EVP_DigestSign(ctx, mac, &mac_len, msg, len);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

    //PRINT_BUFFER("HMAC", mac, mac_len);

    if (*prevLen == 0) {
		/* store the result */
        memcpy(prev, mac, mac_len);
        *prevLen = mac_len;
		ret = 0;
    }
    else {
		/* compare the result */
        if (memcmp(mac, prev, *prevLen) != 0) {
			Log_Error("%s %d:hmac result mismatch\n", __func__, __LINE__);
			//PRINT_BUFFER("expect", prev, *prevLen);
			//PRINT_BUFFER("actual", mac, mac_len);
            ret = -1;
        }
        else {
			ret = 0;
        }
    }

err:

    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(pkey);
	return ret;
}

//派生后，比较派生结果
static int test_share_secret_compare(key_serial_t hsm_sc_keyid1, key_serial_t hsm_sc_keyid2)
{
	int 		ret;
	key_serial_t	hsm_kdf_keyid1 = -1;
	key_serial_t	hsm_kdf_keyid2 = -1;
	const char *msg = "abc";
	unsigned char	hmac[32] = {0};
	unsigned int	hmac_len = 0;
	ENGINE *e;

	ret = test_load_hsm_engine(&e);
	if (ret) {
		Log_Error("%s %d: load hsm engine fail\n", __func__, __LINE__);
		return -1;
	}

	ret = hsm_pbkdf2(hsm_sc_keyid1, &hsm_kdf_keyid1);
    if (ret) {
        Log_Error("hsm pbkdf2 key1 failed\n");
        return -1;
    }

	printf("hsm key1 hmac success %ld\n", hsm_kdf_keyid1);

	hmac_len = 0;
	ret = test_hmac_oneshot(EVP_sha256(), e, (uint8_t *)&hsm_kdf_keyid1, sizeof(hsm_kdf_keyid1), (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
    if (ret) {
        Log_Error("hsm key1 hmac fail\n");
        ret = -1;
		goto exit;
    }

	ret = hsm_pbkdf2(hsm_sc_keyid2, &hsm_kdf_keyid2);
    if (ret) {
        Log_Error("hsm pbkdf2 key2 failed\n");
        ret = -1;
		goto exit;
    }

	printf("hsm key2 hmac success %ld\n", hsm_kdf_keyid2);

	ret = test_hmac_oneshot(EVP_sha256(), e, (uint8_t *)&hsm_kdf_keyid2, sizeof(hsm_kdf_keyid2), (uint8_t *)msg, strlen(msg), hmac, &hmac_len);
    if (ret) {
        Log_Error("hsm key2 hmac fail\n");
        ret = -1;
		goto exit;
    }

	ret = 0;

exit:

	test_free_hsm_engine(e);
	if (hsm_kdf_keyid1 >= 0)
		crypto_invalidate_key(hsm_kdf_keyid1);
	if (hsm_kdf_keyid2 >= 0)
		crypto_invalidate_key(hsm_kdf_keyid2);

	return ret;
}

int test_sm9_encrypt_decrypt(uint8_t *id, size_t id_len, uint8_t *pt, size_t pt_len)
{
    int ret = 0;
	struct hb_crypto_st context;
	hb_sm9_config sm9_enc_config;
	key_serial_t keyid = -1;
	uint8_t 	*ct = NULL;
	size_t 		ct_len;
	uint8_t 	*dec_pt = NULL;
	size_t 		dec_pt_len;

	printf("********************************************************************************\n");
	printf("SM9 encrypt hsm test: msg len %ld id len %ld\n", pt_len, id_len);
	printf("********************************************************************************\n");

	keyid = crypto_generate_key(TEE_TYPE_SM9_PKE_KEYPAIR, 256);
	if (keyid < 0) {
		Log_Error("%s %d: sm9 generate key fail\n", __func__, __LINE__);
		return -1;
	}

	/* encrypt */
	memset(&sm9_enc_config, 0, sizeof(sm9_enc_config));
	sm9_enc_config.algo = TA_ALGO_SM9_PKE;
	sm9_enc_config.mode = EN_MODE_ENCRYPT;
	sm9_enc_config.master_key = (uint8_t *)&keyid;
	sm9_enc_config.master_keylen = sizeof(keyid);
	sm9_enc_config.id = id;
	sm9_enc_config.id_len = id_len;

	ct = (uint8_t *)malloc(pt_len + 100);
	if (ct == NULL) {
		Log_Error("%s %d: sm9 malloc ct fail\n", __func__, __LINE__);
		ret= -4;
		goto err;
	}

	ct_len = pt_len + 100;

	ret = hb_crypto_sm9_init(&context, &sm9_enc_config);
    if (ret != 0) {
		Log_Error("%s %d: sm9 encrypt init fail 0x%x\n", __func__, __LINE__, ret);
		goto err;
    }

	ret = hb_crypto_sm9_encrypt(&context, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		Log_Error("%s %d: sm9 encrypt fail 0x%x\n", __func__, __LINE__, ret);
		hb_crypto_sm9_destroy(&context);
		goto err;
    }

	hb_crypto_sm9_destroy(&context);

	//Log_Debug("sm9 encrypt success pt len %ld, ct len %ld\n", pt_len, ct_len);

	/* decrypt */
	memset(&sm9_enc_config, 0, sizeof(sm9_enc_config));
	sm9_enc_config.algo = TA_ALGO_SM9_PKE;
	sm9_enc_config.mode = EN_MODE_DECRYPT;
	sm9_enc_config.master_key = (uint8_t *)&keyid;
	sm9_enc_config.master_keylen = sizeof(keyid);
	sm9_enc_config.id = id;
	sm9_enc_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_enc_config);
    if (ret != 0) {
		Log_Error("%s %d: sm9 decrypt init fail 0x%x\n", __func__, __LINE__, ret);
		goto err;
    }

	dec_pt = (uint8_t *)malloc(pt_len);
	if (ct == NULL) {
		Log_Error("%s %d: sm9 malloc fail\n", __func__, __LINE__);
		ret= -6;
		goto err;
	}
	dec_pt_len = ct_len;

	ret = hb_crypto_sm9_decrypt(&context, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		Log_Error("%s %d: sm9 decrypt fail 0x%x\n", __func__, __LINE__, ret);
		hb_crypto_sm9_destroy(&context);
		goto err;
    }

	hb_crypto_sm9_destroy(&context);

	if ((dec_pt_len != pt_len) || (memcmp(pt, dec_pt, pt_len) != 0)) {
		Log_Error("%s %d: sm9 plain text check fail %ld %ld\n", __func__, __LINE__, pt_len, dec_pt_len);
		ret = -7;
		goto err;
	}


err:
#ifndef QEMU_ENV
	if (keyid >= 0)
		crypto_invalidate_key(keyid);
#endif
	if (ct)
		free(ct);
	if (dec_pt)
		free(dec_pt);
	return ret;
}

int test_sm9_sign_verify(uint8_t *id, size_t id_len, uint8_t *msg, size_t msg_len)
{
    int ret = 0;
	struct hb_crypto_st context;
	hb_sm9_config sm9_sig_config;
	key_serial_t keyid = -1;
	uint8_t 	sig[97] = {0};
	size_t 		sig_len = sizeof(sig);
	uint8_t		result;

	printf("********************************************************************************\n");
	printf("SM9 sign hsm test: msg len %ld id len %ld\n", msg_len, id_len);
	printf("********************************************************************************\n");

	keyid = crypto_generate_key(TEE_TYPE_SM9_DSA_KEYPAIR, 256);
	if (keyid < 0) {
		Log_Error("%s %d: sm9 sign generate key fail\n", __func__, __LINE__);
		return -1;
	}

	/* sign */
	memset(&sm9_sig_config, 0, sizeof(sm9_sig_config));
	sm9_sig_config.algo = TA_ALGO_SM9_DSA;
	sm9_sig_config.mode = EN_MODE_SIGN;
	sm9_sig_config.master_key = (uint8_t *)&keyid;
	sm9_sig_config.master_keylen = sizeof(keyid);
	sm9_sig_config.id = id;
	sm9_sig_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_sig_config);
    if (ret != 0) {
		Log_Error("%s %d: sm9 sign init fail\n", __func__, __LINE__);
		goto err;
    }

	ret = hb_crypto_sm9_sign(&context, msg, msg_len, sig, &sig_len);
    if (ret != 0) {
		Log_Error("%s %d: sm9 sign fail\n", __func__, __LINE__);
		hb_crypto_sm9_destroy(&context);
		goto err;
    }

	hb_crypto_sm9_destroy(&context);

	/* VERIFY */
	memset(&sm9_sig_config, 0, sizeof(sm9_sig_config));
	sm9_sig_config.algo = TA_ALGO_SM9_DSA;
	sm9_sig_config.mode = EN_MODE_VERIFY;
	sm9_sig_config.master_key = (uint8_t *)&keyid;
	sm9_sig_config.master_keylen = sizeof(keyid);
	sm9_sig_config.id = id;
	sm9_sig_config.id_len = id_len;

	ret = hb_crypto_sm9_init(&context, &sm9_sig_config);
    if (ret != 0) {
		Log_Error("%s %d: sm9 verify init fail\n", __func__, __LINE__);
		goto err;
    }

	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sig, sig_len, &result);
    if (ret != 0 || result != 0) {
		Log_Error("%s %d: sm9 verify fail %d %d\n", __func__, __LINE__, ret, result);
		hb_crypto_sm9_destroy(&context);
		goto err;
    }

//	sig[10] = sig[10] + 1;

//	ret = hb_crypto_sm9_verify(&context, msg, msg_len, sig, sig_len, &result);
//    if (ret == 0 && result == 0) {
//		Log_Error("%s %d: sm9 verify fail %d %d\n", __func__, __LINE__, ret, result);
//		hb_crypto_sm9_destroy(&context);
//		ret = 101;
//		goto err;
//    } else {
//		ret = 0;
//    }

	hb_crypto_sm9_destroy(&context);

err:
#ifndef QEMU_ENV
	if (keyid >= 0)
		crypto_invalidate_key(keyid);
#endif
	return ret;
}

int test_sm9_keyexchange(uint8_t *id1, size_t id1_len, uint8_t *id2, size_t id2_len, int derive_key_len)
{
    int ret = 0;
	struct hb_crypto_st context;
	hb_sm9_config sm9_kpp_config;
	sm9_kep_param sm9_params;
	key_serial_t keyid;
	key_serial_t own_eph_keyid = -1;
	key_serial_t peer_eph_keyid = -1;
	key_serial_t eph_keyid1 = -1;
	key_serial_t eph_keyid2 = -1;
	key_serial_t 	derived_key1 = -1;
	key_serial_t 	derived_key2 = -1;
	uint32_t 	out_len1;
	uint32_t 	out_len2;
	unsigned char derived_key[32];

	printf("********************************************************************************\n");
	printf("SM9 key exchange hsm test: id1 len %ld id2 len %ld key len %d\n", id1_len, id2_len, derive_key_len);
	printf("********************************************************************************\n");

	keyid = crypto_generate_key(TEE_TYPE_SM9_KEP_KEYPAIR, 256);
	if (keyid < 0) {
		Log_Error("%s %d: sm9 exchange generate key fail\n", __func__, __LINE__);
		return -1;
	}

#ifndef QEMU_ENV
	eph_keyid1 = sm9_generate_tmp_key(keyid, id2, id2_len);
	eph_keyid2 = sm9_generate_tmp_key(keyid, id1, id1_len);
#else
	eph_keyid1 = 278;
	eph_keyid2 = 178;
#endif
	if (eph_keyid1 < 0 || eph_keyid2 < 0) {
		Log_Error("%s %d: sm9 kep generate tmp key fail\n", __func__, __LINE__);
		return -1;
	}

	out_len1 = derive_key_len;
	out_len2 = derive_key_len;

	/* initiator */
	memset(&sm9_kpp_config, 0, sizeof(sm9_kpp_config));
	sm9_kpp_config.algo = TA_ALGO_SM9_KEP;
	sm9_kpp_config.mode = EN_MODE_DERIVE;
	sm9_kpp_config.master_key = (uint8_t *)&keyid;
	sm9_kpp_config.master_keylen = sizeof(keyid);
	sm9_kpp_config.id = id1;
	sm9_kpp_config.id_len = id1_len;

	ret = hb_crypto_sm9_init(&context, &sm9_kpp_config);
    if (ret != 0) {
		Log_Error("%s %d: sm9 exchange init fail\n", __func__, __LINE__);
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

	memset(derived_key, 0 ,sizeof(derived_key));

	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, derived_key, &out_len1);
    if (ret != 0) {
		Log_Error("%s %d: sm9 exchange fail\n", __func__, __LINE__);
		hb_crypto_sm9_destroy(&context);
		goto err;
    }

	hb_crypto_sm9_destroy(&context);

	if (out_len1 != sizeof(derived_key1)) {
		Log_Error("%s %d: sm9 exchange key len check fail %d %ld\n", __func__, __LINE__, out_len1, sizeof(derived_key1));
		ret = -6;
		goto err;
	}

	derived_key1 = *(key_serial_t *)derived_key;

	/* responder */
	memset(&sm9_kpp_config, 0, sizeof(sm9_kpp_config));
	sm9_kpp_config.algo = TA_ALGO_SM9_KEP;
	sm9_kpp_config.mode = EN_MODE_DERIVE;
	sm9_kpp_config.master_key = (uint8_t *)&keyid;
	sm9_kpp_config.master_keylen = sizeof(keyid);
	sm9_kpp_config.id = id2;
	sm9_kpp_config.id_len = id2_len;

	ret = hb_crypto_sm9_init(&context, &sm9_kpp_config);
    if (ret != 0) {
		Log_Error("%s %d: sm9 exchange init fail\n", __func__, __LINE__);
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

	memset(derived_key, 0 ,sizeof(derived_key));

	ret = hb_crypto_sm9_keyexchange(&context, &sm9_params, derived_key, &out_len2);
    if (ret != 0) {
		Log_Error("%s %d: sm9 exchange fail\n", __func__, __LINE__);
		hb_crypto_sm9_destroy(&context);
		goto err;
    }

	hb_crypto_sm9_destroy(&context);

	if (out_len2 != sizeof(derived_key1)) {
		Log_Error("%s %d: sm9 exchange key len check fail %d %ld\n", __func__, __LINE__, out_len2, sizeof(derived_key1));
		ret = -6;
		goto err;
	}

	derived_key2 = *(key_serial_t *)derived_key;

	//printf("%s %d: test_sm9_keyexchange %ld %ld\n", __func__, __LINE__, derived_key1, derived_key2);

    ret = test_share_secret_compare(derived_key1, derived_key2);
    if (ret) {
		Log_Error("%s %d: test_export_share_secret_and_compare fail\n", __func__, __LINE__);
		ret = -9;
    }

err:
#ifndef QEMU_ENV
	if (keyid >= 0)
		crypto_invalidate_key(keyid);

	if (eph_keyid1 >= 0)
		crypto_invalidate_key(eph_keyid1);

	if (eph_keyid2 >= 0)
		crypto_invalidate_key(eph_keyid2);

	if (derived_key1 >= 0)
		crypto_invalidate_key(derived_key1);
	if (derived_key2 >= 0)
		crypto_invalidate_key(derived_key2);

#endif
	return ret;
}

int test_ecies_encrypt_decrypt(ECIES_TEST_VECTOR *test_vector, curve_name curve, uint8_t *pt, size_t pt_len)
{
    int ret = 0;
	hb_ecies_config ecies_config;
	uint32_t	algo;
	key_serial_t keyid = -1;
	uint32_t	key_bitlen = 0;
	uint8_t		*share_info1 = NULL;
	uint32_t	share_info1_len;
	uint8_t		*share_info2 = NULL;
	uint32_t	share_info2_len;
	uint8_t 	*ct = NULL;
	size_t 		ct_len;
	uint8_t 	*dec_pt = NULL;
	size_t 		dec_pt_len;

	printf("********************************************************************************\n");
	printf("ECIES-%s encrypt hsm test: msg len %ld hmac key len %d hmac type %d shareinfo len %d kdf type %d shareinfo len %d\n", 
		curve_string[curve], pt_len, test_vector->hmac_key_len, test_vector->hmac_hash_type, test_vector->hmac_share_info_len,
		test_vector->kdf_hash_type, test_vector->kdf_share_info_len);
	printf("********************************************************************************\n");

	if (curve == P_CURVE_256) {
		key_bitlen = 256;
		algo = TA_ALGO_ECIES_P256;
	} else if (curve == P_CURVE_384) {
		key_bitlen = 384;
		algo = TA_ALGO_ECIES_P384;
	} else if (curve == P_CURVE_521) {
		key_bitlen = 521;
		algo = TA_ALGO_ECIES_P521;
	} else {
		Log_Error("%s %d: curve %d error\n", __func__, __LINE__, curve);
		return -1;
	}

	keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, key_bitlen);
	if (keyid < 0) {
		Log_Error("%s %d: ecies generate key fail\n", __func__, __LINE__);
		return -1;
	}

	memset(&ecies_config, 0, sizeof(ecies_config));
	ecies_config.key = (uint8_t *)&keyid;
	ecies_config.keylen = sizeof(keyid);
	ecies_config.algo = algo;
	ecies_config.mode = EN_MODE_ENCRYPT;

	ecies_config.ecies_param.hmac_key_len = test_vector->hmac_key_len;
	ecies_config.ecies_param.hmac_hash_mode = (enum hash_algo)test_vector->hmac_hash_type;
	ecies_config.ecies_param.kdf_hash_mode = (enum hash_algo)test_vector->kdf_hash_type;

	share_info1_len = test_vector->kdf_share_info_len;
	share_info2_len = test_vector->hmac_share_info_len;
	if (share_info1_len > 0) {
		share_info1 = (uint8_t *)malloc(share_info1_len);
		if (share_info1 == NULL) {
			Log_Error("%s %d: ecies generate fail\n", __func__, __LINE__);
			ret= -2;
			goto err;
		}
		get_random((void *)share_info1, share_info1_len);
//		if (share_info1_len > 128)
//			print_buffer("share_info1", share_info1, 128);
//		else
//			print_buffer("share_info1", share_info1, share_info1_len);
	}
	if (share_info2_len > 0) {
		share_info2 = (uint8_t *)malloc(share_info2_len);
		if (share_info2 == NULL) {
			Log_Error("%s %d: gmac generate fail\n", __func__, __LINE__);
			ret= -3;
			goto err;
		}
		get_random((void *)share_info2, share_info2_len);
//		if (share_info1_len > 128)
//			print_buffer("share_info2", share_info2, 128);
//		else
//			print_buffer("share_info2", share_info2, share_info2_len);
	}
	ecies_config.ecies_param.kdf_share_info_data = share_info1;
	ecies_config.ecies_param.kdf_share_info_len = share_info1_len;
	ecies_config.ecies_param.hmac_share_info_data = share_info2;
	ecies_config.ecies_param.hmac_share_info_len = share_info2_len;

	ct = (uint8_t *)malloc(pt_len + 200);
	if (ct == NULL) {
		Log_Error("%s %d: ecies generate fail\n", __func__, __LINE__);
		ret= -4;
		goto err;
	}
	ct_len = pt_len + 200;

	//printf("%s %d: hb_crypto_ecies_encrypt pt len %d\n", __func__, __LINE__, pt_len);
	printf("ECIES encrypt\n");
	ret = hb_crypto_ecies_encrypt(&ecies_config, pt, pt_len, ct, &ct_len);
    if (ret != 0) {
		Log_Error("%s %d: ecies generate fail\n", __func__, __LINE__);
		goto err;
    }

	dec_pt = (uint8_t *)malloc(pt_len);
	if (ct == NULL) {
		Log_Error("%s %d: ecies generate fail\n", __func__, __LINE__);
		ret= -6;
		goto err;
	}
	dec_pt_len = pt_len;

	ecies_config.mode = EN_MODE_DECRYPT;

	printf("ECIES decrypt\n");
	//Log_Debug("%s %d: hb_crypto_ecies_encrypt ct len %ld\n", __func__, __LINE__, ct_len);
	ret = hb_crypto_ecies_decrypt(&ecies_config, ct, ct_len, dec_pt, &dec_pt_len);
    if (ret != 0) {
		Log_Error("%s %d: ecies generate fail\n", __func__, __LINE__);
		goto err;
    }

	if ((dec_pt_len != pt_len) || (memcmp(pt, dec_pt, pt_len) != 0)) {
		Log_Error("%s %d: ecies plain text check fail %ld %ld\n", __func__, __LINE__, pt_len, dec_pt_len);
		ret = -7;
		goto err;
	}

err:
#ifndef QEMU_ENV
	if (keyid >= 0)
		crypto_invalidate_key(keyid);
#endif
	if (share_info1_len > 0)
		free(share_info1);
	if (share_info2_len > 0)
		free(share_info2);
	if (ct)
		free(ct);
	if (dec_pt)
		free(dec_pt);
	return ret;
}


int test_gmac(hb_gmac_config *gmac_config, const uint8_t *key, uint32_t keylen, 
					uint8_t *message, size_t msg_len, const uint8_t *std_mac, size_t std_mac_len)
{
    int ret = 0;
    uint8_t gmac[32];
    size_t gmac_len = sizeof(gmac);
	key_serial_t keyid;
	uint32_t	keytype = 0;

	printf("********************************************************************************\n");
	printf("gmac hsm test: algo %d ke len %d msg len %ld\n", gmac_config->algo, keylen, msg_len);
	printf("********************************************************************************\n");

	if (gmac_config->algo == TA_ALGO_AES_GMAC) {
		keytype = TEE_TYPE_AES;
	} else if (gmac_config->algo == TA_ALGO_SM4_GMAC) {
		keytype = TEE_TYPE_SM4;
	}

#ifndef QEMU_ENV
	keyid = crypto_import_key(keytype, key, (keylen * 8), keylen);
#else
	keyid = 789;
	std_mac_len = 0;
#endif

    if (keyid < 0) {
		Log_Error("%s %d: gmac import key fail\n", __func__, __LINE__);
		goto exit;
    }

	gmac_config->key = (uint8_t *)&keyid;
	gmac_config->keylen = sizeof(keyid);

	ret = hb_crypto_gmac_generate(gmac_config, message, msg_len, gmac, &gmac_len);
    if (ret != 0) {
		Log_Error("%s %d: gmac generate fail\n", __func__, __LINE__);
		goto exit;
    }

	//Log_Debug("%s %d: gmac generate return len %ld\n", __func__, __LINE__, gmac_len);
	//print_buffer("gmac", gmac, gmac_len);

    if ((std_mac_len > 0) && (std_mac != NULL)) {
		/* compare the result */
        if (memcmp(gmac, std_mac, std_mac_len) != 0) {
			Log_Error("%s %d:gmac result mismatch\n", __func__, __LINE__);
			print_buffer("standard", std_mac, std_mac_len);
			print_buffer("actual", gmac, gmac_len);
			ret = -1;
        }
        else {
			ret = 0;
        }
    }

exit:
	/* 注销密钥 */
#ifndef QEMU_ENV
	crypto_invalidate_key(keyid);
#endif

	return ret;
}

int test_get_trng(void *buf, size_t len)
{
    int ret = 0;

	printf("********************************************************************************\n");
	printf("trng hsm test: length %ld\n", len);
	printf("********************************************************************************\n");

	if (buf == NULL) {
		Log_Error("%s %d: check NULL fail\n", __func__, __LINE__);
		return -1;
	}

	ret = hb_get_hwrng(buf, len);
	if (ret) {
		Log_Error("%s %d: get hsm trng fail\n", __func__, __LINE__);
		return -1;
	}
	len = len > 256 ? 256 : len;
	//print_buffer("trng buffer", buf, len);

	return ret;
}

