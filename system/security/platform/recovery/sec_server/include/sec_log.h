/************************************************************************
 * FILE         : sec_service.h
 * SW-COMPONENT : security service
 * DESCRIPTION  : security service on recovery
 * AUTHOR       : Hu Zhang <hu.zhang5@cn.bosch.com>
 *
 * COPYRIGHT    : (c)2025 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <sys/slog2.h>

static slog2_buffer_t kSlogBuffer;
#define SEC_SERVICE 19000
#define LOG_DEBUG(format, ...)                                                 \
    slog2f(kSlogBuffer, SEC_SERVICE, SLOG2_DEBUG1, "[%s]<%d>: " format "\n",   \
           __func__, __LINE__, ##__VA_ARGS__)
#define LOG_INFO(format, ...)                                                  \
    slog2f(kSlogBuffer, SEC_SERVICE, SLOG2_INFO, "[%s]<%d>: " format "\n",     \
           __func__, __LINE__, ##__VA_ARGS__)
#define LOG_WARNING(format, ...)                                               \
    slog2f(kSlogBuffer, SEC_SERVICE, SLOG2_WARNING, "[%s]<%d>: " format "\n",  \
           __func__, __LINE__, ##__VA_ARGS__)
#define LOG_ERROR(format, ...)                                                 \
    slog2f(kSlogBuffer, SEC_SERVICE, SLOG2_ERROR, "[%s]<%d>: " format "\n",    \
           __func__, __LINE__, ##__VA_ARGS__)
#define LOG_FATAL(format, ...)                                                 \
    slog2f(kSlogBuffer, SEC_SERVICE, SLOG2_CRITICAL, "[%s]<%d>: " format "\n", \
           __func__, __LINE__, ##__VA_ARGS__)
#define LOG_FUNC_ENTER                                                         \
    slog2f(kSlogBuffer, SEC_SERVICE, SLOG2_INFO, "-->:%s:%d ", __func__,       \
           __LINE__)
#define LOG_FUNC_EXIT                                                          \
    slog2f(kSlogBuffer, SEC_SERVICE, SLOG2_INFO, "<--:%s:%d ", __func__,       \
           __LINE__)

#ifdef __cplusplus
}
#endif
