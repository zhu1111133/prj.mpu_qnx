/* bench.c
 *
 * Copyright (C) 2019-2023 wolfSSL Inc.
 *
 * This file is part of wolfengine.
 *
 * wolfengine is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * wolfengine is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1335, USA
 */

#include <stdio.h>
#include <sys/time.h>
#include <string.h>

#include <openssl/engine.h>
#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/ssl.h>
#include <openssl/aes.h>

#include "openssl_engine_test_lib/openssl_engine_test_lib.h"

#define BENCH_DECL(alg, func)        { alg, func, 0 }

typedef int (*BENCH_FUNC)(ENGINE *e, const char *alg);
typedef struct BENCH_ALG {
    const char *alg;
    BENCH_FUNC  func;
    int         run;
} BENCH_ALG;

 typedef struct {
	 const char *alg;
	 int index;
 } md_test_def;
 
 typedef struct {
	 const char *alg;
	 int index;
	 int keylen;
 } cipher_test_def;

#define BENCH_DECLS     struct timeval start, end
#define BENCH_START()   gettimeofday(&start, NULL)
#define BENCH_COND(t)   ((gettimeofday(&end, NULL) == 0) &&   \
                         ((end.tv_sec < ((t)+start.tv_sec))))
#define BENCH_SECS()    end.tv_sec - start.tv_sec + \
                        (end.tv_usec - start.tv_usec) / 1000000.0;

static unsigned char data[65536];

static size_t dgst_len[] = { 4096, 16384, 65536 };
#define DGST_LEN_SIZE    (sizeof(dgst_len) / sizeof(*dgst_len))

static int digest_bench_r(ENGINE *e, const char *alg, const EVP_MD *md, size_t len)
{
    int err = 0;
    unsigned int max = 16384 / len;
    unsigned char digest[64];
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    BENCH_START();
	printf("max %d\n", max);
    do {
        err |= EVP_Digest(data, len, digest, NULL, md, e) != 1;
        cnt ++;
		//printf("cnt %d\n", cnt);
    }
    while (BENCH_COND(3));

    secs = BENCH_SECS();
    printf("%-14s %5ld B/op  %10.2f kB/sec %14.6f us/B\n", alg, (long)len,
           (len * cnt) / secs / 1000.0, secs * 1000000.0 / (len * cnt));

    return err;
}


//static const EVP_CIPHER *cmac_list[] = {EVP_aes_128_cbc(), EVP_aes_192_cbc(), EVP_aes_256_cbc(), EVP_sm4_cbc()};
//int cmac_list_num = sizeof(cmac_list) / sizeof(cmac_list[0]);


md_test_def md_table[] = {
	{"SHA224",		0},
	{"SHA256", 		1},
	{"SHA384", 		2},
	{"SHA512", 		3},
	{"SHA3_224",	4},
	{"SHA3_256", 	5},
	{"SHA3_384", 	6},
	{"SHA3_512", 	7},
	{"SM3", 		8},
};

cipher_test_def cipher_table[] = {
	{"AES-ECB-128",		0,		16},
	{"AES-ECB-192",		1,		24},
	{"AES-ECB-256",		2,		32},
	{"AES-CBC-128",		3,		16},
	{"AES-CBC-192",		4,		24},
	{"AES-CBC-256",		5,		32},
	{"AES-CTR-128",		6,		16},
	{"AES-CTR-192",		7,		24},
	{"AES-CTR-256",		8,		32},
	{"AES-CFB-128",		9,		16},
	{"AES-CFB-192",		10,		24},
	{"AES-CFB-256",		11,		32},
	{"AES-OFB-128",		12,		16},
	{"AES-OFB-192",		13,		24},
	{"AES-OFB-256",		14,		32},
	{"AES-XTS-128",		15,		16},
	{"AES-XTS-256",		16,		32},
	{"SM4-ECB",			17,		16},
	{"SM4-CBC",			18,		16},
	{"SM4-CTR",			19,		16},
	{"SM4-CFB",			20,		16},
	{"SM4-OFB",			21,		16},
	{"SM4-XTS",			22,		16},
};

const EVP_MD* get_md_type(const char *alg) 
{
	int i = 0;
	const EVP_MD *md_list[] = {EVP_sha224(), EVP_sha256(), EVP_sha384(), EVP_sha512(), EVP_sha3_224(),
					EVP_sha3_256(), EVP_sha3_384(), EVP_sha3_512(), EVP_sm3()};
	int md_list_num = sizeof(md_list) / sizeof(md_list[0]);

	for (i = 0; i < md_list_num; i++) {
		if (strcmp(alg, md_table[i].alg) == 0) {
			return md_list[md_table[i].index];
		}
	}

	return NULL;
}

const EVP_CIPHER* get_cipher_type(const char *alg, int *keylen) 
{
	int i = 0;
	const EVP_CIPHER *cipher_list[] = {EVP_aes_128_ecb(), EVP_aes_192_ecb(), EVP_aes_256_ecb(), EVP_aes_128_cbc(), 
				EVP_aes_192_cbc(), EVP_aes_256_cbc(), EVP_aes_128_ctr(), EVP_aes_192_ctr(), EVP_aes_256_ctr(),
				EVP_aes_128_cfb(), EVP_aes_192_cfb(), EVP_aes_256_cfb(), EVP_aes_128_ofb(), EVP_aes_192_ofb(),
				EVP_aes_256_ofb(), EVP_aes_128_xts(), EVP_aes_256_xts(), EVP_sm4_ecb(), EVP_sm4_cbc(), EVP_sm4_ctr(),
				EVP_sm4_cfb(), EVP_sm4_ofb(), EVP_sm4_xts(), 
				EVP_aes_128_ccm(), EVP_aes_192_ccm(), EVP_aes_256_ccm(), EVP_sm4_ccm(),
				EVP_aes_128_gcm(), EVP_aes_192_gcm(), EVP_aes_256_gcm(), EVP_sm4_gcm(),
				EVP_aes_128_cbc(), EVP_aes_192_cbc(), EVP_aes_256_cbc(), EVP_sm4_cbc()};
	//int cipher_list_num = sizeof(cipher_list) / sizeof(cipher_list[0]);
	int cipher_list_num = 23;

	for (i = 0; i < cipher_list_num; i++) {
		if (strcmp(alg, cipher_table[i].alg) == 0) {
			*keylen = cipher_table[i].keylen;
			return cipher_list[cipher_table[i].index];
		}
	}

	return NULL;
}

