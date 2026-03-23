#include "hb_st_key_manager.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include <log.h>

#include <openssl/evp.h>
#include <openssl/ec.h>
#include <openssl/conf.h>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>

#ifdef CONFIG_OPENSSL_VERSION_1
#include <openssl/engine.h>

#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>

#include <hsm_engine.h>
#endif

#ifdef CONFIG_OPENSSL_VERSION_3
#include <openssl/pem.h>
#include <openssl/core_dispatch.h>
#include <openssl/core_names.h>

#include <openssl/provider.h>
#include <hsm_provider.h>
#endif

#ifdef LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "st_sample"	/**< ALOGE show */

#define PATH_LEN_MAX 		256
#define PAY_LOAD 			4096

typedef enum {
	HB_ST_AES128_TEST = 0,
	HB_ST_AES192_TEST,
	HB_ST_AES256_TEST,
	HB_ST_CMAC_AES_TEST,
	HB_ST_HMAC_SHA224_TEST,
	HB_ST_HMAC_SHA256_TEST,
	HB_ST_HMAC_SHA384_TEST,
	HB_ST_HMAC_SHA512_TEST,
	HB_ST_HMAC_SM3_TEST,
	HB_ST_SM4_TEST,
	HB_ST_HMAC_SHA3_224_TEST,
	HB_ST_HMAC_SHA3_256_TEST,
	HB_ST_HMAC_SHA3_384_TEST,
	HB_ST_HMAC_SHA3_512_TEST,
	HB_ST_GENERIC_SECRET_TEST,
	// HB_ST_RSA1024_TEST,
	HB_ST_RSA2048_TEST,
	HB_ST_RAS4096_TEST,
	HB_ST_ECC256_TEST,
	HB_ST_ED25519_TEST,
	HB_ST_X25519_TEST,
	HB_ST_SM2_DSA_TEST,
	HB_ST_SM2_KEP_TEST,
	HB_ST_SM2_PKE_TEST,
#ifndef  CONFIG_HB_SM9_NOT_SUPPORT
	HB_ST_SM9_DSA_TEST,
	HB_ST_SM9_KEP_TEST,
	HB_ST_SM9_PKE_TEST,
#endif /*  CONFIG_HB_SM9_NOT_SUPPORT */
	HB_ST_ED448_TEST,
	HB_ST_X448_TEST,
	HB_ST_AES128_SIGN_TEST,
	HB_ST_AES192_SIGN_TEST,
	HB_ST_AES256_SIGN_TEST,
	// HB_ST_RSA1024_SIGN_TEST,
	HB_ST_RSA2048_SIGN_TEST,
	HB_ST_RAS4096_SIGN_TEST,
	HB_ST_ECC256_SIGN_TEST,
	HB_ST_ED25519_SIGN_TEST,
	HB_ST_X25519_SIGN_TEST,
	// HB_ST_RSA1024PUB_TEST,
	HB_ST_RSA2048PUB_TEST,
	HB_ST_RAS4096PUB_TEST,
	HB_ST_ECC256PUB_TEST,
	HB_ST_ED25519PUB_TEST,
	HB_ST_X25519PUB_TEST,
	HB_ST_ECC384PUB_TEST,
	HB_ST_ECC521PUB_TEST,
	HB_ST_SM2_DSAPUB_TEST,
	HB_ST_SM2_KEPPUB_TEST,
	HB_ST_SM2_PKEPUB_TEST,
#ifndef  CONFIG_HB_SM9_NOT_SUPPORT
	HB_ST_SM9_DSAPUB_TEST,
	HB_ST_SM9_KEPPUB_TEST,
	HB_ST_SM9_PKEPUB_TEST,
#endif /*  CONFIG_HB_SM9_NOT_SUPPORT */
	HB_ST_ED448PUB_TEST,
	HB_ST_X448PUB_TEST,
}hb_st_key_type_test;

typedef struct {
	unsigned int keysize;
	unsigned int keytype;
	char newkey[128];	/* 设备生成key，填写命令 */
	char rawkey[128];	/* 客户原生key，填写路径 */
	char kekkey[128];	/* 客户加密key，填写路径 */
	char rawsig[128];	/* 客户raw签名，填写路径 */
	char keksig[128];	/* 客户kek签名，填写路径 */
	char nkpath[128]; /* 存储路径 */
	char rkpath[128]; /* 存储路径 */
	char kkpath[128]; /* 存储路径 */
}hb_st_key_info_test;

static void hb_st_get_rand(char *buffer, size_t buflen)
{
	int32_t data;

	data = rand();
	snprintf(buffer, buflen, "%08x", data);
}

