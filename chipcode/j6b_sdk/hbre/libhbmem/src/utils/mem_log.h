/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_MEM_LOG_H
#define HB_MEM_LOG_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
	void mem_osal_log(int32_t level, const char *format, ...);

	#define MEMLOG mem_osal_log
	enum {NONE = 0, INFO, WARN, ERR, TRACE, MAX_LOG_LEVEL};

#define ydb(fmt, ...) printf("[green] %s:%d: " fmt "\n", __func__, __LINE__, ##__VA_ARGS__)
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_LOG_H */

