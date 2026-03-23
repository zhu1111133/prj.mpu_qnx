/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <string.h>
#include <math.h>
#include <xtensa/xtutil.h>
#include <xtensa/hal.h>
#include "hb_vdsp_common.h"
#include "idma_tests.h"
#include "hb_auto_test.h"
#include "hb_vdsp_log.h"

// #define IMAGE_TEST_PERF_SIZE	(1024 * 100)
// #define IMAGE_TEST_PERF_SIZE	(1024 * 50)
#define IMAGE_TEST_PERF_SIZE	(1024 * 20)
#define TEST_VAL_PERF_1		(0x66)
#define TEST_VAL_PERF_2		(0x55)
#define TEST_VAL_PERF_3		(0x78)
#define TEST_VAL_PERF_4		(0x5A)

#define IDMA_XFER_PERF_SIZE		(IMAGE_TEST_PERF_SIZE)

IDMA_BUFFER_DEFINE(g_idma_1d_task_perf, 1, IDMA_1D_DESC);
IDMA_BUFFER_DEFINE(g_idma_2d_task_perf, 1, IDMA_2D_DESC);
IDMA_BUFFER_DEFINE(g_idma_2d_buf_perf, 1, IDMA_2D_DESC);
IDMA_BUFFER_DEFINE(g_idma_1d_buf_perf, 1, IDMA_1D_DESC);

static uint8_t _lddr1_perf[IDMA_XFER_PERF_SIZE];
static uint8_t _lddr2_perf[IDMA_XFER_PERF_SIZE];
static uint8_t _ltcmbuf1_perf[IDMA_XFER_PERF_SIZE] __attribute__((section(".dram0.data")));
static uint8_t _ltcmbuf2_perf[IDMA_XFER_PERF_SIZE] __attribute__((section(".dram1.data")));
static uint8_t _lnocacheddr1_perf[IDMA_XFER_PERF_SIZE] __attribute__((section(".noncached.data")));
static uint8_t _lnocacheddr2_perf[IDMA_XFER_PERF_SIZE] __attribute__((section(".noncached.data")));

static void idma_perf_cb_func (void* data)
{
	//printf("%s %p is done: %d.\n", __func__, data, idma_task_status((idma_buffer_t*)data));
}

