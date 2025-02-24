#include "gtest/gtest.h"
#include "hb_st_key_manager.h"
#include "hb_key_manager.h"

#include <openssl/evp.h>
#include <openssl/engine.h>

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
	HB_ST_SM9_DSA_TEST,
	HB_ST_SM9_KEP_TEST,
	HB_ST_SM9_PKE_TEST,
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
	HB_ST_SM9_DSAPUB_TEST,
	HB_ST_SM9_KEPPUB_TEST,
	HB_ST_SM9_PKEPUB_TEST,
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
{128, TEE_TYPE_AES, "new 128 keytype=0xA0000010", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128kek", "", "", "/storage/secure/aes128new", "/storage/secure/aes128", "/storage/secure/aes128kek"},
{192, TEE_TYPE_AES, "new 192 keytype=0xA0000010", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192kek", "", "", "/storage/secure/aes192new", "/storage/secure/aes192", "/storage/secure/aes192kek"},
{256, TEE_TYPE_AES, "new 256 keytype=0xA0000010", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256kek", "", "", "/storage/secure/aes256new", "/storage/secure/aes256", "/storage/secure/aes256kek"},
{128, TEE_TYPE_CMAC_AES, "new 128 keytype=0xA0000010", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128kek", "", "", "/storage/secure/aes128new", "/storage/secure/aes128", "/storage/secure/aes128kek"},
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
// {1024, TEE_TYPE_RSA_KEYPAIR, "new 1024 keytype=0xA1000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024kek", "", "", "/storage/secure/rsa1024new", "/storage/secure/rsa1024", "/storage/secure/rsa1024kek"},
{2048, TEE_TYPE_RSA_KEYPAIR, "new 2048 keytype=0xA1000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048kek", "", "", "/storage/secure/rsa2048new", "/storage/secure/rsa2048", "/storage/secure/rsa2048kek"},
{4096, TEE_TYPE_RSA_KEYPAIR, "new 4096 keytype=0xA1000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096kek", "", "", "/storage/secure/rsa4096new", "/storage/secure/rsa4096", "/storage/secure/rsa4096kek"},
{256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256kek", "", "", "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256", "/storage/secure/ecdsa256kek"},
{256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519kek", "", "", "/storage/secure/ed25519new", "/storage/secure/ed25519", "/storage/secure/ed25519kek"},
{256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519kek", "", "", "/storage/secure/x25519new", "/storage/secure/x25519", "/storage/secure/x25519kek"},
{256, TEE_TYPE_SM2_DSA_KEYPAIR, "new 256 keytype=0xA1000045", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_KEP_KEYPAIR, "new 256 keytype=0xA1000046", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_PKE_KEYPAIR, "new 256 keytype=0xA1000047", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_DSA_KEYPAIR, "new 256 keytype=0xA100004a", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_KEP_KEYPAIR, "new 256 keytype=0xA100004b", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_PKE_KEYPAIR, "new 256 keytype=0xA100004c", "", "", "", "", "", "", ""},
//TODO: TEE_TYPE_SM9_TEM_KEP_KEYPAIR
{456 , TEE_TYPE_ED448_KEYPAIR, "new 456 keytype=0xA1000048", "", "", "", "", "", "", ""},
{456, TEE_TYPE_X448_KEYPAIR, "new 456 keytype=0xA1000049", "", "", "", "", "", "", ""},
{128, TEE_TYPE_AES, "new 128 keytype=0xA0000010", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128keksign", "/storage/secure/aes128new", "/storage/secure/aes128sign", "/storage/secure/aes128keksign"},
{192, TEE_TYPE_AES, "new 192 keytype=0xA0000010", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192keksign", "/storage/secure/aes192new", "/storage/secure/aes192sign", "/storage/secure/aes192keksign"},
{256, TEE_TYPE_AES, "new 256 keytype=0xA0000010", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256keksign", "/storage/secure/aes256new", "/storage/secure/aes256sign", "/storage/secure/aes256keksign"},
// {1024, TEE_TYPE_RSA_KEYPAIR, "new 1024 keytype=0xA1000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024keksign", "/storage/secure/rsa1024new", "/storage/secure/rsa1024sign", "/storage/secure/rsa1024keksign"},
{2048, TEE_TYPE_RSA_KEYPAIR, "new 2048 keytype=0xA1000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048keksign", "/storage/secure/rsa2048new", "/storage/secure/rsa2048sign", "/storage/secure/rsa2048keksign"},
{4096, TEE_TYPE_RSA_KEYPAIR, "new 4096 keytype=0xA1000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096keksign", "/storage/secure/rsa4096new", "/storage/secure/rsa4096sign", "/storage/secure/rsa4096keksign"},
{256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256keksign", "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256sign", "/storage/secure/ecdsa256keksign"},
{256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519keksign", "/storage/secure/ed25519new", "/storage/secure/ed25519sign", "/storage/secure/ed25519keksign"},
{256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519kek", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519sign", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519keksign", "/storage/secure/x25519new", "/storage/secure/x25519sign", "/storage/secure/x25519keksign"},
/* 公钥 */
// {1024, TEE_TYPE_RSA_PUBLIC_KEY, "new 1024 keytype=0xA0000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024pub", "", "", "", "", "", ""},
{2048, TEE_TYPE_RSA_PUBLIC_KEY, "new 2048 keytype=0xA0000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048pub", "", "", "", "", "", ""},
{4096, TEE_TYPE_RSA_PUBLIC_KEY, "new 4096 keytype=0xA0000030", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096pub", "", "", "", "", "", ""},
{256, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 256 keytype=0xA0000041", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256pub", "", "", "", "", "", ""},
{256, TEE_TYPE_ED25519_PUBLIC_KEY, "new 256 keytype=0xA0000043", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519pub", "", "", "", "", "", ""},
{256, TEE_TYPE_X25519_PUBLIC_KEY, "new 256 keytype=0xA0000044", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519pub", "", "", "", "", "", ""},
{384, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 384 keytype=0xA0000041", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa384_pub.pem", "", "", "", "", "", ""},
{521, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 521 keytype=0xA0000041", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa521_pub.pem", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_DSA_PUBLIC_KEY, "new 256 keytype=0xA0000045", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2_public_key.pem", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_KEP_PUBLIC_KEY, "new 256 keytype=0xA0000046", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM2_PKE_PUBLIC_KEY, "new 256 keytype=0xA0000047", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_DSA_PUBLIC_KEY, "new 256 keytype=0xA000004a", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_KEP_PUBLIC_KEY, "new 256 keytype=0xA000004b", "", "", "", "", "", "", ""},
{256, TEE_TYPE_SM9_PKE_PUBLIC_KEY, "new 256 keytype=0xA000004c", "", "", "", "", "", "", ""},
//TODO: TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY
{456, TEE_TYPE_ED448_PUBLIC_KEY, "new 456 keytype=0xA0000048", "", "", "", "", "", "", ""},
{456, TEE_TYPE_X448_PUBLIC_KEY, "new 456 keytype=0xA0000049", "", "", "", "", "", "", ""},
};
/* 特殊导出验证文件 */
typedef struct {
	char aesraw[128];	/* 客户原生key+cloud加密，填写路径 */
	char aeskek[128];	/* 客户kek加密+cloud加密，填写命令 */
}hb_st_key_clouden_test;

hb_st_key_clouden_test aes_clouden_map[] = {
{"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128cloud", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128kekcloud"},
{"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192cloud", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192kekcloud"},
{"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256cloud", "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256kekcloud"}
};


static size_t read_file_data(const char *filepath, char *buffer, size_t buflen)
{
	FILE *fp = NULL;
	size_t ret;

	fp = fopen(filepath, "r");
	EXPECT_GT((int64_t)fp, 0);
	if (fp == NULL) {
		printf("Unknow filepath %s\n", filepath);
		return 0;
	}
	ret = fread(buffer, 1, buflen, fp);
	fclose(fp);
	return ret;
}
/*================================================================
特殊密钥的相关操作

测试方法：1. （存储，读取，emmc导入），直接导入，导出，注销
		输入：
		serivcepubsig文件: service_pubkey_pub.pem service_pubkey_pub_sig
		encryptedaeskek文件: custom_kek_cipher custom_kek_sig

其他操作会依赖该公钥、kek导入，需优先执行
 ================================================================*/

TEST(SecureStorageApi, InitDinitTest)	//3889,3890
{
	int64_t ret;
	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, StoreReadImportInvalidateDeleteTest)	//3862,3863,3845,3864,3861
{
	int64_t ret;
	printf("init\n");
	ret = hb_st_key_init(NULL, NULL);
	printf("inited\n");
	EXPECT_EQ(0, ret);

	int64_t key_ser;

	char *ser_pubkey_pub_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 4096);
	EXPECT_GT(serpublen, 0u);
	if (serpublen == 0) {
		return;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 4096);
	EXPECT_GT(serpubsiglen, 0u);
	if (serpubsiglen == 0) {
		return;
	}

	hb_key_meta_data *key_meta_data;
	int keydata_len = serpublen;
	int dig_len = serpubsiglen;

	printf("data size %ld %ld\n", serpublen, serpubsiglen);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	EXPECT_NE((int64_t)key_meta_data, NULL);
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

	printf("---------------------------enter store\n");
	/* 存储 hb_st_key_store*/
	ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
	EXPECT_EQ(ret, HBST_OK);

	/* 读取HEAD hb_st_key_info_read*/
	hb_key_meta_data meta_data = {0};
	printf("---------------------------enter read\n");
	ret = hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data);
	EXPECT_EQ(ret, HBST_OK);
	EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);

	printf("--------------------------enter import\n");
	key_ser = hb_st_key_import("/storage/secure/servicepubsig", NULL);
	EXPECT_GE(key_ser, 0);

	printf("----------------------------enter invalidate\n");
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_delete("/storage/secure/servicepubsig", &meta_data);
	EXPECT_EQ(ret, HBST_OK);

	free(key_meta_data);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, DirectImportTest)	//3844
{
	int64_t ret;
	int64_t key_ser;

	char *ser_pubkey_pub_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpublen == 0) {
		return;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpubsiglen == 0) {
		return;
	}

	hb_key_meta_data *key_meta_data;
	int keydata_len = serpublen;
	int dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	EXPECT_NE((int64_t)key_meta_data, NULL);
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
	EXPECT_GE(key_ser, 0);
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, shortKeySignImportTest)	//3844
{
	int64_t ret;
	int64_t key_ser, key_ser2;

	char *ser_pubkey_pub_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpublen == 0) {
		return;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpubsiglen == 0) {
		return;
	}

	hb_key_meta_data *key_meta_data;
	int keydata_len = serpublen;
	int dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	EXPECT_NE((int64_t)key_meta_data, NULL);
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
	EXPECT_GE(key_ser, 0);
	free(key_meta_data);

	ser_pubkey_pub_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/custom_kek_cipher";
	ser_pubkey_pubsig_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/custom_kek_sig";

	memset(ser_pubkey_pub_data, 0, 2048);
	memset(ser_pubkey_pub_sig, 0, 2048);

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpublen == 0) {
		return;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpubsiglen == 0) {
		return;
	}

	keydata_len = serpublen;
	dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	EXPECT_NE((int64_t)key_meta_data, NULL);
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
	EXPECT_GE(key_ser, 0);

	ret = hb_st_key_invalidate(key_ser2);
	EXPECT_EQ(ret, HBST_OK);
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

int64_t GenkeyTest(hb_st_key_type_test key_type_test)
{
	int64_t key_ser;
	long ret;
	char des[HB_MAX_PATH_LEN];
	char *pload = key_info_map[key_type_test].newkey;
	int pload_len = strlen(pload);
	/* 生成密钥 */
	hb_st_get_rand(des,sizeof(des));
	key_ser = hb_st_key_add("secure-key", des, pload, pload_len, -4);
	EXPECT_GE(key_ser, 0);

	/* 注销密钥 */
	ret = hb_st_key_invalidate(key_ser);
	if (ret < 0) {
		return ret;
	}
	return 0;
}

TEST(SecureStorageApi, GenkeyTest)	//3848,3849,3851,3853,3855,3850,3852,3854,3856,3859,3858
{
	int64_t ret;
	int i;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	for (i = HB_ST_AES128_TEST; i <= HB_ST_X25519_SIGN_TEST; i++) {
		GenkeyTest((hb_st_key_type_test)i);
	}

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

int64_t GenkeyExportTest(hb_st_key_type_test key_type_test)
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
	EXPECT_GE(key_ser, 0);

	/* 导出密钥 */
	ret = hb_st_skey_read(key_ser, read_buf, buflen);
	EXPECT_GE(ret, 0);
	EXPECT_LE(ret, (long)buflen);
	buflen = ret;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + buflen);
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
	EXPECT_GE(key_ser2, 0);

	free(key_meta_data);

	if (key_type_test <= HB_ST_GENERIC_SECRET_TEST) {
		buflen = PAY_LOAD;
		ret = hb_st_key_spec_read(key_ser, read_buf, buflen, 0);
		EXPECT_GE(ret, 0);
		EXPECT_LE(ret, (long)buflen);
	}

	if (key_type_test >= HB_ST_RSA2048_TEST) {
		buflen = PAY_LOAD;
		ret = hb_st_pubkey_read(key_ser, read_buf, buflen);
		buflen = ret;

		key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + buflen);
		memset(key_meta_data, 0, sizeof(hb_key_meta_data) + buflen);

		key_meta_data->version 	= 0xbadbeef;
		key_meta_data->key_src 	= 0;
		key_meta_data->export_type = 0;
		key_meta_data->key_st_type = 0b0;
		key_meta_data->key_type	= key_info_map[key_type_test].keytype & 0xfeffffff;
		key_meta_data->keysize 	= key_info_map[key_type_test].keysize;
		key_meta_data->keydata_len = buflen;
		memcpy(key_meta_data->payload, read_buf, buflen);

		printf("---------pub keytype %x\n", key_meta_data->key_type);

		key_ser3 = hb_st_key_import(NULL, key_meta_data);
		EXPECT_GE(key_ser3, 0);
		ret = hb_st_key_invalidate(key_ser3);
		free(key_meta_data);
	}

	printf("---------key_type_test %d\n", key_type_test);
	printf("---------rawkey %s\n", key_info_map[key_type_test].rawkey);
	printf("---------keytype %x\n", key_info_map[key_type_test].keytype);

	/* 注销密钥 */
	ret = hb_st_key_invalidate(key_ser2);
	ret = hb_st_key_invalidate(key_ser);
	if (ret < 0) {
		return ret;
	}

	return 0;
}

TEST(SecureStorageApi, GenkeyReadTest)	//3848,3849,3851,3853,3855,3850,3852,3854,3856,3859,3858
{
	int64_t ret;
	int i;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	for (i = HB_ST_AES128_TEST; i <= HB_ST_X448_TEST; i++) {
		GenkeyExportTest((hb_st_key_type_test)i);
	}

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, GenkeySM9TMPTest)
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
	EXPECT_GE(masterkey_id, 0);
	snprintf(pload, 100, "%s%s0x%lx%s0x%lx%s0x%x", "new 256 keytype=0xA100004d",
    		" masterkeyid=", masterkey_id, " idaddr=", (int64_t)&id[0], " idsize=", (uint32_t)id_len);
	pload_len = strlen(pload);

	key_ser = hb_st_key_add("secure-key", des, pload, pload_len, -4);
	EXPECT_GE(key_ser, 0);

	/* 注销密钥 */
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_GE(ret, 0);
	ret = hb_st_key_invalidate(masterkey_id);
	EXPECT_GE(ret, 0);
}

void ImportPubkeyExportTest(hb_st_key_type_test key_type_test)
{
	int64_t ret;
	int64_t key_ser;
	hb_key_meta_data *key_meta_data;
	long use_sign = 0;
	char custom_cipher_data[4096] = {0};
	char custom_sig_data[4096] = {0};

	size_t keylen = 0;
	size_t siglen = 0;

	if(strlen(key_info_map[key_type_test].rawsig) == 0)
		use_sign = 0;
	else
		use_sign = 1;

	keylen = read_file_data(key_info_map[key_type_test].rawkey, custom_cipher_data, 4096);
	EXPECT_GT(keylen, 0u);
	if (keylen == 0) {
		return;
	}
	if(use_sign == 1) {
		siglen = read_file_data(key_info_map[key_type_test].rawsig, custom_sig_data, 4096);
		EXPECT_GT(siglen, 0u);
		if (siglen == 0) {
			return;
		}
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylen + siglen);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + siglen);

	key_meta_data->version 	= 0xbadbeef;
	key_meta_data->key_src 	= 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b0;/*明文*/
	key_meta_data->key_type	= key_info_map[key_type_test].keytype;
	key_meta_data->keysize 	= key_info_map[key_type_test].keysize;
	key_meta_data->keydata_len = keylen;
	memcpy(key_meta_data->payload, custom_cipher_data, keylen);
	if(use_sign == 1) { 
		key_meta_data->digest_len	= siglen;
		memcpy(key_meta_data->payload + keylen, custom_sig_data, siglen);
	}

	printf("key_type_test=%d\n", key_type_test);
	key_ser = hb_st_key_import(NULL, key_meta_data);
	EXPECT_GE(key_ser, 0);
	free(key_meta_data);

	char * buffer = NULL;
	size_t buflen = 4096;

	buffer = (char *)malloc(buflen);
	EXPECT_NE((int64_t)buffer, NULL);
	ret = hb_st_pubkey_read(key_ser, buffer, buflen);
	// printf("buffer:%s\n", buffer);
	EXPECT_GE(ret, 0);
	free(buffer);

	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);
}

TEST(SecureStorageApi, ImportPubkeyReadTest)	//3857
{
	int64_t ret;
	int i;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	for (i = HB_ST_RSA2048PUB_TEST; i <= HB_ST_ECC521PUB_TEST; i++) {
		ImportPubkeyExportTest((hb_st_key_type_test)i);
	}

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, DscriptionImportSearchTest)	//3847,3860
{
	int64_t ret;
	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	int32_t key_ser;
	int32_t key_ser2;

	char *ser_pubkey_pub_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpublen == 0) {
		return;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	EXPECT_GT(serpubsiglen, 0u);
	if (serpubsiglen == 0) {
		return;
	}

	hb_key_meta_data *key_meta_data;
	int keydata_len = serpublen;
	int dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	EXPECT_NE((int64_t)key_meta_data, NULL);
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
	EXPECT_EQ(ret, HBST_OK);

	/* 读取HEAD hb_st_key_info_read*/
	hb_key_meta_data meta_data = {0};
	ret = hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data);
	EXPECT_EQ(ret, HBST_OK);
	EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);
	free(key_meta_data);

	key_ser = hb_st_keydesc_import("/storage/secure/servicepubsig", NULL, "TestKey");
	printf("key_ser %d\n", key_ser);
	EXPECT_GE(key_ser, 0);
	key_ser2 = hb_st_key_search(-4, "secure-key", "TestKey", 0);
	EXPECT_EQ(key_ser2, key_ser);
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_delete("/storage/secure/servicepubsig", &meta_data);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, DscriptionDirectImportTest)	//3846
{
	int64_t key_ser;
	hb_key_meta_data *key_meta_data;
	char custom_cipher_data[4096] = {0};
	int64_t ret;

	size_t keylen = 0;
	size_t siglen = 0;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	keylen = read_file_data(key_info_map[HB_ST_RAS4096_TEST].rawkey, custom_cipher_data, 4096);
	EXPECT_GT(keylen, 0u);
	if (keylen == 0) {
		return;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylen + siglen);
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
	EXPECT_GE(key_ser, 0);
	free(key_meta_data);

	char * buffer = NULL;
	size_t buflen = 4096;

	buffer = (char *)malloc(buflen);
	EXPECT_NE(buffer, (void *)NULL);
	ret = hb_st_pubkey_read(key_ser, buffer, buflen);
	EXPECT_GT(ret, (int64_t)0);
	free(buffer);

	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, DirectImportHmacKeyTest)	//3846
{
	int64_t key_ser;
	hb_key_meta_data *key_meta_data;
	int64_t ret;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + 10);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + 10);

	key_meta_data->version 	= 0xbadbeef;
	key_meta_data->key_src 	= 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b0;/*明文*/
	key_meta_data->key_type	= TEE_TYPE_HMAC_SHA256;
	key_meta_data->keysize 	= 80;
	key_meta_data->keydata_len = 10;
	memcpy(key_meta_data->payload, "1234567890", key_meta_data->keydata_len);

	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "HmacKey");
	EXPECT_GE(key_ser, 0);
	free(key_meta_data);

	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, InitControl)	//3865
{
	int64_t ret;
	ret = hb_st_key_init("SecStorMain", "SecStorBackup");
	EXPECT_EQ(0, ret);
	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, store)
{
	int64_t ret;
	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	char *ser_pubkey_pub_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
	char *ser_pubkey_pubsig_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};

	size_t serpublen;
	size_t serpubsiglen;

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpublen == 0) {
		return;
	}
	serpubsiglen = read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
	EXPECT_GT(serpubsiglen, 0u);
	if (serpubsiglen == 0) {
		return;
	}

	hb_key_meta_data *key_meta_data;
	int keydata_len = serpublen;
	int dig_len = serpubsiglen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len + dig_len);
	EXPECT_NE((int64_t)key_meta_data, NULL);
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
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, readinfo)
{
	int64_t ret;
	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	/* 读取HEAD hb_st_key_info_read*/
	hb_key_meta_data meta_data = {0};
	ret = hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data);
	EXPECT_EQ(ret, HBST_OK);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, KekImportTest)	//3844
{
	int64_t ret;
	int64_t key_ser;
	int64_t key_ser2;

	char *rsa_pri_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048";

	char rsa_prikey_data[4096] = {0};

	size_t serprikeylen;

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	printf("before read\n");

	serprikeylen = read_file_data(rsa_pri_path, rsa_prikey_data, 4096);
	EXPECT_GT(serprikeylen, 0u);
	if (serprikeylen == 0) {
		return;
	}

	printf("%s %d\n", __func__, __LINE__);

	hb_key_meta_data *key_meta_data;
	int keydata_len = serprikeylen;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keydata_len);
	EXPECT_NE((int64_t)key_meta_data, NULL);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len);

	printf("%s %d\n", __func__, __LINE__);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00000;
	key_meta_data->key_type    = TEE_TYPE_RSA_KEYPAIR;
	key_meta_data->keysize	   = 2048;
	key_meta_data->keydata_len = keydata_len;
	key_meta_data->digest_len  = 0;
	memcpy(key_meta_data->payload, rsa_prikey_data, keydata_len);

	printf("%s %d\n", __func__, __LINE__);

	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "base_2048_key");
	EXPECT_GE(key_ser, 0);

	printf("%s %d\n", __func__, __LINE__);

	char rsa_prikey_enc_data[4096] = {0};
	size_t enc_data_len;

	printf("%s %d\n", __func__, __LINE__);

	enc_data_len = hb_st_skey_read(key_ser, rsa_prikey_enc_data, 4096);

	free(key_meta_data);
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + enc_data_len);
	ASSERT_NE((int64_t)key_meta_data, NULL);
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

	printf("---------------------start import kek encry\n");
	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "soc_enc_2048");
	EXPECT_GE(key_ser, 0);
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);
	free(key_meta_data);

	serprikeylen = read_file_data("/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/custom_kek_cipher", rsa_prikey_data, 4096);
	if (serprikeylen == 0) {
		return;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + serprikeylen);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serprikeylen);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_st_type = 0b00010;
	key_meta_data->keysize	   = 256;
	key_meta_data->keydata_len = serprikeylen;
	key_meta_data->key_type    = TEE_TYPE_AES;
	memcpy(key_meta_data->payload, rsa_prikey_data, serprikeylen);

	printf("----------------start import user key\n");
	key_ser2 = hb_st_keydesc_import(NULL, key_meta_data, "aes_key");
	EXPECT_GE(key_ser2, 0);

	free(key_meta_data);

	serprikeylen = read_file_data("/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048kek", rsa_prikey_data, 4096);
	if (serprikeylen == 0) {
		return;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + serprikeylen);
	ASSERT_NE((int64_t)key_meta_data, NULL);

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

	printf("----------------start import user enc\n");
	key_ser = hb_st_keydesc_import(NULL, key_meta_data, "user_enc_2048");
	EXPECT_GE(key_ser, 0);
	ret = hb_st_key_invalidate(key_ser);
	EXPECT_EQ(ret, HBST_OK);
	ret = hb_st_key_invalidate(key_ser2);
	EXPECT_EQ(ret, HBST_OK);

	free(key_meta_data);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

