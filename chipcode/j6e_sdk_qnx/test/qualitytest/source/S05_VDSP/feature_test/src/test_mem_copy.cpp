#include <time.h>
#include <stdio.h>
#include <unistd.h>
// #include <sys/syscall.h>
// #include <sys/time.h>
#include <stdlib.h>
#include "hb_rpmsg_interface.h"
#include <string.h>
#include "../include/common.h"
#define gettid() syscall(SYS_gettid)

#define TAG "[vdspPerformanceTest]"
static struct rpmsg_handle *handle = NULL;

int test_all_mem_copy(const char* serverName, const char* message) 
{
	char buf[RPMSG_SIZE] = {0};
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_SRAM;
	uint32_t buf_size = 10*1024;
    static int32_t  vdsp_id = 0;
    static uint64_t g_p_iova=0;
    static uint64_t g_p_va2=0;
    static uint64_t g_p_iova2=0;
    int32_t ret = 0;
    int32_t testcase = 0;
	char* message1 = new char[RPMSG_SIZE];
    
    if (strcmp(message, "test_all_mem_copy") == 0) testcase = 0;
    else if (strcmp(message, "test_all_mem_copy_1") == 0) testcase = 1;
	else if  (strcmp(message, "test_all_mem_copy_2") == 0) testcase = 2;
	else if  (strcmp(message, "test_all_mem_copy_3") == 0) testcase = 3;
	else if  (strcmp(message, "test_all_mem_copy_4") == 0) testcase = 4;
    else if  (strcmp(message, "test_all_mem_copy_5") == 0) testcase = 5;
    else if  (strcmp(message, "test_all_mem_copy_6") == 0) testcase = 6;
    else testcase = -1;
	FAIL_IF(testcase < 0, "test_all_mem_copy testcase=%d\n", testcase);
    message = "test_all_mem_copy";

    ret = hb_vdsp_init(vdsp_id);
    FAIL_IF(ret != 0, "hb_rpmsg_connect_server ret=%d\n", ret);
    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    FAIL_IF(ret != 0, "hb_rpmsg_connect_server ret=%d\n", ret);

	//alloc buffer
	ret = hb_vdsp_mem_alloc(vdsp_id, buf_size, hbmem_flags, &g_p_va, &g_p_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mem_alloc 1  ret=%d\n", ret);
	printf("%s-%s-%d: g_p_iova=0x%lx g_p_va=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova, g_p_va);
	ret = hb_vdsp_mem_alloc(vdsp_id, buf_size, hbmem_flags, &g_p_va2, &g_p_iova2);
    FAIL_IF(ret != 0, "hb_vdsp_mem_alloc 2 ret=%d\n", ret);
	printf("%s-%s-%d: g_p_iova2=0x%lx g_p_va2=0x%lx.\n", TAG, __func__, __LINE__, g_p_iova2, g_p_va2);
	memset((void *)g_p_va, 0x5A, buf_size);
	memset((void *)g_p_va2, 0xA5, buf_size);

	snprintf(message1, RPMSG_SIZE, "%s#%lu#%lu#%d", message, g_p_iova, g_p_iova2, testcase);
    printf("message1 = %s \n", message1);

    ret = hb_rpmsg_send(handle, message1, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_send ret=%d\n", ret);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_recv ret=%d\n", ret);
    printf("hb_rpmsg_recv success, acore recv is %s\n", buf);

	//free
	usleep(1000);
	ret = hb_vdsp_mem_free(vdsp_id, g_p_va);
    FAIL_IF(ret != 0, "hb_vdsp_mem_free 1 ret=%d\n", ret);
	ret = hb_vdsp_mem_free(vdsp_id, g_p_va2);
    FAIL_IF(ret != 0, "hb_vdsp_mem_free 2 ret=%d\n", ret);
	usleep(1000);
    ret = hb_rpmsg_disconnect_server(handle);
    FAIL_IF(ret != 0, "hb_rpmsg_disconnect_server ret=%d\n", ret);
	ret = hb_vdsp_deinit(vdsp_id);
	FAIL_IF(ret != 0, "hb_vdsp_deinit ret=%d\n", ret);
    return ret;
}