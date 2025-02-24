/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <xtensa/xtutil.h>
#include <stdlib.h>
#include <stdio.h>
#include <xtensa/config/core-isa.h>
#include <xtensa/xos.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_vdsp_common.h"
#include "ns16550.h"

#include <string.h>
#include <math.h>
#include <xtensa/xtutil.h>
#include <xtensa/hal.h>

#include "idma_tests.h"
#include "hb_auto_test.h"
#include "hb_vdsp_log.h"

#define CACHE_IMAGE_CHUNK_SIZE	(200U)
#define CACHE_IMAGE_TEST_SIZE		(100U)
#define CACHE_TEST_VAL_1		(0x1A)
#define CACHE_TEST_VAL_2		(0x2B)
#define CACHE_TEST_VAL_3		(0x3C)
#define CACHE_TEST_VAL_4		(0x4D)
#define CACHE_TEST_VAL_5		(0x5E)
#define CACHE_TEST_VAL_6		(0x6F)

#define CACHE_IDMA_XFER_SIZE		(CACHE_IMAGE_CHUNK_SIZE)

IDMA_BUFFER_DEFINE(g_cache_1d_task, IDMA_1D_DESC, 1);
static int8_t cache_ddr_cached[CACHE_IDMA_XFER_SIZE];
static int8_t cache_ddr_noncached[CACHE_IDMA_XFER_SIZE] __attribute__((section (".noncached.data")));
static int8_t IDMA_DRAM cache_idma_dram[CACHE_IDMA_XFER_SIZE];

void
cache_idma_cb_func (void* data)
{
	printf("CALLBACK-cache: Copy request for task @ %p is done. Outstanding: %d\n", data, idma_task_status((idma_buffer_t*)data));
}

static int32_t cache_idma_task_mode_add_and_sched(int8_t *dstbuf, int8_t *srcbuf, int32_t size)
{
	idma_status_t ret;
	int32_t status;
	int32_t idx = 0;

	ret = idma_init(IDMA_CH_ARG  0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);

	idma_copy_task(g_cache_1d_task, dstbuf, srcbuf, size, 0, g_cache_1d_task, cache_idma_cb_func);

	while ((status = idma_task_status(g_cache_1d_task)) > 0) {
		idma_process_tasks();
	}
	if (status < 0) {
		printf("Error waiting for g_cache_1d_task\n");
	}
	idma_stop();

	return 0;
}

//xthal_dcache_region_invalidate
int32_t hb_cache_invalidate_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t i;
	int32_t sta;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);
	for(i = 0; i< CACHE_IMAGE_TEST_SIZE; i++) {
		cache_ddr_cached[i] = CACHE_TEST_VAL_3;
		cache_idma_dram[i] = CACHE_TEST_VAL_4;
	}
	xthal_dcache_region_writeback_inv(cache_idma_dram, CACHE_IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback_inv(cache_ddr_cached, CACHE_IMAGE_TEST_SIZE);
	DSP_INFO("%s-before: cache_ddr_cached(0x%x, 0x%x) <= cache_idma_dram(0x%x, 0x%x)\n", __func__, cache_ddr_cached[0], cache_ddr_cached[CACHE_IMAGE_TEST_SIZE-1], cache_idma_dram[0], cache_idma_dram[CACHE_IMAGE_TEST_SIZE-1]);
	
	ret = cache_idma_task_mode_add_and_sched(cache_ddr_cached, cache_idma_dram, CACHE_IMAGE_TEST_SIZE);
	if (ret < 0) {
		DSP_ERR("%s-%d:cache_idma_task_mode_add_and_sched failed %d.\n", __func__, __LINE__, ret);
		return VDSP_ERR_FAULT;
	}

	//before invalidate: cache_ddr_cached is old value
	for (i = 0; i < CACHE_IMAGE_TEST_SIZE; i++) {
		if (cache_ddr_cached[i] != CACHE_TEST_VAL_3) {
			DSP_ERR("%s-%d:WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n",
				__func__, __LINE__, cache_ddr_cached[i], CACHE_TEST_VAL_3);
			return -1;
		}
	}

	xthal_dcache_region_invalidate(cache_ddr_cached, CACHE_IMAGE_TEST_SIZE);

	//after invalidate: cache_ddr_cached is new value
	for (i = 0; i < CACHE_IMAGE_TEST_SIZE; i++) {
		if (cache_ddr_cached[i] != CACHE_TEST_VAL_4) {
			DSP_ERR("%s-%d:WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n",
				__func__, __LINE__, cache_ddr_cached[i], CACHE_TEST_VAL_4);
			return -1;
		}
	}
	DSP_INFO("%s-after: cache_ddr_cached(0x%x, 0x%x) <= cache_idma_dram(0x%x, 0x%x)\n", __func__, cache_ddr_cached[0], cache_ddr_cached[CACHE_IMAGE_TEST_SIZE-1], cache_idma_dram[0], cache_idma_dram[CACHE_IMAGE_TEST_SIZE-1]);	
	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return 0;
}