char bin2hex(unsigned char i) {
	if (i < 10)
		return '0' + i;
	else
		return 'a' + i - 10;
}

TEST(SecureStorageApi, UpdateTest)
{
	int64_t ret;
	int64_t key_ser1, key_ser2;
	uint8_t read_buf[4096], read_buf2[4096];
	size_t buflen = 4096, buflen2 = 4096;
	char *pload = key_info_map[HB_ST_RAS4096_TEST].newkey;
	int pload_len = strlen(pload);
	char update_pload[8192] = "";

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);

	/* 生成密钥 */
	key_ser1 = hb_st_key_add("secure-key", "Update_test_first_key", pload, pload_len, -4);
	EXPECT_GE(key_ser1, 0);

	/* 导出密钥 */
	ret = hb_st_skey_read(key_ser1, (char *)read_buf, buflen);
	EXPECT_GE(ret, 0);
	EXPECT_LE(ret, (int64_t)buflen);
	buflen = ret;

	key_ser2 = hb_st_key_add("secure-key", "Update_test_second_key", pload, pload_len, -4);
	EXPECT_GE(key_ser2, 0);

	memcpy(update_pload, "update ", strlen("update "));
	for (size_t i = 0; i < buflen; ++i) {
		*(update_pload + strlen("update ") + 2 * i) = bin2hex(read_buf[i] / 16);
		*(update_pload + strlen("update ") + 2 * i + 1) = bin2hex(read_buf[i] % 16);
	}
	printf("%s\n", update_pload);
	printf("update_pload len %ld\n", strlen(update_pload));
	sleep(1);
	ret = hb_st_key_update(key_ser2, update_pload, strlen(update_pload));
	EXPECT_EQ(ret, 0);

	ret = hb_st_skey_read(key_ser2, (char *)read_buf2, buflen2);
	EXPECT_GE(ret, 0);
	EXPECT_LE(ret, (int64_t)buflen);
	buflen2 = ret;

	ret = memcmp(read_buf, read_buf2, buflen);
	EXPECT_EQ(ret, 0);

	/* 注销密钥 */
	ret = hb_st_key_invalidate(key_ser1);
	if (ret < 0) {
		return;
	}

	ret = hb_st_key_invalidate(key_ser2);
	if (ret < 0) {
		return;
	}

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
}

