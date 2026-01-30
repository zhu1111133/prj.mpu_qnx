/**
 * @file: hobot_ynr_stl.c
 * @
 * @NO{S09E01C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 * @Requirement ID {SYSSW-SSR-S09E01C04-00020}
 */
#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#include <linux/hobot_diag.h>
#include <linux/of_device.h>
#else
#include "hobot_diag.h"
#endif
#include "vio_config.h"
#include "hobot_ynr_stl.h"

#ifdef pr_fmt
#undef pr_fmt
#define pr_fmt(fmt) "YNR STL: " fmt
#endif

/**
 * @def YNR_SRAME_ECC_FAULT_INJECTION_CLEAR_VALUE
 * Bit value of SRAME_ECC_FAULT_INJECTION
 * @NO{S09E01C04}
 */
#define YNR_SRAME_ECC_FAULT_INJECTION_CLEAR_VALUE 0
/**
 * @def YNR_SRAME_ECC_FAULT_INJECTION_CLEAR_VALUE
 * Bit value of SRAME_ECC_FAULT_INJECTION
 * @NO{S09E01C04}
 */
#define YNR_SRAME_ECC_FAULT_INJECTION_MISSION_VALUE 1
/**
 * @def YNR_SRAME_ECC_FAULT_INJECTION_CLEAR_VALUE
 * Bit value of SRAME_ECC_FAULT_INJECTION
 * @NO{S09E01C04}
 */
#define YNR_SRAME_ECC_FAULT_INJECTION_LATENT_VALUE 3

//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
static struct hobot_ynr_stl *g_stl[YNR_MAX_HW_ID] = {NULL};


static u16 ynr_stl_get_module_id(u32 hw_id)
{
	Hobot_ModuleId module_id;

	switch (vio_get_hw_id(hw_id)) {
		case 0:
			module_id = ModuleId_Ynr0;
			break;
		case 1:
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
			module_id = ModuleId_Ynr0;		//J6E cpe1 ynr1 --> ModuleId_Ynr0 328
#else
			module_id = ModuleId_Ynr1;
#endif
			break;
		case 2:
			module_id = ModuleId_Ynr2;
			break;
		case 3:
			module_id = ModuleId_Ynr3;
			break;
		default:
			module_id = ModuleId_Ynr0;
			vio_err("%s wrong hw_id %d\n", __func__, hw_id);
			break;
	}

	return (u16)module_id;
}


