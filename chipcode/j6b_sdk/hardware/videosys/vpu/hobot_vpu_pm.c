/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#if defined(__linux__)
#include <linux/clk.h>
#endif
#include "hobot_vpu_pm.h"
#include "hobot_vpu_debug.h"

static int32_t hb_vpu_clk_enable_clk(
	const hb_vpu_dev_t *dev, struct clk *vpu_clk, const char *id, uint64_t freq)
{
	// uint64_t rate, round_rate, final_freq;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL((const void *)vpu_clk)) {
		VPU_ERR_DEV(dev->device, "Invlid NULL clock.\n");
		return -EINVAL;
	}
	/*
	final_freq = freq;
	if ((freq <= 0U) || (freq > MAX_VPU_FREQ)) {
		final_freq = MAX_VPU_FREQ;
	}
	rate = clk_get_rate(vpu_clk);
	if (rate != final_freq) {
		round_rate = (uint64_t)clk_round_rate(vpu_clk, final_freq);
		ret = clk_set_rate(vpu_clk, round_rate);
		if (ret != 0) {
			VPU_ERR_DEV(dev->device, "failed to set clk(%s).\n", id);
			return ret;
		}
		VPU_INFO_DEV(dev->device, "%s change clock from %llu to %llu\n", id, rate, round_rate);
	}
	*/
	ret = clk_prepare_enable(vpu_clk);
	if (ret != 0) {
		VPU_ERR_DEV(dev->device, "failed to enable clk(%s).\n", id);
		return ret;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_vpu_clk_disable(const hb_vpu_dev_t *dev)
{
	return hb_vpu_clk_put(dev);
}

static int32_t hb_vpu_clk_disable_clk(struct clk *vpu_clk)
{
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!IS_ERR_OR_NULL((const void *)vpu_clk)) {
		clk_disable_unprepare(vpu_clk);
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_vpu_clk_enable(const hb_vpu_dev_t *dev, uint64_t freq)
{
	int32_t ret;
	if (dev == NULL) {
		VPU_ERR("Invlid null device.\n");
		return -ENODEV;
	}

	ret = hb_vpu_clk_enable_clk(dev, dev->vpu_aclk, VPU_ACLK_NAME, 0U);
	if (ret != 0) {
		return ret;
	}
	ret = hb_vpu_clk_enable_clk(dev, dev->vpu_bclk, VPU_VCPU_BPU_CLK_NAME, 0U);
	if (ret != 0) {
		(void)hb_vpu_clk_disable_clk(dev->vpu_aclk);
		return ret;
	}

	ret = hb_vpu_clk_enable_clk(dev, dev->vpu_cclk, VPU_VCE_CLK_NAME, 0U);
	if (ret != 0) {
		(void)hb_vpu_clk_disable_clk(dev->vpu_aclk);
		(void)hb_vpu_clk_disable_clk(dev->vpu_bclk);
		return ret;
	}

	return ret;
}

static int32_t hb_vpu_get_sys_clk(const hb_vpu_dev_t *dev, struct clk **vpu_clk,
				const char *id, uint64_t freq) {
	uint64_t rate;
	int32_t ret;

	*vpu_clk = devm_clk_get(dev->device, id);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (IS_ERR_OR_NULL((const void *)*vpu_clk)) {
		ret = -EINVAL;
	} else {
		ret = hb_vpu_clk_enable_clk(dev, *vpu_clk, id, freq);
	}
	if (ret != 0) {
		VPU_ERR_DEV(dev->device, "failed to get clk(%s).\n", id);
		return ret;
	}

	rate = clk_get_rate(*vpu_clk);
	VPU_INFO_DEV(dev->device, "%s clock is %llu\n", id, rate);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_vpu_clk_put(const hb_vpu_dev_t *dev)
{
	if (dev == NULL) {
		VPU_ERR("Invlid null device.\n");
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!IS_ERR_OR_NULL((const void *)dev->vpu_aclk)) {
		(void)clk_disable_unprepare(dev->vpu_aclk);
	}
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!IS_ERR_OR_NULL((const void *)dev->vpu_bclk)) {
		(void)clk_disable_unprepare(dev->vpu_bclk);
	}
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!IS_ERR_OR_NULL((const void *)dev->vpu_cclk)) {
		(void)clk_disable_unprepare(dev->vpu_cclk);
	}

	return 0;
}

static int32_t hb_vpu_clk_put_clk(struct clk *vpu_clk)
{
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (!IS_ERR_OR_NULL((const void *)vpu_clk)) {
		(void)clk_disable_unprepare(vpu_clk);
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS]
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_vpu_clk_get(hb_vpu_dev_t *dev, uint64_t freq)
{
	int32_t ret;
	if (dev == NULL) {
		VPU_ERR("Invlid null device.\n");
		return -ENODEV;
	}

	ret = hb_vpu_get_sys_clk(dev, &dev->vpu_aclk, VPU_ACLK_NAME, 0U);
	if (ret != 0) {
		VPU_ERR("hb_vpu_get_sys_clk(%s) failed.\n", VPU_ACLK_NAME);
		return ret;
	}

	ret = hb_vpu_get_sys_clk(dev, &dev->vpu_bclk, VPU_VCPU_BPU_CLK_NAME, 0U);
	if (ret != 0) {
		VPU_ERR("hb_vpu_get_sys_clk(%s) failed.\n", VPU_VCPU_BPU_CLK_NAME);
		(void)hb_vpu_clk_put_clk(dev->vpu_aclk);
		return ret;
	}

	ret = hb_vpu_get_sys_clk(dev, &dev->vpu_cclk, VPU_VCE_CLK_NAME, 0U);
	if (ret != 0) {
		VPU_ERR("hb_vpu_get_sys_clk(%s) failed.\n", VPU_VCE_CLK_NAME);
		(void)hb_vpu_clk_put_clk(dev->vpu_aclk);
		(void)hb_vpu_clk_put_clk(dev->vpu_bclk);
		return ret;
	}

	return 0;
}
