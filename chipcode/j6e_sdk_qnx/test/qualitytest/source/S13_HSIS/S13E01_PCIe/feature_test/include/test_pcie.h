/**
 * @file test_pcie.h
 * @author zhen.fang@horizon.cc
 * @brief
 * @version 0.1
 * @date 2023-12-28
 *
 * @copyright Copyright (c) 2023
 *
 */

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdint.h>
#include <getopt.h>
#include <string.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/mman.h>

#include "hb_pcie_hl.h"
#include "hb_mem_mgr.h"
#include "common_log.h"
// #include "test_parse.h"

#define MaxTopicSize 16
#define MaxBufSize 1 * 1024 * 1024

#ifndef SUCCESS
#define SUCCESS 0
#endif

#ifndef ERROR
#define ERROR -1
#endif

#ifndef SEND
#define SEND 1
#endif

#ifndef RECEIVE
#define RECEIVE 0
#endif

#ifndef MOUDLE
#define MOUDLE "PCIE HAL OS"
#endif


// #endif // TEST_GLOBAL_A

extern unsigned int crc32c_table[256];

#ifdef __cplusplus
extern "C" {
#endif

void alloc_buffer(u_int8_t len, hb_mem_common_buf_t buf);

void free_buffer(hb_mem_common_buf_t buf);

void msleep(unsigned int ms);

void test_sync(pcieHandler ph, int flag, int enable_flag);

void send_wait_ack();

void receive_wait_send();

unsigned int crc32(const unsigned char *data, unsigned int size);

#ifdef __cplusplus
}
#endif