TEST(SecureStorageApi, ShowKeyTest)
{
	struct hobot_km_base_info key_list[100];
	uint32_t key_list_size = sizeof(key_list);
	uint32_t max_index;
	int64_t ret;


	printf("key_list_size %d\n", key_list_size);

	ret = hb_st_key_show(key_list, &key_list_size);
	if (ret != 0) {
		printf("key_list_size %d\n", key_list_size);
	}
	ASSERT_EQ(ret, 0);
	max_index = key_list_size / sizeof(struct hobot_km_base_info);

	for (uint32_t i = 0; i < max_index; ++i) {
		printf("key_id %ld\n", key_list[i].key_id);
		printf("desc_str %s\n", key_list[i].desc_str);
		printf("key_size %d\n", key_list[i].key_size);
		printf("key_type %x\n", key_list[i].key_type);
		printf("curve_type %x\n", key_list[i].curve_type);
		printf("---------------------\n");
	}
}

TEST(SecureStorageApi, fileStoreLoadinRPMB)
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
	EXPECT_GE(key_ser, 0);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	key_meta_data->keydata_len = sizeof(encryptedkey);
	key_meta_data->keyid = key_ser;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 1;
	memcpy(key_meta_data->payload, encryptedkey, sizeof(encryptedkey));

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_file_store("/storage/secure/test", key_meta_data, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_file_load("/storage/secure/test", key_meta_data, &decrypt_data);
	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_st_data_delete("/storage/secure/test", NULL));
	ret = memcmp(((hb_key_meta_data *)decrypt_data)->payload, encryptedkey, sizeof(encryptedkey));
	EXPECT_EQ(0, hb_st_key_invalidate(key_ser));
	free(key_meta_data);
	free(decrypt_data);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);

}

