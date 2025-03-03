/*
 *			 COPYRIGHT NOTICE
 *		 Copyright 2020 Horizon Robotics, Inc.
 *			 All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// #include <sys/types.h>
// #include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>
// #include <sys/ioctl.h>
#include <rpmsg_lib.h>
#include <hb_mem_mgr.h>
#include <hb_vdsp_mgr.h>
// #include <logging.h>
// #include <sys/time.h>
#include <poll.h>
#include "test_lib.h"

int32_t boot_lib_sync_test(int32_t dsp_id, const char* path)
{
	int32_t ret = 0;
	int32_t status = 0;
	struct timespec tv1;
	struct timespec tv2;
	int64_t time_duration = 0;

	clock_gettime(CLOCK_REALTIME, &tv1);
    ret = hb_vdsp_init(dsp_id);
	if (ret != HB_VDSP_OK) {
		printf("hb_vdsp_init  boot_lib_sync_test fail !\n");
		return ret;
	}
	ret = hb_vdsp_start(dsp_id, VDSP_BOOT_MODE_SYNC, path);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_start ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &tv2);
	time_duration += (1000000*tv2.tv_sec + tv2.tv_nsec / 1000000) - (1000000*tv1.tv_sec + tv1.tv_nsec / 1000000);

	ret = hb_vdsp_get_status(dsp_id, &status);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_get_status ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	ret = hb_vdsp_stop(dsp_id);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_stop ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	hb_vdsp_deinit(dsp_id);

	printf("%s dsp%d boot time-%ld us !\n", __func__, dsp_id, time_duration);
	return ret;
}

int32_t boot_lib_async_test(int32_t dsp_id, const char* path)
{
	int32_t ret = 0;
	//int32_t status = RPROC_OFFLINE;
	struct timespec tv1;
	struct timespec tv2;
	int64_t time_duration = 0;
	struct pollfd pollfds;
	int32_t fd;

	clock_gettime(CLOCK_REALTIME, &tv1);

    hb_vdsp_init(dsp_id);
	ret = hb_vdsp_start(dsp_id, VDSP_BOOT_MODE_ASYNC, path);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_start ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
#if 1
	ret = hb_vdsp_get_fd(dsp_id, &fd);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_get_fd ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	pollfds.fd = fd;
	pollfds.events = POLLIN | POLLRDNORM;

	printf("%s poll entry pollfds.events=0x%x fd-%d.\n", __func__, pollfds.events, fd);

	ret = poll(&pollfds, 1, -1);
	printf("%s poll return pollfds.revents=0x%x ret-%d.\n", __func__, pollfds.revents, ret);
	if (ret <= 0) {
		// ALOGE("%s dev poll err: %d, %s\n", __func__, errno, strerror(errno));
		close(fd);
		return ret;
	}

	ret = hb_vdsp_close_fd(fd);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_close_fd ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
#else
	while ((RPROC_RUNNING != status) && (RPROC_RUNNING_INDEPENDENT != status)) {
		ret = hb_vdsp_get_status(dsp_id, &status);
		if (ret != HB_VDSP_OK) {
			printf("%s dsp%d hb_vdsp_get_status ret-%d fail !\n", __func__, dsp_id, ret);
			return ret;
		}
		usleep(100000);
	}
#endif
	clock_gettime(CLOCK_REALTIME, &tv2);
	time_duration += (1000000*tv2.tv_sec + tv2.tv_nsec / 1000000) - (1000000*tv1.tv_sec + tv1.tv_nsec / 1000000);

	ret = hb_vdsp_stop(dsp_id);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_stop ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	hb_vdsp_deinit(dsp_id);

	printf("%s dsp%d boot time-%ld us !\n", __func__, dsp_id, time_duration);
	return ret;
}

int32_t boot_lib_reset_test(int32_t dsp_id, const char* path)
{
	int32_t ret = 0;
	int32_t status = RPROC_OFFLINE;
	struct timespec tv1;
	struct timespec tv2;
	int64_t time_duration = 0;

    hb_vdsp_init(dsp_id);
	ret = hb_vdsp_start(dsp_id, VDSP_BOOT_MODE_SYNC, path);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_start ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	ret = hb_vdsp_get_status(dsp_id, &status);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_get_status ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &tv1);

	ret = hb_vdsp_reset(dsp_id);
	if (ret != HB_VDSP_OK) {
		// ALOGE("%s dsp%d hb_vdsp_reset ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &tv2);
	time_duration += (1000000*tv2.tv_sec + tv2.tv_nsec / 1000000) - (1000000*tv1.tv_sec + tv1.tv_nsec / 1000000);

	ret = hb_vdsp_stop(dsp_id);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_stop ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	hb_vdsp_deinit(dsp_id);

	printf("%s dsp%d reset time-%ld us !\n", __func__, dsp_id, time_duration);
	return ret;
}

int32_t boot_lib_set_pathname_test(int32_t dsp_id, const char* path, const char* name)
{
	int32_t ret = 0;
	int32_t status = 0;
	struct timespec tv1;
	struct timespec tv2;
	int64_t time_duration = 0;

    hb_vdsp_init(dsp_id);
	ret = hb_vdsp_set_path(dsp_id, path);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_set_path ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	ret = hb_vdsp_set_name(dsp_id, name);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_set_name ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &tv1);

	ret = hb_vdsp_start(dsp_id, VDSP_BOOT_MODE_SYNC, NULL);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_start ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &tv2);
	time_duration += (1000000*tv2.tv_sec + tv2.tv_nsec / 1000000) - (1000000*tv1.tv_sec + tv1.tv_nsec / 1000000);

	ret = hb_vdsp_get_status(dsp_id, &status);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_get_status ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	ret = hb_vdsp_stop(dsp_id);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_stop ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

    hb_vdsp_deinit(dsp_id);
	printf("%s dsp%d boot time-%ld us !\n", __func__, dsp_id, time_duration);
	return ret;
}


int32_t boot_lib_only_reset_test(int32_t dsp_id, const char* path)
{
	int32_t ret = 0;
	int32_t status = RPROC_OFFLINE;
	struct timespec tv1;
	struct timespec tv2;
	int64_t time_duration = 0;

	clock_gettime(CLOCK_REALTIME, &tv1);
	hb_vdsp_init(dsp_id);
	ret = hb_vdsp_reset(dsp_id);
	if (ret != HB_VDSP_OK) {
		// ALOGE("%s dsp%d hb_vdsp_reset ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	
	ret = hb_vdsp_get_status(dsp_id, &status);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_get_status ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &tv2);
	time_duration += (1000000*tv2.tv_sec + tv2.tv_nsec / 1000000) - (1000000*tv1.tv_sec + tv1.tv_nsec / 1000000);

	ret = hb_vdsp_stop(dsp_id);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_stop ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}

    hb_vdsp_deinit(dsp_id);
	printf("%s dsp%d reset time-%ld us !\n", __func__, dsp_id, time_duration);
	return ret;
}

int32_t boot_lib_stop_getstatus_test(int32_t dsp_id, const char* path)
{
	int32_t ret = 0;
	int32_t status = RPROC_OFFLINE;
	int64_t time_duration = 0;
	hb_vdsp_init(dsp_id);

	ret = hb_vdsp_stop(dsp_id);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_stop ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	
	ret = hb_vdsp_get_status(dsp_id, &status);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_get_status ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	hb_vdsp_deinit(dsp_id);
	printf("%s dsp%d reset time-%ld us !\n", __func__, dsp_id, time_duration);
	return ret;
}

int32_t boot_lib_start_getstatus_test(int32_t dsp_id, const char* path)
{
	int32_t ret = 0;
	int32_t status = RPROC_OFFLINE;
	int64_t time_duration = 0;
	hb_vdsp_init(dsp_id);

	ret = hb_vdsp_start(dsp_id, VDSP_BOOT_MODE_SYNC, path);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_start ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	
	ret = hb_vdsp_get_status(dsp_id, &status);
	if (ret != HB_VDSP_OK) {
		printf("%s dsp%d hb_vdsp_get_status ret-%d fail !\n", __func__, dsp_id, ret);
		return ret;
	}
	hb_vdsp_deinit(dsp_id);
	printf("%s dsp%d reset time-%ld us !\n", __func__, dsp_id, time_duration);
	return ret;
}





int acore_lib_test_func(int argc, char *argv[])
{
	int32_t ret = 0;
	int32_t dsp_index;
	int32_t test_case;
	char vdsppathname[1024] = {0};
	char vdsppath[1024] = {0};
	char vdspname[1024] = {0};
	char *last_slash;

	dsp_index = atoi(argv[1]);
	if ((dsp_index < 0) || (dsp_index > 1)) {
		printf("invalid dsp_index\n");
		return -1;
	}
	test_case = atoi(argv[2]);
	if ((test_case < 0) || (test_case > TEST_MAX)) {
		printf("invalid test_case\n");
		return -1;
	}

	if (argc == 5) {
		strncpy((char *)vdsppathname, argv[3], strlen(argv[3]) + 1);
		printf("%s vdsppathname %s !\n", __func__, vdsppathname);
		last_slash = strrchr(vdsppathname, '/');
		if(last_slash != NULL) {
			strncpy(vdsppath, vdsppathname, last_slash - vdsppathname);
			vdsppath[last_slash - vdsppathname] = '\0';
			strncpy(vdspname, last_slash+1, strlen(last_slash+1) + 1);
		}
		printf("%s vdsppath %s vdspname %s \n", __func__, vdsppath, vdspname);
	}

	switch (test_case) {
		case SYNC_TEST:
			ret = boot_lib_sync_test(dsp_index, vdsppathname);
			if (ret == HB_VDSP_OK) {
				printf("%s dsp%d boot_lib_sync_test PASS !\n", __func__, dsp_index);
			} else {
				printf("%s dsp%d boot_lib_sync_test ret-%d fail !\n", __func__, dsp_index, ret);
			}
			break;
		case ASYNC_TEST:
			ret = boot_lib_async_test(dsp_index, vdsppathname);
			if (ret == HB_VDSP_OK) {
				printf("%s dsp%d boot_lib_async_test PASS !\n", __func__, dsp_index);
			} else {
				printf("%s dsp%d boot_lib_async_test ret-%d fail !\n", __func__, dsp_index, ret);
			}
			break;
		break;
		case RESET_TEST:
			ret = boot_lib_reset_test(dsp_index, vdsppathname);
			if (ret == HB_VDSP_OK) {
				printf("%s dsp%d boot_lib_reset_test PASS !\n", __func__, dsp_index);
			} else {
				printf("%s dsp%d boot_lib_reset_test ret-%d fail !\n", __func__, dsp_index, ret);
			}
			break;
		case SET_PATHNAME_TEST:
			ret = boot_lib_set_pathname_test(dsp_index, vdsppath, vdspname);
			if (ret == HB_VDSP_OK) {
				printf("%s dsp%d boot_lib_set_pathname_test PASS !\n", __func__, dsp_index);
			} else {
				printf("%s dsp%d boot_lib_set_pathname_test ret-%d fail !\n", __func__, dsp_index, ret);
			}
			break;
		case ONLY_RESET:
			ret = boot_lib_only_reset_test(dsp_index, vdsppathname);
			if (ret == HB_VDSP_OK) {
				printf("%s dsp%d boot_lib_only_reset_test PASS !\n", __func__, dsp_index);
			} else {
				printf("%s dsp%d boot_lib_only_reset_test ret-%d fail !\n", __func__, dsp_index, ret);
			}
			break;
		case ONLY_STOP:
			ret = boot_lib_stop_getstatus_test(dsp_index, vdsppathname);
			if (ret == HB_VDSP_OK) {
				printf("%s dsp%d boot_lib_stop_getstatus_test PASS !\n", __func__, dsp_index);
			} else {
				printf("%s dsp%d boot_lib_stop_getstatus_test ret-%d fail !\n", __func__, dsp_index, ret);
			}
			break;
		case ONLY_START:
			ret = boot_lib_start_getstatus_test(dsp_index, vdsppathname);
			if (ret == HB_VDSP_OK) {
				printf("%s dsp%d boot_lib_start_getstatus_test PASS !\n", __func__, dsp_index);
			} else {
				printf("%s dsp%d boot_lib_start_getstatus_test ret-%d fail !\n", __func__, dsp_index, ret);
			}
			break;
		default:
			printf("%s dsp%d boot_lib test param-%d error !\n", __func__, dsp_index, test_case);
			break;
	}

	return ret;
}
