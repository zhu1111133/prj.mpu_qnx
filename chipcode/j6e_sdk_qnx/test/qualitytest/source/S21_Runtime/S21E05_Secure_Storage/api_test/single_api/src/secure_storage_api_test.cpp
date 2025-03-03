/*
 * Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
 *  \file   crypto_keymaster_api_gtest_j5.c
 *  \brief  test crypto keymaster api
 *  \author shengnan.jiang
 *  \date   2020.11.26
 */
#include <errno.h>
// #include <gmock/gmock.h>
#include <gtest/gtest.h>
// #include <libkcapi/kcapi.h>
#include <pthread.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>
#include <iostream>
extern "C" {
#include "hb_st_key_manager.h"
#include "hexdump.h"
}

#define PAY_LOAD 4096
#define KEY_DESC "add_key_RSA1024"
#define LONG_DESC "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"\
                "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"\
                "0123456789abcdef0123456789abcdef"

#define FILE_NAME_89 "/storage/secure/0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef012345678"
#define FILE_NAME_90 "/storage/secure/0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789"

#define HB_KM_OK 0
#define HB_KM_FAIL -1
#define KEY_SPEC_USER_KEYRING -4
#define HB_LOOP_NUM 70
#define HB_MAX_RSA_KEY_NUM 5

typedef enum {
  HB_ST_AES128_TEST = 0,
  HB_ST_AES192_TEST,
  HB_ST_AES256_TEST,
  HB_ST_RSA1024_TEST,
  HB_ST_RSA2048_TEST,
  HB_ST_RAS4096_TEST,
  HB_ST_ECC192_TEST,
  HB_ST_ECC256_TEST,
  HB_ST_ECC521_TEST,
  HB_ST_ED25519_TEST,
  HB_ST_X25519_TEST,
  HB_ST_AES128_SIGN_TEST,
  HB_ST_AES192_SIGN_TEST,
  HB_ST_AES256_SIGN_TEST,
  HB_ST_RSA1024_SIGN_TEST,
  HB_ST_RSA2048_SIGN_TEST,
  HB_ST_RAS4096_SIGN_TEST,
  HB_ST_ECC192_SIGN_TEST,
  HB_ST_ECC256_SIGN_TEST,
  HB_ST_ECC521_SIGN_TEST,
  HB_ST_ED25519_SIGN_TEST,
  HB_ST_X25519_SIGN_TEST,
  HB_ST_RSA1024PUB_TEST,
  HB_ST_RSA2048PUB_TEST,
  HB_ST_RAS4096PUB_TEST,
  HB_ST_ECC256PUB_TEST,
  HB_ST_ED25519PUB_TEST,
  HB_ST_X25519PUB_TEST,
} hb_st_key_type_test;

typedef struct {
  unsigned int keysize;
  unsigned int keytype;
  char newkey[128]; /* 设备生成key，填写命令 */
  char rawkey[128]; /* 客户原生key，填写路径 */
  char kekkey[128]; /* 客户加密key，填写路径 */
  char rawsig[128]; /* 客户raw签名，填写路径 */
  char keksig[128]; /* 客户kek签名，填写路径 */
  char nkpath[64]; /* 存储路径 */
  char rkpath[64]; /* 存储路径 */
  char kkpath[64]; /* 存储路径 */
} hb_st_key_info_test;

