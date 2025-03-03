/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef HB_VDSP_TEST_COMMON_H
#define HB_VDSP_TEST_COMMON_H

#include <stdint.h>
#include <stddef.h>
#include "hb_vdsp_mgr.h"
// #include <sys/syscall.h>
#include "common_log.h"
// #define gettid() syscall(SYS_gettid)

#ifdef __cplusplus
extern "C" {
#endif		/* __cplusplus */

#define MAX_FILE_PATH				256
#define MD5_SIZE					16
#define RPMSG_SIZE					(64)
#define VDSP_TIMEOUT				(60000)

extern int32_t mGlobalUserWidth;
extern int32_t mGlobalUserHeight;
extern int32_t mGlobalTestTime;
extern int32_t mGlobalLog;
extern int32_t mGlobalThreadNum;
extern int32_t mGlobalLoopTimes;	//loop time
extern int32_t mGlobalTimeOut;	//mirco second
extern int32_t mGlobalSleepTime;	//second

extern int32_t g_i_vdsp_id;
extern char g_str_vdsp_pathname[MAX_FILE_PATH];
extern char g_str_yuv_pathname[MAX_FILE_PATH];
extern char g_str_flipyuv_pathname[MAX_FILE_PATH];
extern uint64_t g_u_size;
extern uint64_t g_p_va;
extern uint64_t g_p_iova;
extern uint64_t g_p_va2;
extern uint64_t g_p_iova2;

enum rproc_state {
	RPROC_OFFLINE	= 0,
	RPROC_SUSPENDED	= 1,
	RPROC_RUNNING	= 2,
	RPROC_CRASHED	= 3,
	RPROC_DELETED	= 4,
	RPROC_DETACHED	= 5,
	RPROC_RUNNING_INDEPENDENT = 6,
	RPROC_LAST	= 7,
};

#define VDSP_BOOT_MODE_SYNC					(-1)
#define VDSP_BOOT_MODE_ASYNC				(0)

#define HB_VDSP_SYS_FWPATH						"/sys/module/firmware_class/parameters"
#define HB_VDSP_SYS_FWNAME						"path"
#define HB_VDSP_SYS_RPROC						"/sys/class/remoteproc/remoteproc"
#define HB_VDSP_SYS_RPROC_FWNAME				"firmware"
#define HB_VDSP_SYS_RPROC_STATE					"state"
#define HB_VDSP_SYS_RPROC_STATE_START			"start"
#define HB_VDSP_SYS_RPROC_STATE_STOP			"stop"
#define HB_VDSP_SYS_RPROC_VERSION				"version"

int32_t rpmsg_test(char *buf);
int32_t rpmsg_test_norecv(char *buf);

int32_t do_sys_command(int32_t isrd, char *strsyspath, char *strsysname, char *strvalue);
int32_t do_hbmem_sys_command(int64_t heap_mask);
int32_t read_yuv_nv12(char *yuvpathname, void *nv12buf, uint32_t yuv_size);
int32_t write_yuv_nv12(char *yuvpathname, void *nv12buf, uint32_t yuv_size);

#ifdef __cplusplus
}

#define VDSP_TAG "VDSP_TEST"

// Ensure macros do not end with backslash
#define FAIL_IF(expression, format, ...)                     \
    if (expression) {                                        \
        test_err(VDSP_TAG, format, ##__VA_ARGS__);          \
        return -1;                                           \
    }   

#endif	/* __cplusplus */
#endif	/* HB_VDSP_TEST_COMMON_H */                                                     
