/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#include <string.h>
#include <math.h>
#include <xtensa/xtutil.h>
#include <xtensa/hal.h>

#include "idma_tests.h"
#include "hb_auto_test.h"
#include "hb_vdsp_log.h"

#define IMAGE_CHUNK_SIZE	(200U)
#define IMAGE_TEST_SIZE		(100U)
#define TEST_VAL_1		(0x66)
#define TEST_VAL_2		(0x55)
#define TEST_VAL_3		(0x78)
#define TEST_VAL_4		(0x5A)

#define IDMA_XFER_SIZE		(IMAGE_CHUNK_SIZE)

IDMA_BUFFER_DEFINE(g_idma_1d_task, IDMA_1D_DESC, 1);
IDMA_BUFFER_DEFINE(g_idma_2d_buf, 1, IDMA_2D_DESC);
IDMA_BUFFER_DEFINE(g_idma_1d_buf, 1, IDMA_1D_DESC);

static int8_t _lmem1[IDMA_XFER_SIZE];
static int8_t _lmem2[IDMA_XFER_SIZE];
static int8_t IDMA_DRAM _lbuf1[IDMA_XFER_SIZE];
static int8_t IDMA_DRAM _lbuf2[IDMA_XFER_SIZE];

void
idma_cb_func (void* data)
{
	printf("CALLBACK: Copy request for task @ %p is done. Outstanding: %d\n", data, idma_task_status((idma_buffer_t*)data));
}

int32_t hb_idma_init(void)
{
	idma_status_t ret;

	ret = idma_init(IDMA_CH_ARG  0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);

	idma_buffer_status();

	idma_stop();
	return 0;
}

