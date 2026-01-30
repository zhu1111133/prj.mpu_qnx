/**
 * @file: hobot_cim_stl.c
 * @
 * @NO{S10E04C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#define pr_fmt(fmt)    "[CIM stl]:" fmt

#ifdef __linux__
#include <linux/platform_device.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/init.h>
#else
#include "hobot_diag.h"
#endif
#include "hobot_cim_stl.h"
#include "hobot_dev_cim.h"


/**
 * Purpose: cim stl register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_cim_stl.c
 * Attention: NA
 */
static const struct vio_reg_def cim_stl_regs[CIM_STL_REG_NUM] = {
	{"FUSA_PASSWORD",		0x00,	FUSA_RW},
	{"FUSA_CTRL",			0x04,	FUSA_RW},
	{"MISSION_INT_MASK_0",		0x08,	FUSA_RW},
	{"MISSION_INT_SET_0",		0x0c,	FUSA_WO},
	{"MISSION_INT_STATUS_0",	0x10,	FUSA_W1C},
	{"MISSION_INT_MASK_1",		0x14,	FUSA_RW},
	{"MISSION_INT_SET_1",		0x18,	FUSA_WO},
	{"MISSION_INT_STATUS_1",	0x1c,	FUSA_W1C},
	{"MISSION_INT_MASK_2",		0x20,	FUSA_RW},
	{"MISSION_INT_SET_2",		0x24,	FUSA_WO},
	{"MISSION_INT_STATUS_2",	0x28,	FUSA_W1C},
};

/**
 * Purpose: cim stl fifo register attribute
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_cim_stl.c
 * Attention: NA
 */
static const struct vio_reg_def cim_fifo_stl_regs[CIM_STL_REG_NUM] = {
	{"FUSA_PASSWORD",		0x00,	FUSA_RW},
	{"FUSA_CTRL",			0x04,	FUSA_RW},
	{"MISSION_INT_MASK_0",		0x10,	FUSA_RW},
	{"MISSION_INT_SET_0",		0x20,	FUSA_WO},
	{"MISSION_INT_STATUS_0",	0x30,	FUSA_W1C},
	{"MISSION_INT_MASK_1",		0x40,	FUSA_RW},
	{"MISSION_INT_SET_1",		0x50,	FUSA_WO},
	{"MISSION_INT_STATUS_1",	0x60,	FUSA_W1C},
	{"MISSION_INT_MASK_2",		0x70,	FUSA_RW},
	{"MISSION_INT_SET_2",		0x80,	FUSA_WO},
	{"MISSION_INT_STATUS_2",	0x90,	FUSA_W1C},
};

/**
 * Purpose: cim stl register attribute fields
 * Value: fixed register name, address offset and WR/RD type
 * Range: hobot_cim_stl.c
 * Attention: NA
 */
