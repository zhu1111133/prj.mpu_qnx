/**
 * @file: hobot_cim_stl.h
 * @
 * @NO{S10E04C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef HOBOT_CIM_JPLUS_STL_H
#define HOBOT_CIM_JPLUS_STL_H

#include "vio_hw_common_api.h"

#define CIM_STL_PASSWD				0x95F2D303u
#define CIM_STL_DEF_PASSWD			0xbadbeefu

#define CIM_MISSION_INT				(21u)
#define CIM_IPI_MISSION_INT			(22u)
#define ISP_ROI_MISSION_INT			(23u)
#define ROI_MISSION_INT				(24u)
#define EMB_MISSION_INT				(25u)
#define DEC_MISSION_INT				(26u)
#define DPC_MISSION_INT				(27u)
#define RGBIR_MISSION_INT			(28u)
#define RAWS_MISSION_INT			(29u)
#define CPD_MISSION_INT				(30u)
#define CPD_DCLS_MISSION_INT			(31u)
#define DEC_DCLS_MISSION_INT			(32u)
#define RAWS_DCLS_MISSION_INT			(33u)
#define RGBIR_DCLS_MISSION_INT			(34u)
#define DPC_DCLS_MISSION_INT			(35u)
#define EMB_DCLS_MISSION_INT			(36u)
#define ISP_ROI_DCLS_MISSION_INT		(37u)
#define ROI_DCLS_MISSION_INT			(38u)
#define RAWS_MEM_CRC_MISSION_INT		(39u)
#define RGBIR_MEM_CRC_MISSION_INT		(40u)
#define IPI_MEM_CRC_MISSION_INT			(41u)
#define DPC_MEM_CRC_MISSION_INT			(42u)
#define CIM_TIMESTAMP_PARITY_MISSION_INT	(43u)
#define CIM_IPI_DATA_STUCK_MISSION_INT		(44u)
#define CIM_IPI_REGPARITY_MISSION_INT		(45u)
#define CIM_IPI_INPUT_PARITY_MISSION_INT	(46u)
#define CIM_IPI_HERR_MISSION_INT		(47u)
#define CIM_IPI_WERR_MISSION_INT		(48u)
#define CIM_FIFO_DMA_0_MISSION_INT		(49u)
#define CIM_FIFO_DMA_1_MISSION_INT		(50u)
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define YUV422TO420_MEM_CRC_MISSION_INT		(51u)
#define YUV422TO420_MISSION_INT		(52u)
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define CIM4_ERR_CODE_DIF			10u
#define CIM_REG_MISSION_MASK		0x80u			// bit7 pym async parity err may misinformation for J6E
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define CIM0_ERR_CODE_DIF			2u
#define CIM4_ERR_CODE_DIF			32u
#define CIM_REG_MISSION_MASK	0x0u
#else
#define CIM_REG_MISSION_MASK		0u
#define CIM4_ERR_CODE_DIF			5u
#endif
#define CIM5_ERR_CODE_DIF			35u

#define CIM_TIMESTAMP_PARITY_MASK   (1u << 9)
#define FIFO_DMA_NUM 2u

#define ALL_IPIS_DROP 0xFu
#define IPI0_DROP 0x1u
#define IPI1_DROP 0x2u
#define IPI2_DROP 0x4u
#define IPI3_DROP 0x8u

#define CIM0_HW_ID 0u
#define CIM1_HW_ID 1u
#define CIM2_HW_ID 2u
#define CIM3_HW_ID 3u
#define CIM4_HW_ID 4u
#define CIM5_HW_ID 5u

#define CIM_DOMAIN		0x0u
#define IPI_DOMAIN		0x1u
#define DPC_DOMAIN		0x2u
#define RGBIR_DOMAIN	0x3u
#define RAWS_DOMAIN		0x4u
#define ISP_ROI_DOMAIN	0x5u
#define ROI_DOMAIN		0x6u
#define EMB_DOMAIN		0x7u
#define DEC_DOMAIN		0x8u
#define CPD_DOMAIN		0x9u
#define FIFO_DMA_DOMAIN 0xau

#define IPI0_INDEX 0u
#define IPI1_INDEX 1u
#define IPI2_INDEX 2u
#define IPI3_INDEX 3u

// base offset
#define CIM_OFFSET              		0x0u
#define CIM_IPI_OFFSET          		0x3000u
#define CIM_DPC_OFFSET          		0x3200u
#define CIM_RGBIR_OFFSET        		0x3400u
#define CIM_RAWS_OFFSET         		0x3600u
#define CIM_ISP_ROI_OFFSET      		0x3800u
#define CIM_ROI_OFFSET          		0x3A00u
#define CIM_EMB_OFFSET          		0x3C00u
#define CIM_DEC_OFFSET          		0x4000u
#define CIM_CPD_OFFSET          		0x5000u
#define CIM_FIFO_DMA_OFFSET 			0x1000u

// stl reg offset:
#define CIM_STL_OFFSET              		0x088u
#define CIM_IPI_STL_OFFSET          		0x110u
#define CIM_DPC_STL_OFFSET          		0x0e0u
#define CIM_RGBIR_STL_OFFSET        		0x0e0u
#define CIM_RAWS_STL_OFFSET         		0x020u
#define CIM_ISP_ROI_STL_OFFSET      		0x088u
#define CIM_ROI_STL_OFFSET          		0x088u
#define CIM_EMB_STL_OFFSET          		0x088u
#define CIM_DEC_STL_OFFSET          		0x900u
#define CIM_CPD_STL_OFFSET          		0x900u
#define CIM_FIFO_DMA_STL_OFFSET 			0x300u
#define CIM_FIFO_CH_STL_OFFSET				0x2Cu

enum cim_stl_reg_e {
	CIM_PASSWORD,
	CIM_FUSA_CTRL,
	CIM_MISSION_INT_MASK_0,
	CIM_MISSION_INT_SET_0,
	CIM_MISSION_INT_STATUS_0,

	CIM_MISSION_INT_MASK_1,
	CIM_MISSION_INT_SET_1,
	CIM_MISSION_INT_STATUS_1,

	CIM_MISSION_INT_MASK_2,
	CIM_MISSION_INT_SET_2,
	CIM_MISSION_INT_STATUS_2,

	FIFO_MISSION_INT_MASK_0,
	FIFO_MISSION_INT_SET_0,
	FIFO_MISSION_INT_STATUS_0,

	FIFO_MISSION_INT_MASK_1,
	FIFO_MISSION_INT_SET_1,
	FIFO_MISSION_INT_STATUS_1,

	FIFO_MISSION_INT_MASK_2,
	FIFO_MISSION_INT_SET_2,
	FIFO_MISSION_INT_STATUS_2,
	CIM_STL_REG_NUM
};

enum cim_fusa_ctrl_field_e {
	PYM_YUV_INJECT_EN,
	TIMESTAMP_ERR_INJECT_EN,
	PYM_SEL_MUX_ERR_INJECT_EN,
	PYM_ASYNC_PARITY_ERR_INJECT_EN,
	PYM_ASYNC_CTRL_WR_ERR_INJECT_EN,
	PYM_ASYNC_CTRL_RD_ERR_INJECT_EN,
	FIFO_DMA1_READ_ERR_INJECT_EN,
	FIFO_DMA1_WRITE_ERR_INJECT_EN,
	FIFO_DMA0_READ_ERR_INJECT_EN,
	FIFO_DMA0_WRITE_ERR_INJECT_EN,
	RAWS_MEM_CRC_FAULT_INJECTION_EN,// for raws mem crc
	PARITY_INVERT,
	PARITY_FAULT_INJECTION,
	MEM_CRC_FAULT_INJECTION_EN,	// for dpc/rgbir mem crc
	LOCKSTEP_FAULT_INJECTION,	// for other reg
	FAULT_INJECTION_EN,
	PARITY_DECODER_ENABLE,
	NUM_OF_CIM_FUSA_CTRL
};

struct cim_fusa_reg_map {
	u16 err_code;
	u32 map_id;
	u32 drop_flag;
	u32 domain_id;
	u32 ipi_index;
	u32 reg_set;
	u32 reg_status;
	u32 bit_start;
	u32 bit_width;
	u16 event_id;
};

#endif //HOBOT_CIM_STL_H
