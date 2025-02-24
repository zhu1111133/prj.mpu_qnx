/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "hb_pcie.h"
#include "common.h"


#define PCIE_TSET_CTRL_ID			0u
#define PCIE_0_PPS_SOURCE			6u
#define RTC_SOURCE					0u

int time_pps_sel_test(struct test_information *test_info) {
	int32_t ret;
	if (test_info->time_test_mode == pps_source_set_pcie) {
		ret = hb_pcie_time_set_pps_source(PCIE_TSET_CTRL_ID, PCIE_0_PPS_SOURCE);
	} else {
		ret = hb_pcie_time_set_pps_source(PCIE_TSET_CTRL_ID, RTC_SOURCE);
	}

	printf("pps source %s set %s\n", test_info->time_test_mode == pps_source_set_pcie ?
														"pcie0" :"rtc", ret == 0? "success" : "fail");

	return ret;
}

int time_snapshot_test(struct test_information *test_info) {
	int32_t ret = 0;
	struct timespec snapshot_time;
	struct timespec snapshot_time_after;
	uint32_t auto_check_flag = 0u;
	uint64_t time_diff = 0;

	switch (test_info->time_test_mode) {
		case pps_on_test_type:
			ret = hb_pcie_time_pps_enable(PCIE_TSET_CTRL_ID);
			break;

		case pps_off_test_type:
			ret = hb_pcie_time_pps_disable(PCIE_TSET_CTRL_ID);
			break;

		case snapshot_on_test_type:
			ret = hb_pcie_time_snapshot_on(PCIE_TSET_CTRL_ID);
			break;

		case snapshot_off_test_type:
			ret = hb_pcie_time_snapshot_off(PCIE_TSET_CTRL_ID);
			break;
		case snapshot_time_get_type:
			auto_check_flag = 1u;
			break;
		default:
			break;
	}

	if (ret == 0) {
		ret = hb_pcie_time_get_snapshot(PCIE_TSET_CTRL_ID, &snapshot_time);
		if (ret == 0) {
			printf("snapshot time_value: %ld. %ld\n", snapshot_time.tv_sec, snapshot_time.tv_nsec);
		} else {
			printf("snapshot time get fail, %d\n", ret);
			return ret;
		}
		sleep(3);
		ret = hb_pcie_time_get_snapshot(PCIE_TSET_CTRL_ID, &snapshot_time_after);
		if (ret == 0) {
			printf("get snapshot time 3 seconds after: %ld. %ld\n", snapshot_time_after.tv_sec, snapshot_time_after.tv_nsec);
			if (auto_check_flag == 1u) {
				time_diff = snapshot_time_after.tv_sec - snapshot_time.tv_sec;
				if ((time_diff >= 2) && (time_diff <= 4)) {
					printf("snapshot time test case pass\n");
					ret = 0;
				}
			}
		}
	} else {
		printf("snapshot time test case fail: %d\n", ret);
	}

	return ret;
}

static int32_t time_local_get_test(struct test_information *test_info) {
	int32_t ret;
	struct timespec local_time_get;
	struct timespec local_time_after;
	uint64_t time_diff = 0;

	ret = hb_pcie_time_get_local(PCIE_TSET_CTRL_ID, &local_time_get);
	if (ret == 0) {
		printf("local time_value: %ld, %ld \n",
					local_time_get.tv_sec, local_time_get.tv_nsec);
	} else {
		printf("local time get fail %d \n", ret);
		return ret;
	}

	sleep(3);

	ret = hb_pcie_time_get_local(PCIE_TSET_CTRL_ID, &local_time_after);
	if (ret == 0) {
		printf("local time_value 3 second after: %ld, %ld \n",
								local_time_after.tv_sec, local_time_after.tv_nsec);
		time_diff = local_time_after.tv_sec - local_time_get.tv_sec;
		if ((time_diff >= 2) && (time_diff <= 4)) {
			printf("local time test case pass\n");
			ret = 0;
		}
	} else {
		printf("local time get test fail %d \n", ret);
	}

	return ret;
}

