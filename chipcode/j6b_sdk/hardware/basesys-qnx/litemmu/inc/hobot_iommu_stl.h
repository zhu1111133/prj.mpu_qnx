/**
 * @file: hobot_iommu_stl.h
 * @
 * @NO{S17E10C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_STH_STL_H
#define HOBOT_STH_STL_H

#include "hobot_iommu.h"


//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define hb_iommu_stl_err(fmt, ...)	(void)pr_err("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define hb_iommu_warn(fmt, ...)	(void)pr_warn("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define hb_iommu_info(fmt, ...)	(void)pr_info("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01
#define hb_iommu_dbg(fmt, ...)	pr_debug("[%s][%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason  SYSSW_V_20.10_01

#define HOBOT_IOMMU_ERR_NAME_LEN	(32U)
struct hobot_iommu_stl_map {
	const char err_name[HOBOT_IOMMU_ERR_NAME_LEN];
	uint32_t mask_bit;
	uint32_t fchm_id;
	uint32_t err_code;
	uint32_t event_id;
	bool	 selfcheck;
};

int32_t hobot_iommu_stl_init(void);
void hobot_iommu_stl_exit(void);
int32_t hobot_iommu_stl_init_with_id(uint32_t hw_id);
int32_t hobot_iommu_stl_deinit_with_id(uint32_t hw_id);

#endif