static int32_t hb_idma_task_mode_1d_test_performance(uint8_t *dstbuf, uint8_t *srcbuf, int32_t size, int32_t pif_req)
{
	int32_t idx = 0;
	idma_status_t ret;
	uint32_t count1, count2;
	uint32_t speed = 0;

	(void)memset(dstbuf, TEST_VAL_PERF_1, size);
	(void)memset(srcbuf, TEST_VAL_PERF_2, size);
	xthal_dcache_region_writeback_inv(dstbuf, size);
	xthal_dcache_region_writeback_inv(srcbuf, size);
	DSP_DBG("before: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	ret = idma_init(0, MAX_BLOCK_2, pif_req, TICK_CYCLES_8, 0, NULL);

	count1 = XT_RSR_CCOUNT();
	idma_copy_task(g_idma_1d_task_perf, dstbuf, srcbuf, size, 0, g_idma_1d_task_perf, idma_perf_cb_func);
	idma_hw_wait_all();
	while (idma_task_status(g_idma_1d_task_perf) > 0) {
		idma_process_tasks();
	}
	count2 = XT_RSR_CCOUNT();
	speed = (((float)size / ((float)(count2 - count1) / (float)DSP_FREQ)) / (float)1024 / (float)1024);
	DSP_DBG("idma task mode 1d cost ccount2 = %d %d %d.\n", count1, count2, (count2-count1));
	DSP_INFO("idma task mode 1d pif_req-%d, size-%d, cost time = %dus speed = %d MB/s.\n", pif_req, size, (count2 - count1)/1000, speed);

	idma_stop();

	xthal_dcache_region_writeback_inv((void *)dstbuf, size);

	for (idx = 0; idx < size; idx++) {
		if (dstbuf[idx] != TEST_VAL_PERF_2) {
			DSP_ERR("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", dstbuf[idx], TEST_VAL_PERF_2);
			return VDSP_ERR_FAULT;
		}
	}

	DSP_DBG("after: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	return 0;
}

static int32_t hb_idma_task_mode_2d_test_performance(uint8_t *dstbuf, uint8_t *srcbuf, int32_t size, int32_t pif_req, int32_t rowsize)
{
	int32_t idx = 0;
	idma_status_t ret;
	uint32_t count1, count2;
	uint32_t speed = 0;

	(void)memset(dstbuf, TEST_VAL_PERF_3, size);
	(void)memset(srcbuf, TEST_VAL_PERF_4, size);
	xthal_dcache_region_writeback_inv(dstbuf, size);
	xthal_dcache_region_writeback_inv(srcbuf, size);
	DSP_DBG("before: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	ret = idma_init(0, MAX_BLOCK_2, pif_req, TICK_CYCLES_8, 0, NULL);

	count1 = XT_RSR_CCOUNT();
	idma_copy_2d_task(g_idma_2d_task_perf, dstbuf, srcbuf, rowsize, 0, size/rowsize, 0, rowsize, g_idma_2d_task_perf, idma_perf_cb_func);
	idma_hw_wait_all();
	while (idma_task_status(g_idma_1d_task_perf) > 0) {
		idma_process_tasks();
	}
	count2 = XT_RSR_CCOUNT();
	speed = (((float)size / ((float)(count2 - count1) / (float)DSP_FREQ)) / (float)1024 / (float)1024);
	DSP_DBG("idma task mode 2d cost ccount2 = %d %d %d.\n", count1, count2, (count2-count1));
	DSP_INFO("idma task mode 2d pif_req-%d, rowsize-%d, size-%d, cost time = %dus speed = %d MB/s.\n", pif_req, rowsize, size, (count2 - count1)/1000, speed);

	idma_stop();

	xthal_dcache_region_writeback_inv((void *)dstbuf, size);

	for (idx = 0; idx < size; idx++) {
		if (dstbuf[idx] != TEST_VAL_PERF_4) {
			DSP_ERR("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", dstbuf[idx], TEST_VAL_PERF_4);
			return VDSP_ERR_FAULT;
		}
	}

	DSP_DBG("after: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	return 0;
}

static int32_t hb_idma_fixbuffer_1d_performance(uint8_t *dstbuf, uint8_t *srcbuf, int32_t size)
{
	int32_t idx = 0;
	idma_status_t ret;
	uint32_t count1, count2;
	uint32_t speed = 0;

	idma_init(0, MAX_BLOCK_2, 32, TICK_CYCLES_8, 0, NULL);

	//1d
	(void)memset(dstbuf, TEST_VAL_PERF_3, size);
	(void)memset(srcbuf, TEST_VAL_PERF_4, size);
	xthal_dcache_region_writeback_inv(dstbuf, size);
	xthal_dcache_region_writeback_inv(srcbuf, size);
	DSP_DBG("before-1d: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	idma_init_loop(g_idma_1d_buf_perf, IDMA_1D_DESC, 1, NULL, NULL);

	count1 = XT_RSR_CCOUNT();
	ret = idma_copy_desc(dstbuf, srcbuf, size, 0);
	idma_hw_wait_all();
	while( idma_desc_done(ret) != 1 ) { 
		idma_buffer_status(); 
	}
	count2 = XT_RSR_CCOUNT();
	speed = (((float)size / ((float)(count2 - count1) / (float)DSP_FREQ)) / (float)1024 / (float)1024);
	DSP_DBG("idma fixbuffer mode 1d cost ccount2 = %d %d %d.\n", count1, count2, (count2-count1));
	DSP_INFO("idma fixbuffer mode 1d size-%d, cost time = %dus speed = %d MB/s.\n", size, (count2 - count1)/1000, speed);

	idma_stop();
	xthal_dcache_region_writeback_inv((void *)dstbuf, size);
	for (idx = 0; idx < size; idx++) {
		if (dstbuf[idx] != TEST_VAL_PERF_4) {
			DSP_ERR("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", dstbuf[idx], TEST_VAL_PERF_2);
			return VDSP_ERR_FAULT;
		}
	}
	DSP_DBG("after-1d: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	return 0;
}

static int32_t hb_idma_fixbuffer_2d_performance(uint8_t *dstbuf, uint8_t *srcbuf, int32_t size, int32_t rowsize)
{
	int32_t idx = 0;
	idma_status_t ret;
	uint32_t count1, count2;
	uint32_t speed = 0;

	idma_init(0, MAX_BLOCK_2, 32, TICK_CYCLES_8, 0, NULL);

	//2d
	(void)memset(dstbuf, TEST_VAL_PERF_1, size);
	(void)memset(srcbuf, TEST_VAL_PERF_2, size);
	xthal_dcache_region_writeback_inv(dstbuf, size);
	xthal_dcache_region_writeback_inv(srcbuf, size);
	DSP_DBG("before-2d: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	idma_init_loop(g_idma_2d_buf_perf, IDMA_2D_DESC, 1, g_idma_2d_buf_perf, idma_perf_cb_func);

	count1 = XT_RSR_CCOUNT();
	ret = idma_copy_2d_desc(dstbuf, srcbuf, rowsize, 0, size/rowsize, rowsize, rowsize);
	idma_hw_wait_all();
	while(idma_desc_done(ret) != 1) {
		idma_buffer_status();
	}
	count2 = XT_RSR_CCOUNT();
	speed = (((float)size / ((float)(count2 - count1) / (float)DSP_FREQ)) / (float)1024 / (float)1024);

	DSP_DBG("idma fixbuffer mode 2d cost ccount2 = %d %d %d.\n", count1, count2, (count2-count1));
	DSP_INFO("idma fixbuffer mode 2d rowsize-%d, size-%d, cost time = %dus speed = %d MB/s.\n", rowsize, size, (count2 - count1)/1000, speed);

	idma_stop();

	xthal_dcache_region_writeback_inv((void *)dstbuf, size);
	for (idx = 0; idx < size; idx++) {
		if (dstbuf[idx] != TEST_VAL_PERF_2) {
			DSP_ERR("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", dstbuf[idx], TEST_VAL_PERF_2);
			return VDSP_ERR_FAULT;
		}
	}
	DSP_DBG("after-2d: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	return 0;
}

int32_t hb_idma_test_performance(void)
{
	int32_t ret;
	int32_t idx;
	int32_t rowsize2d;
	int32_t pif_req;

	DSP_INFO("%s size=0x%x _lddr1_perf=0x%x, _lddr2_perf=0x%x, _ltcmbuf1_perf=0x%x, _ltcmbuf2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lddr1_perf, _lddr2_perf, _ltcmbuf1_perf, _ltcmbuf2_perf);

	DSP_INFO("%s idma task mode 1d tcm => ddr size=0x%x _ltcmbuf1_perf=0x%x => _lddr1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf1_perf, _lddr1_perf);
	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		ret = hb_idma_task_mode_1d_test_performance(_lddr1_perf, _ltcmbuf1_perf, IDMA_XFER_PERF_SIZE, pif_req);
		if (ret < 0) {
			DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}

	DSP_INFO("\n\n");

	DSP_INFO("%s idma task mode 1d ddr => tcm size=0x%x _lddr1_perf=0x%x => _ltcmbuf1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lddr1_perf, _ltcmbuf1_perf);
	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		ret = hb_idma_task_mode_1d_test_performance(_ltcmbuf1_perf, _lddr1_perf, IDMA_XFER_PERF_SIZE, pif_req);
		if (ret < 0) {
			DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma task mode 2d tcm => ddr size=0x%x _ltcmbuf1_perf=0x%x => _lddr1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf1_perf, _lddr1_perf);

	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		for (rowsize2d = 32; rowsize2d < 1025; rowsize2d *=2) {
			ret = hb_idma_task_mode_2d_test_performance(_lddr1_perf, _ltcmbuf1_perf, IDMA_XFER_PERF_SIZE, pif_req, rowsize2d);
			if (ret < 0) {
				DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
				return ret;
			}
		}
	}

	DSP_INFO("\n\n");

	DSP_INFO("%s idma task mode 2d ddr => tcm size=0x%x _lddr1_perf=0x%x => _ltcmbuf1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lddr1_perf, _ltcmbuf1_perf);
	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		for (rowsize2d = 32; rowsize2d < 1025; rowsize2d *=2) {
			ret = hb_idma_task_mode_2d_test_performance(_ltcmbuf1_perf, _lddr1_perf, IDMA_XFER_PERF_SIZE, pif_req, rowsize2d);
			if (ret < 0) {
				DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
				return ret;
			}
		}
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 1d tcm => ddr size=0x%x _ltcmbuf2_perf=0x%x => _lddr2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf2_perf, _lddr2_perf);
	ret = hb_idma_fixbuffer_1d_performance(_lddr2_perf, _ltcmbuf2_perf, IDMA_XFER_PERF_SIZE);
	if (ret < 0) {
		DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
		return ret;
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 1d ddr => tcm size=0x%x _lddr2_perf=0x%x => _ltcmbuf2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lddr2_perf, _ltcmbuf2_perf);
	ret = hb_idma_fixbuffer_1d_performance(_ltcmbuf2_perf, _lddr2_perf, IDMA_XFER_PERF_SIZE);
	if (ret < 0) {
		DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
		return ret;
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 2d tcm => ddr size=0x%x _ltcmbuf2_perf=0x%x => _lddr2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf2_perf, _lddr2_perf);
	for (rowsize2d = 2; rowsize2d < 1025; rowsize2d *=2) {
		ret = hb_idma_fixbuffer_2d_performance(_lddr2_perf, _ltcmbuf2_perf, IDMA_XFER_PERF_SIZE, rowsize2d);
		if (ret < 0) {
			DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 2d ddr => tcm size=0x%x _lddr2_perf=0x%x => _ltcmbuf2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lddr2_perf, _ltcmbuf2_perf);
	for (rowsize2d = 2; rowsize2d < 1025; rowsize2d *=2) {
		ret = hb_idma_fixbuffer_2d_performance(_ltcmbuf2_perf, _lddr2_perf, IDMA_XFER_PERF_SIZE, rowsize2d);
		if (ret < 0) {
			DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}
	DSP_INFO("\n\n");


	DSP_INFO("nocache performance: \n\n");
	DSP_INFO("%s size=0x%x _lnocacheddr1_perf=0x%x, _lnocacheddr2_perf=0x%x, _ltcmbuf1_perf=0x%x, _ltcmbuf2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lnocacheddr1_perf, _lnocacheddr2_perf, _ltcmbuf1_perf, _ltcmbuf2_perf);

	DSP_INFO("%s idma task mode 1d tcm => ddr size=0x%x _ltcmbuf1_perf=0x%x => _lnocacheddr1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf1_perf, _lnocacheddr1_perf);
	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		ret = hb_idma_task_mode_1d_test_performance(_lnocacheddr1_perf, _ltcmbuf1_perf, IDMA_XFER_PERF_SIZE, pif_req);
		if (ret < 0) {
			DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}

	DSP_INFO("\n\n");

	DSP_INFO("%s idma task mode 1d ddr => tcm size=0x%x _lnocacheddr1_perf=0x%x => _ltcmbuf1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lnocacheddr1_perf, _ltcmbuf1_perf);
	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		ret = hb_idma_task_mode_1d_test_performance(_ltcmbuf1_perf, _lnocacheddr1_perf, IDMA_XFER_PERF_SIZE, pif_req);
		if (ret < 0) {
			DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma task mode 2d tcm => ddr size=0x%x _ltcmbuf1_perf=0x%x => _lnocacheddr1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf1_perf, _lnocacheddr1_perf);

	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		for (rowsize2d = 32; rowsize2d < 1025; rowsize2d *=2) {
			ret = hb_idma_task_mode_2d_test_performance(_lnocacheddr1_perf, _ltcmbuf1_perf, IDMA_XFER_PERF_SIZE, pif_req, rowsize2d);
			if (ret < 0) {
				DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
				return ret;
			}
		}
	}

	DSP_INFO("\n\n");

	DSP_INFO("%s idma task mode 2d ddr => tcm size=0x%x _lnocacheddr1_perf=0x%x => _ltcmbuf1_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lnocacheddr1_perf, _ltcmbuf1_perf);
	for (pif_req = 1; pif_req <= XCHAL_IDMA_MAX_OUTSTANDING_REQ; pif_req *=2) {
		for (rowsize2d = 32; rowsize2d < 1025; rowsize2d *=2) {
			ret = hb_idma_task_mode_2d_test_performance(_ltcmbuf1_perf, _lnocacheddr1_perf, IDMA_XFER_PERF_SIZE, pif_req, rowsize2d);
			if (ret < 0) {
				DSP_ERR("%s idma task mode tcm => ddr wrong\n", __func__);
				return ret;
			}
		}
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 1d tcm => ddr size=0x%x _ltcmbuf2_perf=0x%x => _lnocacheddr2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf2_perf, _lnocacheddr2_perf);
	ret = hb_idma_fixbuffer_1d_performance(_lnocacheddr2_perf, _ltcmbuf2_perf, IDMA_XFER_PERF_SIZE);
	if (ret < 0) {
		DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
		return ret;
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 1d ddr => tcm size=0x%x _lnocacheddr2_perf=0x%x => _ltcmbuf2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lnocacheddr2_perf, _ltcmbuf2_perf);
	ret = hb_idma_fixbuffer_1d_performance(_ltcmbuf2_perf, _lnocacheddr2_perf, IDMA_XFER_PERF_SIZE);
	if (ret < 0) {
		DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
		return ret;
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 2d tcm => ddr size=0x%x _ltcmbuf2_perf=0x%x => _lnocacheddr2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _ltcmbuf2_perf, _lnocacheddr2_perf);
	for (rowsize2d = 2; rowsize2d < 1025; rowsize2d *=2) {
		ret = hb_idma_fixbuffer_2d_performance(_lnocacheddr2_perf, _ltcmbuf2_perf, IDMA_XFER_PERF_SIZE, rowsize2d);
		if (ret < 0) {
			DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}
	DSP_INFO("\n\n");

	DSP_INFO("%s idma fixbuffer mode 2d ddr => tcm size=0x%x _lnocacheddr2_perf=0x%x => _ltcmbuf2_perf=0x%x.\n",
		__func__, IDMA_XFER_PERF_SIZE, _lnocacheddr2_perf, _ltcmbuf2_perf);
	for (rowsize2d = 2; rowsize2d < 1025; rowsize2d *=2) {
		ret = hb_idma_fixbuffer_2d_performance(_ltcmbuf2_perf, _lnocacheddr2_perf, IDMA_XFER_PERF_SIZE, rowsize2d);
		if (ret < 0) {
			DSP_ERR("%s idma fixbuffer mode tcm => ddr wrong\n", __func__);
			return ret;
		}
	}
	DSP_INFO("\n\n");
	return ret;
}
