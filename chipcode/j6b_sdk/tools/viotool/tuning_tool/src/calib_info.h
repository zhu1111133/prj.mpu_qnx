#ifndef __CALIB_INFO_H__
#define __CALIB_INFO_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <getopt.h>
#include <dirent.h>
#include <sys/stat.h>
#include <pthread.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <time.h>
#include <stdarg.h>

#define COMMAND_SET 0x00000000
#define COMMAND_GET 0x00000001

struct calibration_check_s {
	uint32_t id;
	char *name;
	uint32_t width;
	uint32_t rows;
	uint32_t cols;
};

struct calibration_check_s *get_calib_info(uint32_t id);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
