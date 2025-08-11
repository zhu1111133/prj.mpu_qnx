/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifdef __linux__
#include <linux/clk.h>
#endif
#include "hobot_jpu_pm.h"
#include "hobot_jpu_debug.h"

//coverity[HIS_metric_violation:SUPPRESS]
static int32_t hb_jpu_clk_enable_clk(const hb_jpu_dev_t *dev, struct clk *jpu_clk,
				const char *id, uint64_t freq) {
	//uint64_t rate, round_rate, final_freq;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL((const void *)jpu_clk)) {
		JPU_ERR_DEV(dev->device, "Invlid NULL clock.\n");
		return -EINVAL;
	}
	/*
	final_freq = freq;
	if ((freq <= 0U) || (freq > MAX_JPU_FREQ)) {
		final_freq = MAX_JPU_FREQ;
	}

	rate = clk_get_rate(jpu_clk);
	if (rate != final_freq) {
		round_rate = (uint64_t)clk_round_rate(jpu_clk, final_freq);
		ret = clk_set_rate(jpu_clk, round_rate);
		if (ret != 0) {
			JPU_ERR_DEV(dev->device, "failed to set clk(%s).\n", id);
			return ret;
		}
		dev_info(dev->device, "%s change clock from %llu to %llu\n", id, rate, round_rate);
	}
	*/
	ret = clk_prepare_enable(jpu_clk);
	if (ret != 0) {
		JPU_ERR_DEV(dev->device, "failed to enable clk(%s).\n", id);
		return ret;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_jpu_clk_disable(const hb_jpu_dev_t *dev)
{
	return hb_jpu_clk_put(dev);
}

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_jpu_clk_enable(const hb_jpu_dev_t *dev, uint64_t freq)
{
	int32_t ret;
	if (dev == NULL) {
		JPU_ERR("Invlid null device.\n");
		return -ENODEV;
	}

	ret = hb_jpu_clk_enable_clk(dev, dev->jpu_aclk, JPU_JPEG_ACLK_NAME, 0U);
	if (ret != 0) {
		JPU_ERR_DEV(dev->device, "failed to hb_jpu_clk_enable_clk aclk(%d).\n", ret);
		return ret;
	}

	ret = hb_jpu_clk_enable_clk(dev, dev->jpu_cclk, JPU_JPEG_CCLK_NAME, 0U);
	if (ret != 0) {
		clk_disable_unprepare(dev->jpu_aclk);
		JPU_ERR_DEV(dev->device, "failed to hb_jpu_clk_enable_clk cclk(%d).\n", ret);
		return ret;
	}

	return ret;
}


static int32_t hb_jpu_get_sys_clk(const hb_jpu_dev_t *dev, struct clk **jpu_clk,
				const char *id, uint64_t freq) {
	uint64_t rate;
	int32_t ret;

	*jpu_clk = devm_clk_get(dev->device, id);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL((const void *)*jpu_clk)) {
		ret = -EINVAL;
	} else {
		ret = hb_jpu_clk_enable_clk(dev, *jpu_clk, id, freq);
	}
	if (ret != 0) {
		JPU_ERR_DEV(dev->device, "failed to get clk(%s).\n", id);
		return ret;
	}

	rate = clk_get_rate(*jpu_clk);
	JPU_INFO_DEV(dev->device, "%s clock is %llu\n", id, rate);

	return ret;

}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_jpu_clk_put(const hb_jpu_dev_t *dev)
{
	if (dev == NULL) {
		JPU_ERR("Invlid null device.\n");
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!IS_ERR_OR_NULL((const void *)dev->jpu_aclk)) {
		clk_disable_unprepare(dev->jpu_aclk);
	}

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!IS_ERR_OR_NULL((const void *)dev->jpu_cclk)) {
		clk_disable_unprepare(dev->jpu_cclk);
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_jpu_clk_get(hb_jpu_dev_t *dev, uint64_t freq)
{
	int32_t ret;
	if (dev == NULL) {
		JPU_ERR("Invlid null device.\n");
		return -ENODEV;
	}

	ret = hb_jpu_get_sys_clk(dev, &dev->jpu_aclk, JPU_JPEG_ACLK_NAME, 0U);
	if (ret != 0) {
		JPU_ERR_DEV(dev->device, "failed to hb_jpu_get_sys_clk(%d).\n", ret);
		return ret;
	}

	ret = hb_jpu_get_sys_clk(dev, &dev->jpu_cclk, JPU_JPEG_CCLK_NAME, 0U);
	if (ret != 0) {
		clk_disable_unprepare(dev->jpu_aclk);
		JPU_ERR_DEV(dev->device, "failed to hb_jpu_get_sys_clk(%d).\n", ret);
		return ret;
	}

	return 0;
}
