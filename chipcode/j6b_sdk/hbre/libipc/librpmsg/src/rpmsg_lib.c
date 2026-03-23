//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file rpmsg_lib.c
 *
 * @NO{S17E09C01I}
 * @ASIL{B}
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <errno.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <string.h>
#include <logging.h> /* come from hbre/liblog */
#include <hb_rpmsg_interface.h>

#ifdef __QNX__
#if defined L_ERROR
#undef L_ERROR
#define L_ERROR
#endif
#if defined L_DEBUG
#undef L_DEBUG
#define L_DEBUG
#endif
#endif
/* convenience wrappers for printing errors and debug messages */
#define rpmsg_fmt(fmt) "hb-rpmsg: %s() [%d]: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define rpmsg_err(fmt, ...) pr_err(rpmsg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#ifdef DEBUG
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define rpmsg_dbg(fmt, ...) pr_debug(rpmsg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
#else
#define rpmsg_dbg(fmt, ...)
#endif

/*ioctl*/
#define RPMSG_CHRDEV_IOC_MAGIC  'h'
#ifdef __QNX__
#define RPMSG_IO_SET_TIMEOUT     _IOWR(RPMSG_CHRDEV_IOC_MAGIC, 0, int32_t)
#else
#define RPMSG_IO_SET_TIMEOUT     _IO(RPMSG_CHRDEV_IOC_MAGIC, 0)
#endif
#define RPMSG_IO_SET_CRC_CHECK   _IO(RPMSG_CHRDEV_IOC_MAGIC, 1)
#define RPMSG_IO_GET_DRV_VERSION _IOWR(RPMSG_CHRDEV_IOC_MAGIC, 2, struct rpmsg_ver_check_info)

#define RPMSG_NAME_SIZE (32)

/*error code*/
#define INVALID_ARG       (1)
#define INVALID_SERVER    (2)
#define OUT_OF_RES        (3)
#define KER_USR_TRANS     (4)
#define SEND_BUF_OVERSIZE (5)
#define NO_MEM            (6)
#define TIMEOUT           (7)
#define SIGNAL_STOP       (8)
#define RECV_BUF_OVERFLOW (9)
#define NOT_START_SERVER  (10)
#define CRC_ERROR         (11)
#define RPMSG_ERR_VERSION (12)
#define UNKNOWN_ERR       (13)
#define RPMSG_ERR_NR      (14)

#define PARA_NULL         (1)
#define NAME_TOO_LONG     (2)
#define TIME_NEGATIVE     (3)
#define RPMSG_PARA_ERR_NR (4)

/*device information*/
#define DEVICE_NAME_LEN_MAX (64)
#define DEVICE_NAME_PREFIX "/dev/"

/*send error code*/
#define SEND_API_ERR_EMSGSIZE   (0)
#define SEND_API_ERR_EFAULT     (1)
#define SEND_API_ERR_ENOMEM     (2)
#define SEND_API_ERR_ETIMEDOUT  (3)
#define SEND_API_ERR_ERESTART   (4)
#define SEND_API_ERR_ENODEV     (5)
#define SEND_API_ERR_ENOENT     (6)
#define SEND_API_ERR_ENOCLASSED (7)
#define SEND_API_ERR_EBADF	(8)
#define SEND_API_ERR_NR         (9)

/*recv error code*/
#define RECV_API_ERR_ENOMEM     (0)
#define RECV_API_ERR_ETIMEDOUT  (1)
#define RECV_API_ERR_ERESTART   (2)
#define RECV_API_ERR_EMSGSIZE   (3)
#define RECV_API_ERR_EFAULT     (4)
#define RECV_API_ERR_ENODEV     (5)
#define RECV_API_ERR_ENOENT     (6)
#define RECV_API_ERR_EBADMSG	(7)
#define RECV_API_ERR_ENOCLASSED (8)
#define RECV_API_ERR_EBADF      (9)
#define RECV_API_ERR_NR         (10)
#define SERVER_MASK             (0x52504d47u)

#define INVALID_ERROR_CODE "invalid error code"
#define UNCLASSED_ERROR_CODE "unclassed error code"

/**
 * @struct rpmsg_ver_check_info
 * Define the descriptor of IPC version check
 * @NO{S17E09C01}
 */
struct rpmsg_ver_check_info {
	uint32_t major;/**< the major version number*/
	uint32_t minor;/**< the minor version number*/
};

/**
 * @struct rpmsg_handle
 * Define the descriptor of rpmsg handle
 * @NO{S17E09C01}
 */
struct rpmsg_handle {
	char server_name[RPMSG_NAME_SIZE];/**< server name*/
	int32_t fd;/** device fd*/
	uint32_t magic;/** server mask*/
};

/**
 * @struct rpmsg_handle
 * Define the descriptor of error code
 * @NO{S17E09C01}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct error_message {
	int32_t error_code;/**< error code*/
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	const char *error_message;/**< error string message*/
};