hb_st_key_info_test key_info_map[] = {
/* 对称密钥和私钥 */
{128, TEE_TYPE_AES, "new 128 keytype=0xA0000010", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128kek", "", "", "/storage/secure/aes128new", "/storage/secure/aes128", "/storage/secure/aes128kek"},
{192, TEE_TYPE_AES, "new 192 keytype=0xA0000010", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192kek", "", "", "/storage/secure/aes192new", "/storage/secure/aes192", "/storage/secure/aes192kek"},
{256, TEE_TYPE_AES, "new 256 keytype=0xA0000010", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256kek", "", "", "/storage/secure/aes256new", "/storage/secure/aes256", "/storage/secure/aes256kek"},
{128, TEE_TYPE_CMAC_AES, "new 128 keytype=0xA0000010", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128kek", "", "", "/storage/secure/aes128new", "/storage/secure/aes128", "/storage/secure/aes128kek"},
{224, TEE_TYPE_HMAC_SHA224, "new 224 keytype=0xA0000003", "", "", "", "", "", "", ""},
{256, TEE_TYPE_HMAC_SHA256, "new 256 keytype=0xA0000004", "", "", "", "", "", "", ""},
{384, TEE_TYPE_HMAC_SHA384, "new 384 keytype=0xA0000005", "", "", "", "", "", "", ""},
{512, TEE_TYPE_HMAC_SHA512, "new 512 keytype=0xA0000006", "", "", "", "", "", "", ""},
{256, TEE_TYPE_HMAC_SM3, "new 256 keytype=0xA0000007", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM4, "new 256 keytype=0xA0000014", "", "", "", "", "", "", ""},
{224, TEE_TYPE_HMAC_SHA3_224, "new 224 keytype=0xA0000008", "", "", "", "", "", "", ""},
{256, TEE_TYPE_HMAC_SHA3_256, "new 256 keytype=0xA0000009", "", "", "", "", "", "", ""},
{384, TEE_TYPE_HMAC_SHA3_384, "new 384 keytype=0xA000000A", "", "", "", "", "", "", ""},
{512, TEE_TYPE_HMAC_SHA3_512, "new 512 keytype=0xA000000B", "", "", "", "", "", "", ""},
{512, TEE_TYPE_GENERIC_SECRET, "new 512 keytype=0xA0000000", "", "", "", "", "", "", ""},
// {1024, TEE_TYPE_RSA_KEYPAIR, "new 1024 keytype=0xA1000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa1024", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa1024kek", "", "", "/storage/secure/rsa1024new", "/storage/secure/rsa1024", "/storage/secure/rsa1024kek"},
{2048, TEE_TYPE_RSA_KEYPAIR, "new 2048 keytype=0xA1000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048kek", "", "", "/storage/secure/rsa2048new", "/storage/secure/rsa2048", "/storage/secure/rsa2048kek"},
{4096, TEE_TYPE_RSA_KEYPAIR, "new 4096 keytype=0xA1000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa4096", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa4096kek", "", "", "/storage/secure/rsa4096new", "/storage/secure/rsa4096", "/storage/secure/rsa4096kek"},
{256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa256", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa256kek", "", "", "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256", "/storage/secure/ecdsa256kek"},
{256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ed25519", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ed25519kek", "", "", "/storage/secure/ed25519new", "/storage/secure/ed25519", "/storage/secure/ed25519kek"},
{256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/x25519", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/x25519kek", "", "", "/storage/secure/x25519new", "/storage/secure/x25519", "/storage/secure/x25519kek"},
{256, TEE_TYPE_SM2_DSA_KEYPAIR, "new 256 keytype=0xA1000045", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_KEP_KEYPAIR, "new 256 keytype=0xA1000046", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_PKE_KEYPAIR, "new 256 keytype=0xA1000047", "", "", "", "", "", "", ""},
#ifndef  CONFIG_HB_SM9_NOT_SUPPORT
{256, TEE_TYPE_SM9_DSA_KEYPAIR, "new 256 keytype=0xA100004a", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_KEP_KEYPAIR, "new 256 keytype=0xA100004b", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_PKE_KEYPAIR, "new 256 keytype=0xA100004c", "", "", "", "", "", "", ""},
#endif /*  CONFIG_HB_SM9_NOT_SUPPORT */
{456 , TEE_TYPE_ED448_KEYPAIR, "new 456 keytype=0xA1000048", "", "", "", "", "", "", ""},
{456, TEE_TYPE_X448_KEYPAIR, "new 456 keytype=0xA1000049", "", "", "", "", "", "", ""},
{128, TEE_TYPE_AES, "new 128 keytype=0xA0000010", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128keksign", "/storage/secure/aes128new", "/storage/secure/aes128sign", "/storage/secure/aes128keksign"},
{192, TEE_TYPE_AES, "new 192 keytype=0xA0000010", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192keksign", "/storage/secure/aes192new", "/storage/secure/aes192sign", "/storage/secure/aes192keksign"},
{256, TEE_TYPE_AES, "new 256 keytype=0xA0000010", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256keksign", "/storage/secure/aes256new", "/storage/secure/aes256sign", "/storage/secure/aes256keksign"},
// {1024, TEE_TYPE_RSA_KEYPAIR, "new 1024 keytype=0xA1000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa1024", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa1024kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa1024sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa1024keksign", "/storage/secure/rsa1024new", "/storage/secure/rsa1024sign", "/storage/secure/rsa1024keksign"},
{2048, TEE_TYPE_RSA_KEYPAIR, "new 2048 keytype=0xA1000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048keksign", "/storage/secure/rsa2048new", "/storage/secure/rsa2048sign", "/storage/secure/rsa2048keksign"},
{4096, TEE_TYPE_RSA_KEYPAIR, "new 4096 keytype=0xA1000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa4096", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa4096kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa4096sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa4096keksign", "/storage/secure/rsa4096new", "/storage/secure/rsa4096sign", "/storage/secure/rsa4096keksign"},
{256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa256", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa256kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa256sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa256keksign", "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256sign", "/storage/secure/ecdsa256keksign"},
{256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ed25519", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ed25519kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ed25519sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ed25519keksign", "/storage/secure/ed25519new", "/storage/secure/ed25519sign", "/storage/secure/ed25519keksign"},
{256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/x25519", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/x25519kek", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/x25519sign", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/x25519keksign", "/storage/secure/x25519new", "/storage/secure/x25519sign", "/storage/secure/x25519keksign"},
/* 公钥 */
// {1024, TEE_TYPE_RSA_PUBLIC_KEY, "new 1024 keytype=0xA0000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa1024pub", "", "", "", "", "", ""},
{2048, TEE_TYPE_RSA_PUBLIC_KEY, "new 2048 keytype=0xA0000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048pub", "", "", "", "", "", ""},
{4096, TEE_TYPE_RSA_PUBLIC_KEY, "new 4096 keytype=0xA0000030", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa4096pub", "", "", "", "", "", ""},
{256, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 256 keytype=0xA0000041", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa256pub", "", "", "", "", "", ""},
{256, TEE_TYPE_ED25519_PUBLIC_KEY, "new 256 keytype=0xA0000043", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ed25519pub", "", "", "", "", "", ""},
{256, TEE_TYPE_X25519_PUBLIC_KEY, "new 256 keytype=0xA0000044", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/x25519pub", "", "", "", "", "", ""},
{384, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 384 keytype=0xA0000041", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa384_pub.pem", "", "", "", "", "", ""},
{521, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 521 keytype=0xA0000041", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/ecdsa521_pub.pem", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_DSA_PUBLIC_KEY, "new 256 keytype=0xA0000045", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/sm2_public_key.pem", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_KEP_PUBLIC_KEY, "new 256 keytype=0xA0000046", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_PKE_PUBLIC_KEY, "new 256 keytype=0xA0000047", "", "", "", "", "", "", ""},
#ifndef  CONFIG_HB_SM9_NOT_SUPPORT
{256, TEE_TYPE_SM9_DSA_PUBLIC_KEY, "new 256 keytype=0xA000004a", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_KEP_PUBLIC_KEY, "new 256 keytype=0xA000004b", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_PKE_PUBLIC_KEY, "new 256 keytype=0xA000004c", "", "", "", "", "", "", ""},
#endif /*  CONFIG_HB_SM9_NOT_SUPPORT */
{456, TEE_TYPE_ED448_PUBLIC_KEY, "new 456 keytype=0xA0000048", "", "", "", "", "", "", ""},
{456, TEE_TYPE_X448_PUBLIC_KEY, "new 456 keytype=0xA0000049", "", "", "", "", "", "", ""},
};
/* 特殊导出验证文件 */
typedef struct {
	char aesraw[128];	/* 客户原生key+cloud加密，填写路径 */
	char aeskek[128];	/* 客户kek加密+cloud加密，填写命令 */
}hb_st_key_clouden_test;

hb_st_key_clouden_test aes_clouden_map[] = {
{"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128cloud", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes128kekcloud"},
{"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192cloud", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes192kekcloud"},
{"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256cloud", "/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/aes256kekcloud"}
};


static size_t read_file_data(const char *filepath, char *buffer, size_t buflen)
{
	FILE *fp = NULL;
	size_t ret;

	fp = fopen(filepath, "r");
	if (fp == NULL) {
		ALOGE("Unknow filepath %s\n", filepath);
		return 0;
	}
	ret = fread(buffer, 1, buflen, fp);
	fclose(fp);
	return ret;
}

int64_t InitDinitTest()
{
	int64_t ret;
	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}
	ret = hb_st_key_deinit();
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}
	return ret;
}

int64_t StoreReadImportInvalidateDeleteTest()
{
	int64_t ret;
	hb_key_meta_data *key_meta_data = NULL;
	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		return ret;
	}

	int64_t key_ser;

	char *ser_pubkey_pub_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	int keydata_len;
	int dig_len;

	hb_key_meta_data meta_data = {0};

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 4096);
	if (serpublen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 4096);
	if (serpubsiglen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}

	keydata_len = serpublen;
	dig_len = serpubsiglen;

	ALOGI("data size %ld %ld\n", serpublen, serpubsiglen);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b10000;/*明文，需要一级公钥验签bit4 = 1*/
	key_meta_data->key_type    = TEE_TYPE_RSA_PUBLIC_KEY;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = keydata_len;
	key_meta_data->digest_len  = dig_len;
	memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
	memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig, serpubsiglen);

	ALOGI("---------------------------enter store\n");
	/* 存储 hb_st_key_store*/
	ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}

	/* 读取HEAD hb_st_key_info_read*/
	ALOGI("---------------------------enter read\n");
	ret = hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}
	if (memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)) != 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}

	ALOGI("--------------------------enter import\n");
	key_ser = hb_st_key_import("/storage/secure/servicepubsig", NULL);
	if (key_ser < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}

	ALOGI("----------------------------enter invalidate\n");
	ret = hb_st_key_invalidate(key_ser);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}

	ret = hb_st_key_delete("/storage/secure/servicepubsig", &meta_data);

__exit:
	if (key_meta_data != NULL)
		free(key_meta_data);

	hb_st_key_deinit();
	return ret;
}

int64_t DirectImportTest()
{
	int64_t ret;
	int64_t key_ser;
	hb_key_meta_data *key_meta_data = NULL;

	char *ser_pubkey_pub_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	int keydata_len;
	int dig_len;

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return ret;
	}

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	if (serpublen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	if (serpubsiglen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}

	keydata_len = serpublen;
	dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b10000;/*明文，需要一级公钥验签bit4 = 1*/
	key_meta_data->key_type    = TEE_TYPE_RSA_PUBLIC_KEY;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = keydata_len;
	key_meta_data->digest_len  = dig_len;
	memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
	memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig, dig_len);

	key_ser = hb_st_key_import(NULL, key_meta_data);
	if (key_ser < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit;
	}
	ret = hb_st_key_invalidate(key_ser);

__exit:
	if (key_meta_data != NULL)
		free(key_meta_data);

	hb_st_key_deinit();
	return ret;
}

int64_t shortKeySignImportTest()
{
	int64_t ret;
	int64_t key_ser;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	int64_t key_ser2;
#endif

	char *ser_pubkey_pub_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	int keydata_len;
	int dig_len;

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return ret;
	}

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	if (serpublen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	if (serpubsiglen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	hb_key_meta_data *key_meta_data;
	keydata_len = serpublen;
	dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b10000;/*明文，需要一级公钥验签bit4 = 1*/
	key_meta_data->key_type    = TEE_TYPE_RSA_PUBLIC_KEY;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = keydata_len;
	key_meta_data->digest_len  = dig_len;
	memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
	memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig, dig_len);

	key_ser = hb_st_key_import(NULL, key_meta_data);
	free(key_meta_data);
	if (key_ser < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	ser_pubkey_pub_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/custom_kek_cipher";
	ser_pubkey_pubsig_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/custom_kek_sig";

	memset(ser_pubkey_pub_data, 0, 2048);
	memset(ser_pubkey_pub_sig, 0, 2048);

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	if (serpublen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	if (serpubsiglen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}

	keydata_len = serpublen;
	dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b01010;/*明文，需要一级公钥验签bit4 = 1*/
	key_meta_data->key_type    = TEE_TYPE_AES;
	key_meta_data->keysize	   = 256;
	key_meta_data->keydata_len = keydata_len;
	key_meta_data->digest_len  = dig_len;
	memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
	memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig, dig_len);

	key_ser2 = hb_st_key_import(NULL, key_meta_data);
	free(key_meta_data);
	if (key_ser2 < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}

	ret = hb_st_key_invalidate(key_ser2);

__exit2:
#endif
	hb_st_key_invalidate(key_ser);

__exit1:
	hb_st_key_deinit();
	return ret;
}

int64_t GenkeyExport(hb_st_key_type_test key_type_test)
{
	int64_t key_ser, key_ser2, key_ser3;
	long ret;
	char des[HB_MAX_PATH_LEN];
	char read_buf[PAY_LOAD];
	size_t buflen = PAY_LOAD;
	char *pload = key_info_map[key_type_test].newkey;
	int pload_len = strlen(pload);
	hb_key_meta_data *key_meta_data;

	/* 生成密钥 */
	hb_st_get_rand(des,sizeof(des));
	key_ser = hb_st_key_add("secure-key", des, pload, pload_len, -4);
	if (key_ser < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}

	/* 导出密钥 */
	ret = hb_st_skey_read(key_ser, read_buf, buflen);
	if (ret < 0 || ret > (int64_t)buflen) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	buflen = ret;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + buflen);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + buflen);

	key_meta_data->version 	= 0xbadbeef;
	key_meta_data->key_src 	= 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b1;
	key_meta_data->key_type	= key_info_map[key_type_test].keytype;
	key_meta_data->keysize 	= key_info_map[key_type_test].keysize;
	key_meta_data->keydata_len = buflen;
	memcpy(key_meta_data->payload, read_buf, buflen);

	key_ser2 = hb_st_key_import(NULL, key_meta_data);
	if (key_ser2 < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		free(key_meta_data);
		goto __exit1;
	}

	free(key_meta_data);

	if (key_type_test <= HB_ST_GENERIC_SECRET_TEST) {
		buflen = PAY_LOAD;
		ret = hb_st_key_spec_read(key_ser, read_buf, buflen, 0);
		if (ret < 0 || ret > (int64_t)buflen) {
			ret = -1;
			ALOGE("%s %d\n\r", __func__, __LINE__);
			goto __exit2;
		}
	}

	if (key_type_test >= HB_ST_RSA2048_TEST) {
		buflen = PAY_LOAD;
		ret = hb_st_pubkey_read(key_ser, read_buf, buflen);
		if (ret < 0 || ret > (int64_t)buflen) {
			ret = -1;
			ALOGE("%s %d\n\r", __func__, __LINE__);
			goto __exit2;
		}

		buflen = ret;

		key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + buflen);
		if (key_meta_data == NULL) {
			ret = -1;
			ALOGE("%s %d\n\r", __func__, __LINE__);
			goto __exit2;
		}
		memset(key_meta_data, 0, sizeof(hb_key_meta_data) + buflen);

		key_meta_data->version 	= 0xbadbeef;
		key_meta_data->key_src 	= 0;
		key_meta_data->export_type = 0;
		key_meta_data->key_st_type = 0b0;
		key_meta_data->key_type	= key_info_map[key_type_test].keytype & 0xfeffffff;
		key_meta_data->keysize 	= key_info_map[key_type_test].keysize;
		key_meta_data->keydata_len = buflen;
		memcpy(key_meta_data->payload, read_buf, buflen);

		ALOGI("---------pub keytype %x\n", key_meta_data->key_type);

		key_ser3 = hb_st_key_import(NULL, key_meta_data);
		free(key_meta_data);
		if (key_ser3 < 0) {
			ret = -1;
			ALOGE("%s %d\n\r", __func__, __LINE__);
			goto __exit2;
		}
		hb_st_key_invalidate(key_ser3);
	}

	ALOGI("---------key_type_test %d\n", key_type_test);
	ALOGI("---------rawkey %s\n", key_info_map[key_type_test].rawkey);
	ALOGI("---------keytype %x\n", key_info_map[key_type_test].keytype);

	/* 注销密钥 */
__exit2:
	hb_st_key_invalidate(key_ser2);
__exit1:
	hb_st_key_invalidate(key_ser);

	if (ret < 0)
		return ret;
	else
		return 0;
}

int64_t GenkeyReadExportImportTest()
{
	int64_t ret;
	int i;

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return ret;
	}

	for (i = HB_ST_AES128_TEST; i <= HB_ST_X448_TEST; i++) {
		ret = GenkeyExport((hb_st_key_type_test)i);
		if (ret != 0) {
			hb_st_key_deinit();
			ALOGE("%s %d\n\r", __func__, __LINE__);
			return ret;
		}
	}

	ret = hb_st_key_deinit();

	return ret;
}

#ifndef  CONFIG_HB_SM9_NOT_SUPPORT
int64_t GenkeySM9TMPTest()
{
	int64_t key_ser;
	key_serial_t masterkey_id;
	long ret;
	char desmain[HB_MAX_PATH_LEN];
	char des[HB_MAX_PATH_LEN];
	uint8_t id[] = {0x95, 0x95, 0x68, 0x09};
	size_t id_len = sizeof(id);
	char pload[100];
	int pload_len;
	/* 生成密钥 */
	hb_st_get_rand(des,sizeof(des));
	hb_st_get_rand(desmain,sizeof(desmain));

	masterkey_id = hb_st_key_add("secure-key", desmain, "new 256 keytype=0xA100004b", strlen("new 256 keytype=0xA100004b"), -4);
	if (masterkey_id < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}
	snprintf(pload, 100, "%s%s0x%lx%s0x%lx%s0x%x", "new 256 keytype=0xA100004d",
    		" masterkeyid=", masterkey_id, " idaddr=", (int64_t)&id[0], " idsize=", (uint32_t)id_len);
	pload_len = strlen(pload);

	key_ser = hb_st_key_add("secure-key", des, pload, pload_len, -4);
	if (key_ser < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		hb_st_key_invalidate(masterkey_id);
		return -1;
	}

	/* 注销密钥 */
	ret = hb_st_key_invalidate(key_ser);
	ret = hb_st_key_invalidate(masterkey_id);
	return ret;
}
#endif /*  CONFIG_HB_SM9_NOT_SUPPORT */

int64_t DscriptionImportSearchTest()
{
	int64_t ret;
	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return ret;
	}

	int32_t key_ser;
	int32_t key_ser2;

	char *ser_pubkey_pub_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;
	hb_key_meta_data *key_meta_data = NULL;
	int keydata_len;
	int dig_len;

	hb_key_meta_data meta_data = {0};

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	if (serpublen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	if (serpubsiglen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	keydata_len = serpublen;
	dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b10000;/*明文，需要一级公钥验签bit4 = 1*/
	key_meta_data->key_type    = TEE_TYPE_RSA_PUBLIC_KEY;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = keydata_len;
	key_meta_data->digest_len  = dig_len;
	memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
	memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig, serpubsiglen);

	/* 存储 hb_st_key_store*/
	ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);	
	if (ret != HBST_OK) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		free(key_meta_data);
		goto __exit1;
	}

	/* 读取HEAD hb_st_key_info_read*/
	ret = hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data);
	if (ret != HBST_OK) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		free(key_meta_data);
		goto __exit2;
	}
	if (memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)) != 0) {
		free(key_meta_data);
		ALOGE("%s %d\n\r", __func__, __LINE__);
		ret = -1;
		goto __exit2;
	}
	free(key_meta_data);

	key_ser = hb_st_keydesc_import("/storage/secure/servicepubsig", NULL, "TestKey");
	if (key_ser < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	key_ser2 = hb_st_key_search(-4, "secure-key", "TestKey", 0);
	hb_st_key_invalidate(key_ser);
	if (key_ser != key_ser2) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}

