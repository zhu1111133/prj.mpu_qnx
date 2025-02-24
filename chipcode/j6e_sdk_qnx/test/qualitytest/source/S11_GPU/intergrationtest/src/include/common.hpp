/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_GPU_TEST_COMMON
#define HB_GPU_TEST_COMMON

#include <stdio.h>
#include <stdint.h>
#include <gtest/gtest.h>

typedef struct dma_buf_sync_s
{
	uint64_t flags;
} dma_buf_sync_t;

#define DMA_BUF_BASE 'b'
#define DMA_BUF_IOCTL_SYNC _IOW(DMA_BUF_BASE, 0, struct dma_buf_sync_s)

typedef struct kbase_ioctl_version_check_s {
	__u16 major;
	__u16 minor;
} kbase_ioctl_version_check_t;
#define KBASE_IOCTL_TYPE 0x80
#define KBASE_IOCTL_VERSION_CHECK \
	_IOWR(KBASE_IOCTL_TYPE, 0, struct kbase_ioctl_version_check_s)
#define BASE_UK_VERSION_MAJOR 11
#define BASE_UK_VERSION_MINOR 47

#define CHECK(x)                                                                                                       \
	do                                                                                                             \
	{                                                                                                              \
		if (!(x))                                                                                              \
		{                                                                                                      \
			printf("[ERROR] %s:%d (%s) not satisfied\n", __FILE__, __LINE__, #x);                          \
		}                                                                                                      \
	} while (0)
#define ASSERT_TRUE_WITH_RETURN_VAL(x, val)                                                                            \
	do                                                                                                             \
	{                                                                                                              \
		if (!(x))                                                                                              \
		{                                                                                                      \
			printf("[ERROR] %s:%d (%s) not satisfied\n", __FILE__, __LINE__, #x);                          \
			return val;										       \
		}                                                                                                      \
	} while (0)

extern int32_t debug_option;
extern int32_t repeat_times;
extern int32_t test_time;
extern char picture_dir[];
extern const char *default_drm_device;

void do_sys_command(const char *sys_command, char * const buf, size_t &buf_size);

void split_str(char *str, const char *delimiters, char **splited_strs, uint32_t &sub_str_num);

int32_t read_packed_file(const char *filename, uint8_t *addr0, uint32_t y_size);

int32_t read_yuv420sp_file(const char *filename, uint8_t *addr0, uint8_t *addr1, uint32_t y_size);

int32_t disp_save_file(char* filename, uint8_t** buf, uint64_t *size, uint32_t plane_num);

#endif // HB_GPU_TEST_COMMON