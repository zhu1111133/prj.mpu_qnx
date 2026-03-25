//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_st_server.c
 *
 * @NO{S21E05C01}
 * @ASIL{B}
 */

#include <errno.h>
#include <sys/un.h>
#include <sys/socket.h>
#include <pthread.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <unistd.h>
#include <signal.h>
#include <malloc.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>

#include "hb_st_key_manager.h"
#include "hb_st_persistency.h"
#include "hb_persist_list.h"
#include "hb_key_manager.h"

#include <log.h>

#ifdef __QNX__
#define STORAGE_SOCKET_PATH	"/userdata/tmp/storage_socket"	        /**< socket used file path */
#define USERINFO_FILE_PATH 	"/system/bin/userlist.txt"	                /**< accecpt user list */
#define USERKEYLIST_FILE_PATH "/userdata/optee/userkeylist"             /**< userkey list */
#define USERKEYLIST_TMP_FILE_PATH "/userdata/optee/userkeylist_tmp"     /**< userkey list */
#endif
#ifdef __linux__
#define STORAGE_SOCKET_PATH	"/opt/storage_socket" 	            /**< socket used file path */
#define USERINFO_FILE_PATH 	"/usr/bin/userlist.txt"	            /**< accecpt user list */
#define USERKEYLIST_FILE_PATH "/run/userkeylist"                /**< userkey list */
#define USERKEYLIST_TMP_FILE_PATH "/run/userkeylist_tmp"        /**< userkey list */
#endif
#define MAX_CONNECT 		36u		/**< max connect number */
#define HB_ST_INVALID_DATA 	0xffffffff
#define PAY_LOAD 		4096	/**< default key max length */
#define MAX_DATA_LENGTH		(0xffffffffLL)


#define INVALID_KEYID 0xffffffff
#define INVALID_DIGESTLEN 0xffffffff

static struct persist_list_head s_stPersistListHead;
static struct persist_list_head s_stUserPersitstListHead;

static pthread_mutex_t s_stUserPersitstListMutex;

/**
 * @enum hb_st_key_type_test
 * hb secure storage support key type
 */
typedef enum {
	PERSIST_CIPHER_AES128 = 0,	/**< key type is aes128 */
	PERSIST_CIPHER_AES192,		/**< key type is aes192 */
	PERSIST_CIPHER_AES256,		/**< key type is aes256 */
	PERSIST_CIPHER_BOTTOM		/**< show the number of key types support */
}hb_st_key_type_test;

/**
 * @struct persist_cipherinfo_t
 * @brief record server default key information
 * @NO{S21E05C01}
 */
typedef struct {
	char des[64];		/**< the key description */
	char cmd[64];		/**< the key store information */
	uint32_t keytype;	/**< the key type */
	uint32_t keysize;	/**< the key length */
	key_serial_t keyid;	/**< the key id */
} persist_cipherinfo_t;

/* 需调用hb_st_import_keyid 初始化keyid */
static persist_cipherinfo_t g_cipher_info_map[] = {
	{"/storage/secure/secure_persistency_aes128", "new 128 keytype=0xA0000010", (uint32_t)TEE_TYPE_AES, 128, (key_serial_t)INVALID_KEYID},
	{"/storage/secure/secure_persistency_aes192", "new 192 keytype=0xA0000010", (uint32_t)TEE_TYPE_AES, 192, (key_serial_t)INVALID_KEYID},
	{"/storage/secure/secure_persistency_aes256", "new 256 keytype=0xA0000010", (uint32_t)TEE_TYPE_AES, 256, (key_serial_t)INVALID_KEYID},
};

/**
 * @struct user_persist_cipherinfo_t
 * @brief record user import key information
 * @NO{S21E05C01}
 */
typedef struct {
	struct persist_list_head	node;	/**< the key node information */
	pid_t				pid;	/**< the user's pid in the key*/
	int32_t				keyid_inited;
	key_serial_t 			keyid;	/**< the key id */
	int32_t				counter;	/**< the user key inited times */
} user_persist_cipherinfo_t;

/**
 * @struct persist_userinfo_t
 * @brief user information
 * @NO{S21E05C01}
 */
typedef struct {
	struct persist_list_head	node;		/**< user information node*/
	uid_t				uid;		/**< user uid */
	gid_t				gid;		/**< user gid */
	char				name[64];	/**< user name */
} persist_userinfo_t;

