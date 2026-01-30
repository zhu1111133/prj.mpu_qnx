/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __ISP_STL_ECC_H__
#define __ISP_STL_ECC_H__ /*PRQA S 0603*/

#include "system_types.h"
#include "hb_comm_isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */


#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define ISP_ECC_MASK_OFFSET (4)
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define ISP_ECC_MASK_OFFSET (0)
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define ISP_ECC_MASK_OFFSET (4)
#endif

/**
 * @NO{S08E05C01}
 * @def ISP_ECC_CPE_TOP_OFFSET
 * the isp ecc cpe top offset
 */
#define ISP_ECC_CPE_TOP_OFFSET (0x100u)

/**
 * @NO{S08E05C01}
 * @def ISP_ECC_CPE_TOP_PWD
 * the isp ecc cpe top password
 */
#define ISP_ECC_CPE_TOP_PWD (0x95F2D303u)

/**
 * @NO{S08E05C01}
 * @def ISP_ECC_CPE_TOP_STATUS_NUM
 * the isp ecc cpe top status number
 */
#define ISP_ECC_CPE_TOP_STATUS_NUM (9u)

/**
 * @NO{S08E05C01}
 * @def ISP_ECC_CPE_TOP_ERR_TYPE_NUM
 * the isp ecc cpe top error type number
 */
#define ISP_ECC_CPE_TOP_ERR_TYPE_NUM (7u)

/* the offset from password*/
#define ISP_ECC_MISSION_INT_MASK0_OFFSET (0x3cu + ISP_ECC_MASK_OFFSET)
#define ISP_ECC_MISSION_INT_MASK0 (0xfffffffeu)

#define ISP_FCHM_ERR_CODE_ANTIFOG_LATENT      (51u) /*51*/
#define ISP_FCHM_ERR_CODE_SCONFIG_LATENT      (52u) /*52*/
#define ISP_FCHM_ERR_CODE_DPTABLE_LATENT      (53u) /*53*/
#define ISP_FCHM_ERR_CODE_STITCH_LATENT       (54u) /*54*/
#define ISP_FCHM_ERR_CODE_IC_ARBITER_LATENT   (55u) /*55*/
#define ISP_FCHM_ERR_CODE_IRIDIX_LATENT       (56u) /*56*/
#define ISP_FCHM_ERR_CODE_LUT_ARBITER_LATENT  (57u) /*57*/
#define ISP_FCHM_ERR_CODE_MCBE_LATENT         (58u) /*58, excluse injection and selftest*/
#define ISP_FCHM_ERR_CODE_MCFE_LATENT         (59u) /*59*/
#define ISP_FCHM_ERR_CODE_MESH_LATENT         (60u) /*60*/
#define ISP_FCHM_ERR_CODE_METERING_LATENT     (61u) /*61, excluse injection and selftest*/
#define ISP_FCHM_ERR_CODE_SCALER_RAW_LATENT   (62u) /*62*/
#define ISP_FCHM_ERR_CODE_SCALER_RGB_LATENT   (63u) /*63*/
#define ISP_FCHM_ERR_CODE_CNR_LATENT          (64u) /*64*/
#define ISP_FCHM_ERR_CODE_ANTIFOG_MISSION     (65u) /*65*/
#define ISP_FCHM_ERR_CODE_SCONFIG_MISSION     (66u) /*66*/
#define ISP_FCHM_ERR_CODE_DPTABLE_MISSION     (67u) /*67*/
#define ISP_FCHM_ERR_CODE_STITCH_MISSION      (68u) /*68*/
#define ISP_FCHM_ERR_CODE_IC_ARBITER_MISSION  (69u) /*69*/
#define ISP_FCHM_ERR_CODE_IRIDIX_MISSION      (70u) /*70*/
#define ISP_FCHM_ERR_CODE_LUT_ARBITER_MISSION (71u) /*71*/
#define ISP_FCHM_ERR_CODE_MCBE_MISSION        (72u) /*72*/
#define ISP_FCHM_ERR_CODE_MCFE_MISSION        (73u) /*73*/
#define ISP_FCHM_ERR_CODE_MESH_MISSION        (74u) /*74*/
#define ISP_FCHM_ERR_CODE_METERING_MISSION    (75u) /*75*/
#define ISP_FCHM_ERR_CODE_SCALER_RAW_MISSION  (76u) /*76*/
#define ISP_FCHM_ERR_CODE_SCALER_RGB_MISSION  (77u) /*77*/
#define ISP_FCHM_ERR_CODE_CNR_MISSION         (78u) /*78*/
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#define ISP_FCHM_ERR_CODE_FAULT               (79u) /*79 revered, excluse injection and selftest, isp hardware ip*/
#define ISP_FCHM_ERR_CODE_AXI_CHK             (80u) /*80*/
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define ISP_FCHM_ERR_CODE_WARP_MISSION        (79u)
#define ISP_FCHM_ERR_CODE_FAULT               (80u) /*80 revered, excluse injection and selftest, isp hardware ip*/
#define ISP_FCHM_ERR_CODE_AXI_CHK             (81u) /*81*/
#endif