/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Read YNR register interface
 * @retval value
 * @param[in] addr: YNR base address
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint32_t hobot_ynr_getreg(void __iomem *addr)
{
	return readl(addr);
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief write YNR register interface
 * @retval None
 * @param[in] addr: YNR base address
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hobot_ynr_setreg(void __iomem *addr, uint32_t value)
{
	writel(value, addr);
}
/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Write YNR register interface
 * @retval None
 * @param[in] base_addr: YNR base address
 * @param[in] child_register: register
 * @param[in] child_register: written data
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hobot_ynr_write_register(void __iomem *base_addr, struct ynr_register_abstraction const *child_register,
			      uint32_t const value)
{
	uint32_t target_value = 0, temp_value = 0;

	if (NULL == base_addr) {
		vio_err("%s writing %s:0x%08x", __func__, child_register->child_name, value);
		return;
	}

	temp_value = value << child_register->child_bit_start;
	target_value = temp_value & child_register->child_bit_mask;
	if (child_register->child_attribute != YNR_REG_ATTR_W1C) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		temp_value = readl(base_addr + child_register->parent_offset);
		vio_dbg("%s %s:0x%08x", __func__, child_register->child_name, temp_value);
		temp_value = temp_value & ~child_register->child_bit_mask;
		target_value = temp_value | target_value;
	}

	vio_dbg("%s writing %s:0x%08x", __func__, child_register->child_name, target_value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	writel(target_value, base_addr + child_register->parent_offset);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	temp_value = readl(base_addr + child_register->parent_offset);
	vio_dbg("%s after writing %s:0x%08x", __func__, child_register->child_name, temp_value);

	return;
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Read YNR register interface
 * @retval target_value: read register value
 * @param[in] base_addr: YNR base address
 * @param[in] child_register: register
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t hobot_ynr_read_register(void __iomem *base_addr, struct ynr_register_abstraction const *child_register)
{
	uint32_t target_value, temp_value;

	if (NULL == base_addr) {
		vio_err("%s __iomem base_addr is NULL", __func__);
		return 0u;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	temp_value = readl(base_addr + child_register->parent_offset);
	temp_value = temp_value & child_register->child_bit_mask;
	target_value = temp_value >> child_register->child_bit_start;

	vio_dbg("%s read %s:0x%08x\n", __func__, child_register->child_name, target_value);

	return target_value;
}

/**
 * @struct hobot_ynr_stl_error_source
 * @brief Error code object.
 * @NO{S09E01C04}
 */
struct hobot_ynr_stl_error_source {
	/**
	 * @var hobot_ynr_stl_error_source::name
	 * name of error sources.
	 * range:N/A; default: N/A
	 */
	char name[64];
	/**
	 * @var hobot_ynr_stl_error_source::name
	 * name of error sources.
	 * range:N/A; default: N/A
	 */
	char source_name[64];
	/**
	 * @var hobot_ynr_stl_error_source::name
	 * mask of register.
	 * range:N/A; default: N/A
	 */
	uint32_t mask_index;
	/**
	 * @var hobot_ynr_stl_error_source::name
	 * set of register.
	 * range:N/A; default: N/A
	 */
	uint32_t set_index;
	/**
	 * @var hobot_ynr_stl_error_source::name
	 * status of register.
	 * range:N/A; default: N/A
	 */
	uint32_t status_index;
	/**
	 * @var hobot_ynr_stl_error_source::name
	 * event id.
	 * range:N/A; default: N/A
	 */
	uint32_t event_id;
	/**
	 * @var hobot_ynr_stl_error_source::name
	 * Register Object.
	 * range:N/A; default: N/A
	 */
	struct ynr_register_abstraction const *register_table;
};

static struct hobot_ynr_stl_error_source error_code0[2] = {
	{"ynr reg parity check", "ynr_reg_mission_int", (uint32_t)YNR_PARITY_ERR_MASK, (uint32_t)YNR_PARITY_ERR_SET,
	(uint32_t)YNR_PARITY_ERR_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr reg parity check", "ynr_add_reg_parity_err", (uint32_t)YNR_ADD_REG_PARITY_ERR_MASK,
	(uint32_t)YNR_ADD_REG_PARITY_ERR_SET, (uint32_t)EventId_ParityErr,
	(uint32_t)YNR_ADD_REG_PARITY_ERR_STATUS, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code1[4] = {
	{"ynr size error check", "nr2d_width_err_int", (uint32_t)NR2D_WIDTH_ERR_INT_MASK, (uint32_t)NR2D_WIDTH_ERR_INT_SET,
	(uint32_t)NR2D_WIDTH_ERR_INT_STATUS, (uint32_t)EventId_SequenceErr, ynr_fusa_register_table},
	{"ynr size error check", "nr2d_height_err_int", (uint32_t)NR2D_HEIGHT_ERR_INT_MASK, (uint32_t)NR2D_HEIGHT_ERR_INT_SET,
	(uint32_t)NR2D_HEIGHT_ERR_INT_STATUS, (uint32_t)EventId_SequenceErr, ynr_fusa_register_table},
	{"ynr size error check", "nr3d_width_err_int", (uint32_t)NR3D_WIDTH_ERR_INT_MASK, (uint32_t)NR3D_WIDTH_ERR_INT_SET,
	(uint32_t)NR3D_WIDTH_ERR_INT_STATUS, (uint32_t)EventId_SequenceErr, ynr_fusa_register_table},
	{"ynr size error check", "nr3d_height_err_int", (uint32_t)NR3D_HEIGHT_ERR_INT_MASK, (uint32_t)NR3D_HEIGHT_ERR_INT_SET,
	(uint32_t)NR3D_HEIGHT_ERR_INT_STATUS, (uint32_t)EventId_SequenceErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code2[1] = {
	{"ynr time out check", "ynr time out check", (uint32_t)YNR_TIME_OUT_INT_MASK, (uint32_t)YNR_TIME_OUT_INT_SET,
	(uint32_t)YNR_TIME_OUT_INT_STATUS, (uint32_t)EventId_TimeoutErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code3[1] = {
	{"ynr fifo dma transfer count error check", "ynr fifo dma transfer count error check",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_ERR_MASK, (uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_ERR_STATUS, (uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code4[1] = {
	{"ynr fifo dma mux error check", "ynr fifo dma mux error check",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_MUX_ERR_MASK, (uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_MUX_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_MUX_ERR_STATUS, (uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code5[1] = {
	{"ynr fifo dma dual check error check", "ynr fifo dma dual check error check",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_ERR_MASK, (uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_ERR_STATUS, (uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code6[1] = {
	{"ynr fifo dma parity check error check", "ynr fifo dma parity check error check",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_PA_ERR_MASK, (uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_PA_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PE_PA_ERR_STATUS, (uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code7[1] = {
	{"ynr core dual lock step check", "ynr core dual lock step check",
	(uint32_t)YNR_CORE_DCLS_MISSION_MASK, (uint32_t)YNR_CORE_DCLS_MISSION_SET,
	(uint32_t)YNR_CORE_DCLS_MISSION_STATUS, (uint32_t)EventId_DmaErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code8[8] = {
	{"ynr afifo axiclk domain dual lock step check", "ynr_afifo15_dcls_mission_err",
	(uint32_t)YNR_AFIFO15_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO15_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO15_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo axiclk domain dual lock step check", "ynr_afifo14_dcls_mission_err",
	(uint32_t)YNR_AFIFO14_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO14_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO14_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{ "ynr afifo axiclk domain dual lock step check", "ynr_afifo13_dcls_mission_err",
	(uint32_t)YNR_AFIFO13_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO13_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO13_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo axiclk domain dual lock step check", "ynr_afifo12_dcls_mission_err",
	(uint32_t)YNR_AFIFO12_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO12_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO12_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo axiclk domain dual lock step check", "ynr_afifo11_dcls_mission_err",
	(uint32_t)YNR_AFIFO11_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO11_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO11_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo axiclk domain dual lock step check", "ynr_afifo10_dcls_mission_err",
	(uint32_t)YNR_AFIFO10_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO10_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO10_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo axiclk domain dual lock step check", "ynr_afifo9_dcls_mission_err",
	(uint32_t)YNR_AFIFO9_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO9_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO9_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{ "ynr afifo axiclk domain dual lock step check", "ynr_afifo8_dcls_mission_err",
	(uint32_t)YNR_AFIFO8_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO8_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO8_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code9[8] = {
	{"ynr afifo pixclk domain dual lock step check", "ynr_afifo7_dcls_mission_err",
	(uint32_t)YNR_AFIFO7_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO7_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO7_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo pxiclk domain dual lock step check", "ynr_afifo6_dcls_mission_err",
	(uint32_t)YNR_AFIFO6_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO6_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO6_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo pxiclk domain dual lock step check", "ynr_afifo5_dcls_mission_err",
	(uint32_t)YNR_AFIFO5_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO5_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO5_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo pxiclk domain dual lock step check", "ynr_afifo4_dcls_mission_err",
	(uint32_t)YNR_AFIFO4_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO4_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO4_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo pxiclk domain dual lock step check", "ynr_afifo3_dcls_mission_err",
	(uint32_t)YNR_AFIFO3_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO3_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO3_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo pxiclk domain dual lock step check", "ynr_afifo2_dcls_mission_err",
	(uint32_t)YNR_AFIFO2_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO2_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO2_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo pxiclk domain dual lock step check", "ynr_afifo1_dcls_mission_err",
	(uint32_t)YNR_AFIFO1_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO1_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO1_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
	{"ynr afifo pxiclk domain dual lock step check", "ynr_afifo0_dcls_mission_err",
	(uint32_t)YNR_AFIFO0_DCLS_MISSION_MASK, (uint32_t)YNR_AFIFO0_DCLS_MISSION_SET,
	(uint32_t)YNR_AFIFO0_DCLS_MISSION_STATUS, (uint32_t)EventId_LockstepErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code10[8] = {
	{"ynr afifo parity check", "ynr_afifo7_parity_mission_err",
	(uint32_t)YNR_AFIFO7_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO7_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO7_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr afifo parity check", "ynr_afifo6_parity_mission_err",
	(uint32_t)YNR_AFIFO6_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO6_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO6_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr afifo parity check", "ynr_afifo5_parity_mission_err",
	(uint32_t)YNR_AFIFO5_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO5_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO5_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr afifo parity check", "ynr_afifo4_parity_mission_err",
	(uint32_t)YNR_AFIFO4_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO4_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO4_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr afifo parity check", "ynr_afifo3_parity_mission_err",
	(uint32_t)YNR_AFIFO3_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO3_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO3_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr afifo parity check", "ynr_afifo2_parity_mission_err",
	(uint32_t)YNR_AFIFO2_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO2_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO2_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr afifo parity check", "ynr_afifo1_parity_mission_err",
	(uint32_t)YNR_AFIFO1_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO1_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO1_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
	{"ynr afifo parity check", "ynr_afifo0_parity_mission_err", 
	(uint32_t)YNR_AFIFO0_PARITY_MISSION_MASK, (uint32_t)YNR_AFIFO0_PARITY_MISSION_SET,
	(uint32_t)YNR_AFIFO0_PARITY_MISSION_STATUS, (uint32_t)EventId_ParityErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code11[4] = {
	// { "ynr frame crc check", "ynr_frame_crc5_misson_err", YNR_FRAME_CRC5_MISSON_MASK, YNR_FRAME_CRC5_MISSON_SET,
	//   YNR_FRAME_CRC5_MISSON_STATUS, EventId_DataErr, ynr_fusa_register_table },
	// { "ynr frame crc check", "ynr_frame_crc4_misson_err", YNR_FRAME_CRC4_MISSON_MASK, YNR_FRAME_CRC4_MISSON_SET,
	//   YNR_FRAME_CRC4_MISSON_STATUS, EventId_DataErr, ynr_fusa_register_table },
	{ "ynr frame crc check", "ynr_frame_crc3_misson_err",
	(uint32_t)YNR_FRAME_CRC3_MISSON_MASK, (uint32_t)YNR_FRAME_CRC3_MISSON_SET,
	(uint32_t)YNR_FRAME_CRC3_MISSON_STATUS, (uint32_t)EventId_DataErr, ynr_fusa_register_table},
	{"ynr frame crc check", "ynr_frame_crc2_misson_err",
	(uint32_t)YNR_FRAME_CRC2_MISSON_MASK, (uint32_t)YNR_FRAME_CRC2_MISSON_SET,
	(uint32_t)YNR_FRAME_CRC2_MISSON_STATUS, (uint32_t)EventId_DataErr, ynr_fusa_register_table},
	{"ynr frame crc check", "ynr_frame_crc1_misson_err",
	(uint32_t)YNR_FRAME_CRC1_MISSON_MASK, (uint32_t)YNR_FRAME_CRC1_MISSON_SET,
	(uint32_t)YNR_FRAME_CRC1_MISSON_STATUS, (uint32_t)EventId_DataErr, ynr_fusa_register_table},
	{"ynr frame crc check", "ynr_frame_crc0_misson_err",
	(uint32_t)YNR_FRAME_CRC0_MISSON_MASK, (uint32_t)YNR_FRAME_CRC0_MISSON_SET,
	(uint32_t)YNR_FRAME_CRC0_MISSON_STATUS, (uint32_t)EventId_DataErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code12[11] = {
	{"ynr fifo dma mission check", "wch_reg_parity_error",
	(uint32_t)YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_MASK, (uint32_t)YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_STATUS, (uint32_t)EventId_DmaErr, fifo_dma_ch_fusa_register_table },
	{"ynr fifo dma mission check", "rch_reg_parity_error",
	(uint32_t)YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_MASK, (uint32_t)YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_STATUS, (uint32_t)EventId_DmaErr, fifo_dma_ch_fusa_register_table },
	{"ynr fifo dma mission check", "cmn_reg_parity_error",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PARITY_ERR_MASK, (uint32_t)YNR_FIFO_DMA_CMN_FIELD_PARITY_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_PARITY_ERR_STATUS, (uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
	{"ynr fifo dma mission check", "int_rch4_mem_crc_err",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table},
	{"ynr fifo dma mission check", "int_rch3_mem_crc_err",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
	{"ynr fifo dma mission check", "int_rch2_mem_crc_err",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
	{"ynr fifo dma mission check", "int_rch1_mem_crc_err",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
	{"ynr fifo dma mission check", "int_rch0_mem_crc_err",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
	{"ynr fifo dma mission check", "int_wch2_mem_crc_err",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
	{"ynr fifo dma mission check", "int_wch1_mem_crc_err", 
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
	{"ynr fifo dma mission check", "int_wch0_mem_crc_err",
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_MEM_CRC_ERR_MASK,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_MEM_CRC_ERR_SET,
	(uint32_t)YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_MEM_CRC_ERR_STATUS,
	(uint32_t)EventId_DmaErr, fifo_dma_cmn_fusa_register_table },
};

static struct hobot_ynr_stl_error_source error_code13[3] = {
	{"ynr2d sram line crc check", "ynr_core_line_crc2_misson_err",
	(uint32_t)YNR_CORE_LINE_CRC2_MISSON_MASK, (uint32_t)YNR_CORE_LINE_CRC2_MISSON_SET,
	(uint32_t)YNR_CORE_LINE_CRC2_MISSON_STATUS, (uint32_t)EventId_Ecc2BitErr, ynr_fusa_register_table},
	{"ynr2d sram line crc check", "ynr_core_line_crc1_misson_err",
	(uint32_t)YNR_CORE_LINE_CRC1_MISSON_MASK, (uint32_t)YNR_CORE_LINE_CRC1_MISSON_SET,
	(uint32_t)YNR_CORE_LINE_CRC1_MISSON_STATUS, (uint32_t)EventId_Ecc2BitErr, ynr_fusa_register_table},
	{"ynr2d sram line crc check", "ynr_core_line_crc0_misson_err",
	(uint32_t)YNR_CORE_LINE_CRC0_MISSON_MASK, (uint32_t)YNR_CORE_LINE_CRC0_MISSON_SET,
	(uint32_t)YNR_CORE_LINE_CRC0_MISSON_STATUS, (uint32_t)EventId_Ecc2BitErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code14[14] = {
	{"ynr3d sram edc mission check", "sp_nr3d_pix_blend_uv_mission_err",
	(uint32_t)SP_NR3D_PIX_BLEND_UV_MISSION_MASK, (uint32_t)SP_NR3D_PIX_BLEND_UV_MISSION_SET,
	(uint32_t)SP_NR3D_PIX_BLEND_UV_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp_nr3d_pix_blend_y_pre_mission_err",
	(uint32_t) SP_NR3D_PIX_BLEND_Y_PRE_MISSION_MASK, (uint32_t)SP_NR3D_PIX_BLEND_Y_PRE_MISSION_SET,
	(uint32_t)SP_NR3D_PIX_BLEND_Y_PRE_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp_nr3d_pix_blend_y_cur_mission_err",
	(uint32_t)SP_NR3D_PIX_BLEND_Y_CUR_MISSION_MASK, (uint32_t)SP_NR3D_PIX_BLEND_Y_CUR_MISSION_SET,
	(uint32_t)SP_NR3D_PIX_BLEND_Y_CUR_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp_nr3d_mr_deskew_mission_err",
	(uint32_t)SP_NR3D_MR_DESKEW_MISSION_MASK, (uint32_t)SP_NR3D_MR_DESKEW_MISSION_SET,
	(uint32_t)SP_NR3D_MR_DESKEW_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp1_nr3d_wingen_mr_mission_err",
	(uint32_t)SP1_NR3D_WINGEN_MR_MISSION_MASK, (uint32_t)SP1_NR3D_WINGEN_MR_MISSION_SET,
	(uint32_t)SP1_NR3D_WINGEN_MR_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp0_nr3d_wingen_mr_mission_err",
	(uint32_t)SP0_NR3D_WINGEN_MR_MISSION_MASK, (uint32_t)SP0_NR3D_WINGEN_MR_MISSION_SET,
	(uint32_t)SP0_NR3D_WINGEN_MR_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp3_nr3d_wingen_pre_mission_err",
	(uint32_t)SP3_NR3D_WINGEN_PRE_MISSION_MASK, (uint32_t)SP3_NR3D_WINGEN_PRE_MISSION_SET,
	(uint32_t)SP3_NR3D_WINGEN_PRE_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp2_nr3d_wingen_pre_mission_err",
	(uint32_t)SP2_NR3D_WINGEN_PRE_MISSION_MASK, (uint32_t)SP2_NR3D_WINGEN_PRE_MISSION_SET,
	(uint32_t)SP2_NR3D_WINGEN_PRE_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp1_nr3d_wingen_pre_mission_err",
	(uint32_t)SP1_NR3D_WINGEN_PRE_MISSION_MASK, (uint32_t)SP1_NR3D_WINGEN_PRE_MISSION_SET,
	(uint32_t)SP1_NR3D_WINGEN_PRE_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp0_nr3d_wingen_pre_mission_err",
	(uint32_t)SP0_NR3D_WINGEN_PRE_MISSION_MASK, (uint32_t)SP0_NR3D_WINGEN_PRE_MISSION_SET,
	(uint32_t)SP0_NR3D_WINGEN_PRE_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp3_nr3d_wingen_cur_mission_err",
	(uint32_t)SP3_NR3D_WINGEN_CUR_MISSION_MASK, (uint32_t)SP3_NR3D_WINGEN_CUR_MISSION_SET,
	(uint32_t)SP3_NR3D_WINGEN_CUR_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp2_nr3d_wingen_cur_mission_err",
	(uint32_t)SP2_NR3D_WINGEN_CUR_MISSION_MASK, (uint32_t)SP2_NR3D_WINGEN_CUR_MISSION_SET,
	(uint32_t)SP2_NR3D_WINGEN_CUR_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp1_nr3d_wingen_cur_mission_err",
	(uint32_t)SP1_NR3D_WINGEN_CUR_MISSION_MASK, (uint32_t)SP1_NR3D_WINGEN_CUR_MISSION_SET,
	(uint32_t)SP1_NR3D_WINGEN_CUR_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc mission check", "sp0_nr3d_wingen_cur_mission_err",
	(uint32_t)SP0_NR3D_WINGEN_CUR_MISSION_MASK, (uint32_t)SP0_NR3D_WINGEN_CUR_MISSION_SET,
	(uint32_t)SP0_NR3D_WINGEN_CUR_MISSION_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
};

static struct hobot_ynr_stl_error_source error_code15[14] = {
	{"ynr3d sram edc 1bit mission check", "sp_nr3d_pix_blend_uv_latent_err",
	(uint32_t)SP_NR3D_PIX_BLEND_UV_LATENT_MASK, (uint32_t)SP_NR3D_PIX_BLEND_UV_LATENT_SET,
	(uint32_t)SP_NR3D_PIX_BLEND_UV_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp_nr3d_pix_blend_y_pre_latent_err",
	(uint32_t)SP_NR3D_PIX_BLEND_Y_PRE_LATENT_MASK, (uint32_t)SP_NR3D_PIX_BLEND_Y_PRE_LATENT_SET,
	(uint32_t)SP_NR3D_PIX_BLEND_Y_PRE_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp_nr3d_pix_blend_y_cur_latent_err",
	(uint32_t)SP_NR3D_PIX_BLEND_Y_CUR_LATENT_MASK, (uint32_t)SP_NR3D_PIX_BLEND_Y_CUR_LATENT_SET,
	(uint32_t)SP_NR3D_PIX_BLEND_Y_CUR_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp_nr3d_mr_deskew_latent_err",
	(uint32_t)SP_NR3D_MR_DESKEW_LATENT_MASK, (uint32_t)SP_NR3D_MR_DESKEW_LATENT_SET,
	(uint32_t)SP_NR3D_MR_DESKEW_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp1_nr3d_wingen_mr_latent_err",
	(uint32_t)SP1_NR3D_WINGEN_MR_LATENT_MASK, (uint32_t)SP1_NR3D_WINGEN_MR_LATENT_SET,
	(uint32_t)SP1_NR3D_WINGEN_MR_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp0_nr3d_wingen_mr_latent_err",
	(uint32_t)SP0_NR3D_WINGEN_MR_LATENT_MASK, (uint32_t)SP0_NR3D_WINGEN_MR_LATENT_SET,
	(uint32_t)SP0_NR3D_WINGEN_MR_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp3_nr3d_wingen_pre_latent_err",
	(uint32_t)SP3_NR3D_WINGEN_PRE_LATENT_MASK, (uint32_t)SP3_NR3D_WINGEN_PRE_LATENT_SET,
	(uint32_t)SP3_NR3D_WINGEN_PRE_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp2_nr3d_wingen_pre_latent_err",
	(uint32_t)SP2_NR3D_WINGEN_PRE_LATENT_MASK, (uint32_t)SP2_NR3D_WINGEN_PRE_LATENT_SET,
	(uint32_t)SP2_NR3D_WINGEN_PRE_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp1_nr3d_wingen_pre_latent_err",
	(uint32_t)SP1_NR3D_WINGEN_PRE_LATENT_MASK, (uint32_t)SP1_NR3D_WINGEN_PRE_LATENT_SET,
	(uint32_t)SP1_NR3D_WINGEN_PRE_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp0_nr3d_wingen_pre_latent_err",
	(uint32_t)SP0_NR3D_WINGEN_PRE_LATENT_MASK, (uint32_t)SP0_NR3D_WINGEN_PRE_LATENT_SET,
	(uint32_t)SP0_NR3D_WINGEN_PRE_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp3_nr3d_wingen_cur_latent_err",
	(uint32_t)SP3_NR3D_WINGEN_CUR_LATENT_MASK, (uint32_t)SP3_NR3D_WINGEN_CUR_LATENT_SET,
	(uint32_t)SP3_NR3D_WINGEN_CUR_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp2_nr3d_wingen_cur_latent_err",
	(uint32_t)SP2_NR3D_WINGEN_CUR_LATENT_MASK, (uint32_t)SP2_NR3D_WINGEN_CUR_LATENT_SET,
	(uint32_t)SP2_NR3D_WINGEN_CUR_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp1_nr3d_wingen_cur_latent_err",
	(uint32_t)SP1_NR3D_WINGEN_CUR_LATENT_MASK, (uint32_t)SP1_NR3D_WINGEN_CUR_LATENT_SET,
	(uint32_t)SP1_NR3D_WINGEN_CUR_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
	{"ynr3d sram edc 1bit mission check", "sp0_nr3d_wingen_cur_latent_err",
	(uint32_t)SP0_NR3D_WINGEN_CUR_LATENT_MASK, (uint32_t)SP0_NR3D_WINGEN_CUR_LATENT_SET,
	(uint32_t)SP0_NR3D_WINGEN_CUR_LATENT_STATUS, (uint32_t)EventId_Ecc1BitErr, ynr_fusa_register_table},
};

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Clear Status
 * @retval None
 * @param[in] stl: stl object
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_ynr_status_clear(struct hobot_ynr_stl *stl)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_STATUS0, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_STATUS1, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_STATUS2, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_STATUS3, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CH_MISSION_INT_STATUS0, 0xFFFFFFFF);
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief fusa functional safety switch
 * @retval None
 * @param[in] stl: stl object
 * @param[in] enable: switch
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline void hobot_ynr_stl_fusa_config(struct hobot_ynr_stl *stl, uint32_t enable)
{
	if (enable == 1u) {
		if (osal_atomic_inc_return(&stl->enable_cnt) == 1) {
#ifdef __linux__
			(void)try_module_get(THIS_MODULE);
#endif
			if (stl->hobot_ynr_clk_enable != NULL)
				stl->hobot_ynr_clk_enable(stl, 1);
			stl->fusa_err = 0;
			vio_dbg("%s %d YNR_FUSA_MISSION_INT_MASK enable", __func__, __LINE__);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_FUSA_PASSWORD, PASSWD_KEY);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_PASSWORD, PASSWD_KEY);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CH_PASSWORD, PASSWD_KEY);
			hobot_ynr_status_clear(stl);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
			/* mask YNR_AFIFO0-7_PARITY_MISSION/YNR_FRAME_CRC5_MISSON/YNR_FRAME_CRC4_MISSON/YNR_ADD_REG_PARITY_ERR */
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK0, 0xFFC00002);
#else
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK0, 0);
#endif
			/* mask time out */
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK1, 0x40000);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK2, 0);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK3, 0);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK0, 0);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK1, 0);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK2, 0);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CH_MISSION_INT_MASK0, 0);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_PARITY_DECODER_ENABLE], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_AFIFO_PARITY_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_CORE_DCLS_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_AFIFO_DCLS_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_LINE_CRC_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_ADD_REG_PARITY_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_OUT_PARITY_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_FRAME_CRC_EN], enable);
		}
	} else {
		if (osal_atomic_dec_return(&stl->enable_cnt) == 0) {
			vio_dbg("%s %d YNR_FUSA_MISSION_INT_MASK disable", __func__, __LINE__);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK0, 0xFFFFFFFF);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK1, 0xFFFFFFFF);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK2, 0xFFFFFFFF);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_MISSION_INT_MASK3, 0xFFFFFFFF);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK0, 0xFFFFFFFF);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK1, 0xFFFFFFFF);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK2, 0xFFFFFFFF);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_FRAME_CRC_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_PARITY_DECODER_ENABLE], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_AFIFO_PARITY_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_CORE_DCLS_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_AFIFO_DCLS_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_LINE_CRC_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_ADD_REG_PARITY_EN], enable);
			hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_OUT_PARITY_EN], enable);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FUSA_FUSA_PASSWORD, DEFAULT_PASSWD_KEY);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CMN_PASSWORD, DEFAULT_PASSWD_KEY);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
			hobot_ynr_setreg(stl->base_reg + YNR_FIFO_DMA_CH_PASSWORD, DEFAULT_PASSWD_KEY);
			if (stl->hobot_ynr_clk_enable != NULL)
				stl->hobot_ynr_clk_enable(stl, 0);
#ifdef __linux__
			module_put(THIS_MODULE);
#endif
		}
	}
	/* TODO config CMNDMA CHDMA */
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief cdc functional safety switch
 * @retval None
 * @param[in] stl: stl object
 * @param[in] enable: switch
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hobot_ynr_cdc_enable(struct hobot_ynr_stl *stl, uint32_t enable)
{
	if (enable == 1u) {
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_ADD_REG_PARITY_ERR_STATUS], 1);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_ADD_REG_PARITY_ERR_MASK], 0);
	} else {
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_ADD_REG_PARITY_ERR_MASK], 1);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_ADD_REG_PARITY_ERR_STATUS], 1);
	}

}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief frame crc function switch
 * @retval None
 * @param[in] stl: stl object
 * @param[in] enable: switch
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_ynr_framecrc_enable(struct hobot_ynr_stl *stl, uint32_t enable)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_FRAME_CRC_EN], enable);
	vio_dbg("%s %d framecrc_en = %d", __func__, __LINE__, enable);
#else
	vio_dbg("%s %d empty interface", __func__, __LINE__);
#endif
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Timeout function switch
 * @retval None
 * @param[in] stl: stl object
 * @param[in] enable: switch
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static inline void hobot_ynr_time_out_enable(struct hobot_ynr_stl *stl, uint32_t enable)
{
	if (enable == 1u) {
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_STATUS], 1);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 0);
	} else {
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 1);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_STATUS], 1);
	}
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Inject error function
 * @retval None
 * @param[in] stl: stl object
 * @param[in] error_code: error code
 * @param[in] enable: switch
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
static int32_t hobot_ynr_stl_inject_error(struct hobot_ynr_stl *stl, uint32_t error_code, uint32_t enable)
{
	int32_t ret = 0;

	vio_dbg("%s %d error_code[%d]", __func__, __LINE__, error_code);
	hobot_ynr_stl_fusa_config(stl, 1);
	switch (error_code) {
	case YNR_ERROR_CODE_REG_PARITY:
		/* when YNR_FAULT_INJECTION_EN = 1 */
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_FAULT_INJECTION_EN], enable);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_PARITY_FAULT_INJECTION], enable);
		/* when YNR_ADD_REG_PARITY_EN = 1 */
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_ADD_REG_PARITY_FAULT_INJECTION_EN],
					 enable);
		break;
	case YNR_ERROR_CODE_SIZE_ERROR:
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_SIZE_ERR_FAULT_INJECTION_EN],
					 enable);
		break;
	case YNR_ERROR_CODE_TIME_OUT:
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 0);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_FAULT_INJECTION_EN],
					 enable);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 1);
		break;
	case YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR:
		hobot_ynr_write_register(
			stl->base_reg,
			&fifo_dma_cmn_fusa_register_table[YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_FAULT_INJECTION_EN],
			enable);
		break;
	case YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK:
		hobot_ynr_write_register(
			stl->base_reg,
			&fifo_dma_cmn_fusa_register_table[YNR_FIFO_DMA_CMN_FIELD_PE_MUX_FAULT_INJECTION_EN], enable);
		break;
	case YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR:
		hobot_ynr_write_register(stl->base_reg,
					 &fifo_dma_cmn_fusa_register_table[YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_ERR_SET],
					 enable);
		break;
	case YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR:
		hobot_ynr_write_register(
			stl->base_reg, &fifo_dma_cmn_fusa_register_table[YNR_FIFO_DMA_CMN_FIELD_PE_PA_ERR_SET], enable);
		break;
	case YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP:
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_CORE_DCLS_FAULT_INJECTION_MODE],
					 enable);
		break;
	case YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP:
		vio_info("%s %d Error code %d does not support error injection in this way", __func__, __LINE__,
			 YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP);
		break;
	case YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP:
		vio_info("%s %d Error code %d does not support error injection in this way", __func__, __LINE__,
			 YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP);
		break;
	case YNR_ERROR_CODE_AFIFO_PARITY_CHECK:
		/* when YNR_AFIFO_PARITY_EN = 1 */
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_AFIFO_PARITY_FAULT_INJECTION_EN],
					 enable);
		break;
	case YNR_ERROR_CODE_FRAME_CRC_CHECK:
		/* when YNR_FRAME_CRC_EN = 1 */
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_FRAME_CRC_FAULT_INJECTION_EN],
					 enable);
		break;
	case YNR_ERROR_CODE_FIFO_DMA_MISSION:
		hobot_ynr_write_register(
			stl->base_reg, &fifo_dma_cmn_fusa_register_table[YNR_FIFO_DMA_CMN_FIELD_PARITY_ERR_SET], enable);
		break;
	case YNR_ERROR_CODE_2D_SRAM_LINE_CRC:
		/* when YNR_LINE_CRC_EN = 1 */
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_LINE_CRC_FAULT_INJECTION_EN],
					 enable);
		break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_MISSION:
		/* when YNR_SRAM_ECC_FAULT_INJECTION_EN = 1 */
		if (enable != 0u) {
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_EN], 1);
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_VALUE],
						 YNR_SRAME_ECC_FAULT_INJECTION_LATENT_VALUE);
		} else {
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_EN], 0);
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_VALUE],
						 YNR_SRAME_ECC_FAULT_INJECTION_CLEAR_VALUE);
		}
		break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION:
		if (enable != 0u) {
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_EN], 1);
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_VALUE],
						 YNR_SRAME_ECC_FAULT_INJECTION_MISSION_VALUE);
		} else {
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_EN], 0);
			hobot_ynr_write_register(stl->base_reg,
						 &ynr_fusa_register_table[YNR_SRAM_ECC_FAULT_INJECTION_VALUE],
						 YNR_SRAME_ECC_FAULT_INJECTION_CLEAR_VALUE);
		}
		break;
	default:
		vio_err("%s %d ynr undefined error code :%u", __func__, __LINE__, error_code);
		ret = -1;
		break;
	}

	hobot_ynr_stl_fusa_config(stl, 0);
	return ret;
}
#endif
/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief fusa callback function
 * @retval None
 * @param[in] dev: device
 * @param[in] cb_info: Diagnostic callback information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t hobot_ynr_stl_fusa_handler_cb(void *dev, struct diag_cb_info *cb_info)
{
	int32_t ret = 0;
	uint32_t val = 0, error_count = 0, source_num = 0, clear_fail = 0, i;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	struct hobot_ynr_stl *stl = (struct hobot_ynr_stl *)dev;
	struct hobot_ynr_stl_error_source *error_code = NULL;
	struct fchm_info fchm_err;

	fchm_err.fchm_id = cb_info->fchm_err.fchm_id;
	fchm_err.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	fchm_err.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
	vio_dbg("%s %d fchm_err_code[%d]", __func__, __LINE__, fchm_err.fchm_err_code);
	switch (fchm_err.fchm_err_code) {
	case YNR_ERROR_CODE_REG_PARITY:
			error_code = &error_code0[0];
			source_num = (uint32_t)(sizeof(error_code0) / sizeof(error_code0[0]));
		break;
	case YNR_ERROR_CODE_SIZE_ERROR:
			error_code = &error_code1[0];
			source_num = (uint32_t)(sizeof(error_code1) / sizeof(error_code1[0]));
		break;
	case YNR_ERROR_CODE_TIME_OUT:
			error_code = &error_code2[0];
			source_num = (uint32_t)(sizeof(error_code2) / sizeof(error_code2[0]));
			break;
	case YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR:
			error_code = &error_code3[0];
			source_num = (uint32_t)(sizeof(error_code3) / sizeof(error_code3[0]));
			break;
	case YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK:
			error_code = &error_code4[0];
			source_num = (uint32_t)(sizeof(error_code4) / sizeof(error_code4[0]));
			break;
	case YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR:
			error_code = &error_code5[0];
			source_num = (uint32_t)(sizeof(error_code5) / sizeof(error_code5[0]));
			break;
	case YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR:
			error_code = &error_code6[0];
			source_num = (uint32_t)(sizeof(error_code6) / sizeof(error_code6[0]));
			break;
	case YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP:
			error_code = &error_code7[0];
			source_num = (uint32_t)(sizeof(error_code7) / sizeof(error_code7[0]));
			break;
	case YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP:
			error_code = &error_code8[0];
			source_num = (uint32_t)(sizeof(error_code8) / sizeof(error_code8[0]));
		break;
	case YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP:
			error_code = &error_code9[0];
			source_num = (uint32_t)(sizeof(error_code9) / sizeof(error_code9[0]));
			break;
	case YNR_ERROR_CODE_AFIFO_PARITY_CHECK:
			error_code = &error_code10[0];
			source_num = (uint32_t)(sizeof(error_code10) / sizeof(error_code10[0]));
			break;
	case YNR_ERROR_CODE_FRAME_CRC_CHECK:
			error_code = &error_code11[0];
			source_num = (uint32_t)(sizeof(error_code11) / sizeof(error_code11[0]));
			break;
	case YNR_ERROR_CODE_FIFO_DMA_MISSION:
			error_code = &error_code12[0];
			source_num = (uint32_t)(sizeof(error_code12) / sizeof(error_code12[0]));
			break;
	case YNR_ERROR_CODE_2D_SRAM_LINE_CRC:
			error_code = &error_code13[0];
			source_num = (uint32_t)(sizeof(error_code13) / sizeof(error_code13[0]));
			break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_MISSION:
			error_code = &error_code14[0];
			source_num = (uint32_t)(sizeof(error_code14) / sizeof(error_code14[0]));
			break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION:
			error_code = &error_code15[0];
			source_num = (uint32_t)(sizeof(error_code15) / sizeof(error_code15[0]));
			break;
	default:
			vio_err("%s %d ynr undefined error code :%u", __func__, __LINE__, fchm_err.fchm_err_code);
			return -1;
	}
	hobot_ynr_stl_fusa_config(stl, 1);
	for (i = 0; i < source_num; i++) {
		vio_dbg("%s %d source_num:%d, source_index:%d", __func__, __LINE__, source_num, i);
		val = hobot_ynr_read_register(stl->base_reg, &error_code->register_table[error_code->status_index]);
		vio_dbg("%s %d status reg:0x%08x", __func__, __LINE__, val);
		if (val) {
			vio_info("%s %d fchm_id:%d, fchm_err_code:%d(%s), source_id:%d(%s)", __func__, __LINE__,
					fchm_err.fchm_id, fchm_err.fchm_err_code, error_code->name, i, error_code->source_name);
			ret = diag_send_event_hardware(ynr_stl_get_module_id(stl->hw_id), (uint16_t)error_code->event_id,
											(uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &fchm_err);
			if (ret) {
				vio_err("%s %d Sample stl send event fail! module_id = %d", __func__, 
						__LINE__, ynr_stl_get_module_id(stl->hw_id));
			}
			hobot_ynr_write_register(stl->base_reg, &error_code->register_table[error_code->status_index], val);
			error_count++;
			val = hobot_ynr_read_register(stl->base_reg, &error_code->register_table[error_code->status_index]);
			vio_dbg("%s %d status reg:0x%08x", __func__, __LINE__, val);
			if (val) {
				clear_fail++;
				vio_err("%s %d clear failed!", __func__, __LINE__);
			} else {
				vio_info("%s  %d clear successfully!", __func__, __LINE__);
				ret = diag_send_event_hardware(ynr_stl_get_module_id(stl->hw_id), (uint16_t)error_code->event_id,
												(uint8_t)NCF_LEVEL, (uint8_t)EventStaSuccess, &fchm_err);
				if (ret) {
					vio_err("%s %d Sample stl send event fail! module_id = %d", __func__,
							__LINE__, ynr_stl_get_module_id(stl->hw_id));
				}
			}
		}
		error_code++;
	}
	if (error_count == 0u) {
		vio_err("%s %d find an unexpected error! fchm_id:%d, fchm_err_code:%d, source_id:%d",
				__func__, __LINE__, fchm_err.fchm_id, fchm_err.fchm_err_code, i);
		ret = diag_send_event_hardware(ynr_stl_get_module_id(stl->hw_id), (uint16_t)EventId_CheckErr,
										(uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &fchm_err);
		if (ret) {
			vio_err("%s %d Sample stl send event fail! module_id = %d", __func__,
					__LINE__, ynr_stl_get_module_id(stl->hw_id));
		}
	}
	hobot_ynr_stl_fusa_config(stl, 0);
	if (clear_fail) {
		return CLEAR_FUSA_FAIL;
    }
	stl->fusa_err = 1;
	return ret;
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Inject Function
 * @retval None
 * @param[in] dev: device
 * @param[in] cb_info: Diagnostic callback information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t hobot_ynr_stl_inject_cb(void *dev, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	struct hobot_ynr_stl *stl = (struct hobot_ynr_stl *)dev;
	struct hobot_ynr_stl_error_source *error_code = NULL;

	vio_dbg("%s %d fchm_err_code[%d] err_source_id[%d]", __func__, __LINE__,
			cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
	switch (cb_info->fchm_err.fchm_err_code) {
	case YNR_ERROR_CODE_REG_PARITY:
		if (cb_info->err_source_id < sizeof(error_code0) / sizeof(error_code0[0])) {
			error_code = &error_code0[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_SIZE_ERROR:
		if (cb_info->err_source_id < sizeof(error_code1) / sizeof(error_code1[0])) {
			error_code = &error_code1[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_TIME_OUT:
		if (cb_info->err_source_id < sizeof(error_code2) / sizeof(error_code2[0])) {
			error_code = &error_code2[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR:
		if (cb_info->err_source_id < sizeof(error_code3) / sizeof(error_code3[0])) {
			error_code = &error_code3[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK:
		if (cb_info->err_source_id < sizeof(error_code4) / sizeof(error_code4[0])) {
			error_code = &error_code4[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR:
		if (cb_info->err_source_id < sizeof(error_code5) / sizeof(error_code5[0])) {
			error_code = &error_code5[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR:
		if (cb_info->err_source_id < sizeof(error_code6) / sizeof(error_code6[0])) {
			error_code = &error_code6[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP:
		if (cb_info->err_source_id < sizeof(error_code7) / sizeof(error_code7[0])) {
			error_code = &error_code7[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP:
		if (cb_info->err_source_id < sizeof(error_code8) / sizeof(error_code8[0])) {
			error_code = &error_code8[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP:
		if (cb_info->err_source_id < sizeof(error_code9) / sizeof(error_code9[0])) {
			error_code = &error_code9[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_AFIFO_PARITY_CHECK:
		if (cb_info->err_source_id < sizeof(error_code10) / sizeof(error_code10[0])) {
			error_code = &error_code10[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_FRAME_CRC_CHECK:
		if (cb_info->err_source_id < sizeof(error_code11) / sizeof(error_code11[0])) {
			error_code = &error_code11[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_FIFO_DMA_MISSION:
		if (cb_info->err_source_id < sizeof(error_code12) / sizeof(error_code12[0])) {
			error_code = &error_code12[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_2D_SRAM_LINE_CRC:
		if (cb_info->err_source_id < sizeof(error_code13) / sizeof(error_code13[0])) {
			error_code = &error_code13[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_MISSION:
		if (cb_info->err_source_id < sizeof(error_code14) / sizeof(error_code14[0])) {
			error_code = &error_code14[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION:
		if (cb_info->err_source_id < sizeof(error_code15) / sizeof(error_code15[0])) {
			error_code = &error_code15[cb_info->err_source_id];
		} else {
			vio_err("%s %d ynr undefined error code: %u , error source: %u", __func__, __LINE__,
				cb_info->fchm_err.fchm_err_code, cb_info->err_source_id);
			return -1;
		}
		break;
	default:
		vio_err("%s %d ynr undefined error code :%u", __func__, __LINE__, cb_info->fchm_err.fchm_err_code);
		return -1;
	}
	vio_dbg("%s %d Error code %d: %s (%s)", __func__, __LINE__, cb_info->fchm_err.fchm_err_code,
		 error_code->name, error_code->source_name);
	hobot_ynr_stl_fusa_config(stl, 1);
	if (cb_info->fchm_err.fchm_err_code == YNR_ERROR_CODE_TIME_OUT) {
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 0);
		hobot_ynr_write_register(stl->base_reg, &error_code->register_table[error_code->set_index], 1);
		osal_usleep(10);
		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 1);
	} else {
		hobot_ynr_write_register(stl->base_reg, &error_code->register_table[error_code->set_index], 1);
	}
#ifdef __linux__
	osal_msleep(5);
#else
	osal_msleep(20);
#endif
	hobot_ynr_stl_fusa_config(stl, 0);

	return 0;
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Clear Error Function
 * @retval None
 * @param[in] dev: device
 * @param[in] cb_info: Diagnostic callback information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_ynr_stl_clear_cb(void *dev, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	struct hobot_ynr_stl *stl = (struct hobot_ynr_stl *)dev;
	struct hobot_ynr_stl_error_source *error_code = NULL;
	uint32_t reg;

	vio_dbg("%s %d fchm_err_code:%d", __func__, __LINE__, cb_info->fchm_err.fchm_err_code);
	switch (cb_info->fchm_err.fchm_err_code) {
	case YNR_ERROR_CODE_REG_PARITY:
			error_code = &error_code0[0];
		break;
	case YNR_ERROR_CODE_SIZE_ERROR:
		error_code = &error_code1[0];
		break;
	// case YNR_ERROR_CODE_TIME_OUT:
	// 		hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 1);
	// 		error_code = &error_code2[0];
	// 		vio_info("clear YNR_ERROR_CODE_TIME_OUT done\n");
	// 	break;
	case YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR:
			error_code = &error_code3[0];
		break;
	case YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK:
			error_code = &error_code4[0];
		break;
	case YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR:
			error_code = &error_code5[0];
		break;
	case YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR:
			error_code = &error_code6[0];
		break;
	case YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP:
			error_code = &error_code7[0];
		break;
	case YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP:
			error_code = &error_code8[0];
		break;
	case YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP:
			error_code = &error_code9[0];
		break;
	case YNR_ERROR_CODE_AFIFO_PARITY_CHECK:
			error_code = &error_code10[0];
		break;
	case YNR_ERROR_CODE_FRAME_CRC_CHECK:
			error_code = &error_code11[0];
		break;
	case YNR_ERROR_CODE_FIFO_DMA_MISSION:
			error_code = &error_code12[5];
		break;
	case YNR_ERROR_CODE_2D_SRAM_LINE_CRC:
			error_code = &error_code13[0];
		break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_MISSION:
			error_code = &error_code14[0];
		break;
	case YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION:
			error_code = &error_code15[0];
		break;
	default:
		vio_err("%s %d ynr undefined error code :%u", __func__, __LINE__, cb_info->fchm_err.fchm_err_code);
		return -1;
	}
	vio_dbg("%s %d Clear error code %d: %s (%s)", __func__, __LINE__, cb_info->fchm_err.fchm_err_code,
		 error_code->name, error_code->source_name);
	hobot_ynr_stl_fusa_config(stl, 1);
	hobot_ynr_write_register(stl->base_reg, &error_code->register_table[error_code->status_index], 1);
	reg = hobot_ynr_read_register(stl->base_reg, &error_code->register_table[error_code->status_index]);
	hobot_ynr_stl_fusa_config(stl, 0);
	vio_dbg("%s %d %s - %s reg=0x%x", __func__, __LINE__, error_code->name, error_code->source_name, reg);
	if (reg != 0u)
		return -1;

	vio_selfcheck_complete(&stl->vstl, cb_info->fchm_err.fchm_err_code);

	return 0;
}


#ifdef __QNX__
static s32 ynr_fusa_check_mask(void __iomem *base_reg)
{
	u32 val = 0;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	val |= hobot_ynr_getreg(base_reg + YNR_FUSA_MISSION_INT_MASK2);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	val |= hobot_ynr_getreg(base_reg + YNR_FUSA_MISSION_INT_MASK3);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	val |= hobot_ynr_getreg(base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK0);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	val |= hobot_ynr_getreg(base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK1);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	val |= hobot_ynr_getreg(base_reg + YNR_FIFO_DMA_CMN_MISSION_INT_MASK2);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
	val |= hobot_ynr_getreg(base_reg + YNR_FIFO_DMA_CH_MISSION_INT_MASK0);
	if (val != 0u)
		return -1;
	return 0;
}
# endif
/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief periodic callback
 * @retval None
 * @param[in] dev: device
 * @param[in] cb_info: Diagnostic callback information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_ynr_stl_periodic_check_cb(void *dev, struct diag_cb_info *cb_info)
{
	uint32_t val;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	struct hobot_ynr_stl *stl = (struct hobot_ynr_stl *)dev;

	osal_mutex_lock(&stl->ynr->mlock);
	if(osal_atomic_read(&stl->ynr->open_cnt) != 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason  SYSSW_V_18.4_03
		val = hobot_ynr_getreg(stl->base_reg + YNR_FUSA_FUSA_PASSWORD);
		if (DEFAULT_PASSWD_KEY != val) {
			vio_err("%s %d check faild, val = 0x%x", __func__, __LINE__, val);
			osal_mutex_unlock(&stl->ynr->mlock);
			return -1;
		}
#ifdef __QNX__
		if (ynr_fusa_check_mask(stl->base_reg) != 0) {
			vio_warn("mask check faild\n");
			diag_send_event_software((uint16_t)ModuleId_Ynr0, (uint16_t)EventId_MaskRegErr , (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail);
			osal_mutex_unlock(&stl->ynr->mlock);
			return -1;
		}
#endif
	}
	osal_mutex_unlock(&stl->ynr->mlock);
	return 0;
}
/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief Self-check callback
 * @retval None
 * @param[in] dev: device
 * @param[in] cb_info: Diagnostic callback information
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_ynr_stl_selfcheck_cb(void *dev, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	struct hobot_ynr_stl *stl = (struct hobot_ynr_stl *)dev;

	hobot_ynr_stl_fusa_config(stl, 1);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_REG_PARITY);
	hobot_ynr_write_register(stl->base_reg, &error_code0[0].register_table[error_code0[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_REG_PARITY);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_SIZE_ERROR);
	hobot_ynr_write_register(stl->base_reg, &error_code1[0].register_table[error_code1[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_SIZE_ERROR);
	// hobot_ynr_write_register(stl->base_reg, &ynr_fusa_register_table[YNR_TIME_OUT_INT_MASK], 0);
	// hobot_ynr_write_register(stl->base_reg, &error_code2[0].register_table[error_code2[0].set_index], 1);
	// msleep(5);
	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP);
	hobot_ynr_write_register(stl->base_reg, &error_code7[0].register_table[error_code7[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_2D_SRAM_LINE_CRC);
	hobot_ynr_write_register(stl->base_reg, &error_code13[0].register_table[error_code13[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_2D_SRAM_LINE_CRC);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	if (stl->hw_id == 3u) {
#endif
	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR);
	hobot_ynr_write_register(stl->base_reg, &error_code3[0].register_table[error_code3[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK);
	hobot_ynr_write_register(stl->base_reg, &error_code4[0].register_table[error_code4[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR);
	hobot_ynr_write_register(stl->base_reg, &error_code5[0].register_table[error_code5[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR);
	hobot_ynr_write_register(stl->base_reg, &error_code6[0].register_table[error_code6[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP);
	hobot_ynr_write_register(stl->base_reg, &error_code8[0].register_table[error_code8[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP);
	hobot_ynr_write_register(stl->base_reg, &error_code9[0].register_table[error_code9[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_AFIFO_PARITY_CHECK);
	hobot_ynr_write_register(stl->base_reg, &error_code10[0].register_table[error_code10[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_AFIFO_PARITY_CHECK);
#endif

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_FRAME_CRC_CHECK);
	hobot_ynr_write_register(stl->base_reg, &error_code11[0].register_table[error_code11[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_FRAME_CRC_CHECK);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_MISSION);
	hobot_ynr_write_register(stl->base_reg, &error_code12[5].register_table[error_code12[5].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_FIFO_DMA_MISSION);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_3D_SRAM_EDC_MISSION);
	hobot_ynr_write_register(stl->base_reg, &error_code14[0].register_table[error_code14[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_3D_SRAM_EDC_MISSION);

	vio_selfcheck_init(&stl->vstl, YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION);
	hobot_ynr_write_register(stl->base_reg, &error_code15[0].register_table[error_code15[0].set_index], 1);
	vio_selfcheck_wait(&stl->vstl, YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	}
#endif
#ifdef __linux__
	osal_msleep(5);
#else
	osal_msleep(100);
#endif
	hobot_ynr_stl_fusa_config(stl, 0);

	return 0;
}


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_ynr_stl_probe(uint32_t hw_id)
{
	int32_t ret = 0;
	struct hobot_ynr_stl *stl = NULL;
	struct diag_fusa_register register_info;
	vio_dbg("[YNR%d] %s %d hobot ynr stl init", hw_id, __func__, __LINE__);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason  SYSSW_V_11.5_01
	stl = (struct hobot_ynr_stl *)osal_kzalloc(sizeof(struct hobot_ynr_stl), OSAL_KMALLOC_ATOMIC);
	if (stl == NULL) {
		vio_err("[YNR%d] %s %d allocate memory for ynr stl failed", hw_id, __func__, __LINE__);
		ret = -ENOMEM;
		return ret;
	}

	register_info.module_id = ynr_stl_get_module_id(hw_id);
	register_info.fusa_handler_cb = hobot_ynr_stl_fusa_handler_cb;
	register_info.inject_cb = hobot_ynr_stl_inject_cb;
	register_info.selfcheck_cb = hobot_ynr_stl_selfcheck_cb;
	register_info.clear_cb = hobot_ynr_stl_clear_cb;
	register_info.periodic_check_cb = hobot_ynr_stl_periodic_check_cb;
	register_info.data = (void *)stl;
	stl->hw_id = hw_id;
	stl->hobot_ynr_fusa_enable = hobot_ynr_stl_fusa_config;
	stl->hobot_ynr_cdc_enable = hobot_ynr_cdc_enable;
	stl->hobot_ynr_time_out_enable = hobot_ynr_time_out_enable;
	stl->hobot_ynr_framecrc_enable = hobot_ynr_framecrc_enable;
	if (hobot_ynr_stl_register(stl) != 0) {
		vio_err("[YNR%d] %s %d ynr stl register faild", hw_id, __func__, __LINE__);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason  SYSSW_V_15.1_01
		goto free_resource;
	}
	diag_set_stl_location(ynr_stl_get_module_id(hw_id), (int8_t)KERNEL_SPACE_STL);
	ret = diag_fusa_func_register(&register_info);
	if (ret) {
		vio_err("[YNR%d] %s %d diag_fusa_func_register fail, ret:%d", hw_id, __func__, __LINE__, ret);
		ret = -1;
		hobot_ynr_stl_unregister(stl);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason  SYSSW_V_15.1_01
		goto free_resource;
	}
	g_stl[hw_id] = stl;
	return ret;

free_resource:
	osal_kfree((void *)stl);
	stl = NULL;
	return ret;
}
static void hobot_ynr_stl_remove(uint32_t hw_id)
{
	struct hobot_ynr_stl *stl = g_stl[hw_id];
	if (stl != NULL) {
		(void)diag_fusa_func_unregister(ynr_stl_get_module_id(hw_id));
		hobot_ynr_stl_unregister(stl);
		osal_kfree((void *)stl);
		g_stl[hw_id] = NULL;
		vio_dbg("[YNR%d] %s %d hobot ynr stl exit", hw_id, __func__, __LINE__);
	}
}

/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief YNR STL driver initialization function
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
int __init hobot_ynr_stl_init(void)
{
	s32 ret = 0;
	u32 i, j;

	for (i = 0u; i < YNR_MAX_HW_ID; i++) {
		if (get_ynr_private_dev(i) == NULL)
			continue;
		ret = hobot_ynr_stl_probe(i);
		if (ret < 0) {
			for (j = 0u; j < i; j++)
				hobot_ynr_stl_remove(j);
			vio_err("[YNR%d] %s: failed(%d)\n", i, __func__, ret);
			break;
		}
	}

	return ret;
}
/**
 * @NO{S09E01C04}
 * @ASIL{B}
 * @brief YNR STL driver deregistration function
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
void __exit hobot_ynr_stl_exit(void)
{
	u32 i;

	for (i = 0; i < YNR_MAX_HW_ID; i++)
		hobot_ynr_stl_remove(i);

	vio_info("%s: done\n", __func__);
}
#ifdef __linux__
late_initcall(hobot_ynr_stl_init);
module_exit(hobot_ynr_stl_exit);

MODULE_AUTHOR("Zhang Zhilu<zhilu.zhang@horizon.com>");
MODULE_DESCRIPTION("J6 YNR STL driver");
MODULE_LICENSE("GPL v2");
#endif