static int digest_bench(ENGINE *e, const char *alg)
{
    int err = 0;
    size_t i;

    for (i = 0; err == 0 && i < DGST_LEN_SIZE; i++) {
        err = digest_bench_r(e, alg, get_md_type(alg), dgst_len[i]);
    }

    return err;
}

static size_t block_len[] = { 4096, 16384, 65536 };
#define BLOCK_LEN_SIZE    (sizeof(block_len) / sizeof(*block_len))

static int generate_cipher_key(const EVP_CIPHER* cipher, int keylen, key_serial_t *keyid1, key_serial_t *keyid2)
{
	uint32_t	keytype = TEE_TYPE_AES;
	unsigned char 	key[64] = {0};
	int ret = 0;

	if (cipher == EVP_aes_128_ecb() || cipher == EVP_aes_128_cbc() || cipher == EVP_aes_128_cfb() ||
		cipher == EVP_aes_128_ofb() || cipher == EVP_aes_128_ctr() || cipher == EVP_aes_128_xts() ||
		cipher == EVP_aes_192_ecb() || cipher == EVP_aes_192_cbc() || cipher == EVP_aes_192_cfb() ||
		cipher == EVP_aes_192_ofb() || cipher == EVP_aes_192_ctr() || cipher == EVP_aes_256_ecb() ||
		cipher == EVP_aes_256_cbc() || cipher == EVP_aes_256_cfb() || cipher == EVP_aes_256_ofb() ||
		cipher == EVP_aes_256_ctr() || cipher == EVP_aes_256_xts()) {
		keytype = TEE_TYPE_AES;
	} else if (cipher == EVP_sm4_ecb() || cipher == EVP_sm4_cbc() || cipher == EVP_sm4_cfb() ||
		cipher == EVP_sm4_ofb() ||cipher == EVP_sm4_ctr() || cipher == EVP_sm4_xts()) {
		keytype = TEE_TYPE_SM4;
	} else {
		printf("%s %d: unsupport key type\n", __func__, __LINE__);
		return -2;
	}

	RAND_bytes(key, 64);

	if (cipher == EVP_aes_128_xts() || cipher == EVP_aes_256_xts()) {
		*keyid1 = crypto_import_key(keytype, (uint8_t *)key, (keylen * 4), keylen / 2);
		if (*keyid1 < 0) {
			printf("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -1;
			goto err;
		}

		*keyid2 = crypto_import_key(keytype, (uint8_t *)(key + (keylen / 2)), (keylen * 4), keylen / 2);
		if (*keyid2 < 0) {
			printf("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -2;
			goto err;
		}
	} else {
		*keyid1 = crypto_import_key(keytype, (uint8_t *)key, (keylen * 8), keylen);
		if (*keyid1 < 0) {
			printf("%s %d: import key type %d len %d fail\n", __func__, __LINE__, keytype, keylen);
			ret = -4;
			goto err;
	    }
	}

err:
    return ret;
}

static int block_enc_bench(const char *alg, EVP_CIPHER_CTX *ctx, size_t len)
{
    int err = 0;
    int outLen;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

	EVP_CIPHER_CTX_set_padding(ctx, 0);

    BENCH_START();
    do {
        outLen = sizeof(data);
        err = EVP_EncryptUpdate(ctx, data, &outLen, data, (int)len);
		if (err != 1) {
			ERR_print_errors_fp(stderr);
			printf("%s %d: update fail\n", __func__, __LINE__);
			return -1;
		}
        cnt++;
    }
    while (BENCH_COND(5));

	err = EVP_EncryptFinal_ex(ctx, data, &outLen);
	if (err != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: final fail\n", __func__, __LINE__);
		return -1;
	}

    secs = BENCH_SECS();
    printf("%-8s enc %5ld B/op  %10.2f kB/sec %14.6f us/B\n", alg, (long)len,
           (len * cnt) / secs / 1000.0, secs * 1000000.0 / (len * cnt));

    return 0;
}

static int block_dec_bench(const char *alg, EVP_CIPHER_CTX *ctx, size_t len)
{
    int err = 0;
    int outLen;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

	EVP_CIPHER_CTX_set_padding(ctx, 0);

    BENCH_START();
    do {
        outLen = sizeof(data);
        err = EVP_DecryptUpdate(ctx, data, &outLen, data, (int)len);
		if (err != 1) {
			ERR_print_errors_fp(stderr);
			printf("%s %d: cnt %d update fail\n", __func__, __LINE__, cnt);
			return -1;
		}
		cnt++;
    }
    while (BENCH_COND(5));

	err = EVP_DecryptFinal_ex(ctx, data + outLen, &outLen);
	if (err != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: final fail\n", __func__, __LINE__);
		return -1;
	}

    secs = BENCH_SECS();
    printf("%-8s dec %5ld B/op  %10.2f kB/sec %14.6f us/B\n", alg, (long)len,
           (len * cnt) / secs / 1000.0, secs * 1000000.0 / (len * cnt));

    return 0;
}

static int cipher_bench_r(ENGINE *e, const char *alg)
{
    int err = -1;
    EVP_CIPHER_CTX *ctx = NULL;
    unsigned char keyid[16] = {0};
    size_t i;
	const EVP_CIPHER *cipher;
	int keylen;
	key_serial_t 	keyid1 = -1;
	key_serial_t 	keyid2 = -1;
    unsigned char iv[16];

	printf("cipher_bench_r %s \n", alg);

	cipher = get_cipher_type(alg, &keylen);
    if (cipher == NULL) {
        printf("%s %d: get_cipher_type fail %s\n", __func__, __LINE__, alg);
		return -1;
    }

	err = generate_cipher_key(cipher, keylen, &keyid1, &keyid2);
    if (err != 0) {
        printf("%s %d: generate_cipher_key fail %d\n", __func__, __LINE__, err);
		return -1;
    }

	if (cipher == EVP_aes_128_xts() || cipher == EVP_aes_256_xts() || cipher == EVP_sm4_xts()) {	
		memcpy(keyid, &keyid1, sizeof(keyid1));
		memcpy(keyid + sizeof(keyid1), &keyid2, sizeof(keyid2));
	} else {
		memcpy(keyid, &keyid1, sizeof(keyid1));
	}
    RAND_bytes(iv, sizeof(iv));

    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        printf("%s %d: new cipher ctx\n", __func__, __LINE__);
		return -1;
    }

    err = EVP_CipherInit_ex(ctx, cipher, e, keyid, iv, 1);
    if (err != 1) {
        printf("%s %d: init cipher fail\n", __func__, __LINE__);
		return -1;
    }

    for (i = 0; i < DGST_LEN_SIZE; i++) {
        err = block_enc_bench(alg, ctx, block_len[i]);
		if (err != 0) {
			printf("%s %d: encrypt benchmark fail\n", __func__, __LINE__);
			return -1;
		}
    }
	EVP_CIPHER_CTX_free(ctx);
	ctx = NULL;

    ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        printf("%s %d: new cipher ctx\n", __func__, __LINE__);
		return -1;
    }

    err = EVP_CipherInit_ex(ctx, cipher, e, keyid, iv, 0);
    if (err != 1) {
        printf("%s %d: init cipher fail\n", __func__, __LINE__);
		return -1;
    }

    for (i = 0; i < DGST_LEN_SIZE; i++) {
        err = block_dec_bench(alg, ctx, block_len[i]);
		if (err != 0) {
			printf("%s %d: decrypt benchmark fail\n", __func__, __LINE__);
			return -1;
		}
    }

    EVP_CIPHER_CTX_free(ctx);
	crypto_invalidate_key(keyid1);
	crypto_invalidate_key(keyid2);

    return 0;
}

