#include "hb_st_key_manager.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include <log.h>

#define KEY_LENGTH 16

static int store_key(const char *filepath) {
	char buffer[KEY_LENGTH];
	hb_key_meta_data *key_meta_data = NULL;
        FILE *fp = NULL;
	int64_t ret;

	fp = fopen(filepath, "r");
	if (fp == NULL) {
		ALOGE("Unknow filepath %s\n", filepath);
		return -1;
	}

	ret = fread(buffer, 1, KEY_LENGTH, fp);
	fclose(fp);
	if (ret == 0) {
		return -1;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + KEY_LENGTH);
	if (key_meta_data == NULL) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}

	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + KEY_LENGTH);

	key_meta_data->version	   = 0xbadbeef;
	key_meta_data->key_src	   = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0;
	key_meta_data->key_type    = TEE_TYPE_AES;
	key_meta_data->keysize	   = KEY_LENGTH * 8;
	key_meta_data->keydata_len = KEY_LENGTH;
	key_meta_data->digest_len  = 0;
	memcpy(key_meta_data->payload, buffer, KEY_LENGTH);

	ret = hb_st_key_store("/storage/secure/encrypt_file_key", key_meta_data);
	if (ret != 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		free(key_meta_data);
		return -1;
	}

	free(key_meta_data);

	return 0;
}

static int64_t import_key() {
	int64_t key_ser;

	key_ser = hb_st_key_import("/storage/secure/encrypt_file_key", NULL);
	if (key_ser < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}

	return key_ser;
}

int64_t import_keyfile(const char *filepath) {
	int64_t ret;
	int64_t key_ser;
	hb_key_meta_data meta_data = {0};

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		return ret;
	}

	ret = store_key(filepath);
	if (ret < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}

	ret = import_key();
	if (ret < 0) {
		ALOGE("%s %d\n\r", __func__, __LINE__);
		return -1;
	}
	key_ser = ret;

	hb_st_key_delete("/storage/secure/encrypt_file_key", &meta_data);

	hb_st_key_deinit();
	return key_ser;
}

int invalidate_key(key_serial_t keyid)
{
	int64_t ret;

	if (keyid < 0) {
		return 0;
	}

	ret = hb_st_key_invalidate(keyid);
	if (ret) {
		printf("invalidate key id %ld fail\n", keyid);
		return -1;
	}

	return ret;
}