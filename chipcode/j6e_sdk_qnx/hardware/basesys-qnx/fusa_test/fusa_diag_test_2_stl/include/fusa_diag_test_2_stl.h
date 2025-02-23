/***************************************************************************
 *   Copyright (C) 2019 by horizon.                                        *
 *   zhe01.zhang@horizon.ai                                                  *
 *                                                                         *
 *   Diag test tool header file.                                                 *
 *	 version: v1.0                                                         *
 *                                                                         *
 ***************************************************************************/
#ifndef DRIVERS_SOC_HOBOT_FUSA_DIAG_TEST_H_
#define DRIVERS_SOC_HOBOT_FUSA_DIAG_TEST_H_

#include "osal.h"

#define L2_FCHM_ACORE_MAX_1 10u
#define L2_FCHM_ACORE_MAX_2 23u

static inline ktime_t ktime_get_boottime(void)
{
	ktime_t kt = 0;

	struct timespec tp = {0};
	int ret = 0;

	ret = clock_gettime(CLOCK_MONOTONIC, &tp);
	if (ret) {
		osal_pr_err("%s: clock_gettime error:%d\n", __func__, ret);
		return 0;
	}

	kt = tp.tv_sec * NSEC_PER_SEC + tp.tv_nsec;

	return kt;
}
static inline s64 ktime_to_ms(const ktime_t kt)
{
	return kt/NSEC_PER_MSEC;
}
static inline s64 ktime_to_us(const ktime_t kt)
{
	return kt/NSEC_PER_USEC;
}


#endif //DRIVERS_SOC_HOBOT_FUSA_DIAG_TEST_TOOL_H_

