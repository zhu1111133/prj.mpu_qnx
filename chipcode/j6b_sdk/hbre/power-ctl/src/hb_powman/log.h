//coverity[misra_c_2012_directive_4_10_violation:SUPPRESS],  ## violation reason SYSSW_V_4.10_01
//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __LOG_H__
#define __LOG_H__

#include <stdio.h>
#include <errno.h>
#include <syslog.h>

#ifndef PWR_LOG_IDENT
#define PWR_LOG_IDENT "hb_pwr"
#endif

#define pwr_log(level, ...)				\
	do {						\
		syslog(level, __VA_ARGS__);		\
		if (level <= LOG_ERR) {			\
			/* coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01 */ \
			(void)fprintf(stderr, __VA_ARGS__);	\
		}					\
	}						\
	while (0)

#define pwr_perror(fmt)							\
	do {								\
		syslog(LOG_ERR, "%s: %s\n", fmt, strerror(errno));	\
		/* coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01 */ \
		(void)fprintf(stderr, "%s: %s\n", fmt,			\
			strerror(errno));				\
	} while (0)

#endif
