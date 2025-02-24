/*
* Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
*  \file   crypto_keymaster_api_gtest_j5.c
*  \brief  test crypto keymaster api
*  \author shengnan.jiang
*  \date   2020.11.26
*/
#include <pthread.h>
#include <iostream>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
// #include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <getopt.h>
#include <errno.h>
#include <unistd.h>
#include <fstream>

extern "C" {
#include "hb_st_persistency.h"
#include "hb_st_key_manager.h"
#include "hexdump.h"
}


#define HB_KM_OK 0
#define HB_KM_FAIL -1
#define HB_LOOP_NUM 1

#define FILE_NAME_84 "/storage/secure/0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123"
// #define FILE_NAME_122 "/storage/secure/0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789"
#define FILE_NAME_84_2 "/storage/secure/0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0124"
#define FILE_NAME_85 "/storage/secure/0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef01234"

int MAX_thread = 4;

const char* InputFileName;
void print_usage(char* prog) {
    printf("Usage: %s\n", prog);
    puts("  -f --InputFileName                      InputFileName:  \n"

    );
    exit(1);
}

static size_t read_file_data(const char *filepath, char *buffer, size_t buflen)
{
	FILE *fp = NULL;
	size_t ret;

	fp = fopen(filepath, "r");
	if(fp == NULL) {
		printf("%s:%d open file failed!\n", __func__, __LINE__);
		/* return ret; */
	}

	ret = fread(buffer, 1, buflen, fp);

	fclose(fp);
	if(ret < 0) {
		printf("%s:%d read file failed!\n", __func__, __LINE__);
		return ret;
	}
//	printf("fclose filepath end:%s\n" , filepath);
	return ret;
}

void ParseOpts(int argc, char* argv[]) {
    while (1) {
        const char short_Opts[] = "f:";
        const struct option long_Opts[] = {
            {"InputFileName", 1, NULL, 'f'},
            {0,0,0,0},
        };
        int cmd_ret = getopt_long(argc, argv, short_Opts, long_Opts, NULL);
        if (cmd_ret == -1) {
            break;
        }
        printf("cmd_ret = %d, optarg = %s\n", cmd_ret, optarg);
        switch (cmd_ret)
        {
        case 'f':
            InputFileName = optarg;
            break;
        default:
            print_usage(argv[0]);
            break;
        }
    }
}
char encrypteddata_data[104857600] = {0};
char mul_encrypteddata_data[26214400] = {0};
/* unsigned char *read_file()
{
	FILE *fp = fopen(InputFileName, "rb");
	uint8_t *data = (uint8_t *)malloc(4096);
	unsigned char ascbuf[4096] = {0};
	size_t fileSize;
	while(!feof(fp)) {
		fileSize = fread(data, 1, 4096, fp);
	}
	bin2hex(ascbuf, data, sizeof(data));
	return ascbuf;
} */

int main(int argc, char* argv[]) {
    int ret;
    ::testing::InitGoogleTest(&argc, argv);

    ParseOpts(argc, argv);

    ret = RUN_ALL_TESTS();


    return ret;
}

unsigned char encryptedkey[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99
    };

using namespace ::testing;
class PersistencyApiTest:public testing::Test {
protected:
	static void SetUpTestCase() {
		printf("Setup KeymasterAPI test case ... \n");
	}
	static void TearDownTestCase() {
		printf("Tear down KeymasterAPI test case ... \n");
	}
	virtual void SetUp() {

	}
	virtual void TearDown() {

    }
public:

};



TEST_F(PersistencyApiTest, test_hb_persist_register) {
        int32_t fd;
        int32_t fd_r[HB_LOOP_NUM];

        printf("Test normal register.....\n");
        fd = hb_persist_register();
        EXPECT_GT(fd, 0);
        printf("Test normal register after register.....\n");
        for (int i = 0; i < HB_LOOP_NUM; i++) {
                fd_r[i] = hb_persist_register();
                EXPECT_GE(fd_r[i], 0);
                EXPECT_NE(fd, fd_r[i]);
                EXPECT_EQ(hb_persist_unregister(fd_r[i]), 0);
        }
        EXPECT_EQ(hb_persist_unregister(fd), 0);
}



