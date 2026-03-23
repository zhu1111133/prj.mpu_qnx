//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_vdsp_mgr.c
 *
 * @NO{S05E06C01I}
 * @ASIL{B}
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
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
#include <log.h>
#include <hb_vdsp_mgr.h>
#include "vdsp_ioctl.h"
#include "vdsp_internal.h"
#include "utils/vdsp_rb_tree_op.h"

#if defined LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG 							"[HB_VDSP_MGR]"

#if defined __QNX__
#include <devctl.h>
#include <qh/log.h>
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
QH_LOG_DEFAULT_CONTEXT_INIT()
#endif

/**
 * Purpose: Context structure, contains reference count etc
 * Value: NA
 * Range: NA
 * Attention: NA
 */
static vdsp_mgr_ctx_t *g_vdsp_mgr_ctx[VDSP_NUM] = {NULL, NULL};

/**
 * Purpose: protect @g_vdsp_mgr_ctx from simultaneous access
 * Value: initialize as PTHREAD_MUTEX_INITIALIZER
 * Range: NA
 * Attention: NA
 */
static pthread_mutex_t g_vdsp_mgr_mutex[VDSP_NUM] = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER};

/**
 * Purpose: protect @vdsp_rbtree_root from simultaneous access
 * Value: initialize as PTHREAD_MUTEX_INITIALIZER
 * Range: NA
 * Attention: NA
 */
static pthread_mutex_t g_vdsp_rbtree_mutex[VDSP_NUM] = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER};

