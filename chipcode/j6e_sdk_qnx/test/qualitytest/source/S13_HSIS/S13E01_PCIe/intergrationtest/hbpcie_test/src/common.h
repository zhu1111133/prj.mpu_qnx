/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef _SRC_COMMON_H_
#define _SRC_COMMON_H_

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>


#define TEST_DMA_BAR_NAME_LEN			32u
#define TEST_DMA_BAR_NAME				"test_dma_bar"
#define TEST_BASIC_BAR_NAME				"test_basic_bar"
#define TEST_BAR_SIZE					0x1000
#define TEST_DMA_BUF_SIZE				0x100000
#define TEST_GUARD_URIQ_ID				31u

#define EP_DMA_BUF_PHYS_OFFSET			0x08
#define RC_DMA_BUF_PHYS_OFFSET			0x00
#define PCIE_TEST_INIT_STATUS_OFFSET	0x100
#define PCIE_TEST_ACK_START_OFFSET		0x200
#define PCIE_MAGIC_NUM					0x5f3759df
#define PCIE_DMA_CHANNEL_MAX			32u
#define PCIE_UBAR_SHARED_FLAG			HB_PCIE_BAR_FLAG_SHARED

#define DMA_TEST_RECEIVER_ACK_OFFSET(ch) (PCIE_TEST_ACK_START_OFFSET + ch*4)
#define DMA_TEST_HANDLER_ACK_OFFSET(id) (DMA_TEST_RECEIVER_ACK_OFFSET(32) + id*4)

extern int g_exit_flag;

struct PCIeHeader {
	uint32_t crc;
	uint64_t frame_id;
	int32_t channel_id;
	uint64_t dest_adrr;
};

enum pcie_test_type {
	INVALID_TYPE = 0,
	DMA_TEST_TYPE,
	BAR_TEST_TYPE,
	UIRQ_TEST_TYPE,
	MAP_TEST_TYPE,
	TIME_TEST_TYPE
};

enum pcie_init_type {
	single_init_type = 0,
	multiple_init_type
};

enum bar_ops_type {
	NORMAL_BAR_OPS = 0,
	P2P_BAR_OPS
};

enum dma_test_mode {
	DMA_RECV_TEST = 0,
	DMA_WRITE_TEST,
	DMA_WRITE_READ_TEST
};

enum test_init_status {
	INVALID_STATE = 0,
	INITIAL_STATE,
	ONE_END_READY_STATE,
	HANDSHAKE_SUC_STATE,
	TEST_STATUS_MAX_VAL = HANDSHAKE_SUC_STATE,
};

enum bar_test_mode {
	BAR_WRITE_TEST = 0,
	BAR_READ_TEST,
	NORMAL_BAR_TEST_MODE_ID = BAR_READ_TEST,
	BAR_DMA_WRITE_TEST,
	BAR_DMA_READ_TEST,        //only use in p2p
	BAR_TEST_MODE_MAX_ID = BAR_DMA_READ_TEST
};

enum time_test_type {
	pps_source_set_pcie = 0,
	pps_source_set_other,
	pps_on_test_type,
	pps_off_test_type,
	snapshot_on_test_type,
	snapshot_off_test_type,
	snapshot_time_get_type,
	local_time_test_get_type,
	local_time_test_set_type,
	ptm_on_test_type,
	ptm_off_test_type,
	local_time_sync_type,
};

struct p2p_test_info
{
	uint32_t p2p_test_flag;
	uint32_t p_bid;
	uint32_t p_cdid;
};

struct bar_test_info
{
	uint32_t bar_loop;
	enum bar_test_mode bar_test_mode;
	uint32_t bar_name_index;
	uint32_t bar_flag;
};

struct uirq_test_info
{
	int32_t install_handler_id;
	int32_t trigger_irq_id;
};

struct dma_test_info
{
	uint32_t channel;
	char *local_dma_buf;
	uint64_t local_dma_buf_phys;
	uint64_t remote_dma_buf_phys;
	uint32_t dma_test_mode;
	int32_t dma_ts;
	int32_t strict_mode;
	uint64_t dma_receive_cnt;
	uint64_t dma_write_cnt;
	uint32_t chan_num;
	uint32_t dma_perf_test;
	uint32_t dma_rw_cnt;
};

struct test_information
{
	int32_t handle;
	int32_t rc_mode;
	int32_t bus_id;
	int32_t cd_id;
	int32_t intval;
	int32_t frame_check;
	int32_t verify_check;
	int32_t wait_ack;
	int32_t buf_size;
	uint32_t fram_id;
	uint32_t init_status[PCIE_DMA_CHANNEL_MAX];
	uint32_t unmap_flag;
	struct p2p_test_info p2p_info;
	struct bar_test_info bar_info;
	struct uirq_test_info uirq_info;
	struct dma_test_info dma_info;
	uint32_t time_test_mode;
};

unsigned int crc32(char *data, unsigned int size);
void msleep(unsigned int ms);
int random_size(int min, int max);
void random_buf(char *buf, int size);


uint32_t install_guard_irq(struct test_information *test_info);
int32_t pcie_test_guard_init(struct test_information *test_info);
int get_dma_buf_phys(int handle, uint64_t *rc_dma_buf_phys,
							uint64_t *ep_dma_buf_phys, int rc_mode);

int set_receiver_ack(int handle, int chan, int done);
void wait_receiver_ack(int handle, int chan);
int set_handler_ack(struct test_information *test_info, int id, int done);
void wait_handler_ack(struct test_information *test_info, int id);

int32_t test_basic_info_init(struct test_information *test_info, enum bar_ops_type bar_ops_type);
int32_t test_dma_info_init(struct test_information *test_info, uint64_t alloc_size);
void test_dma_info_deinit(struct test_information *test_info);

int32_t time_sync_test(struct test_information *test_info);
uint32_t pcie_uirq_test(struct test_information *test_info);
int32_t map_rc_test(struct test_information *test_info);
int32_t mem_test(struct test_information *test_info);
uint32_t pcie_bar_test(struct test_information *test_info);
uint32_t pcie_dma_test(struct test_information *test_info);

#endif// _SRC_COMMON_H_
