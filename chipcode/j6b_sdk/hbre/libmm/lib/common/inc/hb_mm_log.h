/****************************************************************************
 *                     COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                    All rights reserved.
 *****************************************************************************/
#ifndef LIB_COMMON_INC_HB_MM_LOG_H
#define LIB_COMMON_INC_HB_MM_LOG_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

enum {NONE = 0, ERR, WARN, INFO, TRACE, MAX_LOG_LEVEL};

#define MAX_PRINT_LENGTH 512
#define MAX_LARGE_PRINT_LENGTH 1024
#define MMLOG logging

#if defined (__cplusplus)
extern "C" {
#endif
void logging(int32_t level, const char *format, ...);
uint64_t mm_gettime_us(void);

#if defined (__cplusplus)
}
#endif
#endif                          /* LIB_COMMON_INC_HB_MM_LOG_H_ */