#ifdef __linux__
/**
 * @struct rpmsg_info_s
 * Define the descriptor of rpmsg send and recv info.
 * @NO{S17E09C01}
 */
struct rpmsg_info_s {
	uint64_t buf;/** data buffer*/
	int32_t len;/** data length*/
	int32_t timeout;/** timeout in block transfer mode in milliseconds*/
	uint32_t use_def_timeout;/** !0: use default timeout, 0: use new timeout*/
	uint64_t valid_size;/**< recv valid data size*/
};
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct error_message message[RPMSG_ERR_NR] = {
	{0, NULL},
	{INVALID_ARG, "invalid arguments"},
	{INVALID_SERVER, "server not support"},
	{OUT_OF_RES, "local resource allocate fail"},
	{KER_USR_TRANS, "kernel & userspace data transfer error"},
	{SEND_BUF_OVERSIZE, "send message is too big"},
	{NO_MEM, "no comminication buffer available"},
	{TIMEOUT, "transfer block timeout"},
	{SIGNAL_STOP, "operation stopped by signal"},
	{RECV_BUF_OVERFLOW, "receive buffer in not enough"},
	{NOT_START_SERVER, "server not start"},
	{CRC_ERROR, "crc check error"},
	{RPMSG_ERR_VERSION, "check version error"},
	{UNKNOWN_ERR, "unkown error"},
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct error_message para_check_err_message[RPMSG_PARA_ERR_NR] = {
	{0, NULL},
	{PARA_NULL, "[rpmsg_lib]invalid pointer"},
	{NAME_TOO_LONG, "[rpmsg_lib]server_name is too long"},
	{TIME_NEGATIVE, "[rpmsg_lib]block with negative timeout"},
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct error_message recv_api_error_message [RECV_API_ERR_NR] = {
	{RECV_API_ERR_ENOMEM, "[rpmsg_lib]rpmsg_lib]no message"},
	{RECV_API_ERR_ETIMEDOUT, "[rpmsg_lib]recv timeout"},
	{RECV_API_ERR_ERESTART, "[rpmsg_lib]stop by signal"},
	{RECV_API_ERR_EMSGSIZE, "[rpmsg_lib]message is too long"},
	{RECV_API_ERR_EFAULT, "[rpmsg_lib]data transfer error"},
	{RECV_API_ERR_ENODEV, "[rpmsg_lib]server not start"},
	{RECV_API_ERR_ENOENT, "[rpmsg_lib]server not support"},
	{RECV_API_ERR_EBADMSG, "[rpmsg_lib]crc check error"},
	{RECV_API_ERR_ENOCLASSED, "[rpmsg_lib]unclassed error"},
	{RECV_API_ERR_EBADF, "[rpmsg_lib]file descriptor invalid"},
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct error_message send_api_error_message [SEND_API_ERR_NR] = {
	{SEND_API_ERR_EMSGSIZE, "[rpmsg_lib]rpmsg_lib]message is too long"},
	{SEND_API_ERR_EFAULT, "[rpmsg_lib]transfer data error"},
	{SEND_API_ERR_ENOMEM, "[rpmsg_lib]no tx buffer"},
	{SEND_API_ERR_ETIMEDOUT, "[rpmsg_lib]send timeout"},
	{SEND_API_ERR_ERESTART, "[rpmsg_lib]stop by signal"},
	{SEND_API_ERR_ENODEV, "[rpmsg_lib]server not start"},
	{SEND_API_ERR_ENOENT, "[rpmsg_lib]server not support"},
	{SEND_API_ERR_ENOCLASSED, "[rpmsg_lib]unclassed error"},
	{SEND_API_ERR_EBADF, "[rpmsg_lib]file descriptor invalid"},
};

/**
 * @NO{S17E09C01U}
 * @ASIL{B}
 * @brief check rpmsg driver version
 *
 * @param[in] fd: file descriptor
 * @param[in] major: major number
 * @param[in] minor: minor number
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t rpmsg_check_version(uint32_t fd, uint32_t major, uint32_t minor)
{
	int32_t ret;

	struct rpmsg_ver_check_info ver = {
		.major = 0,
		.minor = 0,
	};
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ioctl(fd, RPMSG_IO_GET_DRV_VERSION, (void *)&ver);
	if (ret < 0) {
		rpmsg_err("RPMSG_IO_GET_DRV_VERSION is failed: %d\n", ret);

		return RPMSG_ERR_INVALID_ARG;
	}

	if (ver.major != major || ver.minor != minor) {
		rpmsg_err("version no match, lib major: %d, lib minor %d, drv major: %d, drv minor: %d\n",
			major, minor, ver.major, ver.minor);

		return RPMSG_ERR_DRV_VERSION;
	}

	return 0;
}

static int32_t connect_server_para_check(const char *server_name, int32_t flags, int32_t timeout,
const void *handle)
{
	int32_t ret = 0, err_msg_index = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t block = flags & (int32_t)RPMSG_F_BLOCK;

	if ((server_name == NULL) || (handle == NULL)) {
		err_msg_index = PARA_NULL;
		ret = RPMSG_ERR_INVALID_ARG;
		rpmsg_err("%s\n", para_check_err_message[err_msg_index].error_message);

		return ret;
	}

	if ((int32_t)strlen(server_name) >= RPMSG_NAME_SIZE) {
		err_msg_index = NAME_TOO_LONG;
		ret = RPMSG_ERR_INVALID_ARG;
		rpmsg_err("%s\n", para_check_err_message[err_msg_index].error_message);

		return ret;
	}

	if ((block != 0) && (timeout < 0)) {
		err_msg_index = TIME_NEGATIVE;
		ret = RPMSG_ERR_INVALID_ARG;
		rpmsg_err("%s\n", para_check_err_message[err_msg_index].error_message);

		return ret;
	}

	return 0;
}

static int32_t check_open_fail_err(struct rpmsg_handle *phandle, int32_t err) {
	int32_t ret = 0;
	switch (err) {
	case ENODEV:
		rpmsg_err("[rpmsg_lib]%s server not start\n", phandle->server_name);
		ret = RPMSG_ERR_NOT_START_SERVER;
		break;
	case ENOENT:
		rpmsg_err("[rpmsg_lib]%s server not support\n", phandle->server_name);
		ret = RPMSG_ERR_INVALID_SERVER;
		break;
	default:
		rpmsg_err("[rpmsg_lib]unclassed error[%d]\n", err);
		ret = RPMSG_ERR_UNKNOWN_ERR;
		break;
	}

	return ret;
}

static int32_t connect_server_open_device(int32_t flags, struct rpmsg_handle *phandle, int32_t *fd)
{
	int32_t ret = 0, err = 0;
	char device_name[DEVICE_NAME_LEN_MAX] = {0};
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t block = flags & (int32_t)RPMSG_F_BLOCK;
	int32_t open_flags = 0;
	size_t name_length = 0, string_len = 0;
	string_len = strlen(DEVICE_NAME_PREFIX) + (size_t)1;

	name_length = string_len < (uint32_t)DEVICE_NAME_LEN_MAX \
					? string_len : (uint32_t)DEVICE_NAME_LEN_MAX;
	--name_length;
	(void)strncpy(device_name, DEVICE_NAME_PREFIX, name_length);
	device_name[DEVICE_NAME_LEN_MAX - 1] = '\0';
	(void)strncat(device_name, phandle->server_name, ((uint64_t)DEVICE_NAME_LEN_MAX - (uint64_t)strlen(device_name) - 1U));
	device_name[DEVICE_NAME_LEN_MAX - 1] = '\0';
	open_flags = O_RDWR;
	if (block == 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		open_flags = (int32_t)open_flags | O_NONBLOCK;
	}
	errno = 0;
	ret = open(device_name, open_flags);
	if (ret < 0) {
		err = errno;
		ret = check_open_fail_err(phandle, err);
		rpmsg_err("device open failed\n");

		return ret;
	}

	*fd = ret;

	return 0;
}

static int32_t set_timeout(const struct rpmsg_handle *phandle, int32_t timeout) {
	int32_t ret = 0;
#ifdef __QNX__
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ioctl(phandle->fd, RPMSG_IO_SET_TIMEOUT, &timeout);
#else
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ioctl(phandle->fd, RPMSG_IO_SET_TIMEOUT, timeout);/*PRQA S 4513*/ /* linux ioctl cmd */
#endif
	if (ret < 0) {
		rpmsg_err("[rpmsg_lib]%s server set timeout fail\n", phandle->server_name);
		ret = RPMSG_ERR_KER_USR_TRANS;

		return ret;
	}

	return 0;
}

static int32_t connect_server_set_timeout(struct rpmsg_handle *phandle, int32_t block, int32_t timeout)
{
	int32_t ret = 0;

	if ((block != 0) && (timeout >= 0)) {
		ret = set_timeout(phandle, timeout);
		if (ret < 0) {
			rpmsg_err("timeout %d is invalid\n", timeout);

			return ret;
		}
	}

	return 0;
}

static int32_t set_crc_check(struct rpmsg_handle *phandle) {
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ioctl(phandle->fd, RPMSG_IO_SET_CRC_CHECK, 0);/*PRQA S 4513*/ /* linux ioctl cmd */
	if (ret < 0) {
		rpmsg_err("[rpmsg_lib]%s server set crc_check fail\n", phandle->server_name);
		ret = RPMSG_ERR_KER_USR_TRANS;

		return ret;
	}

	return 0;
}

static int32_t connect_server_set_crc_check(struct rpmsg_handle *phandle, int32_t crc_check)
{
	int32_t ret = 0;

	if (crc_check != 0) {
		ret = set_crc_check(phandle);
		if (ret < 0) {
			rpmsg_err("connect server is invalid parameter\n");

			return ret;
		}
	}

	return 0;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_rpmsg_connect_server(const char *server_name, int32_t flags, int32_t timeout,
struct rpmsg_handle **handle)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t block = flags & (int32_t)RPMSG_F_BLOCK;
	struct rpmsg_handle *phandle = NULL;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t crc_check = flags & (int32_t)RPMSG_F_CRC_CHECK;
	int32_t fd;

	// parameter check
	ret = connect_server_para_check(server_name, flags, timeout, (void *)handle);
	if (ret != 0) {
		rpmsg_err("invalid parameter\n");

		return ret;
	}

	// malloc rpmsg handle
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	phandle = (struct rpmsg_handle *)malloc(sizeof(struct rpmsg_handle));/*PRQA S 2707*//* which will be free when not used */
	if (phandle == NULL) {
		ret = RPMSG_ERR_OUT_OF_RES;
		rpmsg_err("connect malloc failed\n");

		return ret;
	}
	(void)strncpy(phandle->server_name, server_name, RPMSG_NAME_SIZE - 1);
	phandle->server_name[RPMSG_NAME_SIZE - 1] = '\0';

	ret = connect_server_open_device(flags, phandle, &fd);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)phandle);
		rpmsg_err("connect open device failed\n");

		return ret;
	}
	phandle->fd = fd;
	phandle->magic = SERVER_MASK;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = rpmsg_check_version(fd, USER_API_VERSION_MAJOR, USER_API_VERSION_MINOR);
	if (ret < 0) {
		rpmsg_err("rpmsg version no match, error: %d\n", ret);
		close(fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)phandle);

		return ret;
	}

	// set timeout
	ret = connect_server_set_timeout(phandle, block, timeout);
	if (ret != 0) {
		rpmsg_err("connect set timeout failed\n");
		close(fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)phandle);

		return ret;
	}

	// set crc check
	ret = connect_server_set_crc_check(phandle, crc_check);
	if (ret != 0) {
		rpmsg_err("connect set crc_check failed\n");
		close(fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)phandle);

		return ret;
	}

	*handle = phandle;

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t check_close_file_err(struct rpmsg_handle *handle, int32_t err) {
	int32_t ret = 0;
	switch (err) {
	case ENODEV:
		rpmsg_err("[rpmsg_lib]%s server not start\n", handle->server_name);
		ret = RPMSG_ERR_NOT_START_SERVER;
		break;
	case ENOENT:
		rpmsg_err("[rpmsg_lib]%s server not support\n", handle->server_name);
		ret = RPMSG_ERR_INVALID_SERVER;
		break;
	case EBADF:
		rpmsg_err("[rpmsg_lib]file descriptor invalid\n");
		ret = RPMSG_ERR_INVALID_ARG;
		break;
	default:
		rpmsg_err("[rpmsg_lib]unclassed error[%d]\n", err);
		ret = RPMSG_ERR_UNKNOWN_ERR;
		break;
	}

	return ret;
}