/**
 * @NO{S21E05C01U}
 * @ASIL{B}
 * @brief read user info buffer
 * 
 * @param[in] buffer: read buffer
 * @param[in] buflen: read buffer length
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_read_buffer(char **buffer, int32_t *buflen)
{
	FILE *fp = NULL;
	int32_t ret;
	int32_t datalen;
	char *tmpbuf;

	fp = fopen(USERINFO_FILE_PATH, "r");
	if(fp == NULL) {
		ALOGE("%s:%d open file failed!\n", __func__, __LINE__);
		return -1;
	}
	// coverity[cert_err33_c_violation:SUPPRESS]
	fseek(fp, 0L, SEEK_END);
	errno = 0;
	datalen = (int32_t)ftell(fp);
	*buflen = datalen;
	if(datalen < 0) {
		ALOGE("%s:%d fseek error %d\n", __func__, __LINE__, datalen);
		// coverity[cert_err33_c_violation:SUPPRESS]
		fclose(fp);
		return -1;
	}
	// coverity[cert_err33_c_violation:SUPPRESS]
	fseek(fp, 0L, SEEK_SET);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	tmpbuf = malloc((size_t)datalen + 1u);
	if (tmpbuf == NULL) {
		ALOGE("%s:%d malloc error!\n", __func__, __LINE__);
		// coverity[cert_err33_c_violation:SUPPRESS]
		fclose(fp);
		return -1;
	}
	tmpbuf[datalen] = '\0';
	ret = (int32_t)fread(tmpbuf, 1, (size_t)datalen, fp);
	// coverity[cert_err33_c_violation:SUPPRESS]
	fclose(fp);
	if(ret < 0) {
		ALOGE("%s:%d read file failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(tmpbuf);
		return -1;
	}
	*buffer = tmpbuf;
	return 0;
}

/**
 * @NO{S21E05C01U}
 * @brief import userslist into server
 *
 * @data_updated s_stPersistListHead: userslist head
 *
 * @retval 0: get userslist success
 * @retval -1: userslist is empty
 * @retval -2: get userslist fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int64_t hb_st_import_userslist(void)
{
	char uidbuf[64] = {0};
	char gidbuf[64] = {0};
	persist_userinfo_t *puserinfo;
	uint32_t templen;
	char *buffer = NULL;
	int32_t buflen, i, start;
	int64_t status;/*-1 表示是空的表，-2 表示失败, 0 表示成功获取*/
	int64_t ret;

	init_list_head(&s_stPersistListHead);
	ret = hb_st_read_buffer(&buffer, &buflen);
	if (ret < 0)
		return ret;
	start = 0;
	status = 0;
	for(i = 0; i < buflen + 1; i++) {
		/*如果文件内容为空，直接退出*/
		if (buffer[i] == '\0') {
			status = 0;
			break;
		}
		/*保存uid信息*/
		if(buffer[i] == ',') {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			templen = i - start;
			if(templen >= 64  || templen == 0) {
				status = -2;
				break;
			}
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			memcpy(uidbuf, buffer + start, (size_t)templen);
			uidbuf[templen] = '\0';
			start = i + 1;
			continue;
		}
		/*保存gid信息*/
		if(buffer[i] == ':') {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			templen = i - start;
			if(templen >= 64  || templen == 0) {
				status = -2;
				break;
			}
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			memcpy(gidbuf, buffer + start, (size_t)templen);
			gidbuf[templen] = '\0';
			start = i + 1;
			continue;
		}
		/*保存name信息,向链表添加节点信息*/
		if(buffer[i] == ';') {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			templen = i - start;
			if(templen >= 64 || templen == 0) {
				status = -2;
				break;
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
			//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			puserinfo = malloc(sizeof(persist_userinfo_t));
			if(puserinfo == NULL) {
				ALOGE("%s:%d malloc error!\n", __func__, __LINE__);
				status = -2;
				break;
			}
			init_list_head(&puserinfo->node);
			// puserinfo->uid = (uid_t)atoi(uidbuf);
			// puserinfo->gid = (gid_t)atoi(gidbuf);
			// coverity[cert_err33_c_violation:SUPPRESS]
			sscanf(uidbuf, "%d", &puserinfo->uid);
			// coverity[cert_err33_c_violation:SUPPRESS]
			sscanf(gidbuf, "%d", &puserinfo->gid);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			memcpy(puserinfo->name, buffer + start, (size_t)templen);
			puserinfo->name[templen] = '\0';
			list_add(&puserinfo->node,&s_stPersistListHead);
			start = i + 1;
			continue;
		}
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(buffer);
	return status;
}

/**
 * @NO{S21E05C01U}
 * @brief import key and get keyid
 *
 * @data_read g_cipher_info_map: get the key description and save keyid
 *
 * @retval HB_PERSIST_OK: get keyid successful
 * @retval !=HB_PERSIST_OK: get keyid fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_import_keyid()
{
	int64_t ret;
	int64_t keyid;
	size_t payload_len = PAY_LOAD;
	char payload_buf[PAY_LOAD];
	hb_key_meta_data *key_meta_data;
	int32_t i;

	for(i = 0; i < (int32_t)PERSIST_CIPHER_BOTTOM; i++) {

		if (g_cipher_info_map[i].keyid != (key_serial_t)INVALID_KEYID)
			continue;

		/*先判断tee里是否存在密钥，如果存在，导出keyid并保存 */
		keyid = hb_st_key_search(-4, "secure-key", g_cipher_info_map[i].des, 0);
		printf("----------------keyid %ld %lx line %d\n", keyid, keyid, __LINE__);
		if (keyid <= 0) {
			/* 导入keyid即可，如果没有，生成，并导出，再存储 */
			/* 如果内存中不存在，则从介质导入 */
			keyid = hb_st_keydesc_import(g_cipher_info_map[i].des, NULL, g_cipher_info_map[i].des);
			printf("----------------keyid %ld %lx line %d\n", keyid, keyid, __LINE__);
			if (keyid < 0) {
				/*如果介质导入失败（介质中没有）生成密钥，再导出，再存储*/
				keyid = hb_st_key_add("secure-key", g_cipher_info_map[i].des, g_cipher_info_map[i].cmd, strlen(g_cipher_info_map[i].cmd), -4);
				printf("----------------keyid %ld %lx line %d\n", keyid, keyid, __LINE__);
				if(keyid < 0) {
					ALOGE("%s:%d add key failed! keyid %ld\n", __func__, __LINE__, keyid);
					return HB_PERSIST_ERROR_IMPORTKEY;
				}
					/* 导出密钥 */
				ret = hb_st_skey_read(keyid, payload_buf, PAY_LOAD);
				if(ret < 0 || ret > PAY_LOAD) {
					ALOGE("%s:%d read key failed! ret %ld\n", __func__, __LINE__, ret);
					return HB_PERSIST_ERROR_IMPORTKEY;
				}
				payload_len = (size_t)ret;

				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
				//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				key_meta_data = malloc(sizeof(hb_key_meta_data) + payload_len);
				if (key_meta_data == NULL) {
					ALOGE("%s:%d malloc space failed\n", __func__, __LINE__);
					return HB_PERSIST_ERROR_IMPORTKEY;
				}
				memset(key_meta_data, 0, sizeof(hb_key_meta_data) + payload_len);

				key_meta_data->version	   = 0xbadbeef;
				key_meta_data->key_src	   = 0;
				key_meta_data->export_type = 0;
				key_meta_data->key_st_type = 0b00001;/*设备kek加密，bit0 = 1*/
				key_meta_data->key_type    = g_cipher_info_map[i].keytype;
				key_meta_data->keysize	   = g_cipher_info_map[i].keysize;
				key_meta_data->keydata_len = (uint32_t)payload_len;
				key_meta_data->digest_len  = 0;
				key_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
				memcpy(key_meta_data->payload, (unsigned char *)payload_buf, payload_len);

				/* 存储 hb_st_key_store*/
				ALOGI("WARNING %s:%d attempt to update key files !!!\n", __func__, __LINE__);
				ret = hb_st_key_store(g_cipher_info_map[i].des, key_meta_data);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(key_meta_data);
				if (ret != HBST_OK) {
					ALOGE("%s:%d store key failed!\n", __func__, __LINE__);
					return ret;
				}
			}
		}
		/* 内存中建立keyid副本 */
		g_cipher_info_map[i].keyid = keyid;
		printf("----------------keyid %ld %lx---------------------\n", keyid, keyid);
	}
	return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01U}
 * @brief check name if in secure prefix
 *
 * @param[in] name: name need to check if in secure prefix
 *
 * @retval HB_PERSIST_OK: name is in secure prefix
 * @retval HB_PERSIST_ERROR_CHECKPATH: name isn't in secure prefix
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_check_name(const char *name)
{
	if(strncmp(name, DEFAULT_SECURE_PREFIX, strlen(DEFAULT_SECURE_PREFIX)))
		return HB_PERSIST_ERROR_CHECKPATH;
	else
		return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01U}
 * @brief get keyid by cipher type
 *
 * @param[in] ciphertype: using ciphertype
 *
 * @data_read g_cipher_info_map: map save relation between cipher and keyid
 *
 * @retval keyid: keyid used in cipher type
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_get_keyid(unsigned int ciphertype)
{
	int64_t keyid;

	// printf("g_cipher_info_map[PERSIST_CIPHER_AES128].keyid %lx\n", g_cipher_info_map[PERSIST_CIPHER_AES128].keyid);
	// printf("g_cipher_info_map[PERSIST_CIPHER_AES192].keyid %lx\n", g_cipher_info_map[PERSIST_CIPHER_AES192].keyid);
	// printf("g_cipher_info_map[PERSIST_CIPHER_AES256].keyid %lx\n", g_cipher_info_map[PERSIST_CIPHER_AES256].keyid);

	switch(ciphertype) {
		case (unsigned int)PERSIST_CIPHER_ECB_AES_128:
		case (unsigned int)PERSIST_CIPHER_CBC_AES_128:
		case (unsigned int)PERSIST_CIPHER_CTR_AES_128:
			keyid = g_cipher_info_map[PERSIST_CIPHER_AES128].keyid;
			break;
		case (unsigned int)PERSIST_CIPHER_ECB_AES_192:
		case (unsigned int)PERSIST_CIPHER_CBC_AES_192:
		case (unsigned int)PERSIST_CIPHER_CTR_AES_192:
			keyid = g_cipher_info_map[PERSIST_CIPHER_AES192].keyid;
			break;
		case (unsigned int)PERSIST_CIPHER_ECB_AES_256:
		case (unsigned int)PERSIST_CIPHER_CBC_AES_256:
		case (unsigned int)PERSIST_CIPHER_CTR_AES_256:
			keyid = g_cipher_info_map[PERSIST_CIPHER_AES256].keyid;
			break;
		default:
			keyid = (int64_t)INVALID_KEYID;
			break;
	}
	return keyid;
}