TEST_F(PersistencyApiTest, test_hb_persist_register_autherror) {
        int32_t fd;
        fd = hb_persist_register();
        EXPECT_EQ(fd, HB_PERSIST_ERROR_AUTH);
        if (fd >= 0) {
                EXPECT_EQ(hb_persist_unregister(fd), 0);
        }
}



static void register_need_key_store(hb_key_meta_data** key_meta_data, int *datalen)
{
        char* ser_pubkey_pub_path =
                (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128";
        // char* ser_pubkey_pubsig_path =
        //         "/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";

        char ser_pubkey_pub_data[2048] = {0};
        char ser_pubkey_pub_sig[2048] = {0};

        size_t serpublen;
        size_t serpubsiglen = 0;

        serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
        EXPECT_GT(serpublen, 0u);

        // serpubsiglen =
        //         read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
        // EXPECT_GT(serpubsiglen, 0);

        int keydata_len = serpublen;
        int dig_len = serpubsiglen;

        (*key_meta_data) = (hb_key_meta_data*)malloc(sizeof(hb_key_meta_data) +
                                                keydata_len + dig_len);
        memset((*key_meta_data), 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

        (*key_meta_data)->version = 0xbadbeef;
        (*key_meta_data)->key_src = 0;
        (*key_meta_data)->export_type = 0;
        (*key_meta_data)->key_st_type = 0b00000; /*明文，需要一级公钥验签bit4 = 1*/
        (*key_meta_data)->key_type = TEE_TYPE_AES;
        (*key_meta_data)->keysize = 128;
        (*key_meta_data)->keydata_len = keydata_len;
        (*key_meta_data)->digest_len = dig_len;
        memcpy((*key_meta_data)->payload, ser_pubkey_pub_data, keydata_len);
        memcpy((*key_meta_data)->payload + keydata_len, ser_pubkey_pub_sig,
                serpubsiglen);

        *datalen = sizeof(hb_key_meta_data) + keydata_len + dig_len;
}



TEST_F(PersistencyApiTest, test_hb_persist_register_with_key) {
        hb_key_meta_data* key_meta_data;
        int key_meta_data_len;
        long ret;
        register_need_key_store(&key_meta_data, &key_meta_data_len);
        int32_t fd, fd2;
        hb_persist_meta_data *persistdata;
        persistdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) +
                        key_meta_data_len);
        memset(persistdata, 0, sizeof(hb_persist_meta_data));
        persistdata->keyselect = 1;
        memcpy(persistdata->payload, key_meta_data, key_meta_data_len);
        (void)snprintf(persistdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/servicepubsig");
        printf("Test normal register before store.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_EQ(fd, HB_PERSIST_ERROR_IMPORTKEY);

        EXPECT_EQ(hb_st_key_init(NULL, NULL), HBST_OK);
        ret = hb_st_key_store("/storage/secure/servicepubsig", key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        ret = hb_st_key_store(FILE_NAME_84, key_meta_data);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_deinit(), 0);

        printf("Test normal register by file.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GE(fd, 0);
        ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);
        (void)snprintf(persistdata->path, FILE_NAME_MAX_LEN, "%s", "");
        persistdata->datalen = key_meta_data_len;
        printf("Test normal register by data.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GE(fd, 0);
        EXPECT_EQ(hb_persist_unregister(fd), HB_PERSIST_OK);
        printf("Test hb_persist_meta_data is NULL.....\n");
        fd = hb_persist_register_with_key(NULL);
        EXPECT_GE(fd, 0);
        EXPECT_EQ(hb_persist_unregister(fd), HB_PERSIST_OK);
        persistdata->keyselect = 0;
        printf("Test use default key.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GE(fd, 0);
        EXPECT_EQ(hb_persist_unregister(fd), HB_PERSIST_OK);
        persistdata->keyselect = 1;
        (void)snprintf(persistdata->path, FILE_NAME_MAX_LEN, "%s", FILE_NAME_84);
        persistdata->datalen = 0;
        printf("Test use 63 length file name.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GE(fd, 0);
        EXPECT_EQ(hb_persist_unregister(fd), HB_PERSIST_OK);
        (void)snprintf(persistdata->path, FILE_NAME_MAX_LEN, "%s", FILE_NAME_84_2);
        printf("Test use bad file name.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_EQ(fd, HB_PERSIST_ERROR_IMPORTKEY);
        (void)snprintf(persistdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/servicepubsig1");
        printf("Test use bad file name.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_EQ(fd, HB_PERSIST_ERROR_IMPORTKEY);
        memset(persistdata->payload, 0, key_meta_data_len);
        persistdata->datalen = key_meta_data_len;
        printf("Test use bad file name and key data can't work.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_EQ(fd, HB_PERSIST_ERROR_IMPORTKEY);
        memcpy(persistdata->payload, key_meta_data, key_meta_data_len);
        printf("Test use bad file name but have key data.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GE(fd, 0);
        EXPECT_EQ(hb_persist_unregister(fd), HB_PERSIST_OK);
        persistdata->datalen = 0;
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_EQ(fd, HB_PERSIST_ERROR_IMPORTKEY);
        persistdata->datalen = key_meta_data_len;
        memset(persistdata->payload, 0, key_meta_data_len);
        printf("Test use bad file name and bad key data.....\n");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_EQ(fd, HB_PERSIST_ERROR_IMPORTKEY);
        (void)snprintf(persistdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/servicepubsig");
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GE(fd, 0);
        printf("Test register key again.....\n");
        fd2 = hb_persist_register_with_key(persistdata);
        EXPECT_GE(fd2, 0);

        hb_persist_meta_data *pdata;

        pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));
        memset(pdata, 0, sizeof(hb_persist_meta_data));
        pdata->cipher = 1;
        pdata->hash = 1;
        pdata->datalen = sizeof(encryptedkey);
        pdata->keyselect = 1;
        memcpy(pdata->payload, encryptedkey, pdata->datalen);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/encryptedkey1");
        printf("Test encrypt after register.....\n");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);

        EXPECT_EQ(hb_persist_unregister(fd), HB_PERSIST_OK);
        EXPECT_EQ(hb_persist_unregister(fd2), HB_PERSIST_OK);

        for (int i = 0; i < HB_LOOP_NUM; i++) {
                fd = hb_persist_register_with_key(persistdata);
                EXPECT_GE(fd, 0);
                EXPECT_EQ(hb_persist_unregister(fd), 0);
        }

        EXPECT_EQ(hb_st_key_init(NULL, NULL), HBST_OK);
        ret = hb_st_key_delete("/storage/secure/servicepubsig", NULL);
        EXPECT_EQ(ret, HBST_OK);
        ret = hb_st_key_delete(FILE_NAME_84, NULL);
        EXPECT_EQ(ret, HBST_OK);
        EXPECT_EQ(hb_st_key_deinit(), 0);

        free(persistdata);
        free(key_meta_data);
        free(pdata);
}



TEST_F(PersistencyApiTest, test_hb_persist_register_withs_key_autherror) {
        hb_key_meta_data* key_meta_data;
        int key_meta_data_len;
        register_need_key_store(&key_meta_data, &key_meta_data_len);

        int32_t fd;
        hb_persist_meta_data *persistdata;
        persistdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) +
                        key_meta_data_len);
        memset(persistdata, 0, sizeof(hb_persist_meta_data));
        persistdata->keyselect = 1;
        memcpy(persistdata->payload, key_meta_data, key_meta_data_len);
        persistdata->datalen = key_meta_data_len;
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_EQ(fd, HB_PERSIST_ERROR_AUTH);
        free(persistdata);
        free(key_meta_data);
        if (fd >= 0) {
                EXPECT_EQ(hb_persist_unregister(fd), 0);
        }
}



TEST_F(PersistencyApiTest, test_hb_persist_encrypt_data) {
        int32_t fd;
        int32_t ret;
        hb_persist_meta_data *pdata;

	fd = hb_persist_register();
	EXPECT_GT(fd, 0);

	pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));
	memset(pdata, 0, sizeof(hb_persist_meta_data));
        pdata->cipher = 1;
        pdata->hash = 1;
        pdata->datalen = sizeof(encryptedkey);
        memcpy(pdata->payload, encryptedkey, pdata->datalen);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/encryptedkey1");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);

        ret = hb_persist_encrypt_data(0, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        ret = hb_persist_encrypt_data((int32_t)NULL, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        ret = hb_persist_encrypt_data(-1, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);
        ret = hb_persist_encrypt_data(fd-1, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        pdata->cipher = 20;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_UNSUPPORTALG);
        pdata->cipher = 0;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        pdata->cipher = -1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_UNSUPPORTALG);
        pdata->cipher = (uint32_t)NULL;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        pdata->cipher = 1;

        pdata->hash = 0;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HBST_STORE_ERR_ENCRYPT);
        pdata->hash = -1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_UNSUPPORTALG);
        pdata->hash = 20;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_UNSUPPORTALG);
        pdata->hash = (uint32_t)NULL;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HBST_STORE_ERR_ENCRYPT);
        pdata->hash = 1;

//     pdata->outbuf = NULL;
//     ret = hb_persist_encrypt_data(fd, pdata);
//     EXPECT_EQ(ret, 0);

//     pdata->outlen = 0;
//     ret = hb_persist_encrypt_data(fd, pdata);
//     EXPECT_EQ(ret, 0);
//     pdata->outlen = -1;
//     ret = hb_persist_encrypt_data(fd, pdata);
//     EXPECT_EQ(ret, 0);
//     pdata->outlen = NULL;
//     ret = hb_persist_encrypt_data(fd, pdata);
//     EXPECT_EQ(ret, 0);


        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        free(pdata->outbuf);
        pdata->outbuf = NULL;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        free(pdata->outbuf);
        pdata->outbuf = NULL;
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "storage_bak/secure/encryptedkey1_bak1111111");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_CHECKPATH);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/userdata/secure/encryptedkey1_bak1111111");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_CHECKPATH);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/encryptedkey1_bak");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/encryptedkey1");

        memset(pdata->payload, 0, sizeof(pdata->datalen));
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        memcpy(pdata->payload, encryptedkey, pdata->datalen);

        pdata->datalen = (uint32_t)NULL;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);
        pdata->datalen = 0;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);
        /* pdata->datalen = -1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);  */
        printf("sizeof(encryptedkey)+1");
        pdata->datalen = sizeof(encryptedkey)+1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        printf("sizeof(encryptedkey)-1");
        pdata->datalen = sizeof(encryptedkey)-1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        pdata->datalen = sizeof(encryptedkey);

        ret = hb_persist_encrypt_data(fd, NULL);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);

        pdata->secstore = 2;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HBST_STORE_ERR_FILEOPEN);
        pdata->secstore = -1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HBST_STORE_ERR_FILEOPEN);
        pdata->secstore = 0;

        EXPECT_EQ(hb_persist_unregister(fd), 0);

        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        pdata->keyselect = 1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        hb_key_meta_data* key_meta_data;
        int key_meta_data_len;
        register_need_key_store(&key_meta_data, &key_meta_data_len);
        hb_persist_meta_data *persistdata;
        persistdata = (hb_persist_meta_data *)malloc(sizeof(hb_persist_meta_data) +
                        key_meta_data_len);
        memset(persistdata, 0, sizeof(hb_persist_meta_data));
        persistdata->keyselect = 1;
        memcpy(persistdata->payload, key_meta_data, key_meta_data_len);
        persistdata->datalen = key_meta_data_len;
        free(key_meta_data);
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GT(fd, 0);

        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        free(pdata->outbuf);
        pdata->outbuf = NULL;
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/encryptedkey1");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        persistdata->keyselect = 0;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);

        EXPECT_EQ(hb_persist_unregister(fd), 0);

        persistdata->keyselect = 1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/encryptedkey1");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