int32_t hb_idma_task_mode_add_then_sched_test()
{
	int32_t i;
	idma_status_t ret;

	ret = idma_init(IDMA_CH_ARG  0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);

	for(i = 0; i< IMAGE_TEST_SIZE; i++) {
		_lmem1[i] = TEST_VAL_2;
		_lbuf1[i] = TEST_VAL_1;
	}
	xthal_dcache_region_writeback_inv(_lmem1, IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback_inv(_lbuf1, IMAGE_TEST_SIZE);
	DSP_INFO("%s-before: _lbuf1(0x%x, 0x%x) <= _lmem1(0x%x, 0x%x)\n", __func__, _lbuf1[0], _lbuf1[IMAGE_TEST_SIZE-1], _lmem1[0], _lmem1[IMAGE_TEST_SIZE-1]);

	idma_init_task(g_idma_1d_task, IDMA_1D_DESC, 1, idma_cb_func, g_idma_1d_task);
	idma_add_desc(g_idma_1d_task, _lbuf1, _lmem1, IMAGE_TEST_SIZE, DESC_NOTIFY_W_INT);
	idma_schedule_task(g_idma_1d_task);

	while (idma_task_status(g_idma_1d_task) > 0) {
		idma_process_tasks();
	}

	xthal_dcache_region_invalidate(_lbuf1, IMAGE_TEST_SIZE);
	for (i = 0; i < IMAGE_TEST_SIZE; i++) {
		if (_lbuf1[i] != TEST_VAL_2) {
			DSP_ERR("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", _lbuf1[i], TEST_VAL_2);
			idma_stop();
			return -1;
		}
	}
	DSP_INFO("%s-after: _lbuf1(0x%x, 0x%x) <= _lmem1(0x%x, 0x%x)\n", __func__, _lbuf1[0], _lbuf1[IMAGE_TEST_SIZE-1], _lmem1[0], _lmem1[IMAGE_TEST_SIZE-1]);

	idma_stop();
	return 0;
}

int32_t hb_idma_task_mode_add_and_sched_test(void)
{
	int32_t i;
	idma_status_t ret;
	int32_t sta;

	ret = idma_init(IDMA_CH_ARG  0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);

	for(i = 0; i< IMAGE_TEST_SIZE; i++) {
		_lmem1[i] = TEST_VAL_4;
		_lbuf1[i] = TEST_VAL_3;
	}
	xthal_dcache_region_writeback_inv(_lmem1, IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback_inv(_lbuf1, IMAGE_TEST_SIZE);
	DSP_INFO("%s-before: _lbuf1(0x%x, 0x%x) <= _lmem1(0x%x, 0x%x)\n", __func__, _lbuf1[0], _lbuf1[IMAGE_TEST_SIZE-1], _lmem1[0], _lmem1[IMAGE_TEST_SIZE-1]);

	idma_copy_task(g_idma_1d_task, _lbuf1, _lmem1, IMAGE_TEST_SIZE, 0, g_idma_1d_task, idma_cb_func);

	while ((sta = idma_task_status(g_idma_1d_task)) > 0) {
		idma_process_tasks();
	}

	DSP_INFO("idma_task_status for g_idma_1d_task =%d\n", sta);
	if (sta < 0) {
		DSP_INFO("Error waiting for g_idma_1d_task\n");
	}

	xthal_dcache_region_invalidate(_lbuf1, IMAGE_TEST_SIZE);
	for (i = 0; i < IMAGE_TEST_SIZE; i++) {
		if (_lbuf1[i] != TEST_VAL_4) {
			DSP_ERR("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", _lbuf1[i], TEST_VAL_4);
			idma_stop();
			return -1;
		}
	}
	DSP_INFO("%s-after: _lbuf1(0x%x, 0x%x) <= _lmem1(0x%x, 0x%x)\n", __func__, _lbuf1[0], _lbuf1[IMAGE_TEST_SIZE-1], _lmem1[0], _lmem1[IMAGE_TEST_SIZE-1]);

	idma_stop();
	return 0;
}

int32_t hb_idma_fixbuffer_add_and_sched_test()
{
	int32_t i, ret;

	idma_init(0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);
	idma_init_loop(g_idma_2d_buf, IDMA_2D_DESC, 1, g_idma_2d_buf, idma_cb_func);

	for (i = 0; i < IMAGE_TEST_SIZE; i++) {
		_lbuf2[i] = TEST_VAL_1;
		_lmem2[i] = TEST_VAL_2;
	}
	xthal_dcache_region_writeback_inv(_lmem2, IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback_inv(_lbuf2, IMAGE_TEST_SIZE);
	DSP_INFO("%s-before: _lbuf2(0x%x, 0x%x) => _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);
	ret = idma_copy_2d_desc(_lmem2, _lbuf2, 1, 0, IMAGE_TEST_SIZE, 0, 1);

	while(idma_desc_done(ret) != 1) {
		idma_buffer_status();
	}


 	xthal_dcache_region_invalidate(_lmem2, IMAGE_TEST_SIZE);
	for (i = 0; i < IMAGE_TEST_SIZE ; i++) {
		if (_lmem2[i]!= TEST_VAL_1) {
			DSP_ERR("FIX BUFFER MODE WRONG,wrong val = 0x%x, expect, 0x%x\n", _lmem2[i], TEST_VAL_1);
			idma_stop();
			return -1;
		}
	}
	DSP_INFO("%s-after: _lbuf2(0x%x, 0x%x) => _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);

	idma_stop();
	return 0;
}

int32_t hb_idma_fixbuffer_add_then_sched_test()
{
	int32_t i, ret;

	idma_init(0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);
	idma_init_loop(g_idma_1d_buf, IDMA_1D_DESC, 1, NULL, NULL);

	for (i = 0; i < IMAGE_TEST_SIZE; i++) {
		_lbuf2[i] = TEST_VAL_4;
		_lmem2[i] = TEST_VAL_3;
	}
	DSP_INFO("%s-before1: TEST_VAL_4(0x%x) <= TEST_VAL_3(0x%x)\n", __func__, TEST_VAL_4, TEST_VAL_3);
	DSP_INFO("%s-before1: _lbuf2(0x%x, 0x%x) <= _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);
	xthal_dcache_region_writeback(_lmem2, IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback(_lbuf2, IMAGE_TEST_SIZE);
	DSP_INFO("%s-before3-writeback: _lbuf2(0x%x, 0x%x) <= _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);

	// Schedule transfers.
	// idma_add_desc(g_idma_1d_buf, _lbuf2, _lmem2, IMAGE_TEST_SIZE,  0 );
	idma_add_desc(g_idma_1d_buf, _lmem2, _lbuf2, IMAGE_TEST_SIZE,  0 );

	idma_schedule_desc(1);

	// Wait for completion.
	while ((ret = idma_buffer_status()) > 0) {
		idma_sleep();
	}

	DSP_INFO("%s-after idma: before1: _lbuf2(0x%x, 0x%x) <= _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);
	xthal_dcache_region_invalidate(_lmem2, IMAGE_TEST_SIZE);
	DSP_INFO("%s-after idma: after-invalidate: _lbuf2(0x%x, 0x%x) <= _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);
	for (i = 0; i < IMAGE_TEST_SIZE ; i++) {
		if (_lmem2[i]!= TEST_VAL_4) {
			DSP_ERR("FIX BUFFER MODE WRONG,wrong val = 0x%x, expect, 0x%x\n", _lmem2[i], TEST_VAL_4);
			idma_stop();
			return -1;
		}
	}
	DSP_INFO("%s-after: _lbuf2(0x%x, 0x%x) <= _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);

	idma_stop();
	return 0;
}

static int32_t hb_idma_task_mode_add_then_sched_test_performance(void)
{
	int32_t i;
	idma_status_t ret;
	uint32_t count1, count2;

	ret = idma_init(IDMA_CH_ARG  0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);

	for(i = 0; i< IMAGE_TEST_SIZE; i++) {
		_lmem1[i] = TEST_VAL_2;
		_lbuf1[i] = TEST_VAL_1;
	}
	xthal_dcache_region_writeback_inv(_lmem1, IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback_inv(_lbuf1, IMAGE_TEST_SIZE);
	DSP_DBG("%s-before: _lbuf1(0x%x, 0x%x) <= _lmem1(0x%x, 0x%x)\n", __func__, _lbuf1[0], _lbuf1[IMAGE_TEST_SIZE-1], _lmem1[0], _lmem1[IMAGE_TEST_SIZE-1]);

	idma_init_task(g_idma_1d_task, IDMA_1D_DESC, 1, idma_cb_func, g_idma_1d_task);

	count1 = XT_RSR_CCOUNT();
	idma_add_desc(g_idma_1d_task, _lbuf1, _lmem1, IMAGE_TEST_SIZE, DESC_NOTIFY_W_INT);
	idma_schedule_task(g_idma_1d_task);

	while (idma_task_status(g_idma_1d_task) > 0) {
		idma_process_tasks();
	}
	count2 = XT_RSR_CCOUNT();
	DSP_INFO("idma task mode cost ccount2 = %d %d %d.\n", count1, count2, (count2-count1));
	DSP_INFO("idma task mode cost time = %dus\n", (count2 - count1)/1000);

	xthal_dcache_region_invalidate(_lbuf1, IMAGE_TEST_SIZE);
	for (i = 0; i < IMAGE_TEST_SIZE; i++) {
		if (_lbuf1[i] != TEST_VAL_2) {
			DSP_ERR("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", _lbuf1[i], TEST_VAL_2);
			idma_stop();
			return -1;
		}
	}
	DSP_DBG("%s-after: _lbuf1(0x%x, 0x%x) <= _lmem1(0x%x, 0x%x)\n", __func__, _lbuf1[0], _lbuf1[IMAGE_TEST_SIZE-1], _lmem1[0], _lmem1[IMAGE_TEST_SIZE-1]);

	idma_stop();
	return 0;
}

static int32_t hb_idma_fixbuffer_add_and_sched_test_performance(void)
{
	int32_t i, ret;
	uint32_t count1, count2;

	idma_init(0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);
	idma_init_loop(g_idma_2d_buf, IDMA_2D_DESC, 1, g_idma_2d_buf, idma_cb_func);

	for (i = 0; i < IMAGE_TEST_SIZE; i++) {
		_lbuf2[i] = TEST_VAL_1;
		_lmem2[i] = TEST_VAL_2;
	}
	xthal_dcache_region_writeback_inv(_lmem2, IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback_inv(_lbuf2, IMAGE_TEST_SIZE);
	DSP_DBG("%s-before: _lbuf2(0x%x, 0x%x) => _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);
	count1 = XT_RSR_CCOUNT();
	ret = idma_copy_2d_desc(_lmem2, _lbuf2, 1, 0, IMAGE_TEST_SIZE, 0, 1);

	while(idma_desc_done(ret) != 1) {
		idma_buffer_status();
	}
	count2 = XT_RSR_CCOUNT();
	DSP_INFO("idma fixbuffer mode 2d_cost ccount2 = %d %d %d.\n", count1, count2, (count2-count1));
	DSP_INFO("idma fixbuffer mode 2d_cost time = %dus\n", (count2 - count1)/1000);

 	xthal_dcache_region_invalidate(_lmem2, IMAGE_TEST_SIZE);
	for (i = 0; i < IMAGE_TEST_SIZE ; i++) {
		if (_lmem2[i]!= TEST_VAL_1) {
			DSP_ERR("FIX BUFFER MODE WRONG,wrong val = 0x%x, expect, 0x%x\n", _lmem2[i], TEST_VAL_1);
			idma_stop();
			return -1;
		}
	}
	DSP_DBG("%s-after: _lbuf2(0x%x, 0x%x) => _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);


	idma_init_loop(g_idma_1d_buf, IDMA_1D_DESC, 1, NULL, NULL);
	for (i = 0; i < IMAGE_TEST_SIZE; i++) {
		_lbuf2[i] = TEST_VAL_4;
		_lmem2[i] = TEST_VAL_3;
	}
	DSP_DBG("%s-before1: TEST_VAL_4(0x%x) <= TEST_VAL_3(0x%x)\n", __func__, TEST_VAL_4, TEST_VAL_3);
	DSP_DBG("%s-before1: _lbuf2(0x%x, 0x%x) <= _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);
	xthal_dcache_region_writeback(_lmem2, IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback(_lbuf2, IMAGE_TEST_SIZE);

	count1 = XT_RSR_CCOUNT();
	ret = idma_copy_desc(_lbuf2, _lmem2, IMAGE_TEST_SIZE, 0);
	while( idma_desc_done(ret) != 1 ) { 
		idma_buffer_status(); 
	}
	count2 = XT_RSR_CCOUNT();
	DSP_INFO("idma fixbuffer mode 1d_cost ccount2 = %d %d %d.\n", count1, count2, (count2-count1));
	DSP_INFO("idma fixbuffer mode 1d_cost time = %dus\n", (count2 - count1)/1000);

	xthal_dcache_region_invalidate(_lbuf2, IMAGE_TEST_SIZE);
	for (i = 0; i < IMAGE_TEST_SIZE ; i++) {
		if (_lbuf2[i]!= TEST_VAL_3) {
			DSP_ERR("FIX BUFFER MODE WRONG,wrong val = 0x%x, expect, 0x%x\n", _lmem2[i], TEST_VAL_1);
			idma_stop();
			return -1;
		}
	}
	DSP_DBG("%s-after: _lbuf2(0x%x, 0x%x) <= _lmem2(0x%x, 0x%x)\n", __func__, _lbuf2[0], _lbuf2[IMAGE_TEST_SIZE-1], _lmem2[0], _lmem2[IMAGE_TEST_SIZE-1]);
	DSP_DBG("hb_idma_fixbuffer_1d_mode_test done\n");

	idma_stop();
	return 0;
}

int32_t hb_idma_test_performance(void)
{
	int32_t ret;
	ret = hb_idma_task_mode_add_then_sched_test_performance();
	if (ret < 0) {
		DSP_ERR("hb_idma_task_add_then_sched_test wrong \n");
		return ret;
	}

	ret = hb_idma_fixbuffer_add_and_sched_test_performance();
	if (ret < 0) {
		DSP_ERR("hb_idma_task_mode_add_and_sched_test wrong \n");
		return ret;
	}

	return ret;
}


int32_t hb_idma_test_function(void)
{
	int32_t ret;
	ret = hb_idma_task_mode_add_then_sched_test();
	if (ret < 0) {
		DSP_ERR("hb_idma_task_add_then_sched_test wrong \n");
		return ret;
	}
	ret = hb_idma_task_mode_add_and_sched_test();
	if (ret < 0) {
		DSP_ERR("hb_idma_task_mode_add_and_sched_test wrong \n");
		return ret;
	}
	ret = hb_idma_fixbuffer_add_and_sched_test();
	if (ret < 0) {
		DSP_ERR("hb_idma_task_add_then_sched_test wrong \n");
		return ret;
	}
	ret = hb_idma_fixbuffer_add_then_sched_test();
	if (ret < 0) {
		DSP_ERR("hb_idma_task_mode_add_and_sched_test wrong \n");
		return ret;
	}


	return ret;
}