hb_st_key_info_test key_info_map[] = {
    /* 对称密钥和私钥 */
    {128, TEE_TYPE_AES, "new 128 keytype=0xA0000010",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128kek", "", "",
     "/storage/secure/aes128new", "/storage/secure/aes128",
     "/storage/secure/aes128kek"},
    {192, TEE_TYPE_AES, "new 192 keytype=0xA0000010",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192kek", "", "",
     "/storage/secure/aes192new", "/storage/secure/aes192",
     "/storage/secure/aes192kek"},
    {256, TEE_TYPE_AES, "new 256 keytype=0xA0000010",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256kek", "", "",
     "/storage/secure/aes256new", "/storage/secure/aes256",
     "/storage/secure/aes256kek"},
    {1024, TEE_TYPE_RSA_KEYPAIR, "new 1024 keytype=0xA1000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024kek", "", "",
     "/storage/secure/rsa1024new", "/storage/secure/rsa1024",
     "/storage/secure/rsa1024kek"},
    {2048, TEE_TYPE_RSA_KEYPAIR, "new 2048 keytype=0xA1000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048kek", "", "",
     "/storage/secure/rsa2048new", "/storage/secure/rsa2048",
     "/storage/secure/rsa2048kek"},
    {4096, TEE_TYPE_RSA_KEYPAIR, "new 4096 keytype=0xA1000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096kek", "", "",
     "/storage/secure/rsa4096new", "/storage/secure/rsa4096",
     "/storage/secure/rsa4096kek"},
    {192, TEE_TYPE_ECDSA_KEYPAIR, "new 192 keytype=0xA1000041",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa192",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa192kek", "", "",
     "/storage/secure/ecdsa192new", "/storage/secure/ecdsa192",
     "/storage/secure/ecdsa192kek"},
    {256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256kek", "", "",
     "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256",
     "/storage/secure/ecdsa256kek"},
    {521, TEE_TYPE_ECDSA_KEYPAIR, "new 521 keytype=0xA1000041",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa521",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa521kek", "", "",
     "/storage/secure/ecdsa521new", "/storage/secure/ecdsa521",
     "/storage/secure/ecdsa521kek"},
    {256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519kek", "", "",
     "/storage/secure/ed25519new", "/storage/secure/ed25519",
     "/storage/secure/ed25519kek"},
    {256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519kek", "", "",
     "/storage/secure/x25519new", "/storage/secure/x25519",
     "/storage/secure/x25519kek"},
    {128, TEE_TYPE_AES, "new 128 keytype=0xA0000010",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128keksign", "/storage/secure/aes128new",
     "/storage/secure/aes128sign", "/storage/secure/aes128keksign"},
    {192, TEE_TYPE_AES, "new 192 keytype=0xA0000010",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes192keksign", "/storage/secure/aes192new",
     "/storage/secure/aes192sign", "/storage/secure/aes192keksign"},
    {256, TEE_TYPE_AES, "new 256 keytype=0xA0000010",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256keksign", "/storage/secure/aes256new",
     "/storage/secure/aes256sign", "/storage/secure/aes256keksign"},
    {1024, TEE_TYPE_RSA_KEYPAIR, "new 1024 keytype=0xA1000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024keksign", "/storage/secure/rsa1024new",
     "/storage/secure/rsa1024sign", "/storage/secure/rsa1024keksign"},
    {2048, TEE_TYPE_RSA_KEYPAIR, "new 2048 keytype=0xA1000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048keksign", "/storage/secure/rsa2048new",
     "/storage/secure/rsa2048sign", "/storage/secure/rsa2048keksign"},
    {4096, TEE_TYPE_RSA_KEYPAIR, "new 4096 keytype=0xA1000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096keksign", "/storage/secure/rsa4096new",
     "/storage/secure/rsa4096sign", "/storage/secure/rsa4096keksign"},
    {192, TEE_TYPE_ECDSA_KEYPAIR, "new 192 keytype=0xA1000041",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa192",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa192kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa192sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa192keksign",
     "/storage/secure/ecdsa192new", "/storage/secure/ecdsa192sign",
     "/storage/secure/ecdsa192keksign"},
    {256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256keksign",
     "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256sign",
     "/storage/secure/ecdsa256keksign"},
    {521, TEE_TYPE_ECDSA_KEYPAIR, "new 521 keytype=0xA1000041",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa521",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa521kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa521sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa521keksign",
     "/storage/secure/ecdsa521new", "/storage/secure/ecdsa521sign",
     "/storage/secure/ecdsa521keksign"},
    {256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519keksign", "/storage/secure/ed25519new",
     "/storage/secure/ed25519sign", "/storage/secure/ed25519keksign"},
    {256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519kek",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519sign",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519keksign", "/storage/secure/x25519new",
     "/storage/secure/x25519sign", "/storage/secure/x25519keksign"},
    /* 公钥 */
    {1024, TEE_TYPE_RSA_PUBLIC_KEY, "new 1024 keytype=0xA0000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa1024pub", "", "", "", "", "", ""},
    {2048, TEE_TYPE_RSA_PUBLIC_KEY, "new 2048 keytype=0xA0000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048pub", "", "", "", "", "", ""},
    {4096, TEE_TYPE_RSA_PUBLIC_KEY, "new 4096 keytype=0xA0000030",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096pub", "", "", "", "", "", ""},
    {256, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 256 keytype=0xA0000041",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256pub", "", "", "", "", "", ""},
    {256, TEE_TYPE_ED25519_PUBLIC_KEY, "new 256 keytype=0xA0000043",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519pub", "", "", "", "", "", ""},
    {256, TEE_TYPE_X25519_PUBLIC_KEY, "new 256 keytype=0xA0000044",
     "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519pub", "", "", "", "", "", ""}};

using namespace ::testing;
class HbStApiTest : public testing::Test {
 protected:
  static void SetUpTestCase() { printf("Setup KeymasterAPI test case ... \n"); }
  static void TearDownTestCase() {
    printf("Tear down KeymasterAPI test case ... \n");
  }
  virtual void SetUp() {}
  virtual void TearDown() {}

 public:
  const char* pload = "new 2048 keytype=0xA1000030";
  int plen = strlen(pload);

  const char* pload_aes = "new 128 keytype=0xA0000010";
  int plen_aes = strlen(pload_aes);
};

/**
 * bin2hex - convert binary data to an ascii hexadecimal string
 * @dst: ascii hexadecimal result
 * @src: binary data
 * @count: binary data length
 */
static char *bin2hex(char *dst, const void *src, size_t count)
{
	const unsigned char *_src = (unsigned char *)src;

	while (count--)
		dst = hex_byte_pack(dst, *_src++);
	return dst;
}

static size_t read_file_data(const char* filepath, char* buffer, size_t buflen) {
  FILE* fp = NULL;
  size_t ret;

  fp = fopen(filepath, "r");
  if (fp == NULL) {
    printf("%s:%d open file failed!\n", __func__, __LINE__);
    return HBST_ERR_FILEOPEN;
  }

  ret = fread(buffer, 1, buflen, fp);

  fclose(fp);
  if (ret < 0) {
    printf("%s:%d read file failed!\n", __func__, __LINE__);
    return HBST_ERR_FILERD;
  }
  //	printf("fclose filepath end:%s\n" , filepath);
  return ret;
}



void hb_st_get_rand(char* buffer, size_t buflen) {
  int32_t data;
  data = rand();
  snprintf(buffer, buflen, "%08x", data);
}



TEST_F(HbStApiTest, test_hb_st_key_add) {
        key_serial_t key_id, key_id2;
        key_serial_t keyid_list[HB_MAX_RSA_KEY_NUM];
        char strNum[20];
        printf("Test creating new secure key, func name %s .....\n", __func__);
        key_id =
                hb_st_key_add("secure-key", KEY_DESC, pload, plen, KEY_SPEC_USER_KEYRING);
        EXPECT_GT(key_id, 0);
        EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
        int i;

//   printf("Test load secure key.....\n");
//   key_id =
//       hb_st_key_add("secure-key", KEY_DESC, pload, plen, KEY_SPEC_USER_KEYRING);
//   EXPECT_GT(key_id, 0);
//   long ret = hb_st_skey_read(key_id, data, buflen);
//   EXPECT_GT(ret, 0);
//   bin2hex(ascbuf, data, ret);
//   paystrlen = snprintf(payload, PAY_LOAD, "%s%s", "load ", ascbuf);
//   key_id2 = hb_st_key_add("secure-key", KEY_DESC "bak", payload, paystrlen,
//                           KEY_SPEC_USER_KEYRING);
//   EXPECT_GT(key_id2, 0);

//   printf("Test load same secure key again.....\n");
//   key_id3 = hb_st_key_add("secure-key", KEY_DESC "bak", payload, paystrlen,
//                           KEY_SPEC_USER_KEYRING);
//   EXPECT_EQ(key_id3, HB_INVALID_KEY_ID);

//   EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
//   EXPECT_EQ(hb_st_key_invalidate(key_id2), HB_KM_OK);

        printf("Test creating new secure key twice\n");
        key_id =
        hb_st_key_add("secure-key", KEY_DESC, pload, plen, KEY_SPEC_USER_KEYRING);
        EXPECT_GT(key_id, 0);
        key_id2 =
                hb_st_key_add("secure-key", KEY_DESC, pload, plen, KEY_SPEC_USER_KEYRING);
        EXPECT_EQ(key_id2, HB_INVALID_KEY_ID);
        EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);

        /// abnormal cases
        printf("Test hb_st_key_add in abnormal cases .....\n");

//   printf("Test type=secure-keybak .....\n");
//   EXPECT_EQ(hb_st_key_add("secure-keybak", KEY_DESC, pload, plen,
//                           KEY_SPEC_USER_KEYRING),
//             HBKM_ERR_KEYTYPE);

//   printf("Test type=NULL .....\n");
//   EXPECT_EQ(hb_st_key_add(NULL, KEY_DESC, pload, plen, KEY_SPEC_USER_KEYRING),
//             HBST_ERR_PARAM);

        printf("Test description=NULL .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", NULL, pload, plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test payload=NULL .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", NULL, plen, KEY_SPEC_USER_KEYRING),
                HBST_ERR_PARAM);

        printf("Test payload=load .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "load 1024 keytype=0xA1000030",
                        plen, KEY_SPEC_USER_KEYRING),
                HBST_ERR_PARAM);

        printf("Test payload!=new .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "old 1024 keytype=0xA1000030",
                        plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

//   printf("Test type='new_key' .....\n");
//   EXPECT_EQ(
//       hb_st_key_add("new_key", "new key", pload, plen, KEY_SPEC_USER_KEYRING),
//       HBKM_ERR_KEYTYPE);

        printf("Test plen < load data's len .....\n");
        EXPECT_EQ(key_id = hb_st_key_add("secure-key", KEY_DESC, pload,
                                        plen - 1, KEY_SPEC_USER_KEYRING),
                HBST_ERR_PARAM);

        printf("Test plen > load data's len .....\n");
        key_id = hb_st_key_add("secure-key", KEY_DESC, pload, plen + 1,
                                KEY_SPEC_USER_KEYRING);
        EXPECT_GT(key_id, 0);
        EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);

        printf("Test create new secure key, plen=0 .....\n");
        EXPECT_EQ(hb_st_key_add("secure-key", "AES", "new 1024 keytype=A0000010", 0,
                                KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test create new secure key, len=1020 .....\n");
        EXPECT_EQ(hb_st_key_add("secure-key", "DES", "new 1024 keytype=A0000030",
                                strlen("new 1020 keytype=A0000011"), KEY_SPEC_USER_KEYRING),
                HBST_ERR_PARAM);

        printf("Test load data invaliadble .....\n");
        EXPECT_EQ(hb_st_key_add("secure-key", KEY_DESC, "load 1024 keytype=A0000011",
                                strlen("load 1024 keytype=A0000011"), KEY_SPEC_USER_KEYRING),
                HBST_ERR_PARAM);

//   printf("Test load data's type not found .....\n");
//   EXPECT_EQ(hb_st_key_add("new-key", KEY_DESC, payload, paystrlen,
//                           KEY_SPEC_USER_KEYRING),
//             HBKM_ERR_KEYTYPE);

        printf("Test load data's description not found .....\n");
        EXPECT_EQ(hb_st_key_add("secure-key", "", pload, plen,
                                KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

//   printf("Test load data's ringid is 1 .....\n");
//   EXPECT_EQ(hb_st_key_add("secure-key", KEY_DESC, payload, paystrlen, 1),
//             HBST_LOAD_ERR_GENERIC);
//   printf("Test load data's ringid is -1 .....\n");
//   key_id = hb_st_key_add("secure-key", KEY_DESC, payload, paystrlen, -1);
//   EXPECT_GT(key_id, 0);
//   EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);

//   printf("Test load data's ringid is 0 .....\n");
//   EXPECT_EQ(hb_st_key_add("secure-key", KEY_DESC "0", payload, paystrlen, 0),
//             HB_INVALID_KEY_ID);
//   printf("Test load data's ringid is -8 .....\n");
//   EXPECT_EQ(hb_st_key_add("secure-key", KEY_DESC "-8", payload, paystrlen, -8),
//             HBST_LOAD_ERR_GENERIC);

        printf("Test payload not 'new' .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "add 1024 keytype=0xA1000030",
                        plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test too long description .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", LONG_DESC, pload, plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test payload not 'new' .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "update 1024 keytype=0xA1000030",
                        plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test payload not 'new' .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "test 1024 keytype=0xA1000030",
                        plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test payload not 'new' .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "newnew 1024 keytype=0xA1000030",
                        plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test payload not legal keytype .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "newnew 1024 keytype=0xA1000031",
                        plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test payload not legal keytype .....\n");
        EXPECT_EQ(
                hb_st_key_add("secure-key", "new key", "newnew 1024 keytype=0xA10000301",
                        plen, KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        printf("Test create new secure key, plen=-10 .....\n");
        EXPECT_EQ(hb_st_key_add("secure-key", "AES", "new 1024 keytype=A0000010", -10,
                                KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);

        for (i = 0; i < HB_MAX_RSA_KEY_NUM; ++i) {
                sprintf(strNum, "%d", i);
                keyid_list[i] = hb_st_key_add("secure-key", strNum, pload, plen,
                                KEY_SPEC_USER_KEYRING);
                EXPECT_GT(keyid_list[i], 0);
                if (keyid_list[i] < 0)
                        break;
        }
        EXPECT_EQ(hb_st_key_add("secure-key", "AES", "new 1024 keytype=A0000010", -10,
                                KEY_SPEC_USER_KEYRING),
                HB_INVALID_KEY_ID);
        for (int j = 0; j < i; ++j) {
                hb_st_key_invalidate(keyid_list[j]);
        }
}



TEST_F(HbStApiTest, test_hb_st_skey_read) {
  key_serial_t key_id;
  key_id = hb_st_key_add("secure-key", "RSA KEYPAIR", pload, plen,
                         KEY_SPEC_USER_KEYRING);
  EXPECT_GT(key_id, 0);

  char buffer[PAY_LOAD + 10];
  size_t buflen = PAY_LOAD;
  printf("Test read normal case.....\n");
  EXPECT_GT(hb_st_skey_read(key_id, buffer, buflen), 0);

  printf("Test re-read.....\n");
  EXPECT_GT(hb_st_skey_read(key_id, buffer, buflen), 0);

  /// abnormal cases
  printf("Test read in abnormal cases .....\n");
  printf("Test read with keyid not in keyring.....\n");
  EXPECT_EQ(hb_st_skey_read(1000, buffer, buflen), HBST_LOAD_ERR_GENERIC);

  printf("Test read with buffer=NULL.....\n");
  EXPECT_EQ(hb_st_skey_read(key_id, NULL, 4096), HBST_LOAD_ERR_PARAM);

  printf("Test large buflen.....\n");
  EXPECT_GT(hb_st_skey_read(key_id, buffer, 5000), 0);

  printf("Test small buflen.....\n");
  EXPECT_EQ(hb_st_skey_read(key_id, buffer, 10), HBST_LOAD_ERR_GENERIC);

  printf("Test 0 buflen.....\n");
  EXPECT_EQ(hb_st_skey_read(key_id, buffer, 0), HBST_LOAD_ERR_PARAM);

  EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
}



TEST_F(HbStApiTest, test_hb_st_pubkey_read) {
  key_serial_t key_id;
  key_id = hb_st_key_add("secure-key", "RSA KEYPAIR", pload, plen,
                         KEY_SPEC_USER_KEYRING);
  EXPECT_GT(key_id, 0);

  char buffer[PAY_LOAD + 10];
  size_t buflen = PAY_LOAD;
  printf("Test pubkey_read normal case.....buflen %ld, buffer %p\n", buflen,
         buffer);
  EXPECT_GT(hb_st_pubkey_read(key_id, buffer, buflen), 0);
  // printf("read pub-key: %s, buflen = %d\n", buffer, buflen);

  printf("Test re-pubkey_read.....\n");
  EXPECT_GT(hb_st_pubkey_read(key_id, buffer, buflen), 0);
  // printf("re-read pub-key: %s, buflen = %d\n", buffer, buflen);

  /// abnormal cases
  printf("Test pubkey_read in abnormal cases .....\n");
  printf("Test pubkey_read with keyid not in keyring.....\n");
  EXPECT_EQ(hb_st_skey_read(1000, buffer, buflen), HBST_LOAD_ERR_GENERIC);

  printf("Test pubkey_read with buffer=NULL.....\n");
  EXPECT_EQ(hb_st_pubkey_read(key_id, NULL, buflen), HBST_LOAD_ERR_PARAM);

  printf("Test pubkey_read with buflen=0.....\n");
  EXPECT_EQ(hb_st_pubkey_read(key_id, buffer, 0), HBST_LOAD_ERR_PARAM);

  key_serial_t key_id1;
  key_id1 = hb_st_key_add("secure-key", "AES", "new 280 keytype=A0000010", 25,
                          KEY_SPEC_USER_KEYRING);
  EXPECT_GT(key_id1, 0);
  printf("Test pubkey_read with symmetry pub-key.....\n");
  EXPECT_EQ(hb_st_pubkey_read(key_id1, buffer, buflen), HBST_LOAD_ERR_GENERIC);

  printf("Test large buflen.....\n");
  EXPECT_GT(hb_st_pubkey_read(key_id, buffer, 5000), 0);

  printf("Test small buflen.....\n");
  EXPECT_EQ(hb_st_pubkey_read(key_id, buffer, 10), HBST_LOAD_ERR_GENERIC);

  EXPECT_EQ(hb_st_key_invalidate(key_id1), HB_KM_OK);
  EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
}



TEST_F (HbStApiTest, test_hb_st_key_spec_read){
	key_serial_t key_id, key_id2;
	key_id = hb_st_key_add("secure-key", "aes KEYPAIR",  pload_aes, plen_aes, KEY_SPEC_USER_KEYRING);
	EXPECT_GT(key_id, 0);

        key_id2 = hb_st_key_add("secure-key", "rsa KEYPAIR",  pload, plen, KEY_SPEC_USER_KEYRING);
	EXPECT_GT(key_id2, 0);

	char buffer[PAY_LOAD + 10];
	size_t buflen = PAY_LOAD;
	printf("Test hb_st_key_spec_read normal case.....buflen %ld, buffer %p\n", buflen, buffer);
	EXPECT_GT(hb_st_key_spec_read(key_id, buffer, buflen, 0), 0);

	printf("Test hb_st_key_spec_read normal case.....buflen %ld, buffer %p again\n", buflen, buffer);
	EXPECT_GT(hb_st_key_spec_read(key_id, buffer, buflen, 0), 0);

	printf("Test hb_st_key_spec_read key_id is not exist\n");
	EXPECT_EQ(hb_st_key_spec_read(1000, buffer, buflen, 0), HBST_LOAD_ERR_GENERIC);

	printf("Test hb_st_key_spec_read buffer is NULL\n");
	EXPECT_EQ(hb_st_key_spec_read(key_id, NULL, buflen, 0), HBST_LOAD_ERR_PARAM);

	printf("Test hb_st_key_spec_read normal cmd is not 0\n");
	EXPECT_GT(hb_st_key_spec_read(key_id, buffer, buflen, 1), 0);

        printf("Test hb_st_key_spec_read large buflen\n");
	EXPECT_GT(hb_st_key_spec_read(key_id, buffer, buflen + 10, 0), 0);

        printf("Test hb_st_key_spec_read small buflen\n");
	EXPECT_EQ(hb_st_key_spec_read(key_id, buffer, 100, 0), HBST_LOAD_ERR_GENERIC);

        printf("Test hb_st_key_spec_read 0 buflen\n");
	EXPECT_EQ(hb_st_key_spec_read(key_id, buffer, 0, 0), HBST_LOAD_ERR_PARAM);

        printf("Test hb_st_key_spec_read bad key type\n");
	EXPECT_GT(hb_st_key_spec_read(key_id2, buffer, buflen, 0), HBST_LOAD_ERR_PARAM);

	EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
        EXPECT_EQ(hb_st_key_invalidate(key_id2), HB_KM_OK);
}



TEST_F (HbStApiTest, test_hb_st_key_update){
	key_serial_t key_id;
	char data[PAY_LOAD];
	size_t buflen = PAY_LOAD;
	char payload[PAY_LOAD*2] = {0};
	char ascbuf[PAY_LOAD*2] = {0};
	long paystrlen;
	key_id = hb_st_key_add("secure-key", "RSA KEYPAIR",  pload, plen, KEY_SPEC_USER_KEYRING);
	EXPECT_GT(key_id, 0);
	long ret = hb_st_skey_read(key_id, data, buflen);
	//buflen = ret;
	EXPECT_GE(ret, 0);

	bin2hex(ascbuf, data, ret);
	// update key
    printf("Test updating key .....%s\n", __func__);
	paystrlen = snprintf(payload, PAY_LOAD*2, "%s%s","update ", ascbuf);
	EXPECT_EQ(hb_st_key_update(key_id, payload, paystrlen), HB_KM_OK);
	// perror("error:\n");
	// update again
	printf("Test updating key again .....\n");
	EXPECT_EQ(hb_st_key_update(key_id, payload, paystrlen), HB_KM_OK);

	// abnormal cases
	printf("Test updating key in abnormal cases .....\n");

	printf("Test payload ='load data'.....\n");
	char testload[PAY_LOAD*2];
	paystrlen = snprintf(testload, PAY_LOAD*2, "%s%s",
		"load ", data);
	EXPECT_EQ(hb_st_key_update(key_id, testload, paystrlen), HBST_UPDATE_ERR_PARAM);

        printf("Test payload ='update data'.....\n");
	paystrlen = snprintf(testload, PAY_LOAD*2, "%s%s",
		"update ", data);
	EXPECT_EQ(hb_st_key_update(key_id, testload, paystrlen), HBST_UPDATE_ERR_PARAM);

        paystrlen = snprintf(payload, PAY_LOAD*2, "%s%s","update ", ascbuf);
	printf("Test updating key's len > plen'.....\n");
	EXPECT_EQ(hb_st_key_update(key_id, payload, paystrlen + 2), HB_KM_OK);

	printf("Test updating key's len < plen'.....\n");
	EXPECT_EQ(hb_st_key_update(key_id, payload, paystrlen - 1), HBST_UPDATE_ERR_PARAM);

        printf("Test updating badkeyid.....\n");
        ret = hb_st_key_update(1000, payload, paystrlen);
        EXPECT_EQ(ret, HBST_UPDATE_ERR_GENERIC);

        printf("Test updating payload NULL .....\n");
	EXPECT_EQ(hb_st_key_update(key_id, NULL, 0), HBST_UPDATE_ERR_PARAM);

        printf("Test updating payload \"\" .....\n");
	EXPECT_EQ(hb_st_key_update(key_id, "", 0), HBST_UPDATE_ERR_PARAM);

        printf("Test updating paystrlen 0 .....\n");
	EXPECT_EQ(hb_st_key_update(key_id, payload, 0), HBST_UPDATE_ERR_PARAM);

	//
	EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
}



TEST_F(HbStApiTest, test_hb_st_key_search) {
        char *pload = (char *)"new 128 keytype=0xA0000010";
        char *description_160 = (char *)"0123456789abcdef0123456789abcdef"\
                "0123456789abcdef0123456789abcdef0123456789abcdef"\
                "0123456789abcdef0123456789abcdef0123456789abcdef"\
                "0123456789abcdef0123456789abcdef";
        key_serial_t key_ser, key_ser2;
	int pload_len = strlen(pload);

        key_ser = hb_st_key_add("secure-key", "Search_test", pload, pload_len, -4);
	EXPECT_GE(key_ser, 0);
        printf("----------------normal search\n");
        key_ser2 = hb_st_key_search(-4, "secure-key", "Search_test", 0);
	EXPECT_EQ(key_ser2, key_ser);

        printf("----------------bad des search\n");
        key_ser2 = hb_st_key_search(-4, "secure-key", "bad_des_search_test", 0);
	EXPECT_EQ(key_ser2, HB_INVALID_KEY_ID);

        printf("----------------NULL des search\n");
        key_ser2 = hb_st_key_search(-4, "secure-key", NULL, HBST_LOAD_ERR_PARAM);
        EXPECT_EQ(key_ser2, HBST_LOAD_ERR_PARAM);

        printf("----------------\"\" des search\n");
        key_ser2 = hb_st_key_search(-4, "secure-key", "", 0);
        EXPECT_EQ(key_ser2, HB_INVALID_KEY_ID);

        printf("----------------160 length des search\n");
        printf("strlen description_160 %ld\n", strlen(description_160));
        key_ser2 = hb_st_key_search(-4, "secure-key", description_160, 0);
        EXPECT_EQ(key_ser2, HBST_LOAD_ERR_PARAM);

        EXPECT_EQ(hb_st_key_invalidate(key_ser), HB_KM_OK);
}



TEST_F(HbStApiTest, test_hb_st_key_invalidate) {
        key_serial_t key_id;
        key_id = hb_st_key_add("secure-key", "RSA KEYPAIR", pload, plen,
                        KEY_SPEC_USER_KEYRING);
        EXPECT_GT(key_id, 0);

        /// invalidate key
        printf("Test invalidating key id .....\n");
        EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);

        printf("Test invalidating key id again.....\n");
        EXPECT_EQ(hb_st_key_invalidate(key_id), HBST_DELETE_ERR_GENERIC);

        printf("Test invalidating key id not in keyring.....\n");
        EXPECT_EQ(hb_st_key_invalidate(100), HBST_DELETE_ERR_GENERIC);
}



TEST_F(HbStApiTest, test_hb_st_key_store) {
        long ret;

        char* ser_pubkey_pub_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
        char* ser_pubkey_pubsig_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen;

        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, (size_t)0);

        serpubsiglen =
                read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        EXPECT_GT(serpubsiglen, (size_t)0);

        hb_key_meta_data* key_meta_data;
        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b00000; /*明文，需要一级公钥验签bit4 = 1*/
        key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
        key_meta_data->keysize = 2048;
        key_meta_data->keydata_len = keydata_len;
        key_meta_data->digest_len = dig_len;
        memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
        memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        printf("Test store before init .....\n");
        ret = hb_st_key_store("/tmp_st/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_STORE_ERR_GENERIC);

        /* 存储 hb_st_key_store*/
        EXPECT_EQ(hb_st_key_init("/tmp_st", NULL), HBST_OK);
        printf("Test primary partition only store info .....\n");
        ret = hb_st_key_store("/tmp_st/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        printf("Test key store in \"\" info .....\n");
        ret = hb_st_key_store("", key_meta_data);
        EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
        EXPECT_EQ(hb_st_key_deinit(), 0);

        EXPECT_EQ(hb_st_key_init(NULL, NULL), HBST_OK);
        printf("Test normal zone store info.....\n");
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        printf("Test normal zone store info again.....\n");
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        printf("Test bak zone store info.....\n");
        ret = hb_st_key_store("/storage/secure_bak_/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_STORE_ERR_KEYPATH);

        printf("Test path is NULL .....\n");
        ret = hb_st_key_store(NULL, key_meta_data);
        EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);

        printf("Test path and data is NULL .....\n");
        ret = hb_st_key_store(NULL, NULL);
        EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);

        printf("Test invalidating key path .....\n");
        ret = hb_st_key_store("/userdata/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_STORE_ERR_KEYPATH);
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", NULL), HBST_OK);

        key_meta_data->store_mode = 1;
        printf("Test store in REE .....\n");
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        key_meta_data->store_mode = 0;
        printf("Test store in RPMB and REE .....\n");
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        key_meta_data->store_mode = 2;
        printf("Test store in 2 .....\n");
        EXPECT_EQ(ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data), HBST_STORE_ERR_FILEOPEN);

        key_meta_data->store_mode = -1;
        printf("Test store in -1 .....\n");
        EXPECT_EQ(ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data), HBST_STORE_ERR_FILEOPEN);

        key_meta_data->store_mode = 1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        EXPECT_EQ(hb_st_key_deinit(), 0);

        printf("Test store after deinit .....\n");
        ret = hb_st_key_store("/tmp_st/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_STORE_ERR_GENERIC);

        EXPECT_EQ(hb_st_key_init("/storage/secure", NULL), HBST_OK);
        printf("Test store 64 file name .....\n");
        key_meta_data->store_mode = 0;
        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, NULL), HBST_OK);

        printf("Test store max file name .....\n");
        ret = hb_st_key_store(FILE_NAME_90, key_meta_data);
        EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);

        EXPECT_EQ(hb_st_key_deinit(), 0);
        free(key_meta_data);
}



TEST_F(HbStApiTest, test_hb_st_key_info_read) {
        long ret;

        char* ser_pubkey_pub_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
        char* ser_pubkey_pubsig_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen;
        hb_key_meta_data meta_data;

        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, 0u);

        serpubsiglen =
        read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        EXPECT_GT(serpubsiglen, 0u);

        meta_data.store_mode = 0;
        printf("Test read before init .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_GENERIC);

        ret = hb_st_key_init("/storage/secure", NULL);
        EXPECT_EQ(ret, HBST_OK);

        hb_key_meta_data* key_meta_data;
        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b10000; /*明文，需要一级公钥验签bit4 = 1*/
        key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
        key_meta_data->keysize = 2048;
        key_meta_data->keydata_len = keydata_len;
        key_meta_data->digest_len = dig_len;
        memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
        memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        printf("----------Test store in RPMB .....\n");
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        /* 读取HEAD hb_st_key_info_read*/
        meta_data.store_mode = 0;
        printf("Test normal key path .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_OK);
        EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);

        printf("Test normal key path again.....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_OK);
        EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);

        printf("Test dir path .....\n");
        ret = hb_st_key_store("/storage/secure/", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/", &meta_data),
                HBST_OK);

        printf("Test invalidating key path .....\n");
        EXPECT_EQ(hb_st_key_info_read("/userdata/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        printf("Test  key path is NULL.....\n");
        EXPECT_EQ(hb_st_key_info_read(NULL, &meta_data), HBST_LOAD_ERR_PARAM);

        printf("Test  key path is \"\".....\n");
        EXPECT_EQ(hb_st_key_info_read("", &meta_data), HBST_LOAD_ERR_PARAM);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test name 89.....\n");
        EXPECT_EQ(hb_st_key_info_read(FILE_NAME_89, &meta_data), HBST_OK);

        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        printf("Test name 90.....\n");
        EXPECT_EQ(hb_st_key_info_read(FILE_NAME_90, &meta_data), HBST_LOAD_ERR_PARAM);

        meta_data.store_mode = 1;
        printf("Test RPMB store REE read .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        meta_data.store_mode = 2;
        printf("Test store mode 2 read .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        meta_data.store_mode = -1;
        printf("Test store mode -1 read .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        meta_data.store_mode = 0;
        printf("Test read after delete .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        printf("----------Test store in REE .....\n");
        key_meta_data->store_mode = 1;
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        meta_data.store_mode = 1;
        printf("Test normal key path .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_OK);
        EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);

        printf("Test normal key path again.....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_OK);
        EXPECT_EQ(memcmp(&meta_data, key_meta_data, sizeof(hb_key_meta_data)), 0);

        printf("Test dir path .....\n");
        ret = hb_st_key_store("/storage/secure/", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/", &meta_data),
                HBST_OK);
        EXPECT_EQ(hb_st_key_delete("/storage/secure/", key_meta_data), HBST_OK);

        printf("Test invalidating key path .....\n");
        EXPECT_EQ(hb_st_key_info_read("/userdata/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        printf("Test  key path is NULL.....\n");
        EXPECT_EQ(hb_st_key_info_read(NULL, &meta_data), HBST_LOAD_ERR_PARAM);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test name 89.....\n");
        EXPECT_EQ(hb_st_key_info_read(FILE_NAME_89, &meta_data), HBST_OK);

        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        printf("Test name 90.....\n");
        EXPECT_EQ(hb_st_key_info_read(FILE_NAME_90, &meta_data), HBST_LOAD_ERR_PARAM);

        meta_data.store_mode = 0;
        printf("Test RPMB store REE read .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        meta_data.store_mode = 2;
        printf("Test store mode 2 read .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        meta_data.store_mode = -1;
        printf("Test store mode -1 read .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        meta_data.store_mode = 1;
        printf("Test read after delete .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BADFILE);

        EXPECT_EQ(hb_st_key_deinit(), 0);

        meta_data.store_mode = 0;
        printf("Test read after deinit .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_LOAD_ERR_BASE);
        free(key_meta_data);
}



TEST_F(HbStApiTest, test_hb_st_key_delete) {
        long ret;

        char* ser_pubkey_pub_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
        char* ser_pubkey_pubsig_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen;
        hb_key_meta_data meta_data;


        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, 0u);

        serpubsiglen =
                read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        EXPECT_GT(serpubsiglen, 0u);

        hb_key_meta_data* key_meta_data;
        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b10000; /*明文，需要一级公钥验签bit4 = 1*/
        key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
        key_meta_data->keysize = 2048;
        key_meta_data->keydata_len = keydata_len;
        key_meta_data->digest_len = dig_len;
        memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
        memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        printf("Test delete before init .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_KEYPATH);

        ret = hb_st_key_init("/storage/secure/", NULL);
        EXPECT_EQ(ret, HBST_OK);

        printf("----------Test store in RPMB .....\n");
        /* 存储 hb_st_key_store*/
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        printf("Test path is NULL key id .....\n");
        EXPECT_EQ(hb_st_key_delete(NULL, key_meta_data), HBST_DELETE_ERR_PARAM);

        printf("Test path is wrong key id .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig_0", NULL),
                HBST_DELETE_ERR_FILEOPEN);
        printf("Test path is Relative paths id .....\n");
        EXPECT_EQ(hb_st_key_delete("storage/secure/servicepubsig", key_meta_data),
                HBST_DELETE_ERR_FILEOPEN);
        printf("Test path is not exist path id .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig_bak", key_meta_data),
                HBST_DELETE_ERR_FILEOPEN);
        printf("Test path is dir .....\n");
        ret = hb_st_key_store("/storage/secure/", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_delete("/storage/secure/", key_meta_data),
                HBST_OK);

        printf("Test path is in REE .....\n");
        key_meta_data->store_mode = 1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_FILEOPEN);

        printf("Test path is in 2 .....\n");
        key_meta_data->store_mode = 2;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_FILEOPEN);

        printf("Test path is in -1 .....\n");
        key_meta_data->store_mode = -1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_FILEOPEN);

        printf("Test normal key id .....\n");
        key_meta_data->store_mode = 0;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);
        printf("Test normal key id again.....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data),
                HBST_DELETE_ERR_FILEOPEN);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test delete file name length 90 .....\n");
        EXPECT_EQ(hb_st_key_delete(FILE_NAME_90, key_meta_data), HBST_DELETE_ERR_PARAM);

        printf("Test delete file name length 89 .....\n");
        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        printf("----------Test store in REE .....\n");
        key_meta_data->store_mode = 1;

        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        printf("Test path is NULL key id .....\n");
        EXPECT_EQ(hb_st_key_delete(NULL, key_meta_data), HBST_DELETE_ERR_PARAM);

        printf("Test path is wrong key id .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig_0", NULL),
                HBST_DELETE_ERR_FILEOPEN);
        printf("Test path is Relative paths id .....\n");
        EXPECT_EQ(hb_st_key_delete("storage/secure/servicepubsig", key_meta_data),
                HBST_DELETE_ERR_FILEOPEN);
        printf("Test path is not exist path id .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig_bak", key_meta_data),
                HBST_DELETE_ERR_FILEOPEN);
        printf("Test path is dir .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/", key_meta_data),
                HBST_DELETE_ERR_FILEOPEN);

        printf("Test path is in RPMB .....\n");
        key_meta_data->store_mode = 0;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_FILEOPEN);

        printf("Test path is in 2 .....\n");
        key_meta_data->store_mode = 2;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_FILEOPEN);

        printf("Test path is in -1 .....\n");
        key_meta_data->store_mode = -1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_FILEOPEN);

        printf("Test normal key id .....\n");
        key_meta_data->store_mode = 1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);
        printf("Test normal key id again.....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data),
                HBST_DELETE_ERR_FILEOPEN);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test delete file name length 90 .....\n");
        EXPECT_EQ(hb_st_key_delete(FILE_NAME_90, key_meta_data), HBST_DELETE_ERR_PARAM);

        printf("Test delete file name length 89 .....\n");
        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        EXPECT_EQ(hb_st_key_deinit(), 0);

        printf("----------Test bakcup store .....\n");
        ret = hb_st_key_init(NULL, NULL);
        EXPECT_EQ(ret, HBST_OK);
        key_meta_data->store_mode = 0;
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        printf("Test rpmb backup delete .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        key_meta_data->store_mode = 1;
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        printf("Test REE backup delete .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        key_meta_data->store_mode = 0;
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        key_meta_data->store_mode = 1;
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);
        meta_data.store_mode = 0;
        printf("Test read rpmb after delete REE .....\n");
        EXPECT_EQ(hb_st_key_info_read("/storage/secure/servicepubsig", &meta_data),
                HBST_OK);
        key_meta_data->store_mode = 0;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);
        EXPECT_EQ(hb_st_key_deinit(), 0);

        printf("Test delete after deinit .....\n");
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_DELETE_ERR_KEYPATH);

        free(key_meta_data);
}



TEST_F(HbStApiTest, test_hb_st_keydesc_import_from_securestorage) {
        key_serial_t key_ser;
        long ret;

        char* ser_pubkey_pub_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
        char* ser_pubkey_pubsig_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen;

        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, 0u);

        serpubsiglen =
        read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        EXPECT_GT(serpubsiglen, 0u);

        hb_key_meta_data* key_meta_data;
        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b10000; /*明文，需要一级公钥验签bit4 = 1*/
        key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
        key_meta_data->keysize = 2048;
        key_meta_data->keydata_len = keydata_len;
        key_meta_data->digest_len = dig_len;
        memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
        memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        key_meta_data->store_mode = 0;
        printf("Test import before init .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key1");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_GENERIC);

        ret = hb_st_key_init("/storage/secure/", NULL);
        EXPECT_EQ(ret, HBST_OK);

        printf("----------Test store in RPMB .....\n");
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        /* hb_st_keydesc_import*/
        key_meta_data->store_mode = 0;
        printf("Test normal key path .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key2");
        EXPECT_GE(ret, 0);
        key_ser = ret;

        printf("Test normal key path again.....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key2");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        EXPECT_EQ(hb_st_key_invalidate(key_ser), HB_KM_OK);

        printf("Test no description .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, NULL);
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        printf("Test dir path .....\n");
        ret = hb_st_keydesc_import("/storage/secure/", key_meta_data, "import_rsa_key4");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        printf("Test normal key path .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key5");
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        printf("Test invalidating key path .....\n");
        ret = hb_st_keydesc_import("/userdata/servicepubsig", key_meta_data, "import_rsa_key6");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        // printf("Test  key path is NULL.....\n");
        // ret = hb_st_keydesc_import(NULL, key_meta_data, "import_rsa_key");
        // EXPECT_EQ(ret, HB_INVALID_KEY_ID);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test name 89.....\n");
        ret = hb_st_keydesc_import(FILE_NAME_89, key_meta_data, "import_rsa_key7");
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        printf("Test name 90.....\n");
        ret = hb_st_keydesc_import(FILE_NAME_90, key_meta_data, "import_rsa_key8");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);

        key_meta_data->store_mode = 1;
        printf("Test RPMB store REE import .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key9");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 2;
        printf("Test store mode 2 import .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key10");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = -1;
        printf("Test store mode -1 import .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key11");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 0;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        printf("Test import after delete .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key12");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        printf("----------Test store in REE .....\n");
        key_meta_data->store_mode = 1;
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        key_meta_data->store_mode = 1;
        printf("Test normal key path .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key13");
        EXPECT_GE(ret, 0);
        key_ser = ret;

        printf("Test normal key path again.....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key13");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        EXPECT_EQ(hb_st_key_invalidate(key_ser), HB_KM_OK);

        printf("Test dir path .....\n");
        ret = hb_st_keydesc_import("/storage/secure/", key_meta_data, "import_rsa_key14");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        printf("Test invalidating key path .....\n");
        ret = hb_st_keydesc_import("/userdata/servicepubsig", key_meta_data, "import_rsa_key15");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        // printf("Test  key path is NULL.....\n");
        // ret = hb_st_keydesc_import(NULL, key_meta_data, "import_rsa_key");
        // EXPECT_EQ(ret, HB_INVALID_KEY_ID);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test name 89.....\n");
        ret = hb_st_keydesc_import(FILE_NAME_89, key_meta_data, "import_rsa_key16");
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        printf("Test name 90.....\n");
        ret = hb_st_keydesc_import(FILE_NAME_90, key_meta_data, "import_rsa_key17");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);

        key_meta_data->store_mode = 0;
        printf("Test RPMB store REE import .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key18");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 2;
        printf("Test store mode 2 import .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key19");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = -1;
        printf("Test store mode -1 import .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key20");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        key_meta_data->store_mode = 1;
        printf("Test import after delete .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key21");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        EXPECT_EQ(hb_st_key_deinit(), 0);

        key_meta_data->store_mode = 0;
        printf("Test import after deinit .....\n");
        ret = hb_st_keydesc_import("/storage/secure/servicepubsig", key_meta_data, "import_rsa_key22");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_GENERIC);
        free(key_meta_data);
}



