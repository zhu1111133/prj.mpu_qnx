/*************************************************************************
 *					 COPYRIGHT NOTICE
 *			Copyright (C) 2026-2026, Horizon Robotics Co., Ltd.
 *					All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>

#include "hb_vdsp_log.h"
#include "hb_rpmsg_interface.h"
#include "hb_auto_test.h"
#include "hb_vdsp_common.h"
#include "hb_vdsp_stl.h"
#include "hb_vdsp_stl_loop.h"
#include "hb_hardware_cfg.h"

#define test_info(fmt, ...)	DSP_INFO("stl-test: %s()[%d] "fmt, __func__, __LINE__, ##__VA_ARGS__)
#define FAIL(a, b) {test_info("Failure, %d : %d\n", a, b); return -1;}
#define SUSS() {test_info("Success\n");}

#define ASSERT_EQ(a, b) \
	if ((a) == (b)) \
		SUSS() \
	else \
		FAIL(a, b)

#define ASSERT_LE(a, b) \
	if ((a) < (b)) \
		SUSS() \
	else \
		FAIL(a, b)

#define EXPECT_STREQ(a, b) \
	if (strcmp(a, b) == 0) \
		test_info("Success\n"); \
	else \
		test_info("Failure, %s : %s\n", a, b);

#define STL_LOOP_API_TEST			(1)
#define STL_IDMA_API_TEST			(2)

static stl_dram_layout_t test_stl_dram0 __attribute__((section(".dram0.data"))) = {0};
static stl_dram_layout_t test_stl_dram1 __attribute__((section(".dram1.data"))) = {0};
static stl_dram_layout_t test_stl_invalid0 = {0};
static stl_dram_layout_t test_stl_invalid1 = {0};

static int32_t stl_loop_api_test(rpmsg_handle *handle_test, int32_t *param)
{
	/*stl_dram0_p & stl_dram1_p is NULL*/
	test_info("stl_dram0_p & stl_dram1_p is NULL\n");
	hb_vdsp_stl_loop(NULL, NULL);

	/*stl_dram0_p & stl_dram1_p is valid*/
	test_info("stl_dram0_p & stl_dram1_p is valid\n");
	hb_vdsp_stl_loop(&test_stl_dram0, &test_stl_dram1);
	hb_vdsp_stl_loop(&test_stl_dram0, &test_stl_dram1);

	/*stl_dram0_p & stl_dram1_p is invalid*/
	test_info("stl_dram0_p & stl_dram1_p is invalid\n");
	hb_vdsp_stl_loop(&test_stl_invalid0, &test_stl_invalid1);

	/*stl_dram0_p | stl_dram1_p is invalid*/
	test_info("stl_dram0_p is NULL\n");
	hb_vdsp_stl_loop(NULL, &test_stl_dram1);
	test_info("stl_dram1_p is NULL\n");
	hb_vdsp_stl_loop(&test_stl_dram0, NULL);
	test_info("stl_dram0_p is invalid\n");
	hb_vdsp_stl_loop(&test_stl_invalid0, &test_stl_dram1);
	test_info("stl_dram1_p is invalid\n");
	hb_vdsp_stl_loop(&test_stl_dram0, &test_stl_invalid1);
	test_info("stl_dram0_p & stl_dram1_p less range\n");
	hb_vdsp_stl_loop((stl_dram_layout_t *)(DRAM0_BASE_ADDR - 1U), (stl_dram_layout_t *)(DRAM1_BASE_ADDR - 1U));
	test_info("stl_dram0_p less range\n");
	hb_vdsp_stl_loop((stl_dram_layout_t *)(DRAM0_BASE_ADDR - 1U), &test_stl_dram1);
	test_info("stl_dram1_p less range\n");
	hb_vdsp_stl_loop(&test_stl_dram0, (stl_dram_layout_t *)(DRAM1_BASE_ADDR - 1U));
	test_info("stl_dram0_p & stl_dram1_p more range\n");
	hb_vdsp_stl_loop((stl_dram_layout_t *)(DRAM0_BASE_ADDR + DRAM0_SIZE - sizeof(stl_dram_layout_t) + 1U),
		(stl_dram_layout_t *)(DRAM1_BASE_ADDR + DRAM1_SIZE - sizeof(stl_dram_layout_t) + 1U));
	test_info("stl_dram0_p more range\n");
	hb_vdsp_stl_loop((stl_dram_layout_t *)(DRAM0_BASE_ADDR + DRAM0_SIZE - sizeof(stl_dram_layout_t) + 1U), (stl_dram_layout_t *)DRAM1_BASE_ADDR);
	test_info("stl_dram1_p more range\n");
	hb_vdsp_stl_loop((stl_dram_layout_t *)DRAM0_BASE_ADDR, (stl_dram_layout_t *)(DRAM1_BASE_ADDR + DRAM1_SIZE - sizeof(stl_dram_layout_t) + 1U));

	return 0;
}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
static int32_t stl_idma_api_test(rpmsg_handle *handle_test, int32_t *param)
{
	/*stl_dram0_p & stl_dram1_p is NULL*/
	test_info("stl_dram0_p & stl_dram1_p is NULL\n");
	hb_vdsp_stl_idma_check(NULL, NULL);

	/*stl_dram0_p & stl_dram1_p is valid*/
	test_info("stl_dram0_p & stl_dram1_p is valid\n");
	hb_vdsp_stl_idma_check(&test_stl_dram0, &test_stl_dram1);
	hb_vdsp_stl_idma_check(&test_stl_dram0, &test_stl_dram1);

	/*stl_dram0_p & stl_dram1_p is invalid*/
	test_info("stl_dram0_p & stl_dram1_p is invalid\n");
	hb_vdsp_stl_idma_check(&test_stl_invalid0, &test_stl_invalid1);

	/*stl_dram0_p | stl_dram1_p is invalid*/
	test_info("stl_dram0_p is NULL\n");
	hb_vdsp_stl_idma_check(NULL, &test_stl_dram1);
	test_info("stl_dram1_p is NULL\n");
	hb_vdsp_stl_idma_check(&test_stl_dram0, NULL);
	test_info("stl_dram0_p is invalid\n");
	hb_vdsp_stl_idma_check(&test_stl_invalid0, &test_stl_dram1);
	test_info("stl_dram1_p is invalid\n");
	hb_vdsp_stl_idma_check(&test_stl_dram0, &test_stl_invalid1);
	test_info("stl_dram0_p & stl_dram1_p less range\n");
	hb_vdsp_stl_idma_check((stl_dram_layout_t *)(DRAM0_BASE_ADDR - 1U), (stl_dram_layout_t *)(DRAM1_BASE_ADDR - 1U));
	test_info("stl_dram0_p less range\n");
	hb_vdsp_stl_idma_check((stl_dram_layout_t *)(DRAM0_BASE_ADDR - 1U), &test_stl_dram1);
	test_info("stl_dram1_p less range\n");
	hb_vdsp_stl_idma_check(&test_stl_dram0, (stl_dram_layout_t *)(DRAM1_BASE_ADDR - 1U));
	test_info("stl_dram0_p & stl_dram1_p more range\n");
	hb_vdsp_stl_idma_check((stl_dram_layout_t *)(DRAM0_BASE_ADDR + DRAM0_SIZE - sizeof(stl_dram_layout_t) + 1U),
		(stl_dram_layout_t *)(DRAM1_BASE_ADDR + DRAM1_SIZE - sizeof(stl_dram_layout_t) + 1U));
	test_info("stl_dram0_p more range\n");
	hb_vdsp_stl_idma_check((stl_dram_layout_t *)(DRAM0_BASE_ADDR + DRAM0_SIZE - sizeof(stl_dram_layout_t) + 1U), (stl_dram_layout_t *)DRAM1_BASE_ADDR);
	test_info("stl_dram1_p more range\n");
	hb_vdsp_stl_idma_check((stl_dram_layout_t *)DRAM0_BASE_ADDR, (stl_dram_layout_t *)(DRAM1_BASE_ADDR + DRAM1_SIZE - sizeof(stl_dram_layout_t) + 1U));

	return 0;
}
#endif

int32_t hb_stl_test_func(rpmsg_handle *handle_test, int32_t *param)
{
	int32_t ret = 0;

	test_info("test start\n");
	switch(param[0]) {
		case STL_LOOP_API_TEST:
			ret = stl_loop_api_test(handle_test, param);
			break;
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
		case STL_IDMA_API_TEST:
			ret = stl_idma_api_test(handle_test, param);
			break;
#endif
		default:
			test_info("invalid parameter: %d\n", param[0]);
			break;
	}

	test_info("test end\n");

	return ret;
}
