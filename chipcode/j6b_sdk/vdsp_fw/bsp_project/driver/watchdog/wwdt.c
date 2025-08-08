/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

#include "hb_vdsp_log.h"
#include "wwdt.h"

int32_t hb_wwdt_init(uint32_t initial, uint32_t bound, uint16_t reset)
{
	int32_t ret = WWDT_TEST_OK;

	ret = xthal_wwdt_initialize(initial, bound, reset);
	DSP_DBG("%s-%d: xthal_wwdt_initialize ret=%d\n", __func__, __LINE__, ret);
	if (ret != XTHAL_SUCCESS) {
		DSP_ERR("%s-%d: xthal_wwdt_initialize failed ret=%d.\n", __func__, __LINE__, ret);
		return WWDT_TEST_INITFAIL;
	}

	return ret;
}

int32_t hb_wwdt_kick(uint32_t bound)
{
	int32_t ret = WWDT_TEST_OK;

	DSP_DBG("%s-%d: WWDT_READ_COUNTDOWN=0x%x bound=0x%x WWDT_READ_STATUS=0x%x\n",
		__func__, __LINE__, WWDT_READ_COUNTDOWN(), bound, WWDT_READ_STATUS());

	if (WWDT_READ_COUNTDOWN() < bound) {
		ret = xthal_wwdt_kick();
		if (ret != XTHAL_SUCCESS) {
			DSP_ERR("%s-%d: xthal_wwdt_kick failed ret=%d\n", __func__, __LINE__, ret);
			return WWDT_TEST_FAULT;
		} else {
			DSP_DBG("%s-%d: xthal_wwdt_kick success.\n", __func__, __LINE__);
		}
	} else {
		ret = WWDT_TEST_OUTOFWINDOW;
		DSP_WARN("%s-%d: xthal_wwdt_kick OUTOFWINDOW.\n", __func__, __LINE__);
	}

	return ret;
}

int32_t hb_wwdt_test_mode(void)
{
	int32_t ret = WWDT_TEST_OK;

	DSP_DBG("%s-%d: entry\n", __func__, __LINE__);

	//enable WWDT_DERR_INJ_DIS_TOGGLE register first
	XT_WER((uint32_t) XCHAL_WWDT_T1KEY << (uint32_t) XTHAL_WWDT_KEYSHIFT, XTHAL_WWDT_DERR_INJ_DIS_TOGGLE);
	XT_WER((uint32_t) XCHAL_WWDT_T2KEY << (uint32_t) XTHAL_WWDT_KEYSHIFT, XTHAL_WWDT_DERR_INJ_DIS_TOGGLE);

	return ret;
}

int32_t hb_wwdt_inject_error(void)
{
	int32_t ret = WWDT_TEST_OK;

	ret = xthal_wwdt_inject_error();
	DSP_DBG("%s-%d: xthal_wwdt_inject_error ret=%d\n", __func__, __LINE__, ret);
	if (ret != XTHAL_SUCCESS) {
		DSP_ERR("%s-%d: xthal_wwdt_inject_error failed ret=%d\n", __func__, __LINE__, ret);
		return WWDT_TEST_INJECTFAIL;
	}

	return ret;
}

int32_t hb_wwdt_clear_error(void)
{
	int32_t ret = WWDT_TEST_OK;

	ret = xthal_wwdt_clear_error();
	DSP_DBG("%s-%d: xthal_wwdt_clear_error ret=%d\n", __func__, __LINE__, ret);
	if (ret != XTHAL_SUCCESS) {
		DSP_ERR("%s-%d: xthal_wwdt_clear_error failed ret=%d\n", __func__, __LINE__, ret);
		return WWDT_TEST_FAULT;
	}

	return ret;
}

uint32_t hb_wwdt_is_disable(void)
{
	uint32_t ret = WWDT_STATE_ENABLE;

	ret = WWDT_READ_STATUS();
	if ((ret & XTHAL_WWDT_STATUS_DISABLE) != 0U) {
		DSP_DBG("%s-%d: wwdt is disable ret=%d\n", __func__, __LINE__, ret);
		ret = WWDT_STATE_DISABLE;
	} else {
		ret = WWDT_STATE_ENABLE;
	}

	return ret;
}