static bool is_invalid_dsp_id(int32_t dsp_id)
{
	return (dsp_id != VDSP0_IDX) && (dsp_id != VDSP1_IDX);
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief release the module manager struct when the ref count equal zero
 *
 * @param[in] ctx: module manager struct
 *
 * @retval "0": succeed
 * @retval "<0": The module close failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_mgr_release_ctx(vdsp_mgr_ctx_t * ctx)
{
	int32_t ret = 0;

	if (ctx == NULL) {
		VDSP_ALOGE("Invalid NULL manager ctx.\n");
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)pthread_mutex_lock(&g_vdsp_mgr_mutex[ctx->dsp_id]);

	ret = close(ctx->vdsp_fd);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to close the device\n", ctx->dsp_id);
	}

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_vdsp_mgr_ctx[ctx->dsp_id] = NULL;

	(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[ctx->dsp_id]);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ctx);

	return ret;
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief increase the vdsp ref count
 *
 * @param[in] ctx: module manager struct
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_mgr_inc_ref(vdsp_mgr_ctx_t * ctx)
{
	if (ctx == NULL) {
		VDSP_ALOGE("Invalid NULL manager ctx.\n");
	} else {
		__sync_fetch_and_add(&ctx->ref_cnt, 1);
	}
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief decrease the vdsp ref count
 *
 * @param[in] ctx: module manager struct
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_mgr_dec_ref(vdsp_mgr_ctx_t * ctx)
{
	if (ctx == NULL) {
		VDSP_ALOGE("Invalid NULL manager ctx.\n");
	} else {
		int32_t ref_cnt = (int32_t)__sync_sub_and_fetch(&ctx->ref_cnt, 1);
		if (ref_cnt == 0) {
			VDSP_ALOGD("vdsp%d Manager reference count is 0. Releasing!\n", ctx->dsp_id);
			(void)vdsp_mgr_release_ctx(ctx);
		}
	}
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief get the vdsp manager struct
 *
 * @param[in] dsp_id: dsp id, range:\[0,1\]
 *
 * @retval ctx: the vdsp manager structure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static vdsp_mgr_ctx_t * vdsp_mgr_get_ctx(int32_t dsp_id)
{
	vdsp_mgr_ctx_t * ctx;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return NULL;
	}

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	(void)pthread_mutex_lock(&g_vdsp_mgr_mutex[dsp_id]);
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	if (g_vdsp_mgr_ctx[dsp_id] != NULL) {
		vdsp_mgr_inc_ref(g_vdsp_mgr_ctx[dsp_id]);
	}
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	ctx = g_vdsp_mgr_ctx[dsp_id];
	(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[dsp_id]);

	return ctx;
}
// coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_get_version(uint32_t *major, uint32_t *minor, uint32_t *patch)
{
	int32_t ret = 0;

	if ((NULL == major) || (NULL == minor) || (NULL == patch)) {
		VDSP_ALOGE("Invalid NULL ptr.\n");
		return HB_VDSP_PARAM_INVALID;
	}

	*major = VDSP_API_VERSION_MAJOR;
	*minor = VDSP_API_VERSION_MINOR;
	*patch = VDSP_API_VERSION_PATCH;

	return ret;
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief check version between libvdsp and vdsp.ko
 *
 * @param[in] dsp_id: dsp id, range:\[0,1\]
 *
 * @retval HB_VDSP_OK: successful
 * @retval HB_VDSP_ERR_NOT_INITED: get vdsp mgr error
 * @retval HB_VDSP_ERR_IOC_GET_VERSION_INFO: ioctl error
 * @retval HB_VDSP_ERR_CHECK_VERSION: check version failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t hb_vdsp_check_version(int32_t dsp_id)
{
	int32_t ret = HB_VDSP_OK;
	uint32_t major = VDSP_API_VERSION_MAJOR;
	uint32_t minor = VDSP_API_VERSION_MINOR;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_version_data data = {
		.major = 0,
		.minor = 0,
	};

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_GET_VERSION_INFO, &data);
	if (ret < 0) {
		ret = errno;
		VDSP_ALOGE("vdsp%d Fail to do IOCTL_GET_VERSION_INFO(ret=%s)!\n", dsp_id, strerror(ret));
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_IOC_GET_VERSION_INFO;
	}

	VDSP_ALOGD("vdsp%d get driver version: [%d.%d].\n", dsp_id, data.major, data.minor);
	if ((data.major != major) || (minor > data.minor)) {
		VDSP_ALOGE("vdsp%d check lib version failed: [%d.%d].\n", dsp_id, major, minor);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_CHECK_VERSION;
	}

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_start(int32_t dsp_id, int32_t timeout, const char* pathname)
{
	int32_t ret, pathname_len = 0;
	struct libvdsp_info_ctl info_data;
	vdsp_mgr_ctx_t *ctx;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	if (pathname != NULL) {
		pathname_len = (int32_t)strlen(pathname);
		if (pathname_len >= VDSP_PATHNAME_BUF_SIZE || pathname_len == 0) {
			VDSP_ALOGE("vdsp%d pathname_len %d out of range (0, %d]\n",
				dsp_id, pathname_len, VDSP_PATHNAME_BUF_SIZE);
			return HB_VDSP_PARAM_INVALID;
		}
		if (access(pathname, F_OK) != 0) {
			VDSP_ALOGE("vdsp%d %s is not exist\n", dsp_id, pathname);
			return HB_VDSP_PARAM_INVALID;
		}
		VDSP_ALOGI("vdsp%d %s is exist.\n", dsp_id, pathname);
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)memset(&info_data, 0, sizeof(info_data));
	info_data.dsp_id = dsp_id;
	info_data.timeout = timeout;
#if defined __QNX__
	if (pathname != NULL) {
		strncpy(info_data.pathname, pathname, (size_t)pathname_len + 1u);
	}
#else
	info_data.pathname = pathname;
#endif
	info_data.pathnamelen = pathname_len;

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_START_VDSP, &info_data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to read from the device", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_START_IOCTL_ERR;
	}

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_start_with_msg_mode(int32_t dsp_id, int32_t timeout, const char* pathname)
{
	int32_t ret, pathname_len = 0;
	struct libvdsp_info_ctl info_data;
	vdsp_mgr_ctx_t *ctx;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	if (pathname != NULL) {
		pathname_len = (int32_t)strlen(pathname);
		if (pathname_len >= VDSP_PATHNAME_BUF_SIZE || pathname_len == 0) {
			VDSP_ALOGE("vdsp%d pathname_len %d out of range (0, %d]\n",
				dsp_id, pathname_len, VDSP_PATHNAME_BUF_SIZE);
			return HB_VDSP_PARAM_INVALID;
		}
		if (access(pathname, F_OK) != 0) {
			VDSP_ALOGE("vdsp%d %s is not exist\n", dsp_id, pathname);
			return HB_VDSP_PARAM_INVALID;
		}
		VDSP_ALOGI("vdsp%d %s is exist.\n", dsp_id, pathname);
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)memset(&info_data, 0, sizeof(info_data));
	info_data.dsp_id = dsp_id;
	info_data.timeout = timeout;
#if defined __QNX__
	if (pathname != NULL) {
		strncpy(info_data.pathname, pathname, (size_t)pathname_len + 1u);
	}
#else
	info_data.pathname = pathname;
#endif
	info_data.pathnamelen = pathname_len;

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_START_VDSP_WITH_MSG_MODE, &info_data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to read from the device", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_START_IOCTL_ERR;
	}

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_stop(int32_t dsp_id)
{
	int32_t ret;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_ctl info_data;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)memset(&info_data, 0, sizeof(info_data));
	info_data.dsp_id = dsp_id;

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_STOP_VDSP, &info_data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to ioctl\n", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_STOP_IOCTL_ERR;
	}

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_get_status(int32_t dsp_id, int32_t *status)
{
	int32_t ret;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_ctl info_data;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	if (status == NULL) {
		VDSP_ALOGE("vdsp%d status is NULL.\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)memset(&info_data, 0, sizeof(info_data));
	info_data.dsp_id = dsp_id;

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_GET_VDSP_STATUS, &info_data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to ioctl\n", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_GET_STATUS_IOCTL_ERR;
	}

	*status = (int32_t)info_data.status;

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_reset(int32_t dsp_id)
{
	int32_t ret;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_ctl info_data;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)memset(&info_data, 0, sizeof(info_data));
	info_data.dsp_id = dsp_id;

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_RESET_VDSP, &info_data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to ioctl\n", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_RESET_IOCTL_ERR;
	}

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_set_path(int32_t dsp_id, const char* strpath)
{
	int32_t ret, path_len;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_ctl info_data;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	if (strpath == NULL) {
		VDSP_ALOGE("vdsp%d path is NULL\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	path_len = (int32_t)strlen(strpath);
	if (path_len >= VDSP_PATH_BUF_SIZE) {
		VDSP_ALOGE("vdsp%d path_len %d >= %d.\n",
			dsp_id, path_len, VDSP_PATH_BUF_SIZE);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)memset(&info_data, 0, sizeof(info_data));
	info_data.dsp_id = dsp_id;
#if defined __QNX__
	strncpy(info_data.pathname, strpath, (size_t)path_len + 1u);
#else
	info_data.pathname = strpath;
#endif
	info_data.pathnamelen = path_len;

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_SET_FIRMWARE_PATH, &info_data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to ioctl\n", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_SET_PATH_ERR;
	}

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_set_name(int32_t dsp_id, const char* name)
{
	int32_t ret, name_len;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_ctl info_data;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	if (name == NULL) {
		VDSP_ALOGE("vdsp%d name is NULL\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	name_len = (int32_t)strlen(name);
	if (name_len >= VDSP_PATH_BUF_SIZE) {
		VDSP_ALOGE("vdsp%d name_len %d >= %d.\n",
			dsp_id, name_len, VDSP_PATH_BUF_SIZE);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)memset(&info_data, 0, sizeof(info_data));
	info_data.dsp_id = dsp_id;
#if defined __QNX__
	strncpy(info_data.pathname, name, (size_t)name_len + 1u);
#else
	info_data.pathname = name;
#endif
	info_data.pathnamelen = name_len;

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_SET_FIRMWARE_NAME, &info_data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d Failed to ioctl\n", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_SET_NAME_ERR;
	}

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_get_fd(int32_t dsp_id, int32_t *retfd)
{
	vdsp_mgr_ctx_t *ctx;

	if ((is_invalid_dsp_id(dsp_id)) || (NULL == retfd)) {
		VDSP_ALOGE("param invalid: dsp_id = %d, retfd-0x%p.\n", dsp_id, retfd);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	*retfd = ctx->vdsp_fd;

	vdsp_mgr_dec_ref(ctx);

	return HB_VDSP_OK;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_close_fd(int32_t vdspfd)
{
	int32_t ret = HB_VDSP_OK;
	int32_t dsp_id;
	int32_t is_valid_fd = 0;
	vdsp_mgr_ctx_t *ctx;

	if (vdspfd < 0) {
		VDSP_ALOGE("vdspfd is invalid\n");
		return HB_VDSP_PARAM_INVALID;
	}

	for (dsp_id = VDSP0_IDX; dsp_id < VDSP_NUM; ++dsp_id) {
		ctx = vdsp_mgr_get_ctx(dsp_id);
		if (ctx != NULL) {
			if (ctx->vdsp_fd == vdspfd) {
				is_valid_fd = 1;
				VDSP_ALOGD("vdsp%d fd is valid\n", dsp_id);
				vdsp_mgr_dec_ref(ctx);
				break;
			}
			vdsp_mgr_dec_ref(ctx);
		}
	}

	if (0 == is_valid_fd) {
		ret = HB_VDSP_PARAM_INVALID;
	}

	return ret;
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief smmu map
 *
 * @param[in] dsp_id: dsp id, range:\[0,1\]
 * @param[in] fdmem: file descriptor of allocated mem
 * @param[in] buf_share_id: buf share id of allocated mem
 * @param[in] va: virtual address of allocated mem
 * @param[in] size: map size
 * @param[out] vdspiova: mapped device address by the smmu
 *
 * @retval HB_VDSP_OK: successful
 * @retval HB_VDSP_PARAM_INVALID: invalid params
 * @retval HB_VDSP_ERR_NOT_INITED: get vdsp mgr error
 * @retval HB_VDSP_ERR_IOC_SMMU_MAP: smmu map ioctl error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t vdsp_mmu_map(int32_t dsp_id,
	int32_t fdmem, int32_t buf_share_id, uint64_t va, uint64_t size, uint64_t *vdspiova)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_smmu_data data = {
		.dsp_id = dsp_id,
		.smmufd = fdmem,
		.va = va,
		.size = size,
		.smmuiova = 0ULL,
	};

#if defined __QNX__
	// Only support map with share id in QNX
	data.smmufd = buf_share_id;
#endif

	if ((is_invalid_dsp_id(dsp_id)) || (fdmem < 0)
		|| (0ULL == va) || (0ULL == size) || (NULL == vdspiova)) {
		VDSP_ALOGE("param invalid va-0x%lx, size-%ld, vdspiova-0x%p, fdmem-%d, dsp_id-%d\n",
			va, size, vdspiova, fdmem, dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_MMU_MAP, &data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d iova map ioctl failed\n", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_IOC_SMMU_MAP;
	}

	*vdspiova = data.smmuiova;
	VDSP_ALOGD("vdsp%d fdmem-%d,va=0x%lx,size=0x%lx,vdspiova=0x%lx.\n", dsp_id, fdmem, va, size, *vdspiova);

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief smmu unmap
 *
 * @param[in] dsp_id: dsp id, range:\[0,1\]
 * @param[in] fdmem: file descriptor of allocated mem
 * @param[in] va: virtual address of allocated mem
 * @param[in] size: map size
 *
 * @retval HB_VDSP_OK: successful
 * @retval HB_VDSP_PARAM_INVALID: invalid params
 * @retval HB_VDSP_ERR_NOT_INITED: get vdsp mgr error
 * @retval HB_VDSP_ERR_IOC_SMMU_UNMAP: smmu unmap ioctl error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t vdsp_mmu_unmap(int32_t dsp_id,
	int32_t fdmem, int32_t buf_share_id, uint64_t va, uint64_t size)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;
	struct libvdsp_info_smmu_data data = {
		.dsp_id = dsp_id,
		.smmufd = fdmem,
		.va = va,
		.size = size,
		.smmuiova = 0ULL,
	};

#if defined __QNX__
	// Only support unmap with share id in QNX
	data.smmufd = buf_share_id;
#endif

	if ((is_invalid_dsp_id(dsp_id)) || (fdmem < 0)
		|| (0ULL == va) || (0ULL == size)) {
		VDSP_ALOGE("param invalid va-0x%lx, size-%ld, fdmem-%d, dsp_id-%d\n",
			va, size, fdmem, dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	ret = ioctl(ctx->vdsp_fd, VDSP_IOCTL_MMU_UNMAP, &data);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d fdmem-%d,va=0x%lx,size=0x%lx unmap ioctl failed\n", dsp_id, fdmem, va, size);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_IOC_SMMU_UNMAP;
	}
	VDSP_ALOGD("vdsp%d fdmem-%d,va=0x%lx,size=0x%lx.\n", dsp_id, fdmem, va, size);

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_mem_alloc(int32_t dsp_id,
	uint64_t size, int64_t flags, uint64_t *va, uint64_t *vdspiova)
{
	int32_t ret = HB_VDSP_OK;
	hb_mem_common_buf_t hb_common_buf;
	vdsp_mgr_ctx_t *ctx;
	vdsp_tree_node_t *vnode = NULL;
	int32_t buf_fd;
	int32_t buf_share_id;
	uint64_t virt_addr;

	if ((is_invalid_dsp_id(dsp_id))
		|| (0ULL == size) || (NULL == va) || (NULL == vdspiova)) {
		VDSP_ALOGE("param invalid va-0x%p, size-%ld, vdspiova-0x%p, dsp_id-%d\n",
			va, size, vdspiova, dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ret = hb_mem_alloc_com_buf(size, flags, &hb_common_buf);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d hb_mem_alloc_com_buf Failed ret %d\n", dsp_id, ret);
		return HB_VDSP_ERR_ALLOC_COM_BUF;
	}
	buf_fd = hb_common_buf.fd;
	buf_share_id = hb_common_buf.share_id;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	virt_addr = (uint64_t)hb_common_buf.virt_addr;

	ret = vdsp_mmu_map(dsp_id, buf_fd, buf_share_id, virt_addr, size, vdspiova);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d vdspiova map Failed ret %d\n", dsp_id, ret);
		(void)hb_mem_free_buf_with_vaddr(virt_addr);
		return HB_VDSP_ERR_SMMU_MAP;
	}
	*va = virt_addr;

	ret = vdsp_rbtree_create_com_node(&vnode, *vdspiova, virt_addr,
		size, &hb_common_buf, (uint32_t)VDSP_BUF_FLAG_ALLOC);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d rbtree create com node Failed ret %d\n", dsp_id, ret);
		(void)vdsp_mmu_unmap(dsp_id, buf_fd, buf_share_id, virt_addr, size);
		(void)hb_mem_free_buf_with_vaddr(virt_addr);
		return HB_VDSP_ERR_RBTREE_CREATE_NODE;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		(void)vdsp_rbtree_destroy_node(vnode);
		(void)vdsp_mmu_unmap(dsp_id, buf_fd, buf_share_id, virt_addr, size);
		(void)hb_mem_free_buf_with_vaddr(virt_addr);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)pthread_mutex_lock(&g_vdsp_rbtree_mutex[ctx->dsp_id]);
	ret = vdsp_rbtree_insert_node(&ctx->vdsp_rbtree_root, vnode);
	(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[ctx->dsp_id]);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d rbtree insert node Failed ret %d\n", dsp_id, ret);
		(void)vdsp_rbtree_destroy_node(vnode);
		(void)vdsp_mmu_unmap(dsp_id, buf_fd, buf_share_id, virt_addr, size);
		(void)hb_mem_free_buf_with_vaddr(virt_addr);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_RBTREE_INSERT_NODE;
	}

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

static int32_t vdsp_get_graph_buf_fd(
	int32_t dsp_id, uint64_t va, hb_mem_graphic_buf_t *graph_buf, int32_t *buf_fd, int32_t *buf_share_id, int32_t *p_idx)
{
	int32_t ret = HB_VDSP_OK;
	int32_t idx, count;

	count = graph_buf->plane_cnt;

	for (idx = 0; idx < count; idx++) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((va >= (uint64_t)graph_buf->virt_addr[idx])
		   //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		   //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		   && (va < (uint64_t)(graph_buf->virt_addr[idx]+graph_buf->size[idx]))) {
			break;
		}
	}
	if (idx == count) {
		VDSP_ALOGE("vdsp%d va-0x%lx idx=%d.\n", dsp_id, va, idx);
		return HB_VDSP_PARAM_INVALID;
	}
	*buf_fd = graph_buf->fd[(0 == graph_buf->is_contig) ? idx : 0];
	*buf_share_id = graph_buf->share_id[(0 == graph_buf->is_contig) ? idx : 0];
	*p_idx = idx;

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t vdsp_get_buf_info_by_va(
	int32_t dsp_id, uint64_t va,
	hb_mem_buffer_type_t *type, hb_mem_common_buf_t *common_buf, hb_mem_graphic_buf_t *graph_buf,
	int32_t *buf_fd, int32_t *buf_share_id, int32_t *idx)
{
	int32_t ret = HB_VDSP_OK;
	int32_t valid = 0;

	ret = hb_mem_is_valid_buf(va, 1, &valid);
	if (ret != 0) {
		VDSP_ALOGE("vdsp%d hb_mem_is_valid_buf failed ret %d\n", dsp_id, ret);
		return HB_VDSP_PARAM_INVALID;
	}
	if (0 == valid) {
		VDSP_ALOGE("vdsp%d va-0x%lx is invalid\n", dsp_id, va);
		return HB_VDSP_PARAM_INVALID;
	}

	ret = hb_mem_get_buf_type_and_buf_with_vaddr(va, type, common_buf, graph_buf);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d hb_mem_get_buf_type_and_buf_with_vaddr failed ret %d\n", dsp_id, ret);
		return HB_VDSP_ERR_GET_COM_BUF_WITH_VADDR;
	}

	if (HB_MEM_BUFFER_TYPE_COMMON == *type) {
		*buf_fd = common_buf->fd;
		*buf_share_id = common_buf->share_id;
	} else if (HB_MEM_BUFFER_TYPE_GRAPHIC == *type) {
		ret = vdsp_get_graph_buf_fd(dsp_id, va, graph_buf, buf_fd, buf_share_id, idx);
	} else {
		VDSP_ALOGE("vdsp%d va-0x%lx buf type(%d) is invalid\n", dsp_id, va, *type);
		ret = HB_VDSP_PARAM_INVALID;
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t vdsp_mem_free_nonlock(
	int32_t dsp_id, uint64_t va, vdsp_mgr_ctx_t *ctx, vdsp_tree_node_t *vnode, int32_t buf_fd, int32_t buf_share_id)
{
	int32_t ret = HB_VDSP_OK;
	uint64_t size;

	if ((uint32_t)VDSP_BUF_FLAG_JUST_MAP == vnode->flag) {
		VDSP_ALOGE("vdsp%d maybe use hb_vdsp_mmu_unmap\n", dsp_id);
		return HB_VDSP_ERR_MISMATCH_INTERFACE;
	}

	size = vnode->size;

	ret = vdsp_mmu_unmap(dsp_id, buf_fd, buf_share_id, va, size);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d iova unmap Failed ret %d\n", dsp_id, ret);
		return HB_VDSP_ERR_SMMU_UNMAP;
	}

	ret = hb_mem_free_buf_with_vaddr(va);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d unmap ready, free buf Failed ret %d\n", dsp_id, ret);
		return HB_VDSP_ERR_FREE_MEMBUF;
	}

	ret = vdsp_rbtree_erase_node(&ctx->vdsp_rbtree_root, vnode);
	if (ret != 0) {
		VDSP_ALOGE("vdsp%d Fail to erase vdsp rbtree node.\n", dsp_id);
		//return ret;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_mem_free(int32_t dsp_id, uint64_t va)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;
	vdsp_tree_node_t *vnode = NULL;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t common_buf;
	hb_mem_graphic_buf_t graph_buf;
	int32_t buf_fd;
	int32_t buf_share_id;
	int32_t idx = 0;
	pthread_mutex_t *vdsp_rbtree_mutex;

	if ((is_invalid_dsp_id(dsp_id)) || (0ULL == va)) {
		VDSP_ALOGE("param is invalid va-0x%lx, dsp_id-%d\n", va, dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ret = vdsp_get_buf_info_by_va(
		dsp_id, va, &type, &common_buf, &graph_buf, &buf_fd, &buf_share_id, &idx);
	if (HB_VDSP_OK != ret) {
		return ret;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	vdsp_rbtree_mutex = &g_vdsp_rbtree_mutex[dsp_id];
	(void)pthread_mutex_lock(vdsp_rbtree_mutex);
	vnode = vdsp_rbtree_search_node_with_fd(&ctx->vdsp_rbtree_root, buf_fd);
	if (NULL == vnode) {
		VDSP_ALOGE("vdsp%d Fail to find buf with va 0x%lx.\n", dsp_id, va);
		ret = HB_VDSP_ERR_RBTREE_SEARCH_NODE;
	} else {
		ret = vdsp_mem_free_nonlock(dsp_id, va, ctx, vnode, buf_fd, buf_share_id);
	}
	(void)pthread_mutex_unlock(vdsp_rbtree_mutex);

	vdsp_mgr_dec_ref(ctx);

	if (ret !=0) {
		return ret;
	}

	ret = vdsp_rbtree_destroy_node(vnode);
	if (ret != 0) {
		VDSP_ALOGE("vdsp%d Fail to destroy vdsp rbtree node.\n", dsp_id);
		//return ret;
	}

	return ret;
}

static uint64_t p_2_uint64_t(uint8_t *p)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	return (uint64_t)p;
}

static bool check_va_in_range(uint64_t va, uint64_t va_start, uint64_t size)
{
	return (va_start <= va && va < (va_start + size));
}

static bool check_va_size_in_range(
	uint64_t va, uint64_t va_size, uint64_t va_start, uint64_t va_start_size)
{
	return check_va_in_range(va, va_start, va_start_size)
		&& check_va_in_range(va+va_size-1u, va_start, va_start_size);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static uint64_t get_hbmem_offset_by_va(
	int32_t dsp_id, uint64_t va, hb_mem_buffer_type_t type,
	hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf)
{
	uint64_t offset = 0;

	switch ((int32_t)type) {
	case (int32_t)HB_MEM_BUFFER_TYPE_COMMON:
		if (check_va_in_range(va, p_2_uint64_t(com_buf->virt_addr), com_buf->size)) {
			offset = va - p_2_uint64_t(com_buf->virt_addr);
		} else {
			VDSP_ALOGE("vdsp%d va(0x%lx) out of range[%p,%p)\n",
				dsp_id, va, com_buf->virt_addr, &com_buf->virt_addr[com_buf->size]);
		}
		break;
	case (int32_t)HB_MEM_BUFFER_TYPE_GRAPHIC: {
		int i = 0;
		for (; i < graph_buf->plane_cnt; i++) {
			if (check_va_in_range(va, p_2_uint64_t(graph_buf->virt_addr[i]), graph_buf->size[i])) {
				offset = va - p_2_uint64_t(graph_buf->virt_addr[(0 == graph_buf->is_contig) ? i : 0]);
				break;
			}
		}
		if (i == graph_buf->plane_cnt) {
			VDSP_ALOGE("vdsp%d va(0x%lx) cannot find from graph_buf\n", dsp_id, va);
		}
		break;
	}
	default:
		VDSP_ALOGW("vdsp%d get hbmem offset cannot handle type:%d\n", dsp_id, type);
		break;
	}

	return offset;
}

// get hbmem buf owner base info: buf start va and the whole buf size
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t get_hbmem_base_info_by_va(
	int32_t dsp_id, uint64_t va, hb_mem_buffer_type_t type,
	hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf,
	uint64_t *va_base, uint64_t *va_size)
{
	int32_t ret = HB_VDSP_PARAM_INVALID;

	switch ((int32_t)type) {
	case (int32_t)HB_MEM_BUFFER_TYPE_COMMON:
		if (check_va_in_range(va, p_2_uint64_t(com_buf->virt_addr), com_buf->size)) {
			*va_base = p_2_uint64_t(com_buf->virt_addr);
			*va_size = com_buf->size;
			ret = HB_VDSP_OK;
		} else {
			VDSP_ALOGE("vdsp%d va(0x%lx) out of range[%p,%p)\n",
				dsp_id, va, com_buf->virt_addr, &com_buf->virt_addr[com_buf->size]);
		}
		break;
	case (int32_t)HB_MEM_BUFFER_TYPE_GRAPHIC: {
		int32_t i = 0;
		if (0 != graph_buf->is_contig) {  // map the whole buf once
			uint8_t *va0 = graph_buf->virt_addr[0];
			uint64_t total_size = 0;
			for (; i < graph_buf->plane_cnt; i++) {
				total_size += graph_buf->size[i];
			}
			if (check_va_in_range(va, p_2_uint64_t(va0), total_size)) {
				*va_base = p_2_uint64_t(va0);
				*va_size = total_size;
				ret = HB_VDSP_OK;
			}
			break;
		}
		for (; i < graph_buf->plane_cnt; i++) {
			if (check_va_in_range(va, p_2_uint64_t(graph_buf->virt_addr[i]), graph_buf->size[i])) {
				*va_base = p_2_uint64_t(graph_buf->virt_addr[i]);
				*va_size = graph_buf->size[i];
				ret = HB_VDSP_OK;
				break;
			}
		}
		if (i == graph_buf->plane_cnt) {
			VDSP_ALOGE("vdsp%d va(0x%lx) cannot find from graph_buf\n", dsp_id, va);
		}
		break;
	}
	default:
		VDSP_ALOGW("vdsp%d get hbmem offset cannot handle type:%d\n", dsp_id, type);
		break;
	}

	return ret;
}

static bool vdsp_node_check_va_size_is_valid(
	int32_t dsp_id, uint64_t va, uint64_t size, const vdsp_tree_node_t *vnode)
{
	bool ret = false;
	hb_mem_buffer_type_t type = vnode->type;

	if (type == HB_MEM_BUFFER_TYPE_COMMON) {
		// virt_addr <= [va, va+size) < virt_addr+size
		ret = check_va_size_in_range(va, size, p_2_uint64_t(vnode->buf.com_buf.virt_addr), vnode->buf.com_buf.size);
	} else if (type == HB_MEM_BUFFER_TYPE_GRAPHIC) {
		for (int i = 0; i < vnode->buf.graph_buf.plane_cnt; i++) {
			// virt_addr[i] <= [va, va+size) < virt_addr[i]+size[i]
			if (check_va_size_in_range(va, size, p_2_uint64_t(vnode->buf.graph_buf.virt_addr[i]), vnode->buf.graph_buf.size[i])) {
				ret = true;
				break;
			}
		}
	} else {
		VDSP_ALOGW("vdsp%d unsupport type:%d\n", dsp_id, type);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t hb_vdsp_mmu_map_internal(
	vdsp_mgr_ctx_t *ctx, int32_t dsp_id, uint64_t va, uint64_t size, uint64_t *vdspiova)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_tree_node_t *vnode = NULL;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t common_buf;
	hb_mem_graphic_buf_t graph_buf;
	int32_t idx = 0;
	int32_t buf_fd = -1;
	int32_t buf_share_id = -1;
	uint64_t offset = 0;
	uint64_t vdspiova_base = 0x0;
	uint64_t va_base = va;
	uint64_t va_map_size = size;

	// 1. get hbmem buf info via va
	ret = vdsp_get_buf_info_by_va(
		dsp_id, va, &type, &common_buf, &graph_buf, &buf_fd, &buf_share_id, &idx);
	if (HB_VDSP_OK != ret) {
		return ret;
	}

	// 2. quick map: try get node by buf_fd to support map same buf multiple times from app
	(void)pthread_mutex_lock(&g_vdsp_rbtree_mutex[dsp_id]);
	vnode = vdsp_rbtree_search_node_with_fd(&ctx->vdsp_rbtree_root, buf_fd);
	if (NULL != vnode) {
		// if found should check whether range[va, va+size) is valid
		if (!vdsp_node_check_va_size_is_valid(dsp_id, va, size, vnode)) {
			VDSP_ALOGE("vdsp%d buf_fd:%d va:0x%lx+size:0x%lx is invalid\n", dsp_id, buf_fd, va, size);
			ret = HB_VDSP_PARAM_INVALID;
		} else {
			offset = get_hbmem_offset_by_va(dsp_id, va, type, &common_buf, &graph_buf);
			*vdspiova = vnode->iova_base + offset;
			VDSP_ALOGD("vdsp%d buf_fd:%d va:0x%lx vdspiova:0x%lx with offset:0x%lx, ref-cnt:%d\n",
				dsp_id, buf_fd, va, *vdspiova, offset, vnode->ref_cnt);
			ret = vdsp_node_add_mapping_info(vnode, va);
			if (ret != HB_VDSP_OK) {
				VDSP_ALOGW("vdsp%d add mapping info fail:%d\n", dsp_id, ret);
			}
			vnode->ref_cnt++;
			ret = HB_VDSP_OK;
		}
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		return ret;
	}

	// 3. get buf base info: buf va start and whole buf size
	ret = get_hbmem_base_info_by_va(
		dsp_id, va, type, &common_buf, &graph_buf, &va_base, &va_map_size);
	if (ret < 0) {
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		VDSP_ALOGE("vdsp%d buf_fd:%d va:0x%lx+size:0x%lx is invalid\n", dsp_id, buf_fd, va, size);
		return HB_VDSP_PARAM_INVALID;
	}
	// 3.1 verifty input param va and size
	if (!check_va_size_in_range(va, size, va_base, va_map_size)) {
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		VDSP_ALOGE("vdsp%d buf_fd:%d va:0x%lx+size:0x%lx out of range(0x%lx,+0x%lx)\n",
			dsp_id, buf_fd, va, size, va_base, va_map_size);
		return HB_VDSP_PARAM_INVALID;
	}

	// 4. do real map by driver
	//    NOTE: always map with va_base(driver map once and api query multi-time)
	ret = vdsp_mmu_map(dsp_id, buf_fd, buf_share_id, va_base, va_map_size, &vdspiova_base);
	if (ret < 0) {
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		VDSP_ALOGE("vdsp%d va_base:0x%lx map failed ret %d\n", dsp_id, va_base, ret);
		return HB_VDSP_ERR_SMMU_MAP;
	}
	offset = get_hbmem_offset_by_va(dsp_id, va, type, &common_buf, &graph_buf);
	*vdspiova = vdspiova_base + offset;

	// 5. create node and insert into node tree
	if (HB_MEM_BUFFER_TYPE_COMMON == type) {
		ret = vdsp_rbtree_create_com_node(&vnode, vdspiova_base, va_base,
			va_map_size, &common_buf, (uint32_t)VDSP_BUF_FLAG_JUST_MAP);
	}
	if (HB_MEM_BUFFER_TYPE_GRAPHIC == type) {
		ret = vdsp_rbtree_create_graph_node(&vnode, vdspiova_base, va_base,
			va_map_size, &graph_buf, idx, (uint32_t)VDSP_BUF_FLAG_JUST_MAP);
	}

	if (ret < 0) {
		VDSP_ALOGE("vdsp%d rbtree create com node failed ret %d\n", dsp_id, ret);
		(void)vdsp_mmu_unmap(dsp_id, buf_fd, buf_share_id, va_base, va_map_size);
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		return HB_VDSP_ERR_RBTREE_CREATE_NODE;
	}

	ret = vdsp_node_add_mapping_info(vnode, va);
	if (ret != HB_VDSP_OK) {
		VDSP_ALOGW("vdsp%d add mapping info fail:%d\n", dsp_id, ret);
	}
	ret = vdsp_rbtree_insert_node(&ctx->vdsp_rbtree_root, vnode);
	(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d rbtree insert node failed ret %d\n", dsp_id, ret);
		(void)vdsp_rbtree_destroy_node(vnode);
		(void)vdsp_mmu_unmap(dsp_id, buf_fd, buf_share_id, va_base, va_map_size);
		return HB_VDSP_ERR_RBTREE_INSERT_NODE;
	}
	VDSP_ALOGD("vdsp%d buf_fd:%d va_base:0x%lx map_size:0x%lx, iova:0x%lx with offset:0x%lx, ref-cnt:%d\n",
		dsp_id, buf_fd, va_base, va_map_size, *vdspiova, offset, vnode->ref_cnt);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_mmu_map(int32_t dsp_id, uint64_t va, uint64_t size, uint64_t *vdspiova)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;

	if ((is_invalid_dsp_id(dsp_id))
		|| (0ULL == va) || (0ULL == size) || (NULL == vdspiova)) {
		VDSP_ALOGE("param invalid va-0x%lx, size-%ld, vdspiova-0x%p, dsp_id-%d\n",
			va, size, vdspiova, dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	ret = hb_vdsp_mmu_map_internal(ctx, dsp_id, va, size, vdspiova);

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

static uint64_t vdsp_mmu_unmap_adjust_va(vdsp_tree_node_t *vnode, uint64_t va)
{
	uint64_t ret = va;

	if (check_va_in_range(va, vnode->virt_addr, vnode->size)
		&& (va != vnode->virt_addr)) {
		ret = vnode->virt_addr;
		VDSP_ALOGD("buf_fd:%d mmu_unmap adjust va:0x%lx->0x%lx\n",
			vnode->buf_fd, va, ret);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_mmu_unmap(int32_t dsp_id, uint64_t va)
{
	int32_t ret = HB_VDSP_OK;
	int32_t buf_fd;
	int32_t buf_share_id;
	uint64_t size;
	vdsp_tree_node_t *vnode = NULL;
	vdsp_mgr_ctx_t *ctx;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t common_buf;
	hb_mem_graphic_buf_t graph_buf;
	int32_t idx = 0;

	if ((is_invalid_dsp_id(dsp_id)) || (0ULL == va)) {
		VDSP_ALOGE("param is invalid va-0x%lx, dsp_id-%d\n", va, dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ret = vdsp_get_buf_info_by_va(dsp_id, va, &type, &common_buf, &graph_buf, &buf_fd, &buf_share_id, &idx);
	if (HB_VDSP_OK != ret) {
		return ret;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)pthread_mutex_lock(&g_vdsp_rbtree_mutex[dsp_id]);
	vnode = vdsp_rbtree_search_node_with_fd(&ctx->vdsp_rbtree_root, buf_fd);
	if (NULL == vnode) {
		VDSP_ALOGE("vdsp%d Fail to find buf with va 0x%lx.\n", dsp_id, va);
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_RBTREE_SEARCH_NODE;
	}
	if ((uint32_t)VDSP_BUF_FLAG_ALLOC == vnode->flag) {
		VDSP_ALOGE("vdsp%d maybe use hb_vdsp_mem_free\n", dsp_id);
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_MISMATCH_INTERFACE;
	}

	VDSP_ALOGD("vdsp%d buf_fd:%d va:0x%lx, before unmap ref-cnt:%d\n",
		dsp_id, buf_fd, va, vnode->ref_cnt);
	ret = vdsp_node_remove_mapping_info(vnode, va);
	if (ret < 0) {
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_PARAM_INVALID;
	}
	if (vnode->ref_cnt > 1) {
		vnode->ref_cnt--;
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_OK;
	}

	va = vdsp_mmu_unmap_adjust_va(vnode, va);
	size = vnode->size;

	ret = vdsp_mmu_unmap(dsp_id, buf_fd, buf_share_id, va, size);
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d vdsp_mmu_unmap buf_fd:%d Failed ret %d\n", dsp_id, buf_fd, ret);
		(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_SMMU_UNMAP;
	}

	ret = vdsp_rbtree_erase_node(&ctx->vdsp_rbtree_root, vnode);
	if (ret != 0) {
		VDSP_ALOGE("vdsp%d Fail to erase vdsp rbtree node.\n", dsp_id);
		//return ret;
	}

	(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);

	ret = vdsp_rbtree_destroy_node(vnode);
	if (ret != 0) {
		VDSP_ALOGE("vdsp%d Fail to destroy vdsp rbtree node.\n", dsp_id);
		//return ret;
	}

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_init(int32_t dsp_id)
{
	int32_t ret = HB_VDSP_OK;
	char devname[VDSP_PATH_BUF_SIZE] = {0};
	vdsp_mgr_ctx_t *ctx;

	VDSP_ALOGD("vdsp%d entry.\n", dsp_id);
	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	(void)pthread_mutex_lock(&g_vdsp_mgr_mutex[dsp_id]);
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	if (g_vdsp_mgr_ctx[dsp_id] != NULL) {
		g_vdsp_mgr_ctx[dsp_id]->open_cnt++;
		(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[dsp_id]);
		VDSP_ALOGD("vdsp%d has been inited.\n", dsp_id);
		return ret;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	ctx = (vdsp_mgr_ctx_t *)malloc(sizeof(*ctx));
	if (ctx == NULL) {
		(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[dsp_id]);
		VDSP_ALOGE("vdsp%d Fail to allocate ctx.\n", dsp_id);
		return HB_VDSP_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(ctx, 0x00, sizeof(*ctx));

	(void)snprintf(devname, sizeof(devname), "%s%d", VDSP_DEVICE_NAME, dsp_id);
	ctx->vdsp_fd = open(devname, O_RDWR);
	if (ctx->vdsp_fd < 0) {
		int32_t errno_ = errno;
		VDSP_ALOGE("vdsp%d Fail to open %s err:%s\n", dsp_id, devname, strerror(errno_));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ctx);
		(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[dsp_id]);
		return HB_VDSP_OPEN_DEV_ERR;
	}

	ctx->dsp_id = dsp_id;
	ctx->open_cnt = 1;
	ctx->vdsp_rbtree_root = VDSP_RB_ROOT;
	vdsp_mgr_inc_ref(ctx);
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	g_vdsp_mgr_ctx[dsp_id] = ctx;
	(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[dsp_id]);

	ret = hb_vdsp_check_version(dsp_id);
	if (ret != HB_VDSP_OK) {
		VDSP_ALOGE("vdsp%d check version failed.\n", dsp_id);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_CHECK_VERSION;
	}

	ret = hb_mem_module_open();
	if (ret < 0) {
		VDSP_ALOGE("vdsp%d hb_mem_module_open failed %d\n", dsp_id, ret);
		vdsp_mgr_dec_ref(ctx);
		return HB_VDSP_ERR_INIT;
	}

	return ret;
}

/**
 * @NO{S05E06C01U}
 * @ASIL{B}
 * @brief clean buffer from rbtree
 *
 * @param[in] dsp_id: dsp id, range:\[0,1\]
 *
 * @retval HB_VDSP_OK: successful
 * @retval HB_VDSP_PARAM_INVALID: invalid params
 * @retval HB_VDSP_ERR_NOT_INITED: get vdsp mgr error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t vdsp_rbtree_erase_destroy_unmap_free_all(int32_t dsp_id)
{
	int32_t ret = HB_VDSP_OK;
	int32_t final_ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;
	struct vdsp_rb_node *rb_nd;
	vdsp_tree_node_t *vnode = NULL;
	int32_t buf_fd;
	uint64_t virt_addr;
	uint64_t size;

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init.\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	(void)pthread_mutex_lock(&g_vdsp_rbtree_mutex[dsp_id]);
	while ((rb_nd = vdsp_rb_first(&ctx->vdsp_rbtree_root)) != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		vnode = container_of(rb_nd, vdsp_tree_node_t, vdsprbnode);
		buf_fd = vnode->buf_fd;
		virt_addr = vnode->virt_addr;
		size = vnode->size;

		ret = vdsp_mmu_unmap(dsp_id, buf_fd, vnode->buf_share_id, virt_addr, size);
		VDSP_ALOGD("vdsp%d fd-%d, va=0x%lx, size=0x%lx.\n", dsp_id, buf_fd, virt_addr, size);
		if (ret < 0) {
			// here should not happen
			VDSP_ALOGE("vdsp%d vdsp_mmu_unmap Failed ret %d\n", dsp_id, ret);
			final_ret = ret;
		}

		if ((uint32_t)VDSP_BUF_FLAG_ALLOC == vnode->flag) {
			ret = hb_mem_free_buf(buf_fd);
			if (ret < 0) {
				// here should not happen
				VDSP_ALOGE("vdsp%d hb_mem_free_buf Failed ret %d\n", dsp_id, ret);
				final_ret = ret;
			}
		}

		ret = vdsp_rbtree_erase_node(&ctx->vdsp_rbtree_root, vnode);
		if (ret != 0) {
			// here should not happen
			VDSP_ALOGE("vdsp%d Fail to erase vdsp rbtree node.\n", dsp_id);
			final_ret = ret;
		}

		ret = vdsp_rbtree_destroy_node(vnode);
		if (ret != 0) {
			// here should not happen
			VDSP_ALOGE("vdsp%d Fail to destroy vdsp rbtree node.\n", dsp_id);
			final_ret = ret;
		}
	}
	(void)pthread_mutex_unlock(&g_vdsp_rbtree_mutex[dsp_id]);

	vdsp_mgr_dec_ref(ctx);

	return final_ret;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_deinit(int32_t dsp_id)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;

	VDSP_ALOGD("vdsp%d entry.\n", dsp_id);

	if (is_invalid_dsp_id(dsp_id)) {
		VDSP_ALOGE("dsp_id error, dsp_id = %d\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	(void)pthread_mutex_lock(&g_vdsp_mgr_mutex[dsp_id]);
	ctx = g_vdsp_mgr_ctx[dsp_id];
	if ((ctx == NULL) || (ctx->open_cnt <= 0)) {
		(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[dsp_id]);
		VDSP_ALOGE("vdsp%d has been deinited.\n", dsp_id);
		return HB_VDSP_ERR_DEINIT;
	}
	ctx->open_cnt--;
	(void)pthread_mutex_unlock(&g_vdsp_mgr_mutex[dsp_id]);

	if (ctx->open_cnt == 0) {
		// we should release all the rbtree node and unmap&free buffer
		ret = vdsp_rbtree_erase_destroy_unmap_free_all(dsp_id);
		if (ret < 0) {
			VDSP_ALOGE("vdsp%d rbtree_erase_destroy_unmap_free_all Failed-%d\n", dsp_id, ret);
		}
		vdsp_mgr_dec_ref(ctx);
		(void)hb_mem_module_close();
		VDSP_ALOGD("vdsp%d hb_mem_module_close.\n", dsp_id);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
const char* hb_vdsp_strerror(int32_t errcode)
{
	const char *ret = "unknown errcode";
	static const struct {
		int32_t errcode;
		const char *str;
	} str_table[] = {
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define ERR_STR(name) { HB_VDSP_##name, #name }
		ERR_STR(OK),
		ERR_STR(OPEN_DEV_ERR),
		ERR_STR(START_IOCTL_ERR),
		ERR_STR(STOP_IOCTL_ERR),
		ERR_STR(GET_STATUS_IOCTL_ERR),
		ERR_STR(RESET_IOCTL_ERR),
		ERR_STR(PARAM_INVALID),
		ERR_STR(SET_PATH_ERR),
		ERR_STR(SET_NAME_ERR),
		ERR_STR(CLOSE_DEV_ERR),
		ERR_STR(ERR_IOC_GET_VERSION_INFO),
		ERR_STR(ERR_IOC_MEM_ALLOC),
		ERR_STR(ERR_IOC_MEM_FREE),
		ERR_STR(ERR_IOC_SMMU_MAP),
		ERR_STR(ERR_IOC_SMMU_UNMAP),
		ERR_STR(ERR_INIT),
		ERR_STR(ERR_DEINIT),
		ERR_STR(ERR_NOT_INITED),
		ERR_STR(ERR_ALLOC_COM_BUF),
		ERR_STR(ERR_FREE_MEMBUF),
		ERR_STR(ERR_GET_COM_BUF_WITH_VADDR),
		ERR_STR(ERR_SMMU_MAP),
		ERR_STR(ERR_SMMU_UNMAP),
		ERR_STR(ERR_CHECK_VERSION),
		ERR_STR(ERR_INSUFFICIENT_MEM),
		ERR_STR(ERR_MISMATCH_INTERFACE),
		ERR_STR(ERR_RBTREE_CREATE_NODE),
		ERR_STR(ERR_RBTREE_INSERT_NODE),
		ERR_STR(ERR_RBTREE_SEARCH_NODE),
		ERR_STR(ERR_MSG_NOT_ENABLE),
		ERR_STR(ERR_MSG_TIMEOUT),
		ERR_STR(ERR_MSG_ABORT),
		ERR_STR(ERR_MSG_INVALID),
		ERR_STR(ERR_MSG_IPCF_SEND_FAIL),
		ERR_STR(ERR_MSG_IPCF_RECV_FAIL),
		ERR_STR(ERR_MSG_IPCF_RECV_OVERFLOW),
#undef ERR_STR
	};

	for (uint32_t idx = 0; idx < sizeof(str_table)/sizeof(str_table[0]); ++idx) {
		if (errcode == str_table[idx].errcode) {
			ret = str_table[idx].str;
			break;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_msg_connection_create(int32_t dsp_id)
{
	int32_t rc;
	int32_t ret = (int32_t)HB_VDSP_OK;
	int32_t msg_mode = 1;

	vdsp_mgr_ctx_t *ctx;

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d cannot create msg connection with due to not init\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	rc = ioctl(ctx->vdsp_fd, VDSP_IOCTL_MSG_CONNECTION_CREATE, &msg_mode);
	if (rc < 0) {
		VDSP_ALOGE("vdsp%d failed to ioctl msg connection create\n", dsp_id);
		ret = HB_VDSP_ERR_MSG_INVALID;
	}

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_msg_connection_destroy(int32_t dsp_id)
{
	int32_t rc;
	int32_t ret = (int32_t)HB_VDSP_OK;
	int32_t msg_mode = 1;

	vdsp_mgr_ctx_t *ctx;

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d cannot destroy msg connection with due to not init\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	rc = ioctl(ctx->vdsp_fd, VDSP_IOCTL_MSG_CONNECTION_DESTROY, &msg_mode);
	if (rc < 0) {
		VDSP_ALOGE("vdsp%d failed to ioctl msg connection destroy\n", dsp_id);
		ret = HB_VDSP_ERR_MSG_INVALID;
	}

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_get_msg_status(int32_t dsp_id, int32_t *msg_status)
{
	int32_t rc;
	int32_t ret = (int32_t)HB_VDSP_OK;
	int32_t status = 0;

	vdsp_mgr_ctx_t *ctx;

	if (msg_status == NULL) {
		VDSP_ALOGE("vdsp%d get msg status with invalid param\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d get msg status with due to not init\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	rc = ioctl(ctx->vdsp_fd, VDSP_IOCTL_MSG_STATUS_GET, &status);
	if (rc == 0) {
		*msg_status = status;
	} else {
		VDSP_ALOGE("vdsp%d failed to ioctl msg status get\n", dsp_id);
		ret = HB_VDSP_ERR_MSG_INVALID;
	}

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

static int32_t ioctl_msg(int32_t fd, unsigned long request, struct vdsp_msg_hdr *msg_hdr)
{
	int32_t ret = HB_VDSP_OK;
#if defined __QNX__
	int32_t __ret_value = 0;
	size_t total_size = sizeof(*msg_hdr) + msg_hdr->payload_size;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = devctl(fd, request, msg_hdr, total_size, &__ret_value);
	ret = (ret == EOK) ? __ret_value : -ret;
	errno = -ret;
#else
	ret = ioctl(fd, request, msg_hdr);
#endif
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
int32_t hb_vdsp_msg_send(int32_t dsp_id, const struct hb_vdsp_user_msg *user_msg, size_t msg_size)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;
	struct vdsp_msg_hdr *msg_hdr;
	size_t total_size = sizeof(struct vdsp_msg_hdr) + msg_size;

	if (NULL == user_msg) {
		VDSP_ALOGE("vdsp%d msg send with invalid user_msg\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	if (msg_size < sizeof(*user_msg)) {
		VDSP_ALOGE("vdsp%d msg recv with invalid msg_size(%ld)\n", dsp_id, msg_size);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	msg_hdr = (struct vdsp_msg_hdr *)malloc(total_size);
	if (NULL == msg_hdr) {
		vdsp_mgr_dec_ref(ctx);
		VDSP_ALOGE("vdsp%d fail to allocate send buf\n", dsp_id);
		return HB_VDSP_ERR_INSUFFICIENT_MEM;
	}

	memset(msg_hdr, 0, sizeof(*msg_hdr));
	memcpy((void *)msg_hdr->payload, (const void *)user_msg, msg_size);
	msg_hdr->payload_size = (uint32_t)msg_size;
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = ioctl_msg(ctx->vdsp_fd, VDSP_IOCTL_MSG_SEND, msg_hdr);
	if (ret < 0) {
		if (errno == EINVAL) {
			ret = HB_VDSP_ERR_MSG_NOT_ENABLE;
		} else {
			ret = HB_VDSP_ERR_MSG_IPCF_SEND_FAIL;
		}
		VDSP_ALOGE("vdsp%d msg send failed with ret:%d(%s)\n",
			dsp_id, ret, hb_vdsp_strerror(ret));
	} else {
		ret = HB_VDSP_OK;
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(msg_hdr);

	vdsp_mgr_dec_ref(ctx);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vdsp_msg_recv(
	int32_t dsp_id, struct hb_vdsp_user_msg *user_msg, size_t msg_size, int32_t timeout)
{
	int32_t ret = HB_VDSP_OK;
	vdsp_mgr_ctx_t *ctx;
	struct vdsp_msg_hdr *msg_hdr;
	size_t total_size = sizeof(struct vdsp_msg_hdr) + msg_size;

	if (NULL == user_msg) {
		VDSP_ALOGE("vdsp%d msg recv with invalid user_msg\n", dsp_id);
		return HB_VDSP_PARAM_INVALID;
	}

	if (msg_size < sizeof(*user_msg)) {
		VDSP_ALOGE("vdsp%d msg recv with invalid msg_size(%ld)\n", dsp_id, msg_size);
		return HB_VDSP_PARAM_INVALID;
	}

	ctx = vdsp_mgr_get_ctx(dsp_id);
	if (ctx == NULL) {
		VDSP_ALOGE("vdsp%d not init\n", dsp_id);
		return HB_VDSP_ERR_NOT_INITED;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	msg_hdr = (struct vdsp_msg_hdr *)malloc(total_size);
	if (NULL == msg_hdr) {
		vdsp_mgr_dec_ref(ctx);
		VDSP_ALOGE("vdsp%d fail to allocate recv buf\n", dsp_id);
		return HB_VDSP_ERR_INSUFFICIENT_MEM;
	}

	memset(msg_hdr, 0, sizeof(*msg_hdr));
	msg_hdr->payload_size = (uint32_t)msg_size;
	msg_hdr->timeout = timeout;
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = ioctl_msg(ctx->vdsp_fd, VDSP_IOCTL_MSG_RECV, msg_hdr);
	if (ret < 0) {
		if (errno == EINVAL) {
			ret = HB_VDSP_ERR_MSG_NOT_ENABLE;
		} else if (errno == ETIMEDOUT) {
			ret = HB_VDSP_ERR_MSG_TIMEOUT;
		} else if (errno == EOVERFLOW) {
			ret = HB_VDSP_ERR_MSG_IPCF_RECV_OVERFLOW;
		} else if (errno == EIO) {
			ret = HB_VDSP_ERR_MSG_ABORT;
		} else {
			ret = HB_VDSP_ERR_MSG_IPCF_RECV_FAIL;
		}
	} else {
		if (ret > (int32_t)msg_size) {
			ret = HB_VDSP_ERR_MSG_IPCF_RECV_OVERFLOW;
		} else if (ret != 0) {
			memcpy((void *)user_msg, (const void *)msg_hdr->payload, (size_t)ret);
		} else {
			VDSP_ALOGE("vdsp%d msg recv failed with invalid ret(%d)\n", dsp_id, ret);
			ret = HB_VDSP_ERR_MSG_INVALID;
		}
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(msg_hdr);

	vdsp_mgr_dec_ref(ctx);

	if (ret < 0) {
		VDSP_ALOGE("vdsp%d msg recv failed with ret:%d(%s)\n",
			dsp_id, ret, hb_vdsp_strerror(ret));
	}

	return ret;
}