__exit2:
	hb_st_key_delete("/storage/secure/servicepubsig", &meta_data);

__exit1:
	hb_st_key_deinit();
	return ret;
}

int64_t DscriptionDirectImportTest()
{
	int64_t key_ser;
	hb_key_meta_data *key_meta_data;
	char custom_cipher_data[4096] = {0};
	int64_t ret;

	size_t keylen = 0;
	size_t siglen = 0;

	char * buffer = NULL;
	size_t buflen = 4096;

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return ret;
	}

	keylen = read_file_data(key_info_map[HB_ST_RAS4096_TEST].rawkey, custom_cipher_data, 4096);
	if (keylen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylen + siglen);
	if (key_meta_data == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + siglen);

	key_meta_data->version 	= 0xbadbeef;
	key_meta_data->key_src 	= 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b0;/*明文*/
	key_meta_data->key_type	= key_info_map[HB_ST_RAS4096_TEST].keytype;
	key_meta_data->keysize 	= key_info_map[HB_ST_RAS4096_TEST].keysize;
	key_meta_data->keydata_len = keylen;
	memcpy(key_meta_data->payload, custom_cipher_data, keylen);

	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "TestKey");
	free(key_meta_data);
	if (key_ser < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	buffer = (char *)malloc(buflen);
	if (buffer == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	ret = hb_st_pubkey_read(key_ser, buffer, buflen);
	free(buffer);
	if (ret <= 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		ret = -1;
		goto __exit2;
	}
	ret = 0;

__exit2:
	hb_st_key_invalidate(key_ser);

__exit1:
	hb_st_key_deinit();

	return ret;
}

int64_t InitControlTest()
{
	int64_t ret;
	ret = hb_st_key_init("SecStorMain", "SecStorBackup");
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return ret;
	}
	ret = hb_st_key_deinit();
	return ret;
}

