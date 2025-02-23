/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HB_MEM_LOG_H
#define HB_MEM_LOG_H

#define pr_info			printf
#define pr_err			printf
#define pr_warn			printf
#define pr_warn			printf
#define pr_debug		printf
#define pr_warn_once	printf

void mem_osal_log(int32_t level, const char *format, ...);

#define MEMLOG mem_osal_log

enum {NONE = 0, INFO, WARN, ERR, TRACE, MAX_LOG_LEVEL};

#endif
