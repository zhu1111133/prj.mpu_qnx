#include <stdint.h>
#include <time.h>
#include <stdio.h>
#include <stdarg.h>

static uint64_t inline vmon_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;
#ifdef __QNX__
	(void)clock_gettime(CLOCK_MONOTONIC, &tp);
#else
	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
#endif
	timeTmp = (((uint64_t)tp.tv_sec * 1000000) +
		   ((uint64_t)tp.tv_nsec / 1000));

	return timeTmp;
}

void vmon_utils_log_wrapper(const char *format, ...)
{
	va_list ptr;
	char logBuf[1024] = { 0 };
	char secPrefix[512] = { 0 };

	(void)snprintf(secPrefix, 512, "[%.6lf]",
		       (float)vmon_gettime_us() / 1000000.0);

	va_start(ptr, format);
	(void)vsnprintf(logBuf, 1024, format, ptr);
	va_end(ptr);
	(void)printf("%s%s", secPrefix, logBuf);
}