int64_t KekImportTest()
{
	int64_t ret;
	int64_t key_ser;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	int64_t key_ser2;
#endif
	int keydata_len;

	char *rsa_pri_path = (char *)"/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048";

	char rsa_prikey_data[4096] = {0};

	size_t serprikeylen;
	char rsa_prikey_enc_data[4096] = {0};

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return ret;
	}

	ALOGI("before read\n");

	serprikeylen = read_file_data(rsa_pri_path, rsa_prikey_data, 4096);
	if (serprikeylen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	ALOGI("%s %d\n\r\n", __func__, __LINE__);

	hb_key_meta_data *key_meta_data;
	keydata_len = serprikeylen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len);

	ALOGI("%s %d\n\r\n", __func__, __LINE__);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00000;
	key_meta_data->key_type    = TEE_TYPE_RSA_KEYPAIR;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = keydata_len;
	key_meta_data->digest_len  = 0;
	memcpy(key_meta_data->payload, rsa_prikey_data, keydata_len);

	ALOGI("%s %d\n\r\n", __func__, __LINE__);

	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "base_2048_key");
	free(key_meta_data);
	if (key_ser < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	ALOGI("%s %d\n\r\n", __func__, __LINE__);

	size_t enc_data_len;

	ALOGI("%s %d\n\r\n", __func__, __LINE__);

	enc_data_len = hb_st_skey_read(key_ser, rsa_prikey_enc_data, 4096);
	if (enc_data_len <= 0 || enc_data_len > 4096) {
		hb_st_key_invalidate(key_ser);
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	ret = hb_st_key_invalidate(key_ser);
	if (ret != HBST_OK) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + enc_data_len);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + enc_data_len);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00001;/*soc kek*/
	key_meta_data->key_type    = TEE_TYPE_RSA_KEYPAIR;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = enc_data_len;
	key_meta_data->digest_len  = 0;
	memcpy(key_meta_data->payload, rsa_prikey_enc_data, enc_data_len);

	ALOGI("---------------------start import kek encry\n");
	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "soc_enc_2048");
	free(key_meta_data);
	if (key_ser < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	ret = hb_st_key_invalidate(key_ser);
	if (ret != HBST_OK) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	serprikeylen = read_file_data("/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/custom_kek_cipher", rsa_prikey_data, 4096);
	if (serprikeylen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + serprikeylen);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serprikeylen);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_st_type = 0b00010;
	key_meta_data->keysize	   = 256;
	key_meta_data->keydata_len = serprikeylen;
	key_meta_data->key_type    = TEE_TYPE_AES;
	memcpy(key_meta_data->payload, rsa_prikey_data, serprikeylen);

	ALOGI("----------------start import user key\n");
	key_ser2 = hb_st_keydesc_import(NULL, key_meta_data, "aes_key");
	free(key_meta_data);
	if (key_ser2 < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	serprikeylen = read_file_data("/app/sample/S83_Sample/S83E04_Module/secure_storage_sample/bin/hbst/rsa2048kek", rsa_prikey_data, 4096);
	if (serprikeylen == 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + serprikeylen);
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}

	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serprikeylen);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00100;/*user kek*/
	key_meta_data->key_type    = TEE_TYPE_RSA_KEYPAIR;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = serprikeylen;
	key_meta_data->digest_len  = 0;
	memcpy(key_meta_data->payload, rsa_prikey_data, serprikeylen);

	ALOGI("----------------start import user enc\n");
	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "user_enc_2048");
	free(key_meta_data);
	if (key_ser < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	ret = hb_st_key_invalidate(key_ser);

__exit2:
	hb_st_key_invalidate(key_ser2);
#endif

__exit1:
	hb_st_key_deinit();

	return ret;
}

