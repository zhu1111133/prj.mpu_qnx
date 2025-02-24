#include <cstdint>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <math.h>
// #include <sys/syscall.h>
#include <stdlib.h>
#include <poll.h>
#include "hb_vdsp_mgr.h"
#include <thread>
#include "hb_rpmsg_interface.h"
#include <string.h>
#include "../include/common.h"


static int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
static hb_mem_common_buf_t com_buf = {0, };
static hb_mem_common_buf_t info = {0, };
int32_t g_i_vdsp_id = 0;
static int32_t ret = 0;
static uint64_t g_size = 64 * 1024;
static uint64_t g_iova=0;
static char* message1 = new char[RPMSG_SIZE];
static char buf[RPMSG_SIZE] = {0};
static rpmsg_handle *handle = NULL;

int map_common_functions(const char* serverName, const char* message){
    ret = hb_vdsp_init(g_i_vdsp_id);
    FAIL_IF(ret != 0, "hb_vdsp_init ret=%d\n", ret);
    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return -1;
    }
    ret = hb_mem_module_open();
    FAIL_IF(ret != 0, "hb_mem_module_open() ret=%d\n", ret);
    ret = hb_mem_alloc_com_buf(g_size, flags, &com_buf);
    FAIL_IF(ret != 0, "hb_mem_alloc_com_buf ret=%d\n", ret);
    if (com_buf.fd < 0) {
        printf("Failed: com_buf->fd is invalid.\n");
        return -1;
    }
    ret = hb_mem_get_com_buf(com_buf.fd, &info);
    FAIL_IF(ret != 0, "hb_mem_get_com_buf ret=%d\n", ret);
    return 0;
}

int map_rpmsg_functions( const char* message){
    snprintf(message1, RPMSG_SIZE, "%s#%lu", message, g_iova);
    printf("message1:%s\n",message1);
    ret = hb_rpmsg_send(handle, message1, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_send ret=%d\n", ret);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_SIZE);
    printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
    FAIL_IF(ret < 0, "hb_rpmsg_recv ret=%d\n", ret);   
    usleep(1000); 
    return 0;
}

int close_common_functions(int32_t g_i_vdsp_id,hb_mem_common_buf_t *com_buf){
    ret = hb_vdsp_deinit(g_i_vdsp_id);
    FAIL_IF(ret != 0, "hb_vdsp_deinit ret=%d\n", ret);
    ret = hb_mem_free_buf(com_buf->fd);
    FAIL_IF(ret != 0, "hb_mem_free_buf ret=%d\n", ret);
    ret = hb_mem_module_close();
    FAIL_IF(ret != 0, "hb_mem_module_close ret=%d\n", ret);
    ret = hb_rpmsg_disconnect_server(handle);
    FAIL_IF(ret != 0, "hb_rpmsg_disconnect_server ret=%d\n", ret);
    return 0;
}


int test_hb_vdsp_mmu_map_flow_func(const char* serverName, const char* message) {
    map_common_functions(serverName,message);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}

int test_hb_vdsp_mmu_map_deviation(const char* serverName, const char* message) {
    uint64_t offset = 0x1000;
    map_common_functions(serverName,message);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset, g_size - offset , &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}

int test_hb_vdsp_mmu_map_deviation_repeat(const char* serverName, const char* message) {
    map_common_functions(serverName,message);
    uint64_t offset_one = 0x1000;
    uint64_t offset_two = 0x2000;
    uint64_t offset_three = 0x3000;
    uint64_t g_iova1=0;
    uint64_t g_iova2=0;
    uint64_t g_iova3=0;
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset_one, g_size - offset_one, &g_iova1);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset_two, g_size - offset_two, &g_iova2);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset_three, g_size - offset_three, &g_iova3);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    snprintf(message1, RPMSG_SIZE, "%s#%lu#%lu#%lu", message, g_iova1, g_iova2, g_iova3);
    printf("message1:%s",message1);
    ret = hb_rpmsg_send(handle, message1, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_send ret=%d\n", ret);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_SIZE);
    printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
    FAIL_IF(ret < 0, "hb_rpmsg_recv ret=%d\n", ret);   
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset_one);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset_two);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr + offset_three);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}

int test_hb_vdsp_mmu_map_reduce(const char* serverName, const char* message) {
    map_common_functions(serverName,message);
    uint64_t baseAddress = (uint64_t)com_buf.virt_addr; 
    g_size -= 4 * 1024; 
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, baseAddress, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, baseAddress);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);   
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}

int test_hb_vdsp_mmu_map_repeat(const char* serverName, const char* message) {
    map_common_functions(serverName,message);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr);
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}


int test_hb_vdsp_mmu_map_no_address(const char* serverName, const char* message) {
    ret = hb_vdsp_init(g_i_vdsp_id);
    FAIL_IF(ret != 0, "hb_vdsp_init ret=%d\n", ret);
    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
    uint64_t offsetAddress = 0xFFFFFFFFFFFFFFFF;
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, offsetAddress, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    snprintf(message1, RPMSG_SIZE, "%s#%lu", message, g_iova);
    ret = hb_rpmsg_send(handle, message1, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_send ret=%d\n", ret);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_recv ret=%d\n", ret);
    usleep(1000);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, offsetAddress);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_deinit(g_i_vdsp_id);
    FAIL_IF(ret != 0, "hb_vdsp_deinit ret=%d\n", ret);
    return 0;
}

int test_hb_vdsp_unmap_four(const char* serverName, const char* message) {
    map_common_functions(serverName,message);
    uint64_t baseAddress = (uint64_t)com_buf.virt_addr; 
    size_t offset_one = 0x1000;
    size_t offset_two = 0x2000;
    size_t offset_three = 0x3000;
    uint64_t offsetAddress_one = baseAddress + offset_one;
    uint64_t offsetAddress_two = baseAddress + offset_two;
    uint64_t offsetAddress_three = baseAddress + offset_three;
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, offsetAddress_one, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, offsetAddress_two, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, offsetAddress_three, g_size, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, offsetAddress_one);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, offsetAddress_two);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, offsetAddress_three);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, offsetAddress_three);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}


int test_hb_vdsp_mmu_map_exceed(const char* serverName, const char* message) {
    map_common_functions(serverName,message);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, g_size+1, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    snprintf(message1, RPMSG_SIZE, "%s#%lu", message, g_iova);
    ret = hb_rpmsg_send(handle, message1, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_send ret=%d\n", ret);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_SIZE);
    FAIL_IF(ret < 0, "hb_rpmsg_recv ret=%d\n", ret);   
    usleep(1000);  
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}

int test_hb_vdsp_mmu_map_4kb1(const char* serverName, const char* message) {
    map_common_functions(serverName,message);
    ret = hb_vdsp_mmu_map(g_i_vdsp_id, (uint64_t)com_buf.virt_addr, 0x1000, &g_iova);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_map ret=%d\n", ret);
    map_rpmsg_functions(message);
    ret = hb_vdsp_mmu_unmap(g_i_vdsp_id, (uint64_t)com_buf.virt_addr);
    FAIL_IF(ret != 0, "hb_vdsp_mmu_unmap ret=%d\n", ret);
    close_common_functions(g_i_vdsp_id, &com_buf);
    return 0;
}