static int cipher_bench(ENGINE *e, const char *alg)
{
	int ret;
	char new_alg[20];
	int len = strlen(alg);

	if (strncmp(alg, "AES", 3) == 0) {
		snprintf(new_alg, sizeof(new_alg), "%s-128", alg);
		ret = cipher_bench_r(e, new_alg);

		if (strncmp(alg + len - 3, "XTS", 3) != 0) {
			snprintf(new_alg, sizeof(new_alg), "%s-192", alg);
			ret = cipher_bench_r(e, new_alg);
		}

		snprintf(new_alg, sizeof(new_alg), "%s-256", alg);
		ret = cipher_bench_r(e, new_alg);
	} else {
		ret = cipher_bench_r(e, alg);
	}

	return ret;
}

static size_t aesgcm_len[] = { 2, 31, 136, 1024, 8192, 16384 };
#define AEGCM_LEN_SIZE    (sizeof(aesgcm_len) / sizeof(*aesgcm_len))

static int aesgcm_enc_bench(const char *alg, EVP_CIPHER_CTX *ctx, size_t len)
{
    int err = 0;
    unsigned int i;
    unsigned int max = 16384 / len;
    unsigned char aad[13];
    unsigned char iv[12];
    unsigned char tag[16];
    int outLen;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    RAND_bytes(aad, sizeof(aad));
    RAND_bytes(iv, sizeof(iv));
    RAND_bytes(tag, sizeof(tag));

    BENCH_START();
    do {
        for (i = 0; i < max; i++) {
            outLen = sizeof(data);
            err |= EVP_EncryptInit_ex(ctx, NULL, NULL, NULL, iv) != 1;
            err |= EVP_EncryptUpdate(ctx, NULL, &outLen, aad, sizeof(aad)) != 1;
            err |= EVP_EncryptUpdate(ctx, data, &outLen, data, (int)len) != 1;
            err |= EVP_EncryptFinal_ex(ctx, data + outLen, &outLen) != 1;
            err |= EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_GET_TAG, sizeof(tag),
                                       tag) != 1;
        }
        cnt += i;
    }
    while (BENCH_COND(1));

    secs = BENCH_SECS();
    printf("%-8s enc %5ld B/op  %10.2f kB/sec %14.6f us/B\n", alg, (long)len,
           (len * cnt) / secs / 1000.0, secs * 1000000.0 / (len * cnt));

    return err;
}

static int aesgcm_dec_bench(const char *alg, EVP_CIPHER_CTX *ctx, size_t len)
{
    int err = 0;
    unsigned int i;
    unsigned int max = 16384 / len;
    unsigned char aad[13];
    unsigned char iv[12];
    unsigned char tag[16];
    int outLen;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    RAND_bytes(aad, sizeof(aad));
    RAND_bytes(iv, sizeof(iv));
    RAND_bytes(tag, sizeof(tag));

    BENCH_START();
    do {
        for (i = 0; i < max; i++) {
            outLen = sizeof(data);
            err |= EVP_DecryptInit_ex(ctx, NULL, NULL, NULL, iv) != 1;
            err |= EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_AEAD_SET_TAG, sizeof(tag),
                                       tag) != 1;
            err |= EVP_DecryptUpdate(ctx, NULL, &outLen, aad, sizeof(aad)) != 1;
            /* Ignore error as the tag doesn't match the data. */
            EVP_DecryptUpdate(ctx, data, &outLen, data, (int)len);
            EVP_DecryptFinal_ex(ctx, data + outLen, &outLen);
        }
        cnt += i;
    }
    while (BENCH_COND(1));

    secs = BENCH_SECS();
    printf("%-8s dec %5ld B/op  %10.2f kB/sec %14.6f us/B\n", alg, (long)len,
           (len * cnt) / secs / 1000.0, secs * 1000000.0 / (len * cnt));

    return err;
}

