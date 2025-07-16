/** 
 * @file: hobot_ynr_stl.h
 * @
 * @NO{S09E01C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved. 
 */
 
#ifndef HOBOT_YNR_STL_H
#define HOBOT_YNR_STL_H

#include "../../ynr/hobot_dev_ynr.h"


/**
 * @def YNR_BASE_OFFSET
 * YNR_BASE_OFFSET register offset address of YNR
 */
#define YNR_BASE_OFFSET 0x000
/**
 * @def YNR_FIFO_DMA_CMN_BASE_OFFSET
 * YNR_FIFO_DMA_CMN_BASE_OFFSET register offset address of YNR
 */
#define YNR_FIFO_DMA_CMN_BASE_OFFSET YNR_BASE_OFFSET + 0x1000
/**
 * @def YNR_FIFO_DMA_CH_BASE_OFFSET
 * YNR_FIFO_DMA_CH_BASE_OFFSET register offset address of YNR
 */
#define YNR_FIFO_DMA_CH_BASE_OFFSET YNR_BASE_OFFSET + 0x1800
/**
 * @def YNR_FUSA_FUSA_PASSWORD
 * YNR_FUSA_FUSA_PASSWORD register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_FUSA_PASSWORD 0x900
/**
 * @def YNR_FUSA_FUSA_CTRL
 * YNR_FUSA_FUSA_CTRL register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_FUSA_CTRL 0x904
/**
 * @def YNR_FUSA_MISSION_INT_MASK0
 * YNR_FUSA_MISSION_INT_MASK0 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_MASK0 0x908
/**
 * @def YNR_FUSA_MISSION_INT_STATUS_SET0
 * YNR_FUSA_MISSION_INT_STATUS_SET0 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_STATUS_SET0 0x90C
/**
 * @def YNR_FUSA_MISSION_INT_STATUS0
 * YNR_FUSA_MISSION_INT_STATUS0 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_STATUS0 0x910
/**
 * @def YNR_FUSA_MISSION_INT_MASK1
 * YNR_FUSA_MISSION_INT_MASK1 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_MASK1 0x914
/**
 * @def YNR_FUSA_MISSION_INT_STATUS_SET1
 * YNR_FUSA_MISSION_INT_STATUS_SET1 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FUSA_MISSION_INT_STATUS_SET1 0x918
/**
 * @def YNR_FUSA_MISSION_INT_STATUS1
 * YNR_FUSA_MISSION_INT_STATUS1 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_STATUS1 0x91C
/**
 * @def YNR_FUSA_MISSION_INT_MASK2
 * YNR_FUSA_MISSION_INT_MASK2 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_MASK2 0x920
/**
 * @def YNR_FUSA_MISSION_INT_STATUS_SET2
 * YNR_FUSA_MISSION_INT_STATUS_SET2 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FUSA_MISSION_INT_STATUS_SET2 0x924
/**
 * @def YNR_FUSA_MISSION_INT_STATUS2
 * YNR_FUSA_MISSION_INT_STATUS2 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_STATUS2 0x928
/**
 * @def YNR_FUSA_MISSION_INT_MASK3
 * YNR_FUSA_MISSION_INT_MASK3 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_MASK3 0x92C
/**
 * @def YNR_FUSA_MISSION_INT_STATUS_SET3
 * YNR_FUSA_MISSION_INT_STATUS_SET3 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FUSA_MISSION_INT_STATUS_SET3 0x930
/**
 * @def YNR_FUSA_MISSION_INT_STATUS3
 * YNR_FUSA_MISSION_INT_STATUS3 register offset address of YNR FUSA
 * @NO{S09E01C04}
 */
#define YNR_FUSA_MISSION_INT_STATUS3 0x934

/**
 * @def YNR_FIFO_DMA_CMN_PASSWORD
 * YNR_FIFO_DMA_CMN_PASSWORD register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CMN_PASSWORD (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x300)
/**
 * @def YNR_FIFO_DMA_CMN_FUSA_CTRL
 * YNR_FIFO_DMA_CMN_FUSA_CTRL register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CMN_FUSA_CTRL (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x304)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_MASK0
 * YNR_FIFO_DMA_CMN_MISSION_INT_MASK0 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CMN_MISSION_INT_MASK0 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x310)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0
 * YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x320)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0
 * YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x330)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_MASK1
 * YNR_FIFO_DMA_CMN_MISSION_INT_MASK1 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FIFO_DMA_CMN_MISSION_INT_MASK1 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x340)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1
 * YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x350)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1
 * YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x360)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_MASK2
 * YNR_FIFO_DMA_CMN_MISSION_INT_MASK2 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FIFO_DMA_CMN_MISSION_INT_MASK2 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x370)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2
 * YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x380)
/**
 * @def YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2
 * YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2 register offset address of fifo dma cmn
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2 (YNR_FIFO_DMA_CMN_BASE_OFFSET + 0x390)

/**
 * @def YNR_FIFO_DMA_CH_PASSWORD
 * YNR_FIFO_DMA_CH_PASSWORD register offset address of fifo dma ch
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CH_PASSWORD (YNR_FIFO_DMA_CH_BASE_OFFSET + 0x02C)
/**
 * @def YNR_FIFO_DMA_CH_FUSA_CTRL
 * YNR_FIFO_DMA_CH_FUSA_CTRL register offset address of fifo dma ch
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CH_FUSA_CTRL (YNR_FIFO_DMA_CH_BASE_OFFSET + 0x030)
/**
 * @def YNR_FIFO_DMA_CH_MISSION_INT_MASK0
 * YNR_FIFO_DMA_CH_MISSION_INT_MASK0 register offset address of fifo dma ch
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CH_MISSION_INT_MASK0 (YNR_FIFO_DMA_CH_BASE_OFFSET + 0x034)
/**
 * @def YNR_FIFO_DMA_CH_MISSION_INT_STATUS_SET0
 * YNR_FIFO_DMA_CH_MISSION_INT_STATUS_SET0 register offset address of fifo dma ch
 * @NO{S09E01C04}
 */
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define YNR_FIFO_DMA_CH_MISSION_INT_STATUS_SET0 (YNR_FIFO_DMA_CH_BASE_OFFSET + 0x038)
/**
 * @def YNR_FIFO_DMA_CH_MISSION_INT_STATUS0
 * YNR_FIFO_DMA_CH_MISSION_INT_STATUS0 register offset address of fifo dma ch
 * @NO{S09E01C04}
 */
#define YNR_FIFO_DMA_CH_MISSION_INT_STATUS0 (YNR_FIFO_DMA_CH_BASE_OFFSET + 0x03C)

/**
 * @def PASSWD_KEY
 * key character
 * @NO{S09E01C04}
 */
#define PASSWD_KEY		(0x95F2D303u)
/**
 * @def DEFAULT_PASSWD_KEY
 * key character
 * @NO{S09E01C04}
 */
#define DEFAULT_PASSWD_KEY	(0x0badbeefu)

