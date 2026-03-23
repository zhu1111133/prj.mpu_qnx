/*
 * Copyright (c) 2021 Horizon Robotics.All Rights Reserved.
 *  \file   crypto_test_ta.c
 *  \brief  Linux CLI tool to call crypto TA
 *  \author yinling.he
 *  \date   2024.02.01
 */
#include <err.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#include <tee_client_api.h>
#include "test_optee_api.h"
#include "osal.h"

#define TEST_UUID \
    { 0xdcc75b9c, 0x4af2, 0x4067, \
        { 0xad, 0x6f, 0xb6, 0x57, 0x7b, 0xe8, 0x24, 0xae } }

// 测试 TEEC_AllocateSharedMemory 的函数
static void test_allocate_shared_memory() {
    TEEC_Result res;
    TEEC_Context ctx;
    TEEC_Session session;
    TEEC_SharedMemory shared_mem;

    // 初始化 TEEC 上下文
    res = TEEC_InitializeContext(NULL, &ctx);
    if (res != TEEC_SUCCESS) {
        printf("Failed to initialize context: 0x%x\n", res);
        return;
    }

    // 分配共享内存
    shared_mem.size = 1024;  // 分配 1024 字节
    shared_mem.flags = TEEC_MEM_INPUT | TEEC_MEM_OUTPUT;
    shared_mem.buffer = NULL;

    res = TEEC_AllocateSharedMemory(&ctx, &shared_mem);
    if (res != TEEC_SUCCESS) {
        printf("Failed to allocate shared memory: 0x%x\n", res);
    } else {
        printf("Shared memory allocated successfully. Address: %p\n", shared_mem.buffer);

        // 测试内存写入
        /* printf("Data written to shared memory: %s\n", (char *)shared_mem.buffer); */
        strcpy((char *)shared_mem.buffer, "Hello, Trusted World!");
        printf("Data written to shared memory: %s\n", (char *)shared_mem.buffer);

        // 释放共享内存
        TEEC_ReleaseSharedMemory(&shared_mem);
        printf("Shared memory released successfully.\n");
    }

    // 打开会话
    TEEC_UUID uuid = TEST_UUID;
    res = TEEC_OpenSession(&ctx, &session, &uuid, TEEC_LOGIN_PUBLIC, NULL, NULL, NULL);
    if (res != TEEC_SUCCESS) {
        printf("Failed to open session: 0x%x\n", res);
        TEEC_FinalizeContext(&ctx);
        return;
    }

    // 关闭会话
    TEEC_CloseSession(&session);
	osal_pr_info("TEEC_CloseSession successfully\n");
    // 清理上下文
    TEEC_FinalizeContext(&ctx);
	osal_pr_info("TEEC_FinalizeContext successfully\n");
}

int main(int argc, char *argv[])
{
    test_allocate_shared_memory();
	osal_pr_info("test successfully\n");
}