/**
 * @NO{S21E05C01U}
 * @brief get digest length by hash type
 *
 * @param[in] hashtype: using hash type
 *
 * @retval digestlen: digest length about given hash type
 * @callgraph
 * @callergraph
 * @design
 */
static unsigned int hb_get_digestlen(unsigned int hashtype)
{
	unsigned int digestlen;

	switch(hashtype) {
		case (unsigned int)PERSIST_HASH_SHA1:
			digestlen = 20;
			break;
		case (unsigned int)PERSIST_HASH_SHA256:
			digestlen = 32;
			break;
		case (unsigned int)PERSIST_HASH_SHA512:
			digestlen = 64;
			break;
		default:
			digestlen = INVALID_DIGESTLEN;
			break;
	}
	return digestlen;
}

/**
 * @NO{S21E05C01U}
 * @brief socket send data function
 *
 * @param[in] sockfd: client socket fd
 * @param[in] buf: socket send data
 * @param[in] len: socket send data lenthgu
 *
 * @data_updated s_stSendMutex: socket send control
 *
 * @retval HB_PERSIST_OK: socket send data success
 * @retval !=HB_PERSIST_OK: socket send data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_server_send_data(int32_t sockfd, void *buf, size_t len)
{
	ssize_t msg_cnt;
	ssize_t msg_trans = 0;
	ssize_t msg_needtrans = (ssize_t)len;
	static pthread_mutex_t s_stSendMutex;

	if (buf == NULL) {
		ALOGE("%s:%d sockfd:%d send buf is null, send fail\n", __func__, __LINE__, sockfd);
		return HB_PERSIST_ERROR_PARAM;
	}
	pthread_mutex_lock(&s_stSendMutex);
	while (msg_needtrans > 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		msg_cnt = send(sockfd, buf + msg_trans, (size_t)msg_needtrans, MSG_NOSIGNAL);
		if (msg_cnt <= 0) {
			break;
		}
		msg_needtrans -= msg_cnt;
		msg_trans += msg_cnt;
	}
	pthread_mutex_unlock(&s_stSendMutex);
	if (msg_trans != (ssize_t)len) {
		ALOGE("%s:%d sockfd:%d send data fail[%ld -> %ld] errno:%d\n", __func__, __LINE__, sockfd, len, msg_cnt, errno);
		return HB_PERSIST_ERROR_SEND;
	}
	return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01U}
 * @brief socket recv data function
 *
 * @param[in] sockfd: client socket fd
 * @param[in] buf: socket recv data
 * @param[in] len: socket recv data lenthgu
 *
 * @retval HB_PERSIST_OK: socket recv data success
 * @retval !=HB_PERSIST_OK: socket recv data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_server_recv_data(int32_t sockfd, unsigned char *buf, size_t len)
{
	ssize_t msg_cnt = 0;
	ssize_t msg_trans = 0;
	ssize_t msg_needtrans = (ssize_t)len;

	if (buf == NULL) {
		ALOGE("%s:%d sockfd:%d param error, recv fail\n", __func__, __LINE__, sockfd);
		return HB_PERSIST_ERROR_PARAM;
	}
	while (msg_needtrans > 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		msg_cnt = recv(sockfd, buf + msg_trans, (size_t)msg_needtrans, MSG_WAITALL);
		if (msg_cnt <= 0) {
			break;
		}
		msg_needtrans -= msg_cnt;
		msg_trans += msg_cnt;
	}
	if (msg_trans != (ssize_t)len) {
		if (msg_cnt <= 0) {
			ALOGE("%s:%d socketfd:%d client disconnect[%ld -> %ld] errno:%d\n", __func__, __LINE__, sockfd, sizeof(st_msg_t), msg_cnt, errno);
			return HB_PERSIST_ERROR_CONNECT;
		}
		ALOGE("%s:%d socketfd:%d recv data fail[%ld -> %ld] errno:%d\n", __func__, __LINE__, sockfd, len, msg_cnt, errno);
		return HB_PERSIST_ERROR_RECV;
	}
	return HB_PERSIST_OK;
}

// /**
//  * @NO{S21E05C01U}
//  * @brief calloc space for msg
//  *
//  * @retval client_msg: pointer to msg
//  * @retval NULL: calloc fail
//  * @callgraph
//  * @callergraph
//  * @design
//  */
// static st_msg_t *hb_st_alloc_msg(void)
// {
// 	st_msg_t  *client_msg;

// 	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
// 	client_msg = (st_msg_t *)calloc(1, sizeof(st_msg_t));
// 	if (client_msg == NULL) {
// 		ALOGE("%s:%d persist service alloc fail\n", __func__, __LINE__);
// 		return NULL;
// 	}

// 	return client_msg;
// }

/**
 * @NO{S21E05C01U}
 * @brief check user if in userslist
 *
 * @param[in] msg: server recive msg
 *
 * @data_read s_stPersistListHead: userslist head
 *
 * @retval true: user is in userslist
 * @retval false: user isn't in userslist
 * @callgraph
 * @callergraph
 * @design
 */