/**
 * @def YNR_ERROR_CODE_REG_PARITY
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_BASE 81u
/**
 * @def YNR_ERROR_CODE_REG_PARITY
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_REG_PARITY (YNR_ERROR_CODE_BASE + 0u)
/**
 * @def YNR_ERROR_CODE_SIZE_ERROR
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_SIZE_ERROR (YNR_ERROR_CODE_BASE + 1u)
/**
 * @def YNR_ERROR_CODE_TIME_OUT
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_TIME_OUT (YNR_ERROR_CODE_BASE + 2u)
/**
 * @def YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_FIFO_DMA_TRANSFER_COUNT_ERROR (YNR_ERROR_CODE_BASE + 3u)
/**
 * @def YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_FIFO_DMA_MUX_ERROR_CHECK (YNR_ERROR_CODE_BASE + 4u)
/**
 * @def YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_FIFO_DMA_DUAL_CHECK_ERROR (YNR_ERROR_CODE_BASE + 5u)
/**
 * @def YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_FIFO_DMA_PARITY_CHECK_ERROR (YNR_ERROR_CODE_BASE + 6u)
/**
 * @def YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_CORE_DUAL_LOCK_STEP (YNR_ERROR_CODE_BASE + 7u)
/**
 * @def YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_AFIFO_AXICLK_DOMAIN_DUAL_LOCK_STEP (YNR_ERROR_CODE_BASE + 8u)
/**
 * @def YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_AFIFO_PIXCLK_DOMAIN_DUAL_LOCK_STEP (YNR_ERROR_CODE_BASE + 9u)
/**
 * @def YNR_ERROR_CODE_AFIFO_PARITY_CHECK
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_AFIFO_PARITY_CHECK (YNR_ERROR_CODE_BASE + 10u)
/**
 * @def YNR_ERROR_CODE_FRAME_CRC_CHECK
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_FRAME_CRC_CHECK (YNR_ERROR_CODE_BASE + 11u)
/**
 * @def YNR_ERROR_CODE_FIFO_DMA_MISSION
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_FIFO_DMA_MISSION (YNR_ERROR_CODE_BASE + 12u)
/**
 * @def YNR_ERROR_CODE_2D_SRAM_LINE_CRC
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_2D_SRAM_LINE_CRC (YNR_ERROR_CODE_BASE + 13u)
/**
 * @def YNR_ERROR_CODE_3D_SRAM_EDC_MISSION
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_3D_SRAM_EDC_MISSION (YNR_ERROR_CODE_BASE + 14u)
/**
 * @def YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION
 * One of the error codes of ynr
 * @NO{S09E01C04}
 */
#define YNR_ERROR_CODE_3D_SRAM_EDC_1BIT_MISSION (YNR_ERROR_CODE_BASE + 15u)

enum hobot_ynr_reg_attr {
	YNR_REG_ATTR_RO, /**< read only */
	YNR_REG_ATTR_RW, /**< readable and writable */
	YNR_REG_ATTR_W1C, /**< write 1 clear */
	YNR_REG_ATTR_HW, /**< hardware */
	YNR_REG_ATTR_WO, /**< write only */
	YNR_REG_ATTR_NUM /**< number of attributes */
};

/**
 * @struct ynr_register_abstraction
 * @brief Abstract description of YNR register.
 * @NO{S09E01C04}
 */
struct ynr_register_abstraction {
	/**
     * @var ynr_register_abstraction::parent_name
     * register name.
     * range:N/A; default: N/A
     */
	char parent_name[64];
	/**
     * @var ynr_register_abstraction::parent_offset
     * Register offset address.
     * range:N/A; default: N/A
     */
	uint32_t parent_offset;
	/**
     * @var ynr_register_abstraction::child_bit_mask
     * subregister mask.
     * range:N/A; default: N/A
     */
	uint32_t child_bit_mask;
	/**
     * @var ynr_register_abstraction::child_bit_start
     * subregister bit start.
     * range:N/A; default: N/A
     */
	uint32_t child_bit_start;
	/**
     * @var ynr_register_abstraction::child_name
     * the name of the subregister.
     * range:N/A; default: N/A
     */
	char child_name[64];
	/**
     * @var ynr_register_abstraction::child_attribute
     * properties of the register.
     * range:N/A; default: N/A
     */
	enum hobot_ynr_reg_attr child_attribute;
	/**
     * @var ynr_register_abstraction::parent_default_value
     * The default value of the register.
     * range:N/A; default: N/A
     */
	uint32_t parent_default_value;
};

/**
 * @struct hobot_ynr_error_source
 * @brief ynr error source description.
 * @NO{S09E01C04}
 */
struct hobot_ynr_error_source {
	/**
     * @var hobot_ynr_error_source::source_max
     * number of error sources.
     * range:N/A; default: N/A
     */
	uint32_t source_max;
	/**
     * @var hobot_ynr_error_source::register_table
     * Registers table.
     * range:N/A; default: N/A
     */
	struct ynr_register_abstraction table;
	/**
     * @var hobot_ynr_error_source::register_index
     * Registers for Fault Source Injection.
     * range:N/A; default: N/A
     */
	uint32_t register_index;
};

/**
 * @enum hobot_ynr_fifo_dma_ch_fusa_register_table_index
 * YNR fifo dma ch register index
 * @NO{S09E01C04}
 */
enum hobot_ynr_fifo_dma_ch_fusa_register_table_index {
	YNR_FIFO_DMA_CH_FIELD_PASSWD, /**< Index of the fifo dma ch register */
	//RESERVED, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_PARITY_INVERT, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_PARITY_FAULT_INJECTION, /**< Index of the fifo dma ch register */
	//RESERVED, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_FAULT_INJECTION_EN, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_PARITY_DECODER_ENABLE, /**< Index of the fifo dma ch register */
	//RESERVED, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_MASK,
	//RESERVED, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_SET, /**< Index of the fifo dma ch register */
	//RESERVED, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_PARITY_ERR_STATUS, /**< Index of the fifo dma ch register */
	YNR_FIFO_DMA_CH_FIELD_MAX_FIFO_DMA_FUSA_REGISETERS /**< Index of the fifo dma ch register */
};

/**
 * @enum hobot_ynr_ynr_fusa_register_table_index
 * YNR fifo dma register index
 * @NO{S09E01C04}
 */
