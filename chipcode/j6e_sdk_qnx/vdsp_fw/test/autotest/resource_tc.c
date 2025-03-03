/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

#define NUM_THREADS  (3U)
#define REP_COUNT    (3000U)

int32_t mutex_tc(void)
{
	XosMutex mtx1;
	int32_t  ret;
	int32_t from_int = 0;

	// Check create
	ret = xos_mutex_create(&mtx1, 0, 0);
	if (ret != XOS_OK) {
		return ret;
	}

	// Check lock
	if (!from_int) {
		ret = xos_mutex_lock(&mtx1);
		if (ret != XOS_OK) {
			return ret;
		}
		ret = xos_mutex_unlock(&mtx1);
		if (ret != XOS_OK) {
			return ret;
		}
	}
	// Destroy
	ret = xos_mutex_delete(&mtx1);

	return ret;
}

int32_t sem_tc(void)
{
	XosSem  sem1;
	int32_t ret;
	int32_t from_int = 0;

	// Check create
	ret = xos_sem_create(&sem1, 0, 0);
	if (ret != XOS_OK) {
		return ret;
	}

	if (!from_int) {
		// Check put -- put twice
		ret = xos_sem_put(&sem1);
		if (ret != XOS_OK) {
			return ret;
		}

		ret = xos_sem_put(&sem1);
		if (ret != XOS_OK) {
			return ret;
		}

		// Check test
		ret = xos_sem_test(&sem1);
		DSP_INFO("current sem count is %d\n", ret);
		if (ret != 2) {
			return -1;
		}

		// Check nonblocking get
		ret = xos_sem_tryget(&sem1);
		if (ret != XOS_OK) {
			return ret;
		}

		ret = xos_sem_get(&sem1);
		if (ret != XOS_OK) {
			return ret;
		}
	}

	ret = xos_sem_delete(&sem1);

	return ret;
}
