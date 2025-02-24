#include "gtest/gtest.h"
#include "hb_st_persistency.h"
#include "hb_secure_storage_host.h"
#include "hb_st_key_manager.h"
#include "hb_key_manager.h"
#include "hb_secure_save.h"
#include <stdlib.h>

static size_t read_file_data(const char *filepath, char *buffer, size_t buflen)
{
	FILE *fp = NULL;
	size_t ret;

	fp = fopen(filepath, "r");
	EXPECT_NE(fp, (FILE *)NULL);
	if (fp == NULL) {
		printf("Unknow filepath %s\n", filepath);
		return 0;
	}
	ret = fread(buffer, 1, buflen, fp);
	fclose(fp);
	return ret;
}

TEST(SecureStorageService, RegisterUnregister)	//3878,3884,3885
{
	int32_t fd;
	int64_t ret;
	fd = hb_persist_register();
	EXPECT_GE(fd, 0);
	ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);
}

int64_t hb_st_write_read_delete(int32_t i, int keyindex, int hashindex, int storetype)
{
	int32_t fd;
	int64_t ret;
	int iret;
	char filepath[FILE_NAME_MAX_LEN];
	hb_persist_meta_data *pdata;
	int64_t retVal = 0;

	printf("--------------------start %s\n", __func__);
	printf("keyindex: %d\n\n", keyindex);

	fd = hb_persist_register();
	EXPECT_GE(fd, 0);
	if (fd < 0) {
		retVal = 1;
	}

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

	char map_file_path[][FILE_NAME_MAX_LEN] = {
		"/storage/secure/encryptedkey1",
		"/storage/secure/encryptedkey2",
		"/storage/secure/encryptedkey3",
		"/storage/secure/encryptedkey4",
		"/storage/secure/encryptedkey5",
	};

	memcpy(filepath, map_file_path[i], FILE_NAME_MAX_LEN);
	printf("filepath %s\n", filepath);

	pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));

	memset(pdata, 0, sizeof(hb_persist_meta_data));
	pdata->cipher = keyindex;
	pdata->hash = hashindex;
	pdata->datalen = sizeof(encryptedkey);
	pdata->secstore = storetype;
	memcpy(pdata->payload, encryptedkey, pdata->datalen);
	(void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
	ret = hb_persist_encrypt_data(fd, pdata);
	EXPECT_GE(ret, 0);
	if (ret < 0) {
		retVal = 1;
	}

	memset(pdata, 0, sizeof(hb_persist_meta_data));
	pdata->cipher = keyindex;
	pdata->hash = hashindex;
	pdata->secstore = storetype;
	(void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
	ret = hb_persist_decrypt_data(fd, pdata);
	EXPECT_GE(ret, 0);
	if (ret < 0) {
		retVal = 1;
	}
	iret = memcmp(encryptedkey, pdata->outbuf, pdata->outlen);
	EXPECT_EQ(iret, 0);
	if (iret != 0) {
		retVal = 1;
	}
	free(pdata->outbuf);

	ret = hb_persist_delete_data_full(fd, filepath, pdata);
	EXPECT_EQ(ret, 0);
	if (ret != 0) {
		retVal = 1;
	}

	ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);
	if (ret != HB_PERSIST_OK) {
		retVal = 1;
	}

	printf("--------------------finish %s\n", __func__);
	return retVal;
}

TEST(SecureStorageService, WriteReadDelete)	//3873,3871,3875
{
	for (int j = 0; j < 9; ++j)
		for (int k = 1; k < 2; ++k)
			hb_st_write_read_delete(0, j, k, 0);
}

TEST(SecureStorageService, WriteReadDeleteREEFS)	//3872,3874,3876
{
	for (int j = 0; j < 9; ++j)
		for (int k = 1; k < 2; ++k)
			hb_st_write_read_delete(0, j, k, 1);
}

