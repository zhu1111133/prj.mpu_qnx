/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef PRINTK_H_
#define PRINTK_H_

#include <stdio.h>
#include <stdarg.h>
#include <sys/slogcodes.h>

static inline int32_t dev_slogf(int severity, const char *fmt, ...)
{
    int32_t status = 0;
	va_list arg;

	va_start(arg, fmt);
	status = vslogf(_SLOG_SETCODE(_SLOGC_TEST, 0), severity, fmt, arg);
	va_end(arg);

	/* If slogger not running, send output to stderr */
	if (-1 == status) {
		va_start(arg, fmt);
		status = vfprintf(stderr, fmt, arg);
		va_end(arg);
	}

	return status;
}

#ifdef DEBUGE
#define dev_dbg(dev, fmt, ...) \
		dev_slogf(_SLOG_DEBUG1, fmt, ##__VA_ARGS__)
#else
#define dev_dbg(dev, fmt, ...)
#endif
#define dev_info(dev, fmt, ...) \
		dev_slogf(_SLOG_INFO, fmt, ##__VA_ARGS__)
#define dev_warn(dev, fmt, ...) \
		dev_slogf(_SLOG_WARNING, fmt, ##__VA_ARGS__)
#define dev_err(dev, fmt, ...) \
		dev_slogf(_SLOG_ERROR, fmt, ##__VA_ARGS__)

#ifdef DEBUGE
#define pr_debug(fmt, ...) \
		dev_slogf(_SLOG_DEBUG1, fmt, ##__VA_ARGS__)
#else
#define pr_debug(fmt, ...)
#endif
#define pr_info(fmt, ...) \
		dev_slogf(_SLOG_INFO, fmt, ##__VA_ARGS__)
#define pr_warning(fmt, ...) \
		dev_slogf(_SLOG_WARNING, fmt, ##__VA_ARGS__)
#define pr_err(fmt, ...) \
		dev_slogf(_SLOG_ERROR, fmt, ##__VA_ARGS__)

#endif