static const struct vio_field_def cim_stl_fields[NUM_OF_CIM_FUSA_CTRL] = {
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_YUV_INJECT_EN,			22, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)TIMESTAMP_ERR_INJECT_EN,		21, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_SEL_MUX_ERR_INJECT_EN,		20, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_ASYNC_PARITY_ERR_INJECT_EN,	19, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_ASYNC_CTRL_WR_ERR_INJECT_EN,	18, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PYM_ASYNC_CTRL_RD_ERR_INJECT_EN,	17, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA1_READ_ERR_INJECT_EN,	16, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA1_WRITE_ERR_INJECT_EN,	15, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA0_READ_ERR_INJECT_EN,	14, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)FIFO_DMA0_WRITE_ERR_INJECT_EN,	13, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)RAWS_MEM_CRC_FAULT_INJECTION_EN,	13, 1, 0}, // for raws mem crc
	{(u32)CIM_FUSA_CTRL,	(u32)PARITY_INVERT,			12, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PARITY_FAULT_INJECTION,		8, 4, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)MEM_CRC_FAULT_INJECTION_EN,	4, 1, 0},  // for dpc/rgbir mem crc
	{(u32)CIM_FUSA_CTRL,	(u32)LOCKSTEP_FAULT_INJECTION,		2, 2, 0},  // for other reg
	{(u32)CIM_FUSA_CTRL,	(u32)FAULT_INJECTION_EN,		1, 1, 0},
	{(u32)CIM_FUSA_CTRL,	(u32)PARITY_DECODER_ENABLE,		0, 1, 0},
};

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl get module id by hw id
 * @retval module id;
 * @param[in] hw_id: hardware id;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static u16 cim_stl_get_module_id(u32 hw_id)
{
	Hobot_ModuleId module_id;

	switch (hw_id) {
	case 0:
		module_id = ModuleId_Cim0;
		break;
	case 1:
		module_id = ModuleId_Cim1;
		break;
	case 2:
		module_id = ModuleId_Cim2;
		break;
	case 3:
		module_id = ModuleId_Cim3;
		break;
	case 4:
		module_id = ModuleId_Cim4;
		break;
	case 5:
		module_id = ModuleId_Cim5;
		break;
	default:
		module_id = ModuleId_Cim0;
		vio_err("%s wrong hw_id %d\n", __func__, hw_id);
		break;
	}

	return (u16)module_id;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_set_drop_flag(struct j6_cim_dev *cim, u32 value)
{
	cim->stl_drop_flag |= value;
	vio_info("%s: value 0x%x, stl_drop_flag = 0x%x\n", __func__, value, cim->stl_drop_flag);
}

static void __iomem *cim_get_dma_ch_stl_base(struct j6_cim_dev *cim, u32 dma_num, u32 dma_ch)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	return cim->base_reg + CIM_FIFO_DMA_OFFSET + FIFO_DMA_WCHN0_OFFSET + dma_num * FIFO_DMA_REG_SIZE +
			dma_ch * FIFO_DMA_CHN_REG_SIZE + CIM_FIFO_CH_STL_OFFSET;
}
/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl password enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_passwd_enable(struct j6_cim_dev *cim, u32 enable)
{
	u8 ipi_index;
	u32 i, j;
	u32 passwd;

	if (enable == 1u)
		passwd = CIM_STL_PASSWD;
	else
		passwd = CIM_STL_DEF_PASSWD;

	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_PASSWORD], passwd);  // fifo dma0
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_PASSWORD], passwd);  // fifo dma1

	for (i = 0; i < FIFO_DMA_NUM; i++) {
		for (j = 0; j < FIFO_W_CHN_MAX; j++)
			vio_hw_set_reg(cim_get_dma_ch_stl_base(cim, i, j), &cim_stl_regs[CIM_PASSWORD], passwd);
	}

	for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
				CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DPC_OFFSET +
				CIM_DPC_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RGBIR_OFFSET +
				CIM_RGBIR_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RAWS_OFFSET +
				CIM_RAWS_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ISP_ROI_OFFSET +
				CIM_ISP_ROI_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ROI_OFFSET +
				CIM_ROI_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + EMB_OFFSET +
				CIM_EMB_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DEC_OFFSET +
				CIM_DEC_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + CPD_OFFSET +
				CIM_CPD_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD], passwd);
	}
	vio_info("%s: done hw_id %d\n", __func__, cim->hw_id);

	return;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl irq mask enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_irq_enable(struct j6_cim_dev *cim, u32 enable)
{
	u32 i, j;
	u32 mask;

	if (enable == 1u)
		mask = 0u;
	else
		mask = 0xffffffffu;

	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET,
			&cim_stl_regs[CIM_MISSION_INT_MASK_0], mask | CIM_REG_MISSION_MASK);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_MASK_1], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_MASK_2], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_MASK_1], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_MASK_2], mask);

	for (i = 0; i < FIFO_DMA_NUM; i++)
		for (j = 0; j < FIFO_W_CHN_MAX; j++)
			vio_hw_set_reg(cim_get_dma_ch_stl_base(cim, i, j), &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);

	vio_info("%s: done hw_id %d\n", __func__, cim->hw_id);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl irq mask enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] ipi_index: cim ipi index
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_ipi_stl_irq_enable(struct j6_cim_dev *cim, u32 ipi_index, u32 enable)
{
	u32 mask;

	if (enable == 1u)
		mask = 0u;
	else
		mask = 0xffffffffu;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
			CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
			CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_1], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DPC_OFFSET +
			CIM_DPC_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RGBIR_OFFSET +
			CIM_RGBIR_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RAWS_OFFSET +
			CIM_RAWS_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ISP_ROI_OFFSET +
			CIM_ISP_ROI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ROI_OFFSET +
			CIM_ROI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + EMB_OFFSET +
			CIM_EMB_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DEC_OFFSET +
			CIM_DEC_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + CPD_OFFSET +
			CIM_CPD_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_MASK_0], mask);

	vio_info("%s: done hw_id %d ipi%d\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl irq clear function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_irq_clear(struct j6_cim_dev *cim)
{
	u32 status = 0xffffffff;

	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_1], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_2], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_1], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_2], status);

	vio_info("%s: done hw_id %d\n", __func__, cim->hw_id);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl irq clear function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] ipi_index: cim ipi index
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_ipi_stl_irq_clear(struct j6_cim_dev *cim, u32 ipi_index)
{
	u32 status = 0xffffffff;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
			CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
			CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_1], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DPC_OFFSET +
			CIM_DPC_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RGBIR_OFFSET +
			CIM_RGBIR_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RAWS_OFFSET +
			CIM_RAWS_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ISP_ROI_OFFSET +
			CIM_ISP_ROI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ROI_OFFSET +
			CIM_ROI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + EMB_OFFSET +
			CIM_EMB_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DEC_OFFSET +
			CIM_DEC_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + CPD_OFFSET +
			CIM_CPD_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);

	vio_info("%s: done hw_id %d ipi%d\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl parity decoder enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_parity_decoder_enable(struct j6_cim_dev *cim, u32 enable)
{
	u32 i, j;

	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + FIFO_DMA0_REG_OFFSET +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + FIFO_DMA0_REG_OFFSET + FIFO_DMA_REG_SIZE +
			CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);

	for (i = 0; i < FIFO_DMA_NUM; i++) {
		for (j = 0; j < FIFO_W_CHN_MAX; j++)
			vio_hw_set_field(cim_get_dma_ch_stl_base(cim, i, j),
				&cim_stl_regs[CIM_FUSA_CTRL],
				&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	}
	vio_info("%s: done hw_id %d\n", __func__, cim->hw_id);

	return;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl parity decoder enable function
 * @retval None
 * @param[in] cim: cim device struct
 * @param[in] ipi_index: cim ipi index
 * @param[in] enable: enable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_ipi_stl_parity_decoder_enable(struct j6_cim_dev *cim, u32 ipi_index, u32 enable)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
			CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DPC_OFFSET +
			CIM_DPC_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RGBIR_OFFSET +
			CIM_RGBIR_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + RAWS_OFFSET +
			CIM_RAWS_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ISP_ROI_OFFSET +
			CIM_ISP_ROI_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + ROI_OFFSET +
			CIM_ROI_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + EMB_OFFSET +
			CIM_EMB_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + DEC_OFFSET +
			CIM_DEC_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
	vio_hw_set_field(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE + CPD_OFFSET +
			CIM_CPD_STL_OFFSET, &cim_stl_regs[CIM_FUSA_CTRL],
			&cim_stl_fields[PARITY_DECODER_ENABLE], enable);

	vio_info("%s: done hw_id %d ipi%d\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl enable function
 * @retval None
 * @param[in] dev: device struct
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_enable(void *dev)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);

	if (osal_atomic_inc_return(&cim->stl.stl_enable) == 1) {
		cim_set_clk_enable(cim, 1u);
		cim_stl_passwd_enable(cim, 1u);
		cim_stl_parity_decoder_enable(cim, 1u);
		cim_stl_irq_clear(cim);
		cim_stl_irq_enable(cim, 1u);
	}
	vio_info("%s: done hw_id %d en cnt %d\n", __func__, cim->hw_id, osal_atomic_read(&cim->stl.stl_enable));
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl disable function
 * @retval None
 * @param[in] dev: device struct
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_disable(void *dev)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	if (osal_atomic_dec_return(&cim->stl.stl_enable) == 0) {
		cim_stl_parity_decoder_enable(cim, 0u);
		cim_stl_irq_enable(cim, 0u);
		cim_stl_irq_clear(cim);
		cim_stl_passwd_enable(cim, 0u);
		cim_set_clk_enable(cim, 0u);
	}
	vio_info("%s: done hw_id %d en cnt %d\n", __func__, cim->hw_id, osal_atomic_read(&cim->stl.stl_enable));
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl enable function
 * @retval None
 * @param[in] dev: device struct
 * @param[in] ipi_index: cim ipi index
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_ipi_stl_enable(void *dev, u32 ipi_index)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	if (osal_atomic_read(&cim->stl.stl_enable) > 0) {
		cim_ipi_stl_parity_decoder_enable(cim, ipi_index, 1u);
		cim_ipi_stl_irq_clear(cim, ipi_index);
		cim_ipi_stl_irq_enable(cim, ipi_index, 1u);
	}
	vio_info("%s: done hw_id %d ipi%d\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl disable function
 * @retval None
 * @param[in] dev: device struct
 * @param[in] ipi_index: cim ipi index
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_ipi_stl_disable(void *dev, u32 ipi_index)
{
	struct j6_cim_dev *cim;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	if (osal_atomic_read(&cim->stl.stl_enable) > 0) {
		cim_ipi_stl_irq_enable(cim, ipi_index, 0u);
		cim_ipi_stl_irq_clear(cim, ipi_index);
		cim_ipi_stl_parity_decoder_enable(cim, ipi_index, 0u);
	}
	vio_info("%s: done hw_id %d ipi%d\n", __func__, cim->hw_id, ipi_index);
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM enable disable 4 ipi stl
 * @retval None
 * @param[in] dev: device struct
 * @param[in] enable: enable or disable
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_ipi_stl_enable_all(struct j6_cim_dev *cim, u8 enable)
{
	u32 ipi_index;

	for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
		if (enable == 1u)
			cim_ipi_stl_enable((void *)cim, ipi_index);
		else
			cim_ipi_stl_disable((void *)cim, ipi_index);
	}
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl parity error process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_mission_int_process(struct j6_cim_dev *cim, u16 err_code,
		u16 *err_source_id, u16 *event_id, enum cim_stl_op_e op)
{
	u16 ipi_index = 0, i;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;
	u32 drop_flag = 0;

	if (op == CIM_STL_CHECK) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		status = vio_hw_get_reg(cim->base_reg + CIM_STL_OFFSET,
				&cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
		if (status != (status & CIM_MISSION_INT_PART0_BITS))
			vio_warn("%s unexpected bits cim_reg status0 0x%x\n", __func__, status);
		status &= CIM_MISSION_INT_PART0_BITS;
		for (i = 0; i < CIM_MISSION_INT_PART0; i++) {
			if (status & ((u32)1u << i)) {
				source_id.bits.index = 0;
				source_id.bits.source_id = i;
				*err_source_id = source_id.err_source_id;
				ret = 0;
				drop_flag |= CIM_IPIS_DROP;
			}
		}
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET +
					ipi_index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_1]);
			if (status != (status & CIM_MISSION_INT_PART1_BITS))
				vio_warn("%s unexpected bits cim_ipi_reg status 1 0x%x\n", __func__, status);
			status &= CIM_MISSION_INT_PART1_BITS;
			for (i = 0; i < CIM_MISSION_INT_PART1; i++) {
				if (status & ((u32)1u << i)) {
					source_id.bits.index = ipi_index;
					source_id.bits.source_id = i + CIM_MISSION_INT_PART0;
					*err_source_id = source_id.err_source_id;
					ret = 0;
					drop_flag |= (u32) 1u << ipi_index;
				}
			}
		}
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET +
					ipi_index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_MISSION_INT_PART2_BITS))
				vio_warn("%s unexpected bits cim_ipi_reg status 0 0x%x\n", __func__, status);
			status &= CIM_MISSION_INT_PART2_BITS;
			for (i = 0; i < CIM_MISSION_INT_PART2; i++) {
				if (status & ((u32)1u << i)) {
					source_id.bits.index = ipi_index;
					source_id.bits.source_id = i + CIM_MISSION_INT_PART0 + CIM_MISSION_INT_PART1;
					*err_source_id = source_id.err_source_id;
					ret = 0;
					drop_flag |= (u32) 1u << ipi_index;
				}
			}
		}
		cim_stl_set_drop_flag(cim, drop_flag);
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id < CIM_MISSION_INT_PART0 &&
				(((u32)1u << source_id.bits.source_id) & CIM_MISSION_INT_PART0_BITS) != 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0],
					(u32)1u << source_id.bits.source_id);
			ret = 0;
		} else if (source_id.bits.source_id >= CIM_MISSION_INT_PART0 &&
				source_id.bits.source_id < (CIM_MISSION_INT_PART0 + CIM_MISSION_INT_PART1) &&
				(((u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0) ) &
				 CIM_MISSION_INT_PART1_BITS) != 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET +
					source_id.bits.index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_1],
					(u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0));
			ret = 0;
		} else if (source_id.bits.source_id >= (CIM_MISSION_INT_PART0 + CIM_MISSION_INT_PART1) &&
				source_id.bits.source_id < CIM_MISSION_INT_PART0 +
				CIM_MISSION_INT_PART1 + CIM_MISSION_INT_PART2 &&
				(((u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0 - CIM_MISSION_INT_PART1)) &
				 CIM_MISSION_INT_PART2_BITS) != 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET +
					source_id.bits.index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0],
					(u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0 - CIM_MISSION_INT_PART1));
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x\n", __func__, *err_source_id);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id < CIM_MISSION_INT_PART0 &&
				(((u32)1u << source_id.bits.source_id) & CIM_MISSION_INT_PART0_BITS) != 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_0],
					(u32)1u << source_id.bits.source_id);
			ret = 0;
		} else if (source_id.bits.source_id >= CIM_MISSION_INT_PART0 &&
				source_id.bits.source_id < (CIM_MISSION_INT_PART0 + CIM_MISSION_INT_PART1) &&
				(((u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0)) &
				 CIM_MISSION_INT_PART1_BITS) != 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET +
					source_id.bits.index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_1],
					(u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0));
			ret = 0;
		} else if (source_id.bits.source_id >= (CIM_MISSION_INT_PART0 + CIM_MISSION_INT_PART1) &&
				source_id.bits.source_id < CIM_MISSION_INT_PART0 +
				CIM_MISSION_INT_PART1 + CIM_MISSION_INT_PART2 &&
				(((u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0 - CIM_MISSION_INT_PART1)) &
				 CIM_MISSION_INT_PART2_BITS) != 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET +
					source_id.bits.index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_0],
					(u32)1u << (source_id.bits.source_id - CIM_MISSION_INT_PART0 - CIM_MISSION_INT_PART1));
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x\n", __func__, *err_source_id);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	if ((source_id.err_source_id & 0x1u) != 0u)
		*event_id = (u16)EventId_ParityErr;
	else
		*event_id = (u16)EventId_DataErr;

	vio_dbg("%s done op %d ret %d \n", __func__, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi stl parity error process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_ipi_mission_int_process(struct j6_cim_dev *cim, u16 err_code,
		u16 *err_source_id, u16 *event_id, enum cim_stl_op_e op)
{
	u8 ipi_index = 0, i;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_IPI_MISSION_INT_BITS))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_IPI_MISSION_INT_BITS;
			for (i = 0; i < CIM_STL_REG_BIT_WIDTH; i++) {
				if (((u32)1u << i) & status) {
					source_id.bits.index = ipi_index;
					source_id.bits.source_id = i;
					*err_source_id = source_id.err_source_id;
					ret = 0;
					cim_stl_set_drop_flag(cim, (u32)1u << ipi_index);
				}
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (((u32)1u << source_id.bits.source_id) & CIM_IPI_MISSION_INT_BITS) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET +
					source_id.bits.index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0],
					(u32)1u << source_id.bits.source_id);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d\n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (((u32)1u << source_id.bits.source_id) & CIM_IPI_MISSION_INT_BITS) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET +
					source_id.bits.index * IPI_REG_SIZE + CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_0],
					(u32)1u << source_id.bits.source_id);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d\n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	if (source_id.err_source_id & 0x1u)
		*event_id = (u16)EventId_ParityErr;
	else
		*event_id = (u16)EventId_DataErr;

	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl common parity error process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_common_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op, u32 reg_offset, u32 stl_reg_offset)
{
	u8 ipi_index = 0;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					reg_offset + stl_reg_offset,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_STL_PARITY_ERR_BIT))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_STL_PARITY_ERR_BIT;
			if (status & CIM_STL_PARITY_ERR_BIT) {
				source_id.bits.index = ipi_index;
				*err_source_id = source_id.err_source_id;
				ret = 0;
				cim_stl_set_drop_flag(cim, (u32)1u << ipi_index);
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					reg_offset + stl_reg_offset,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0], CIM_STL_PARITY_ERR_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					reg_offset + stl_reg_offset,
					&cim_stl_regs[CIM_MISSION_INT_SET_0], CIM_STL_PARITY_ERR_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_ParityErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl common dcls process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[in] dcls_bit: dcls bits
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_common_dcls_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op, u32 dcls_bit)
{
	u8 ipi_index = 0;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & dcls_bit))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= dcls_bit;
			if (status & dcls_bit) {
				source_id.bits.index = ipi_index;
				*err_source_id = source_id.err_source_id;
				ret = 0;
				cim_stl_set_drop_flag(cim, (u32)1u << ipi_index);
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0], dcls_bit);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_0], dcls_bit);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_LockstepErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM stl common mem crc process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[in] mem_crc_bit: mem crc bits
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_common_mem_crc_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op, u32 mem_crc_bit)
{
	u8 ipi_index = 0;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & mem_crc_bit))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= mem_crc_bit;
			if (status & mem_crc_bit) {
				source_id.bits.index = ipi_index;
				*err_source_id = source_id.err_source_id;
				ret = 0;
				cim_stl_set_drop_flag(cim, (u32)1u << ipi_index);
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0], mem_crc_bit);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_0], mem_crc_bit);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_DataErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM timestamp process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_timestamp_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op)
{
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		status = vio_hw_get_reg(cim->base_reg + CIM_STL_OFFSET,
				&cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
		if (status != (status & CIM_TIMESTAMP_MISSION_INT_BIT))
			vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
		status &= CIM_TIMESTAMP_MISSION_INT_BIT;
		if (status & CIM_TIMESTAMP_MISSION_INT_BIT) {
			*err_source_id = source_id.err_source_id;
			ret = 0;
			cim_stl_set_drop_flag(cim, CIM_IPIS_DROP);
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0], CIM_TIMESTAMP_MISSION_INT_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_SET_0],
					CIM_TIMESTAMP_MISSION_INT_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_ParityErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM data stuck process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_data_stuck_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op)
{
	u16 ipi_index = 0, i;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_IPI_DATA_STUCK_BITS))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_IPI_DATA_STUCK_BITS;
			for (i = 0; i < CIM_STL_REG_BIT_WIDTH; i++) {
				if (((u32)1u << i) & status) {
					source_id.bits.index = ipi_index;
					source_id.bits.source_id = i - CIM_IPI_DATA_STUCK_FIRST_BIT;
					*err_source_id = source_id.err_source_id;
					ret = 0;
				}
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (((u32)1u << (source_id.bits.source_id + CIM_IPI_DATA_STUCK_FIRST_BIT)) & CIM_IPI_DATA_STUCK_BITS) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0],
					(u32)1u << (source_id.bits.source_id + CIM_IPI_DATA_STUCK_FIRST_BIT));
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (((u32)1u << (source_id.bits.source_id + CIM_IPI_DATA_STUCK_FIRST_BIT)) & CIM_IPI_DATA_STUCK_BITS) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_SET_0],
					(u32)1u << (source_id.bits.source_id + CIM_IPI_DATA_STUCK_FIRST_BIT));
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d bit0~5 need 0\n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_TimeoutErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi regparity process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_ipi_regparity_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op)
{
	u8 ipi_index = 0;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_IPI_REGPARITY_BIT))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_IPI_REGPARITY_BIT;
			if (status & CIM_IPI_REGPARITY_BIT) {
				source_id.bits.index = ipi_index;
				*err_source_id = source_id.err_source_id;
				ret = 0;
				cim_stl_set_drop_flag(cim, (u32)1u << ipi_index);
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0],
					CIM_IPI_REGPARITY_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_SET_0],
					CIM_IPI_REGPARITY_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_ParityErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi input parity process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_ipi_input_parity_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op)
{
	u8 ipi_index = 0;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_IPI_INPUT_PARITY_BIT))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_IPI_INPUT_PARITY_BIT;
			if (status & CIM_IPI_INPUT_PARITY_BIT) {
				source_id.bits.index = ipi_index;
				*err_source_id = source_id.err_source_id;
				ret = 0;
				cim_stl_set_drop_flag(cim, (u32)1u << ipi_index);
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0],
					CIM_IPI_INPUT_PARITY_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_SET_0],
					CIM_IPI_INPUT_PARITY_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}

	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_ParityErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi height error process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_ipi_height_err_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op)
{
	u8 ipi_index = 0;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_1]);
			if (status != (status & CIM_IPI_HEIGHT_ERR_BIT))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_IPI_HEIGHT_ERR_BIT;
			if (status & CIM_IPI_HEIGHT_ERR_BIT) {
				source_id.bits.index = ipi_index;
				source_id.bits.source_id = 0;
				*err_source_id = source_id.err_source_id;
				ret = 0;
			}

			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					EMB_OFFSET + CIM_EMB_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_EMB_HEIGHT_ERR_BIT))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_EMB_HEIGHT_ERR_BIT;
			if (status & CIM_EMB_HEIGHT_ERR_BIT) {
				source_id.bits.index = ipi_index;
				source_id.bits.source_id = 1;
				*err_source_id = source_id.err_source_id;
				ret = 0;
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_1],
					CIM_IPI_HEIGHT_ERR_BIT);
			ret = 0;
		} else if (source_id.bits.source_id == 1u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					EMB_OFFSET + CIM_EMB_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0], CIM_EMB_HEIGHT_ERR_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_SET_1],
					CIM_IPI_HEIGHT_ERR_BIT);
			ret = 0;
		} else if (source_id.bits.source_id == 1u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					EMB_OFFSET + CIM_EMB_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_0], CIM_EMB_HEIGHT_ERR_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_DataErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM ipi width error process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_ipi_width_err_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op)
{
	u8 ipi_index = 0;
	u32 status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;

	if (op == CIM_STL_CHECK) {
		for (ipi_index = 0; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_1]);
			if (status != (status & CIM_IPI_WIDTH_ERR_BIT))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_IPI_WIDTH_ERR_BIT;
			if (status & CIM_IPI_WIDTH_ERR_BIT) {
				source_id.bits.index = ipi_index;
				source_id.bits.source_id = 0;
				*err_source_id = source_id.err_source_id;
				ret = 0;
			}

			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			status = vio_hw_get_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					EMB_OFFSET + CIM_EMB_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
			if (status != (status & CIM_EMB_WIDTH_ERR_BIT))
				vio_warn("%s unexpected bits 0x%x e_code %d\n", __func__, status, err_code);
			status &= CIM_EMB_WIDTH_ERR_BIT;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + ipi_index * IPI_REG_SIZE +
					EMB_OFFSET + CIM_EMB_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0], status);
			if (status & CIM_EMB_WIDTH_ERR_BIT) {
				source_id.bits.index = ipi_index;
				source_id.bits.source_id = 1;
				*err_source_id = source_id.err_source_id;
				ret = 0;
			}
		}
	} else if (op == CIM_STL_CLEAR) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_1],
					CIM_IPI_WIDTH_ERR_BIT);
			ret = 0;
		} else if (source_id.bits.source_id == 1u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					EMB_OFFSET + CIM_EMB_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_STATUS_0], CIM_EMB_WIDTH_ERR_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else if (op == CIM_STL_INJECT) {
		source_id.err_source_id = *err_source_id;
		if (source_id.bits.source_id == 0u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					CIM_IPI_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_SET_1],
					CIM_IPI_WIDTH_ERR_BIT);
			ret = 0;
		} else if (source_id.bits.source_id == 1u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + IPI0_REG_OFFSET + source_id.bits.index * IPI_REG_SIZE +
					EMB_OFFSET + CIM_EMB_STL_OFFSET,
					&cim_stl_regs[CIM_MISSION_INT_SET_0], CIM_EMB_WIDTH_ERR_BIT);
			ret = 0;
		} else {
			ret = -UNSUPPORT_SOURCE_ID;
			vio_err("%s unsupport err_source_id 0x%x e_code %d \n",
					__func__, *err_source_id, err_code);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_DataErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief CIM fifo dma process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[in] dma: dma channel num
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_fifo_dma_mission_int_process(struct j6_cim_dev *cim, u16 err_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op, u8 dma)
{
	u16 i;
	u8 ipi_index;
	u32 dma_ipi_map[CIM_IPI_MAX_NUM] = {0x111u, 0x222u, 0x444u, 0x888u};
	u32 status, tmp_status;
	union cim_stl_source_id_u source_id = {0};
	s32 ret = -EFAULT;
	u32 drop_flag = 0;

	if (op == CIM_STL_CHECK) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		status = vio_hw_get_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
				CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_0]);
		if (status != (status & CIM_FIFO_DMA_ERR_PART0_BITS))
			vio_warn("%s unexpected status0 bits 0x%x e_code %d\n", __func__, status, err_code);
		status &= CIM_FIFO_DMA_ERR_PART0_BITS;
		if (status & CIM_FIFO_DMA_ERR_PART0_BITS) {
			for (i = 0; i < CIM_FIFO_DMA_ERR_PART0; i++) {
				if (((u32)1u << i) & status) {
					source_id.bits.source_id = i;
					*err_source_id = source_id.err_source_id;
					ret = 0;
					drop_flag |= CIM_IPIS_DROP;
				}
			}
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		status = vio_hw_get_reg(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0]);
		if (status != (status & ((u32)CIM_FIFO_DMA_RW_ERR_BITS << (dma * CIM_FIFO_DMA01_OFFSET))))
			vio_warn("%s unexpected cim_stl bits 0x%x e_code %d\n", __func__, status, err_code);
		status &= ((u32)CIM_FIFO_DMA_RW_ERR_BITS << (dma * CIM_FIFO_DMA01_OFFSET));
		if (status & ((u32)CIM_FIFO_DMA_WRITE_ERR_BIT << (dma * CIM_FIFO_DMA01_OFFSET))) {
			*err_source_id = CIM_FIFO_DMA_ERR_PART0;
			ret = 0;
			drop_flag |= CIM_IPIS_DROP;
		}
		if (status & ((u32)CIM_FIFO_DMA_READ_ERR_BIT << (dma * CIM_FIFO_DMA01_OFFSET))) {
			*err_source_id = CIM_FIFO_DMA_ERR_PART0 + 1u;
			ret = 0;
			drop_flag |= CIM_IPIS_DROP;
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		status = vio_hw_get_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
				CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_1]);
		if (status != (status & CIM_FIFO_DMA_ERR_PART1_BITS))
			vio_warn("%s unexpected status1 bits 0x%x e_code %d\n", __func__, status, err_code);
		status &= CIM_FIFO_DMA_ERR_PART1_BITS;
		for (i = 0; i < CIM_STL_REG_BIT_WIDTH; i++) {
			if (((u32)1u << i) & status) {
				*err_source_id = i + CIM_STL_REG_BIT_WIDTH;
				ret = 0;
				tmp_status = (status & FIFO_WCH_BITS) << (FIFO_WCH_NUM * dma);
				for (ipi_index = 0u; ipi_index < CIM_IPI_MAX_NUM; ipi_index++) {
					if ((tmp_status & dma_ipi_map[ipi_index]) != 0u)
						drop_flag |= (u32) 1u << ipi_index;
				}
			}
		}

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		status = vio_hw_get_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
				CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_2]);
		if (status != (status & CIM_FIFO_DMA_ERR_PART2_BITS))
			vio_warn("%s unexpected status1 bits 0x%x e_code %d\n", __func__, status, err_code);
		status &= CIM_FIFO_DMA_ERR_PART2_BITS;
		for (i = 0; i < CIM_STL_REG_BIT_WIDTH; i++) {
			if (((u32)1u << i) & status) {
				*err_source_id = i + CIM_STL_REG_BIT_WIDTH * 2u;
				ret = 0;
			}
		}
		cim_stl_set_drop_flag(cim, drop_flag);
	} else if (op == CIM_STL_CLEAR) {
		if (*err_source_id < CIM_FIFO_DMA_ERR_PART0) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
					CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_0],
					(u32)1u << *err_source_id);
			ret = 0;
		} else if (*err_source_id >= CIM_FIFO_DMA_ERR_PART0 && *err_source_id < (CIM_FIFO_DMA_ERR_PART0 + 2u)) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_STATUS_0],
					((u32)CIM_FIFO_DMA_WRITE_ERR_BIT << (*err_source_id - CIM_FIFO_DMA_ERR_PART0))
					<< dma * CIM_FIFO_DMA01_OFFSET);
			ret = 0;
		} else if (*err_source_id >= CIM_STL_REG_BIT_WIDTH && *err_source_id < CIM_STL_REG_BIT_WIDTH * 2u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
					CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_1],
					(u32)1u << (*err_source_id - CIM_STL_REG_BIT_WIDTH));
			ret = 0;
		} else if (*err_source_id >= CIM_STL_REG_BIT_WIDTH * 2u && *err_source_id < CIM_STL_REG_BIT_WIDTH * 3u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
					CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_STATUS_2],
					(u32)1u << (*err_source_id - CIM_STL_REG_BIT_WIDTH * 2u));
			ret = 0;
		} else {
			vio_dbg("%s unsupport err_source_id 0x%x\n", __func__, *err_source_id);
		}
	} else if (op == CIM_STL_INJECT) {
		if (*err_source_id < CIM_FIFO_DMA_ERR_PART0) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
					CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_SET_0],
					(u32)1u << *err_source_id);
			ret = 0;
		} else if (*err_source_id >= CIM_FIFO_DMA_ERR_PART0 && *err_source_id < (CIM_FIFO_DMA_ERR_PART0 + 2u)) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_MISSION_INT_SET_0],
					((u32)CIM_FIFO_DMA_WRITE_ERR_BIT << (*err_source_id - CIM_FIFO_DMA_ERR_PART0))
					<< dma * CIM_FIFO_DMA01_OFFSET);
			ret = 0;
		} else if (*err_source_id >= CIM_STL_REG_BIT_WIDTH && *err_source_id < CIM_STL_REG_BIT_WIDTH * 2u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
					CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_SET_1],
					(u32)1u << (*err_source_id - CIM_STL_REG_BIT_WIDTH));
			ret = 0;
		} else if (*err_source_id >= CIM_STL_REG_BIT_WIDTH * 2u && *err_source_id < CIM_STL_REG_BIT_WIDTH * 3u) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
			vio_hw_set_reg(cim->base_reg + FIFO_DMA0_REG_OFFSET + dma * FIFO_DMA_REG_SIZE +
					CIM_FIFO_DMA_CMN_STL_OFFSET, &cim_fifo_stl_regs[CIM_MISSION_INT_SET_2],
					(u32)1u << (*err_source_id - CIM_STL_REG_BIT_WIDTH * 2u));
			ret = 0;
		} else {
			vio_dbg("%s unsupport err_source_id 0x%x\n", __func__, *err_source_id);
		}
	} else {
		vio_err("%s unsupport op %d\n", __func__, op);
	}

	*event_id = (u16)EventId_DataErr;
	vio_dbg("%s done e_code %d op %d ret %d \n", __func__, err_code, op, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl process handler
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] cim: cim device struct
 * @param[in] err_code: error code
 * @param[in] op: operation type
 * @param[out] err_source_id: error source id
 * @param[out] event_id: event id
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_stl_process(struct j6_cim_dev *cim, u16 error_code, u16 *err_source_id,
		u16 *event_id, enum cim_stl_op_e op)
{
	s32 ret;
	u16 err_code;

	if (cim->hw_id == CPEL_CIM) {
		err_code = error_code + CPEL_ERR_CODE_DIF;
	} else {
		err_code = error_code;
	}

	switch (err_code) {
		case CIM_MISSION_INT:
			ret = cim_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case CIM_IPI_MISSION_INT:
			ret = cim_ipi_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case ISP_ROI_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					ISP_ROI_OFFSET, CIM_ISP_ROI_STL_OFFSET);
			break;
		case ROI_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					ROI_OFFSET, CIM_ROI_STL_OFFSET);
			break;
		case EMB_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					EMB_OFFSET, CIM_EMB_STL_OFFSET);
			break;
		case DEC_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					DEC_OFFSET, CIM_DEC_STL_OFFSET);
			break;
		case DPC_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					DPC_OFFSET, CIM_DPC_STL_OFFSET);
			break;
		case RGBIR_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					RGBIR_OFFSET, CIM_RGBIR_STL_OFFSET);
			break;
		case RAWS_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					RAWS_OFFSET, CIM_RAWS_STL_OFFSET);
			break;
		case CPD_MISSION_INT:
			ret = cim_common_mission_int_process(cim, err_code, err_source_id, event_id, op,
					CPD_OFFSET, CIM_CPD_STL_OFFSET);
			break;
		case CPD_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_CPD_DCLS_BIT);
			break;
		case DEC_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_DEC_DCLS_BIT);
			break;
		case RAWS_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_RAWS_DCLS_BIT);
			break;
		case RGBIR_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_RGBIR_DCLS_BIT);
			break;
		case DPC_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_DPC_DCLS_BIT);
			break;
		case EMB_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_EMB_DCLS_BIT);
			break;
		case ISP_ROI_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_ISP_ROI_DCLS_BIT);
			break;
		case ROI_DCLS_MISSION_INT:
			ret = cim_common_dcls_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_ROI_DCLS_BIT);
			break;
		case RAWS_MEM_CRC_MISSION_INT:
			ret = cim_common_mem_crc_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_RAWS_MEM_CRC_BIT);
			break;
		case RGBIR_MEM_CRC_MISSION_INT:
			ret = cim_common_mem_crc_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_RGBIR_MEM_CRC_BIT);
			break;
		case IPI_MEM_CRC_MISSION_INT:
			ret = cim_common_mem_crc_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_IPI_MEM_CRC_BIT);
			break;
		case DPC_MEM_CRC_MISSION_INT:
			ret = cim_common_mem_crc_mission_int_process(cim, err_code, err_source_id,
					event_id, op, CIM_DPC_MEM_CRC_BIT);
			break;
		case CIM_TIMESTAMP_PARITY_MISSION_INT:
			ret = cim_timestamp_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case CIM_IPI_DATA_STUCK_MISSION_INT:
			ret = cim_data_stuck_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case CIM_IPI_REGPARITY_MISSION_INT:
			ret = cim_ipi_regparity_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case CIM_IPI_INPUT_PARITY_MISSION_INT:
			ret = cim_ipi_input_parity_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case CIM_IPI_HERR_MISSION_INT:
			ret = cim_ipi_height_err_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case CIM_IPI_WERR_MISSION_INT:
			ret = cim_ipi_width_err_mission_int_process(cim, err_code, err_source_id, event_id, op);
			break;
		case CIM_FIFO_DMA_0_MISSION_INT:
			ret = cim_fifo_dma_mission_int_process(cim, err_code, err_source_id, event_id, op, 0);
			break;
		case CIM_FIFO_DMA_1_MISSION_INT:
			ret = cim_fifo_dma_mission_int_process(cim, err_code, err_source_id, event_id, op, 1);
			break;
		default:
			ret = -UNSUPPORT_ERR_CODE;
			vio_err("unsupport error code %d \n", error_code);
			break;
	}

	vio_dbg("%s done cim hw_id %d e_code %d op %d err_source_id 0x%x ret %d \n",
			__func__, cim->hw_id, error_code, op, *err_source_id, ret);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl handler callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_stl_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct j6_cim_dev *cim = NULL;
	u16 err_source_id = 0, err_source_id_check = 0xff;
	struct fchm_info info = {0};
	s32 ret = 0;
	u16 event_id = 0u;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);

	ret = cim_stl_process(cim, info.fchm_err_code, &err_source_id, &event_id, CIM_STL_CHECK);
	payload[0] = (u8)err_source_id;

	if (ret == UNSUPPORT_ERR_CODE || ret == UNSUPPORT_SOURCE_ID) {
		(void)diag_send_event_hardware(cim_stl_get_module_id(cim->hw_id),
				(u16)EventId_CheckErr, (u8)NCF_LEVEL, (u8)EventStaFail, &info);
		return -1;
	}

	if (ret != 0) {
		vio_err("%s int mis info cim%d fchm_id%d err_code%d\n", __func__,
				cim->hw_id, info.fchm_id, info.fchm_err_code);
		(void)diag_send_event_hardware_payload(cim_stl_get_module_id(cim->hw_id),
			event_id, (u8)NCF_LEVEL, (u8)EventStaFail, &info, payload);
		return -1;
	}

	ret = diag_send_event_hardware_payload(cim_stl_get_module_id(cim->hw_id),
			event_id, (u8)NCF_LEVEL, (u8)EventStaFail, &info, payload);
	if (ret != 0) {
		vio_err("%s diag_send_event_hardware fail\n", __func__);
	}

	cim_stl_process(cim, info.fchm_err_code, &err_source_id, &event_id, CIM_STL_CLEAR);

	cim_stl_process(cim, info.fchm_err_code, &err_source_id_check, &event_id, CIM_STL_CHECK);
	if (err_source_id == err_source_id_check) {
		vio_err("%s clear fail cim%d fchm_id%d err_code%d "
			"err_source_id: 0x%x after check: 0x%x\n", __func__,
				cim->hw_id, info.fchm_id, info.fchm_err_code,
				err_source_id, err_source_id_check);
		return CLEAR_FUSA_FAIL;
	}

	ret = diag_send_event_hardware_payload(cim_stl_get_module_id(cim->hw_id),
			event_id, (u8)NCF_LEVEL, (u8)EventStaSuccess, &info, payload);

	vio_info("%s: done hw_id %d\n", __func__, cim->hw_id);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl inject callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct j6_cim_dev *cim = NULL;
	u16 err_source_id;
	u16 fchm_err_code;
	s32 ret = 0;
	u16 event_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	err_source_id = cb_info->err_source_id;
	fchm_err_code = cb_info->fchm_err.fchm_err_code;

	vio_info("%s: begin hw_id %d\n", __func__, cim->hw_id);

	cim_stl_enable(cim);
	cim_ipi_stl_enable_all(cim, 1u);
	ret = cim_stl_process(cim, fchm_err_code, &err_source_id, &event_id, CIM_STL_INJECT);