TEST(SecureStorageService, UserkeyRegister)
{
	int32_t fd;
	int64_t ret;
	hb_persist_meta_data *persistdata;
	char *ser_pubkey_pub_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128";
	// char *ser_pubkey_pubsig_path = (char *)"/app/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig";
	char ser_pubkey_pub_data[2048] = {0};
	char ser_pubkey_pub_sig[2048] = {0};
	hb_key_meta_data *key_meta_data;

	size_t serpublen = 0;
	size_t serpubsiglen = 0;

	serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
	EXPECT_GT(serpublen, 0u);
	if (serpublen == 0) {
		return;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + serpublen + serpubsiglen);
	EXPECT_NE((int64_t)key_meta_data, NULL);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serpublen + serpubsiglen);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00000;
	key_meta_data->key_type    = TEE_TYPE_AES;
	key_meta_data->keysize	   = 128;
	key_meta_data->keydata_len = serpublen;
	key_meta_data->digest_len  = serpubsiglen;
	memcpy(key_meta_data->payload, ser_pubkey_pub_data, serpublen);
	memcpy(key_meta_data->payload + serpublen, ser_pubkey_pub_sig, serpubsiglen);

	persistdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + serpublen + serpubsiglen + sizeof(hb_key_meta_data));
	memset(persistdata, 0, sizeof(hb_persist_meta_data));
	persistdata->keyselect = 1;
	persistdata->datalen = serpublen + serpubsiglen + sizeof(hb_key_meta_data);
	memcpy(persistdata->payload, key_meta_data, serpublen + serpubsiglen + sizeof(hb_key_meta_data));

	fd = hb_persist_register_with_key(persistdata);
	EXPECT_GE(fd, 0);
	printf("fd %d", fd);
	ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);

	free(persistdata);
	free(key_meta_data);
}

TEST(SecureStorageService, ServiceReboot)	//3886
{
        int32_t ret;
	sleep(10);
	ret = system("kill $(ps -aux | grep \"hb_st_server\" | grep -v \"grep\" | awk '{print $2}')");
        EXPECT_EQ(ret, 0);
        sleep(10);
        ret = system("kill $(ps -aux | grep \"hb_st_server\" | grep -v \"grep\" | awk '{print $2}')");
        sleep(10);
        EXPECT_EQ(ret, 0);
}

TEST(SecureStorageService, ReadDefaultKeyStore)
{
        int64_t res;
        char filename[] = "/storage/secure/secure_persistency_aes128";
	uint32_t obj;

	res = hb_secstor_prepare_tee_session();
	EXPECT_EQ(res, TEEC_SUCCESS);

	res = hb_secstor_open(0, filename, strlen(filename),
				DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_SHARE_READ, &obj);
	EXPECT_EQ(res, TEEC_SUCCESS);
	res = hb_secstor_close(obj);
	EXPECT_EQ(res, TEEC_SUCCESS);

	hb_secstor_terminate_tee_session();
}

TEST(SecureStorageService, ImportDefaultKey)
{
        int64_t res;
        char filename[] = "/storage/secure/secure_persistency_aes128";
	int32_t keyid;
	uint8_t first_key[256];
	int64_t first_key_length;
	uint8_t second_key[256];
	int64_t second_key_length;

	printf("first search\n");
	keyid = hb_st_key_search(-4, "secure-key", filename, 0);
	printf("keyid %d\n", keyid);
	first_key_length = hb_st_skey_read(keyid, (char *)first_key, 256);
	printf("length %ld\n", first_key_length);
	EXPECT_GE(first_key_length, 0);
	hb_st_key_invalidate(keyid);

	sleep(10);
	res = system("kill $(ps -aux | grep \"hb_st_server\" | grep -v \"grep\" | awk '{print $2}')");
        EXPECT_EQ(res, 0);
	sleep(10);
	printf("second search\n");
	keyid = hb_st_key_search(-4, "secure-key", filename, 0);
	printf("keyid %d\n", keyid);
	second_key_length = hb_st_skey_read(keyid, (char *)second_key, 256);
	printf("length %ld\n", second_key_length);

	EXPECT_EQ(memcmp(first_key, second_key, first_key_length), 0);
}

TEST(SecureStorageService, Write)
{
	int32_t fd;
	int64_t ret;
	char filepath[FILE_NAME_MAX_LEN];
	hb_persist_meta_data *pdata;
	int j = 0;
	int keyindex,hashindex;

	fd = hb_persist_register();
	EXPECT_GE(fd, 0);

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

	char map_file_path[][FILE_NAME_MAX_LEN] = {
		"/storage/secure/encryptedkey1",
		"/storage/secure/encryptedkey2",
		"/storage/secure/encryptedkey3",
		"/storage/secure/encryptedkey4",
		"/storage/secure/encryptedkey5",
	};

	memcpy(filepath, map_file_path[j], FILE_NAME_MAX_LEN);
	keyindex = 0;
	hashindex = 1;

	pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));

	memset(pdata, 0, sizeof(hb_persist_meta_data));
	pdata->cipher = keyindex;
	pdata->hash = hashindex;
	pdata->datalen = sizeof(encryptedkey);
	memcpy(pdata->payload, encryptedkey, pdata->datalen);
	(void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
	ret = hb_persist_encrypt_data(fd, pdata);
	EXPECT_GE(ret, 0);

	ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);
}