enum hobot_ynr_ynr_fusa_register_table_index {
    YNR_FUSA_PASSWD, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	YNR_SIZE_ERR_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_TIME_OUT_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_OUT_PARITY_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_ADD_REG_PARITY_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_LINE_CRC_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_SRAM_ECC_FAULT_INJECTION_VALUE, /**< Index of the YNR fusa register */
	YNR_SRAM_ECC_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_CORE_DCLS_FAULT_INJECTION_MODE, /**< Index of the YNR fusa register */
	YNR_OUT_PARITY_EN, /**< Index of the YNR fusa register */
	YNR_ADD_REG_PARITY_EN, /**< Index of the YNR fusa register */
	YNR_LINE_CRC_EN, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC_EN, /**< Index of the YNR fusa register */
	YNR_SRAM_ECC_BYPASS, /**< Index of the YNR fusa register */
	YNR_AFIFO_DCLS_EN, /**< Index of the YNR fusa register */
	YNR_CORE_DCLS_EN, /**< Index of the YNR fusa register */
	YNR_PARITY_INVERT, /**< Index of the YNR fusa register */
	YNR_PARITY_FAULT_INJECTION, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	YNR_AFIFO_PARITY_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_AFIFO_PARITY_EN, /**< Index of the YNR fusa register */
	YNR_FAULT_INJECTION_EN, /**< Index of the YNR fusa register */
	YNR_PARITY_DECODER_ENABLE, /**< Index of the YNR fusa register */
	YNR_AFIFO7_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO6_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO5_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO4_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO3_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO2_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO1_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO0_PARITY_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC5_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC4_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC3_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC2_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC1_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC0_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO15_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO14_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO13_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO12_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO11_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO10_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO9_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO8_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO7_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO6_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO5_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO4_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO3_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO2_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO1_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO0_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_ADD_REG_PARITY_ERR_MASK, /**< Index of the YNR fusa register */
	YNR_PARITY_ERR_MASK, /**< Index of the YNR fusa register */
	YNR_AFIFO7_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO6_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO5_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO4_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO3_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO2_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO1_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO0_PARITY_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC5_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC4_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC3_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC2_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC1_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC0_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO15_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO14_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO13_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO12_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO11_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO10_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO9_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO8_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO7_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO6_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO5_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO4_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO3_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO2_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO1_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO0_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_ADD_REG_PARITY_ERR_SET, /**< Index of the YNR fusa register */
	YNR_PARITY_ERR_SET, /**< Index of the YNR fusa register */
	YNR_AFIFO7_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO6_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO5_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO4_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO3_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO2_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO1_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO0_PARITY_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC5_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC4_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC3_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC2_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC1_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_FRAME_CRC0_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO15_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO14_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO13_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO12_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO11_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO10_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO9_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO8_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO7_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO6_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO5_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO4_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO3_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO2_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO1_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_AFIFO0_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_ADD_REG_PARITY_ERR_STATUS, /**< Index of the YNR fusa register */
	YNR_PARITY_ERR_STATUS, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	NR3D_HEIGHT_ERR_INT_MASK, /**< Index of the YNR fusa register */
	NR3D_WIDTH_ERR_INT_MASK, /**< Index of the YNR fusa register */
	NR2D_HEIGHT_ERR_INT_MASK, /**< Index of the YNR fusa register */
	NR2D_WIDTH_ERR_INT_MASK, /**< Index of the YNR fusa register */
	YNR_TIME_OUT_INT_MASK, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC2_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC1_MISSON_MASK, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC0_MISSON_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_MISSION_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_MISSION_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_MISSION_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_MISSION_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_MISSION_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_MISSION_MASK, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_MISSION_MASK, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_MISSION_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_MISSION_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_MISSION_MASK, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_MISSION_MASK, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_MISSION_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_MISSION_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_MISSION_MASK, /**< Index of the YNR fusa register */
	YNR_CORE_DCLS_MISSION_MASK, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	NR3D_HEIGHT_ERR_INT_SET, /**< Index of the YNR fusa register */
	NR3D_WIDTH_ERR_INT_SET, /**< Index of the YNR fusa register */
	NR2D_HEIGHT_ERR_INT_SET, /**< Index of the YNR fusa register */
	NR2D_WIDTH_ERR_INT_SET, /**< Index of the YNR fusa register */
	YNR_TIME_OUT_INT_SET, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC2_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC1_MISSON_SET, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC0_MISSON_SET, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_MISSION_SET, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_MISSION_SET, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_MISSION_SET, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_MISSION_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_MISSION_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_MISSION_SET, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_MISSION_SET, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_MISSION_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_MISSION_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_MISSION_SET, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_MISSION_SET, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_MISSION_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_MISSION_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_MISSION_SET, /**< Index of the YNR fusa register */
	YNR_CORE_DCLS_MISSION_SET, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	NR3D_HEIGHT_ERR_INT_STATUS, /**< Index of the YNR fusa register */
	NR3D_WIDTH_ERR_INT_STATUS, /**< Index of the YNR fusa register */
	NR2D_HEIGHT_ERR_INT_STATUS, /**< Index of the YNR fusa register */
	NR2D_WIDTH_ERR_INT_STATUS, /**< Index of the YNR fusa register */
	YNR_TIME_OUT_INT_STATUS, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC2_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC1_MISSON_STATUS, /**< Index of the YNR fusa register */
	YNR_CORE_LINE_CRC0_MISSON_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_MISSION_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_MISSION_STATUS, /**< Index of the YNR fusa register */
	YNR_CORE_DCLS_MISSION_STATUS, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_LATENT_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_LATENT_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_LATENT_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_LATENT_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_LATENT_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_LATENT_MASK, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_LATENT_MASK, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_LATENT_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_LATENT_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_LATENT_MASK, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_LATENT_MASK, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_LATENT_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_LATENT_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_LATENT_MASK, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_LATENT_SET, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_LATENT_SET, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_LATENT_SET, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_LATENT_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_LATENT_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_LATENT_SET, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_LATENT_SET, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_LATENT_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_LATENT_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_LATENT_SET, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_LATENT_SET, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_LATENT_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_LATENT_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_LATENT_SET, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_LATENT_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_LATENT_STATUS, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_ECC_TYPE_MASK, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_ECC_TYPE_SET, /**< Index of the YNR fusa register */
	//RESERVED, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_UV_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_PRE_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_PIX_BLEND_Y_CUR_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP_NR3D_MR_DESKEW_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_MR_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_MR_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_PRE_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_PRE_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_PRE_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_PRE_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP3_NR3D_WINGEN_CUR_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP2_NR3D_WINGEN_CUR_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP1_NR3D_WINGEN_CUR_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	SP0_NR3D_WINGEN_CUR_ECC_TYPE_STATUS, /**< Index of the YNR fusa register */
	MAX_YNR_FUSA_REGISETERS /**< Number of YNR FUSA registers */
};

/**
 * @enum hobot_ynr_fifo_dma_cmn_fusa_register_table_index
 * YNR fifo dma cmn register index
 * @NO{S09E01C04}
 */