static __attribute__((unused)) int aes128_gcm_bench(ENGINE *e, const char *alg)
{
    int err = 0;
    EVP_CIPHER_CTX *ctx = NULL;
    unsigned char key[16] = {0,};
    size_t i;

    err = RAND_bytes(key, sizeof(key)) == 0;

    if (err == 0) {
        err = (ctx = EVP_CIPHER_CTX_new()) == NULL;
    }
    if (err == 0) {
        err = EVP_CipherInit_ex(ctx, EVP_aes_128_gcm(), e, key, NULL, 1) != 1;
    }
    if (err == 0) {
        for (i = 0; err == 0 && i < DGST_LEN_SIZE; i++) {
            err = aesgcm_enc_bench("AES128-GCM", ctx, aesgcm_len[i]);
        }
    }
    if (err == 0) {
        err = EVP_CipherInit_ex(ctx, EVP_aes_128_gcm(), e, key, NULL, 0) != 1;
    }
    if (err == 0) {
        for (i = 0; err == 0 && i < DGST_LEN_SIZE; i++) {
            err = aesgcm_dec_bench("AES128-GCM", ctx, aesgcm_len[i]);
        }
    }

    EVP_CIPHER_CTX_free(ctx);

    return err;
}

static __attribute__((unused)) int aes256_gcm_bench(ENGINE *e, const char *alg)
{
    int err = 0;
    EVP_CIPHER_CTX *ctx = NULL;
    unsigned char key[32] = {0,};
    size_t i;

    err = RAND_bytes(key, sizeof(key)) == 0;

    if (err == 0) {
        err = (ctx = EVP_CIPHER_CTX_new()) == NULL;
    }
    if (err == 0) {
        err = EVP_CipherInit_ex(ctx, EVP_aes_256_gcm(), e, key, NULL, 1) != 1;
    }
    if (err == 0) {
        for (i = 0; err == 0 && i < DGST_LEN_SIZE; i++) {
            err = aesgcm_enc_bench("AES256-GCM", ctx, aesgcm_len[i]);
        }
    }
    if (err == 0) {
        err = EVP_CipherInit_ex(ctx, EVP_aes_256_gcm(), e, key, NULL, 0) != 1;
    }
    if (err == 0) {
        for (i = 0; err == 0 && i < DGST_LEN_SIZE; i++) {
            err = aesgcm_dec_bench("AES256-GCM", ctx, aesgcm_len[i]);
        }
    }

    EVP_CIPHER_CTX_free(ctx);

    return err;
}


static int ecdh_bench(ENGINE *e, int nid, const char *curve)
{
    int err;
    EVP_PKEY_CTX *kgCtx;
    EVP_PKEY_CTX *ctx = NULL;
    EVP_PKEY *key = NULL;
    EVP_PKEY *peerKey = NULL;
    unsigned char secret[48];
    size_t outLen;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    err = (kgCtx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, e)) == NULL;
    if (err == 0) {
        err = EVP_PKEY_keygen_init(kgCtx) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_CTX_set_ec_paramgen_curve_nid(kgCtx, nid) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_keygen(kgCtx, &key) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_keygen(kgCtx, &peerKey) != 1;
    }
    if (err == 0) {
        err = (ctx = EVP_PKEY_CTX_new(key, e)) == NULL;
    }
    if (err == 0) {
        err = EVP_PKEY_derive_init(ctx) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_derive_set_peer(ctx, peerKey) != 1;
    }
    if (err == 0) {
        BENCH_START();
        do {
            outLen = sizeof(secret);
            err |= EVP_PKEY_derive(ctx, secret, &outLen) != 1;
            cnt++;
        }
        while (BENCH_COND(1));

        secs = BENCH_SECS();
        printf("%-5s EVP derive %10.2f ops/sec %12.3f us/op\n", curve,
               cnt / secs, secs / cnt * 1000000);
    }

    EVP_PKEY_free(peerKey);
    EVP_PKEY_free(key);
    EVP_PKEY_CTX_free(ctx);
    EVP_PKEY_CTX_free(kgCtx);

    return err;
}

static __attribute__((unused)) int ecdh_p256_bench(ENGINE *e, const char *alg)
{
    return ecdh_bench(e, NID_X9_62_prime256v1, "P-256");
}

static __attribute__((unused)) int ecdh_p384_bench(ENGINE *e, const char *alg)
{
    return ecdh_bench(e, NID_secp384r1, "P-384");
}

static int ecdsa_sign_bench(ENGINE *e, EVP_PKEY *pkey, const EVP_MD* md,
                            const char* curve, unsigned char *sig, size_t *len)
{
    int err = 0;
    unsigned char buf[20] = {0,};
    unsigned char ecdsaSig[120];
    size_t ecdsaSigLen = 0;
    EVP_MD_CTX *mdCtx;
    EVP_PKEY_CTX *pkeyCtx = NULL;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    err = (mdCtx = EVP_MD_CTX_new()) == NULL;
    if (err == 0) {
        BENCH_START();
        do {
            ecdsaSigLen = sizeof(ecdsaSig);
            err |= EVP_DigestSignInit(mdCtx, &pkeyCtx, md, e, pkey) != 1;
#if OPENSSL_VERSION_NUMBER >= 0x1010100fL
            err |= EVP_DigestSign(mdCtx, ecdsaSig, &ecdsaSigLen, buf,
                                  sizeof(buf)) != 1;
#else
            err |= EVP_DigestSignUpdate(mdCtx, buf, sizeof(buf)) != 1;
            err |= EVP_DigestSignFinal(mdCtx, ecdsaSig, &ecdsaSigLen) != 1;
#endif
            cnt++;
        }
        while (BENCH_COND(1));

        secs = BENCH_SECS();
        printf("%-5s EVP sign   %10.2f ops/sec %12.3f us/op\n", curve,
               cnt / secs, secs / cnt * 1000000);
    }

    if (err == 0) {
        memcpy(sig, ecdsaSig, ecdsaSigLen);
        *len = ecdsaSigLen;
    }
    
    EVP_MD_CTX_free(mdCtx);

    return err;
}

