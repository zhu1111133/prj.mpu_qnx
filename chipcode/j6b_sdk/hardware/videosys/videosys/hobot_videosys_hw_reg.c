/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (c) 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt)    "hobot_videosys_hw_reg: " fmt

#include "osal.h"
#include "regmap.h"
#include "hobot_videosys_hw_reg.h"
#include "hobot_videosys_dev.h"

// #define SOFT_RST_EN 					0x4U
#define VPU_SOFT_RST 					0x1U
#define JPU_SOFT_RST 					0x2U
#define CMM_SOFT_RST 					0x4U
#define FCHM_SOFT_RST 					0x8U

#define POWER_NIU 						0x30U
#define POWER_VPU_IDLEREQ_MASK			0x1U
#define POWER_VPU_IDLE_IDLEACK_MASK		0x6U
#define POWER_JPU_IDLEREQ_MASK			0x8U
#define POWER_JPU_IDLE_IDLEACK_MASK		0x30U

#define RESET_ON						0x1U
#define RESET_OFF						0x0U
#define RESET_TIME						100U
#define IDLEREQ_TIME					1000

//coverity[HIS_metric_violation:SUPPRESS]
static int32_t videosys_ip_reset(struct regmap *regmaps, uint32_t idlereq, uint32_t idle_mask, uint32_t rst_mask)
{
	int32_t ret;

#if defined(VIDEOSYS_RST_NEED_REQ_IDLE)
	int32_t loop = IDLEREQ_TIME;
	uint32_t value;
	ret = regmap_write_bits(regmaps, POWER_NIU, idlereq, idlereq);
	if (ret) {
		(void)osal_pr_err("%s:%d: failed to write req\n", __func__, __LINE__);
		return ret;
	}

	while (loop-- > 0) {
		ret = regmap_read(regmaps, POWER_NIU, &value);
		if (ret) {
			(void)osal_pr_err("%s:%d: failed to read ack\n", __func__, __LINE__);
			return ret;
		} else if ((value & idle_mask) == idle_mask) {
			break;
		} else {
			osal_udelay(1);
		}
	}
	if (loop == 0) {
		(void)osal_pr_err("%s:%d: get ack timeout\n", __func__, __LINE__);
		return -ETIME;
	}
#endif
	ret = regmap_write_bits(regmaps, (uint32_t)SOFT_RST_EN, rst_mask, rst_mask);
	if (ret) {
		(void)osal_pr_err("%s:%d: failed to write req\n", __func__, __LINE__);
		return ret;
	}
	osal_udelay(RESET_TIME);
	ret = regmap_write_bits(regmaps, (uint32_t)SOFT_RST_EN, rst_mask, RESET_OFF);
	if (ret) {
		(void)osal_pr_err("%s:%d: failed to write req\n", __func__, __LINE__);
		return ret;
	}

#if defined(VIDEOSYS_RST_NEED_REQ_IDLE)
	ret = regmap_write_bits(regmaps, POWER_NIU, idlereq, 0x0);
	if (ret) {
		(void)osal_pr_err("%s:%d: failed to write req\n", __func__, __LINE__);
		return ret;
	}
	loop = IDLEREQ_TIME;
	while (loop-- > 0) {
		ret = regmap_read(regmaps, POWER_NIU, &value);
		if (ret) {
			(void)osal_pr_err("%s:%d: failed to read ack\n", __func__, __LINE__);
			return ret;
		} else if ((value & idle_mask) == 0x0U) {
			break;
		} else {
			osal_udelay(1);
		}
	}
	if (loop == 0) {
		(void)osal_pr_err("%s:%d: get ack timeout\n", __func__, __LINE__);
		return -ETIME;
	}
#endif

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t videosys_reset_submodule(struct regmap *regmaps, uint32_t modules)
{
	int32_t ret = 0;

	switch (modules) {
	case VIDEOSYS_MODULE_VPU:
		videosys_ip_reset(regmaps, POWER_VPU_IDLEREQ_MASK, POWER_VPU_IDLE_IDLEACK_MASK, VPU_SOFT_RST);
		break;
	case VIDEOSYS_MODULE_JPU:
		videosys_ip_reset(regmaps, POWER_JPU_IDLEREQ_MASK, POWER_JPU_IDLE_IDLEACK_MASK, JPU_SOFT_RST);
		break;
	default:
		(void)osal_pr_err("%s:%d: wrong reset module(%d)\n", __func__, __LINE__, modules);
		ret = -1;
		break;
	}

	return ret;
}