enum hobot_ynr_fifo_dma_cmn_fusa_register_table_index {
	YNR_FIFO_DMA_CMN_FIELD_PASSWD, /**< Index of the fifo dma cmn  register */
	//RESERVED, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PARITY_INVERT, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PARITY_FAULT_INJECTION, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_FIFO_STUCK_FAULT_INJECTION_EN, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_MEM_CRC_FAULT_INJECTION_EN, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_FAULT_INJECTION_EN, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_MUX_FAULT_INJECTION_EN, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_FAULT_INJECTION_EN, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_PA_FAULT_INJECTION_EN, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_FAULT_INJECTION_EN, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PARITY_DECODER_ENABLE, /**< Index of the fifo dma cmn  register */
	//RESERVED, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_MUX_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_PA_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PARITY_ERR_MASK, /**< Index of the fifo dma cmn  register */
	//RESERVED, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_MUX_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_PA_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PARITY_ERR_SET, /**< Index of the fifo dma cmn  register */
	//RESERVED, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_TRANSCNT_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_MUX_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_DUAL_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PE_PA_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_PARITY_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH15_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH14_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH13_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH12_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH11_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH10_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH9_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH8_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH7_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH6_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH5_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH15_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH14_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH13_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH12_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH11_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH10_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH9_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH8_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH7_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH6_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH5_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH4_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH3_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_MEM_CRC_ERR_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH15_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH14_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH13_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH12_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH11_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH10_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH9_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH8_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH7_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH6_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH5_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH15_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH14_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH13_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH12_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH11_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH10_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH9_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH8_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH7_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH6_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH5_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH4_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH3_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_MEM_CRC_ERR_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH15_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH14_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH13_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH12_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH11_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH10_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH9_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH8_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH7_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH6_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH5_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH15_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH14_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH13_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH12_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH11_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH10_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH9_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH8_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH7_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH6_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH5_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH4_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH3_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_MEM_CRC_ERR_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH15_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH14_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH13_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH12_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH11_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH10_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH9_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH8_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH7_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH6_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH5_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH15_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH14_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH13_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH12_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH11_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH10_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH9_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH8_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH7_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH6_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH5_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH4_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH3_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_FIFO_STUCK_MASK, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH15_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH14_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH13_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH12_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH11_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH10_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH9_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH8_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH7_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH6_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH5_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH15_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH14_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH13_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH12_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH11_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH10_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH9_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH8_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH7_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH6_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH5_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH4_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH3_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_FIFO_STUCK_SET, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH15_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH14_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH13_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH12_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH11_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH10_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH9_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH8_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH7_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH6_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH5_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH4_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH3_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH2_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH1_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_RCH0_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH15_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH14_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH13_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH12_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH11_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH10_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH9_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH8_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH7_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH6_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH5_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH4_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH3_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH2_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH1_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_INT_WCH0_FIFO_STUCK_STATUS, /**< Index of the fifo dma cmn  register */
	YNR_FIFO_DMA_CMN_FIELD_MAX_FIFO_DMA_FUSA_REGISETERS /**< Number of fifo dma registers */
};

