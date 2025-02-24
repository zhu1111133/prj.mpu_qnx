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
// #define TEST_SIZE  			(1024 * 10)
#define TEST_SIZE  			(1024 * 1)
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

int32_t test_all_mem_copy(int32_t *param)
{
	int32_t i, cc1, cc2;
	int32_t sram_addr_src = param[0];
	int32_t sram_addr_dst = param[1];
	int32_t testcase = param[2];
	int32_t ret = 0;
	int32_t test_size = TEST_SIZE;
	int32_t result = 0;

	uint8_t *ptr = (uint8_t *)param[0];
	uint8_t *ptr2 = (uint8_t *)param[1];

	DSP_INFO("%s: param 0x%x 0x%x\n", __func__, param[0], param[1]);
	xthal_dcache_region_writeback_inv((void *)(uintptr_t)param[0], test_size);
	xthal_dcache_region_writeback_inv((void *)(uintptr_t)param[1], test_size);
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

    DSP_INFO("%s testcase is %d.\n", __func__, testcase);
	DSP_INFO("%s test size 0x%x.\n", __func__, TEST_SIZE);
	DSP_INFO("sram_addr_src = 0x%x[0x%x].\n", sram_addr_src, *(ptr));
	DSP_INFO("sram_addr_dst = 0x%x[0x%x].\n", sram_addr_dst, *(ptr2));
	DSP_INFO("_lmem_test_1 = 0x%x[0x%x].\n", _lmem_test_1, _lmem_test_1[0]);
	DSP_INFO("_lmem_test_2 = 0x%x[0x%x].\n", _lmem_test_2, _lmem_test_2[0]);
	DSP_INFO("_lbuf_test_1 = 0x%x[0x%x].\n", _lbuf_test_1, _lbuf_test_1[0]);
	DSP_INFO("_lbuf_test_2 = 0x%x[0x%x].\n", _lbuf_test_2, _lbuf_test_2[0]);
	DSP_INFO("_lnocacheddr_test_1 = 0x%x[0x%x].\n", _lnocacheddr_test_1, _lnocacheddr_test_1[0]);
	DSP_INFO("_lnocacheddr_test_2 = 0x%x[0x%x].\n", _lnocacheddr_test_2, _lnocacheddr_test_2[0]);

    if ( testcase == 0 || testcase == 5)
	{
		cc1 = XT_RSR_CCOUNT();
		for (int i = 0; i < 1024*250; i++) {
			memcpy(_lmem_test_2, _lmem_test_1, TEST_SIZE);  //ddr to ddr  for test
		}
		cc2 = XT_RSR_CCOUNT();
		DSP_INFO("test_all_mem_copy_5: %d ms\n", (cc2 - cc1)/1000/1000);
		if (((cc2 - cc1)/1000/1000) >= 1000 )
		{
			DSP_ERR("test_all_mem_copy_5:performance test fail\n");
		}
	}

	if ( testcase == 0 || testcase == 4)
	{
		cc1 = XT_RSR_CCOUNT();
		for (int i = 0; i < 1024*1024*2; i++) {
			memcpy(_lmem_test_2, _lbuf_test_1, TEST_SIZE); //tcm to ddr
		}
		cc2 = XT_RSR_CCOUNT();
		DSP_INFO("test_all_mem_copy_4:%d ms\n", (cc2 - cc1)/1000/1000);
		if (((cc2 - cc1)/1000/1000) >= 1000 )
		{
			DSP_ERR("test_all_mem_copy_4:performance test fail\n");
		}
	}	

    if ( testcase == 0 || testcase == 3)
	{
		cc1 = XT_RSR_CCOUNT();
		for (int i = 0; i < 1024*1024*2; i++) {
			memcpy(_lbuf_test_1, _lmem_test_2, TEST_SIZE); //ddr to tcm
		}
		cc2 = XT_RSR_CCOUNT();
		DSP_INFO("test_all_mem_copy_3:%d ms\n", (cc2 - cc1)/1000/1000);
		if (((cc2 - cc1)/1000/1000) >= 1000 )
		{
			DSP_ERR("test_all_mem_copy_3:performance test fail\n");
		}
	}

    if ( testcase == 0 || testcase == 6)
	{
        cc1 = XT_RSR_CCOUNT();
		for (int i = 0; i < 1024*1024*5/2; i++) {
			memcpy(_lbuf_test_1, _lbuf_test_2, TEST_SIZE); //tcm to tcm
		}
		cc2 = XT_RSR_CCOUNT();
		DSP_INFO("test_all_mem_copy_6:%d ms \n", (cc2 - cc1)/1000/1000);
		if (((cc2 - cc1)/1000/1000) >= 1000 )
		{
			DSP_ERR("test_all_mem_copy_6:performance test fail\n");
		}
	}

	if ( testcase == 0 || testcase == 2)
	{
		cc1 = XT_RSR_CCOUNT();
		for (int i = 0; i < 1024*1024; i++) {
			memcpy((int32_t *)sram_addr_src, (int32_t *)sram_addr_dst, TEST_SIZE); //sram to sram
		}
		cc2 = XT_RSR_CCOUNT();
		DSP_INFO("test_all_mem_copy_2:%d ms\n", (cc2 - cc1)/1000/1000);
		if (((cc2 - cc1)/1000/1000) >= 1000 )
		{
			DSP_ERR("test_all_mem_copy_2:performance test fail\n");
		}
	}

	if ( testcase == 0 || testcase == 1)
	{
		cc1 = XT_RSR_CCOUNT();
		for (int i = 0; i < 1024*1024; i++) {
			memcpy(_lmem_test_1, (int32_t *)sram_addr_src, TEST_SIZE); //sram to ddr
		}
		cc2 = XT_RSR_CCOUNT();
		DSP_INFO("test_all_mem_copy_1:%d ms\n", (cc2 - cc1)/1000/1000);
		if (((cc2 - cc1)/1000/1000) >= 1000 )
		{
			DSP_ERR("test_all_mem_copy_1:performance test fail\n");
		}
	}

	// cc1 = XT_RSR_CCOUNT();
	// for (int i = 0; i < 1024*1024; i++) {
	// 	memcpy((int32_t *)sram_addr_src, _lbuf_test_1, TEST_SIZE); //tcm to sram
	// }
	// cc2 = XT_RSR_CCOUNT();
	// DSP_INFO("tcm to sram cost:%d ms\n", (cc2 - cc1)/1000/1000);


	// cc1 = XT_RSR_CCOUNT();
	// for (int i = 0; i < 1024*1024; i++) {
	// 	memcpy(_lbuf_test_1, (int32_t *)sram_addr_src, TEST_SIZE); //sram to tcm
	// }
	// cc2 = XT_RSR_CCOUNT();
	// DSP_INFO("sram to tcm cost:%d ms\n", (cc2 - cc1)/1000/1000);

	// cc1 = XT_RSR_CCOUNT();
	// for (int i = 0; i < 1024*1024; i++) {
	// 	memcpy((int32_t *)sram_addr_dst, _lmem_test_1, TEST_SIZE); //ddr to sram
	// }
	// cc2 = XT_RSR_CCOUNT();
	// DSP_INFO("ddr to sram cost:%d ms\n", (cc2 - cc1)/1000/1000);

	// cc1 = XT_RSR_CCOUNT();
	// memcpy(_lnocacheddr_test_1, (int32_t *)_lbuf_test_2, TEST_SIZE); //tcm to nocacheddr
	// cc2 = XT_RSR_CCOUNT();
	// DSP_INFO("tcm to nocacheddr cost:%d ms\n", (cc2 - cc1)/1000/1000);

	// cc1 = XT_RSR_CCOUNT();
	// memcpy(_lbuf_test_1, (int32_t *)_lnocacheddr_test_1, TEST_SIZE); //nocacheddr to tcm
	// cc2 = XT_RSR_CCOUNT();
	// DSP_INFO("nocacheddr to tcm cost:%d ms\n", (cc2 - cc1)/1000/1000);

	// cc1 = XT_RSR_CCOUNT();
	// memcpy(_lnocacheddr_test_2, (int32_t *)_lnocacheddr_test_1, TEST_SIZE); //nocacheddr to nocacheddr
	// cc2 = XT_RSR_CCOUNT();
	// DSP_INFO("nocacheddr to nocacheddr cost:%d ms\n", (cc2 - cc1)/1000/1000);


	xthal_dcache_region_writeback_inv((void *)param[0], test_size);
	xthal_dcache_region_writeback_inv((void *)param[1], test_size);

	return 0;
}