TEST(SecureStorageApi, fileStoreLoadinRPMBFailTest)
{
	int64_t ret;
	hb_key_meta_data *key_meta_data;
	uint8_t *decrypt_data = NULL;
	char *pload = key_info_map[HB_ST_AES128_TEST].newkey;
	int pload_len = strlen(pload);
	int64_t key_ser, key_ser2;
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
	EXPECT_GE(key_ser, 0);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	key_meta_data->keydata_len = sizeof(encryptedkey);
	key_meta_data->keyid = key_ser;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 1;
	memcpy(key_meta_data->payload, encryptedkey, sizeof(encryptedkey));

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_file_store("/storage/secure/test", key_meta_data, NULL);
	EXPECT_EQ(0, ret);

	key_ser2 = hb_st_key_add("secure-key", "encrypt-key2", pload, pload_len, -4);
	EXPECT_GE(key_ser, 0);
	key_meta_data->keyid = key_ser2;
	ret = hb_st_file_load("/storage/secure/test", key_meta_data, &decrypt_data);
	if (decrypt_data != NULL) {
		free(decrypt_data);
		decrypt_data = NULL;
	}
	EXPECT_EQ(0, hb_st_key_invalidate(key_ser2));

	key_meta_data->keyid = key_ser;

	for (int i = 0; i < 9; ++i) {
		key_meta_data->cipher = i;
		ret = hb_st_file_load("/storage/secure/test", key_meta_data, &decrypt_data);
		if (decrypt_data != NULL) {
			free(decrypt_data);
			decrypt_data = NULL;
		}
	}
	EXPECT_EQ(0, hb_st_data_delete("/storage/secure/test", NULL));
	EXPECT_EQ(0, hb_st_key_invalidate(key_ser));
	free(key_meta_data);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);

}