static int time_local_set_test(struct test_information *test_info) {
	int32_t ret;
	struct timespec local_time_get;
	struct timespec local_time_set;
	struct timespec local_time_after;
	uint64_t time_get_diff = 0;
	const uint64_t time_set_diff = 100;

	ret = hb_pcie_time_get_local(PCIE_TSET_CTRL_ID, &local_time_get);

	if (ret == 0) {
		printf("local time_value: %ld. %ld \n",
						local_time_get.tv_sec, local_time_get.tv_nsec);
	} else {
		printf("local time get fail %d \n", ret);
		return ret;
	}
	local_time_set.tv_sec = local_time_get.tv_sec + time_set_diff;
	local_time_set.tv_nsec = local_time_get.tv_nsec;

	ret = hb_pcie_time_set_local(PCIE_TSET_CTRL_ID, &local_time_set);
	if (ret == 0) {
		(void)hb_pcie_time_get_local(PCIE_TSET_CTRL_ID, &local_time_after);
		printf("new local time_value: %ld. %ld\n", local_time_after.tv_sec, local_time_after.tv_nsec);

		time_get_diff = local_time_after.tv_sec - local_time_get.tv_sec;
		if ((time_get_diff >= (time_set_diff - 1)) && (time_get_diff <= (time_set_diff + 1))) {
			printf("local time set test case pass\n");
			ret = 0;
		}
	} else {
		printf("set local time test fail %d\n", ret);
	}

	return ret;
}

static int local_time_sync_test(struct test_information *test_info) {
	int32_t ret;
	struct timespec source_snapshot_time, pcie_snapshot_time;

	ret = hb_pcie_time_get_snapshot(PCIE_TSET_CTRL_ID, &pcie_snapshot_time);
	if (ret == 0) {
		printf("time_value: %ld, %ld\n", pcie_snapshot_time.tv_sec, pcie_snapshot_time.tv_nsec);
	} else {
		printf("get snapshot time fail, %d\n", ret);
		return -1;
	}

	source_snapshot_time.tv_sec = pcie_snapshot_time.tv_sec + 100;
	source_snapshot_time.tv_nsec = pcie_snapshot_time.tv_nsec;

	ret = hb_pcie_time_sync(PCIE_TSET_CTRL_ID, &source_snapshot_time, &pcie_snapshot_time);
	if (ret != 0) {
		printf("pcie time sync fail: %d\n", ret);
	}

	return ret;
}

int time_ptm_test(struct test_information *test_info) {
	int32_t ret = -1;

	if (test_info->time_test_mode == ptm_on_test_type) {
		ret = hb_pcie_time_ptm_enable(PCIE_TSET_CTRL_ID);
		if (ret != 0) {
			printf("turn on ptm fail, %d\n", ret);
			return -1;
		}
	} else if (test_info->time_test_mode == ptm_off_test_type) {
		ret = hb_pcie_time_ptm_disable(PCIE_TSET_CTRL_ID);
		if (ret != 0) {
			printf("turn off ptm fail, %d\n", ret);
			return -1;
		}
	}

	printf("turn %s ptm success\n", test_info->time_test_mode == ptm_on_test_type ? "on" :"off");

	return ret;
}

int32_t time_sync_test(struct test_information *test_info)
{
	int32_t ret = -1;

	switch (test_info->time_test_mode) {
		case pps_source_set_pcie:

		case pps_source_set_other:
			ret = time_pps_sel_test (test_info);
			break;

		case pps_on_test_type ... snapshot_time_get_type:
			ret = time_snapshot_test(test_info);
			break;

		case local_time_test_get_type:
			ret = time_local_get_test(test_info);
			break;

		case local_time_test_set_type:
			ret = time_local_set_test(test_info);
			break;

		case ptm_on_test_type:

		case ptm_off_test_type:
			ret = time_ptm_test(test_info);
			break;

		case local_time_sync_type:
			ret = local_time_sync_test(test_info);
			break;

		default:
			break;
	}

	return ret;
}