/*Disable optimization of this function and ensure that memset(handle) is executed*/
__attribute__((optimize("0")))
static int32_t disconnect_server_close_file(struct rpmsg_handle *handle)
{
	int32_t ret = 0, err = 0;

	errno = 0;
	ret = close(handle->fd);
	if (ret < 0) {
		err = errno;
		ret = check_close_file_err(handle, err);
		rpmsg_err("close failed: %d\n", ret);

		return ret;
	}

	memset(handle, 0, sizeof(struct rpmsg_handle));

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_rpmsg_disconnect_server(struct rpmsg_handle *handle)
{
	int32_t ret = 0;

	// parameter check
	if (handle == NULL) {
		rpmsg_err("[rpmsg_lib]invalid pointer\n");
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if (handle->magic != SERVER_MASK) {
		rpmsg_err("[rpmsg_lib]invalid server magic\n");
		ret = RPMSG_ERR_INVALID_SERVER;

		return ret;
	}

	// close device
	ret = disconnect_server_close_file(handle);
	if (ret != RPMSG_ERR_INVALID_ARG) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)handle);
	}

	return ret;
}

static int32_t send_para_check(const struct rpmsg_handle *handle, const char *buf, int32_t len)
{
	int32_t ret = 0;

	if ((handle == NULL) || (buf == NULL)) {
		rpmsg_err("[rpmsg_lib]invalid pointer\n");
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if (len <= 0) {
		rpmsg_err("[rpmsg_lib]invalid frame len[%d]\n", len);
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if (handle->magic != SERVER_MASK) {
		rpmsg_err("[rpmsg_lib]invalid server magic\n");
		ret = RPMSG_ERR_INVALID_SERVER;

		return ret;
	}

	return 0;
}

static void send_dump_error_message(int32_t error_index, int32_t error_no)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	rpmsg_err("%s, errno[%d]\n", send_api_error_message[error_index].error_message, error_no);
}

#ifdef __QNX__
static int32_t send_write_frame(const struct rpmsg_handle *handle, const char *buf, int32_t len)
#else
static int32_t send_write_frame(const struct rpmsg_handle *handle, struct rpmsg_info_s *pinfo)
#endif
{
	int32_t ret = 0;
	int32_t error_index = 0;
	int32_t error_no = 0;

	errno = 0;
#ifdef __QNX__
	ret = (int32_t)write(handle->fd, (const void *)buf, (size_t)len);
#else
	ret = (int32_t)write(handle->fd, (const void *)pinfo, sizeof(*pinfo));
	ret = (ret >= 0) ? pinfo->len : ret;
#endif
	if (ret < 0) {
		error_no = errno;
		switch (error_no) {
		case EMSGSIZE:
			error_index = SEND_API_ERR_EMSGSIZE;
			ret = RPMSG_ERR_SEND_BUF_OVERSIZE;
			break;
		case EFAULT:
			error_index = SEND_API_ERR_EFAULT;
			ret = RPMSG_ERR_KER_USR_TRANS;
			break;
		case ENOMEM:
			error_index = SEND_API_ERR_ENOMEM;
			ret = RPMSG_ERR_NO_MEM;
			break;
		case ETIMEDOUT:
			error_index = SEND_API_ERR_ETIMEDOUT;
			ret = RPMSG_ERR_TIMEOUT;
			break;
		case ERESTART:
			error_index = SEND_API_ERR_ERESTART;
			ret = RPMSG_ERR_SIGNAL_STOP;
			break;
		case ENODEV:
			error_index = SEND_API_ERR_ENODEV;
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case ENOENT:
			error_index = SEND_API_ERR_ENOENT;
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		case EBADF:
			error_index = SEND_API_ERR_EBADF;
			ret = RPMSG_ERR_INVALID_ARG;
			break;
		default:
			error_index = SEND_API_ERR_ENOCLASSED;
			ret = RPMSG_ERR_UNKNOWN_ERR;
			break;
		}
		send_dump_error_message(error_index, error_no);
	}

	return ret;
}
__attribute__((no_sanitize("address")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_rpmsg_send(const struct rpmsg_handle *handle, const char *buf, int32_t len)
{
	int32_t ret = 0;
#ifdef __linux__
	struct rpmsg_info_s param_info = {0, };
#endif

	// parameter check
	ret = send_para_check(handle, buf, len);
	if (ret != 0) {
		rpmsg_err("send invalid parameter: %d\n", ret);

		return ret;
	}
#ifdef __QNX__
	ret = send_write_frame(handle, buf, len);
#else
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	param_info.buf = (uint64_t)buf;
	param_info.len = len;
	param_info.timeout = 0;
	param_info.use_def_timeout = 1u;

	// send frame
	ret = send_write_frame(handle, &param_info);
#endif
	if (ret < 0) {
		rpmsg_err("send failed: %d\n", ret);
	}

	return ret;
}
__attribute__((no_sanitize("address")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_rpmsg_send_timeout(const struct rpmsg_handle *handle, const char *buf, int32_t len, int32_t timeout)
{
	int32_t ret = 0, err_msg_index = 0;
#ifdef __linux__
	struct rpmsg_info_s param_info = {0, };
#endif

	// parameter check
	if (timeout < 0) {
		err_msg_index = TIME_NEGATIVE;
		ret = RPMSG_ERR_INVALID_ARG;
		rpmsg_err("%s\n", para_check_err_message[err_msg_index].error_message);

		return ret;
	}

	ret = send_para_check(handle, buf, len);
	if (ret < 0) {
		rpmsg_err("send invalid parameter: %d\n", ret);

		return ret;
	}
#ifdef __QNX__
	//set timeout
	ret = set_timeout(handle, timeout);
	if (ret < 0) {
		rpmsg_err("send set timeout failed: %d\n", ret);

		return ret;
	}

	// send frame
	ret = send_write_frame(handle, buf, len);
#else
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	param_info.buf = (uint64_t)buf;
	param_info.len = len;
	param_info.timeout = timeout;
	param_info.use_def_timeout = 0u;

	// send frame
	ret = send_write_frame(handle, &param_info);
#endif
	if (ret < 0) {
		rpmsg_err("send failed: %d\n", ret);
	}

	return ret;
}

static int32_t recv_para_check(const struct rpmsg_handle *handle, const char *buf, int32_t len)
{
	int32_t ret = 0;

	if ((handle == NULL) || (buf == NULL)) {
		rpmsg_err("[rpmsg_lib]invalid pointer\n");
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if (len <= 0) {
		rpmsg_err("[rpmsg_lib]invalid frame len[%d]\n", len);
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if (handle->magic != SERVER_MASK) {
		rpmsg_err("[rpmsg_lib]invalid server magic\n");
		ret = RPMSG_ERR_INVALID_SERVER;

		return ret;
	}

	return 0;
}

static void recv_dump_error_message(int32_t error_index, int32_t error_no)
{
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	rpmsg_err("%s, errno[%d]\n", recv_api_error_message[error_index].error_message, error_no);
}
__attribute__((no_sanitize("address")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_rpmsg_recv(const struct rpmsg_handle *handle, char *buf, int32_t len)
{
	int32_t ret;
	int32_t error_index;
	int32_t error_no = 0;
#ifdef __linux__
	struct rpmsg_info_s param_info;
	int32_t valid_size = 0;
#endif

	// parameter check
	ret = recv_para_check(handle, buf, len);
	if (ret != 0) {
		return ret;
	}
#ifdef __QNX__
	errno = 0;
	// receive frame
	ret = (int32_t)read(handle->fd, (void *)buf, (size_t)len);
#else
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	param_info.buf = (uint64_t)buf;
	param_info.len = len;
	param_info.timeout = 0;
	param_info.use_def_timeout = 1u;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	param_info.valid_size = (uint64_t)&valid_size;

	errno = 0;
	// receive frame
	ret = (int32_t)read(handle->fd, (void *)&param_info, sizeof(param_info));
	ret = (ret >= 0) ? valid_size : ret;
#endif
	if (ret < 0) {
		error_no = errno;
		switch (error_no) {
		case ENOMEM:
			error_index = RECV_API_ERR_ENOMEM;
			ret = RPMSG_ERR_NO_MEM;
			break;
		case ETIMEDOUT:
			error_index = RECV_API_ERR_ETIMEDOUT;
			ret = RPMSG_ERR_TIMEOUT;
			break;
		case ERESTART:
			error_index = RECV_API_ERR_ERESTART;
			ret = RPMSG_ERR_SIGNAL_STOP;
			break;
		case EMSGSIZE:
			error_index = RECV_API_ERR_EMSGSIZE;
			ret = RPMSG_ERR_RECV_BUF_OVERFLOW;
			break;
		case EFAULT:
			error_index = RECV_API_ERR_EFAULT;
			ret = RPMSG_ERR_KER_USR_TRANS;
			break;
		case ENODEV:
			error_index = RECV_API_ERR_ENODEV;
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case ENOENT:
			error_index = RECV_API_ERR_ENOENT;
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		case EBADMSG:
			error_index = RECV_API_ERR_EBADMSG;
			ret = RPMSG_ERR_CRC_CHECK;
			break;
		case EBADF:
			error_index = RECV_API_ERR_EBADF;
			ret = RPMSG_ERR_INVALID_ARG;
			break;
		default:
			error_index = RECV_API_ERR_ENOCLASSED;
			ret = RPMSG_ERR_UNKNOWN_ERR;
			break;
		}
		recv_dump_error_message(error_index, error_no);
	}

	return ret;
}
__attribute__((no_sanitize("address")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_rpmsg_recv_timeout(const struct rpmsg_handle *handle, char *buf, int32_t len, int32_t timeout)
{
	int32_t ret = 0, err_msg_index = 0;
	int32_t error_index;
	int32_t error_no = 0;
#ifdef __linux__
	struct rpmsg_info_s param_info;
	int32_t valid_size = 0;
#endif

	// parameter check
	if (timeout < 0) {
		err_msg_index = TIME_NEGATIVE;
		ret = RPMSG_ERR_INVALID_ARG;
		rpmsg_err("%s\n", para_check_err_message[err_msg_index].error_message);

		return ret;
	}
	ret = recv_para_check(handle, buf, len);
	if (ret != 0) {
		rpmsg_err("recv invalid paramter: %d\n", ret);

		return ret;
	}
#ifdef __QNX__
	//set timeout
	ret = set_timeout(handle, timeout);
	if (ret < 0) {
		rpmsg_err("recv set timeout failed: %d\n", ret);

		return ret;
	}

	errno = 0;
	// receive frame
	ret = (int32_t)read(handle->fd, (void *)buf, (size_t)len);
#else
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	param_info.buf = (uint64_t)buf;
	param_info.len = len;
	param_info.timeout = timeout;
	param_info.use_def_timeout = 0u;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	param_info.valid_size = (uint64_t)&valid_size;

	errno = 0;
	// receive frame
	ret = (int32_t)read(handle->fd, (void *)&param_info, sizeof(param_info));
	ret = (ret >= 0) ? valid_size : ret;
#endif
	if (ret < 0) {
		error_no = errno;
		switch (error_no) {
		case ENOMEM:
			error_index = RECV_API_ERR_ENOMEM;
			ret = RPMSG_ERR_NO_MEM;
			break;
		case ETIMEDOUT:
			error_index = RECV_API_ERR_ETIMEDOUT;
			ret = RPMSG_ERR_TIMEOUT;
			break;
		case ERESTART:
			error_index = RECV_API_ERR_ERESTART;
			ret = RPMSG_ERR_SIGNAL_STOP;
			break;
		case EMSGSIZE:
			error_index = RECV_API_ERR_EMSGSIZE;
			ret = RPMSG_ERR_RECV_BUF_OVERFLOW;
			break;
		case EFAULT:
			error_index = RECV_API_ERR_EFAULT;
			ret = RPMSG_ERR_KER_USR_TRANS;
			break;
		case ENODEV:
			error_index = RECV_API_ERR_ENODEV;
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case ENOENT:
			error_index = RECV_API_ERR_ENOENT;
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		case EBADMSG:
			error_index = RECV_API_ERR_EBADMSG;
			ret = RPMSG_ERR_CRC_CHECK;
			break;
		case EBADF:
			error_index = RECV_API_ERR_EBADF;
			ret = RPMSG_ERR_INVALID_ARG;
			break;
		default:
			error_index = RECV_API_ERR_ENOCLASSED;
			ret = RPMSG_ERR_UNKNOWN_ERR;
			break;
		}
		recv_dump_error_message(error_index, error_no);
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
const char *hb_rpmsg_error_message(int32_t error_code)
{
	int32_t error_code_val = -error_code;

	if ((error_code_val <= 0) || (error_code_val >= RPMSG_ERR_NR)) {
		return INVALID_ERROR_CODE;
	}

	return message[error_code_val].error_message;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_rpmsg_get_version(uint32_t *major, uint32_t *minor, uint32_t *patch)
{
	if ((major == NULL) || (minor == NULL) || (patch == NULL)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		rpmsg_err("invalid param: major 0x%lx, minor 0x%lx, patch 0x%lx\n",
			(uint64_t)major, (uint64_t)minor, (uint64_t)patch);
		return RPMSG_ERR_INVALID_ARG;
	}

	*major = USER_API_VERSION_MAJOR;
	*minor = USER_API_VERSION_MINOR;
	*patch = USER_API_VERSION_PATCH;

	return 0;
}