static struct ynr_register_abstraction const ynr_fusa_register_table[MAX_YNR_FUSA_REGISETERS] = {
    {"PASSWORD",			YNR_FUSA_FUSA_PASSWORD,			    0xFFFFFFFF, 0,  "passwd",							        YNR_REG_ATTR_RW,	0x0badbeef},
	//{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x80000000, 31, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x40000000, 30, "ynr_size_err_fault_injection_en",		    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x20000000, 29, "ynr_time_out_fault_injection_en",		    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x10000000, 28, "ynr_out_parity_fault_injection_en",		YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x08000000, 27, "ynr_add_reg_parity_fault_injection_en",	YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x04000000, 26, "ynr_line_crc_fault_injection_en",		    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x02000000, 25, "ynr_frame_crc_fault_injection_en",		    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x01800000, 23, "ynr_sram_ecc_fault_injection_value ",	    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00400000, 22, "ynr_sram_ecc_fault_injection_en",		    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00300000, 20, "ynr_core_dcls_fault_injection_mode",	    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00080000, 19, "ynr_out_parity_en",						YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00040000, 18, "ynr_add_reg_parity_en",					YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00020000, 17, "ynr_line_crc_en",						    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00010000, 16, "ynr_frame_crc_en",						    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00008000, 15, "ynr_sram_ecc_bypass",					    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00004000, 14, "ynr_afifo_dcls_en",						YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00002000, 13, "ynr_core_dcls_en",						    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00001000, 12, "parity_invert",							YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00000F00, 8,  "parity_fault_injection",				    YNR_REG_ATTR_RW,	0x00000000},
	//{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x000000F0, 4,  "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00000008, 3,  "ynr_afifo_parity_fault_injection_en",	    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00000004, 2,  "ynr_afifo_parity_en",					    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00000002, 1,  "fault_injection_en",					    YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",			YNR_FUSA_FUSA_CTRL,					0x00000001, 0,  "parity_decoder_enable",					YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x80000000, 31, "ynr_afifo7_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x40000000, 30, "ynr_afifo6_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x20000000, 29, "ynr_afifo5_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x10000000, 28, "ynr_afifo4_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x08000000, 27, "ynr_afifo3_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x04000000, 26, "ynr_afifo2_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x02000000, 25, "ynr_afifo1_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x01000000, 24, "ynr_afifo0_parity_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00800000, 23, "ynr_frame_crc5_misson_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00400000, 22, "ynr_frame_crc4_misson_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00200000, 21, "ynr_frame_crc3_misson_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00100000, 20, "ynr_frame_crc2_misson_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00080000, 19, "ynr_frame_crc1_misson_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00040000, 18, "ynr_frame_crc0_misson_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00020000, 17, "ynr_afifo15_dcls_mission_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00010000, 16, "ynr_afifo14_dcls_mission_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00008000, 15, "ynr_afifo13_dcls_mission_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00004000, 14, "ynr_afifo12_dcls_mission_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00002000, 13, "ynr_afifo11_dcls_mission_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00001000, 12, "ynr_afifo10_dcls_mission_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000800, 11, "ynr_afifo9_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000400, 10, "ynr_afifo8_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000200, 9,  "ynr_afifo7_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000100, 8,  "ynr_afifo6_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000080, 7,  "ynr_afifo5_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000040, 6,  "ynr_afifo4_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000020, 5,  "ynr_afifo3_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000010, 4,  "ynr_afifo2_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000008, 3,  "ynr_afifo1_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000004, 2,  "ynr_afifo0_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000002, 1,  "ynr_add_reg_parity_err_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",		YNR_FUSA_MISSION_INT_MASK0,			0x00000001, 0,  "parity_err_mask",						    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x80000000, 31, "ynr_afifo7_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x40000000, 30, "ynr_afifo6_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x20000000, 29, "ynr_afifo5_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x10000000, 28, "ynr_afifo4_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x08000000, 27, "ynr_afifo3_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x04000000, 26, "ynr_afifo2_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x02000000, 25, "ynr_afifo1_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x01000000, 24, "ynr_afifo0_parity_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00800000, 23, "ynr_frame_crc5_misson_set",				YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00400000, 22, "ynr_frame_crc4_misson_set",				YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00200000, 21, "ynr_frame_crc3_misson_set",				YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00100000, 20, "ynr_frame_crc2_misson_set",				YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00080000, 19, "ynr_frame_crc1_misson_set",				YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00040000, 18, "ynr_frame_crc0_misson_set",				YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00020000, 17, "ynr_afifo15_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00010000, 16, "ynr_afifo14_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00008000, 15, "ynr_afifo13_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00004000, 14, "ynr_afifo12_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00002000, 13, "ynr_afifo11_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00001000, 12, "ynr_afifo10_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000800, 11, "ynr_afifo9_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000400, 10, "ynr_afifo8_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000200, 9,  "ynr_afifo7_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000100, 8,  "ynr_afifo6_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000080, 7,  "ynr_afifo5_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000040, 6,  "ynr_afifo4_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000020, 5,  "ynr_afifo3_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000010, 4,  "ynr_afifo2_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000008, 3,  "ynr_afifo1_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000004, 2,  "ynr_afifo0_dcls_mission_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000002, 1,  "ynr_add_reg_parity_err_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",YNR_FUSA_MISSION_INT_STATUS_SET0,	0x00000001, 0,  "parity_err_set",						    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x80000000, 31, "ynr_afifo7_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x40000000, 30, "ynr_afifo6_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x20000000, 29, "ynr_afifo5_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x10000000, 28, "ynr_afifo4_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x08000000, 27, "ynr_afifo3_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x04000000, 26, "ynr_afifo2_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x02000000, 25, "ynr_afifo1_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x01000000, 24, "ynr_afifo0_parity_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00800000, 23, "ynr_frame_crc5_misson_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00400000, 22, "ynr_frame_crc4_misson_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00200000, 21, "ynr_frame_crc3_misson_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00100000, 20, "ynr_frame_crc2_misson_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00080000, 19, "ynr_frame_crc1_misson_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00040000, 18, "ynr_frame_crc0_misson_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00020000, 17, "ynr_afifo15_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00010000, 16, "ynr_afifo14_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00008000, 15, "ynr_afifo13_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00004000, 14, "ynr_afifo12_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00002000, 13, "ynr_afifo11_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00001000, 12, "ynr_afifo10_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000800, 11, "ynr_afifo9_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000400, 10, "ynr_afifo8_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000200, 9,  "ynr_afifo7_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000100, 8,  "ynr_afifo6_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000080, 7,  "ynr_afifo5_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000040, 6,  "ynr_afifo4_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000020, 5,  "ynr_afifo3_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000010, 4,  "ynr_afifo2_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000008, 3,  "ynr_afifo1_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000004, 2,  "ynr_afifo0_dcls_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000002, 1,  "ynr_add_reg_parity_err_status",			YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",	YNR_FUSA_MISSION_INT_STATUS0,		0x00000001, 0,  "parity_err_status",						YNR_REG_ATTR_W1C,	0x00000000},
	//{"MIssionIntMask1",	YNR_FUSA_MISSION_INT_MASK1,			0xFF800000, 23, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00400000, 22, "nr3d_height_err_int_mask",				    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00200000, 21, "nr3d_width_err_int_mask",				    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00100000, 20, "nr2d_height_err_int_mask",				    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00080000, 19, "nr2d_width_err_int_mask",				    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00040000, 18, "ynr_time_out_int_mask",					YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00020000, 17, "ynr_core_line_crc2_misson_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00010000, 16, "ynr_core_line_crc1_misson_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00008000, 15, "ynr_core_line_crc0_misson_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00004000, 14, "sp_nr3d_pix_blend_uv_mission_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00002000, 13, "sp_nr3d_pix_blend_y_pre_mission_mask",	    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00001000, 12, "sp_nr3d_pix_blend_y_cur_mission_mask",	    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000800, 11, "sp_nr3d_mr_deskew_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000400, 10, "sp1_nr3d_wingen_mr_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000200, 9,  "sp0_nr3d_wingen_mr_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000100, 8,  "sp3_nr3d_wingen_pre_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000080, 7,  "sp2_nr3d_wingen_pre_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000040, 6,  "sp1_nr3d_wingen_pre_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000020, 5,  "sp0_nr3d_wingen_pre_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000010, 4,  "sp3_nr3d_wingen_cur_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000008, 3,  "sp2_nr3d_wingen_cur_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000004, 2,  "sp1_nr3d_wingen_cur_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000002, 1,  "sp0_nr3d_wingen_cur_mission_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",		YNR_FUSA_MISSION_INT_MASK1,			0x00000001, 0,  "ynr_core_dcls_mission_mask",			    YNR_REG_ATTR_RW,	0x00000000},
	//{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0xFF800000, 23, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00400000, 22, "nr3d_height_err_int_set",				    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00200000, 21, "nr3d_width_err_int_set",				    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00100000, 20, "nr2d_height_err_int_set",				    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00080000, 19, "nr2d_width_err_int_set",				    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00040000, 18, "ynr_time_out_int_set",					    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00020000, 17, "ynr_core_line_crc2_misson_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00010000, 16, "ynr_core_line_crc1_misson_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00008000, 15, "ynr_core_line_crc0_misson_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00004000, 14, "sp_nr3d_pix_blend_uv_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00002000, 13, "sp_nr3d_pix_blend_y_pre_mission_set",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00001000, 12, "sp_nr3d_pix_blend_y_cur_mission_set",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000800, 11, "sp_nr3d_mr_deskew_mission_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000400, 10, "sp1_nr3d_wingen_mr_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000200, 9,  "sp0_nr3d_wingen_mr_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000100, 8,  "sp3_nr3d_wingen_pre_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000080, 7,  "sp2_nr3d_wingen_pre_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000040, 6,  "sp1_nr3d_wingen_pre_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000020, 5,  "sp0_nr3d_wingen_pre_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000010, 4,  "sp3_nr3d_wingen_cur_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000008, 3,  "sp2_nr3d_wingen_cur_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000004, 2,  "sp1_nr3d_wingen_cur_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000002, 1,  "sp0_nr3d_wingen_cur_mission_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",YNR_FUSA_MISSION_INT_STATUS_SET1,	0x00000001, 0,  "ynr_core_dcls_mission_set",				YNR_REG_ATTR_WO,	0x00000000},
	//{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0xFF800000, 23, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00400000, 22, "nr3d_height_err_int_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00200000, 21, "nr3d_width_err_int_status",				YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00100000, 20, "nr2d_height_err_int_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00080000, 19, "nr2d_width_err_int_status",				YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00040000, 18, "ynr_time_out_int_status",				    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00020000, 17, "ynr_core_line_crc2_misson_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00010000, 16, "ynr_core_line_crc1_misson_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00008000, 15, "ynr_core_line_crc0_misson_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00004000, 14, "sp_nr3d_pix_blend_uv_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00002000, 13, "sp_nr3d_pix_blend_y_pre_mission_status",   YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00001000, 12, "sp_nr3d_pix_blend_y_cur_mission_status",   YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000800, 11, "sp_nr3d_mr_deskew_mission_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000400, 10, "sp1_nr3d_wingen_mr_mission_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000200, 9,  "sp0_nr3d_wingen_mr_mission_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000100, 8,  "sp3_nr3d_wingen_pre_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000080, 7,  "sp2_nr3d_wingen_pre_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000040, 6,  "sp1_nr3d_wingen_pre_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000020, 5,  "sp0_nr3d_wingen_pre_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000010, 4,  "sp3_nr3d_wingen_cur_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000008, 3,  "sp2_nr3d_wingen_cur_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000004, 2,  "sp1_nr3d_wingen_cur_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000002, 1,  "sp0_nr3d_wingen_cur_mission_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",	YNR_FUSA_MISSION_INT_STATUS1,		0x00000001, 0,  "ynr_core_dcls_mission_status",			    YNR_REG_ATTR_W1C,	0x00000000},
	//{"MIssionIntMask2",	YNR_FUSA_MISSION_INT_MASK2,			0xFFFFC000, 14, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00002000, 13, "sp_nr3d_pix_blend_uv_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00001000, 12, "sp_nr3d_pix_blend_y_pre_latent_mask",	    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000800, 11, "sp_nr3d_pix_blend_y_cur_latent_mask",	    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000400, 10, "sp_nr3d_mr_deskew_latent_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000200, 9,  "sp1_nr3d_wingen_mr_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000100, 8,  "sp0_nr3d_wingen_mr_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000080, 7,  "sp3_nr3d_wingen_pre_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000040, 6,  "sp2_nr3d_wingen_pre_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000020, 5,  "sp1_nr3d_wingen_pre_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000010, 4,  "sp0_nr3d_wingen_pre_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000008, 3,  "sp3_nr3d_wingen_cur_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000004, 2,  "sp2_nr3d_wingen_cur_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000002, 1,  "sp1_nr3d_wingen_cur_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",		YNR_FUSA_MISSION_INT_MASK2,			0x00000001, 0,  "sp0_nr3d_wingen_cur_latent_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	//{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0xFFFFC000, 14, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00002000, 13, "sp_nr3d_pix_blend_uv_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00001000, 12, "sp_nr3d_pix_blend_y_pre_latent_set",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000800, 11, "sp_nr3d_pix_blend_y_cur_latent_set",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000400, 10, "sp_nr3d_mr_deskew_latent_set",			    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000200, 9,  "sp1_nr3d_wingen_mr_latent_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000100, 8,  "sp0_nr3d_wingen_mr_latent_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000080, 7,  "sp3_nr3d_wingen_pre_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000040, 6,  "sp2_nr3d_wingen_pre_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000020, 5,  "sp1_nr3d_wingen_pre_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000010, 4,  "sp0_nr3d_wingen_pre_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000008, 3,  "sp3_nr3d_wingen_cur_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000004, 2,  "sp2_nr3d_wingen_cur_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000002, 1,  "sp1_nr3d_wingen_cur_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",YNR_FUSA_MISSION_INT_STATUS_SET2,	0x00000001, 0,  "sp0_nr3d_wingen_cur_latent_set",		    YNR_REG_ATTR_WO,	0x00000000},
	//{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0xFFFFC000, 14, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00002000, 13, "sp_nr3d_pix_blend_uv_latent_status",	    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00001000, 12, "sp_nr3d_pix_blend_y_pre_latent_status",	YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000800, 11, "sp_nr3d_pix_blend_y_cur_latent_status",	YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000400, 10, "sp_nr3d_mr_deskew_latent_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000200, 9,  "sp1_nr3d_wingen_mr_latent_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000100, 8,  "sp0_nr3d_wingen_mr_latent_status",		    YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000080, 7,  "sp3_nr3d_wingen_pre_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000040, 6,  "sp2_nr3d_wingen_pre_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000020, 5,  "sp1_nr3d_wingen_pre_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000010, 4,  "sp0_nr3d_wingen_pre_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000008, 3,  "sp3_nr3d_wingen_cur_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000004, 2,  "sp2_nr3d_wingen_cur_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000002, 1,  "sp1_nr3d_wingen_cur_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",	YNR_FUSA_MISSION_INT_STATUS2,		0x00000001, 0,  "sp0_nr3d_wingen_cur_latent_status",		YNR_REG_ATTR_W1C,	0x00000000},
	//{"MIssionIntMask3",	YNR_FUSA_MISSION_INT_MASK3,			0xF0000000, 28, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x0C000000, 26, "sp_nr3d_pix_blend_uv_ecc_type_mask",	    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x03000000, 24, "sp_nr3d_pix_blend_y_pre_ecc_type_mask",	YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00C00000, 22, "sp_nr3d_pix_blend_y_cur_ecc_type_mask",	YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00300000, 20, "sp_nr3d_mr_deskew_ecc_type_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x000C0000, 18, "sp1_nr3d_wingen_mr_ecc_type_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00030000, 16, "sp0_nr3d_wingen_mr_ecc_type_mask",		    YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x0000C000, 14, "sp3_nr3d_wingen_pre_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00003000, 12, "sp2_nr3d_wingen_pre_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00000C00, 10, "sp1_nr3d_wingen_pre_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00000300, 8,  "sp0_nr3d_wingen_pre_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x000000C0, 6,  "sp3_nr3d_wingen_cur_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00000030, 4,  "sp2_nr3d_wingen_cur_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x0000000C, 2,  "sp1_nr3d_wingen_cur_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask3",		YNR_FUSA_MISSION_INT_MASK3,			0x00000003, 0,  "sp0_nr3d_wingen_cur_ecc_type_mask",		YNR_REG_ATTR_RW,	0x00000000},
	//{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0xF0000000, 28, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x0C000000, 26, "sp_nr3d_pix_blend_uv_ecc_type_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x03000000, 24, "sp_nr3d_pix_blend_y_pre_ecc_type_set",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00C00000, 22, "sp_nr3d_pix_blend_y_cur_ecc_type_set",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00300000, 20, "sp_nr3d_mr_deskew_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x000C0000, 18, "sp1_nr3d_wingen_mr_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00030000, 16, "sp0_nr3d_wingen_mr_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x0000C000, 14, "sp3_nr3d_wingen_pre_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00003000, 12, "sp2_nr3d_wingen_pre_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00000C00, 10, "sp1_nr3d_wingen_pre_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00000300, 8,  "sp0_nr3d_wingen_pre_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x000000C0, 6,  "sp3_nr3d_wingen_cur_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00000030, 4,  "sp2_nr3d_wingen_cur_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x0000000C, 2,  "sp1_nr3d_wingen_cur_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet3",YNR_FUSA_MISSION_INT_STATUS_SET3,	0x00000003, 0,  "sp0_nr3d_wingen_cur_ecc_type_set",		    YNR_REG_ATTR_WO,	0x00000000},
	//{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0xF0000000, 28, "reserved",								    YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x0C000000, 26, "sp_nr3d_pix_blend_uv_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x03000000, 24, "sp_nr3d_pix_blend_y_pre_ecc_type_status",  YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00C00000, 22, "sp_nr3d_pix_blend_y_cur_ecc_type_status",  YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00300000, 20, "sp_nr3d_mr_deskew_ecc_type_status",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x000C0000, 18, "sp1_nr3d_wingen_mr_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00030000, 16, "sp0_nr3d_wingen_mr_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x0000C000, 14, "sp3_nr3d_wingen_pre_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00003000, 12, "sp2_nr3d_wingen_pre_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00000C00, 10, "sp1_nr3d_wingen_pre_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00000300, 8,  "sp0_nr3d_wingen_pre_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x000000C0, 6,  "sp3_nr3d_wingen_cur_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00000030, 4,  "sp2_nr3d_wingen_cur_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x0000000C, 2,  "sp1_nr3d_wingen_cur_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus3",	YNR_FUSA_MISSION_INT_STATUS3,		0x00000003, 0,  "sp0_nr3d_wingen_cur_ecc_type_status",	    YNR_REG_ATTR_WO,	0x00000000}
};

