// Copyright 2022, Inc.
// All rights reserved.

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/stat.h>

#include "common_utils.h"

//#include "hb_vin.h"
//#include "hb_vin_common.h"

#ifdef ENABLE_VINHANDLE
uint32_t vin_mask_all;
pthread_t vinhdl_thid;
#define vio_test_pr_fmt(fmt) "[VIO TEST UTIL VIN]:[%s][%d]" fmt, __func__, __LINE__

/* ret: 0 -- no '=' and sval saved key string
 *      1 -- has '='' and sval saved val string */
static int vin_handle_key_value(char *line, char *key, char *sval, int *val)
{
	char *tmp = line;
	char sv[128], *pv, *pk = key;
	int is_key = 0, vi = 0;

	if (!line || !pk)
		return -1;

	while (*tmp) {
		if (*tmp == ' ' || *tmp == '\t') {
			tmp++;
			continue;
		} else if (*tmp == '\r' || *tmp == '\n') {
			break;
		}
		if (*tmp == '=') {
			if (!is_key)
				is_key = 1;
			tmp++;
			continue;
		}
		if (!is_key) {
			*pk = *tmp;
			pk++;
		} else if (vi < (int)(sizeof(sv) - 1)) {
			sv[vi] = *tmp;
			vi++;
		}
		tmp++;
	}
	*pk = '\0';
	sv[vi] = '\0';
	pv = (is_key) ? sv : key;
	if (sval)
		strcpy(sval, pv);
	if (val) {
		if (pv[0] == '0' && (pv[1] == 'x' || pv[1] == 'X'))
			*val = strtol(pv, NULL, 16);
		else if (pv[0] >= '0' && pv[0] <= '9')
			*val = strtol(pv, NULL, 10);
	}
	return is_key;
}

#define VINHDL_PR(format, ...)                                                        \
	do {                                                                          \
		ALOGI("[VINHDL p%d:%s=%d] " format, port, key, value, ##__VA_ARGS__); \
	} while (0)
static int vin_handle_process_cmd(char *cmdline)
{
	return 0;
}

#define VIN_HANDLE_FILE "/tmp/.vin_handle_file"
static void vin_handle_process_func(void)
{
	int ret;
	struct stat statbuf;
	char cmdline[256];
	FILE *pf;

	ret = stat(VIN_HANDLE_FILE, &statbuf);
	if (ret == 0) {
		cmdline[0] = '\0';
		if (statbuf.st_size != 0) {
			pf = fopen(VIN_HANDLE_FILE, "r");
			if (pf) {
				fread(cmdline, sizeof(cmdline), 1, pf);
				fclose(pf);
			}
		}
		ret = vin_handle_process_cmd(cmdline);
		remove(VIN_HANDLE_FILE);
	}
}

static void *vin_handle_worker_thread(void *arg)
{
	vio_gtest_dbg("Test vin_handle_worker_thread Ready !\n");
	while (vin_mask_all) {
		vin_handle_process_func();
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("Test vin_handle_worker_thread quit !\n");
	return NULL;
}
#endif

void vin_handle_loop_do(uint32_t vin_mask)
{
#ifdef ENABLE_VINHANDLE
	vin_mask_all = (vin_mask) ? vin_mask : 0x1;
	vin_handle_process_func();
#endif
}

void vin_handle_init(uint32_t vin_mask)
{
#ifdef ENABLE_VINHANDLE
	vin_mask_all = (vin_mask) ? vin_mask : 0x1;
	pthread_create(&vinhdl_thid, NULL, vin_handle_worker_thread, NULL);
	vio_gtest_dbg("Test vin handle work thread%lu---running.\n", vinhdl_thid);
#endif
}

void vin_handle_deinit(void)
{
#ifdef ENABLE_VINHANDLE
	vin_mask_all = 0;
	vio_gtest_dbg("Test vin handle work thread%lu---try stop.\n", vinhdl_thid);
	pthread_join(vinhdl_thid, NULL);
#endif
}
