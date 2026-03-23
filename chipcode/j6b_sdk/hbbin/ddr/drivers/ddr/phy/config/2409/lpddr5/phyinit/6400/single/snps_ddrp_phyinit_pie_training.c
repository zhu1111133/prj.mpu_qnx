/**
 * @file        snps_ddrp_phyinit_pie_training.c
 * @brief       Provide parameters used by ddr phy
 * @details     Provide parameters used by ddr phy
 * @version     v1.0.0
 * @copyright   Copyright (C) Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <common/sys_common.h>
#include <snps_ddr.h>
#include <drivers/ddr/ddr_para.h>
#include "snps_phy_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
static uint32_t phyinit_pie_training_offset[] = {
	DWC_DDRPHYA_DBYTE0_p0_DtsmGoodBar_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_DtsmByteCtrl1_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_DtsmErrBar_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_TrainingParam_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_PptRxEnEvnt_OFFSET,
	DWC_DDRPHYA_DBYTE0_p0_DtsmLaneCtrl0_i0_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_DtsmGoodBar_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_DtsmByteCtrl1_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_DtsmErrBar_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_TrainingParam_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_PptRxEnEvnt_OFFSET,
	DWC_DDRPHYA_DBYTE1_p0_DtsmLaneCtrl0_i0_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_DtsmGoodBar_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_DtsmByteCtrl1_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_DtsmErrBar_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_TrainingParam_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_PptRxEnEvnt_OFFSET,
	DWC_DDRPHYA_DBYTE2_p0_DtsmLaneCtrl0_i0_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_DtsmGoodBar_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_DtsmByteCtrl1_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_DtsmErrBar_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_TrainingParam_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_PptRxEnEvnt_OFFSET,
	DWC_DDRPHYA_DBYTE3_p0_DtsmLaneCtrl0_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i0_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i2_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i3_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i4_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i5_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i6_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i7_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly0_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly1_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly2_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly3_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly4_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly5_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly6_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsTapDly7_i8_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsGenCtl1_OFFSET,
	DWC_DDRPHYA_PPGC0_PrbsGenCtl_OFFSET,
};

static uint16_t phyinit_pie_training_value[] = {
	0x0001, /* DWC_DDRPHYA_DBYTE0_p0_DtsmGoodBar_OFFSET */
	0x0180, /* DWC_DDRPHYA_DBYTE0_p0_DtsmByteCtrl1_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE0_p0_DtsmErrBar_OFFSET */
	0x6201, /* DWC_DDRPHYA_DBYTE0_p0_TrainingParam_OFFSET */
	0x0002, /* DWC_DDRPHYA_DBYTE0_p0_PptRxEnEvnt_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE0_p0_DtsmLaneCtrl0_i0_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE1_p0_DtsmGoodBar_OFFSET */
	0x0180, /* DWC_DDRPHYA_DBYTE1_p0_DtsmByteCtrl1_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE1_p0_DtsmErrBar_OFFSET */
	0x6201, /* DWC_DDRPHYA_DBYTE1_p0_TrainingParam_OFFSET */
	0x0002, /* DWC_DDRPHYA_DBYTE1_p0_PptRxEnEvnt_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE1_p0_DtsmLaneCtrl0_i0_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE2_p0_DtsmGoodBar_OFFSET */
	0x0180, /* DWC_DDRPHYA_DBYTE2_p0_DtsmByteCtrl1_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE2_p0_DtsmErrBar_OFFSET */
	0x6201, /* DWC_DDRPHYA_DBYTE2_p0_TrainingParam_OFFSET */
	0x0002, /* DWC_DDRPHYA_DBYTE2_p0_PptRxEnEvnt_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE2_p0_DtsmLaneCtrl0_i0_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE3_p0_DtsmGoodBar_OFFSET */
	0x0180, /* DWC_DDRPHYA_DBYTE3_p0_DtsmByteCtrl1_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE3_p0_DtsmErrBar_OFFSET */
	0x6201, /* DWC_DDRPHYA_DBYTE3_p0_TrainingParam_OFFSET */
	0x0002, /* DWC_DDRPHYA_DBYTE3_p0_PptRxEnEvnt_OFFSET */
	0x0001, /* DWC_DDRPHYA_DBYTE3_p0_DtsmLaneCtrl0_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i0_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i1_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i2_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i3_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i4_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i5_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i6_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i7_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly0_i8_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly1_i8_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly2_i8_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly3_i8_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly4_i8_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly5_i8_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly6_i8_OFFSET */
	0x5a3c, /* DWC_DDRPHYA_PPGC0_PrbsTapDly7_i8_OFFSET */
	0x01ff, /* DWC_DDRPHYA_PPGC0_PrbsGenCtl1_OFFSET */
	0x0002, /* DWC_DDRPHYA_PPGC0_PrbsGenCtl_OFFSET */
};

const struct ddr_phy_offset_value init_5_6400_single_pie_training = {
	.offset_array = (void*)phyinit_pie_training_offset,
	.value_array = (void*)phyinit_pie_training_value,
	.array_size = (uint32_t)ARRAY_SIZE(phyinit_pie_training_offset),
	.config_offset = 0,
	.total_size = (uint32_t)ARRAY_SIZE(phyinit_pie_training_offset),
};