char bin2hex(unsigned char i) {
	if (i < 10)
		return '0' + i;
	else
		return 'a' + i - 10;
}

int64_t UpdateTest()
{
	int64_t ret;
	int64_t key_ser1, key_ser2;
	uint8_t read_buf[4096], read_buf2[4096];
	size_t buflen = 4000, buflen2 = 4000;
	char *pload = key_info_map[HB_ST_RAS4096_TEST].newkey;
	int pload_len = strlen(pload);
	char update_pload[8192] = "";

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		return ret;
	}

	/* 生成密钥 */
	key_ser1 = hb_st_key_add("secure-key", "Update_test_first_key", pload, pload_len, -4);
	if (key_ser1 < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}

	/* 导出密钥 */
	ret = hb_st_skey_read(key_ser1, (char *)read_buf, buflen);
	if (ret < 0 || ret > (int64_t)buflen) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	buflen = ret;

	key_ser2 = hb_st_key_add("secure-key", "Update_test_second_key", pload, pload_len, -4);
	if (key_ser2 < 0) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}

	memcpy(update_pload, "update ", strlen("update "));
	for (size_t i = 0; i < buflen; ++i) {
		*(update_pload + strlen("update ") + 2 * i) = bin2hex(read_buf[i] / 16);
		*(update_pload + strlen("update ") + 2 * i + 1) = bin2hex(read_buf[i] % 16);
	}
	// sleep(1);
	ret = hb_st_key_update(key_ser2, update_pload, strlen(update_pload));
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit3;
	}

	ret = hb_st_skey_read(key_ser2, (char *)read_buf2, buflen2);
	if (ret < 0 || ret > (int64_t)buflen) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit3;
	}
	buflen2 = ret;

	ret = memcmp(read_buf, read_buf2, buflen);

