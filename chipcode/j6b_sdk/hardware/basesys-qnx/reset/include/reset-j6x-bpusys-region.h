/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef _RESET_J6X_BPUSYS_REGION_H
#define _RESET_J6X_BPUSYS_REGION_H

#include <hb_hwctrl_j6_resource.h>
#include "reset_driver.h"

#define BPUSYS_BASEADDR (0x28010000)

#define BPUSYS_SIZE (0x10000)

/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS]##violation reason SYSSW_V_8.4_02 */
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]##violation reason SYSSW_V_8.7_04 */
j6x_reset_dev bpusys_region_devs[] = {
DECLARE_J6X_RSDEV(BPU_BPU_FCHM, RST_IDX_IP_BPU_BPU_FCHM, BPUSYS_BASEADDR,
		  BPUSYS_SIZE, 0, BIT(5), 0, 0, NULL)
DECLARE_J6X_RSDEV(BPU_SMMU_TCU, RST_IDX_IP_BPU_SMMU_TCU, BPUSYS_BASEADDR,
		  BPUSYS_SIZE, 0, BIT(4), 0, 0, NULL)
DECLARE_J6X_RSDEV(BPU_SMMU_TBU_2, RST_IDX_IP_BPU_SMMU_TBU_2, BPUSYS_BASEADDR,
		  BPUSYS_SIZE, 0, BIT(3), 0, 0, NULL)
DECLARE_J6X_RSDEV(BPU_SMMU_TBU_1, RST_IDX_IP_BPU_SMMU_TBU_1, BPUSYS_BASEADDR,
		  BPUSYS_SIZE, 0, BIT(2), 0, 0, NULL)
DECLARE_J6X_RSDEV(BPU_SMMU_TBU_0, RST_IDX_IP_BPU_SMMU_TBU_0, BPUSYS_BASEADDR,
		  BPUSYS_SIZE, 0, BIT(1), 0, 0, NULL)
DECLARE_J6X_RSDEV(BPU_BPU_TOP_IP, RST_IDX_IP_BPU_BPU_TOP_IP, BPUSYS_BASEADDR,
		  BPUSYS_SIZE, 0, BIT(0), 0, 0, NULL)
};

#endif