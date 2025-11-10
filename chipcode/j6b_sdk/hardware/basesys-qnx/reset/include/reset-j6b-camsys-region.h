/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef _RESET_J6B_CAMSYS_REGION_H
#define _RESET_J6B_CAMSYS_REGION_H

#include <hobot_j6b_rst.h>
#include "reset_driver.h"

#define CAMSYS_BASEADDR (0x24040000)
#define CAMSYS_SIZE (0x1000)

#define CAM_CPE_LITE_BASEADDR (0x24210000)
#define CAM_CPE_LITE_SIZE (0x1000)

#define CAM_CPE_BASEADDR (0x24100000)
#define CAM_CPE_SIZE (0x1000)

static j6x_reset_idle cam_cpe_lite_pym0_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE(cam_cpe_lite_pym0_idle, cam_cpe_lite,
			     CAM_CPE_LITE_BASEADDR, CAM_CPE_LITE_SIZE, 0x100,
			     (uint32_t)BIT(6U), 0x100, (uint32_t)BIT(14U)),
};

static j6x_reset_idle cam_cpe_lite_gdc0_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE(cam_cpe_lite_gdc0_idle, cam_cpe_lite,
			     CAM_CPE_LITE_BASEADDR, CAM_CPE_LITE_SIZE, 0x100,
			     (uint32_t)BIT(2U), 0x100, (uint32_t)BIT(10U)),
};

static j6x_reset_idle cam_cpe_lite_cim0_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE(cam_cpe_lite_cim0_idle, cam_cpe_lite,
			     CAM_CPE_LITE_BASEADDR, CAM_CPE_LITE_SIZE, 0x100,
			     (uint32_t)BIT(0U), 0x100, (uint32_t)BIT(8U)),
};

static j6x_reset_idle cam_cpe0_cim_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE(cam_cpe0_cim_idle, cam_cpe0, CAM_CPE_BASEADDR,
			     CAM_CPE_SIZE, 0x44, (uint32_t)BIT(0U), 0x44, (uint32_t)BIT(9U)),
};

static j6x_reset_idle cam_cpe0_pyd_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE(cam_cpe0_pyd_idle, cam_cpe0, CAM_CPE_BASEADDR,
			     CAM_CPE_SIZE, 0x44, (uint32_t)BIT(2U), 0x44, (uint32_t)BIT(13U)),
};

static j6x_reset_idle cam_cpe0_isp_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE(cam_cpe0_isp_idle, cam_cpe0, CAM_CPE_BASEADDR,
			     CAM_CPE_SIZE, 0x44, (uint32_t)BIT(1U), 0x44, (uint32_t)BIT(11U)),
};

static j6x_reset_idle cam_ide_idu0_idle[1] = {
	/*coverity[misra_c_2012_rule_20_7_violation:SUPPRESS]##violation reason SYSSW_V_20.7_01 */
	DECLARE_J6X_TEE_IDLE(cam_ide_idu0_idle, cam_subsys, CAMSYS_BASEADDR,
			     CAMSYS_SIZE, 0x48, (uint32_t)BIT(15U), 0x48, (uint32_t)BIT(16U)),
};

static j6x_reset_dev camsys_region_devs[] = {
DECLARE_J6X_TEE_RSDEV(CAM_CPE_LITE_GDC0, RST_IDX_CAM_CPE_LITE_GDC0,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 12, BIT(14U), 1, 1,
		      cam_cpe_lite_gdc0_idle)
DECLARE_J6X_TEE_RSDEV(CAM_CPE_LITE_PYM0_PA,
		      RST_IDX_CAM_CPE_LITE_PYM0_PA, CAMSYS_BASEADDR,
		      CAMSYS_SIZE, 12, BIT(13U) | BIT(12U), 1, 1, cam_cpe_lite_pym0_idle)
DECLARE_J6X_TEE_RSDEV(CAM_CPE_LITE_PYM0_APB, RST_IDX_CAM_CPE_LITE_PYM0_APB,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 12, BIT(11U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_CPE_LITE_MIPI_RX0, RST_IDX_CAM_CPE_LITE_MIPI_RX0,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 12, BIT(6U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_CPE_LITE_PYM0_PA_NOIDLE,
		      RST_IDX_CAM_CPE_LITE_CIM0_PYM0_PIX, CAMSYS_BASEADDR,
		      CAMSYS_SIZE, 12, BIT(3U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_CPE_LITE_CIM0_NOC, RST_IDX_CAM_CPE_LITE_CIM0,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 12,
		      BIT(2U) | BIT(1U), 1, 1, cam_cpe_lite_cim0_idle)
DECLARE_J6X_TEE_RSDEV(CAM_CPE0_MIPI_RX, RST_IDX_CAM_CPE0_MIPI_RX,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 20, BIT(17U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_CPE0_CIM_ISP_AXI, RST_IDX_CAM_CPE0_CIM_ISP,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 20,
		      BIT(14U) | BIT(13U) | BIT(12U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_CPE0_CIM_AXI, RST_IDX_CAM_CPE0_CIM,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 20,
		      BIT(11U) | BIT(10U), 1, 1, cam_cpe0_cim_idle)
DECLARE_J6X_TEE_RSDEV(CAM_CPE0_ISP_AXI, RST_IDX_CAM_CPE0_ISP,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 20,
		      BIT(8U) | BIT(7U) | BIT(6U), 1, 1, cam_cpe0_isp_idle)
DECLARE_J6X_TEE_RSDEV(CAM_CPE0_PYM_PA, RST_IDX_CAM_CPE0_PYM_PA,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 20, BIT(2U) | BIT(1U), 1, 1,
		      cam_cpe0_pyd_idle)
DECLARE_J6X_TEE_RSDEV(CAM_CPE0_PYM_APB, RST_IDX_CAM_CPE0_PYM_APB,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 20, BIT(0U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_IDE_IDU0_APB, RST_IDX_CAM_IDE_IDU0,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 16,
		      BIT(11U) | BIT(10U), 1, 1, cam_ide_idu0_idle)
DECLARE_J6X_TEE_RSDEV(CAM_IDE_IDI0, RST_IDX_CAM_IDE_IDI0, CAMSYS_BASEADDR,
		      CAMSYS_SIZE, 16, BIT(6U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_IDE_DPI0, RST_IDX_CAM_IDE_DPI0, CAMSYS_BASEADDR,
		      CAMSYS_SIZE, 16, BIT(4U), 0, 0, NULL)
DECLARE_J6X_TEE_RSDEV(CAM_IDE_MIPI_TX0_CSI, RST_IDX_CAM_IDE_MIPI_TX0_CSI,
		      CAMSYS_BASEADDR, CAMSYS_SIZE, 16, BIT(2U), 0, 0, NULL)

};

#endif