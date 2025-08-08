/*
 * Horizon Robotics
 *
 * Copyright (C) 2022 Horizon Robotics Inc.
 * All rights reserved.
 * Author: 
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <errno.h>
#include <sys/un.h>
#include <sys/socket.h>
#include <pthread.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "hb_st_persistency.h"
#include "hb_st_key_manager.h"
#include <logging.h>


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

char aes128key[] = "1234567890123456";

/* 安全存储接口存储路径 */
char map_file_path[][128] = {
"/storage/secure/encryptedkey1",
"/storage/secure/encryptedkey2",
"/storage/secure/encryptedkey3",
"/storage/secure/encryptedkey4",
"/storage/secure/encryptedkey5",
};
#if 0
/* 不同进程同名文件能够被区分 */
static long hb_persist_filepath_add_pid(const char *filepath1, char *filepath2)
{
	int pathlen;
	int index;
	const char *filename;

	pathlen = strlen(filepath1);
	for (index = pathlen - 1; index > 0; index--) {
		if(filepath1[index] == '/') {
			break;
		}
	}

	if (index == 0 || index == (pathlen - 1)) {/*0 ：不含根目录下的文件*/
		printf("%s:%d path format error!\n", __func__, __LINE__);
		return HB_PERSIST_ERROR_PARAM;
	}

	filename = &filepath1[index+1];
	memcpy(filepath2, filepath1, index);/* 不含最后 '/'*/
	filepath2[index] = '\0';
	(void)snprintf(filepath2 + index, FILE_PATH_MAX_LEN - index, "/%d_%s", getpid(), filename);

	return HB_PERSIST_OK;
}
#endif
int main(int argc, char *argv[])
{
	int32_t fd;
	long  ret;
	int iret;
	int buflen = 0;
	unsigned char *buffer = NULL;
	char buf[512] = {0};
	char filepath[128];
	hb_persist_meta_data *pdata = NULL;
	hb_persist_meta_data *pdata_del;
	int autoflag = 0;
	int i = 0, loop_num = 0; 
	int j = 0;
	int keyindex,hashindex;
	int test_length = 0;
	uint8_t *source_data = encryptedkey;
	uint32_t source_data_len = sizeof(encryptedkey);
	int register_with_key = 0;
	int use_reefs = 0;

	if (argc >= 2) {
		autoflag = atoi(argv[1]);
	}
	if (argc >= 3) {
		loop_num = atoi(argv[2]);
	}
	if (argc >= 4) {
		test_length = atoi(argv[3]);
	}
	if (argc >= 5) {
		register_with_key = atoi(argv[4]);
	}
	if (argc >= 6) {
		use_reefs = atoi(argv[5]);
	}

	if (0 != test_length) {
		source_data = (uint8_t*)malloc(test_length);
		if (NULL == source_data) {
			printf("malloc failed!\n");
			return -1;
		}
		source_data_len = test_length;
        memset(source_data, 0, test_length);
	}

	memcpy(filepath, map_file_path[j], 128);
	//hb_persist_filepath_add_pid(map_file_path[j], filepath);
	if (register_with_key == 0) {
		//创建socket
		fd = hb_persist_register();
		if (fd < 0) {
			printf("socket error\n");
			return -1;
		}
	} else {
		int len;
		hb_persist_meta_data *persistdata;
		hb_key_meta_data *key_meta_data;

		len = strlen(aes128key);

		key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + len);
		if (key_meta_data == NULL) {
			printf("malloc failed!\n");
			return -1;
		}
		memset(key_meta_data, 0, sizeof(hb_key_meta_data) + len);

		key_meta_data->version	   = 0xbadbeef;
		key_meta_data->key_src	   = 0;
		key_meta_data->export_type = 0;
		key_meta_data->key_st_type = 0b00000;
		key_meta_data->key_type    = TEE_TYPE_AES;
		key_meta_data->keysize	   = 128;
		key_meta_data->keydata_len = len;
		key_meta_data->digest_len  = 0;
		memcpy(key_meta_data->payload, aes128key, len);

		persistdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + len + sizeof(hb_key_meta_data));
		if (persistdata == NULL) {
			free(key_meta_data);
			printf("malloc failed!\n");
			return -1;
		}
		memset(persistdata, 0, sizeof(hb_persist_meta_data));
		persistdata->keyselect = 1;
		persistdata->datalen = len + sizeof(hb_key_meta_data);
		memcpy(persistdata->payload, key_meta_data, len + sizeof(hb_key_meta_data));

		fd = hb_persist_register_with_key(persistdata);
		free(persistdata);
		free(key_meta_data);
		if (fd < 0) {
			printf("socket error\n");
			return -1;
		}
	}
	printf("create fd = %d\n",fd);

	if (autoflag == 0) {
		printf("    e -> exit\n");
		printf("    1 -> encrypt data(secstorage)\n");
		printf("    2 -> encrypt data\n");
		printf("    3 -> decrypt data(secstorage)\n");
		printf("    4 -> decrypt data\n");
		printf("    5 -> delete data\n");
	}
	pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + source_data_len);
	if (pdata == NULL) {
		printf("malloc failed!\n");
		return -1;
	}
	keyindex = 0;
	hashindex = 1;
	while (1) {

		printf("keyindex %d, hashindex %d\n", keyindex, hashindex);
		if (autoflag == 0)
			fgets(buf, sizeof(buf), stdin);
 		if(buf[0] == 'e') {
			break;
		}
		if(buf[0] == '1' || autoflag == 1) {
			/* 1. 安全存储接口，从buffer获取内容，加密后存储内部 */
			memset(pdata, 0, sizeof(hb_persist_meta_data));
			pdata->cipher = keyindex;
			pdata->hash = hashindex;
			if (register_with_key != 0)
				pdata->keyselect = 1;
			if (use_reefs != 0)
				pdata->secstore = 1;
			pdata->datalen = source_data_len;
			memcpy(pdata->payload, source_data, pdata->datalen);
			(void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
			ret = hb_persist_encrypt_data(fd, pdata);
			if (ret < 0) {
				printf("1 encrypt data error! %ld\n", ret);
				return -1;
			}
			printf("1 success!!!\n");
		}
		if(buf[0] == '2' || autoflag == 1 || autoflag == 2) {
			/*2. 纯加密接口，从buffer获取内容，加密后存储外部 */
			memset(pdata, 0, sizeof(hb_persist_meta_data));
			pdata->cipher = keyindex;
			pdata->hash = hashindex;
			if (register_with_key != 0)
				pdata->keyselect = 1;
			if (use_reefs != 0)
				pdata->secstore = 1;
			pdata->datalen = source_data_len;
			memcpy(pdata->payload, source_data, pdata->datalen);
			ret = hb_persist_encrypt_data(fd, pdata);
			if (ret < 0) {
				printf("2 encrypt data error! %ld\n", ret);
				return -1;
			}
			buflen = pdata->outlen;
			if (buffer != NULL)
				free(buffer);
			buffer = (unsigned char*)malloc(pdata->outlen);
			memcpy(buffer,pdata->outbuf, pdata->outlen);
			printf("2 success!!! datalen %d, outbuf %p, outlen %d\n", pdata->datalen, pdata->outbuf, pdata->outlen);
			free(pdata->outbuf);
		}
		if(buf[0] == '3' || autoflag == 1) {
			/*3. 安全导出接口，从文件（内部）获取内容，解密后输出 */
			memset(pdata, 0, sizeof(hb_persist_meta_data));
			pdata->cipher = keyindex;
			pdata->hash = hashindex;
			if (register_with_key != 0)
				pdata->keyselect = 1;
			if (use_reefs != 0)
				pdata->secstore = 1;
			(void)snprintf(pdata->path, FILE_NAME_MAX_LEN, "%s", filepath);
			ret = hb_persist_decrypt_data(fd, pdata);
			if (ret < 0) {
				printf("3 decrypt data error! %ld\n", ret);
				return -1;
			}
			iret = memcmp(source_data, pdata->outbuf, pdata->outlen);
			if (iret == 0)
				printf("3 success!!! outbuf %p, outlen %d %d\n", pdata->outbuf, pdata->outlen, iret);
			else
				printf("3 failed!!! outbuf %p, outlen %d %d\n", pdata->outbuf, pdata->outlen, iret);
			free(pdata->outbuf);
		}
		if(buf[0] == '4' || autoflag == 1 || autoflag == 2) {
			/*4. 纯解密接口，从buffer（外部）获取内容，解密后输出 */
			free(pdata);
			pdata = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data) + buflen);
			memset(pdata, 0, sizeof(hb_persist_meta_data));
			pdata->cipher = keyindex;
			pdata->hash = hashindex;
			pdata->datalen = buflen;
			if (register_with_key != 0)
				pdata->keyselect = 1;
			if (use_reefs != 0)
				pdata->secstore = 1;
			memcpy(pdata->payload, buffer, buflen);
			ret = hb_persist_decrypt_data(fd, pdata);
			if (ret < 0) {
				printf("4 decrypt data error! %ld\n", ret);
				return -1;
			}
			iret = memcmp(source_data, pdata->outbuf, pdata->outlen);
			if (iret == 0)
				printf("4 success!!! outbuf %p, outlen %d %d\n", pdata->outbuf, pdata->outlen, iret);
			else
				printf("4 failed!!! outbuf %p, outlen %d %d\n", pdata->outbuf, pdata->outlen, iret);
			free(pdata->outbuf);
			free(pdata);
			pdata = (hb_persist_meta_data *)malloc(sizeof(hb_persist_meta_data) + source_data_len);
		}
		if(buf[0] == '5' || autoflag == 1) {
			/*5. 安全存储删除接口，delete */
			if (use_reefs != 0) {
				pdata_del = (hb_persist_meta_data*)malloc(sizeof(hb_persist_meta_data));
				memset(pdata_del, 0, sizeof(hb_persist_meta_data));
				pdata_del->secstore = 1;
				ret = hb_persist_delete_data_full(fd,filepath, pdata_del);
				free(pdata_del);
			}
			else {
				ret = hb_persist_delete_data(fd,filepath);
			}
			if (ret == 0)
				printf("5 success!!! \n");
			else
				printf("5 failed!!! ret %ld\n", ret);
		}
		if (autoflag == 1)
		keyindex ++;
		if (keyindex > PERSIST_CIPHER_CTR_AES_256) {
			keyindex = 0;
			hashindex ++;
			if (hashindex > PERSIST_HASH_SHA512)
				hashindex = 1;
		}
		if(loop_num != 0) {
			if(i >= loop_num)
				break;
			i++;
		}

	}
	if (pdata != NULL)
		free(pdata);
	if (0 != test_length)
		free(source_data);
	if (buffer != NULL)
		free(buffer);
	hb_persist_unregister(fd);
	return 0;

}