#define ISP_SELFTEST_WAIT_MS (100)

/**
 * @struct isp_fusa_ctrl_0
 * @brief Define the descriptor of isp fusa ctr reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_fusa_ctrl_0_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t parity_decoder_enable : 1; /* RW;[0] */
		uint32_t fault_injection_en : 1; /* RW;[1] */
		uint32_t reserved0 : 6; /* RW;[2-7] */
		uint32_t parity_fault_injection : 4; /* RW;[8-11] */
		uint32_t parity_invert : 1; /* RW;[12] */
		uint32_t reserved : 8; /* RW;[13-20] */
		uint32_t isp_mem_fault_injection_enable : 1; /* RW;[21] */
		uint32_t isp_mem_fault_injection_value : 2; /* RW;[22-23] */
		uint32_t ex_err_in : 2; /* RW;[24-25] */
		uint32_t bitBypassGammaFeSq : 6; /* RW;[26-31] */
	};
} isp_fusa_ctrl_0_u;

/**
 * @struct isp_fusa_ctrl_7
 * @brief Define the descriptor of isp fusa ctr reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_fusa_ctrl_7_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t isp_sram_err_type_grp0 : 26; /* RW;[0-25] */
		uint32_t reserved0 : 6; /* RW;[26-31] */
	};
} isp_fusa_ctrl_7_u;


/**
 * @struct isp_mission_int_mask0
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_mask0_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t parity_err_mask : 1; /* RW;[0] */
		uint32_t isp_wim_axis_chk_err_mask : 1; /* RW;[1] */
		uint32_t isp_wom_axis_chk_err_mask : 1; /* RW;[2] */
		uint32_t isp_rim_axis_chk_err_mask : 1; /* RW;[3] */
		uint32_t isp_roconfig_dma_axis_chk_err_mask : 1; /* RW;[4] */
		uint32_t reserved0 : 27; /* RW;[5-31] */
	};
} isp_mission_int_mask0_u;

/**
 * @struct isp_mission_int_status_set0
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_status_set0_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t parity_err_set : 1; /* WO;[0] */
		uint32_t isp_wim_axis_chk_err_set : 1; /* WO;[1] */
		uint32_t isp_wom_axis_chk_err_set : 1; /* WO;[2] */
		uint32_t isp_rim_axis_chk_err_set : 1; /* WO;[3] */
		uint32_t isp_roconfig_dma_axis_chk_err_set : 1; /* RW;[4] */
		uint32_t reserved0 : 27; /* RW;[5-31] */
	};
} isp_mission_int_status_set0_u;

/**
 * @struct isp_mission_int_status0
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_status0_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t parity_err_status : 1; /* WO;[0] */
		uint32_t isp_wim_axis_chk_err_status : 1; /* WO;[1] */
		uint32_t isp_wom_axis_chk_err_status : 1; /* WO;[2] */
		uint32_t isp_rim_axis_chk_err_status : 1; /* WO;[3] */
		uint32_t isp_roconfig_dma_axis_chk_err_status : 1; /* RW;[4] */
		uint32_t reserved0 : 27; /* RW;[5-31] */
	};
} isp_mission_int_status0_u;

/**
 * @struct isp_mission_int_mask1
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_mask1_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t isp_sram_latent_grp0_err_mask : 13; /* RW;[0-12] */
		uint32_t reserved0 : 19; /* RW;[13-31] */
	};
} isp_mission_int_mask1_u;

/**
 * @struct isp_mission_int_status_set1
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_status_set1_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t isp_sram_latent_grp0_err_set : 13; /* RW;[0-12] */
		uint32_t reserved0 : 19; /* RW;[13-31] */
	};
} isp_mission_int_status_set1_u;


/**
 * @struct isp_mission_int_status1
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_status1_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t isp_sram_latent_grp0_err_status : 13; /* RW;[0-12] */
		uint32_t reserved0 : 19; /* RW;[13-31] */
	};
} isp_mission_int_status1_u;


/**
 * @struct isp_mission_int_mask5
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_mask5_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t isp_sram_mission_grp0_err_mask : 13; /* RW;[0-12] */
		uint32_t reserved0 : 19; /* RW;[13-31] */
	};
} isp_mission_int_mask5_u;

