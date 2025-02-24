#ifndef LOG_UTILS
#define LOG_UTILS

#include <log.h>
#include <logging.h>
#ifdef __cplusplus
extern "C" {
#endif	/* __cplusplus */

#define MAX_DISP_TEST_PRINT_LENGTH 512
#define MAX_DISP_TEST_LARGE_PRINT_LENGTH 1024

#define DISP_TEST_TIME_CALCULATE_UNIT_1000      1000
#define DISP_TEST_TIME_CALCULATE_UNIT_1000000   1000000
#define DISP_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000   1000000.0f

typedef enum disp_test_log_level {
		NONE = 0,
		DISP_TEST_ERR,
		DISP_TEST_WARN,
		DISP_TEST_INFO,
		DISP_TEST_DEBUG,
		MAX_DISP_TEST_LOG_LEVEL
} disp_test_log_level_e;

#define disp_test_pr_fmt(fmt)    "[TEST][%s]:[%s][%d]" fmt, __FILE__, __func__, __LINE__

#if 1
#define disp_gtest_err(fmt, ...)	disp_test_utils_log_warpper(DISP_TEST_ERR, disp_test_pr_fmt(fmt), ##__VA_ARGS__)
#define disp_gtest_warn(fmt, ...)	disp_test_utils_log_warpper(DISP_TEST_WARN, disp_test_pr_fmt(fmt), ##__VA_ARGS__)
#define disp_gtest_dbg(fmt, ...)	disp_test_utils_log_warpper(DISP_TEST_DEBUG, disp_test_pr_fmt(fmt), ##__VA_ARGS__)
#define disp_gtest_info(fmt, ...)	disp_test_utils_log_warpper(DISP_TEST_INFO, disp_test_pr_fmt(fmt), ##__VA_ARGS__)
#else
#define disp_gtest_err(format, ...)	printf("[ERROR] " format "\n" , ##__VA_ARGS__)
#define disp_gtest_warn(format, ...)	printf("[WARN] " format "\n" , ##__VA_ARGS__)
#define disp_gtest_dbg(format, ...)	printf("[DEBUG] " format "\n" , ##__VA_ARGS__)
#define disp_gtest_info(format, ...)	printf("[INFO] " format "\n" , ##__VA_ARGS__)
#endif
#define android_printLog_dbg(fmt, ...)    android_printLog(3, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_info(fmt, ...)    android_printLog(4, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_warn(fmt, ...)    android_printLog(5, NULL, fmt, ##__VA_ARGS__)
#define android_printLog_err(fmt, ...)    android_printLog(6, NULL, fmt, ##__VA_ARGS__)

void disp_test_utils_log_warpper(disp_test_log_level_e level, const char *format, ...);
#ifdef __cplusplus
	}
#endif	/* __cplusplus */

#endif //LOG_UTILS