#ifdef UBUNTU_IS_WORKING
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GT(fd, 0);
        ret = system("kill $(ps -aux | grep \"hb_st_server\" | grep -v \"grep\" | awk '{print $2}')");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);
        persistdata->keyselect = 0;
        sleep(10);
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GT(fd, 0);
        ret = system("kill $(ps -aux | grep \"hb_st_server\" | grep -v \"grep\" | awk '{print $2}')");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);
#endif

        free(pdata);
        free(persistdata);
}

TEST_F(PersistencyApiTest, test_hb_persist_decrypt_data) {
        int32_t fd;
        int32_t ret;
        hb_persist_meta_data *pdata;

        fd = hb_persist_register();
        EXPECT_GT(fd, 0);

        pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));
        memset(pdata, 0, sizeof(hb_persist_meta_data));
        pdata->cipher = 1;
        pdata->hash = 1;
        pdata->datalen = sizeof(encryptedkey);
        memcpy(pdata->payload, encryptedkey, pdata->datalen);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_decrypt_data");
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        // memcpy(pdata->payload, pdata->outbuf, pdata->outlen);

        printf("Test normal decrypt case .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        EXPECT_EQ(memcmp(encryptedkey, pdata->outbuf, pdata->outlen), 0);
        free(pdata->outbuf);
        printf("Test normal decrypt again .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        EXPECT_EQ(memcmp(encryptedkey, pdata->outbuf, pdata->outlen), 0);
        free(pdata->outbuf);

        printf("Test fd is NULL .....\n");
        ret = hb_persist_decrypt_data((int32_t)NULL, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        printf("Test fd is 0 .....\n");
        ret = hb_persist_decrypt_data(0, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        printf("Test fd is -1 .....\n");
        ret = hb_persist_decrypt_data(-1, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);
        printf("Test fd is fd-1 .....\n");
        ret = hb_persist_decrypt_data(fd-1, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        pdata->hash = 0;
        printf("Test hash is 0 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->hash = -1;
        printf("Test hash is -1 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->hash = 20;
        printf("Test hash is 20 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->hash = (uint32_t)NULL;
        printf("Test hash is NULL .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->hash = 1;

        pdata->cipher = 0;
        printf("Test cipher is 0 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->cipher = -1;
        printf("Test cipher is -1 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->cipher = 20;
        printf("Test cipher is 20 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->cipher = (uint32_t)NULL;
        printf("Test cipher is NULL .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->cipher = 1;

        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "");
        printf("Test path is \"\" .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_decrypt_data_bak");
        printf("Test path is /storage/secure/test_hb_persist_decrypt_data_bak .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "storage/secure/test_hb_persist_decrypt_data");
        printf("Test path is storage/secure/test_hb_persist_decrypt_data .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "secure/test_hb_persist_decrypt_data");
        printf("Test path is secure/test_hb_persist_decrypt_data .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);

        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "");
        pdata->datalen = sizeof(encryptedkey);
        memcpy(pdata->payload, encryptedkey, pdata->datalen);
        printf("Test decrypt plaintext .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);

        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);

        char *tmpbuf = (char *)pdata->outbuf;
        int tmplen = pdata->outlen;
        free(pdata);
        pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + tmplen);
        memset(pdata, 0, sizeof(hb_persist_meta_data));
        pdata->cipher = 1;
        pdata->hash = 1;
        pdata->datalen = tmplen;
        memcpy(pdata->payload, tmpbuf, pdata->datalen);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "");
        free(tmpbuf);

        pdata->datalen = tmplen + 1;
        printf("Test datalen is tmplen + 1 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->datalen = tmplen - 1;
        printf("Test datalen is tmplen - 1 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        pdata->datalen = 0;
        printf("Test datalen is 0 .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);
        // pdata->datalen = -1;
        // printf("Test datalen is -1 .....\n");
        // ret = hb_persist_decrypt_data(fd, pdata);
        // EXPECT_EQ(ret, 0);
        pdata->datalen = tmplen;
        printf("Test normal payload decrypt .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);

        memset(pdata->payload, 0, pdata->datalen);
        printf("Test decrypt plaintext .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);

        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_decrypt_data");

        // pdata->outbuf = NULL;
        // ret = hb_persist_decrypt_data(fd, pdata);
        // EXPECT_EQ(ret, 0);

        // pdata->outlen = 0;
        // ret = hb_persist_decrypt_data(fd, pdata);
        // EXPECT_EQ(ret, 0);
        // pdata->outlen = -1;
        // ret = hb_persist_decrypt_data(fd, pdata);
        // EXPECT_EQ(ret, 0);
        // pdata->outlen = NULL;
        // ret = hb_persist_decrypt_data(fd, pdata);
        // EXPECT_EQ(ret, 0);

        printf("Test persistdata is NULL .....\n");
        ret = hb_persist_decrypt_data(fd, NULL);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);

        if (pdata->outbuf) {
                free(pdata->outbuf);
        }
        else {
                EXPECT_NE(pdata->outbuf, (uint8_t *)NULL);
        }
        EXPECT_EQ(hb_persist_unregister(fd), 0);

        printf("Test decrypt after unregister .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        hb_key_meta_data* key_meta_data;
        int key_meta_data_len;
        register_need_key_store(&key_meta_data, &key_meta_data_len);
        hb_persist_meta_data *persistdata;
        persistdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) +
                        key_meta_data_len);
        memset(persistdata, 0, sizeof(hb_persist_meta_data));
        persistdata->keyselect = 1;
        memcpy(persistdata->payload, key_meta_data, key_meta_data_len);
        persistdata->datalen = key_meta_data_len;
        free(key_meta_data);
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GT(fd, 0);

        pdata->keyselect = 1;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        pdata->keyselect = 0;
        printf("Test default key to decrypt user key encrypted data .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(ret, 0);
        pdata->keyselect = 1;
        printf("Test user key to decrypt default key encrypted data .....\n");
        ret = hb_persist_decrypt_data(fd, pdata);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);
        hb_persist_unregister(fd);

        free(pdata);
        free(persistdata);
}



TEST_F(PersistencyApiTest, test_hb_persist_delete_data) {
        int32_t ret;
        int32_t fd = 0;
        int buflen;
        unsigned char *buffer = NULL;
        hb_persist_meta_data *pdata;

        pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));
        memset(pdata, 0, sizeof(hb_persist_meta_data));
        pdata->cipher = 1;
        pdata->hash = 1;
        pdata->datalen = sizeof(encryptedkey);
        memcpy(pdata->payload, encryptedkey, pdata->datalen);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_delete_data");
        ret = hb_persist_delete_data(fd,pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        fd = hb_persist_register();
        EXPECT_GT(fd, 0);

        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_delete_data");

        ret = hb_persist_encrypt_data(fd, pdata);

        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "secure/test_hb_persist_delete_data");
        ret = hb_persist_delete_data(fd,pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_DELETE);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_delete_data");
        ret = hb_persist_delete_data(fd,pdata->path);
        EXPECT_EQ(ret, 0);
        ret = hb_persist_delete_data(fd,pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_DELETE);

        ret = hb_persist_delete_data((int32_t)NULL,pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        ret = hb_persist_delete_data(-1,pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);

        ret = hb_persist_delete_data(fd,NULL);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);

        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_delete_data_bak");
        ret = hb_persist_delete_data(fd,pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_DELETE);

        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", FILE_NAME_84);
        ret = hb_persist_delete_data(fd,pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_DELETE);

        buflen = pdata->outlen;
        buffer = (unsigned char *)malloc(pdata->outlen);
        memcpy(buffer,pdata->outbuf, pdata->outlen);

        free(pdata->outbuf);
        free(pdata);

        pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + buflen);
        memset(pdata, 0, sizeof(hb_persist_meta_data));
        printf("start decrypt!\n");
        pdata->cipher = 1;
        pdata->hash = 1;
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_delete_data");
        ret = hb_persist_decrypt_data(fd, pdata);

        EXPECT_EQ(ret, HB_PERSIST_ERROR_LOAD);

        free(pdata->outbuf);
        ret = hb_persist_unregister(fd);
        EXPECT_EQ(ret, 0);

        ret = hb_persist_delete_data(fd, pdata->path);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);
        free(pdata);
        free(buffer);
}



TEST_F(PersistencyApiTest, test_hb_persist_unregister) {
        int32_t fd;
        int32_t ret;

        //直接注销
        fd = -1;
        ret = hb_persist_unregister(fd);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);

        fd = 1;
        ret = hb_persist_unregister(fd);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        //注册服务
        fd = hb_persist_register();
        EXPECT_GT(fd, 0);

        ret = hb_persist_unregister((int32_t)NULL);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        ret = hb_persist_unregister(fd+1);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        ret = hb_persist_unregister(0);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        ret = hb_persist_unregister(-1);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_PARAM);

        //正常注销
        ret = hb_persist_unregister(fd);
        EXPECT_EQ(ret, 0);

        ret = hb_persist_unregister(fd);
        EXPECT_EQ(ret, HB_PERSIST_ERROR_SEND);

        hb_key_meta_data* key_meta_data;
        int key_meta_data_len;
        register_need_key_store(&key_meta_data, &key_meta_data_len);
        hb_persist_meta_data *persistdata;
        persistdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) +
                        key_meta_data_len);
        memset(persistdata, 0, sizeof(hb_persist_meta_data));
        persistdata->keyselect = 1;
        memcpy(persistdata->payload, key_meta_data, key_meta_data_len);
        persistdata->datalen = key_meta_data_len;
        free(key_meta_data);
        fd = hb_persist_register_with_key(persistdata);
        EXPECT_GT(fd, 0);
        ret = hb_persist_unregister(fd);
        EXPECT_EQ(ret, 0);
        free(persistdata);
}



TEST_F(PersistencyApiTest, test_hb_persist_delete_data_full) {
        int32_t fd;
        int32_t ret;
        hb_persist_meta_data *pdata;

        pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));
        memset(pdata, 0, sizeof(hb_persist_meta_data));
        pdata->cipher = 1;
        pdata->hash = 1;
        pdata->datalen = sizeof(encryptedkey);
        memcpy(pdata->payload, encryptedkey, pdata->datalen);
        (void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", "/storage/secure/test_hb_persist_delete_data");

        fd = hb_persist_register();
        EXPECT_GT(fd, 0);

        for (int i = 0; i < 2; ++i) {
                pdata->secstore = i;
                ret = hb_persist_encrypt_data(fd, pdata);
                EXPECT_EQ(ret, HB_PERSIST_OK);
                EXPECT_EQ(hb_persist_delete_data_full(fd, "/storage/secure/test_hb_persist_delete_data", pdata), HB_PERSIST_OK);
                EXPECT_EQ(hb_persist_delete_data_full(-1, "/storage/secure/test_hb_persist_delete_data", pdata), HB_PERSIST_ERROR_PARAM);
                EXPECT_EQ(hb_persist_delete_data_full(fd, "", pdata), HB_PERSIST_ERROR_DELETE);
        }
        pdata->secstore = 0;
        ret = hb_persist_encrypt_data(fd, pdata);
        EXPECT_EQ(hb_persist_delete_data_full(fd, "/storage/secure/test_hb_persist_delete_data", NULL), HB_PERSIST_OK);

        hb_persist_unregister(fd);
        free(pdata);
}
