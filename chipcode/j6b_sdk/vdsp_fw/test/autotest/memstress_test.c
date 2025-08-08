/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <xtensa/xtutil.h>
#include <xtensa/hal.h>
#include <string.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "idma_tests.h"
#include "hb_vdsp_common.h"

#define YUV_MWIDTH			(128)
#define YUV_MHEIGHT			(128)
#define IDMA_XFER_SIZE			(YUV_MWIDTH * YUV_MHEIGHT)

uint8_t  g_drambuf1[IDMA_XFER_SIZE] __attribute__((section(".dram0.data")));
uint8_t  g_drambuf2[IDMA_XFER_SIZE] __attribute__((section(".dram0.data")));
IDMA_BUFFER_DEFINE(g_idma_1d_task_stress, 1, IDMA_1D_DESC);

static void idma_cb_func (void* data)
{
  printf("CALLBACK: Copy request for task @ %p is done. Outstanding: %d\n", data, idma_task_status((idma_buffer_t*)data));
}

static int32_t idma_task_mode_add_and_sched_stress(uint8_t *dstbuf, uint8_t *srcbuf, int32_t size)
{
	idma_status_t ret;
	int32_t status;
	int32_t idx = 0;

	(void)memset(dstbuf, 0, size);
	xthal_dcache_region_writeback_inv((void *)dstbuf, size);
	xthal_dcache_region_writeback_inv((void *)srcbuf, size);
	printf("%s-before: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", __func__, srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	ret = idma_init(IDMA_CH_ARG  0, MAX_BLOCK_2, 16, TICK_CYCLES_2, 0, NULL);

	idma_copy_task(g_idma_1d_task_stress, dstbuf, srcbuf, size, 0, g_idma_1d_task_stress, idma_cb_func);

	while ((status = idma_task_status(g_idma_1d_task_stress)) > 0) {
		idma_process_tasks();
	}
	if (status < 0) {
		printf("Error waiting for g_idma_1d_task_stress\n");
	}
	idma_stop();

	xthal_dcache_region_writeback_inv((void *)dstbuf, size);
	xthal_dcache_region_writeback_inv((void *)srcbuf, size);

	for (idx = 0; idx < size; idx++) {
		if (dstbuf[idx] != srcbuf[idx]) {
			printf("WRONG TASK MODE, wrong val = 0x%x, expect, 0x%x\n", dstbuf[idx], srcbuf[idx]);
			return VDSP_ERR_FAULT;
		}
	}

	printf("%s-after: srcbuf(0x%x, 0x%x) => dstbuf(0x%x, 0x%x)\n", __func__, srcbuf[0], srcbuf[size-1], dstbuf[0], dstbuf[size-1]);

	return 0;
}

int32_t memstress_test(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;
	int32_t totalsize = YUV_MWIDTH*YUV_MHEIGHT;
	uint8_t *ptr = (uint8_t *)param[0];
	uint8_t *ptr2 = (uint8_t *)param[1];

	printf("%s: param 0x%x 0x%x\n", __func__, param[0], param[1]);
	xthal_dcache_region_writeback_inv((void *)param[0], totalsize);
	xthal_dcache_region_writeback_inv((void *)param[1], totalsize);
	printf("%s-before: param0(0x%x, 0x%x) => param1(0x%x, 0x%x)\n", __func__, *(ptr), *(ptr+totalsize-1), *(ptr2), *(ptr2+totalsize-1));

	/* ddr1 -idma- tcm1 */
	ret = idma_task_mode_add_and_sched_stress(g_drambuf1, (uint8_t *)param[0], totalsize);
	if (ret < 0) {
		printf("%s: ddr -idma- tcm failed %d.\n", __func__, ret);
		return VDSP_ERR_FAULT;
	}

	/* tcm1 -memcpy- tcm2 */
	memcpy((char *)g_drambuf2, g_drambuf1, totalsize);

	/* tcm2 -idma- ddr2 */
	ret = idma_task_mode_add_and_sched_stress((uint8_t *)param[1], g_drambuf2, totalsize);
	if (ret < 0) {
		printf("%s: tcm -idma- ddr failed %d.\n", __func__, ret);
		return VDSP_ERR_FAULT;
	}

	xthal_dcache_region_writeback_inv((void *)param[0], totalsize);
	xthal_dcache_region_writeback_inv((void *)param[1], totalsize);
	printf("%s-before: param0(0x%x, 0x%x) => param1(0x%x, 0x%x)\n", __func__, *(ptr), *(ptr+totalsize-1), *(ptr2), *(ptr2+totalsize-1));

	return ret;
}
