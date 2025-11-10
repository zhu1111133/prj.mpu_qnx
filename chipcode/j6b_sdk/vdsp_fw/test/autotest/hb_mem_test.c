/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <assert.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include <xtensa/hal.h>
#include <xtensa/tie/xt_timer.h>
#include "hb_auto_test.h"
#include "hb_vdsp_log.h"

// #define TEST_SIZE  			(1024 * 50)
// #define TEST_SIZE  			(1024 * 30)
#define TEST_SIZE  			(1024 * 10)
// #define TEST_SIZE  			(1024 * 1)
#define TEST_VAL_1			(0x66)
#define TEST_VAL_2			(0x55)
#define TEST_VAL_3			(0x78)
#define TEST_VAL_4			(0x36)
#define TEST_VAL_5			(0xA5)
#define TEST_VAL_6			(0x5A)

static int8_t _lmem_test_1[TEST_SIZE];
static int8_t _lmem_test_2[TEST_SIZE];
static int8_t _lbuf_test_1[TEST_SIZE] __attribute__((section(".dram1.data")));
static int8_t _lbuf_test_2[TEST_SIZE] __attribute__((section(".dram1.data")));
static int8_t _lnocacheddr_test_1[TEST_SIZE] __attribute__((section(".noncached.data")));
static int8_t _lnocacheddr_test_2[TEST_SIZE] __attribute__((section(".noncached.data")));

static void print_memcpy_perf_info(const char *type_str, int32_t cc1, int32_t cc2, ssize_t buf_len)
{
	int32_t speed = (((float)TEST_SIZE / ((float)(cc2 - cc1) / (float)DSP_FREQ)) / (float)1024 / (float)1024);
	DSP_INFO("%s: cost %dus, speed %d MB/s\n", type_str, (cc2 - cc1)/1000,  speed);
}