int32_t hb_wwdt_get_status(void)
{
	int32_t ret = WWDT_TEST_OK;
	uint32_t countdown = 0U;
	uint32_t wwdt_reset_countdown = 0U;
	uint32_t wwdt_initial = 0U;
	uint32_t wwdt_bound = 0U;

	countdown = WWDT_READ_COUNTDOWN();
	DSP_DBG("%s-%d: WWDT_READ_COUNTDOWN=0x%x\n", __func__, __LINE__, countdown);

	wwdt_reset_countdown = WWDT_READ_RESET_COUNTDOWN();
	DSP_DBG("%s-%d: WWDT_READ_RESET_COUNTDOWN=0x%x\n", __func__, __LINE__, wwdt_reset_countdown);

	wwdt_initial = WWDT_READ_INITIAL();
	DSP_DBG("%s-%d: WWDT_READ_INITIAL=0x%x\n", __func__, __LINE__, wwdt_initial);

	wwdt_bound = WWDT_READ_BOUND();
	DSP_DBG("%s-%d: WWDT_READ_BOUND=0x%x\n", __func__, __LINE__, wwdt_bound);

	return ret;
}

int32_t hb_wwdt_readback_check(uint32_t initial, uint32_t bound, uint32_t reset)
{
	int32_t ret = WWDT_TEST_OK;
	uint32_t status = 0U;
	uint32_t wwdt_reset_countdown = 0;
	uint32_t wwdt_initial = 0;
	uint32_t wwdt_bound = 0;

	DSP_DBG("%s-%d: need check initial-0x%x, bound-0x%x, reset-0x%x.\n", __func__, __LINE__, initial, bound, reset);

	status = hb_wwdt_is_disable();
	if (WWDT_STATE_DISABLE == status) {
		DSP_DBG("%s-%d: wwdt is disable, cannot get status.\n", __func__, __LINE__);
		return WWDT_TEST_OK;
	}

	wwdt_initial = WWDT_READ_INITIAL();
	wwdt_initial <<= XTHAL_WWDT_INITIAL_SHIFT;
	DSP_DBG("%s-%d: WWDT_READ_INITIAL 0x%x.\n", __func__, __LINE__, wwdt_initial);

	wwdt_bound = WWDT_READ_BOUND();
	wwdt_bound <<= XTHAL_WWDT_BOUND_SHIFT;
	DSP_DBG("%s-%d: WWDT_READ_BOUND 0x%x.\n", __func__, __LINE__, wwdt_bound);

	wwdt_reset_countdown = WWDT_READ_RESET_COUNTDOWN();
	wwdt_reset_countdown &= XTHAL_WWDT_RESET_COUNTDOWN_MASK;
	DSP_DBG("%s-%d: WWDT_READ_RESET_COUNTDOWN 0x%x.\n", __func__, __LINE__, wwdt_reset_countdown);

	if ((initial == wwdt_initial) && (bound == wwdt_bound) && (reset == wwdt_reset_countdown)) {
		DSP_DBG("%s-%d: success.\n", __func__, __LINE__);
		ret = WWDT_TEST_OK;
	} else {
		DSP_ERR("%s-%d: failed.\n", __func__, __LINE__);
		ret = WWDT_TEST_FAULT;
	}

	return ret;
}

int32_t hb_wwdt_keyreg_check(void)
{
	int32_t ret = WWDT_TEST_OK;
	uint32_t status = 0U;
	uint32_t wwdt_initial = 0;

	status = hb_wwdt_is_disable();
	if (WWDT_STATE_DISABLE == status) {
		DSP_DBG("%s-%d: wwdt is disable, cannot check keyreg.\n", __func__, __LINE__);
		return WWDT_TEST_OK;
	}

	wwdt_initial = WWDT_READ_INITIAL();
	wwdt_initial <<= XTHAL_WWDT_INITIAL_SHIFT;
	DSP_DBG("%s-%d: WWDT_READ_INITIAL 0x%x.\n", __func__, __LINE__, wwdt_initial);

	if (HB_WWDT_INITIAL == wwdt_initial) {
		DSP_DBG("%s-%d: success.\n", __func__, __LINE__);
		ret = WWDT_TEST_OK;
	} else {
		DSP_ERR("%s-%d: failed.\n", __func__, __LINE__);
		ret = WWDT_TEST_FAULT;
	}

	return ret;
}