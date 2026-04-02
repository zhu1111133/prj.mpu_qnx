//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_st_api.h
 *
 * @NO{S21E05C02}
 * @ASIL{B}
 * @Requirement ID {SYSSW-S21E05C02-00035}
 */

#ifndef HB_SB_API_H
#define HB_SB_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include <openssl/evp.h>
#include <openssl/engine.h>
#include "openssl/err.h"
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <unistd.h>

#include "hb_st_key_manager.h"
#include "hb_secure_save.h"
#include "hb_secure_storage_host.h"
#include "hb_key_manager.h"
#include "tee_client_api.h"

#include <log.h>

#define BYTE_ALIGN(x,a)				(((x) + ((a) - 1)) & (~((a) - 1)))	/**< byte alignment x: data length a: alignment bytes */
#define FILE_NAME_USABLE_MAX_LEN 		90u	/**< file max name length*/
#define PREFIX_MAX_LEN 				90u	/**< prefix max length */
#define DEFAULT_LOCK_TYPE			0
#define FCNTL_LOCK_FILE				"/userdata/storage_fcntl"
#define IMP_ENCKEY_MAGIC 0x0a94b3d6
#define SUPPORT_CIPHER_NUM			9u
#define SUPPORT_HASH_NUM			3u

typedef struct hb_st_mutex {
	pthread_mutex_t plock;
	struct {
		int32_t fd;
		struct flock st_flock;
	};
} hb_st_mutex;

extern hb_st_mutex s_file_lock;	/* 存储和读取都上锁 */
extern char s_sercuremainprefix[PREFIX_MAX_LEN];/* 主存储目录，保存用户指定目录或者默认目录 */
extern char s_sercurebackupprefix[PREFIX_MAX_LEN];/* 备存储目录，保存用户指定目录或者默认目录 */
extern bool s_backupfile_flag; /* 是否使用主备文件备份 默认使用 */
extern bool s_completeinit_flag; /* 判断是否已初始化 默认未初始化 */
extern int32_t s_init_count;
extern pthread_mutex_t init_lock;


int32_t hb_st_mutex_init(hb_st_mutex *file_lock);
int32_t hb_st_mutex_destroy(hb_st_mutex *file_lock);

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int64_t hb_st_key_init(const char *main_prefix, const char *backup_prefix);
void hb_st_get_rand(char *buffer, size_t buflen);
int64_t hb_st_file_encrypt(hb_key_meta_data *file_data, unsigned char **buffer, size_t *buflen);
int64_t hb_st_file_decrypt(unsigned char *buffer, size_t buflen, const hb_key_meta_data *file_data);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int64_t hb_st_key_deinit(void);

#ifdef __cplusplus
}
#endif

#endif //HB_SB_API_H