/**
 * @struct isp_mission_int_status_set5
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_status_set5_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t isp_sram_mission_grp0_err_set : 13; /* RW;[0-12] */
		uint32_t reserved0 : 19; /* RW;[13-31] */
	};
} isp_mission_int_status_set5_u;


/**
 * @struct isp_mission_int_status5
 * @brief Define the descriptor of isp fusa reg struct value.
 * @NO{S08E05C01}
 */
typedef union tag_isp_mission_int_status5_u { /*PRQA S ALL*/
	uint32_t u32Value;
	struct {
		uint32_t isp_sram_mission_grp0_err_status : 13; /* RW;[0-12] */
		uint32_t reserved0 : 19; /* RW;[13-31] */
	};
} isp_mission_int_status5_u;

/**
 * @struct isp_stl_ecc
 * @brief Define the descriptor of isp mod ctr struct value.
 * @NO{S08E06C02}
 */
typedef struct tag_isp_stl_ecc_s { /*PRQA S ALL*/
	uint32_t password; /*0x100*/
	isp_fusa_ctrl_0_u isp_fusa_ctrl_0; /*0x104*/
	uint32_t isp_fusa_ctrl_1; /*0x108*/
	uint32_t reserved0[5]; /*0x10c-0x11c*/
	isp_fusa_ctrl_7_u isp_fusa_ctrl_7;/*0x120*/
	uint32_t isp_fusa_ctrl_8; /*0x124*/
	uint32_t isp_fusa_ctrl_9; /*0x128*/
	uint32_t isp_fusa_ctrl_10; /*0x12c*/
	uint32_t isp_fusa_ctrl_11; /*0x130*/
	uint32_t isp_fusa_ctrl_12; /*0x134*/
	uint32_t isp_fusa_ctrl_13; /*0x138*/
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	uint32_t isp_fusa_ctrl_14; /*0x13c, below will be add offset 4 byte*/
#endif
	isp_mission_int_mask0_u isp_mission_int_mask0; /*0x13c*/
	isp_mission_int_status_set0_u isp_mission_int_status_set0; /*0x140*/
	isp_mission_int_status0_u isp_mission_int_status0; /*0x144*/
	isp_mission_int_mask1_u isp_mission_int_mask1; /*0x148*/
	isp_mission_int_status_set1_u isp_mission_int_status_set1; /*0x14c*/
	isp_mission_int_status1_u isp_mission_int_status1; /*0x150*/
	uint32_t isp_mission_int_mask2; /*0x154*/
	uint32_t isp_mission_int_status_set2; /*0x158*/
	uint32_t isp_mission_int_status2; /*0x15c*/
	uint32_t isp_mission_int_mask3; /*0x160*/
	uint32_t isp_mission_int_status_set3; /*0x164*/
	uint32_t isp_mission_int_status3; /*0x168*/
	uint32_t isp_mission_int_mask4; /*0x16c*/
	uint32_t isp_mission_int_status_set4; /*0x170*/
	uint32_t isp_mission_int_status4; /*0x174*/
	isp_mission_int_mask5_u isp_mission_int_mask5; /*0x178*/
	isp_mission_int_status_set5_u isp_mission_int_status_set5; /*0x17c*/
	isp_mission_int_status5_u isp_mission_int_status5; /*0x180*/
	uint32_t isp_mission_int_mask6; /*0x184*/
	uint32_t isp_mission_int_status_set6; /*0x188*/
	uint32_t isp_mission_int_status6; /*0x18c*/
	uint32_t isp_mission_int_mask7; /*0x190*/
	uint32_t isp_mission_int_status_set7; /*0x194*/
	uint32_t isp_mission_int_status7; /*0x198*/
	uint32_t isp_mission_int_mask8; /*0x19c*/
	uint32_t isp_mission_int_status_set8; /*0x1a0*/
	uint32_t isp_mission_int_status8; /*0x1a4*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	uint32_t isp_mission_int_mask9; /*0x1ac*/
	uint32_t isp_mission_int_status_set9; /*0x1b0*/
	uint32_t isp_mission_int_status9; /*0x1b4*/
#endif
} isp_stl_ecc;

extern int32_t isp_stl_ecc_selftest(uint32_t hw_id);
extern int32_t isp_stl_ecc_check_fault_status(uint32_t hw_id, HB_BOOL *bFault, HB_BOOL enLog);
extern int32_t isp_stl_ecc_injection(uint32_t hw_id, uint16_t fchm_err_code);
extern int32_t isp_stl_ecc_enable(uint32_t hw_id, uint8_t ecc_enable);
extern int32_t isp_stl_ecc_init(uint32_t hw_id);
extern int32_t isp_stl_ecc_exit(uint32_t hw_id);


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