//.noncached.data
int32_t hb_cache_bypass_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t i;
	int32_t sta;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	for(i = 0; i< CACHE_IMAGE_TEST_SIZE; i++) {
		cache_ddr_noncached[i] = CACHE_TEST_VAL_5;
		cache_idma_dram[i] = CACHE_TEST_VAL_6;
	}
	// xthal_dcache_region_writeback_inv(cache_idma_dram, CACHE_IMAGE_TEST_SIZE);
	xthal_dcache_region_writeback_inv(cache_ddr_noncached, CACHE_IMAGE_TEST_SIZE);
	DSP_INFO("%s-before: cache_ddr_noncached(0x%x, 0x%x) <= cache_idma_dram(0x%x, 0x%x)\n", __func__, cache_ddr_noncached[0], cache_ddr_noncached[CACHE_IMAGE_TEST_SIZE-1], cache_idma_dram[0], cache_idma_dram[CACHE_IMAGE_TEST_SIZE-1]);

	ret = cache_idma_task_mode_add_and_sched(cache_ddr_noncached, cache_idma_dram, CACHE_IMAGE_TEST_SIZE);
	if (ret < 0) {
		DSP_ERR("%s-%d:cache_idma_task_mode_add_and_sched failed %d.\n", __func__, __LINE__, ret);
		return VDSP_ERR_FAULT;
	}

	//don't need invalidate: cache_ddr_noncached is new value
	for (i = 0; i < CACHE_IMAGE_TEST_SIZE; i++) {
		if (cache_ddr_noncached[i] != CACHE_TEST_VAL_6) {
			DSP_ERR("%s-%d:WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n",
				__func__, __LINE__, cache_ddr_noncached[i], CACHE_TEST_VAL_6);
			return -1;
		}
	}
	DSP_INFO("%s-after: cache_ddr_noncached(0x%x, 0x%x) <= cache_idma_dram(0x%x, 0x%x)\n", __func__, cache_ddr_noncached[0], cache_ddr_noncached[CACHE_IMAGE_TEST_SIZE-1], cache_idma_dram[0], cache_idma_dram[CACHE_IMAGE_TEST_SIZE-1]);
	
	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return 0;
}

//cache no op
int32_t hb_cache_noop_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = VDSP_OK;
	int32_t i;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	uint8_t *ptr = (uint8_t *)param[0];
	uint8_t checkvalue = (uint8_t)param[1];
	uint8_t retvalue = (uint8_t)param[2];

	DSP_INFO("%s: param 0x%x checkvalue-0x%x retvalue-0x%x.\n", __func__, param[0], param[1], param[2]);

	//write retvalue
	for(i = 0; i< CACHE_IMAGE_TEST_SIZE; i++) {
		ptr[i] = retvalue;
	}

	DSP_INFO("%s: ptr-ret 0x%x 0x%x 0x%x.\n", __func__, ptr[0], ptr[1], ptr[2]);

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

//flush is deprecated due to potential ambiguity (it may mean write-back or discard).
//xthal_dcache_region_writeback
int32_t hb_cache_flush_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = VDSP_OK;
	int32_t i;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	uint8_t *ptr = (uint8_t *)param[0];
	uint8_t checkvalue = (uint8_t)param[1];
	uint8_t retvalue = (uint8_t)param[2];

	DSP_INFO("%s: param 0x%x checkvalue-0x%x retvalue-0x%x.\n", __func__, param[0], param[1], param[2]);

	for(i = 0; i< CACHE_IMAGE_TEST_SIZE; i++) {
		ptr[i] = retvalue;
	}

	DSP_INFO("%s: ptr-1 0x%x 0x%x 0x%x.\n", __func__, ptr[0], ptr[1], ptr[2]);

	xthal_dcache_region_writeback((void *)param[0], CACHE_IMAGE_TEST_SIZE);

	DSP_INFO("%s: ptr-2 0x%x 0x%x 0x%x.\n", __func__, ptr[0], ptr[1], ptr[2]);

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}

//xthal_dcache_region_writeback_inv
int32_t hb_cache_through_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = VDSP_OK;
	int32_t i;

	DSP_INFO("%s-%d: entry\n", __func__, __LINE__);

	uint8_t *ptr = (uint8_t *)param[0];
	uint8_t checkvalue = (uint8_t)param[1];
	uint8_t retvalue = (uint8_t)param[2];

	DSP_INFO("%s: param 0x%x checkvalue-0x%x retvalue-0x%x.\n", __func__, param[0], param[1], param[2]);

	for(i = 0; i< CACHE_IMAGE_TEST_SIZE; i++) {
		ptr[i] = retvalue;
	}

	DSP_INFO("%s: ptr-1 0x%x 0x%x 0x%x.\n", __func__, ptr[0], ptr[1], ptr[2]);

	xthal_dcache_region_writeback_inv((void *)param[0], CACHE_IMAGE_TEST_SIZE);

	DSP_INFO("%s: ptr-2 0x%x 0x%x 0x%x.\n", __func__, ptr[0], ptr[1], ptr[2]);

	DSP_INFO("%s-%d: end\n", __func__, __LINE__);

	return ret;
}