__exit3:
	hb_st_key_invalidate(key_ser2);

__exit2:
	hb_st_key_invalidate(key_ser1);

__exit1:
	hb_st_key_deinit();

	return ret;
}

int64_t ShowKeyTest()
{
	struct hobot_km_base_info key_list[100];
	uint32_t key_list_size = sizeof(key_list);
	uint32_t max_index;
	int64_t ret;


	ALOGI("key_list_size %d\n", key_list_size);

	ret = hb_st_key_show(key_list, &key_list_size);
	if (ret != 0) {
		ALOGE("key_list_size %d\n", key_list_size);
		return ret;
	}
	max_index = key_list_size / sizeof(struct hobot_km_base_info);

	for (uint32_t i = 0; i < max_index; ++i) {
		ALOGI("key_id %ld\n", key_list[i].key_id);
		ALOGI("desc_str %s\n", key_list[i].desc_str);
		ALOGI("key_size %d\n", key_list[i].key_size);
		ALOGI("key_type %x\n", key_list[i].key_type);
		ALOGI("curve_type %x\n", key_list[i].curve_type);
		ALOGI("---------------------\n");
	}

	return ret;
}

int64_t fileStoreLoadinRPMBTest()
{
	int64_t ret;
	hb_key_meta_data *key_meta_data;
	uint8_t *decrypt_data;
	char *pload = key_info_map[HB_ST_AES128_TEST].newkey;
	int pload_len = strlen(pload);
	int64_t key_ser;
	unsigned char encryptedkey[] = {
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88
	};

	key_ser = hb_st_key_add("secure-key", "encrypt-key", pload, pload_len, -4);
	if (key_ser < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	key_meta_data->keydata_len = sizeof(encryptedkey);
	key_meta_data->keyid = key_ser;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 1;
	memcpy(key_meta_data->payload, encryptedkey, sizeof(encryptedkey));

	ret = hb_st_key_init(NULL, NULL);
	if (ret !=0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	ret = hb_st_file_store("/storage/secure/test", key_meta_data, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit3;
	}
	ret = hb_st_file_load("/storage/secure/test", key_meta_data, &decrypt_data);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit4;
	}
	ret = memcmp(((hb_key_meta_data *)decrypt_data)->payload, encryptedkey, sizeof(encryptedkey));
	free(decrypt_data);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit4;
	}
	ret = hb_st_data_delete("/storage/secure/test", NULL);
	goto __exit3;

__exit4:
	hb_st_data_delete("/storage/secure/test", NULL);

__exit3:
	hb_st_key_deinit();

__exit2:
	free(key_meta_data);

__exit1:
	hb_st_key_invalidate(key_ser);

	return ret;
}

int64_t fileStoreLoadinREETest()
{
	int64_t ret;
	hb_key_meta_data *key_meta_data;
	uint8_t *decrypt_data;
	char *pload = key_info_map[HB_ST_AES128_TEST].newkey;
	int pload_len = strlen(pload);
	int64_t key_ser;
	unsigned char encryptedkey[10*1024] = {
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
		0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88
	};

	key_ser = hb_st_key_add("secure-key", "encrypt-key", pload, pload_len, -4);
	if (key_ser < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	if (key_meta_data == NULL) {
		ret = -1;
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	key_meta_data->keydata_len = sizeof(encryptedkey);
	key_meta_data->keyid = key_ser;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 1;
	key_meta_data->store_mode = 1;
	memcpy(key_meta_data->payload, encryptedkey, sizeof(encryptedkey));

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit2;
	}
	ret = hb_st_file_store("/storage/secure/test", key_meta_data, NULL);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit3;
	}
	ret = hb_st_file_load("/storage/secure/test", key_meta_data, &decrypt_data);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit4;
	}
	ret = memcmp(((hb_key_meta_data *)decrypt_data)->payload, encryptedkey, sizeof(encryptedkey));
	free(decrypt_data);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		goto __exit4;
	}
	ret = hb_st_data_delete("/storage/secure/test", key_meta_data);
	goto __exit3;

__exit4:
	hb_st_data_delete("/storage/secure/test", key_meta_data);

__exit3:
	hb_st_key_deinit();

__exit2:
	free(key_meta_data);

__exit1:
	hb_st_key_invalidate(key_ser);
	return ret;
}

struct testList {
	int64_t (*test)();
	char *test_name;
};

int64_t GenkeyExportStoreImportToOpteeTest()
{
	int64_t key_ser, key_ser2;
	long ret;
	char des[HB_MAX_PATH_LEN];
	char read_buf[PAY_LOAD];
	size_t buflen = PAY_LOAD;
	char *pload = key_info_map[HB_ST_X25519_TEST].newkey;
	int pload_len = strlen(pload);
	hb_key_meta_data *key_meta_data;

	ret = hb_st_key_init(NULL, NULL);

	/* 生成密钥 */
	hb_st_get_rand(des,sizeof(des));
	key_ser = hb_st_key_add("secure-key", des, pload, pload_len, -4);
	if (key_ser < 0) {
		ALOGE("%s %d %lx\n\r", __func__, __LINE__, key_ser);
		return 1;
	}

	/* 导出密钥 */
	ret = hb_st_skey_read(key_ser, read_buf, buflen);
	if (ret < 0 || ret > (long)buflen) {
		ALOGE("%s %d %ld\n\r", __func__, __LINE__, ret);
		ret = hb_st_key_invalidate(key_ser);
		return 1;
	}
	buflen = ret;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + buflen);
	if (key_meta_data == NULL) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		ret = hb_st_key_invalidate(key_ser);
		return 1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + buflen);

	key_meta_data->version 	= 0xbadbeef;
	key_meta_data->key_src 	= 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b1;
	key_meta_data->key_type	= key_info_map[HB_ST_X25519_TEST].keytype;
	key_meta_data->keysize 	= key_info_map[HB_ST_X25519_TEST].keysize;
	key_meta_data->keydata_len = buflen;
	memcpy(key_meta_data->payload, read_buf, buflen);

	ret = hb_st_key_store("/storage/secure/genkey", key_meta_data);

	key_meta_data->key_workspace = 1;

	key_ser2 = hb_st_key_import("/storage/secure/genkey", key_meta_data);
	if (key_ser2 < 0) {
		ALOGE("%s %d %lx\n\r", __func__, __LINE__, key_ser2);
		ret = hb_st_key_invalidate(key_ser);
		return 1;
	}

	/* printf("%lx\n\r", key_ser2); */

	free(key_meta_data);

	/* 注销密钥 */
	ret = hb_st_key_invalidate(key_ser2);
	ret = hb_st_key_invalidate(key_ser);
	if (ret < 0) {
		return ret;
	}

	ret = hb_st_key_deinit();

	return 0;
}

