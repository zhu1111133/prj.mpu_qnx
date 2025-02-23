/*
 * Copyright 2024, Horizon Robotics
 */

#ifndef __OSAL_LOG_CTX_H_
#define __OSAL_LOG_CTX_H_

/* Note: this file must be included only once in your project */

/* QH_LOG_USER_CONTEXT_NAME could also be defined in Makefile */
#ifndef QH_LOG_USER_CONTEXT_NAME
#define QH_LOG_USER_CONTEXT_NAME " "
#endif

#include <sys/slog2.h>
#include <sys/siginfo.h>
#include <qh/log.h>

QH_LOG_DEFAULT_CONTEXT_INIT()

#define SIG_LOGLV_GET 0
#define SIG_LOGLV_SET -1
#define SIGNO_LOGLV 50

extern char	*__progname;
static void qh_log_signal_handler(int signo, siginfo_t *info, void *other)
{
	slog2_buffer_t buf;

	if (info->si_code != SIG_LOGLV_GET && info->si_code != SIG_LOGLV_SET) {
		printf("%s, invalid si_code %d\n", __progname, info->si_code);
		return;
	}

	if ((info->si_code == SIG_LOGLV_SET ) &&
		(info->si_value.sival_int > SLOG2_DEBUG2 || info->si_value.sival_int < SLOG2_SHUTDOWN)) {
		printf("%s, invalid si_value %d\n", __progname, info->si_value.sival_int);
		return;
	}

	buf = slog2_find_buffer("low", __progname);
	if (!buf) {
		printf("%s, failed to get high buf set\n", __progname);
		return;
	}

	switch (info->si_code) {
	case SIG_LOGLV_SET:
		slog2_set_verbosity(buf, (uint8_t)info->si_value.sival_int);
		break;
	case SIG_LOGLV_GET:
		int8_t ret = slog2_get_verbosity(buf);
		printf("process %s log level: %d\n", __progname, ret);
		break;
	default:
		break;
	}
}

__attribute__((__constructor__(120))) static void qh_log_signal_init(void)
{
	struct sigaction act = {
		.sa_flags = SA_SIGINFO,
		.sa_sigaction = &qh_log_signal_handler,
	};
	sigemptyset(&act.sa_mask);
	sigaction(SIGNO_LOGLV, &act, NULL);
}

#endif