static int ecdsa_verify_bench(ENGINE *e, EVP_PKEY *pkey, const EVP_MD* md,
                              const char* curve, unsigned char* sig, size_t len)
{
    int err = 0;
    unsigned char buf[20] = {0,};
    EVP_MD_CTX *mdCtx;
    EVP_PKEY_CTX *pkeyCtx = NULL;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    err = (mdCtx = EVP_MD_CTX_new()) == NULL;
    if (err == 0) {
        BENCH_START();
        do {
            err |= EVP_DigestVerifyInit(mdCtx, &pkeyCtx, md, e, pkey) != 1;
#if OPENSSL_VERSION_NUMBER >= 0x1010100fL
            err |= EVP_DigestVerify(mdCtx, sig, len, buf, sizeof(buf)) != 1;
#else
            err |= EVP_DigestVerifyUpdate(mdCtx, buf, sizeof(buf)) != 1;
            err |= EVP_DigestVerifyFinal(mdCtx, sig, len) != 1;
#endif
            cnt++;
        }
        while (BENCH_COND(1));

        secs = BENCH_SECS();
        printf("%-5s EVP verify %10.2f ops/sec %12.3f us/op\n", curve,
               cnt / secs, secs / cnt * 1000000);
    }

    EVP_MD_CTX_free(mdCtx);

    return err;
}




static __attribute__((unused)) int ecdsa_p256_bench(ENGINE *e, const char *alg)
{
    int err;
    unsigned char sig[100];
    size_t len;
    EVP_PKEY_CTX *kgCtx;
    EVP_PKEY *key = NULL;

    err = (kgCtx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, e)) == NULL;
    if (err == 0) {
        err = EVP_PKEY_keygen_init(kgCtx) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_CTX_set_ec_paramgen_curve_nid(kgCtx,
                                                     NID_X9_62_prime256v1) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_keygen(kgCtx, &key) != 1;
    }
    if (err == 0) {
        err = ecdsa_sign_bench(e, key, EVP_sha256(), "P-256", sig, &len);
    }
    if (err == 0) {
        err = ecdsa_verify_bench(e, key, EVP_sha256(), "P-256", sig, len);
    }

    EVP_PKEY_free(key);
    EVP_PKEY_CTX_free(kgCtx);

    return err;
}


static __attribute__((unused)) int ecdsa_p384_bench(ENGINE *e, const char *alg)
{
    int err;
    unsigned char sig[120];
    size_t len;
    EVP_PKEY_CTX *kgCtx;
    EVP_PKEY *key = NULL;

    err = (kgCtx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, e)) == NULL;
    if (err == 0) {
        err = EVP_PKEY_keygen_init(kgCtx) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_CTX_set_ec_paramgen_curve_nid(kgCtx, NID_secp384r1) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_keygen(kgCtx, &key) != 1;
    }
    if (err == 0) {
        err = ecdsa_sign_bench(e, key, EVP_sha384(), "P-384", sig, &len);
    }
    if (err == 0) {
        err = ecdsa_verify_bench(e, key, EVP_sha384(), "P-384", sig, len);
    }

    EVP_PKEY_free(key);
    EVP_PKEY_CTX_free(kgCtx);

    return err;
}

static int ecdsa_pkey_sign_bench(EVP_PKEY *pkey, ENGINE *e, const char *alg, 
						const unsigned char *digest, size_t digest_len, unsigned char *signature, size_t *signature_len)
{
    int err = 0;
    unsigned char ecdsaSig[200];
    size_t ecdsaSigLen = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

	if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: pkey sign fail\n", __func__, __LINE__);
		err = -1;
		goto err;
	}

    if (err == 0) {
        BENCH_START();
        do {
            ecdsaSigLen = sizeof(ecdsaSig);

			if (EVP_PKEY_sign(pkey_ctx, ecdsaSig, &ecdsaSigLen, digest, digest_len) != 1) {
				ERR_print_errors_fp(stderr);
				printf("%s %d: pkey sign fail\n", __func__, __LINE__);
				err = -1;
				goto err;
			}
            cnt++;
        }
        while (BENCH_COND(5));

        secs = BENCH_SECS();
        printf("%-5s EVP pkey sign   %10.2f ops/sec %12.3f us/op\n", alg,
               cnt / secs, secs / cnt * 1000000);
    }

    if (err == 0) {
        memcpy(signature, ecdsaSig, ecdsaSigLen);
        *signature_len = ecdsaSigLen;
    }

err:
	EVP_PKEY_CTX_free(pkey_ctx);
	pkey_ctx = NULL;

    return err;
}

static int ecdsa_pkey_verify_bench(EVP_PKEY *pkey, ENGINE *e, const char *alg, 
						const unsigned char *digest, size_t digest_len, unsigned char *signature, size_t signature_len)
{
    int err = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

	if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: pkey verify init fail\n", __func__, __LINE__);
		err = -1;
		goto err;
	}

    if (err == 0) {
        BENCH_START();
        do {
			if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: pkey verify fail\n", __func__, __LINE__);
				err = -1;
				goto err;
			}
            cnt++;
        }
        while (BENCH_COND(5));

        secs = BENCH_SECS();
        printf("%-5s EVP pkey verify %10.2f ops/sec %12.3f us/op\n", alg,
               cnt / secs, secs / cnt * 1000000);
    }

err:
	EVP_PKEY_CTX_free(pkey_ctx);
	pkey_ctx = NULL;

	return err;
}

static int ecdsa_pkey_bench(ENGINE *e, const char *alg)
{
    int err;
	unsigned char buf[64];
    unsigned char sig[200];
    size_t siglen;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};
	uint32_t	key_bitlen;
	key_serial_t 	keyid = -1;
	int len = strlen(alg);
	int buflen;

	if (strcmp(alg + len - 5, "-P256") == 0) {
		key_bitlen = 256;
		buflen = 32;
	} else if (strcmp(alg + len - 5, "-P384") == 0) {
		key_bitlen = 384;
		buflen = 48;
	} else if (strcmp(alg + len - 5, "-P521") == 0) {
		key_bitlen = 521;
		buflen = 64;
	} else {
		return -1;
	}

	keyid = crypto_generate_key(TEE_TYPE_ECDSA_KEYPAIR, key_bitlen);
	if (keyid < 0) {
		printf("%s %d: ecdsa generate key fail\n", __func__, __LINE__);
		return -1;
    }

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		return -2;
	}

	RAND_bytes(buf, buflen);

	siglen = sizeof(sig);

    err = ecdsa_pkey_sign_bench(pkey, e, alg, buf, buflen, sig, &siglen);
	if (err != 0) {
		printf("%s %d: ecdsa sign fail\n", __func__, __LINE__);
		err = -2;
		goto err;
	}

	EVP_PKEY_free(pkey);
	pkey = NULL;

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		return -2;
	}

    err = ecdsa_pkey_verify_bench(pkey, e, alg, buf, buflen, sig, siglen);
	if (err != 0) {
		printf("%s %d: ecdsa verify fail\n", __func__, __LINE__);
		err = -2;
		goto err;
	}