TEST(SecureStorageApi, fileStoreLoadinREE)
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
	EXPECT_GE(key_ser, 0);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	key_meta_data->keydata_len = sizeof(encryptedkey);
	key_meta_data->keyid = key_ser;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 1;
	key_meta_data->store_mode = 1;
	memcpy(key_meta_data->payload, encryptedkey, sizeof(encryptedkey));

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_file_store("/storage/secure/test", key_meta_data, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_file_load("/storage/secure/test", key_meta_data, &decrypt_data);
	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_st_data_delete("/storage/secure/test", key_meta_data));
	ret = memcmp(((hb_key_meta_data *)decrypt_data)->payload, encryptedkey, sizeof(encryptedkey));
	EXPECT_EQ(0, hb_st_key_invalidate(key_ser));
	free(key_meta_data);
	free(decrypt_data);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);

}

TEST(SecureStorageApi, fileStoreLoadinRPMBDelete)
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
	EXPECT_GE(key_ser, 0);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + sizeof(encryptedkey));
	key_meta_data->keydata_len = sizeof(encryptedkey);
	key_meta_data->keyid = key_ser;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 1;
	memcpy(key_meta_data->payload, encryptedkey, sizeof(encryptedkey));

	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_file_store("/storage/secure/test", key_meta_data, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
	ret = hb_st_key_init("/storage/secure", NULL);
	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_st_data_delete("/storage/secure/test", NULL));
	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);
	ret = hb_st_key_init(NULL, NULL);
	EXPECT_EQ(0, ret);
	ret = hb_st_file_load("/storage/secure/test", key_meta_data, &decrypt_data);
	EXPECT_EQ(HBST_LOAD_ERR_BADFILE, ret);
	EXPECT_EQ(0, hb_st_key_invalidate(key_ser));
	free(key_meta_data);

	ret = hb_st_key_deinit();
	EXPECT_EQ(0, ret);

}