#ifdef CONFIG_OPENSSL_VERSION_1

int dynamic_load_hsm_engine(ENGINE **e)
{
	int ret = 0;
	ENGINE *engine = NULL;
	static const char *engine_hsm_id = "hsm_engine";

	OpenSSL_add_all_algorithms();

	engine = ENGINE_by_id(engine_hsm_id);
	if (engine == NULL) {
		ENGINE_load_dynamic();
		engine = ENGINE_by_id(engine_hsm_id);
		/* the engine isn't available */
		if (engine == NULL) {
			ERR_print_errors_fp(stderr);
			printf("failed to find hsm engine!\n");
			return -1;
		}
	}

	ret = ENGINE_init(engine);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		printf("failed to init hsm engine!\n");
		ENGINE_free(engine);
		return -1;
	}

	*e = engine;
	return ret;
}

void dynamic_free_hsm_engine(ENGINE *e)
{
	ENGINE_finish(e);
	ENGINE_free(e);
}

int rsa_pkey_sign(ENGINE *e, const EVP_MD *md, key_serial_t keyid, const unsigned char *digest, size_t digest_len, unsigned char *signature, size_t *signature_len, int pad_mode)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
	EVP_PKEY *pkey = NULL;
	char key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_private_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (!pkey) {
		ERR_print_errors_fp(stderr);
		return -1;
	}

	pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
	if (pkey_ctx == NULL) {
		EVP_PKEY_free(pkey);
		ERR_print_errors_fp(stderr);
		return -2;
	}

	if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, pad_mode) != 1) {
		ret = -4;
		goto err;
	}

	if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ret = -5;
		goto err;
	}

	if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
	EVP_PKEY_free(pkey);
	EVP_PKEY_CTX_free(pkey_ctx);
	return ret;
}

int rsa_pkey_verify(ENGINE *e, const EVP_MD *md, key_serial_t keyid, const unsigned char *digest, size_t digest_len, unsigned char *signature, size_t signature_len, int pad_mode)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
	EVP_PKEY *pkey = NULL;
	char key_char[16] = {0};

	sprintf(key_char, "%ld", keyid);
	if (ENGINE_init(e)) {
		pkey = ENGINE_load_public_key(e, key_char, NULL, NULL);
		ENGINE_finish(e);
	}
	if (!pkey) {
		ERR_print_errors_fp(stderr);
		return -1;
	}

	pkey_ctx = EVP_PKEY_CTX_new(pkey, e);
	if (pkey_ctx == NULL) {
		EVP_PKEY_free(pkey);
		ERR_print_errors_fp(stderr);
		return -2;
	}

	if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, pad_mode) != 1) {
		ret = -4;
		goto err;
	}

	if (EVP_PKEY_CTX_set_signature_md(pkey_ctx, md) != 1) {
		ret = -5;
		goto err;
	}

	if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
	ERR_print_errors_fp(stderr);
	EVP_PKEY_free(pkey);
	EVP_PKEY_CTX_free(pkey_ctx);
	return ret;
}

int rsa_sign_test(ENGINE *e, key_serial_t keyid)
{
	int ret;
	const EVP_MD *md = EVP_sha256();
	unsigned char digest_msg[64];
	size_t digest_msg_len;
	unsigned char signature[600];
	size_t signature_len;
	int pad_mode = RSA_PKCS1_PSS_PADDING;

	digest_msg_len = EVP_MD_size(md);
	RAND_bytes(digest_msg, digest_msg_len);
	signature_len = sizeof(signature);

	ret = rsa_pkey_sign(e, md, keyid, digest_msg, digest_msg_len, signature, &signature_len, pad_mode);
	if (ret != 0) {
		printf("rsa sign failed\n");
		return ret;
	}

	ret = rsa_pkey_verify(e, md, keyid, digest_msg, digest_msg_len, signature, signature_len, pad_mode);
	if (ret != 0) {
		printf("rsa verify failed\n");
		return ret;
	}

	return 0;
}

ENGINE *hsm_engine;

int64_t KeyimageKeyTest()
{
	key_serial_t keyid;
	int ret;

	keyid = hb_st_get_keyid_by_usage(0x4, 0x10);
	if (keyid < 0) {
		return -1;
	}

	ret = dynamic_load_hsm_engine(&hsm_engine);
	if (ret != 1) {
		printf("load hsm engine fail\n");
		return -1;
	}

	ret = rsa_sign_test(hsm_engine, keyid);
	if (ret) {
		printf("rsa sign test failed\n");
		return -1;
	}

	dynamic_free_hsm_engine(hsm_engine);

	return 0;
}

#endif

#ifdef CONFIG_OPENSSL_VERSION_3

OSSL_LIB_CTX *g_libctx;

static int test_rsa_provider_load(OSSL_LIB_CTX *libctx, const OSSL_PARAM *params,
                    EVP_PKEY_CTX **pctx_p, EVP_PKEY **pkey_p, const char *algorithm_name)
{
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    int ret;

    pctx = EVP_PKEY_CTX_new_from_name(libctx, algorithm_name, "provider=libhsm_provider");
    if (pctx == NULL) {
		printf("%s %d\n", __func__, __LINE__);
		ret = -1;
		goto err;
    }

    ret = EVP_PKEY_keygen_init(pctx);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    ret = EVP_PKEY_CTX_set_params(pctx, params);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    ret = EVP_PKEY_generate(pctx, &pkey);
    if (ret <=0 ) {
        printf("%s %d\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

    *pctx_p = pctx;
    *pkey_p = pkey;
    ret = 1;

    return ret;
err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey) {
	    EVP_PKEY_free(pkey);
    }
    if (NULL != pctx) {
        EVP_PKEY_CTX_free(pctx);
    }

    return ret;
}

static void test_rsa_provider_free(EVP_PKEY **pkey, EVP_PKEY_CTX **pctx)
{
    if (NULL != *pkey) {
	    EVP_PKEY_free(*pkey);
        *pkey = NULL;
    }
    if (NULL != *pctx) {
        EVP_PKEY_CTX_free(*pctx);
        *pctx = NULL;
    }
}

int rsa_pkey_sign(const EVP_MD *md, key_serial_t keyid, const unsigned char *digest, size_t digest_len,
                  unsigned char *signature, size_t *signature_len, int pad_mode, const char *algorithm_name)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
    OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    int salt_len = RSA_PSS_SALTLEN_DIGEST;

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST,
                                            (void *)EVP_MD_name(md), strlen(EVP_MD_name(md)));
    params[2] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_PAD_MODE,
                                            &pad_mode);
    params[3] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_RSA_PSS_SALTLEN,
                                            &salt_len);
    ret = test_rsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	pkey_ctx = EVP_PKEY_CTX_new(pkey, NULL);
	if (pkey_ctx == NULL) {
		EVP_PKEY_free(pkey);
		return -2;
	}

	if (EVP_PKEY_sign_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_sign(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey_ctx) {
	    EVP_PKEY_CTX_free(pkey_ctx);
    }
    test_rsa_provider_free(&pkey, &pctx);

	return ret;
}