static struct ynr_register_abstraction const fifo_dma_cmn_fusa_register_table[YNR_FIFO_DMA_CMN_FIELD_MAX_FIFO_DMA_FUSA_REGISETERS] = {
    {"PASSWORD",				YNR_FIFO_DMA_CMN_PASSWORD,					0xFFFFFFFF, 0,  "passwd",							YNR_REG_ATTR_RW,	0x0badbeef},
	//{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0xFFFFE000, 13, "reserved",							YNR_REG_ATTR_RO,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00001000, 12, "parity_invert",					YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000F00, 8,  "parity_fault_injection",			YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000080, 7,  "fifo_stuck_fault_injection_en",	YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000040, 6,  "mem_crc_fault_injection_en",		YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000020, 5,  "pe_transcnt_fault_injection_en",	YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000010, 4,  "pe_mux_fault_injection_en",		YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000008, 3,  "pe_dual_fault_injection_en",		YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000004, 2,  "pe_pa_fault_injection_en",			YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000002, 1,  "fault_injection_en",				YNR_REG_ATTR_RW,	0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CMN_FUSA_CTRL,					0x00000001, 0,  "parity_decoder_enable",			YNR_REG_ATTR_RW,	0x00000000},
	//{"MIssionIntMask0",		YNR_FIFO_DMA_CMN_MISSION_INT_MASK0,			0xFFFFFFE0, 5,  "reserved",							YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntMask0",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK0,			0x00000010, 4,  "pe_transcnt_err_mask",				YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK0,			0x00000008, 3,  "pe_mux_err_mask",					YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK0,			0x00000004, 2,  "pe_dual_err_mask",					YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK0,			0x00000002, 1,  "pe_pa_err_mask",					YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask0",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK0,			0x00000001, 0,  "parity_err_mask",					YNR_REG_ATTR_RW,	0x00000000},
	//{"MIssionIntStatusSet0",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0,	0xFFFFFFE0, 5,  "reserved",							YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatusSet0",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0,	0x00000010, 4,  "pe_transcnt_err_set",				YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0,	0x00000008, 3,  "pe_mux_err_set",					YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0,	0x00000004, 2,  "pe_dual_err_set",					YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0,	0x00000002, 1,  "pe_pa_err_set",					YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet0",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET0,	0x00000001, 0,  "parity_err_set",					YNR_REG_ATTR_WO,	0x00000000},
	//{"MIssionIntStatus0",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0,		0xFFFFFFE0, 5,  "reserved",							YNR_REG_ATTR_RO,	0x00000000},
	{"MIssionIntStatus0",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0,		0x00000010, 4,  "pe_transcnt_err_status",			YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0,		0x00000008, 3,  "pe_mux_err_status",				YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0,		0x00000004, 2,  "pe_dual_err_status",				YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0,		0x00000002, 1,  "pe_pa_err_status",					YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus0",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS0,		0x00000001, 0,  "parity_err_status",				YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x80000000, 31, "int_rch15_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x40000000, 30, "int_rch14_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x20000000, 29, "int_rch13_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x10000000, 28, "int_rch12_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x08000000, 27, "int_rch11_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x04000000, 26, "int_rch10_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x02000000, 25, "int_rch9_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x01000000, 24, "int_rch8_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00800000, 23, "int_rch7_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00400000, 22, "int_rch6_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00200000, 21, "int_rch5_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00100000, 20, "int_rch4_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00080000, 19, "int_rch3_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00040000, 18, "int_rch2_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00020000, 17, "int_rch1_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00010000, 16, "int_rch0_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00008000, 15, "int_wch15_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00004000, 14, "int_wch14_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00002000, 13, "int_wch13_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00001000, 12, "int_wch12_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000800, 11, "int_wch11_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000400, 10, "int_wch10_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000200, 9,  "int_wch9_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000100, 8,  "int_wch8_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000080, 7,  "int_wch7_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000040, 6,  "int_wch6_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000020, 5,  "int_wch5_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000010, 4,  "int_wch4_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000008, 3,  "int_wch3_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000004, 2,  "int_wch2_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000002, 1,  "int_wch1_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask1",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK1,			0x00000001, 0,  "int_wch0_mem_crc_err_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x80000000, 31, "int_rch15_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x40000000, 30, "int_rch14_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x20000000, 29, "int_rch13_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x10000000, 28, "int_rch12_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x08000000, 27, "int_rch11_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x04000000, 26, "int_rch10_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x02000000, 25, "int_rch9_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x01000000, 24, "int_rch8_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00800000, 23, "int_rch7_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00400000, 22, "int_rch6_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00200000, 21, "int_rch5_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00100000, 20, "int_rch4_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00080000, 19, "int_rch3_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00040000, 18, "int_rch2_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00020000, 17, "int_rch1_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00010000, 16, "int_rch0_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00008000, 15, "int_wch15_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00004000, 14, "int_wch14_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00002000, 13, "int_wch13_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00001000, 12, "int_wch12_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000800, 11, "int_wch11_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000400, 10, "int_wch10_mem_crc_err_set",		YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000200, 9,  "int_wch9_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000100, 8,  "int_wch8_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000080, 7,  "int_wch7_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000040, 6,  "int_wch6_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000020, 5,  "int_wch5_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000010, 4,  "int_wch4_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000008, 3,  "int_wch3_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000004, 2,  "int_wch2_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000002, 1,  "int_wch1_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet1",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET1,	0x00000001, 0,  "int_wch0_mem_crc_err_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x80000000, 31, "int_rch15_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x40000000, 30, "int_rch14_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x20000000, 29, "int_rch13_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x10000000, 28, "int_rch12_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x08000000, 27, "int_rch11_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x04000000, 26, "int_rch10_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x02000000, 25, "int_rch9_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x01000000, 24, "int_rch8_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00800000, 23, "int_rch7_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00400000, 22, "int_rch6_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00200000, 21, "int_rch5_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00100000, 20, "int_rch4_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00080000, 19, "int_rch3_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00040000, 18, "int_rch2_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00020000, 17, "int_rch1_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00010000, 16, "int_rch0_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00008000, 15, "int_wch15_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00004000, 14, "int_wch14_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00002000, 13, "int_wch13_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00001000, 12, "int_wch12_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000800, 11, "int_wch11_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000400, 10, "int_wch10_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000200, 9,  "int_wch9_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000100, 8,  "int_wch8_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000080, 7,  "int_wch7_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000040, 6,  "int_wch6_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000020, 5,  "int_wch5_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000010, 4,  "int_wch4_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000008, 3,  "int_wch3_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000004, 2,  "int_wch2_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000002, 1,  "int_wch1_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus1",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS1,		0x00000001, 0,  "int_wch0_mem_crc_err_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x80000000, 31, "int_rch15_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x40000000, 30, "int_rch14_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x20000000, 29, "int_rch13_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x10000000, 28, "int_rch12_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x08000000, 27, "int_rch11_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x04000000, 26, "int_rch10_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x02000000, 25, "int_rch9_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x01000000, 24, "int_rch8_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00800000, 23, "int_rch7_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00400000, 22, "int_rch6_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00200000, 21, "int_rch5_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00100000, 20, "int_rch4_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00080000, 19, "int_rch3_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00040000, 18, "int_rch2_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00020000, 17, "int_rch1_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00010000, 16, "int_rch0_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00008000, 15, "int_wch15_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00004000, 14, "int_wch14_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00002000, 13, "int_wch13_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00001000, 12, "int_wch12_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000800, 11, "int_wch11_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000400, 10, "int_wch10_fifo_stuck_mask",		YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000200, 9,  "int_wch9_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000100, 8,  "int_wch8_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000080, 7,  "int_wch7_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000040, 6,  "int_wch6_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000020, 5,  "int_wch5_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000010, 4,  "int_wch4_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000008, 3,  "int_wch3_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000004, 2,  "int_wch2_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000002, 1,  "int_wch1_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntMask2",			YNR_FIFO_DMA_CMN_MISSION_INT_MASK2,			0x00000001, 0,  "int_wch0_fifo_stuck_mask",			YNR_REG_ATTR_RW,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x80000000, 31, "int_rch15_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x40000000, 30, "int_rch14_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x20000000, 29, "int_rch13_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x10000000, 28, "int_rch12_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x08000000, 27, "int_rch11_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x04000000, 26, "int_rch10_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x02000000, 25, "int_rch9_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x01000000, 24, "int_rch8_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00800000, 23, "int_rch7_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00400000, 22, "int_rch6_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00200000, 21, "int_rch5_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00100000, 20, "int_rch4_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00080000, 19, "int_rch3_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00040000, 18, "int_rch2_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00020000, 17, "int_rch1_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00010000, 16, "int_rch0_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00008000, 15, "int_wch15_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00004000, 14, "int_wch14_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00002000, 13, "int_wch13_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00001000, 12, "int_wch12_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000800, 11, "int_wch11_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000400, 10, "int_wch10_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000200, 9,  "int_wch9_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000100, 8,  "int_wch8_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000080, 7,  "int_wch7_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000040, 6,  "int_wch6_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000020, 5,  "int_wch5_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000010, 4,  "int_wch4_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000008, 3,  "int_wch3_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000004, 2,  "int_wch2_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000002, 1,  "int_wch1_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatusSet2",	YNR_FIFO_DMA_CMN_MISSION_INT_STATUS_SET2,	0x00000001, 0,  "int_wch0_fifo_stuck_set",			YNR_REG_ATTR_WO,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x80000000, 31, "int_rch15_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x40000000, 30, "int_rch14_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x20000000, 29, "int_rch13_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x10000000, 28, "int_rch12_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x08000000, 27, "int_rch11_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x04000000, 26, "int_rch10_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x02000000, 25, "int_rch9_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x01000000, 24, "int_rch8_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00800000, 23, "int_rch7_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00400000, 22, "int_rch6_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00200000, 21, "int_rch5_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00100000, 20, "int_rch4_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00080000, 19, "int_rch3_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00040000, 18, "int_rch2_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00020000, 17, "int_rch1_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00010000, 16, "int_rch0_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00008000, 15, "int_wch15_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00004000, 14, "int_wch14_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00002000, 13, "int_wch13_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00001000, 12, "int_wch12_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000800, 11, "int_wch11_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000400, 10, "int_wch10_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000200, 9,  "int_wch9_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000100, 8,  "int_wch8_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000080, 7,  "int_wch7_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000040, 6,  "int_wch6_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000020, 5,  "int_wch5_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000010, 4,  "int_wch4_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000008, 3,  "int_wch3_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000004, 2,  "int_wch2_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000002, 1,  "int_wch1_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000},
	{"MIssionIntStatus2",		YNR_FIFO_DMA_CMN_MISSION_INT_STATUS2,		0x00000001, 0,  "int_wch0_fifo_stuck_status",		YNR_REG_ATTR_W1C,	0x00000000}
};

static struct ynr_register_abstraction const fifo_dma_ch_fusa_register_table[YNR_FIFO_DMA_CH_FIELD_MAX_FIFO_DMA_FUSA_REGISETERS] = {
    {"PASSWORD",				YNR_FIFO_DMA_CH_PASSWORD,                   0xFFFFFFFF, 0,  "passwd",					YNR_REG_ATTR_RW, 0x00000000},
	//{"FUSA_CTRL",				YNR_FIFO_DMA_CH_FUSA_CTRL,                  0xFFFFE000, 13, "reserved",					YNR_REG_ATTR_RO, 0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CH_FUSA_CTRL,                  0x00001000, 12, "parity_invert",			YNR_REG_ATTR_RW, 0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CH_FUSA_CTRL,                  0x00000F00, 8,  "parity_fault_injection",	YNR_REG_ATTR_RW, 0x00000000},
	//{"FUSA_CTRL",				YNR_FIFO_DMA_CH_FUSA_CTRL,                  0x000000FC, 2,  "reserved",					YNR_REG_ATTR_RO, 0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CH_FUSA_CTRL,                  0x00000002, 1,  "fault_injection_en",		YNR_REG_ATTR_RW, 0x00000000},
	{"FUSA_CTRL",				YNR_FIFO_DMA_CH_FUSA_CTRL,                  0x00000001, 0,  "parity_decoder_enable",	YNR_REG_ATTR_RW, 0x00000000},
	//{"MIssionIntMask0",		YNR_FIFO_DMA_CH_MISSION_INT_MASK0,          0xFFFFFFFE, 1,  "reserved",					YNR_REG_ATTR_RO, 0x00000000},
	{"MIssionIntMask0",			YNR_FIFO_DMA_CH_MISSION_INT_MASK0,          0x00000001, 0,  "parity_err_mask",			YNR_REG_ATTR_RW, 0x00000000},
	//{"MIssionIntStatusSet0",	YNR_FIFO_DMA_CH_MISSION_INT_STATUS_SET0,    0xFFFFFFFE, 1,  "reserved",					YNR_REG_ATTR_RO, 0x00000000},
	{"MIssionIntStatusSet0", 	YNR_FIFO_DMA_CH_MISSION_INT_STATUS_SET0,    0x00000001, 0,  "parity_err_set",			YNR_REG_ATTR_WO, 0x00000000},
	//{"MIssionIntStatus0",	 	YNR_FIFO_DMA_CH_MISSION_INT_STATUS0,        0xFFFFFFFE, 1,  "reserved",					YNR_REG_ATTR_RO, 0x00000000},
	{"MIssionIntStatus0",	 	YNR_FIFO_DMA_CH_MISSION_INT_STATUS0,        0x00000001, 0, 	"parity_err_status",		YNR_REG_ATTR_W1C, 0x00000000}

};

#endif /*HOBOT_YNR_STL_H*/