TEST_F(HbStApiTest, test_hb_st_keydesc_import_from_payload) {
        long ret;

        char* ser_pubkey_pub_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
        char* ser_pubkey_pubsig_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen;

        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, 0u);

        serpubsiglen =
        read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        EXPECT_GT(serpubsiglen, 0u);

        hb_key_meta_data* key_meta_data;
        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b10000; /*明文，需要一级公钥验签bit4 = 1*/
        key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
        key_meta_data->keysize = 2048;
        key_meta_data->keydata_len = keydata_len;
        key_meta_data->digest_len = dig_len;
        memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
        memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        key_meta_data->store_mode = 0;

        ret = hb_st_key_init("/storage/secure/", NULL);
        EXPECT_EQ(ret, HBST_OK);

        ret = hb_st_keydesc_import(NULL, key_meta_data, "import_rsa_key");
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);
        ret = hb_st_keydesc_import(NULL, NULL, "import_rsa_key");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);
        ret = hb_st_keydesc_import("", NULL, "import_rsa_key");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);
        ret = hb_st_keydesc_import("", key_meta_data, "import_rsa_key");
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);
        key_meta_data->key_st_type = 0b11000;
        ret = hb_st_keydesc_import(NULL, key_meta_data, "import_rsa_key");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        key_meta_data->key_st_type = 0b00110;
        ret = hb_st_keydesc_import(NULL, key_meta_data, "import_rsa_key");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        key_meta_data->key_type = TEE_TYPE_AES;
        key_meta_data->key_st_type = 0b10000;
        ret = hb_st_keydesc_import(NULL, key_meta_data, "import_rsa_key");
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        EXPECT_EQ(hb_st_key_deinit(), 0);
        free(key_meta_data);
}



