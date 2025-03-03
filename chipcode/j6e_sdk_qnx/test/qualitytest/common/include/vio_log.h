#ifndef __VIO_LOG_H__
#define __VIO_LOG_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifndef LOG_TAG
#error Please define LOG_TAG in Makefile
#endif  
#include "common_log.h"

#define test_vio_verbose(fmt, ...)  test_alog_verbose(fmt, ##__VA_ARGS__)\

#define test_vio_info(fmt, ...)  test_alog_info(fmt, ##__VA_ARGS__)\

#define test_vio_keyinfo(fmt, ...)                \
do {                                            \
    int  loglevel = get_test_loglevel();                     \
    char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
    get_time(time_local);                                    \
    if (loglevel >= CONSOLE_INFO_LEVEL)                     \
        printf("[%s][TEST_LOG %s:%d][%d][" LOG_TAG         \
                "] I: " fmt " \n",                     \
                time_local, filename(__FILE__), __LINE__, \
                getpid(), ##__VA_ARGS__);      \
    ALOGI_IF(loglevel >= CONSOLE_DEBUG_LEVEL,                  \
            "[%s][TEST_LOG %s:%d] " fmt " \n", time_local,    \
            filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
} while (0)

#define test_vio_debug(fmt, ...)                \
do {                                            \
    int  loglevel = get_test_loglevel();                     \
    char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
    get_time(time_local);                                    \
    if (loglevel >= CONSOLE_DEBUG_LEVEL)                     \
        printf("[%s][TEST_LOG %s:%d][%d][" LOG_TAG         \
                "] D: " fmt " \n",                     \
                time_local, filename(__FILE__), __LINE__, \
                getpid(), ##__VA_ARGS__);      \
    ALOGD_IF(loglevel >= CONSOLE_DEBUG_LEVEL,                  \
            "[%s][TEST_LOG %s:%d] " fmt " \n", time_local,    \
            filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
} while (0)

#define test_vio_warn(fmt, ...)                 \
do {                                            \
    int  loglevel = get_test_loglevel();                     \
    char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
    get_time(time_local);                                    \
    if (loglevel >= CONSOLE_WARNING_LEVEL)                   \
        printf("[%s][TEST_LOG %s:%d][%d][" LOG_TAG         \
                "] W: " fmt " \n",                     \
                time_local, filename(__FILE__), __LINE__, \
                getpid(), ##__VA_ARGS__);      \
    ALOGW_IF(loglevel >= CONSOLE_WARNING_LEVEL,                \
            "[%s][TEST_LOG %s:%d] " fmt " \n", time_local, \
            filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
} while (0)      

#define test_vio_err(fmt, ...)                \
do {                                            \
    int  loglevel = get_test_loglevel();                     \
    char time_local[MAX_TEST_PRINT_LENGTH] = { 0 };          \
    get_time(time_local);                                    \
    if (loglevel >= CONSOLE_ERROR_LEVEL)                     \
        printf("[%s][TEST_LOG %s:%d][%d][" LOG_TAG         \
                "] E: " fmt " \n",                     \
                time_local, filename(__FILE__), __LINE__, \
                getpid(), ##__VA_ARGS__);      \
    ALOGE_IF(loglevel >= CONSOLE_ERROR_LEVEL,                  \
			 "[%s][TEST_LOG %s:%d] " fmt " \n", time_local, \
			 filename(__FILE__), __LINE__, ##__VA_ARGS__);     \
} while (0)   

#ifdef __cplusplus
}
#endif
#endif
