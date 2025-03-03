
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "test_log_utils.h"

static uint64_t disp_test_gettime_us(void) {
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)DISP_TEST_TIME_CALCULATE_UNIT_1000000)
		+ ((uint64_t)tp.tv_nsec / (uint64_t)DISP_TEST_TIME_CALCULATE_UNIT_1000));

	return timeTmp;
}

static inline int32_t disp_test_get_loglevel(void)
{
	char *loglevel_env = NULL;
	int32_t loglevel_value = ALOG_INFO_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);

	if (loglevel_env != NULL) {
		loglevel_value = atoi(loglevel_env);
		loglevel_value = 4;
		/* loglevel value should in the configuration area */
		if (((loglevel_value >= ALOG_ERROR_LEVEL) && (loglevel_value <= ALOG_DEBUG_LEVEL)))
			return loglevel_value;
	}

	/* default log level */
	loglevel_value = ALOG_INFO_LEVEL;

	return loglevel_value;
}

static inline int32_t disp_test_loglevel_check(disp_test_log_level_e level)
{
	int32_t loglevel = disp_test_get_loglevel();

	//print only in alog rang
	if (((int32_t)level <= loglevel) &&
		(loglevel >= DISP_TEST_ERR) &&
		(loglevel <= DISP_TEST_DEBUG)) {
		return 0;
	} else {
		return -1;
	}
}

void disp_test_utils_log_warpper(disp_test_log_level_e level, const char *format, ...)
{
	va_list ptr;
	char logBuf[MAX_DISP_TEST_LARGE_PRINT_LENGTH] = {0};
	char secPrefix[MAX_DISP_TEST_PRINT_LENGTH] = {0};

	if (level >= MAX_DISP_TEST_LOG_LEVEL || (disp_test_loglevel_check(level) == -1))
		return;

	(void)snprintf(secPrefix, MAX_DISP_TEST_PRINT_LENGTH, "[%.6lf]",
		(float)disp_test_gettime_us()/DISP_TEST_TIME_CALCULATE_UNIT_FLOAT_1000000);/*PRQA S 5209*/

	va_start(ptr, format);/*PRQA S 0315*/
	(void)vsnprintf(logBuf, MAX_DISP_TEST_LARGE_PRINT_LENGTH, format, ptr);
	va_end(ptr);

	switch (level) {
	case DISP_TEST_INFO:
		(void)android_printLog_info("%s%s\n", secPrefix, logBuf);
		break;
	case DISP_TEST_ERR:
		(void)android_printLog_err("%s%s\n", secPrefix, logBuf);
		break;
	case DISP_TEST_DEBUG:
		(void)android_printLog_dbg("%s%s\n", secPrefix, logBuf);
		break;
	case DISP_TEST_WARN:
		(void)android_printLog_warn("%s%s\n", secPrefix, logBuf);
		break;
	default:
		(void)android_printLog_dbg("%s%s\n", secPrefix, logBuf);
		break;
	}
}