static bool hb_st_check_userinfo(st_msg_t *msg)
{
	struct persist_list_head *pos, *n;
	persist_userinfo_t *puserinfo;
	bool find = false;

	list_for_each_safe(pos, n, &s_stPersistListHead) {
		puserinfo = (persist_userinfo_t *)pos;
		if (puserinfo->uid == msg->uid && puserinfo->gid == msg->gid &&
		    strlen(puserinfo->name) == strlen(msg->username) &&
		    memcmp(puserinfo->name, msg->username, strlen(msg->username)) == 0) {
			find = true;
			break;
		}
	}
	return find;
}

static long hb_st_pid_register_count(st_msg_t *msg, user_persist_cipherinfo_t **userkeyinfoptr)
{
	user_persist_cipherinfo_t *userkeyinfo;
	struct persist_list_head *pos, *n;

	pthread_mutex_lock(&s_stUserPersitstListMutex);

	list_for_each_safe(pos, n, &s_stUserPersitstListHead) {
		userkeyinfo = (user_persist_cipherinfo_t *)pos;
		if (userkeyinfo->pid == msg->pid) {
			++userkeyinfo->counter;
			pthread_mutex_unlock(&s_stUserPersitstListMutex);
			*userkeyinfoptr = userkeyinfo;
			return HB_PERSIST_OK;
		}
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	userkeyinfo = malloc(sizeof(user_persist_cipherinfo_t));
	if (NULL == userkeyinfo) {
		ALOGE("%s:%d malloc failed \n", __func__, __LINE__);
		pthread_mutex_unlock(&s_stUserPersitstListMutex);
		return HBST_ERR_MALLOC;
	}
	userkeyinfo->pid = msg->pid;
	userkeyinfo->keyid = 0;
	userkeyinfo->keyid_inited = 0;
	userkeyinfo->counter = 1;
	list_add(&userkeyinfo->node, &s_stUserPersitstListHead);
	pthread_mutex_unlock(&s_stUserPersitstListMutex);
	*userkeyinfoptr = userkeyinfo;
	return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01U}
 * @brief get user keyid by the pid
 *
 * @param[in] pid: program id
 *
 * @data_read s_stUserPersitstListHead: user key list head
 *
 * @retval keyid: user import key id
 * @retval <0: can't find user
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_get_userkeyid(pid_t pid)
{
	user_persist_cipherinfo_t *userkeyinfo;
	struct persist_list_head *pos, *n;

	pthread_mutex_lock(&s_stUserPersitstListMutex);
	list_for_each_safe(pos, n, &s_stUserPersitstListHead) {
		userkeyinfo = (user_persist_cipherinfo_t *)pos;
		if (userkeyinfo->pid == pid) {
			if (userkeyinfo->keyid_inited == 0) {
				pthread_mutex_unlock(&s_stUserPersitstListMutex);
				return HB_PERSIST_ERROR_UID;
			} else {
				pthread_mutex_unlock(&s_stUserPersitstListMutex);
				return userkeyinfo->keyid;
			}
		}
	}
	pthread_mutex_unlock(&s_stUserPersitstListMutex);

	ALOGE("%s:%d UNKNOW PID \n", __func__, __LINE__);
	return HB_PERSIST_ERROR_UID;
}

/**
 * @NO{S21E05C01U}
 * @brief remove user keyid
 *
 * @param[in] pid: progress id
 *
 * @data_read s_stUserPersitstListHead: user key list head
 *
 * @retval HB_PERSIST_OK: remove user key id successful
 * @retval !=HB_PERSIST_OK: remove user key id fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int64_t hb_remove_userkeyid(pid_t pid)
{
	user_persist_cipherinfo_t *userkeyinfo;
	struct persist_list_head *pos, *n;
	key_serial_t keyid;
	FILE *fpin, *fpout;

	pthread_mutex_lock(&s_stUserPersitstListMutex);
	list_for_each_safe(pos, n, &s_stUserPersitstListHead) {
		userkeyinfo = (user_persist_cipherinfo_t *)pos;
		if (userkeyinfo->pid == pid) {
			if ((--userkeyinfo->counter) == 0) {
				list_del(pos);
				if (userkeyinfo->keyid_inited != 0) {
					fpin = fopen(USERKEYLIST_FILE_PATH, "r");
					if (fpin == NULL) {
						pthread_mutex_unlock(&s_stUserPersitstListMutex);
						return HB_PERSIST_ERROR_DELETE;
					}
					fpout = fopen(USERKEYLIST_TMP_FILE_PATH, "w");
					if (fpout == NULL) {
						// coverity[cert_err33_c_violation:SUPPRESS]
						fclose(fpin);
						pthread_mutex_unlock(&s_stUserPersitstListMutex);
						return HB_PERSIST_ERROR_DELETE;
					}
					while(fscanf(fpin, "%ld", &keyid) == 1) {
						if (keyid != userkeyinfo->keyid) {
							// coverity[cert_err33_c_violation:SUPPRESS]
							fprintf(fpout, "%ld ", keyid);
						}
					}
					// coverity[cert_err33_c_violation:SUPPRESS]
					fclose(fpin);
					// coverity[cert_err33_c_violation:SUPPRESS]
					fclose(fpout);
					if(rename(USERKEYLIST_TMP_FILE_PATH, USERKEYLIST_FILE_PATH) != 0) {
						ALOGE("rename failed\n");
						pthread_mutex_unlock(&s_stUserPersitstListMutex);
						return HB_PERSIST_ERROR_DELETE;
					}
					hb_st_key_invalidate(userkeyinfo->keyid);
				}
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(userkeyinfo);
			}
			pthread_mutex_unlock(&s_stUserPersitstListMutex);
			return HB_PERSIST_OK;
		}
	}
	pthread_mutex_unlock(&s_stUserPersitstListMutex);
	return HB_PERSIST_ERROR_DELETE;
}

/**
 * @NO{S21E05C01U}
 * @brief import user given key
 *
 * @param[in] msg: server recive msg
 * @param[in] st_sendmsg: server need to send msg
 *
 * @retval true: key import success
 * @retval false: key import fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static bool hb_st_connect_import_key(st_msg_t *msg, st_msg_t *st_sendmsg, user_persist_cipherinfo_t *userkeyinfoptr)
{
	int64_t keyid = -1;
	hb_key_meta_data *key_meta_data;
	int64_t ret;
	FILE *fp;

	fp = fopen(USERKEYLIST_FILE_PATH, "a");
	if (fp == NULL) {
		ALOGE("%s:%d open file failed\n", __func__, __LINE__);
		st_sendmsg->ret = HB_PERSIST_ERROR_IMPORTKEY;
		ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
		return false;
	}

	if (msg->filename[0] != '\0') {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		key_meta_data = malloc(sizeof(hb_key_meta_data));
		if (key_meta_data == NULL) {
			ALOGE("%s:%d malloc space failed\n", __func__, __LINE__);
			st_sendmsg->ret = HB_PERSIST_ERROR_IMPORTKEY;
			ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
			// coverity[cert_err33_c_violation:SUPPRESS]
			fclose(fp);
			return false;
		}
		memset(key_meta_data, 0, sizeof(hb_key_meta_data));
		key_meta_data->store_mode = (uint8_t)msg->secstore;
		ret = hb_st_key_info_read(msg->filename, key_meta_data);
		if (ret != HBST_OK || key_meta_data->key_type != (uint32_t)TEE_TYPE_AES) {
			st_sendmsg->ret = HB_PERSIST_WAIT_PAYLOAD;
		}
		else {
			keyid = hb_st_keydesc_import(msg->filename, key_meta_data, NULL);
		}
		if (keyid >= 0) {
			st_sendmsg->ret = HB_PERSIST_OK;
		} else if (msg->ret > 0 && msg->ret < MAX_DATA_LENGTH) {
			st_sendmsg->ret = HB_PERSIST_WAIT_PAYLOAD;
		} else {
			st_sendmsg->ret = HB_PERSIST_ERROR_IMPORTKEY;
			ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
			ALOGE("%s:%d recv msg failed send ret:%ld import ret: %ld\n",
				__func__, __LINE__, ret, keyid);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(key_meta_data);
			// coverity[cert_err33_c_violation:SUPPRESS]
			fclose(fp);
			return false;
		}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key_meta_data);
	} else {
		st_sendmsg->ret = HB_PERSIST_WAIT_PAYLOAD;
	}
	ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d recv msg failed \n", __func__, __LINE__);
		// coverity[cert_err33_c_violation:SUPPRESS]
		fclose(fp);
		return false;
	}
	if (st_sendmsg->ret == HB_PERSIST_WAIT_PAYLOAD) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		key_meta_data = malloc((size_t)msg->ret);
		if (key_meta_data == NULL) {
			ALOGE("%s:%d malloc space failed\n", __func__, __LINE__);
			st_sendmsg->ret = HB_PERSIST_ERROR_IMPORTKEY;
			ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
			// coverity[cert_err33_c_violation:SUPPRESS]
			fclose(fp);
			return false;
		}
		key_meta_data->key_type = 0;
		ret = hb_st_server_recv_data(msg->client_fd, (unsigned char *)key_meta_data, (size_t)msg->ret);
		if (ret != HB_PERSIST_OK) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(key_meta_data);
			ALOGE("%s:%d recv msg failed \n", __func__, __LINE__);
			// coverity[cert_err33_c_violation:SUPPRESS]
			fclose(fp);
			return false;
		}
		if (key_meta_data->key_type != (uint32_t)TEE_TYPE_AES) {
			st_sendmsg->ret = HB_PERSIST_ERROR_IMPORTKEY;
			ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(key_meta_data);
			// coverity[cert_err33_c_violation:SUPPRESS]
			fclose(fp);
			return false;
		}
		keyid = hb_st_keydesc_import(NULL, key_meta_data, NULL);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key_meta_data);
		if (keyid >= 0) {
			st_sendmsg->ret = HB_PERSIST_OK;
			ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
			if (ret != HB_PERSIST_OK) {
				ALOGE("%s:%d recv msg failed \n", __func__, __LINE__);
				// coverity[cert_err33_c_violation:SUPPRESS]
				fclose(fp);
				return false;
			}
		} else {
			st_sendmsg->ret = HB_PERSIST_ERROR_IMPORTKEY;
			ret = hb_st_server_send_data(msg->client_fd, st_sendmsg, sizeof(st_msg_t));
			// coverity[cert_err33_c_violation:SUPPRESS]
			fclose(fp);
			return false;
		}
	}
	fprintf(fp, "%ld ", keyid);
	// coverity[cert_err33_c_violation:SUPPRESS]
	fclose(fp);
	userkeyinfoptr->keyid = keyid;
	userkeyinfoptr->keyid_inited = 1;
	return true;
}

/**
 * @NO{S21E05C01U}
 * @brief check user if in userslist and import user given key
 *
 * @param[in] msg: server recive msg
 *
 * @retval true: user is in userslist and key import success
 * @retval false: user isn't in userslist or key import fail
 * @callgraph
 * @callergraph
 * @design
 */
static bool hb_st_connect_inner(st_msg_t *msg)
{
	st_msg_t st_sendmsg;
	st_msg_t *st_sendmsg_ptr = &st_sendmsg;
	int64_t ret;
	bool retVal = true;
	user_persist_cipherinfo_t *userkeyinfo;
	int32_t fd;
	pid_t userpid;

	fd = msg->client_fd;
	userpid = msg->pid;

	memcpy(st_sendmsg_ptr, msg, sizeof(st_msg_t));
	if (!hb_st_check_userinfo(msg)) {
		st_sendmsg_ptr->ret = HB_PERSIST_ERROR_AUTH;
		ret = hb_st_server_send_data(fd, st_sendmsg_ptr, sizeof(st_msg_t));
		ALOGE("%s:%d check userinfo failed send ret:%ld\n",
		      __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_setVal;
	}
	ret = hb_st_pid_register_count(msg, &userkeyinfo);
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d hb_st_pid_register_count failed \n", __func__, __LINE__);
		st_sendmsg_ptr->ret = HB_PERSIST_ERROR_IMPORTKEY;
		ret = hb_st_server_send_data(fd, st_sendmsg_ptr, sizeof(st_msg_t));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_setVal;
	}
	if (msg->keyselect == 0u) {
		st_sendmsg_ptr->ret = HB_PERSIST_OK;
		ret = hb_st_server_send_data(fd, st_sendmsg_ptr, sizeof(st_msg_t));
		if (ret != HB_PERSIST_OK) {
			ALOGE("%s:%d recv msg failed \n", __func__, __LINE__);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_removekeyid;
		}
	} else {
		pthread_mutex_lock(&s_stUserPersitstListMutex);
		if (userkeyinfo->keyid_inited == 0) {
			retVal = hb_st_connect_import_key(msg, st_sendmsg_ptr, userkeyinfo);
			if (retVal == false) {
				pthread_mutex_unlock(&s_stUserPersitstListMutex);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_removekeyid;
			}
		} else {
			st_sendmsg_ptr->ret = HB_PERSIST_OK;
			ret = hb_st_server_send_data(fd, st_sendmsg_ptr, sizeof(st_msg_t));
			if (ret != HB_PERSIST_OK) {
				ALOGE("%s:%d recv msg failed \n", __func__, __LINE__);
				pthread_mutex_unlock(&s_stUserPersitstListMutex);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_removekeyid;
			}
		}
		pthread_mutex_unlock(&s_stUserPersitstListMutex);
	}
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err_exit;
err_removekeyid:
	hb_remove_userkeyid(userpid);;
err_setVal:
	retVal = false;
err_exit:
	return retVal;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void hb_st_meta_data_fill_from_msg(hb_key_meta_data *meta_data,
					st_msg_t *msg, uint32_t buflen)
{
	memset(meta_data, 0, sizeof(hb_key_meta_data));
	meta_data->usergroup.uid = msg->uid;
	meta_data->keydata_len 	= buflen;
	if (msg->keyselect)
		meta_data->keyid = (uint32_t)hb_get_userkeyid(msg->pid);
	else
		meta_data->keyid = (uint32_t)hb_get_keyid(msg->cipher);
	meta_data->store_mode = (uint8_t)msg->secstore;
	meta_data->cipher = msg->cipher;
	meta_data->hash = msg->hash;
	meta_data->digest_len  = hb_get_digestlen(msg->hash);
}

/**
 * @NO{S21E05C01U}
 * @brief encrypt data or store data in trust space
 *
 * @param[in] msg: server recive msg
 *
 * @retval HB_PERSIST_OK: encrypt data or store data success
 * @retval !=HB_PERSIST_OK: encrypt data or store data fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int64_t hb_st_store_data_inner(st_msg_t *msg)
{
	hb_key_meta_data *meta_data;
	st_msg_t st_sendmsg;
	uint32_t buflen;
	hb_key_meta_data *buffer = NULL;
	size_t encryptlen;
	unsigned char *encryptbuf = NULL;
	int32_t fd;
	int64_t ret;
	int64_t retVal = HB_PERSIST_OK;
	char *msg_filename;

	fd = msg->client_fd;
	msg_filename = msg->filename;
	buflen = (unsigned int)msg->ret;
	if (buflen <= 0u || buflen > (uint32_t)MAX_DATA_LENGTH) {
		retVal = HB_PERSIST_ERROR_MALLOC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	buffer = malloc(sizeof(hb_key_meta_data) + buflen);
	if (buffer == NULL) {
		ALOGE("%s:%d malloc failed \n", __func__, __LINE__);
		retVal = HB_PERSIST_ERROR_MALLOC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	ret = hb_st_server_recv_data(fd, buffer->payload, buflen);
	if(ret < 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buffer);
		ALOGE("%s:%d recv msg failed \n", __func__, __LINE__);
		retVal = ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	meta_data = buffer;
	hb_st_meta_data_fill_from_msg(meta_data, msg, buflen);

	if((meta_data->keyid == INVALID_KEYID) || (meta_data->digest_len == INVALID_DIGESTLEN) || (meta_data->keyid == (uint32_t)HB_PERSIST_ERROR_UID)) {
		ret = HB_PERSIST_ERROR_UNSUPPORTALG;/* 不支持的算法 */
	} else {
		if (msg_filename[0] == '\0') {
			ret = hb_st_file_store(NULL, meta_data, &encryptbuf); /* 外部存储，加密数据导出 */
		} else {
			ret = hb_st_check_name(msg_filename);
			if (ret == HB_PERSIST_OK)
				ret = hb_st_file_store(msg_filename, meta_data, NULL);/* 内部存储，加密数据不导出 */
		}
	}
	if (ret < 0) {
		ALOGE("%s:%d store failed \n", __func__, __LINE__);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(buffer);
	meta_data = NULL;
	memcpy(&st_sendmsg, msg, sizeof(st_msg_t));
	st_sendmsg.ret = (int64_t)ret;/* 记录长度 */
	/* 2.返回执行结果 */
	ret = hb_st_server_send_data(fd, &st_sendmsg, sizeof(st_msg_t));
	if (ret < 0) {
		if (encryptbuf != NULL) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(encryptbuf);
		}
		ALOGE("%s:%d send msg failed \n", __func__, __LINE__);
		retVal = ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (st_sendmsg.ret < HBST_OK) {/* 操作失败了，在通知完客户端后，退出函数 */
		if (encryptbuf != NULL) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(encryptbuf);
		}
		ALOGE("%s:%d hb_st_key_store failed ret %lx %ld\n", __func__, __LINE__, st_sendmsg.ret, st_sendmsg.ret);
		if (st_sendmsg.ret == HB_PERSIST_ERROR_NOACCESS) {
			retVal = st_sendmsg.ret;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		else {
			retVal = HB_PERSIST_ERROR_STORE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}
	encryptlen = (size_t)st_sendmsg.ret;
	/* 3. 纯加密操作，返回加密数据 */
	if (msg_filename[0] == '\0') {
		ret = hb_st_server_send_data(fd, encryptbuf, encryptlen);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encryptbuf);
		if (ret < 0) {
			ALOGE("%s:%d send data failed \n", __func__, __LINE__);
			retVal = ret;
		}
	}
err_exit:
	return retVal;
}

static int64_t hb_st_load_data_inner_before_decrypt(int32_t fd, st_msg_t *msg, hb_key_meta_data **meta_data)
{
	uint32_t buflen;
	hb_key_meta_data *buffer;
	int64_t ret;
	char *msg_filename = msg->filename;
	int64_t retVal = HB_PERSIST_OK;
	if (msg_filename[0] == '\0') {
		if (msg->ret <= 0L || msg->ret > MAX_DATA_LENGTH) {
			retVal = HB_PERSIST_ERROR_MALLOC;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		buflen = (uint32_t)msg->ret;/* 纯解密操作 */
	}
	else {
		buflen = 0; /* 安全存储操作，数据解密导出 */
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	buffer = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + buflen);
	if (buffer == NULL) {
		ALOGE("%s:%d malloc failed \n", __func__, __LINE__);
		retVal = HB_PERSIST_ERROR_MALLOC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (buflen != 0u) {/* 填充payload数据 */
		ret = hb_st_server_recv_data(fd, (unsigned char *)(buffer->payload), buflen);
		if(ret < 0) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(buffer);
			ALOGE("%s:%d recv msg failed \n", __func__, __LINE__);
			retVal = ret;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}

	hb_st_meta_data_fill_from_msg(buffer, msg, buflen);
	*meta_data = buffer;
err_exit:
	return retVal;
}

static int64_t hb_st_load_data_inner_decrypt(st_msg_t *msg, hb_key_meta_data **buffer)
{
	char *msg_filename = msg->filename;
	hb_key_meta_data *meta_data = *buffer;
	int64_t ret;
	unsigned char *decryptbuf = NULL;

	if((meta_data->keyid == INVALID_KEYID) || (meta_data->digest_len == INVALID_DIGESTLEN) || (meta_data->keyid == (uint32_t)HB_PERSIST_ERROR_UID)) {
		ret = HB_PERSIST_ERROR_UNSUPPORTALG;/* 不支持的算法 */
	} else {
		if(msg_filename[0] == '\0') {
			ret = hb_st_file_load(NULL, meta_data, &decryptbuf);/* 纯解密操作 */
		} else {
			ret = hb_st_check_name(msg_filename);
			if (ret == HB_PERSIST_OK)
				ret = hb_st_file_load(msg_filename, meta_data, &decryptbuf);/* 安全存储操作，解密后导出 */
		}
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(meta_data);
	meta_data = (hb_key_meta_data *)decryptbuf;
	if (msg_filename[0] != '\0') {/* 纯加解密接口，不做用户权限认证 */
		/* -----验证用户权限------ */
		if ((ret == HBST_OK) && (meta_data->usergroup.uid != msg->uid)) {
			ret = HB_PERSIST_ERROR_NOACCESS;/* 这个错误码要和secure storage错误码区分开 */
		}
		/* -----验证用户权限------ */
	}
	*buffer = meta_data;
	return ret;
}

static int64_t hb_st_load_data_inner_after_decrypt(int32_t fd, st_msg_t *msg, hb_key_meta_data *meta_data, st_msg_t *st_sendmsg, int64_t ret)
{
	int64_t tmpret;
	int64_t retVal = HB_PERSIST_OK;

	memcpy(st_sendmsg, msg, sizeof(st_msg_t));

	if(ret < HBST_OK)
		tmpret = ret;
	else
		tmpret = (int64_t)meta_data->keydata_len;/* 只返回元数据 */

	st_sendmsg->ret = tmpret;
	ret = hb_st_server_send_data(fd, st_sendmsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d send msg failed \n", __func__, __LINE__);
		retVal = ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if(tmpret < HBST_OK) {
		ALOGE("%s:%d hb_st_key_info_read failed \n", __func__, __LINE__);
		if (tmpret == HB_PERSIST_ERROR_NOACCESS) {
			retVal = HB_PERSIST_ERROR_NOACCESS;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		else {
			retVal = HB_PERSIST_ERROR_LOAD;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}

	ret = hb_st_server_send_data(fd, meta_data->payload, meta_data->keydata_len);
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d send data failed \n", __func__, __LINE__);
		retVal = ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
err_exit:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(meta_data);
	return retVal;
}

/* 暂时为支持密钥文件头信息读取 */
/**
 * @NO{S21E05C01U}
 * @brief decrypt data or load data in trust space
 *
 * @param[in] msg: server recive msg
 *
 * @retval HB_PERSIST_OK: decrypt data or load data success
 * @retval !=HB_PERSIST_OK: decrypt data or load data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_load_data_inner(st_msg_t *msg)
{
	hb_key_meta_data *meta_data = NULL;
	st_msg_t st_sendmsg;
	int32_t fd;
	int64_t ret;

	fd = msg->client_fd;

	ret = hb_st_load_data_inner_before_decrypt(fd, msg, &meta_data);
	if (ret != HBST_OK) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = hb_st_load_data_inner_decrypt(msg, &meta_data);

    //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	ret = hb_st_load_data_inner_after_decrypt(fd, msg, meta_data, &st_sendmsg, ret);
err_exit:
	return ret;
}

/**
 * @NO{S21E05C01U}
 * @brief delete data in trust space
 *
 * @param[in] msg: server recive msg
 *
 * @retval HB_PERSIST_OK: delete data success
 * @retval !=HB_PERSIST_OK: delete data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_delete_data_inner(st_msg_t *msg)
{
	int64_t ret;
	hb_key_meta_data meta_data = {0};

	ret = hb_st_check_name(msg->filename);
	if (ret == HB_PERSIST_OK) {
		meta_data.store_mode = (uint8_t)msg->secstore;
		ret = hb_st_data_delete(msg->filename, &meta_data);
	}
	msg->ret = ret;
	ret = hb_st_server_send_data(msg->client_fd, msg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d send msg failed \n", __func__, __LINE__);
		return ret;
	}
	if(msg->ret < HBST_OK) {
		ALOGE("%s:%d hb_st_delete_data failed \n", __func__, __LINE__);
		return HB_PERSIST_ERROR_DELETE;
	}
	return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01U}
 * @brief msg cmd swich
 *
 * @param[in] msg: server recive msg
 *
 * @return None
 * @callgraph
 * @callergraph
 * @design
 */
static void hb_st_msg_handle(st_msg_t *msg)
{
	switch(msg->cmd) {
		case (uint32_t)HB_PERSIST_CMD_STORE:
			(void)hb_st_store_data_inner(msg);
			break;
		case (uint32_t)HB_PERSIST_CMD_LOAD:
			(void)hb_st_load_data_inner(msg);
			break;
		case (uint32_t)HB_PERSIST_CMD_DELETE:
			(void)hb_st_delete_data_inner(msg);
			break;
		default:
			ALOGE("%s:%d unknow persistency cmd\n", __func__, __LINE__);
	}
}

/**
 * @NO{S21E05C01U}
 * @brief server receive and handle msg
 *
 * @param[in] arg: client fd
 *
 * @data_updated s_ClientId: client id list
 *
 * @retval NULL
 * @callgraph
 * @callergraph
 * @design
 */
static void *hb_st_client_handle_thread(void *arg)
{
	int32_t client_fd;
	int32_t client_id = -1;
	int64_t ret = 0;
	uint32_t i;
	st_msg_t client_msg = {0};
	static int32_t s_ClientId[MAX_CONNECT] = {0};
	static pthread_mutex_t s_stClientMutex;
	// st_msg_t *client_msg;

	if (arg == NULL) {
		ALOGE("%s:%d client thread input is null, client thread create fail\n", __func__, __LINE__);
		pthread_exit(NULL);
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	client_fd = *(int32_t *)arg;
	pthread_mutex_lock(&s_stClientMutex);
	for (i = 0; i < MAX_CONNECT; i++) {
		if (s_ClientId[i] == 0) {
			client_id = (int32_t)i;
			s_ClientId[i] = (int32_t)HB_ST_INVALID_DATA;
			break;
		}
	}
	pthread_mutex_unlock(&s_stClientMutex);
	if (client_id < 0) {
		ALOGE("%s:%d get client fd:%d id:%d fail\n", __func__, __LINE__, client_fd, client_id);
		close(client_fd);
		pthread_exit(NULL);
	}

	// client_msg = hb_st_alloc_msg();
	// if (client_msg == NULL) {
	// 	ALOGE("%s:%d storage service alloc msg fail\n", __func__, __LINE__);
	// 	close(client_fd);
	// 	pthread_exit(NULL);
	// }
	/* 消息处理 */
	while (1) {
		ret = hb_st_server_recv_data(client_fd, (unsigned char *)&client_msg, sizeof(st_msg_t));
		if (ret == HB_PERSIST_ERROR_RECV) {
			ALOGE("%s:%d client %d recv msg fail\n", __func__, __LINE__, client_fd);
			continue;
		}
		if (ret == HB_PERSIST_ERROR_CONNECT) {
			break;
		}
		client_msg.client_fd = client_fd;
		client_msg.client_id = client_id;
		if (client_msg.cmd == (uint32_t)HB_PERSIST_CMD_CONNECT) {	// connect
            //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			if (hb_st_connect_inner(&client_msg)) 
				continue;
			else
				break;
		}
		if (client_msg.cmd == (uint32_t)HB_PERSIST_CMD_DCONNECT) {	// disconnect
			break;
		}
		hb_st_msg_handle(&client_msg);	/* 处理消息 */
	}
	ALOGI("%s:%d client pid:%d client fd:%d id:%d exit\n", __func__, __LINE__, client_msg.pid, client_fd, client_id); /*PRQA S 1036, 1035, 4423*/
	hb_remove_userkeyid(client_msg.pid);
	if (client_id >= 0) {
		pthread_mutex_lock(&s_stClientMutex);
		s_ClientId[client_id] = 0;
		pthread_mutex_unlock(&s_stClientMutex);
	}
	close(client_fd);
	pthread_exit(NULL);
}

inline static int64_t hb_st_socket_init(int32_t *server_fd)
{
	struct sockaddr_un serv_addr;
	int64_t ret;

	//创建socket
	*server_fd = socket(AF_LOCAL, (int)SOCK_STREAM, 0);
	if (*server_fd < 0) {
		ALOGE("%s:%d create socket fail\n", __func__, __LINE__);
		return -1;
	}

	unlink(STORAGE_SOCKET_PATH);

	//初始化server信息
	serv_addr.sun_family = AF_LOCAL;
	strcpy(serv_addr.sun_path, STORAGE_SOCKET_PATH);

	//绑定
	ret = bind(*server_fd, (struct sockaddr *)&serv_addr, (socklen_t)sizeof(serv_addr));
	if (ret < 0) {
		ALOGE("%s:%d bind error\n", __func__, __LINE__);
		close(*server_fd);
		return -1;
	}
	(void)chmod(STORAGE_SOCKET_PATH, 0777);
	//设置监听，设置能够同时和服务端连接的客户端数量
	ret = listen(*server_fd, (int)MAX_CONNECT);
	if (ret < 0) {
		ALOGE("%s:%d listen error\n", __func__, __LINE__);
		close(*server_fd);
		return -1;
	}
	return 0;
}

inline static int64_t hb_st_free_userkey()
{
	FILE *fp;
	key_serial_t keyid;
	int32_t ret;

	pthread_mutex_lock(&s_stUserPersitstListMutex);
	fp = fopen(USERKEYLIST_FILE_PATH, "r");
	if (fp == NULL) {
		pthread_mutex_unlock(&s_stUserPersitstListMutex);
		return HB_PERSIST_OK;
	}
	while(fscanf(fp, "%ld", &keyid) == 1) {
		hb_st_key_invalidate(keyid);
	}
	// coverity[cert_err33_c_violation:SUPPRESS]
	fclose(fp);
	ret = remove(USERKEYLIST_FILE_PATH);
	pthread_mutex_unlock(&s_stUserPersitstListMutex);
	if (ret != 0) {
		return -1;
	}
	return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01U}
 * @brief main init function
 *
 * @param[in] server_fd: using server fd
 *
 * @data_updated s_stUserPersitstListHead: user key list head
 *
 * @retval 0: server exit normally
 * @retval !=0: server exit error
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_server_init(int32_t *server_fd)
{
	int64_t ret, ret2;

	printf("------------------start init hb_st_server----------------\n");

	ret = hb_st_key_init(NULL,NULL);
	if (ret != 0) {
		ALOGE("%s:%d hb_st_key_init fail ret %ld\n", __func__, __LINE__, ret);
		return -1;
	}
	//创建支持列表
	ret = hb_st_import_userslist();
	if (ret != 0) {
		ALOGE("%s:%d Import supprot users information fail\n", __func__, __LINE__);
		return ret;
	}
	//创建用户key列表
	init_list_head(&s_stUserPersitstListHead);
	//创建算法对应密钥
	ret2 = hb_st_import_keyid();
	if (ret2 != 0) {
		ALOGE("%s:%d Import keyid fail ret %ld\n", __func__, __LINE__, ret2);
		return -1;
	}
	ret2 = hb_st_socket_init(server_fd);
	if (ret2 != 0) {
		ALOGE("%s:%d bad socket %ld\n", __func__, __LINE__, ret2);
		return -1;
	}
	ret2 = hb_st_free_userkey();
	if (ret2 != 0) {
		ALOGE("%s:%d free old key failed %ld\n", __func__, __LINE__, ret2);
		return -1;
	}
	return 0;
}

/**
 * @NO{S21E05C01U}
 * @brief main init function
 *
 * @param[in] server_fd: using server fd
 *
 * @data_updated s_stUserPersitstListHead: user key list head
 *
 * @retval 0: server exit normally
 * @retval !=0: server exit error
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
static void hb_st_server_deinit(int32_t server_fd)
{
	/* 逻辑上不会走到这 */
	close(server_fd);
	hb_st_key_deinit();
	/* 判断是否所有线程都已经退出，后面处理deinit */
}
#endif

/**
 * @NO{S21E05C01U}
 * @brief server main function, init server and listen client
 *
 * @param[in] argc: arg number
 * @param[in] argv: arg vector
 *
 * @data_updated s_stUserPersitstListHead: user key list head
 *
 * @retval 0: server exit normally
 * @retval !=0: server exit error
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_04
int main(int argc, char *argv[])
{
	int32_t server_fd;
	int64_t ret;
	uint32_t i = 0;
	static int32_t s_Clientfd[MAX_CONNECT] = {0};

	ret = hb_st_server_init(&server_fd);
	if (ret < 0) {
		ALOGE("%s:%d inited fail\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	while (1) {
		int32_t client_fd;
		struct sockaddr_un client_addr;
		socklen_t client_len;
		pthread_t client_pid;
		//等待客户端连接
		client_len = (socklen_t)sizeof(struct sockaddr_un);
		client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
		if (client_fd < 0) {
			ALOGE("%s:%d accept fail %d errno %d\n", __func__, __LINE__, client_fd, errno);
			continue;
		}
		ALOGI("%s:%d accept fd = %d\n", __func__, __LINE__, client_fd);
		i++;
		if (i >= MAX_CONNECT)
			i = 0;
		s_Clientfd[i] = client_fd;
		ret = pthread_create(&client_pid, NULL, hb_st_client_handle_thread, (void *)&s_Clientfd[i]);
		if (ret < 0) {
			ALOGE("%s:%d pthread create fail\n", __func__, __LINE__);
			close(client_fd);
			continue;
		}
		ret = pthread_detach(client_pid);
		if (ret != 0) {
			ALOGE("%s:%d pthread detach fail %ld\n", __func__, __LINE__, ret); 
		}
	}
err_exit:
	// hb_st_server_deinit(server_fd);
	return (int)ret;
}