TEST_F(HbStApiTest, test_hb_st_key_import_from_securestorage) {
        key_serial_t key_ser;
        long ret;

        char* ser_pubkey_pub_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
        char* ser_pubkey_pubsig_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen;

        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, 0u);

        serpubsiglen =
        read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        EXPECT_GT(serpubsiglen, 0u);

        hb_key_meta_data* key_meta_data;
        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b10000; /*明文，需要一级公钥验签bit4 = 1*/
        key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
        key_meta_data->keysize = 2048;
        key_meta_data->keydata_len = keydata_len;
        key_meta_data->digest_len = dig_len;
        memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
        memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        key_meta_data->store_mode = 0;
        printf("Test import before init .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_GENERIC);

        ret = hb_st_key_init("/storage/secure/", NULL);
        EXPECT_EQ(ret, HBST_OK);

        printf("----------Test store in RPMB .....\n");
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        /* hb_st_key_import*/
        key_meta_data->store_mode = 0;
        printf("Test normal key path .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_GE(ret, 0);
        key_ser = ret;

        printf("Test normal key path again.....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        EXPECT_EQ(hb_st_key_invalidate(key_ser), HB_KM_OK);

        printf("Test dir path .....\n");
        ret = hb_st_key_import("/storage/secure/", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        printf("Test normal key path .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        printf("Test invalidating key path .....\n");
        ret = hb_st_key_import("/userdata/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        // printf("Test  key path is NULL.....\n");
        // ret = hb_st_key_import(NULL, key_meta_data);
        // EXPECT_EQ(ret, HB_INVALID_KEY_ID);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test name 89.....\n");
        ret = hb_st_key_import(FILE_NAME_89, key_meta_data);
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        printf("Test name 90.....\n");
        ret = hb_st_key_import(FILE_NAME_90, key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);

        key_meta_data->store_mode = 1;
        printf("Test RPMB store REE import .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 2;
        printf("Test store mode 2 import .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = -1;
        printf("Test store mode -1 import .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 0;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        printf("Test import after delete .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        printf("----------Test store in REE .....\n");
        key_meta_data->store_mode = 1;
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);

        key_meta_data->store_mode = 1;
        printf("Test normal key path .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_GE(ret, 0);
        key_ser = ret;

        printf("Test normal key path again.....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        EXPECT_EQ(hb_st_key_invalidate(key_ser), HB_KM_OK);

        printf("Test dir path .....\n");
        ret = hb_st_key_import("/storage/secure/", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        printf("Test invalidating key path .....\n");
        ret = hb_st_key_import("/userdata/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        // printf("Test  key path is NULL.....\n");
        // ret = hb_st_key_import(NULL, key_meta_data);
        // EXPECT_EQ(ret, HB_INVALID_KEY_ID);

        ret = hb_st_key_store(FILE_NAME_89, key_meta_data);

        printf("Test name 89.....\n");
        ret = hb_st_key_import(FILE_NAME_89, key_meta_data);
        EXPECT_GE(ret, 0);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);

        printf("Test name 90.....\n");
        ret = hb_st_key_import(FILE_NAME_90, key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);

        key_meta_data->store_mode = 0;
        printf("Test RPMB store REE import .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 2;
        printf("Test store mode 2 import .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = -1;
        printf("Test store mode -1 import .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        key_meta_data->store_mode = 1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/servicepubsig", key_meta_data), HBST_OK);

        key_meta_data->store_mode = 1;
        printf("Test import after delete .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);

        EXPECT_EQ(hb_st_key_deinit(), 0);

        key_meta_data->store_mode = 0;
        printf("Test import after deinit .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_GENERIC);
        free(key_meta_data);
}



TEST_F(HbStApiTest, test_hb_st_key_import_from_payload) {
        long ret;

        char* ser_pubkey_pub_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
        char* ser_pubkey_pubsig_path =
                (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen;

        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, 0u);

        serpubsiglen =
        read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        EXPECT_GT(serpubsiglen, 0u);

        hb_key_meta_data* key_meta_data;
        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        key_meta_data = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        key_meta_data->version = 0xbadbeef;
        key_meta_data->key_src = 0;
        key_meta_data->export_type = 0;
        key_meta_data->key_st_type = 0b10000; /*明文，需要一级公钥验签bit4 = 1*/
        key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
        key_meta_data->keysize = 2048;
        key_meta_data->keydata_len = keydata_len;
        key_meta_data->digest_len = dig_len;
        memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
        memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        key_meta_data->store_mode = 0;
        printf("Test import before init .....\n");
        ret = hb_st_key_import("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_GENERIC);

        ret = hb_st_key_init("/storage/secure/", NULL);
        EXPECT_EQ(ret, HBST_OK);

        ret = hb_st_key_import(NULL, key_meta_data);
        EXPECT_GT(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);

        ret = hb_st_key_import(NULL, NULL);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);
        ret = hb_st_key_import("", NULL);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_PARAM);
        ret = hb_st_key_import("", key_meta_data);
        EXPECT_GT(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_invalidate(ret), HB_KM_OK);
        key_meta_data->key_st_type = 0b00110;
        ret = hb_st_key_import(NULL, key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        key_meta_data->key_type = TEE_TYPE_AES;
        key_meta_data->key_st_type = 0b10000;
        ret = hb_st_key_import(NULL, key_meta_data);
        EXPECT_EQ(ret, HBST_IMPORT_ERR_BADFILE);
        EXPECT_EQ(hb_st_key_deinit(), 0);
        free(key_meta_data);
}


unsigned char encryptkey[] = {
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11,
    0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33,
    0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
    0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11,
    0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33,
    0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x66, 0x77, 0x88, 0x99};


TEST_F (HbStApiTest, test_hb_st_file_store){
	long ret;
	unsigned char *encryptedkey = NULL;
	hb_key_meta_data *key_meta_data;

	const char * pload_aes = "new 128 keytype=0xA0000010";
	int plen_aes = strlen(pload_aes);
	key_serial_t key_id;
	key_id = hb_st_key_add("secure-key", "RSA KEYPAIR",  pload_aes, plen_aes, KEY_SPEC_USER_KEYRING);
	EXPECT_GT(key_id, 0);


	/* buffer = (void *)malloc(sizeof(hb_key_meta_data) + buflen); */
	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + 16);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + 16);
	key_meta_data->usergroup.uid = 0;
	key_meta_data->keydata_len 	= 1;
	key_meta_data->reserved[1] = key_id;
	key_meta_data->reserved[2] = 1;
	key_meta_data->reserved[3] = 1;
	key_meta_data->digest_len  = 32;

	/* 存储 hb_st_key_store*/
        for (int i = 0; i < 2; ++i) {
                if (i) {
                        EXPECT_EQ(hb_st_key_init(NULL,NULL), HBST_OK);
                } else {
                        EXPECT_EQ(hb_st_key_init("/storage/secure",NULL), HBST_OK);
                }

                printf("Test normal file store info.....\n");

                // ret = key_meta_data->keydata_len;
                // memcpy(key_meta_data->payload, encryptedkey, ret);
                ret = hb_st_file_store(NULL, key_meta_data, &encryptedkey);
                EXPECT_GT(ret, 0);
                if (encryptedkey) {
                        free(encryptedkey);
                        encryptedkey = NULL;
                }

                printf("Test /storage/secure/test_hb_st_file_store file store info.....\n");
                ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_OK);
                EXPECT_EQ(hb_st_key_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_OK);
                printf("Test /storage/secure/test_hb_st_file_store file store bad digest len.....\n");
                key_meta_data->digest_len  = 1;
                ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_OK);
                EXPECT_EQ(hb_st_key_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_OK);
                key_meta_data->digest_len  = 32;
                printf("Test \"\" file store.....\n");
                ret = hb_st_file_store("", key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
                printf("Test /userdata/test_hb_st_file_store file store info.....\n");
                ret = hb_st_file_store("/userdata/test_hb_st_file_store", key_meta_data, &encryptedkey);
                if (0 == i) {
                        EXPECT_GT(ret, HBST_OK);
                        if (encryptedkey) {
                                free(encryptedkey);
                                encryptedkey = NULL;
                        }
                } else {
                        EXPECT_EQ(ret, HBST_STORE_ERR_KEYPATH);
                }
                ret = hb_st_file_store("/userdata/test_hb_st_file_store", key_meta_data, NULL);
                if (0 == i) {
                        EXPECT_EQ(ret, 0);
                        EXPECT_EQ(hb_st_key_delete("/userdata/test_hb_st_file_store", key_meta_data), HBST_OK);
                } else {
                        EXPECT_EQ(ret, HBST_STORE_ERR_KEYPATH);
                }
                ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_OK);
                EXPECT_EQ(hb_st_key_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_OK);
                ret = hb_st_file_store("/tmp_st/test_hb_st_file_store", key_meta_data, &encryptedkey);
                if (0 == i) {
                        EXPECT_GT(ret, HBST_OK);
                        if (encryptedkey) {
                                free(encryptedkey);
                                encryptedkey = NULL;
                        }
                } else {
                        EXPECT_EQ(ret, HBST_STORE_ERR_KEYPATH);
                }
                ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", NULL, NULL);
                EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
                ret = hb_st_file_store(NULL, NULL, NULL);
                EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
                if (i == 0) {
                        ret = hb_st_file_store(FILE_NAME_89, key_meta_data, NULL);
                        EXPECT_EQ(ret, HBST_OK);
                        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);
                }
                else {
                        ret = hb_st_file_store(FILE_NAME_89, key_meta_data, NULL);
                        EXPECT_EQ(ret, HBST_STORE_ERR_KEYPATH);
                }
                ret = hb_st_file_store(FILE_NAME_90, key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
                key_meta_data->store_mode = 1;
                ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_OK);
                EXPECT_EQ(hb_st_key_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_OK);
                key_meta_data->store_mode = 0;

                key_meta_data->reserved[2] = 10;
                ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
                key_meta_data->reserved[2] = 1;
                key_meta_data->reserved[3] = 10;
                ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
                EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
                key_meta_data->reserved[3] = 1;

                EXPECT_EQ(hb_st_key_deinit(), 0);
        }

        EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
        free(key_meta_data);
}



TEST_F (HbStApiTest, test_hb_st_file_load){
        long ret;
	unsigned char *encryptedkey = NULL;
	hb_key_meta_data *key_meta_data;


	const char * pload_aes = "new 128 keytype=0xA0000010";
	int plen_aes = strlen(pload_aes);
	key_serial_t key_id;
	key_id = hb_st_key_add("secure-key", "RSA KEYPAIR",  pload_aes, plen_aes, KEY_SPEC_USER_KEYRING);
	EXPECT_GT(key_id, 0);


	/* buffer = (void *)malloc(sizeof(hb_key_meta_data) + buflen); */
	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) * 2 + 32 + 64);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + 16);
	key_meta_data->usergroup.uid = 0;
	key_meta_data->keydata_len 	= 1;
	key_meta_data->reserved[1] = key_id;
	key_meta_data->reserved[2] = 1;
	key_meta_data->reserved[3] = 1;
	key_meta_data->digest_len  = 32;

        ret = hb_st_file_load("/storage/secure/test_hb_st_file_store", key_meta_data, &encryptedkey);
	EXPECT_NE(ret, HBST_OK);

        EXPECT_EQ(hb_st_key_init("/storage/secure",NULL), HBST_OK);

 	printf("Test normal file load info.....\n");
        ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        ret = hb_st_file_store(NULL, key_meta_data, &encryptedkey);
        EXPECT_GT(ret, 0);
        key_meta_data->keydata_len = ret;
	memcpy(key_meta_data->payload, encryptedkey, key_meta_data->keydata_len);
        if (encryptedkey) {
                free(encryptedkey);
                encryptedkey = NULL;
        }
	ret = hb_st_file_load(NULL, key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_OK);
        if (encryptedkey) {
                free(encryptedkey);
                encryptedkey = NULL;
        }

 	printf("Test /storage/secure/test_hb_st_file_store file load info.....\n");
	ret = hb_st_file_load("/storage/secure/test_hb_st_file_store", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_OK);
        if (encryptedkey) {
                free(encryptedkey);
                encryptedkey = NULL;
        }
        printf("Test storage/secure/test_hb_st_file_store file load info.....\n");
	ret = hb_st_file_load("storage/secure/test_hb_st_file_store", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_LOAD_ERR_BADFILE);
        printf("Test \"\" load info.....\n");
	ret = hb_st_file_load("", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_OK);
        if (encryptedkey) {
                free(encryptedkey);
                encryptedkey = NULL;
        }
	printf("Test /userdata/test_hb_st_file_store file load info.....\n");
	ret = hb_st_file_load("/userdata/test_hb_st_file_load", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_LOAD_ERR_BADFILE);
	printf("Test /userdata/test_hb_st_file_store_bak file load info.....\n");
	ret = hb_st_file_load("/userdata/test_hb_st_file_store_bak", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_LOAD_ERR_BADFILE);
        printf("Test /userdata/test_hb_st_file_store_bak file load info.....\n");
 	ret = hb_st_file_load("/userdata/test_hb_st_file_store", key_meta_data, NULL);
	EXPECT_EQ(ret, HBST_LOAD_ERR_PARAM);
        printf("Test NULL pdata.....\n");
	ret = hb_st_file_load("/userdata/test_hb_st_file_store", NULL, NULL);
	EXPECT_EQ(ret, HBST_LOAD_ERR_PARAM);
        printf("Test NULL pdata.....\n");
	ret = hb_st_file_load("/userdata/test_hb_st_file_store", NULL, &encryptedkey);
	EXPECT_EQ(ret, HBST_LOAD_ERR_PARAM);
        printf("Test NULL decrypted data.....\n");
	ret = hb_st_file_load("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
	EXPECT_EQ(ret, HBST_LOAD_ERR_PARAM);
        ret = hb_st_file_store(FILE_NAME_89, key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        ret = hb_st_file_store(FILE_NAME_90, key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_STORE_ERR_PARAM);
        printf("Test FILE_NAME_89 data.....\n");
        ret = hb_st_file_load(FILE_NAME_89, key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_OK);
        if (encryptedkey) {
                free(encryptedkey);
                encryptedkey = NULL;
        }
        printf("Test FILE_NAME_90 data.....\n");
        ret = hb_st_file_load(FILE_NAME_90, key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_LOAD_ERR_PARAM);
        EXPECT_EQ(hb_st_key_delete(FILE_NAME_89, key_meta_data), HBST_OK);
        key_meta_data->store_mode = 1;
        printf("Test load different store_mode data.....\n");
        ret = hb_st_file_load("/storage/secure/test_hb_st_file_store", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_LOAD_ERR_BADFILE);
        ret = hb_st_file_store("/storage/secure/test_hb_st_file_store2", key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        key_meta_data->store_mode = 0;
        printf("Test load different store_mode data.....\n");
        ret = hb_st_file_load("/storage/secure/test_hb_st_file_store2", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_LOAD_ERR_BADFILE);

        EXPECT_EQ(hb_st_key_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_OK);
        key_meta_data->store_mode = 1;
        EXPECT_EQ(hb_st_key_delete("/storage/secure/test_hb_st_file_store2", key_meta_data), HBST_OK);
        key_meta_data->store_mode = 0;

        free(key_meta_data);
        key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + 100*1024);
        if (key_meta_data == NULL) {
                printf("malloc failed\n");
                ASSERT_EQ(0,1);
        }
        memset(key_meta_data, 0, sizeof(hb_key_meta_data) + 100*1024);
        key_meta_data->keydata_len 	= 100*1024;
	key_meta_data->reserved[1] = key_id;
	key_meta_data->reserved[2] = 1;
	key_meta_data->reserved[3] = 1;
        key_meta_data->digest_len  = 32;
        key_meta_data->store_mode = 1;
        printf("Test large store and load data.....\n");
        ret = hb_st_file_store("/storage/secure/test_hb_st_file_store_long", key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        ret = hb_st_file_load("/storage/secure/test_hb_st_file_store_long", key_meta_data, &encryptedkey);
	EXPECT_EQ(ret, HBST_OK);
        if (encryptedkey) {
                free(encryptedkey);
                encryptedkey = NULL;
        }
        EXPECT_EQ(hb_st_data_delete("/storage/secure/test_hb_st_file_store_long", key_meta_data), HBST_OK);

	EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
	EXPECT_EQ(hb_st_key_deinit(), 0);

        ret = hb_st_file_load("/storage/secure/test_hb_st_file_store_long", key_meta_data, &encryptedkey);
        free(key_meta_data);
	EXPECT_EQ(ret, HBST_LOAD_ERR_KEYPATH);
}



TEST_F(HbStApiTest, test_hb_st_data_delete) {
        long ret;
	hb_key_meta_data *key_meta_data;

	const char * pload_aes = "new 128 keytype=0xA0000010";
	int plen_aes = strlen(pload_aes);
	key_serial_t key_id;
	key_id = hb_st_key_add("secure-key", "RSA KEYPAIR",  pload_aes, plen_aes, KEY_SPEC_USER_KEYRING);
	EXPECT_GT(key_id, 0);


	/* buffer = (void *)malloc(sizeof(hb_key_meta_data) + buflen); */
	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + 16);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + 16);
	key_meta_data->usergroup.uid = 0;
	key_meta_data->keydata_len 	= 1;
	key_meta_data->reserved[1] = key_id;
	key_meta_data->reserved[2] = 1;
	key_meta_data->reserved[3] = 1;
	key_meta_data->digest_len  = 32;

        EXPECT_EQ(hb_st_data_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_DELETE_ERR_KEYPATH);

        EXPECT_EQ(hb_st_key_init("/storage/secure",NULL), HBST_OK);
        ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_data_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_OK);
        EXPECT_EQ(hb_st_key_deinit(), 0);
        EXPECT_EQ(hb_st_key_init(NULL,NULL), HBST_OK);
        ret = hb_st_file_store("/storage/secure/test_hb_st_file_store", key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_data_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_OK);
        EXPECT_EQ(hb_st_data_delete(NULL, key_meta_data), HBST_DELETE_ERR_PARAM);
        EXPECT_EQ(hb_st_key_deinit(), 0);
        EXPECT_EQ(hb_st_key_init("/storage/secure",NULL), HBST_OK);
        ret = hb_st_file_store(FILE_NAME_89, key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_data_delete(FILE_NAME_89, key_meta_data), HBST_OK);
        EXPECT_EQ(hb_st_data_delete(FILE_NAME_90, key_meta_data), HBST_DELETE_ERR_PARAM);
        EXPECT_EQ(hb_st_data_delete("/storage/secure/test_hb_st_file_store22", key_meta_data), HBST_DELETE_ERR_FILEOPEN);
        free(key_meta_data);
        key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + 100*1024);
        key_meta_data->keydata_len 	= 100*1024;
	key_meta_data->reserved[1] = key_id;
	key_meta_data->reserved[2] = 1;
	key_meta_data->reserved[3] = 1;
        key_meta_data->digest_len  = 32;
        key_meta_data->store_mode = 1;
        ret = hb_st_file_store("/storage/secure/test_hb_st_file_store_long", key_meta_data, NULL);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_data_delete("/storage/secure/test_hb_st_file_store_long", key_meta_data), HBST_OK);
        key_meta_data->store_mode = 0;

        EXPECT_EQ(hb_st_key_deinit(), 0);
        EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
        EXPECT_EQ(hb_st_data_delete("/storage/secure/test_hb_st_file_store", key_meta_data), HBST_DELETE_ERR_KEYPATH);
        free(key_meta_data);
}



TEST_F(HbStApiTest, test_hb_st_key_init) {
  char* ser_pubkey_pub_path =
      (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem";
  char* ser_pubkey_pubsig_path =
      (char*)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

  char ser_pubkey_pub_data[2048] = {0};
  char ser_pubkey_pub_sig[2048] = {0};

  size_t serpublen;
  size_t serpubsiglen;

  serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
  EXPECT_GT(serpublen, 0u);

  serpubsiglen =
      read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
  EXPECT_GT(serpubsiglen, 0u);

  printf("Test path is default.....\n");
  EXPECT_EQ(hb_st_key_init(NULL, NULL), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test path is tmp_st.....\n");
  EXPECT_EQ(hb_st_key_init("/tmp_st", NULL), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test path bak  is tmp_st_bak.....\n");
  EXPECT_EQ(hb_st_key_init(NULL, "/tmp_st_bak"), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test path is relative paths is custom.....\n");
  EXPECT_EQ(hb_st_key_init("/storage/secure", "/storage/secure_bak"), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test path is relative paths is custom again.....\n");
  EXPECT_EQ(hb_st_key_init("/storage/secure", "/storage/secure_bak"), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test main_prefix too long .....\n");
  EXPECT_EQ(hb_st_key_init(FILE_NAME_90, NULL), HBST_INIT_ERR_PARAM);

  printf("Test main_prefix 89 .....\n");
  EXPECT_EQ(hb_st_key_init(FILE_NAME_89, NULL), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test main_prefix is \"\" .....\n");
  EXPECT_EQ(hb_st_key_init("", NULL), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test main_prefix too long .....\n");
  EXPECT_EQ(hb_st_key_init(FILE_NAME_90, "123"), HBST_INIT_ERR_PARAM);

  printf("Test main_prefix 89 .....\n");
  EXPECT_EQ(hb_st_key_init(FILE_NAME_89, "123"), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test main_prefix is \"\" .....\n");
  EXPECT_EQ(hb_st_key_init("", "123"), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);

  printf("Test path is default.....\n");
  EXPECT_EQ(hb_st_key_init(NULL, NULL), HBST_OK);
  printf("Test init after init.....\n");
  EXPECT_EQ(hb_st_key_init(NULL, NULL), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);
  EXPECT_EQ(hb_st_key_deinit(), 0);
}



TEST_F(HbStApiTest, test_hb_st_key_deinit) {
        printf("Test normal deinit case before init .....\n");
        EXPECT_EQ(hb_st_key_deinit(), HBST_OK);

        EXPECT_EQ(hb_st_key_init(NULL, NULL), HBST_OK);

        printf("Test normal deinit case .....\n");
        EXPECT_EQ(hb_st_key_deinit(), HBST_OK);
        printf("Test normal deinit case again .....\n");
        EXPECT_EQ(hb_st_key_deinit(), HBST_OK);
}



TEST_F(HbStApiTest, test_hb_st_key_show) {
        hobot_km_base_info *buffer;
        uint32_t buflen = sizeof(hobot_km_base_info) * 10;

        key_serial_t key_id = hb_st_key_add("secure-key", KEY_DESC, pload, plen, KEY_SPEC_USER_KEYRING);
        EXPECT_GT(key_id, 0);

        buffer = (hobot_km_base_info *)malloc(buflen);
        printf("normal key show\n");
        EXPECT_EQ(hb_st_key_show(buffer, &buflen), HBST_OK);
        printf("buffer is NULL\n");
        EXPECT_EQ(hb_st_key_show(NULL, &buflen), HBST_LOAD_ERR_GENERIC);
        printf("buflen is NULL\n");
        EXPECT_EQ(hb_st_key_show(buffer, NULL), HBST_LOAD_ERR_GENERIC);
        buflen = 10;
        printf("buflen is small\n");
        EXPECT_EQ(hb_st_key_show(buffer, &buflen), HBST_LOAD_ERR_MALLOC);
        free(buffer);

        EXPECT_EQ(hb_st_key_invalidate(key_id), HB_KM_OK);
}
