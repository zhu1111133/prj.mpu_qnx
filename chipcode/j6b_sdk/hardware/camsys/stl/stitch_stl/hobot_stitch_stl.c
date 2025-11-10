/**
 * @file: hobot_stitch_stl.c
 * @
 * @NO{S09E04C04}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S09E04C04-00004, SYSSW-SSR-S09E04C04-00006, SYSSW-SSR-S09E04C04-00014}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#define pr_fmt(fmt) "[stitch-stl]: " fmt
#ifdef __linux__
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/of_device.h>
#else
#include "hobot_diag.h"
#endif
#include "hobot_stitch_stl.h"


#ifdef pr_fmt
#undef pr_fmt
#define pr_fmt(fmt) "STH STL: " fmt
#endif

#define MAX_ERR_INDEX 5u
#define PASSWD 0x95F2D303
#define DEFAULT_PASSWD_KEY (0x0badbeefu)
#define FUSA_ENABLE_VAL 0x200D

static const struct vio_reg_def sth_stl_regs[NUM_OF_STH_STL_REG] = {
	{"STH_DEBUG", 						0x003c, RO},
	{"STH_PASSWORD", 					0x0300, FUSA_RW},
	{"STH_FUSA_CTRL",					0x0304, FUSA_RW},

	{"STH_INT_MISSION0_MASK",			0x0308, FUSA_RW},
	{"STH_INT_MISSION0_SET", 			0x030C, FUSA_WO},
	{"STH_INT_MISSION0_STATUS", 		0x0310, FUSA_W1C},

	{"STH_INT_MISSION1_MASK",			0x0314, FUSA_RW},
	{"STH_INT_MISSION1_SET",			0x0318, FUSA_WO},
	{"STH_INT_MISSION1_STATUS", 		0x031C, FUSA_W1C},

	{"STH_INT_MISSION2_MASK",			0x0320, FUSA_RW},
	{"STH_INT_MISSION2_SET",			0x0324, FUSA_WO},
	{"STH_INT_MISSION2_STATUS", 		0x0328, FUSA_W1C},

};


static const struct vio_field_def sth_stl_fields[NUM_OF_STH_STL_FIELD] = {
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_MEM_ECC_ENCODER_PARITY_IN,  16,  9, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_MEM_FAULT_INJECTION_VALUE,  14,  2, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_MEM_FAULT_INJECTION_ENABLE, 13,  1, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_PARITY_INVERT,              12,  1, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_PARITY_FAULT_INJECTION,      8,  4, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_CRC_FAULT_INJECTION,         6,  1, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_LOCKSTEP_FAULT_INJECTION,    4,  2, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_SRAM_DEC_EN,                 3,  1, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_SRAM_ENC_EN,                 2,  1, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_FAULT_INJECTION_EN,          1,  1, 0},
	{(uint32_t)STH_FUSA_CTRL, (uint32_t)STH_PARITY_DECODER_ENABLE,       0,  1, 0},
//mission 0
	// {(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR5_TYPE_STATUS,       18,  2, 0},		//mask 掉errortype
	// {(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR4_TYPE_STATUS,       16,  2, 0},
	// {(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR3_TYPE_STATUS,       14,  2, 0},
	// {(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR2_TYPE_STATUS,       12,  2, 0},
	// {(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR1_TYPE_STATUS,       10,  2, 0},
	// {(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR0_TYPE_STATUS,        8,  2, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)SRAMECC_ERR5_SET,        7,  1, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)SRAMECC_ERR4_SET,        6,  1, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)SRAMECC_ERR3_SET,        5,  1, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)SRAMECC_ERR2_SET,        4,  1, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)SRAMECC_ERR1_SET,        3,  1, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)SRAMECC_ERR0_SET,        2,  1, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)LOCKSTEP_ERR_SET,        1,  1, 0},
	{(uint32_t)STH_INT_MISSION0_SET, (uint32_t)PARITY_ERR_SET,          0,  1, 0},

	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR5_STATUS,        7,  1, 0},
	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR4_STATUS,        6,  1, 0},
	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR3_STATUS,        5,  1, 0},
	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR2_STATUS,        4,  1, 0},
	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR1_STATUS,        3,  1, 0},
	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)SRAMECC_ERR0_STATUS,        2,  1, 0},
	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)LOCKSTEP_ERR_STATUS,        1,  1, 0},
	{(uint32_t)STH_INT_MISSION0_STATUS, (uint32_t)PARITY_ERR_STATUS,          0,  1, 0},
//mission 1
	{(uint32_t)STH_INT_MISSION1_SET, (uint32_t)SRAMECC_COR5_SET,        7,  1, 0},
	{(uint32_t)STH_INT_MISSION1_SET, (uint32_t)SRAMECC_COR4_SET,        6,  1, 0},
	{(uint32_t)STH_INT_MISSION1_SET, (uint32_t)SRAMECC_COR3_SET,        5,  1, 0},
	{(uint32_t)STH_INT_MISSION1_SET, (uint32_t)SRAMECC_COR2_SET,        4,  1, 0},
	{(uint32_t)STH_INT_MISSION1_SET, (uint32_t)SRAMECC_COR1_SET,        3,  1, 0},
	{(uint32_t)STH_INT_MISSION1_SET, (uint32_t)SRAMECC_COR0_SET,        2,  1, 0},

	{(uint32_t)STH_INT_MISSION1_STATUS, (uint32_t)SRAMECC_COR5_STATUS,        7,  1, 0},
	{(uint32_t)STH_INT_MISSION1_STATUS, (uint32_t)SRAMECC_COR4_STATUS,        6,  1, 0},
	{(uint32_t)STH_INT_MISSION1_STATUS, (uint32_t)SRAMECC_COR3_STATUS,        5,  1, 0},
	{(uint32_t)STH_INT_MISSION1_STATUS, (uint32_t)SRAMECC_COR2_STATUS,        4,  1, 0},
	{(uint32_t)STH_INT_MISSION1_STATUS, (uint32_t)SRAMECC_COR1_STATUS,        3,  1, 0},
	{(uint32_t)STH_INT_MISSION1_STATUS, (uint32_t)SRAMECC_COR0_STATUS,        2,  1, 0},
//mission 2
	{(uint32_t)STH_INT_MISSION2_SET, (uint32_t)RDMA_CRC_MISSION_SET,        1,  1, 0},
	{(uint32_t)STH_INT_MISSION2_SET, (uint32_t)WDMA_CRC_MISSION_SET,        0,  1, 0},

	{(uint32_t)STH_INT_MISSION2_STATUS, (uint32_t)RDMA_CRC_MISSION_STATUS,        1,  1, 0},
	{(uint32_t)STH_INT_MISSION2_STATUS, (uint32_t)WDMA_CRC_MISSION_STATUS,        0,  1, 0},

};

static void vio_hw_clear_field(void __iomem *base_addr,
		const struct vio_reg_def *reg,
		const struct vio_field_def *field, u32 val)
{
	u32 field_value;
	u32 mask;

	mask = ((u32)1u << field->bit_width) - 1u;

	field_value = ((val & mask) << field->bit_start);
	vio_hw_set_reg(base_addr, reg, field_value);
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief set password reg
 * @param[in] *base_addr :  stitch register base address
 * @param[in] val : target value
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_fusa_enable_pwd(void __iomem *base_reg, uint32_t val)
{
	vio_hw_set_reg(base_reg, &sth_stl_regs[STH_PASSWORD], val);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief set fusa irq mask
 * @param[in] *base_addr :  stitch register base address
 * @param[in] enable : target value
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_fusa_enable_irq(void __iomem *base_reg, uint32_t enable)
{
	if (enable == 0u) {
		vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION0_MASK], STH_MISSION0_MASK);
		vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION1_MASK], STH_MISSION1_MASK);
		vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION2_MASK], STH_MISSION2_MASK);
	} else {
		vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION0_MASK], 0);
		vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION1_MASK], 0);
		vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION2_MASK], 0);
	}
}

#ifdef __QNX__
static s32 sth_fusa_check_mask(void __iomem *base_reg)
{
	u32 val = 0;
	val |= vio_hw_get_reg(base_reg, &sth_stl_regs[STH_INT_MISSION0_MASK]);
	val |= vio_hw_get_reg(base_reg, &sth_stl_regs[STH_INT_MISSION1_MASK]);
	val |= vio_hw_get_reg(base_reg, &sth_stl_regs[STH_INT_MISSION2_MASK]);
	if (val != 0u)
		return -1;
	return 0;
}
#endif
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief ctrl fusa function
 * @param[in] *base_addr :  stitch register base address
 * @param[in] val : target value
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_fusa_config_ctrl(void __iomem *base_reg, uint32_t val)
{
		// vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
		// 					&sth_stl_fields[STH_PARITY_DECODER_ENABLE], val);
		// vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
		// 				&sth_stl_fields[STH_SRAM_ENC_EN], val);
		// vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
		// 				&sth_stl_fields[STH_SRAM_DEC_EN], val);
		// vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
		// 				&sth_stl_fields[STH_MEM_FAULT_INJECTION_ENABLE], val);
		vio_hw_set_reg(base_reg, &sth_stl_regs[STH_FUSA_CTRL], val);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief clear fusa irq status
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_clear_irq(void __iomem *base_reg)
{
	vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION0_STATUS], STH_MISSION0_MASK);
	vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION1_STATUS], STH_MISSION1_MASK);
	vio_hw_set_reg(base_reg, &sth_stl_regs[STH_INT_MISSION2_STATUS], STH_MISSION2_MASK);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief inject sram mission error
 * @param[in] *base_addr :  stitch register base address
 * @param[in] error_index :  source id
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_sram_mission_error_set(void __iomem *base_reg, uint32_t error_index) //sram mission error
{
	vio_hw_set_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_SET],
			&sth_stl_fields[(uint32_t)SRAMECC_ERR5_SET + (uint32_t)(MAX_ERR_INDEX - error_index)], 1);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief get sram mission error status
 * @param[in] *base_addr :  stitch register base address
 * @param[in] error_index :  source id
 * @retval "= 0": No error occurred
 * @retval "> 0": error occurred
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t sth_sram_mission_error_get(void __iomem *base_reg, uint32_t error_index)
{
	return vio_hw_get_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_STATUS],
			&sth_stl_fields[(uint32_t)SRAMECC_ERR5_STATUS + (uint32_t)(MAX_ERR_INDEX - error_index)]);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief clear sram mission irq status
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_sram_mission_error_clear(void __iomem *base_reg, uint32_t error_index)
{
	vio_hw_clear_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_STATUS],
			&sth_stl_fields[(uint32_t)SRAMECC_ERR5_STATUS + (uint32_t)(MAX_ERR_INDEX - error_index)], 1);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief inject sram latent error
 * @param[in] *base_addr :  stitch register base address
 * @param[in] error_index :  source id
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_sram_latent_error_set(void __iomem *base_reg, uint32_t error_index) //sram latent error
{
	vio_hw_set_field(base_reg, &sth_stl_regs[STH_INT_MISSION1_SET],
			&sth_stl_fields[(uint32_t)SRAMECC_COR5_SET + (uint32_t)(MAX_ERR_INDEX - error_index)], 1);
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief get sram latent error status
 * @param[in] *base_addr :  stitch register base address
 * @param[in] error_index :  source id
 * @retval "= 0": No error occurred
 * @retval "> 0": error occurred
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t sth_sram_latent_error_get(void __iomem *base_reg, uint32_t error_index)
{
	return vio_hw_get_field(base_reg, &sth_stl_regs[STH_INT_MISSION1_STATUS],
			&sth_stl_fields[(uint32_t)SRAMECC_COR5_STATUS + (uint32_t)(MAX_ERR_INDEX - error_index)]);
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief clear sram latent irq status
 * @param[in] *base_addr :  stitch register base address
 * @param[in] error_index :  source id
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_sram_latent_error_clear(void __iomem *base_reg, uint32_t error_index)
{
	vio_hw_clear_field(base_reg, &sth_stl_regs[STH_INT_MISSION1_STATUS],
			&sth_stl_fields[(uint32_t)SRAMECC_COR5_STATUS + (uint32_t)(MAX_ERR_INDEX - error_index)], 1);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief inject dual core error
 * @param[in] *base_addr :  stitch register base address
 * @param[in] error_index :  source id
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_dual_core_error_set(void __iomem *base_reg, uint32_t error_index)
{
	if (error_index == 0u) {
		vio_hw_set_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_SET],
				&sth_stl_fields[LOCKSTEP_ERR_SET], 1);
	} else {
		vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
						&sth_stl_fields[STH_LOCKSTEP_FAULT_INJECTION], 0x1);
	}
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief get dual core error status
 * @param[in] *base_addr :  stitch register base address
 * @retval "= 0": No error occurred
 * @retval "> 0": error occurred
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t sth_dual_core_error_get(void __iomem *base_reg)
{
	return vio_hw_get_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_STATUS],
			&sth_stl_fields[LOCKSTEP_ERR_STATUS]);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief clear dual core err irq status
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_dual_core_error_clear(void __iomem *base_reg)
{
	vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
						&sth_stl_fields[STH_LOCKSTEP_FAULT_INJECTION], 0x0);
	vio_hw_clear_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_STATUS],
			&sth_stl_fields[LOCKSTEP_ERR_STATUS], 1);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief inject parity error
 * @param[in] *base_addr :  stitch register base address
 * @param[in] error_index :  source id
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_parity_error_set(void __iomem *base_reg, uint32_t error_index)
{
	if (error_index == 0u) {
		vio_hw_set_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_SET],
				&sth_stl_fields[PARITY_ERR_SET], 1);
	} else {	//硬件产生1bit的奇偶错误
		vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
                                &sth_stl_fields[STH_PARITY_DECODER_ENABLE], 1);
		vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
				&sth_stl_fields[STH_PARITY_INVERT], 1);
	}
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief get parity error error status
 * @param[in] *base_addr :  stitch register base address
 * @retval "= 0": No error occurred
 * @retval "> 0": error occurred
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t sth_parity_error_get(void __iomem *base_reg)
{
	return vio_hw_get_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_STATUS],
				&sth_stl_fields[PARITY_ERR_STATUS]);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief clear parity err irq status
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_parity_error_clear(void __iomem *base_reg)
{
	vio_hw_set_field(base_reg, &sth_stl_regs[STH_FUSA_CTRL],
			&sth_stl_fields[STH_PARITY_DECODER_ENABLE], 0);
	vio_hw_clear_field(base_reg, &sth_stl_regs[STH_INT_MISSION0_STATUS],
			&sth_stl_fields[PARITY_ERR_STATUS], 1);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief inject wdma crc error
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_wdma_crc_error_set(void __iomem *base_reg)
{
	vio_hw_set_field(base_reg, &sth_stl_regs[STH_INT_MISSION2_SET],
			&sth_stl_fields[WDMA_CRC_MISSION_SET], 1);
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief get wdma crc error status
 * @param[in] *base_addr :  stitch register base address
 * @retval "= 0": No error occurred
 * @retval "> 0": error occurred
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t sth_wdma_crc_error_get(void __iomem *base_reg)
{
	return vio_hw_get_field(base_reg, &sth_stl_regs[STH_INT_MISSION2_STATUS],
			&sth_stl_fields[WDMA_CRC_MISSION_STATUS]);
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief clear wdma crc err irq status
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_wdma_crc_error_clear(void __iomem *base_reg)
{
	vio_hw_clear_field(base_reg, &sth_stl_regs[STH_INT_MISSION2_STATUS],
			&sth_stl_fields[WDMA_CRC_MISSION_STATUS], 1);
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief inject rdma crc error
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_rdma_crc_error_set(void __iomem *base_reg)
{
	vio_hw_set_field(base_reg, &sth_stl_regs[STH_INT_MISSION2_SET],
			&sth_stl_fields[RDMA_CRC_MISSION_SET], 1);
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief get rdma crc error status
 * @param[in] *base_addr :  stitch register base address
 * @retval "= 0": No error occurred
 * @retval "> 0": error occurred
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t sth_rdma_crc_error_get(void __iomem *base_reg)
{
	return vio_hw_get_field(base_reg, &sth_stl_regs[STH_INT_MISSION2_STATUS],
			&sth_stl_fields[RDMA_CRC_MISSION_STATUS]);
}
/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief clear rdma crc err irq status
 * @param[in] *base_addr :  stitch register base address
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_rdma_crc_error_clear(void __iomem *base_reg)
{
	vio_hw_clear_field(base_reg, &sth_stl_regs[STH_INT_MISSION2_STATUS],
			&sth_stl_fields[RDMA_CRC_MISSION_STATUS], 1);
}


/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief: enable hw fusa function
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void sth_fusa_enable(void *dev, uint32_t enable)
{
	struct hobot_stitch_stl *stl;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	stl = (struct hobot_stitch_stl *)dev;
	osal_mutex_lock(&stl->mlock);
	if (enable == 1u) {
		if (osal_atomic_inc_return(&stl->enable_cnt) == 1) {
			if (stl->ops->sth_clk_enable != NULL)
				stl->ops->sth_clk_enable(1);
			sth_fusa_enable_pwd(stl->base_reg, PASSWD);
			sth_fusa_config_ctrl(stl->base_reg, FUSA_ENABLE_VAL);
			sth_clear_irq(stl->base_reg);
			sth_fusa_enable_irq(stl->base_reg, 1u);
#ifdef __linux__
			(void)try_module_get(THIS_MODULE);
#endif
		}
	} else {
		if (osal_atomic_dec_return(&stl->enable_cnt) == 0) {
			sth_fusa_enable_irq(stl->base_reg, 0u);
			sth_fusa_config_ctrl(stl->base_reg, 0);
			sth_clear_irq(stl->base_reg);
			sth_fusa_enable_pwd(stl->base_reg, 0u);
			if (stl->ops->sth_clk_enable != NULL)
				stl->ops->sth_clk_enable(0);
#ifdef __linux__
			module_put(THIS_MODULE);
#endif
		}
	}
	osal_mutex_unlock(&stl->mlock);
	sth_stl_info("enable_cnt = %d\n", osal_atomic_read(&stl->enable_cnt));
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief: get err soure id by hw status
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint8_t get_err_soure_id(struct hobot_stitch_stl *sth_stl, uint16_t err_code){
	uint8_t err_source_id = 0;
	uint32_t i = 0;
	uint32_t val;

	if (err_code == STH_SRAM_MISSION_ERROR) {
		for (i = 0; i <= MAX_ERR_INDEX; i++) {
			val = sth_sram_mission_error_get(sth_stl->base_reg, i);
			if (val == 1u) {
				err_source_id = (uint8_t)i;
				break;
			}
		}
	}
	if (err_code == STH_SRAM_LATENT_ERROR) {
		for (i = 0; i <= MAX_ERR_INDEX; i++) {
			val = sth_sram_latent_error_get(sth_stl->base_reg, i);
			if (val == 1u) {
				err_source_id = (uint8_t)i;
				break;
			}
		}
	}

	return err_source_id;
}


/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief: check hw status
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t sth_check_status(struct hobot_stitch_stl *sth_stl, uint16_t fchm_err_code, uint8_t err_source_id)
{
	uint32_t val;

	switch (fchm_err_code) {
		case STH_SRAM_MISSION_ERROR:
			val = sth_sram_mission_error_get(sth_stl->base_reg, err_source_id);
			break;
		case STH_SRAM_LATENT_ERROR:
			val =sth_sram_latent_error_get(sth_stl->base_reg, err_source_id);
			break;
		case STH_DUAL_CORE_COMPARISION_ERROR:
			val = sth_dual_core_error_get(sth_stl->base_reg);
			break;
		case STH_WDMA_CRC_ERROR:
			val = sth_wdma_crc_error_get(sth_stl->base_reg);
			break;
		case STH_RDMA_CRC_ERROR:
			val = sth_rdma_crc_error_get(sth_stl->base_reg);
			break;
		case STH_PARITY_ERROR:
			val = sth_parity_error_get(sth_stl->base_reg);
			break;
		default:
			sth_stl_err("fchm_err_code invaild, fchm_err_code = %d\n", fchm_err_code);
			return 0;
	}
	sth_stl_dbg("fchm_err_code = %d\n", fchm_err_code);
	return val;
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief: clear hw status
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t sth_clear_status(struct hobot_stitch_stl *sth_stl, uint16_t fchm_err_code, uint8_t err_source_id)
{
	switch (fchm_err_code) {
		case STH_SRAM_MISSION_ERROR:
			sth_sram_mission_error_clear(sth_stl->base_reg, err_source_id);
			break;
		case STH_SRAM_LATENT_ERROR:
			sth_sram_latent_error_clear(sth_stl->base_reg, err_source_id);
			break;
		case STH_DUAL_CORE_COMPARISION_ERROR:
			sth_dual_core_error_clear(sth_stl->base_reg);
			break;
		case STH_WDMA_CRC_ERROR:
			sth_wdma_crc_error_clear(sth_stl->base_reg);
			break;
		case STH_RDMA_CRC_ERROR:
			sth_rdma_crc_error_clear(sth_stl->base_reg);
			break;
		case STH_PARITY_ERROR:
			sth_parity_error_clear(sth_stl->base_reg);
			break;
		default:
			sth_stl_err("fchm_err_code invaild, fchm_err_code = %d\n", fchm_err_code);
			return -1;
	}

	sth_stl_dbg("fchm_err_code = %d\n", fchm_err_code);
	if (sth_check_status(sth_stl, fchm_err_code, err_source_id) == 1u) {	//double check  if clear 失败
		return -1;
	}
	return 0;
}

/**
 * @NO{S09E04C04}
 * @ASIL{B}
 * @brief: check err info
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t err_info_check(uint16_t err_code, uint8_t err_source_id)
{
	if (err_code < STH_SRAM_MISSION_ERROR || err_code > STH_RDMA_CRC_ERROR)
		return -1;
	if (err_code == STH_SRAM_MISSION_ERROR || err_code == STH_SRAM_LATENT_ERROR) {
		if (err_source_id > MAX_ERR_INDEX) {
			return -1;
		}
	}

	if (err_code == STH_DUAL_CORE_COMPARISION_ERROR || err_code == STH_PARITY_ERROR) {
		if (err_source_id > 1u) {
			return -1;
		}
	}
	return 0;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver handle event interface
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t sth_stl_fusa_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct fchm_info info;
	int32_t ret = 0;
	struct hobot_stitch_stl *sth_stl;
	uint16_t event_id;
	uint8_t err_source_id = 0;
	uint8_t level = (uint8_t)NCF_LEVEL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl *)dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	if (osal_atomic_read(&sth_stl->enable_cnt) == 0) {
		sth_stl_err("invaild status, fchm_err_code = %d, err_source_id = %d\n", info.fchm_err_code, err_source_id);
		diag_send_event_hardware((uint16_t)ModuleId_Stitch0, (uint16_t)EventId_CheckErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &info);
		return -1;
	}
	err_source_id = get_err_soure_id(sth_stl, info.fchm_err_code);

	if (err_info_check(info.fchm_err_code, err_source_id) < 0) {	//检查入参
		sth_stl_err("invaild diag_cb_info, fchm_err_code = %d, err_source_id = %d\n", info.fchm_err_code, err_source_id);
		ret = diag_send_event_hardware((uint16_t)ModuleId_Stitch0, (uint16_t)EventId_CheckErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &info);
		return -1;
	}

	switch (info.fchm_err_code) {
		case STH_SRAM_MISSION_ERROR:
			event_id = (uint16_t)EventId_IntMisinfoErr;
			break;
		case STH_SRAM_LATENT_ERROR:
			event_id = (uint16_t)EventId_IntLatentErr;
			break;
		case STH_DUAL_CORE_COMPARISION_ERROR:
			event_id = (uint16_t)EventId_LockstepErr;
			break;
		case STH_WDMA_CRC_ERROR:
			event_id = (uint16_t)EventId_DataErr;
			break;
		case STH_RDMA_CRC_ERROR:
			event_id = (uint16_t)EventId_DataErr;
			break;
		case STH_PARITY_ERROR:
			event_id = (uint16_t)EventId_ParityErr;
			break;
		default:
			sth_stl_info("invaild fchm_err_code = %d, index = %d\n", info.fchm_err_code, err_source_id);
			break;
	}
	sth_stl_info("fchm_err_code = %d, index = %d\n", info.fchm_err_code, err_source_id);
	//检查对应错误是否被置位
	if (sth_check_status(sth_stl, info.fchm_err_code, err_source_id) == 0u) {	//中断误报，status没有被置位
		sth_stl_err("find an interrupt false alarm, fchm_err_code = %d\n", info.fchm_err_code);
		diag_send_event_hardware((uint16_t)ModuleId_Stitch0, (uint16_t)EventId_IrqErr, level, (uint8_t)EventStaFail, &info);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason  SYSSW_V_15.1_01
		goto out;
	}
	//确实产生了错误，需要先发一条EventStaFail
	ret = diag_send_event_hardware((uint16_t)ModuleId_Stitch0, event_id, level, (uint8_t)EventStaFail, &info);
	if (ret) {
		sth_stl_err("Sample stl send event fail");
	}
	ret = sth_clear_status(sth_stl, info.fchm_err_code, err_source_id);
	if (ret != 0) {
		sth_stl_err("clear status faild, fchm_err_code = %d, err_source_id = %d\n", info.fchm_err_code, err_source_id);
		ret = CLEAR_FUSA_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason  SYSSW_V_15.1_01
		goto out;
	}
	//clear success，send EventStaSuccess
	sth_stl->fusa_err = 1;
	ret = diag_send_event_hardware((uint16_t)ModuleId_Stitch0, event_id, level, (uint8_t)EventStaSuccess, &info);

out:
	return ret;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver inject test interface
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t sth_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	uint16_t fchm_err_code;
	uint16_t err_source_id;
	struct hobot_stitch_stl *sth_stl;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl *)dev;
	fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	err_source_id = cb_info->err_source_id;

	if (err_info_check(fchm_err_code, (uint8_t)err_source_id) < 0) {
		sth_stl_err("invaild diag_cb_info, fchm_err_code = %d, err_source_id = %d\n", fchm_err_code, err_source_id);
		return -1;
	}
	sth_stl_info("fchm_err_code = %d, err_source_id = %d\n", fchm_err_code, err_source_id);
	sth_fusa_enable(sth_stl, 1);
	switch (fchm_err_code) {
		case STH_SRAM_MISSION_ERROR:
			sth_sram_mission_error_set(sth_stl->base_reg, err_source_id);
			break;
		case STH_SRAM_LATENT_ERROR:
			sth_sram_latent_error_set(sth_stl->base_reg, err_source_id);
			break;
		case STH_DUAL_CORE_COMPARISION_ERROR:
			sth_dual_core_error_set(sth_stl->base_reg, err_source_id);
			break;
		case STH_WDMA_CRC_ERROR:
			sth_wdma_crc_error_set(sth_stl->base_reg);
			break;

		case STH_RDMA_CRC_ERROR:
			sth_rdma_crc_error_set(sth_stl->base_reg);
			break;
		case STH_PARITY_ERROR:
			sth_parity_error_set(sth_stl->base_reg, err_source_id);
			break;
		default:
			sth_stl_err("fchm_err_code invaild, fchm_err_code = %d\n", fchm_err_code);
	}
#ifdef __linux__
	osal_msleep(5);
#else
	osal_msleep(100);
#endif
	sth_fusa_enable(sth_stl, 0);
	return 0;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver selfcheck interface
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t sth_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct hobot_stitch_stl *sth_stl;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl *)dev;
	sth_fusa_enable(sth_stl, 1);

	vio_selfcheck_init(&sth_stl->vstl, STH_SRAM_MISSION_ERROR);
	sth_sram_mission_error_set(sth_stl->base_reg, 0);
	vio_selfcheck_wait(&sth_stl->vstl, STH_SRAM_MISSION_ERROR);

	vio_selfcheck_init(&sth_stl->vstl, STH_SRAM_LATENT_ERROR);
	sth_sram_latent_error_set(sth_stl->base_reg, 0);
	vio_selfcheck_wait(&sth_stl->vstl, STH_SRAM_LATENT_ERROR);

	vio_selfcheck_init(&sth_stl->vstl, STH_DUAL_CORE_COMPARISION_ERROR);
	sth_dual_core_error_set(sth_stl->base_reg, 0);
	vio_selfcheck_wait(&sth_stl->vstl, STH_DUAL_CORE_COMPARISION_ERROR);

	vio_selfcheck_init(&sth_stl->vstl, STH_WDMA_CRC_ERROR);
	sth_wdma_crc_error_set(sth_stl->base_reg);
	vio_selfcheck_wait(&sth_stl->vstl, STH_WDMA_CRC_ERROR);

	vio_selfcheck_init(&sth_stl->vstl, STH_RDMA_CRC_ERROR);
	sth_rdma_crc_error_set(sth_stl->base_reg);
	vio_selfcheck_wait(&sth_stl->vstl, STH_RDMA_CRC_ERROR);

	vio_selfcheck_init(&sth_stl->vstl, STH_PARITY_ERROR);
	sth_parity_error_set(sth_stl->base_reg, 0);
	vio_selfcheck_wait(&sth_stl->vstl, STH_PARITY_ERROR);
#ifdef __linux__
	osal_msleep(2);
#else
	osal_msleep(100);
#endif
	sth_fusa_enable(sth_stl, 0);
	return 0;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver clear selfcheck inject interface
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t sth_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	struct fchm_info info;
	int32_t ret = 0;
	struct hobot_stitch_stl *sth_stl;
	uint8_t err_source_id = 0;
	uint8_t level = (uint8_t)NCF_LEVEL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl *)dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	if (err_info_check(info.fchm_err_code, err_source_id) < 0) {
		sth_stl_err("invaild diag_cb_info, fchm_err_code = %d, err_source_id = %d\n", info.fchm_err_code, err_source_id);
		ret = diag_send_event_hardware((uint16_t)ModuleId_Stitch0, (uint16_t)EventId_CheckErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &info);
		return -1;
	}

	if (sth_check_status(sth_stl, info.fchm_err_code, err_source_id) == 0u){
		sth_stl_err("find an interrupt false alarm, fchm_err_code = %d\n", info.fchm_err_code);
		diag_send_event_hardware((uint16_t)ModuleId_Stitch0, (uint16_t)EventId_IrqErr, level, (uint8_t)EventStaFail, &info);
		return -1;
	}
	ret = sth_clear_status(sth_stl, info.fchm_err_code, err_source_id);
	if (ret != 0) {
		sth_stl_err("clear status faild, fchm_err_code = %d, err_source_id = %d\n", info.fchm_err_code, err_source_id);
		return CLEAR_FUSA_FAIL;
	}

	vio_selfcheck_complete(&sth_stl->vstl, info.fchm_err_code);
	sth_stl_info("fchm_err_code = %d\n", info.fchm_err_code);
	return 0;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver periodic check interface
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t sth_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	uint32_t value;
	struct hobot_stitch_stl *sth_stl;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl *)dev;
	osal_mutex_lock(&sth_stl->sth->mlock);
	if (osal_atomic_read(&sth_stl->sth->open_cnt) > 0) {
		value = vio_hw_get_reg(sth_stl->base_reg, &sth_stl_regs[STH_PASSWORD]);
		if (value != DEFAULT_PASSWD_KEY) {
			sth_stl_warn("check faild, value = %#x\n", value);
			ret = -1;
		}
#ifdef __QNX__
		if (sth_fusa_check_mask(sth_stl->base_reg) != 0) {
			sth_stl_warn("mask check faild\n");
			diag_send_event_software((uint16_t)ModuleId_Stitch0, (uint16_t)EventId_MaskRegErr , (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
			ret = -1;
		}
#endif
	}
	osal_mutex_unlock(&sth_stl->sth->mlock);
	return ret;
}
static u32 sth_fusa_status_check(void *stl)
{
	struct hobot_stitch_stl *sth_stl;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl *)stl;
	return sth_stl->fusa_err;
}
static void sth_fusa_status_clear(void *stl)
{
	struct hobot_stitch_stl *sth_stl;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl *)stl;
	sth_stl->fusa_err = 0;
}


//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_02
static struct sth_stl_ops stl_ops = {
	.fusa_enable = sth_fusa_enable,
	.fusa_status_check = sth_fusa_status_check,
	.fusa_status_clear = sth_fusa_status_clear,
};

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver init interface
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t __init hobot_stitch_stl_init(void)
{
	int32_t ret;
	struct hobot_stitch_stl *sth_stl;
	struct diag_fusa_register register_info;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_02
	sth_stl = (struct hobot_stitch_stl*) osal_kzalloc(sizeof(struct hobot_stitch_stl), OSAL_KMALLOC_ATOMIC);
	if (sth_stl == NULL) {
		sth_stl_err("osal_kzalloc faild\n");
		return -ENOMEM;
	}
	sth_stl->ops = &stl_ops;
	if (hobot_stitch_stl_register(&stl_ops, &sth_stl->sth) != 0) {
		sth_stl_err("stitch stl register faild\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason  SYSSW_V_15.1_01
		goto err;
	}
	sth_stl->base_reg = sth_stl->sth->base_reg;
	sth_stl->sth->stl_dev = sth_stl;
	osal_mutex_init(&sth_stl->mlock);

	register_info.module_id = (uint16_t)ModuleId_Stitch0;
	register_info.fusa_handler_cb = sth_stl_fusa_handler_cb;
	register_info.inject_cb = sth_stl_inject_cb;
	register_info.selfcheck_cb = sth_stl_selfcheck_cb;
	register_info.clear_cb = sth_stl_clear_cb;
	register_info.periodic_check_cb = sth_stl_periodic_check_cb;
	register_info.data = (void*)sth_stl;

	(void)diag_set_stl_location((uint16_t)ModuleId_Stitch0, (int8_t)KERNEL_SPACE_STL);
	ret = diag_fusa_func_register(&register_info);
	if (ret) {
		sth_stl_err("%s %d diag_fusa_func_register fail, ret:%d.\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason  SYSSW_V_15.1_01
		goto err1;
	}
	vio_info("hobot stitch stl init\n");
	return 0;
err1:
	hobot_stitch_stl_unregister((void**) &sth_stl);
err:
	osal_kfree(sth_stl);
	return -1;
}


/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver exit interface
 * @retval None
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
void __exit hobot_stitch_stl_exit(void)
{
	vio_info("hobot STH stl exit\n");
	struct hobot_stitch_stl *sth_stl;

	hobot_stitch_stl_unregister((void**) &sth_stl);
	(void)diag_fusa_func_unregister((uint16_t)ModuleId_Stitch0);
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	osal_kfree(sth_stl);
	return;
}

#ifdef __linux__
late_initcall(hobot_stitch_stl_init);
module_exit(hobot_stitch_stl_exit);

MODULE_AUTHOR("Zhang Shiyao<shiyao.zhang@horizon.com>");
MODULE_DESCRIPTION("J6 STH STL driver");
MODULE_LICENSE("GPL v2");
#endif