TEST(SecureStorageService, Read)
{
	int32_t fd;
	int64_t ret;
	int iret;
	char filepath[FILE_NAME_MAX_LEN];
	hb_persist_meta_data *pdata;
	int j = 0;
	int keyindex,hashindex;

	fd = hb_persist_register();
	EXPECT_GE(fd, 0);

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

	char map_file_path[][FILE_NAME_MAX_LEN] = {
		"/storage/secure/encryptedkey1",
		"/storage/secure/encryptedkey2",
		"/storage/secure/encryptedkey3",
		"/storage/secure/encryptedkey4",
		"/storage/secure/encryptedkey5",
	};

	memcpy(filepath, map_file_path[j], FILE_NAME_MAX_LEN);
	keyindex = 0;
	hashindex = 1;

	pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));

	memset(pdata, 0, sizeof(hb_persist_meta_data));
	pdata->cipher = keyindex;
	pdata->hash = hashindex;
	(void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
	ret = hb_persist_decrypt_data(fd, pdata);
	EXPECT_GE(ret, 0);
	iret = memcmp(encryptedkey, pdata->outbuf, pdata->outlen);
	EXPECT_EQ(iret, 0);
	free(pdata->outbuf);

	ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);
}

TEST(SecureStorageService, Delete)	//3873,3871,3875
{
	int32_t fd;
	int64_t ret;
	char filepath[FILE_NAME_MAX_LEN];
	int j = 0;

	fd = hb_persist_register();
	EXPECT_GE(fd, 0);

	char map_file_path[][FILE_NAME_MAX_LEN] = {
		"/storage/secure/encryptedkey1",
		"/storage/secure/encryptedkey2",
		"/storage/secure/encryptedkey3",
		"/storage/secure/encryptedkey4",
		"/storage/secure/encryptedkey5",
	};

	memcpy(filepath, map_file_path[j], FILE_NAME_MAX_LEN);

	ret = hb_persist_delete_data(fd,filepath);
	EXPECT_EQ(ret, 0);

	ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);
}

TEST(SecureStorageService, MultiProgress)
{
	int32_t i;
	pid_t pid;
	int status;
	int64_t ret;

	for (i = 0; i < 4; ++i) {
		pid = fork();
		if (pid == 0) {
			break;
		}
	}
	if (pid == 0) {
		ret = hb_st_write_read_delete(i, 0, 1, 0);
		if (ret != 0) {
			exit(1);
		}
		else {
			exit(0);
		}
	}
	else {
		while(wait(&status) != -1) {
			EXPECT_EQ(status, 0);
		}
	}
}

void hb_st_encrypt_decrypt(int32_t i, int keyindex, int hashindex, int storetype)
{
	int32_t fd;
	int64_t ret;
	int iret;
	hb_persist_meta_data *pdata;
	char *tmpbuf;
	int32_t tmpbuflen;

	fd = hb_persist_register();
	EXPECT_GE(fd, 0);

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

	pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + sizeof(encryptedkey));

	memset(pdata, 0, sizeof(hb_persist_meta_data));
	pdata->cipher = keyindex;
	pdata->hash = hashindex;
	pdata->datalen = sizeof(encryptedkey);
	memcpy(pdata->payload, encryptedkey, pdata->datalen);
	ret = hb_persist_encrypt_data(fd, pdata);
	EXPECT_GE(ret, 0);

	tmpbuf = (char *)malloc(pdata->outlen);
	tmpbuflen = pdata->outlen;
	memcpy(tmpbuf, pdata->outbuf, pdata->outlen);
	free(pdata->outbuf);

	free(pdata);
	pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + tmpbuflen);
	memset(pdata, 0, sizeof(hb_persist_meta_data));
	pdata->cipher = keyindex;
	pdata->hash = hashindex;
	pdata->datalen = tmpbuflen;
	memcpy(pdata->payload, tmpbuf, pdata->datalen);
	ret = hb_persist_decrypt_data(fd, pdata);
	EXPECT_GE(ret, 0);
	iret = memcmp(encryptedkey, pdata->outbuf, pdata->outlen);
	EXPECT_EQ(iret, 0);
	free(pdata->outbuf);
	free(tmpbuf);
	free(pdata);

	ret = hb_persist_unregister(fd);
	EXPECT_EQ(ret, HB_PERSIST_OK);

}

TEST(SecureStorageService, EncryptDecrypt)	//3873,3871,3875
{
	for (int j = 0; j < 9; ++j)
		for (int k = 1; k < 3; ++k)
			hb_st_encrypt_decrypt(0, j, k, 0);
}