err:
	if (keyid >= 0) {
		crypto_invalidate_key(keyid);
	}
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

    return err;
}

static int rsa_keygen_bench(ENGINE *e, int bits)
{
    int err;
    EVP_PKEY_CTX *ctx;
    EVP_PKEY *key;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    err = (ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, e)) == NULL;
    if (err == 0) {
        err = EVP_PKEY_keygen_init(ctx) != 1;
    }
    if (err == 0) {
        err = EVP_PKEY_CTX_set_rsa_keygen_bits(ctx, bits) <= 0;
    }
    if (err == 0) {
        BENCH_START();
        do {
            key = NULL;
            err |= EVP_PKEY_keygen(ctx, &key) != 1;
            EVP_PKEY_free(key);
            cnt++;
        }
        while (BENCH_COND(1));

        secs = BENCH_SECS();
        printf("rsa keygen %4u bits %10.2f ops/sec %12.3f us/op\n", bits,
               cnt / secs, secs / cnt * 1000000);
    }

    EVP_PKEY_CTX_free(ctx);

    return err;
}

static __attribute__((unused)) int rsa_4096_keygen_bench(ENGINE *e, const char *alg)
{
    return rsa_keygen_bench(e, 4096);
}

static int ecdh_ec_key_bench(ENGINE *e, int nid, const char *curve, int len)
{
    int err;
    EC_GROUP *group = NULL;
    EC_KEY *key = NULL;
    EC_KEY *peerKey = NULL;
    const EC_POINT *pubKey = NULL;
    unsigned char secret[48];
    size_t outLen;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    err = (group = EC_GROUP_new_by_curve_name(nid)) == NULL;
    if (err == 0) {
        err = (key = EC_KEY_new_method(e)) == NULL;
    }
    if (err == 0) {
        err = EC_KEY_set_group(key, group) != 1;
    }
    if (err == 0) {
        err = EC_KEY_generate_key(key) != 1;
    }
    if (err == 0) {
        err = (peerKey = EC_KEY_new_method(e)) == NULL;
    }
    if (err == 0) {
        err = EC_KEY_set_group(peerKey, group) != 1;
    }
    if (err == 0) {
        err = EC_KEY_generate_key(peerKey) != 1;
    }
    if (err == 0) {
        err = (pubKey = EC_KEY_get0_public_key(peerKey)) == NULL;
    }

    if (err == 0) {
        BENCH_START();
        do {
            outLen = sizeof(secret);
            err |=  ECDH_compute_key(secret, outLen, pubKey, key, NULL) != len;
            cnt++;
        }
        while (BENCH_COND(1));

        secs = BENCH_SECS();
        printf("%-5s KEY derive %10.2f ops/sec %12.3f us/op\n", curve,
               cnt / secs, secs / cnt * 1000000);
    }

    EC_KEY_free(peerKey);
    EC_KEY_free(key);

    return err;
}


static __attribute__((unused)) int ecdh_ec_key_p256_bench(ENGINE *e, const char *alg)
{
    return ecdh_ec_key_bench(e, NID_X9_62_prime256v1, "P-256", 32);
}

static __attribute__((unused)) int ecdh_ec_key_p384_bench(ENGINE *e, const char *alg)
{
    return ecdh_ec_key_bench(e, NID_secp384r1, "P-384", 48);
}

static int rsa_pkey_evp_sign_bench(EVP_PKEY *pkey, ENGINE *e, const char *alg, const EVP_MD *md, int padMode,
						const unsigned char *digest, size_t digest_len, unsigned char *signature, size_t *signature_len)
{
    int err = 0;
    unsigned char rsaSig[512];
    size_t rsaSigLen = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		Log_Error("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

	if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
		 ERR_print_errors_fp(stderr);
		printf("%s %d: rsa pkey sign fail\n", __func__, __LINE__);
		err = -1;
		goto err;
	}

	if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
		 ERR_print_errors_fp(stderr);
		 printf("%s %d: rsa sign set padding %d fail\n", __func__, __LINE__, padMode);
		 err = -1;
		 goto err;
	 }
	
	 if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		 ERR_print_errors_fp(stderr);
		 printf("%s %d: rsa sign set md fail\n", __func__, __LINE__);
		 err = -1;
		 goto err;
	 }
	
	 if (padMode == RSA_PKCS1_PSS_PADDING) {
		 if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, RSA_PSS_SALTLEN_MAX) != 1) {
			 ERR_print_errors_fp(stderr);
			 printf("%s %d: rsa pss sign set saltlen fail\n", __func__, __LINE__);
			 err = -1;
			 goto err;
		 }
	 }

    if (err == 0) {
		
        BENCH_START();
        do {
            rsaSigLen = sizeof(rsaSig);
			
			if (EVP_PKEY_sign(pkey_ctx, rsaSig, &rsaSigLen, digest, digest_len) != 1) {
				ERR_print_errors_fp(stderr);
				printf("%s %d: pkey sign fail\n", __func__, __LINE__);
				err = -1;
				goto err;
			}
            cnt++;
        }
        while (BENCH_COND(5));

        secs = BENCH_SECS();
        printf("%-5s sign   %10.2f ops/sec %12.3f us/op\n", alg,
               cnt / secs, secs / cnt * 1000000);
    }

    if (err == 0) {
        memcpy(signature, rsaSig, rsaSigLen);
        *signature_len = rsaSigLen;
    }