int rsa_pkey_verify(const EVP_MD *md, key_serial_t keyid, const unsigned char *digest, size_t digest_len,
                    unsigned char *signature, size_t signature_len, int pad_mode, const char *algorithm_name)
{
	int ret = 0;
	EVP_PKEY_CTX *pkey_ctx = NULL;
    OSSL_PARAM params[5] = {
        OSSL_PARAM_END, OSSL_PARAM_END
    };
    EVP_PKEY_CTX *pctx = NULL;
    EVP_PKEY 	*pkey = NULL;
    int salt_len = RSA_PSS_SALTLEN_DIGEST;

    /* 构造 OSSL_PARAM 参数数组，传递密钥 */
    params[0] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_PRIV_KEY,
                                            (void *)&keyid, sizeof(keyid));
    params[1] = OSSL_PARAM_construct_octet_string(OSSL_PKEY_PARAM_RSA_DIGEST,
                                            (void *)EVP_MD_name(md), strlen(EVP_MD_name(md)));
    params[2] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_PAD_MODE,
                                            &pad_mode);
    params[3] = OSSL_PARAM_construct_int(OSSL_PKEY_PARAM_RSA_PSS_SALTLEN,
                                            &salt_len);
    ret = test_rsa_provider_load(g_libctx, params, &pctx, &pkey, algorithm_name);
    if (ret <= 0) {
        printf("%s %d: provider load failed fail\n", __func__, __LINE__);
        ret = -1;
        goto err;
    }

	pkey_ctx = EVP_PKEY_CTX_new(pkey, NULL);
	if (pkey_ctx == NULL) {
		EVP_PKEY_free(pkey);
		return -2;
	}

	if (EVP_PKEY_verify_init(pkey_ctx) != 1) {
		ret = -3;
		goto err;
	}

	if (EVP_PKEY_verify(pkey_ctx, signature, signature_len, digest, digest_len) != 1) {
		ret = -6;
		goto err;
	}

	ret = 0;

err:
    ERR_print_errors_fp(stderr);
    if (NULL != pkey_ctx) {
	    EVP_PKEY_CTX_free(pkey_ctx);
    }
    test_rsa_provider_free(&pkey, &pctx);

	return ret;
}

int rsa_sign_test(key_serial_t keyid)
{
	int ret;
	const EVP_MD *md = EVP_sha256();
	unsigned char digest_msg[64];
	size_t digest_msg_len;
	unsigned char signature[600];
	size_t signature_len;
	int pad_mode = RSA_PKCS1_PSS_PADDING;

	digest_msg_len = EVP_MD_size(md);
	RAND_bytes(digest_msg, digest_msg_len);
	signature_len = sizeof(signature);

	ret = rsa_pkey_sign(md, keyid, digest_msg, digest_msg_len, signature, &signature_len, pad_mode, HSM_PROVIDER_RSA);
	if (ret != 0) {
		printf("rsa sign failed\n");
		return ret;
	}

	ret = rsa_pkey_verify(md, keyid, digest_msg, digest_msg_len, signature, signature_len, pad_mode, HSM_PROVIDER_RSA);
	if (ret != 0) {
		printf("rsa verify failed\n");
		return ret;
	}

	return 0;
}

int64_t KeyimageKeyTest()
{
	key_serial_t keyid;

	keyid = hb_st_get_keyid_by_usage(0x4, 0x10);
	if (keyid < 0) {
		return -1;
	}

	if (rsa_sign_test(keyid) != 0) {
		return -1;
	}

	return 0;
}

#endif

struct testList list[] = {
	{InitDinitTest, (char *)"InitDinitTest"},
	{StoreReadImportInvalidateDeleteTest, (char *)"StoreReadImportInvalidateDeleteTest"},
	{DirectImportTest, (char *)"DirectImportTest"},
	{shortKeySignImportTest, (char *)"shortKeySignImportTest"},
	{GenkeyReadExportImportTest, (char *)"GenkeyReadExportImportTest"},
#ifndef  CONFIG_HB_SM9_NOT_SUPPORT
	{GenkeySM9TMPTest, (char *)"GenkeySM9TMPTest"},
#endif /*  CONFIG_HB_SM9_NOT_SUPPORT */
	{DscriptionImportSearchTest, (char *)"DscriptionImportSearchTest"},
	{DscriptionDirectImportTest, (char *)"DscriptionDirectImportTest"},
	{InitControlTest, (char *)"InitControlTest"},
	{KekImportTest, (char *)"KekImportTest"},
	{UpdateTest, (char *)"UpdateTest"},
	{ShowKeyTest, (char *)"ShowKeyTest"},
	{fileStoreLoadinRPMBTest, (char *)"fileStoreLoadinRPMBTest"},
	{fileStoreLoadinREETest, (char *)"fileStoreLoadinREETest"},
	{GenkeyExportStoreImportToOpteeTest, (char *)"GenkeyExportStoreImportToOpteeTest"},
	{KeyimageKeyTest, (char *)"KeyimageKeyTest"},
	{NULL, NULL}
};

int main(int argc, char *argv[])
{
	int i = 0;
	int64_t ret;
	int retVal = 0;
	for (; list[i].test != NULL; ++i) {
		ret = list[i].test();
		if (ret == 0) {
			printf("-----Pass %d %s\n\r", i, list[i].test_name);
		} else {
			printf("-----Fail %d %s %lx\n\r", i, list[i].test_name, ret);
			retVal = 1;
		}
	}
	return retVal;
}
