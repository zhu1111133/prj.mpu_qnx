/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"

static XosCond  test_cond;

int32_t test_xos_cond(void)
{
	int32_t ret = XOS_OK;
	int32_t from_int = 0;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	// Try create and delete with invalid parameter
	ret = xos_cond_create(NULL);
	DSP_INFO("%s-%d: xos_cond_create ret-%d XOS_ERR_INVALID_PARAMETER-%d\n", __func__, __LINE__, ret, XOS_ERR_INVALID_PARAMETER);
	if (ret != XOS_ERR_INVALID_PARAMETER) {
		return -1;
	}
	ret = xos_cond_delete(NULL);
	DSP_INFO("%s-%d: xos_cond_delete ret-%d XOS_ERR_INVALID_PARAMETER-%d\n", __func__, __LINE__, ret, XOS_ERR_INVALID_PARAMETER);
	if (ret != XOS_ERR_INVALID_PARAMETER) {
		return -1;
	}

	ret = xos_cond_create(&test_cond);
	DSP_INFO("%s-%d: xos_cond_create ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
	if (ret != XOS_OK) {
		DSP_ERR("Fail: create failed");
		return -1;
	}

	ret = xos_cond_signal(0, 0);
	DSP_INFO("%s-%d: xos_cond_signal ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
	if (ret == XOS_OK) {
		DSP_ERR("Fail: wait with NULL cond");
		return -1;
	}

	ret = xos_cond_signal(&test_cond, 0);
	DSP_INFO("%s-%d: xos_cond_signal2 ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
	if (ret != XOS_OK) {
		DSP_ERR("Fail: signal with valid cond");
		return -1;
	}

	ret = xos_cond_signal_one(&test_cond, 0);
	DSP_INFO("%s-%d: xos_cond_signal_one ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
	if (ret != XOS_OK) {
		DSP_ERR("Fail: signal_1 with valid cond");
		return -1;
	}

	if (!from_int) {
		XosMutex mtx;

		ret = xos_cond_wait_mutex_timeout(NULL, NULL, 5000);
		DSP_INFO("%s-%d: xos_cond_wait_mutex_timeout ret-%d XOS_ERR_INVALID_PARAMETER-%d\n", __func__, __LINE__, ret, XOS_ERR_INVALID_PARAMETER);
		if (ret != XOS_ERR_INVALID_PARAMETER) {
			DSP_ERR("Fail: wait_timeout");
			return -1;
		}

		xos_mutex_create(&mtx, 0, 0);
		ret = xos_cond_wait_mutex_timeout(&test_cond, &mtx, 5000);
		DSP_INFO("%s-%d: xos_cond_wait_mutex_timeout ret-%d XOS_ERR_INVALID_PARAMETER-%d\n", __func__, __LINE__, ret, XOS_ERR_INVALID_PARAMETER);
		if (ret != XOS_ERR_MUTEX_NOT_OWNED) {
			DSP_ERR("Fail: wait_timeout");
			return -1;
		}

		xos_mutex_lock(&mtx);
		ret = xos_cond_wait_mutex_timeout(&test_cond, &mtx, 5000);
		DSP_INFO("%s-%d: xos_cond_wait_mutex_timeout ret-%d XOS_ERR_TIMEOUT-%d\n", __func__, __LINE__, ret, XOS_ERR_TIMEOUT);
		if (ret != XOS_ERR_TIMEOUT) {
			DSP_ERR("Fail: wait_timeout");
			return -1;
		}
		xos_mutex_unlock(&mtx);

		ret = xos_cond_wait(0, 0, 0);
		DSP_INFO("%s-%d: xos_cond_wait ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
		if (ret == XOS_OK) {
			DSP_ERR("Fail: wait with NULL cond");
			return -1;
		}

		ret = xos_cond_wait_mutex(0, 0);
		DSP_INFO("%s-%d: xos_cond_wait_mutex ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
		if (ret == XOS_OK) {
			DSP_ERR("Fail: wait with NULL cond/mutex");
			return -1;
		}

		ret = xos_cond_wait_mutex(&test_cond, 0);
		DSP_INFO("%s-%d: xos_cond_wait_mutex2 ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
		if (ret == XOS_OK) {
			DSP_ERR("Fail: wait with NULL mutex");
			return -1;
		}

		ret = xos_cond_wait_mutex(&test_cond, &mtx);
		DSP_INFO("%s-%d: xos_cond_wait_mutex3 ret-%d XOS_OK-%d\n", __func__, __LINE__, ret, XOS_OK);
		if (ret == XOS_OK) {
			DSP_ERR("Fail: wait with unlocked mutex");
			return -1;
		}

		xos_mutex_delete(&mtx);
	}

	ret = xos_cond_delete(&test_cond);
	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}
