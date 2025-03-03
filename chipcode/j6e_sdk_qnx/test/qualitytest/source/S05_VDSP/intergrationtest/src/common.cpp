/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <sys/mman.h>
#include "hb_rpmsg_interface.h"
#include "include/common.h"
#include <fstream>
#include <filesystem>

#define TAG "[COMMON]"

using namespace ::testing;

int32_t rpmsg_test(char *buf)
{
	int32_t ret = 0;
	struct rpmsg_handle *handle = NULL;

	printf("%s-%s vdsp%d %s %d\n", TAG, __func__, g_i_vdsp_id, buf, RPMSG_SIZE);
	EXPECT_EQ(ret = hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 0, &handle), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(ret = hb_rpmsg_send(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);

	// sleep(3); //sparkler

	EXPECT_EQ(ret = hb_rpmsg_recv(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);
	printf("%s-%s vdsp%d hb_rpmsg_recv buf-0x%x\n", TAG, __func__, g_i_vdsp_id, buf[0]);

	// EXPECT_EQ(ret = buf[0], (int32_t)HB_VDSP_OK);
	EXPECT_EQ(strcmp(buf, "success"), 0);

	EXPECT_EQ(ret = hb_rpmsg_disconnect_server(handle), (int32_t)HB_VDSP_OK);

	return ret;
}

int32_t rpmsg_test_norecv(char *buf)
{
	int32_t ret = 0;
	struct rpmsg_handle *handle = NULL;

	printf("%s-%s vdsp%d %s %d\n", TAG, __func__, g_i_vdsp_id, buf, RPMSG_SIZE);
	EXPECT_EQ(ret = hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 0, &handle), (int32_t)HB_VDSP_OK);

	EXPECT_EQ(ret = hb_rpmsg_send(handle, buf, RPMSG_SIZE), (int32_t)RPMSG_SIZE);

	// sleep(3); //sparkler
	printf("%s-%s vdsp%d %s %d end\n", TAG, __func__, g_i_vdsp_id, buf, RPMSG_SIZE);

	EXPECT_EQ(ret = hb_rpmsg_disconnect_server(handle), (int32_t)HB_VDSP_OK);

	return ret;
}

int32_t do_sys_command(int32_t isrw, char *strsyspath, char *strsysname, char *strvalue)
{
	int32_t ret;
	char sys_cmd[256];

	if (1 == isrw) {
		snprintf(sys_cmd, sizeof(sys_cmd), "echo %s > %s/%s",
			strvalue, strsyspath, strsysname);
	} else if (2 == isrw) {
		snprintf(sys_cmd, sizeof(sys_cmd), "echo -n %s > %s/%s",
			strvalue, strsyspath, strsysname);
	} else {
		snprintf(sys_cmd, sizeof(sys_cmd), "cat %s/%s", strsyspath, strsysname);
	}

	printf("%s Do system command %s.\n", TAG, sys_cmd);
	ret = system(sys_cmd);
	printf("%s Result %d.\n", TAG, ret);

	return ret;
}

int32_t do_system(const char* cmd)
{
	printf(">> system(\"%s\")\n", cmd);
	return system(cmd);
}

const char * get_heap_name(int64_t heap_mask)
{
	if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_DMA) {
		return "cma";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_RESERVED) {
		return "carveout";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SRAM) {
		return "custom";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) {
		return "cma_reserved";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT) {
		return "limit_sram";
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC) {
		return "inline_ecc";
#ifdef CONFIG_HOBOT_HOST
	} else if (heap_mask == HB_MEM_USAGE_PRIV_HEAP_SHARE) {
		return "vm_share_memory";
#endif
	} else {
		return "*";
	}
}

int32_t do_hbmem_sys_command(int64_t heap_mask)
{
	int32_t ret;
	char sys_cmd[256];

	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/clients/%d*", getpid());
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/%s | grep -w %d | grep -w %s",
		get_heap_name(heap_mask), getpid(), "hbmemTest");
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);

	return ret;
}

int32_t read_yuv_nv12(char *yuvpathname, void *nv12buf, uint32_t yuv_size)
{
	int32_t ret = HB_VDSP_OK;
	FILE *yuv_fd;
	int32_t	read_count = 0;

	if (access(yuvpathname, F_OK) != 0) {
		printf("%s-%s yuvpathname %s inexistence.\n", TAG, __func__, yuvpathname);
		return -1;
	}

	yuv_fd = fopen(yuvpathname, "r");
	if (yuv_fd != NULL) {
		read_count = fread(nv12buf, 1, yuv_size, yuv_fd); // The file is in nv12 format
		if (read_count <= 0) {
			printf("%s-%s read %s size=0.\n", TAG, __func__, yuvpathname);
			fclose(yuv_fd);
			return -1;
		}
		fclose(yuv_fd);
	} else {
		printf("%s-%s reference_fd is NULL.\n", TAG, __func__);
		return -1;
	}

	return ret;
}

int32_t write_yuv_nv12(char *yuvpathname, void *nv12buf, uint32_t yuv_size)
{
	int32_t ret = HB_VDSP_OK;
	FILE *yuv_fd;
	uint32_t write_count = 0;

	yuv_fd = fopen(yuvpathname, "wb");
	if (yuv_fd != NULL) {
		write_count = fwrite(nv12buf, 1, yuv_size, yuv_fd); // The file is in nv12 format
		if (write_count != yuv_size) {
			printf("%s-%s write-%d yuv=%d not match.\n", TAG, __func__, write_count, yuv_size);
			fclose(yuv_fd);
			return -1;
		}
		fflush(yuv_fd);
		fclose(yuv_fd);
	} else {
		printf("%s-%s cannot open file:%s\n", TAG, __func__, yuvpathname);
		return -1;
	}

	return ret;
}

uint64_t get_time_us(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec*1000000 + tp.tv_nsec/1000);
}

size_t getFileSize(const std::string filename)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (file.is_open()) {
        std::streampos size = file.tellg();
        file.close();
        return size;
    } else {
        return 0;
    }
}

std::vector<std::string> getFileListFromDir(const std::string dir) {
	std::vector<std::string> lists;
	if ((std::filesystem::exists(dir) && std::filesystem::is_directory(dir))) {
		for (const auto &entry : std::filesystem::directory_iterator(dir)) {
			auto filename = entry.path().filename();
			if (std::filesystem::is_regular_file(entry.status())) {
				lists.push_back(filename);
			}
		}
	}
	return lists;
}
