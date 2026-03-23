//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_st_persistency.c
 *
 * @NO{S21E05C01}
 * @ASIL{B}
 */

#include <string.h>
#include <errno.h>
#include <sys/un.h>
#include <sys/socket.h>
#include <pthread.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <logging.h>
#include <pwd.h>

#include "hb_st_persistency.h"

#ifdef __QNX__
#define STORAGE_SOCKET_PATH "/userdata/tmp/storage_socket"	/**< socket used file path */
#endif
#ifdef __linux__
#define STORAGE_SOCKET_PATH "/opt/storage_socket"	            /**< socket used file path */
#endif
#define MAX_DATA_LENGTH		(0xffffffffLL)

/**
 * @NO{S21E05C01U}
 * @brief use socket to send data
 *
 * @param[in] sockfd: socket fd
 * @param[in] buf: data need to send
 * @param[in] len: length of data need to send
 *
 * @retval HB_PERSIST_OK: data send success
 * @retval !=HB_PERSIST_OK: data send fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_send_data(int32_t sockfd, unsigned char *buf, size_t len)
{
	ssize_t msg_cnt;
	ssize_t msg_trans = 0;
	ssize_t msg_needtrans = (ssize_t)len;
	int64_t ret = HB_PERSIST_OK;

	if (buf == NULL) {
		ALOGE("%s:%d sockfd:%d send buf is null, send fail\n", __func__, __LINE__, sockfd);
		ret = HB_PERSIST_ERROR_SEND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	while (msg_needtrans > 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		msg_cnt = send(sockfd, buf + msg_trans, (size_t)msg_needtrans, MSG_NOSIGNAL);
		if (msg_cnt <= 0) {
			break;
		}
		msg_needtrans -= msg_cnt;
		msg_trans += msg_cnt;
	}
	if (msg_trans != (ssize_t)len) {
		ALOGE("%s:%d sockfd:%d send data fail[%ld -> %ld] last count: %ld errno:%d\n", __func__, __LINE__, sockfd, len, msg_trans, msg_cnt, errno);
		ret = HB_PERSIST_ERROR_SEND;
	}

err_exit:
	return ret;
}

/**
 * @NO{S21E05C01U}
 * @brief use socket to recv data
 *
 * @param[in] sockfd: socket fd
 * @param[out] buf: data need to recv
 * @param[in] len: length of data need to recv
 *
 * @retval HB_PERSIST_OK: data recv success
 * @retval !=HB_PERSIST_OK: data recv fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_recv_data(int32_t sockfd, unsigned char *buf, size_t len)
{
	ssize_t msg_cnt;
	ssize_t msg_trans = 0;
	ssize_t msg_needtrans = (ssize_t)len;
	int64_t retVal = HB_PERSIST_OK;

	if (buf == NULL) {
		ALOGE("%s:%d sockfd:%d recv buf is null, recv fail\n", __func__, __LINE__, sockfd);
		retVal = HB_PERSIST_ERROR_RECV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	while (msg_needtrans > 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		msg_cnt = recv(sockfd, buf + msg_trans, (size_t)msg_needtrans, 0);
		if (msg_cnt <= 0) {
			break;
		}
		msg_needtrans -= msg_cnt;
		msg_trans += msg_cnt;
	}
	if (msg_trans != (ssize_t)len) {
		if (msg_cnt <= 0) {
			ALOGE("%s:%d socketfd:%d client disconnect[%ld -> %ld] last count: %ld errno:%d\n", __func__, __LINE__, sockfd, sizeof(st_msg_t), msg_trans, msg_cnt, errno);
			retVal = HB_PERSIST_ERROR_CONNECT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		ALOGE("%s:%d sockfd:%d recv data fail[%ld -> %ld] last count: %ld errno:%d\n", __func__, __LINE__, sockfd, len, msg_trans, msg_cnt, errno);
		retVal = HB_PERSIST_ERROR_RECV;
	}
err_exit:
	return retVal;
}

/* 文件名增加uid信息，做到用户数据隔离 */
/**
 * @NO{S21E05C01U}
 * @brief add uid into persist file name
 *
 * @param[in] filesrcname: source file name
 * @param[out] filedstname: dst file name
 *
 * @retval HB_PERSIST_OK: name add success
 * @retval !=HB_PERSIST_OK: name add fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_persist_filename_add_uid(const char *filesrcname, char *filedstname)
{
	int64_t ret;

	ret = snprintf(filedstname, FILE_NAME_MAX_LEN, "%s_%d", filesrcname, getuid());
	if (ret >= FILE_NAME_USABLE_MAX_LEN)
		return HB_PERSIST_ERROR_PARAM;

	return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01I}
 * @brief register user in secure storage 注册用户与进程到secure storage服务中
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval fd: opened connect fd to server 注册成功返回fd
 * @retval !=fd: register fail 注册失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_persist_register(void)
{
	return hb_persist_register_with_key(NULL);
}

/* 所有接口保证进程间互斥 */
/**
 * @NO{S21E05C01I}
 * @brief register user in secure storage 注册用户与进程到secure storage服务中
 *
 * @param[in] persistdata: user key information 注册使用的用户key信息
 *
 * @compatibility HW: J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval fd: opened connect fd to server 注册成功返回fd
 * @retval !=fd: register fail 注册失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_persist_register_with_key(hb_persist_meta_data *persistdata)
{
	int32_t fd;
	int64_t ret;
	struct sockaddr_un serv;
	st_msg_t smsg;
	struct passwd *pw;
	int32_t len;

	smsg.uid = getuid();
	pw = getpwuid(smsg.uid);
	if (pw == NULL) {
		ALOGE("%s:%d getpw error\n", __func__, __LINE__);
		return HB_PERSIST_ERROR_MALLOC;
	}

	/* 建立权限管理链表 */
	//创建socket
	fd = socket(AF_LOCAL, (int)SOCK_STREAM, 0);
	if (fd < 0) {
		ALOGE("%s:%d socket error!\n", __func__, __LINE__);
		return HB_PERSIST_ERROR_SOCKET;
	}

	//初始化server信息
	serv.sun_family = AF_LOCAL;
	strcpy(serv.sun_path, STORAGE_SOCKET_PATH);
	//连接
	ret = connect(fd, (struct sockaddr *)&serv, (socklen_t)sizeof(serv));
	if (ret < 0) {
		close(fd);
		ALOGE("%s:%d connect error!\n", __func__, __LINE__);
		return HB_PERSIST_ERROR_CONNECT;
	}
	memset(&smsg, 0, sizeof(st_msg_t));
	smsg.pid = getpid();
	smsg.uid = getuid();
	smsg.gid = getgid();
	if (strlen(pw->pw_name) > sizeof(smsg.username)) {
		close(fd);
		ALOGE("%s:%d username is too long\n", __func__, __LINE__);
		return HB_PERSIST_ERROR_PARAM;
	}
	memcpy(smsg.username, pw->pw_name, strlen(pw->pw_name));
	smsg.client_fd = fd;
	smsg.cmd = (uint32_t)HB_PERSIST_CMD_CONNECT;
	if (persistdata != NULL) {
		if (persistdata->path[0] != '\0') {
			smsg.secstore = persistdata->secstore;
			smsg.keyselect = 1;
			len = snprintf(smsg.filename, FILE_NAME_MAX_LEN, "%s", persistdata->path);
			if (len < 0) {
				close(fd);
				ALOGE("%s:%d [%d] trans name failed\n", __func__, __LINE__, getpid());
				return HB_PERSIST_ERROR_SEND;
			}

		}
		if (persistdata->datalen) {
			smsg.keyselect = 1;
			smsg.ret = (int64_t)persistdata->datalen;
		}
	}
	else {
		smsg.keyselect = 0;
		smsg.ret = 0;
	}
	/* 1. 发送命令 */
	ret = hb_st_send_data(fd, (unsigned char *)&smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		close(fd);
		ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_SEND;
	}
	/*2. 确认 */
	ret = hb_st_recv_data(fd, (unsigned char *)&smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		close(fd);
		ALOGE("%s:%d [%d] recv data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_RECV;
	}
	if (smsg.ret == HB_PERSIST_ERROR_AUTH) {
		close(fd);
		ALOGE("%s:%d [%d]  Authentication failed!\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_AUTH;
	}
	if (smsg.ret == HB_PERSIST_ERROR_IMPORTKEY) {
		close(fd);
		ALOGE("%s:%d [%d]  import key failed!\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_IMPORTKEY;
	}
	if (smsg.ret == HB_PERSIST_WAIT_PAYLOAD && NULL != persistdata) {
		ret = hb_st_send_data(fd, persistdata->payload, persistdata->datalen);
		if (ret != HB_PERSIST_OK) {
			close(fd);
			ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
			return HB_PERSIST_ERROR_SEND;
		}
		ret = hb_st_recv_data(fd, (unsigned char *)&smsg, sizeof(st_msg_t));
		if (ret != HB_PERSIST_OK) {
			close(fd);
			ALOGE("%s:%d [%d] recv data failed\n", __func__, __LINE__, getpid());
			return HB_PERSIST_ERROR_RECV;
		}
		if (smsg.ret == HB_PERSIST_ERROR_IMPORTKEY) {
			close(fd);
			ALOGE("%s:%d [%d]  import key failed!\n", __func__, __LINE__, getpid());
			return HB_PERSIST_ERROR_IMPORTKEY;
		}
	}
	ALOGI("%s:%d client[%d]: register success smsg.ret %ld!\n", __func__, __LINE__, getpid(), smsg.ret);
	return fd;
}

/**
 * @NO{S21E05C01I}
 * @brief unregister data in secure storage 注销对应的fd
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] fd: register fd 需要注销的fd
 *
 * @retval HB_PERSIST_OK: unregister success 注销成功
 * @retval !=HB_PERSIST_OK: unregister fail 注销失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_persist_unregister(int32_t fd)
{
	st_msg_t smsg;
	int64_t ret;

	if (fd < 0)
		return HB_PERSIST_ERROR_PARAM;

	memset(&smsg, 0, sizeof(st_msg_t));
	smsg.pid = getpid();
	smsg.uid = getuid();
	smsg.client_fd = fd;
	smsg.cmd = (uint32_t)HB_PERSIST_CMD_DCONNECT;
	ret = hb_st_send_data(fd, (unsigned char *)&smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_SEND;
	}
	close(fd);
	ALOGI("%s:%d client[%d]: unregister success!\n", __func__, __LINE__, getpid());

	return HB_PERSIST_OK;
}

/**
 * @NO{S21E05C01U}
 * @brief encrypt given data transmit
 *
 * @param[in] fd: connected fd
 * @param[in] persistdata: data information and data want to encrypt
 * @param[in] smsg: smsg need to transmit
 *
 * @retval HB_PERSIST_OK: encrypt data success
 * @retval !=HB_PERSIST_OK: encrypt data fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int64_t hb_persist_encrypt_data_trans(int32_t fd, hb_persist_meta_data *persistdata, st_msg_t *smsg)
{
	int64_t ret = HB_PERSIST_OK;
	unsigned char *buffer = NULL;
	unsigned int buflen;

	/* 1. 发送命令,表明此次动作为加密，并传入下次接收数据长度 */
	ret = hb_st_send_data(fd, (unsigned char *)smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
		ret = HB_PERSIST_ERROR_SEND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	/* 1.1 发送数据 */
	ret = hb_st_send_data(fd, persistdata->payload, persistdata->datalen);
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
		ret = HB_PERSIST_ERROR_SEND;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	/*2. 确认返回值，接收操作成功与否（如果是纯加密操作，返回值为接收数据长度） */
	ret = hb_st_recv_data(fd, (unsigned char *)smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] recv data failed\n", __func__, __LINE__, getpid());
		ret = HB_PERSIST_ERROR_RECV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (smsg->ret < 0) {/* 操作失败 */
		ALOGE("%s:%d [%d] store data failed!\n", __func__, __LINE__, getpid());
		ret = smsg->ret;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (smsg->ret > MAX_DATA_LENGTH) {
		ALOGE("%s:%d [%d] recv data is too long\n", __func__, __LINE__, getpid());
		ret = HB_PERSIST_ERROR_RECV;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	/*3. 如果是纯加密操作，需要接收解密后的数据 */
	if (persistdata->path[0] == '\0') {
		buflen = (unsigned int)smsg->ret;
		if (buflen == 0u) {
			ret = HB_PERSIST_ERROR_STORE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		buffer = malloc(buflen);
		if (buffer == NULL) {
			ret = HB_PERSIST_ERROR_MALLOC;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}

		ret = hb_st_recv_data(fd, buffer, buflen);
		if (ret != HB_PERSIST_OK) {
			ALOGE("%s:%d [%d] recv data failed\n", __func__, __LINE__, getpid());
			ret = HB_PERSIST_ERROR_RECV;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free;
		}
		if (smsg->ret < 0) {
			ALOGE("%s:%d [%d] load data failed!\n", __func__, __LINE__, getpid());
			ret = HB_PERSIST_ERROR_STORE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_free;
		}
		persistdata->outbuf = buffer;
		persistdata->outlen = buflen;
	}
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto err_exit;
err_free:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(buffer);
err_exit:
	return ret;
}

/* 如果仅仅是加密，会申请一段内存存放返回的数据，外面用完需要释放 */
/**
 * @NO{S21E05C01I}
 * @brief encrypt given data 对于输入的数据进行加密
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] fd: connected fd 与服务端连接的fd
 * @param[in] persistdata: data information and data want to encrypt 需要加密的数据信息
 *
 * @retval HB_PERSIST_OK: encrypt data success 加密成功
 * @retval !=HB_PERSIST_OK: encrypt data fail 加密失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_persist_encrypt_data(int32_t fd, hb_persist_meta_data *persistdata)
{
	st_msg_t smsg;
	char tempname[FILE_NAME_MAX_LEN];
	int64_t ret;
	int32_t len;

	if ((fd < 0) || (persistdata == NULL))
		return HB_PERSIST_ERROR_PARAM;

	if (persistdata->datalen == 0u)
		return HB_PERSIST_ERROR_PARAM;

	memset(&smsg, 0, sizeof(st_msg_t));
	smsg.pid = getpid();
	smsg.uid = getuid();
	smsg.client_fd = fd;
	smsg.cmd = (uint32_t)HB_PERSIST_CMD_STORE;
	smsg.ret = (int64_t)persistdata->datalen;
	smsg.cipher = persistdata->cipher;
	smsg.hash = persistdata->hash;
	smsg.secstore = persistdata->secstore;
	smsg.keyselect = persistdata->keyselect;

	if (persistdata->path[0] != '\0') {
		ret = hb_persist_filename_add_uid(persistdata->path, tempname);
		if (ret != 0)
			return HB_PERSIST_ERROR_PARAM;

		len = snprintf(smsg.filename, FILE_NAME_MAX_LEN, "%s", tempname);
		if (len < 0) {
			return HB_PERSIST_ERROR_PARAM;
		}
	}

	ret = hb_persist_encrypt_data_trans(fd, persistdata, &smsg);
	return ret;
}

/**
 * @NO{S21E05C01U}
 * @brief decrypted data transmit
 *
 * @param[in] fd: connected fd
 * @param[in] persistdata: data information and data want to decrypt
 * @param[in] smsg: msg need to send to server
 *
 * @retval HB_PERSIST_OK: decrypt data success
 * @retval !=HB_PERSIST_OK: decrypt data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_persist_decrypt_data_trans(int32_t fd, hb_persist_meta_data *persistdata, st_msg_t *smsg)
{
	unsigned int buflen;
	unsigned char *buffer = NULL;
	int64_t ret;

	/*1. 发送命令 */
	ret = hb_st_send_data(fd, (unsigned char *)smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_SEND;
	}
	if (persistdata->path[0] == '\0') {/* 纯解密操作，buf 传输数据 */
		/* 1.1 发送数据 */
		ret = hb_st_send_data(fd, persistdata->payload, persistdata->datalen);
		if (ret != HB_PERSIST_OK) {
			ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
			return HB_PERSIST_ERROR_SEND;
		}
	}
	/*2. 接收操作成功与否，接收数据长度 */
	ret = hb_st_recv_data(fd, (unsigned char *)smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] recv data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_RECV;
	}
	if (smsg->ret < 0 || smsg->ret > MAX_DATA_LENGTH) {/* 操作失败 */
		ALOGE("%s:%d [%d] load data length failed!\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_LOAD;
	}

	buflen = (unsigned int)smsg->ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	buffer = malloc(buflen);
	if (buffer == NULL)
		return HB_PERSIST_ERROR_MALLOC;

	/*3. 接收数据 */
	ret = hb_st_recv_data(fd, buffer, buflen);
	if (ret != HB_PERSIST_OK) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buffer);
		ALOGE("%s:%d [%d] recv data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_RECV;
	}
	if (smsg->ret < 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buffer);
		ALOGE("%s:%d [%d] load data failed!\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_LOAD;
	}
	persistdata->outbuf = buffer;
	persistdata->outlen = buflen;
	return HB_PERSIST_OK;
}

/* persistdata提前申请好buf用于存放数据 */
/**
 * @NO{S21E05C01I}
 * @brief decrypt given data 解密对应的数据，输出解密结果
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] fd: connected fd 与服务端连接的fd
 * @param[in] persistdata: data information and data want to decrypt 需要解密的数据信息
 *
 * @retval HB_PERSIST_OK: decrypt data success 解密成功
 * @retval !=HB_PERSIST_OK: decrypt data fail 解密失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_persist_decrypt_data(int32_t fd, hb_persist_meta_data *persistdata)
{
	st_msg_t smsg;
	// unsigned int buflen;
	// unsigned char *buffer = NULL;
	char tempname[FILE_NAME_MAX_LEN];
	int64_t ret;
	int32_t len;

	if((fd < 0) || (persistdata == NULL))
		return HB_PERSIST_ERROR_PARAM;
	if ((persistdata->datalen == 0u) && (persistdata->path[0] == '\0')) /* 纯解密操作，数据长度不可为0 */
		return HB_PERSIST_ERROR_PARAM;

	memset(&smsg, 0, sizeof(st_msg_t));
	smsg.pid = getpid();
	smsg.uid = getuid();
	smsg.client_fd = fd;
	smsg.cmd = (uint32_t)HB_PERSIST_CMD_LOAD;
	smsg.cipher = persistdata->cipher;
	smsg.hash = persistdata->hash;
	smsg.ret = (int64_t)persistdata->datalen;
	smsg.secstore = persistdata->secstore;
	smsg.keyselect = persistdata->keyselect;

	if (persistdata->path[0] != '\0') {
		ret = hb_persist_filename_add_uid(persistdata->path, tempname);
		if (ret != 0)
			return HB_PERSIST_ERROR_PARAM;

		len = snprintf(smsg.filename, FILE_NAME_MAX_LEN, "%s", tempname);
		if (len < 0) {
			return HB_PERSIST_ERROR_PARAM;
		}
	}

	ret = hb_persist_decrypt_data_trans(fd, persistdata, &smsg);
	return ret;
}

/**
 * @NO{S21E05C01I}
 * @brief delete given name data 删除指定储存名称的数据
 *
 * @param[in] fd: connected fd 与服务端连接的fd
 * @param[in] file_name: data store name 需要删除的数据储存名称
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval HB_PERSIST_OK: delete data success 删除成功
 * @retval !=HB_PERSIST_OK: delete data fail 删除失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_persist_delete_data(int32_t fd, const char *file_name)
{
	return hb_persist_delete_data_full(fd, file_name, NULL);
}

/**
 * @NO{S21E05C01I}
 * @brief delete given name data from given palce 从指定存储位置删除指定储存名称的数据
 *
 * @param[in] fd: connected fd 与服务端连接的fd
 * @param[in] file_name: data store name 需要删除的数据储存名称
 * @param[in] persistdata: data information and data want to delete 需要删除的数据信息
 *
 * @compatibility HW: J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval HB_PERSIST_OK: delete data success 删除成功
 * @retval !=HB_PERSIST_OK: delete data fail 删除失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_persist_delete_data_full(int32_t fd, const char *file_name, hb_persist_meta_data *persistdata)
{
	st_msg_t smsg;
	char tempname[FILE_NAME_MAX_LEN];
	int64_t ret;
	int32_t len;

	if((fd < 0) || (file_name == NULL))
		return HB_PERSIST_ERROR_PARAM;

	memset(&smsg, 0, sizeof(st_msg_t));
	smsg.pid = getpid();
	smsg.uid = getuid();
	smsg.client_fd = fd;
	smsg.cmd = (uint32_t)HB_PERSIST_CMD_DELETE;
	smsg.secstore = (persistdata != NULL) ? persistdata->secstore : 0u;

	ret = hb_persist_filename_add_uid(file_name, tempname);
	if (ret != 0)
		return HB_PERSIST_ERROR_PARAM;

	len = snprintf(smsg.filename, FILE_NAME_MAX_LEN, "%s", tempname);
	if (len < 0) {
		return HB_PERSIST_ERROR_PARAM;
	}

	/*1. 发送命令 */
	ret = hb_st_send_data(fd, (unsigned char *)&smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] send data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_SEND;
	}
	/*2. 接收操作成功与否，接收数据长度 */
	ret = hb_st_recv_data(fd, (unsigned char *)&smsg, sizeof(st_msg_t));
	if (ret != HB_PERSIST_OK) {
		ALOGE("%s:%d [%d] recv data failed\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_RECV;
	}
	if (smsg.ret < 0) {/* 操作失败 */
		ALOGE("%s:%d [%d] remove sec-storage data file failed!\n", __func__, __LINE__, getpid());
		return HB_PERSIST_ERROR_DELETE;
	}
	ALOGI("%s:%d [%d] remove sec-storage data file success!\n", __func__, __LINE__, getpid());
	return HB_PERSIST_OK;
}