err:
	EVP_PKEY_CTX_free(pkey_ctx);
	pkey_ctx = NULL;

    return err;
}

static int rsa_pkey_evp_verify_bench(EVP_PKEY *pkey, ENGINE *e, const char *alg, const EVP_MD *md, int padMode,
						const unsigned char *digest, size_t digest_len, unsigned char *signature, size_t signature_len)
{
    int err = 0;
    EVP_PKEY_CTX *pkey_ctx = NULL;
    unsigned int cnt = 0;
    double secs;
    BENCH_DECLS;

    pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
    if (pkey_ctx == NULL) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: EVP_PKEY_CTX_new fail\n", __func__, __LINE__);
        return -1;
    }

    if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: rsa pkey verify init fail\n", __func__, __LINE__);
        err = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, padMode) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: rsa verify set padding %d fail\n", __func__, __LINE__, padMode);
		err = -1;
		goto err;
    }

    if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: rsa verify set md fail\n", __func__, __LINE__);
		err = -1;
		goto err;
    }

    if (padMode == RSA_PKCS1_PSS_PADDING) {
        if (EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, RSA_PSS_SALTLEN_MAX) != 1) {
			ERR_print_errors_fp(stderr);
            printf("%s %d: rsa pss verify set saltlen fail\n", __func__, __LINE__);
            err = -1;
            goto err;
        }
    }


    if (err == 0) {
        BENCH_START();
        do {			
			if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
				ERR_print_errors_fp(stderr);
				Log_Error("%s %d: pkey verify fail\n", __func__, __LINE__);
				err = -1;
				goto err;
			}
            cnt++;
        }
        while (BENCH_COND(5));

        secs = BENCH_SECS();
        printf("%-5s verify %10.2f ops/sec %12.3f us/op\n", alg,
               cnt / secs, secs / cnt * 1000000);
    }

err:
	EVP_PKEY_CTX_free(pkey_ctx);
	pkey_ctx = NULL;

	return err;
}

static int rsa_pkey_sign_bench_r(ENGINE *e, const char *alg, int	key_bitlen)
{
    int err;
	unsigned char alg_buf[50];
	unsigned char buf[64];
    unsigned char sig[512];
    size_t siglen;
    EVP_PKEY 	*pkey = NULL;
	char 		key_char[16] = {0};
	key_serial_t 	keyid = -1;
	char new_alg[50];
	const EVP_MD *md = EVP_sha256();
	int buflen = 32;
	int padMode = RSA_PKCS1_PADDING;
	char* token = NULL;

	memset(alg_buf, 0, sizeof(alg_buf));
	memcpy(alg_buf, alg, strlen(alg));

	token = strtok((char*)alg_buf, "-");

	while (token != NULL) {
		//printf("token %s\n", token);
		if (strcmp(token, "PKCS1") == 0) {
			padMode = RSA_PKCS1_PADDING;
		} else if (strcmp(token, "PSS") == 0) {
			padMode = RSA_PKCS1_PSS_PADDING;
		} else if (strcmp(token, "SHA256") == 0) {
			md = EVP_sha256();
			buflen = 32;
		} else if (strcmp(token, "SHA384") == 0) {
			md = EVP_sha384();
			buflen = 48;
		} else if (strcmp(token, "SHA512") == 0) {
			md = EVP_sha512();
			buflen = 64;
		}

		token = strtok(NULL, "-");
	}

	snprintf(new_alg, sizeof(new_alg), "%s-%d", alg, key_bitlen);
	//printf("new_alg %s\n", new_alg);

	keyid = crypto_generate_key(TEE_TYPE_RSA_KEYPAIR, key_bitlen);
	if (keyid < 0) {
		printf("%s %d: ecdsa generate key fail\n", __func__, __LINE__);
		return -1;
    }

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		return -2;
	}

	RAND_bytes(buf, buflen);

	siglen = sizeof(sig);

    err = rsa_pkey_evp_sign_bench(pkey, e, new_alg, md, padMode, buf, buflen, sig, &siglen);
	if (err != 0) {
		printf("%s %d: rsa sign fail\n", __func__, __LINE__);
		err = -2;
		goto err;
	}

	EVP_PKEY_free(pkey);
	pkey = NULL;

	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (pkey == NULL) {
		ERR_print_errors_fp(stderr);
		printf("%s %d: engine load private key %s fail\n", __func__, __LINE__, key_char);
		return -2;
	}

    err = rsa_pkey_evp_verify_bench(pkey, e, new_alg, md, padMode, buf, buflen, sig, siglen);
	if (err != 0) {
		printf("%s %d: rsa verify fail\n", __func__, __LINE__);
		err = -2;
		goto err;
	}

err:
	if (keyid >= 0) {
		crypto_invalidate_key(keyid);
	}
	if (pkey != NULL) {
		EVP_PKEY_free(pkey);
		pkey = NULL;
	}

    return err;
}

static int rsa_pkey_sign_bench(ENGINE *e, const char *alg)
{
	int err;

	err = rsa_pkey_sign_bench_r(e, alg, 2048);
	err += rsa_pkey_sign_bench_r(e, alg, 3072);
	err += rsa_pkey_sign_bench_r(e, alg, 4096);

	return err;
}