#ifdef __linux__
	osal_msleep(2);
#else
	osal_msleep(20);
#endif
	cim_ipi_stl_enable_all(cim, 0u);
	cim_stl_disable(cim);

	vio_info("%s: done hw_id %d\n", __func__, cim->hw_id);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl selfcheck callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 cim_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct j6_cim_dev *cim = NULL;
	struct cim_capacity *cim_cap = NULL;
	u16 err_source_id = 0;
	s32 ret = 0;
	u16 event_id, i, err_code;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	cim_cap = &cim->cim_cap;

	vio_info("%s: start\n", __func__);
	cim_stl_enable(cim);
	cim_ipi_stl_enable_all(cim, 1u);
	for (i = CIM_MISSION_INT; i <= CIM_FIFO_DMA_1_MISSION_INT; i++) {
		if ((i == DPC_MISSION_INT || i == DPC_DCLS_MISSION_INT || i == DPC_MEM_CRC_MISSION_INT)
				&& cim_cap->dpc_support[0] == 0u)
			continue;
		if ((i == RGBIR_MISSION_INT || i == RGBIR_DCLS_MISSION_INT || i == RGBIR_MEM_CRC_MISSION_INT)
				&& cim_cap->rgbir_support[0] == 0u)
			continue;

		if (cim->hw_id == CPEL_CIM)
			err_code = i - CPEL_ERR_CODE_DIF;
		else
			err_code = i;

		vio_selfcheck_init(&cim->stl, err_code);
		ret = cim_stl_process(cim, err_code, &err_source_id, &event_id, CIM_STL_INJECT);
		if (ret != 0) {
			vio_err("%s inject e_code %d fail\n", __func__, err_code);
		}

		ret = vio_selfcheck_wait(&cim->stl, err_code);
		if (ret < 0)
			vio_err("%s: ecode %d selfcheck failed\n", __func__, err_code);
	}