int32_t hb_mem_test_performance(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t i, cc1, cc2;
	int32_t sram_addr_src = param[0], sram_addr_dst = param[1];
	int32_t ret = 0;
	int32_t test_size = TEST_SIZE;
	int32_t result = 0;

	uint8_t *ptr = (uint8_t *)param[0];
	uint8_t *ptr2 = (uint8_t *)param[1];

	DSP_INFO("%s: param 0x%x 0x%x\n", __func__, param[0], param[1]);
	xthal_dcache_region_writeback_inv((void *)param[0], test_size);
	xthal_dcache_region_writeback_inv((void *)param[1], test_size);
	DSP_INFO("%s-before: param0(0x%x, 0x%x) => param1(0x%x, 0x%x)\n", __func__, *(ptr), *(ptr+test_size-1), *(ptr2), *(ptr2+test_size-1));

	for(i = 0; i < TEST_SIZE; i++) {
		_lmem_test_1[i] = TEST_VAL_1;
		_lmem_test_2[i] = TEST_VAL_2;
		_lbuf_test_1[i] = TEST_VAL_3;
		_lbuf_test_2[i] = TEST_VAL_4;
		_lnocacheddr_test_1[i] = TEST_VAL_5;
		_lnocacheddr_test_2[i] = TEST_VAL_6;
	}
	xthal_dcache_region_writeback_inv((void *)_lmem_test_1, test_size);
	xthal_dcache_region_writeback_inv((void *)_lmem_test_2, test_size);
	xthal_dcache_region_writeback_inv((void *)_lbuf_test_1, test_size);
	xthal_dcache_region_writeback_inv((void *)_lbuf_test_2, test_size);

	DSP_INFO("sram_addr_src = 0x%x[0x%x].\n", sram_addr_src, *(ptr));
	DSP_INFO("sram_addr_dst = 0x%x[0x%x].\n", sram_addr_dst, *(ptr2));
	DSP_INFO("_lmem_test_1 = 0x%x[0x%x].\n", _lmem_test_1, _lmem_test_1[0]);
	DSP_INFO("_lmem_test_2 = 0x%x[0x%x].\n", _lmem_test_2, _lmem_test_2[0]);
	DSP_INFO("_lbuf_test_1 = 0x%x[0x%x].\n", _lbuf_test_1, _lbuf_test_1[0]);
	DSP_INFO("_lbuf_test_2 = 0x%x[0x%x].\n", _lbuf_test_2, _lbuf_test_2[0]);
	DSP_INFO("_lnocacheddr_test_1 = 0x%x[0x%x].\n", _lnocacheddr_test_1, _lnocacheddr_test_1[0]);
	DSP_INFO("_lnocacheddr_test_2 = 0x%x[0x%x].\n", _lnocacheddr_test_2, _lnocacheddr_test_2[0]);
	DSP_INFO("%s test size 0x%x(%dKB).\n", __func__, TEST_SIZE, TEST_SIZE/1024);
	DSP_INFO("...\n");

	cc1 = XT_RSR_CCOUNT();
	memcpy(_lmem_test_2, _lmem_test_1, TEST_SIZE); //ddr to ddr
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("ddr to ddr", cc1, cc2, TEST_SIZE);

	cc1 = XT_RSR_CCOUNT();
	memcpy(_lmem_test_2, _lbuf_test_1, TEST_SIZE); //tcm to ddr
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("tcm to ddr", cc1, cc2, TEST_SIZE);

	cc1 = XT_RSR_CCOUNT();
	memcpy(_lbuf_test_1, _lmem_test_2, TEST_SIZE); //ddr to tcm
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("ddr to tcm", cc1, cc2, TEST_SIZE);

	cc1 = XT_RSR_CCOUNT();
	memcpy(_lbuf_test_1, _lbuf_test_2, TEST_SIZE); //tcm to tcm
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("tcm to tcm", cc1, cc2, TEST_SIZE);


	cc1 = XT_RSR_CCOUNT();
	memcpy(_lnocacheddr_test_1, (int32_t *)_lbuf_test_2, TEST_SIZE); //tcm to nocacheddr
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("tcm to ddr(nocache)", cc1, cc2, TEST_SIZE);

	cc1 = XT_RSR_CCOUNT();
	memcpy(_lbuf_test_1, (int32_t *)_lnocacheddr_test_1, TEST_SIZE); //nocacheddr to tcm
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("ddr(nocache) to tcm", cc1, cc2, TEST_SIZE);

	cc1 = XT_RSR_CCOUNT();
	memcpy(_lnocacheddr_test_2, (int32_t *)_lnocacheddr_test_1, TEST_SIZE); //nocacheddr to nocacheddr
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("ddr(nocache) to ddr(nocache)", cc1, cc2, TEST_SIZE);


	cc1 = XT_RSR_CCOUNT();
	memcpy((int32_t *)sram_addr_src, (int32_t *)sram_addr_dst, TEST_SIZE); //sram to sram
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("sram to sram", cc1, cc2, TEST_SIZE);


	cc1 = XT_RSR_CCOUNT();
	memcpy((int32_t *)sram_addr_src, _lbuf_test_1, TEST_SIZE); //tcm to sram
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("tcm to sram", cc1, cc2, TEST_SIZE);


	cc1 = XT_RSR_CCOUNT();
	memcpy(_lbuf_test_1, (int32_t *)sram_addr_src, TEST_SIZE); //sram to tcm
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("sram to tcm", cc1, cc2, TEST_SIZE);


	cc1 = XT_RSR_CCOUNT();
	memcpy(_lmem_test_1, (int32_t *)sram_addr_src, TEST_SIZE); //sram to ddr
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("sram to ddr", cc1, cc2, TEST_SIZE);


	cc1 = XT_RSR_CCOUNT();
	memcpy((int32_t *)sram_addr_dst, _lmem_test_1, TEST_SIZE); //ddr to sram
	cc2 = XT_RSR_CCOUNT();
	print_memcpy_perf_info("ddr to sram", cc1, cc2, TEST_SIZE);

	DSP_INFO("...\n");

	xthal_dcache_region_writeback_inv((void *)param[0], test_size);
	xthal_dcache_region_writeback_inv((void *)param[1], test_size);

	return 0;
}