BENCH_ALG bench_alg[] = {
    BENCH_DECL("SHA224", digest_bench),
    BENCH_DECL("SHA256", digest_bench),
    BENCH_DECL("SHA384", digest_bench),
    BENCH_DECL("SHA512", digest_bench),
    BENCH_DECL("SHA3_224", digest_bench),
    BENCH_DECL("SHA3_256", digest_bench),
    BENCH_DECL("SHA3_384", digest_bench),
    BENCH_DECL("SHA3_512", digest_bench),
    BENCH_DECL("AES-ECB", cipher_bench),
    BENCH_DECL("AES-CBC", cipher_bench),
    BENCH_DECL("AES-CTR", cipher_bench),
    BENCH_DECL("AES-CFB", cipher_bench),
    BENCH_DECL("AES-OFB", cipher_bench),
    BENCH_DECL("AES-XTS", cipher_bench),
    BENCH_DECL("SM4-ECB", cipher_bench),
    BENCH_DECL("SM4-CBC", cipher_bench),
    BENCH_DECL("SM4-CTR", cipher_bench),
    BENCH_DECL("SM4-CFB", cipher_bench),
    BENCH_DECL("SM4-OFB", cipher_bench),
    BENCH_DECL("SM4-XTS", cipher_bench),
    BENCH_DECL("ECDSA-P256", ecdsa_pkey_bench),
    BENCH_DECL("ECDSA-P384", ecdsa_pkey_bench),
    BENCH_DECL("ECDSA-P521", ecdsa_pkey_bench),
    BENCH_DECL("RSA-PKCS1-SHA256-SIGN", rsa_pkey_sign_bench),
    BENCH_DECL("RSA-PKCS1-SHA384-SIGN", rsa_pkey_sign_bench),
    BENCH_DECL("RSA-PKCS1-SHA512-SIGN", rsa_pkey_sign_bench),
    BENCH_DECL("RSA-PSS-SHA256-SIGN", rsa_pkey_sign_bench),
    BENCH_DECL("RSA-PSS-SHA384-SIGN", rsa_pkey_sign_bench),
    BENCH_DECL("RSA-PSS-SHA512-SIGN", rsa_pkey_sign_bench),
};
#define BENCH_ALG_COUNT  (int)(sizeof(bench_alg) / sizeof(*bench_alg))

static void usage(void)
{
    printf("\n");
    printf("Usage: bench [options]\n");
    printf("  --help          Show this usage information.\n");
    printf("  --static        Run the benchmarks using the static engine.\n");
    printf("  --dir <path>    Location of wolfengine shared library.\n");
    printf("                  Default: .libs\n");
    printf("  --engine <str>  Name of wolfsslengine. Default: libwolfengine\n");
    printf("  --no-engine     Do not use an engine - use OpenSSL direct\n");
    printf("  --list          Display all algorithms\n");
    printf("  <num>           Run this bench case, but not all\n");
    printf("  <name>          Run this bench case, but not all\n");
}

int main(int argc, char *argv[])
{
    int err = 0;
    ENGINE *e = NULL;
    int staticBench = 0;
    const char *name = engine_hsm_id;
    const char *dir = ".libs";
    int i;
    int runAll = 1;
    int runBench = 1;

    for (--argc, ++argv; argc > 0; argc--, argv++) {
        if (strncmp(*argv, "--help", 6) == 0) {
            usage();
            runAll = 0;
            return 1;
        }
        else if (strncmp(*argv, "--static", 9) == 0) {
            staticBench = 1;
        }
        else if (strncmp(*argv, "--dir", 6) == 0) {
            argc--;
            argv++;
            if (argc == 0) {
                printf("\n");
                printf("Missing directory argument\n");
                usage();
                err = 1;
                break;
            }
            dir = *argv;
            printf("Engine directory: %s\n", dir);
        }
        else if (strncmp(*argv, "--engine", 9) == 0) {
            argc--;
            argv++;
            if (argc == 0) {
                printf("\n");
                printf("Missing engine argument\n");
                usage();
                err = 1;
                break;
            }
            name = *argv;
            printf("Engine: %s\n", name);
        }
        else if (strncmp(*argv, "--no-engine", 9) == 0) {
            name = NULL;
        }
        else if (strncmp(*argv, "--list", 7) == 0) {
            for (i = 0; i < BENCH_ALG_COUNT; i++) {
                printf("%2d: %s\n", i + 1, bench_alg[i].alg);
            }
            runBench = 0;
        }
        else if ((i = atoi(*argv)) > 0) {
            if (i > BENCH_ALG_COUNT) {
                printf("Test case %d not found\n", i);
                err = 1;
                break;
            }

            printf("Run bench: %d - %s\n", i, bench_alg[i-1].alg);
            bench_alg[i-1].run = 1;
            runAll = 0;
        }
        else {
            for (i = 0; i < BENCH_ALG_COUNT; i++) {
                if (strncmp(*argv, bench_alg[i].alg,
                            strlen(bench_alg[i].alg)) == 0) {
                    bench_alg[i].run = 1;
                    runAll = 0;
                    break;
                }
            }
            if (i == BENCH_ALG_COUNT) {
                printf("\n");
                printf("Unrecognized option: %s\n", *argv);
                usage();
                err = 1;
                break;
            }
        }
    }

    if (err == 0 && runBench && name != NULL) {
        printf("\n");

        /* Set directory where wolfsslengine library is stored */
#if !defined(_MSC_VER) && !defined(__MINGW32__) && !defined(__CYGWIN__) && !defined(_WIN32_WCE)
        //setenv("OPENSSL_ENGINES", dir, 1);
#endif

        if (staticBench == 1) {
                printf("Running benchmarks using static engine.\n");
                test_static_load_hsm_engine();
                name = engine_hsm_id;
            }
            else {
                printf("Running benchmarks using dynamic engine.\n");
//            #if OPENSSL_VERSION_NUMBER >= 0x10100000L
//                OPENSSL_init_ssl(OPENSSL_INIT_ENGINE_DYNAMIC |
//                                 OPENSSL_INIT_LOAD_CONFIG,
//                                 NULL);
//            #else
				ENGINE_load_dynamic();
//            #endif
            }

        e = ENGINE_by_id(name);
        if (e == NULL) {
            printf("ERR: Failed to find engine %s!\n", name);
            err = 1;
        }
    }
    else if (err == 0 && runBench) {
        printf("\n");

        OPENSSL_init();
    }

    if (err == 0 && runBench) {
        for (i = 0; i < BENCH_ALG_COUNT; i++) {
            if (!runAll && !bench_alg[i].run) {
                continue;
            }

            if (bench_alg[i].func(e, bench_alg[i].alg) != 0) {
                printf("Error during benchmark operation\n");
            }
        }

        ENGINE_free(e);
    #if OPENSSL_VERSION_NUMBER >= 0x10100000L
        OPENSSL_cleanup();
    #endif
    }

    return err;
}