#ifdef __linux__
	osal_msleep(5);
#else
	osal_msleep(100);
#endif
	cim_ipi_stl_enable_all(cim, 0u);
	cim_stl_disable(cim);
	vio_info("%s: done\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl clear callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 cim_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct j6_cim_dev *cim = NULL;
	u16 err_source_id = 0;
	struct fchm_info info = {0};
	s32 ret = 0;
	u16 event_id = 0u;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
	err_source_id = cb_info->err_source_id;

	ret = cim_stl_process(cim, info.fchm_err_code, &err_source_id, &event_id, CIM_STL_CHECK);
	if (ret == UNSUPPORT_ERR_CODE || ret == UNSUPPORT_SOURCE_ID) {
		(void)diag_send_event_hardware(cim_stl_get_module_id(cim->hw_id),
				(u16)EventId_CheckErr, (u8)NCF_LEVEL, (u8)EventStaFail, &info);
		return -1;
	}

	if (ret != 0) {
		vio_err("%s int mis info cim%d fchm_id%d err_code%d\n", __func__,
				cim->hw_id, info.fchm_id, info.fchm_err_code);
		diag_send_event_hardware(cim_stl_get_module_id(cim->hw_id),
				event_id, (u8)NCF_LEVEL, (u8)EventStaFail, &info);
		return -1;
	}

	cim_stl_process(cim, info.fchm_err_code, &err_source_id, &event_id, CIM_STL_CLEAR);

	ret = cim_stl_process(cim, info.fchm_err_code, &err_source_id, &event_id, CIM_STL_CHECK);
	if (ret == 0) {
		vio_err("%s clear fail cim%d fchm_id%d err_code%d\n", __func__,
				cim->hw_id, info.fchm_id, info.fchm_err_code);
		return CLEAR_FUSA_FAIL;
	}

	vio_selfcheck_complete(&cim->stl, info.fchm_err_code);
	vio_info("%s: cim%d ecode %d done\n", __func__, cim->hw_id, info.fchm_err_code);

	return 0;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl periodic check callback function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] dev: device struct
 * @param[in] cb_info: callback info
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct j6_cim_dev *cim = NULL;
	u32 value;
	s32 ret = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	cim = (struct j6_cim_dev *)dev;
	osal_mutex_lock(&cim->mlock);
	if (osal_atomic_read(&cim->open_cnt) > 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
		value = vio_hw_get_reg(cim->base_reg + CIM_STL_OFFSET, &cim_stl_regs[CIM_PASSWORD]);
		if (value != CIM_STL_DEF_PASSWD) {
			vio_err("cim%d %s fail\n", cim->hw_id, __func__);
			ret = -EFAULT;
		}
	}
	osal_mutex_unlock(&cim->mlock);

	vio_dbg("%s: done\n", __func__);
	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl ops init function
 * @retval None
 * @param[in] vstl: vio stl callback function
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_ops_init(struct vio_stl *vstl)
{
	osal_atomic_set(&vstl->stl_enable, 0);
	vstl->stl_ops.stl_enable = cim_stl_enable;
	vstl->stl_ops.stl_disable = cim_stl_disable;
	vstl->stl_ops.stl_enable_with_index = cim_ipi_stl_enable;
	vstl->stl_ops.stl_disable_with_index = cim_ipi_stl_disable;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl ops deinit function
 * @retval None
 * @param[in] vstl: vio stl callback function
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static void cim_stl_ops_deinit(struct vio_stl *vstl)
{
	vstl->stl_ops.stl_enable = NULL;
	vstl->stl_ops.stl_disable = NULL;
	vstl->stl_ops.stl_enable_with_index = NULL;
	vstl->stl_ops.stl_disable_with_index = NULL;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl register function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] hw_id: hardware id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 cim_stl_register(u32 hw_id)
{
	s32 ret = 0;
	struct diag_fusa_register diag_info = {0};
	struct j6_cim_dev *cim = NULL;

	cim = cim_get_dev(hw_id);
	if (cim != NULL) {
		diag_info.module_id = cim_stl_get_module_id(cim->hw_id);
		diag_info.fusa_handler_cb = cim_stl_handler_cb;
		diag_info.inject_cb = cim_stl_inject_cb;
		diag_info.selfcheck_cb = cim_stl_selfcheck_cb;
		diag_info.clear_cb = cim_stl_clear_cb;
		diag_info.periodic_check_cb = cim_stl_periodic_check_cb;
		diag_info.data = (void *)cim;

		(void)diag_set_stl_location(diag_info.module_id, (s8)KERNEL_SPACE_STL);
		ret = diag_fusa_func_register(&diag_info);
		if (ret < 0) {
			vio_err("%s: diag_fusa_func_register fail, ret(%d)\n", __func__, ret);
			return -EFAULT;
		}

		cim_stl_ops_init(&cim->stl);
		vio_info("%s: cim%d done\n", __func__, cim->hw_id);
	}

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl unregister function
 * @retval None
 * @param[in] hw_id: hardware id
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void cim_stl_unregister(u32 hw_id)
{
	struct j6_cim_dev *cim = NULL;

	cim = cim_get_dev(hw_id);
	if (cim != NULL) {
		diag_fusa_func_unregister(cim_stl_get_module_id(cim->hw_id));
		cim_stl_ops_deinit(&cim->stl);
		vio_info("%s: cim%d done\n", __func__, cim->hw_id);
	}
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl init function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int __init hobot_cim_stl_init(void)
{
	s32 ret = 0;
	u32 i, j;

	for (i = 0; i < CIM_MAX_HW_ID; i++) {
		ret = cim_stl_register(i);
		if (ret < 0) {
			for (j = 0u; j < i; j++)
				cim_stl_unregister(j);
			vio_err("%s: failed(%d)\n", __func__, ret);
			break;
		}
	}
	vio_info("%s: done\n", __func__);

	return ret;
}

/**
 * @NO{S10E04C02}
 * @ASIL{B}
 * @brief cim stl init function
 * @retval None
 * @param[in] None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void __exit hobot_cim_stl_exit(void)
{
	u32 i;

	for (i = 0; i < CIM_MAX_HW_ID; i++)
		cim_stl_unregister(i);

	vio_info("%s: done\n", __func__);
}
#ifdef __linux__
module_init(hobot_cim_stl_init);
module_exit(hobot_cim_stl_exit);

MODULE_AUTHOR("He Zhenjian<zhenjian.he@horizon.cc>");
MODULE_DESCRIPTION("CIM STL driver");
MODULE_LICENSE("GPL v2");
#endif
