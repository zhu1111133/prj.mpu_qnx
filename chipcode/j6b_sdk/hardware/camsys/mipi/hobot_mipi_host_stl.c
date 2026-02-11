/**
 * @file hobot_mipi_host_stl.c
 *
 * @NO{S10E03C03}
 * @ASIL{B}
 * @Requirement ID { SSR-S10E03C03-00025 }
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#define osdev_pre	"[STL][HOST]"

#include "hobot_mipi_csi_stl.h"
#include "hobot_mipi_host_regs.h"
#include "hobot_mipi_utils.h"

enum {
	MIPI_HOST_PORT0,
	MIPI_HOST_PORT1,
	MIPI_HOST_PORT2,
	MIPI_HOST_PORT3,
	MIPI_HOST_PORT4,
	MIPI_HOST_PORT5,
};
#define MIPI_HOST_STL_DBG_LEVEL_DEFAULT		(0)
#define MIPI_HOST_STL_FUN_MASK_DEFAULT		(0x820U)
#if 0 /* disable setup test */
#define MIPI_HOST_STL_SETUP_DO_DEFAULT		(0x826U)
#endif
#define MIPI_HOST_STL_INJ_AUTO_DEFAULT		(0x826U)

#define HOST_DPHY_LANE_MAX          (4U)
#define HOST_DPHY_CHECK_MAX			(1000U)
#define HOST_DPHY_STOP_DMASK		(0xFUL)
static inline uint32_t HOST_DPHY_LANE_STOP(uint32_t l) {
	return (uint32_t)(HOST_DPHY_STOP_DMASK >> (HOST_DPHY_LANE_MAX - (l)));
}
#define HOST_DPHY_RX_HS				(0x030000U)
#define MIPI_HOST_PHY_CAL_LANECLK_M	(15000U)
#define MIPI_HOST_PHY_CAL_SKEWCALHS	(0x1U)
#define MIPI_HOST_PHYCHK_STOP		(0U)
#define MIPI_HOST_PHYCHK_HS			(1U)
#define MIPI_HOST_PHYCHK_CALI		(2U)
#define MIPI_HOST_FIFO_NEMPTY_FS	(0x1U << 3)
#define MIPI_HOST_INT_WAIT_MS		(100)
#define MIPI_HOST_RCMP_RETRY_MAX	(3)
#define MIPI_HOST_RCMP_RETRY_ERR	(2)
#define MIPI_HOST_APIPI_ICNT_NUM	(22U)
/* #define MIPI_HOST_INT_STIMU_MASK	(0x0001fffeU) */
/* #define MIPI_HOST_INT_REINJ_MASK	(0x43e00000U) */
#define MIPI_HOST_INT_STIMU_MASK	(0x0U)
#define MIPI_HOST_INT_REINJ_MASK	(0x0U)
#define MIPI_HOST_INT_IPI_MASK		(0x03c1e000U)

#define MIPI_HOST_VMASK_ALL		(0xffffffffU)

/* auto ignore error of masked port followed ipi */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define MIPI_HOST_IGN_IPI_PORT_EN	(0xcU)
#else
#define MIPI_HOST_IGN_IPI_PORT_EN	(0xc0U)
#endif
#define MIPI_HOST_IGN_IPI_US		(33333U)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define MIPI_PHY_RX0_PARITY_ERR			(129u)
#define MIPI_PHY_RX1_PARITY_ERR			(130u)
#define MIPI_PHY_RX2_PARITY_ERR			(131u)
#else
#define MIPI_PHY_RX0_PARITY_ERR			(179u)
#define MIPI_PHY_RX1_PARITY_ERR			(180u)
#define MIPI_PHY_RX2_PARITY_ERR			(181u)
#define MIPI_PHY_RX3_PARITY_ERR			(182u)
#define MIPI_PHY_RX4_PARITY_ERR			(183u)
#define MIPI_PHY_RX5_PARITY_ERR			(184u)
#endif
#define MIPI_PHY_PPI_RW_PARITY_TEST		(0xe30u << 2u)

/* use timer for poll callback teest */
#if defined MODULE && !defined CONFIG_ARCH_HOBOT
#include <linux/timer.h>
#define MIPI_HOST_STL_POLL_TIMER
#define MIPI_HOST_STL_POLL_MS       (100)
#endif

enum {
	HOST_STL_FLAGS_REGSNAP = CSI_STL_FLAGS_USER,
	HOST_STL_FLAGS_INTTEST,
	HOST_STL_FLAGS_INTFAULT,
	HOST_STL_FLAGS_SELFCHECK,
};

/* regs for check */
static const struct mipi_csi_stl_reg mipi_host_fusa_regs[] = {
	{REG_MIPI_HOST_CSI2_RESETN,			0x00000001},
	{REG_MIPI_HOST_DPHY_RSTZ,			0x00000001},
	{REG_MIPI_HOST_PHY_SHUTDOWNZ,		0x00000001},
	{REG_MIPI_HOST_N_LANES,				0x00000007},
	{REG_MIPI_HOST_IPI_VCID,			0x0000001f},
	{REG_MIPI_HOST_IPI_DATA_TYPE,		0x000001ff},
	{REG_MIPI_HOST_IPI_MODE,			0x00010101},
	{REG_MIPI_HOST_IPI_HSA_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI_HBP_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI_HSD_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI_ADV_FEATURES,	0x013f3f01},
	{REG_MIPI_HOST_IPI2_VCID,			0x0000001f},
	{REG_MIPI_HOST_IPI2_DATA_TYPE,		0x000001ff},
	{REG_MIPI_HOST_IPI2_MODE,			0x00010101},
	{REG_MIPI_HOST_IPI2_HSA_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI2_HBP_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI2_HSD_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI2_ADV_FEATURES,	0x013f3f01},
	{REG_MIPI_HOST_IPI3_VCID,			0x0000001f},
	{REG_MIPI_HOST_IPI3_DATA_TYPE,		0x000001ff},
	{REG_MIPI_HOST_IPI3_MODE,			0x00010101},
	{REG_MIPI_HOST_IPI3_HSA_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI3_HBP_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI3_HSD_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI3_ADV_FEATURES,	0x013f3f01},
	{REG_MIPI_HOST_IPI4_VCID,			0x0000001f},
	{REG_MIPI_HOST_IPI4_DATA_TYPE,		0x000001ff},
	{REG_MIPI_HOST_IPI4_MODE,			0x00010101},
	{REG_MIPI_HOST_IPI4_HSA_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI4_HBP_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI4_HSD_TIME,		0x00000fff},
	{REG_MIPI_HOST_IPI4_ADV_FEATURES,	0x013f3f01},
};
#define MIPI_HOST_FUSA_REG_NUM	(sizeof(mipi_host_fusa_regs)/sizeof(mipi_host_fusa_regs[0]))

/* regs specified mask for read compare (others mask as all) */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_reg mipi_host_fusa_rcspec_regs[] = {
	{REG_MIPI_HOST_IPI_MEM_FLUSH,		0x00000100},
	{REG_MIPI_HOST_IPI2_MEM_FLUSH,		0x00000100},
	{REG_MIPI_HOST_IPI3_MEM_FLUSH,		0x00000100},
	{REG_MIPI_HOST_IPI4_MEM_FLUSH,		0x00000100},
	{REG_MIPI_HOST_IPI_SOFTRSTN,		0x00001111},
};
#define MIPI_HOST_FUSA_RCSPEC_REG_NUM	(sizeof(mipi_host_fusa_rcspec_regs)/sizeof(mipi_host_fusa_rcspec_regs[0]))

/* fusa bits table */
static const uint32_t mipi_host_fusa_vmask_bits[MIPI_CSI_ICNT_MAX] = {
	[0 ... (MIPI_CSI_ICNT_MAX - 1)] = 0xFFFFFFFFU,
};
static const uint32_t mipi_host_fusa_vmask_bit0[MIPI_CSI_ICNT_MAX] = {
	[0 ... 20] = 0x0U,
	[21] = 0x010FDFC1,
	[22] = 0x23U,
	[23] = 0x23U,
	[24] = 0x23U,
	[25] = 0x23U,
	[26 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit1[MIPI_CSI_ICNT_MAX] = {
	[0 ... 21] = 0x0U,
	[22] = 0x4U,
	[23] = 0x4U,
	[24] = 0x4U,
	[25] = 0x4U,
	[26 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit2[MIPI_CSI_ICNT_MAX] = {
	[0 ... 21] = 0x0U,
	[22] = 0x8U,
	[23] = 0x8U,
	[24] = 0x8U,
	[25] = 0x8U,
	[26 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit3[MIPI_CSI_ICNT_MAX] = {
	[0 ... 21] = 0x0U,
	[22] = 0x10U,
	[23] = 0x10U,
	[24] = 0x10U,
	[25] = 0x10U,
	[26 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit4[MIPI_CSI_ICNT_MAX] = {
	[0 ... 1] = 0x0U,
	[2] = 0x1U,
	[3 ... 6] = 0x0U,
	[7] = 0xFFFFFFFFU,
	[8 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit5[MIPI_CSI_ICNT_MAX] = {
	[0 ... 20] = 0x0U,
	[21] = 0xCU,
	[22 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit6[MIPI_CSI_ICNT_MAX] = {
	[0 ... 20] = 0x0U,
	[21] = 0x2000U,
	[22 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit7[MIPI_CSI_ICNT_MAX] = {
	[0] = 0x0U,
	[1] = 0xFFFFFFFFU,
	[2 ... 9] = 0x0U,
	[10] = 0xFFFFFFFFU,
	[11 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit8[MIPI_CSI_ICNT_MAX] = {
	[0 ... 3] = 0x0U,
	[4] = 0xFFFFFFFFU,
	[5] = 0xFFFFFFFFU,
	[6] = 0xFFFFFFFFU,
	[7 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit9[MIPI_CSI_ICNT_MAX] = {
	[0 ... 7] = 0x0U,
	[8] = 0xFFFFFFFFU,
	[9] = 0xFFFFFFFFU,
	[10 ... 11] = 0x0U,
	[12] = 0xFFFFFFFFU,
	[13 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit10[MIPI_CSI_ICNT_MAX] = {
	[0 ... 20] = 0x0U,
	[21] = 0x2U,
	[22 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit11[MIPI_CSI_ICNT_MAX] = {
	[0 ... 12] = 0x0U,
	[13] = 0xFFFFFFF7U,
	[14] = 0xFFFFFFF7U,
	[15] = 0xFFFFFFF7U,
	[16] = 0xFFFFFFF7U,
	[17 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};
static const uint32_t mipi_host_fusa_vmask_bit12[MIPI_CSI_ICNT_MAX] = {
	[0 ... 1] = 0x0U,
	[2] = 0x2U,
	[3 ... (MIPI_CSI_ICNT_MAX - 1)] = 0x0U,
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
/* errors table */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_error_desp mipi_host_cpe_stl_errors[] = {
	MIPI_CSI_STL_ERNCE_D( 0U, "mipi_host_diag_int",          3U,  NCF_LEVEL, 0x3ffffffU, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 1U, "mipi_host_ipi0_crc_line_err", 4U,  NCF_LEVEL, 0x000001U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 2U, "mipi_host_ipi1_crc_line_err", 5U,  NCF_LEVEL, 0x000002U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 3U, "mipi_host_ipi2_crc_line_err", 6U,  NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 4U, "mipi_host_ipi3_crc_line_err", 7U,  NCF_LEVEL, 0x000008U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 5U, "mipi_host_diag_faults[0]",    8U,  NCF_LEVEL, 0x3e00000U, mipi_host_fusa_vmask_bit0, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 6U, "mipi_host_diag_faults[1]",    9U,  NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit1, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 7U, "mipi_host_diag_faults[2]",    10U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit2, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 8U, "mipi_host_diag_faults[3]",    11U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit3, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 9U, "mipi_host_diag_faults[4]",    12U, NCF_LEVEL, 0x000084U, mipi_host_fusa_vmask_bit4, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERRCE_D(10U, "mipi_host_diag_faults[5]",    13U, CF_LEVEL,  0x0200000U, mipi_host_fusa_vmask_bit5, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(11U, "mipi_host_diag_faults[6]",    14U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit6, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(12U, "mipi_host_diag_faults[7]",    15U, NCF_LEVEL, 0x000402U, mipi_host_fusa_vmask_bit7, (uint32_t)EventId_CheckErr),
	MIPI_CSI_STL_ERNCE_D(13U, "mipi_host_diag_faults[8]",    16U, NCF_LEVEL, 0x000070U, mipi_host_fusa_vmask_bit8, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(14U, "mipi_host_diag_faults[9]",    17U, NCF_LEVEL, 0x001300U, mipi_host_fusa_vmask_bit9, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(15U, "mipi_host_diag_faults[10]",   18U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit10, (uint32_t)EventId_RegAcessErr),
	MIPI_CSI_STL_ERNCE_D(16U, "mipi_host_diag_faults[11]",   19U, NCF_LEVEL, 0x01e000U, mipi_host_fusa_vmask_bit11, (uint32_t)EventId_ProtocolErr),
	MIPI_CSI_STL_ERNCE_D(17U, "mipi_host_diag_faults[12]",   20U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bit12, (uint32_t)EventId_HardwareStatusErr),
	// mipi phy fusa,129 phy0,130 phy1
	MIPI_CSI_STL_ERNCE_D(18U, "mipi_phy_rx_parity_ERR",      129U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(19U, "mipi_phy_rx_parity_ERR",      130U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERR_END(),
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_error_desp mipi_host_cpel_stl_errors[] = {
	MIPI_CSI_STL_ERNCE_D( 0U, "mipi_host_diag_int",          41U, NCF_LEVEL, 0x3ffffffU, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 1U, "mipi_host_ipi0_crc_line_err", 42U, NCF_LEVEL, 0x000001U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 2U, "mipi_host_ipi1_crc_line_err", 43U, NCF_LEVEL, 0x000002U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 3U, "mipi_host_ipi2_crc_line_err", 44U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 4U, "mipi_host_ipi3_crc_line_err", 45U, NCF_LEVEL, 0x000008U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 5U, "mipi_host_diag_faults[0]",    46U, NCF_LEVEL, 0x3e00000U, mipi_host_fusa_vmask_bit0, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 6U, "mipi_host_diag_faults[1]",    47U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit1, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 7U, "mipi_host_diag_faults[2]",    48U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit2, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 8U, "mipi_host_diag_faults[3]",    49U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit3, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 9U, "mipi_host_diag_faults[4]",    50U, NCF_LEVEL, 0x000084U, mipi_host_fusa_vmask_bit4, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERRCE_D(10U, "mipi_host_diag_faults[5]",    51U, CF_LEVEL,  0x0200000U, mipi_host_fusa_vmask_bit5, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(11U, "mipi_host_diag_faults[6]",    52U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit6, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(12U, "mipi_host_diag_faults[7]",    53U, NCF_LEVEL, 0x000402U, mipi_host_fusa_vmask_bit7, (uint32_t)EventId_CheckErr),
	MIPI_CSI_STL_ERNCE_D(13U, "mipi_host_diag_faults[8]",    54U, NCF_LEVEL, 0x000070U, mipi_host_fusa_vmask_bit8, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(14U, "mipi_host_diag_faults[9]",    55U, NCF_LEVEL, 0x001300U, mipi_host_fusa_vmask_bit9, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(15U, "mipi_host_diag_faults[10]",   56U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit10, (uint32_t)EventId_RegAcessErr),
	MIPI_CSI_STL_ERNCE_D(16U, "mipi_host_diag_faults[11]",   57U, NCF_LEVEL, 0x01e000U, mipi_host_fusa_vmask_bit11, (uint32_t)EventId_ProtocolErr),
	MIPI_CSI_STL_ERNCE_D(17U, "mipi_host_diag_faults[12]",   58U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bit12, (uint32_t)EventId_HardwareStatusErr),
// mipi phy fusa,131 phy2
	MIPI_CSI_STL_ERNCE_D(18U, "mipi_phy_rx_parity_ERR",      131U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERR_END(),
};

#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)   //for j6p
/* errors table */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_error_desp mipi_host_cpe_stl_errors[] = {
	MIPI_CSI_STL_ERNCE_D( 0U, "mipi_host_diag_int",          3U,  NCF_LEVEL, 0x3ffffffU, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 1U, "mipi_host_ipi0_crc_line_err", 4U,  NCF_LEVEL, 0x000001U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 2U, "mipi_host_ipi1_crc_line_err", 5U,  NCF_LEVEL, 0x000002U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 3U, "mipi_host_ipi2_crc_line_err", 6U,  NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 4U, "mipi_host_ipi3_crc_line_err", 7U,  NCF_LEVEL, 0x000008U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 5U, "mipi_host_diag_faults[0]",    8U,  NCF_LEVEL, 0x3e00000U, mipi_host_fusa_vmask_bit0, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 6U, "mipi_host_diag_faults[1]",    9U,  NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit1, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 7U, "mipi_host_diag_faults[2]",    10U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit2, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 8U, "mipi_host_diag_faults[3]",    11U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit3, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 9U, "mipi_host_diag_faults[4]",    12U, NCF_LEVEL, 0x000084U, mipi_host_fusa_vmask_bit4, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERRCE_D(10U, "mipi_host_diag_faults[5]",    13U, CF_LEVEL,  0x0200000U, mipi_host_fusa_vmask_bit5, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(11U, "mipi_host_diag_faults[6]",    14U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit6, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(12U, "mipi_host_diag_faults[7]",    15U, NCF_LEVEL, 0x000402U, mipi_host_fusa_vmask_bit7, (uint32_t)EventId_CheckErr),
	MIPI_CSI_STL_ERNCE_D(13U, "mipi_host_diag_faults[8]",    16U, NCF_LEVEL, 0x000070U, mipi_host_fusa_vmask_bit8, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(14U, "mipi_host_diag_faults[9]",    17U, NCF_LEVEL, 0x001300U, mipi_host_fusa_vmask_bit9, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(15U, "mipi_host_diag_faults[10]",   18U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit10, (uint32_t)EventId_RegAcessErr),
	MIPI_CSI_STL_ERNCE_D(16U, "mipi_host_diag_faults[11]",   19U, NCF_LEVEL, 0x01e000U, mipi_host_fusa_vmask_bit11, (uint32_t)EventId_ProtocolErr),
	MIPI_CSI_STL_ERNCE_D(17U, "mipi_host_diag_faults[12]",   20U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bit12, (uint32_t)EventId_HardwareStatusErr),
	// mipi phy fusa,179 phy0, 180 phy1, 181 phy2,182 phy3
	MIPI_CSI_STL_ERNCE_D(18U, "mipi_phy_rx_parity_ERR",      179U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(19U, "mipi_phy_rx_parity_ERR",      180U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(18U, "mipi_phy_rx_parity_ERR",      181U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(19U, "mipi_phy_rx_parity_ERR",      182U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERR_END(),
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_error_desp mipi_host_cpel_stl_errors[] = {
	MIPI_CSI_STL_ERNCE_D( 0U, "mipi_host_diag_int",          86U, NCF_LEVEL, 0x3ffffffU, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 1U, "mipi_host_ipi0_crc_line_err", 87U, NCF_LEVEL, 0x000001U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 2U, "mipi_host_ipi1_crc_line_err", 88U, NCF_LEVEL, 0x000002U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 3U, "mipi_host_ipi2_crc_line_err", 89U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 4U, "mipi_host_ipi3_crc_line_err", 90U, NCF_LEVEL, 0x000008U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 5U, "mipi_host_diag_faults[0]",    91U, NCF_LEVEL, 0x3e00000U, mipi_host_fusa_vmask_bit0, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 6U, "mipi_host_diag_faults[1]",    92U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit1, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 7U, "mipi_host_diag_faults[2]",    93U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit2, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 8U, "mipi_host_diag_faults[3]",    94U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit3, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 9U, "mipi_host_diag_faults[4]",    95U, NCF_LEVEL, 0x000084U, mipi_host_fusa_vmask_bit4, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERRCE_D(10U, "mipi_host_diag_faults[5]",    96U, CF_LEVEL,  0x0200000U, mipi_host_fusa_vmask_bit5, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(11U, "mipi_host_diag_faults[6]",    97U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit6, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(12U, "mipi_host_diag_faults[7]",    98U, NCF_LEVEL, 0x000402U, mipi_host_fusa_vmask_bit7, (uint32_t)EventId_CheckErr),
	MIPI_CSI_STL_ERNCE_D(13U, "mipi_host_diag_faults[8]",    99U, NCF_LEVEL, 0x000070U, mipi_host_fusa_vmask_bit8, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(14U, "mipi_host_diag_faults[9]",    100U, NCF_LEVEL, 0x001300U, mipi_host_fusa_vmask_bit9, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(15U, "mipi_host_diag_faults[10]",   101U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit10, (uint32_t)EventId_RegAcessErr),
	MIPI_CSI_STL_ERNCE_D(16U, "mipi_host_diag_faults[11]",   102U, NCF_LEVEL, 0x01e000U, mipi_host_fusa_vmask_bit11, (uint32_t)EventId_ProtocolErr),
	MIPI_CSI_STL_ERNCE_D(17U, "mipi_host_diag_faults[12]",   103U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bit12, (uint32_t)EventId_HardwareStatusErr),
// mipi phy fusa,183 phy4
	MIPI_CSI_STL_ERNCE_D(18U, "mipi_phy_rx_parity_ERR",      183U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERR_END(),
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_error_desp mipi_host_cpel_1_stl_errors[] = {
	MIPI_CSI_STL_ERNCE_D( 0U, "mipi_host_diag_int",          104U, NCF_LEVEL, 0x3ffffffU, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 1U, "mipi_host_ipi0_crc_line_err", 105U, NCF_LEVEL, 0x000001U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 2U, "mipi_host_ipi1_crc_line_err", 106U, NCF_LEVEL, 0x000002U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 3U, "mipi_host_ipi2_crc_line_err", 107U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 4U, "mipi_host_ipi3_crc_line_err", 108U, NCF_LEVEL, 0x000008U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 5U, "mipi_host_diag_faults[0]",    109U, NCF_LEVEL, 0x3e00000U, mipi_host_fusa_vmask_bit0, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 6U, "mipi_host_diag_faults[1]",    110U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit1, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 7U, "mipi_host_diag_faults[2]",    111U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit2, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 8U, "mipi_host_diag_faults[3]",    112U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit3, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 9U, "mipi_host_diag_faults[4]",    113U, NCF_LEVEL, 0x000084U, mipi_host_fusa_vmask_bit4, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERRCE_D(10U, "mipi_host_diag_faults[5]",    114U, CF_LEVEL,  0x0200000U, mipi_host_fusa_vmask_bit5, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(11U, "mipi_host_diag_faults[6]",    115U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit6, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(12U, "mipi_host_diag_faults[7]",    116U, NCF_LEVEL, 0x000402U, mipi_host_fusa_vmask_bit7, (uint32_t)EventId_CheckErr),
	MIPI_CSI_STL_ERNCE_D(13U, "mipi_host_diag_faults[8]",    117U, NCF_LEVEL, 0x000070U, mipi_host_fusa_vmask_bit8, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(14U, "mipi_host_diag_faults[9]",    118U, NCF_LEVEL, 0x001300U, mipi_host_fusa_vmask_bit9, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(15U, "mipi_host_diag_faults[10]",   119U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit10, (uint32_t)EventId_RegAcessErr),
	MIPI_CSI_STL_ERNCE_D(16U, "mipi_host_diag_faults[11]",   120U, NCF_LEVEL, 0x01e000U, mipi_host_fusa_vmask_bit11, (uint32_t)EventId_ProtocolErr),
	MIPI_CSI_STL_ERNCE_D(17U, "mipi_host_diag_faults[12]",   121U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bit12, (uint32_t)EventId_HardwareStatusErr),
// mipi phy fusa,131 phy2
	MIPI_CSI_STL_ERNCE_D(18U, "mipi_phy_rx_parity_ERR",      184U, NCF_LEVEL, 0x0, NULL, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERR_END(),
};
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)   //for j6b
/* errors table */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_error_desp mipi_host_cpe_stl_errors[] = {
	MIPI_CSI_STL_ERNCE_D( 0U, "mipi_host_diag_int",          3U,  NCF_LEVEL, 0x3ffffffU, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 1U, "mipi_host_ipi0_crc_line_err", 4U,  NCF_LEVEL, 0x000001U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 2U, "mipi_host_ipi1_crc_line_err", 5U,  NCF_LEVEL, 0x000002U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 3U, "mipi_host_diag_faults[0]",    6U,  NCF_LEVEL, 0x3e00000U, mipi_host_fusa_vmask_bit0, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 4U, "mipi_host_diag_faults[1]",    7U,  NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit1, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 5U, "mipi_host_diag_faults[2]",    8U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit2, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 6U, "mipi_host_diag_faults[3]",    9U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit3, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 7U, "mipi_host_diag_faults[4]",    10U, NCF_LEVEL, 0x000084U, mipi_host_fusa_vmask_bit4, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERRCE_D( 8U, "mipi_host_diag_faults[5]",    11U, CF_LEVEL,  0x0200000U, mipi_host_fusa_vmask_bit5, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D( 9U, "mipi_host_diag_faults[6]",    12U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit6, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(10U, "mipi_host_diag_faults[7]",    13U, NCF_LEVEL, 0x000402U, mipi_host_fusa_vmask_bit7, (uint32_t)EventId_CheckErr),
	MIPI_CSI_STL_ERNCE_D(11U, "mipi_host_diag_faults[8]",    14U, NCF_LEVEL, 0x000070U, mipi_host_fusa_vmask_bit8, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(12U, "mipi_host_diag_faults[9]",    15U, NCF_LEVEL, 0x001300U, mipi_host_fusa_vmask_bit9, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(13U, "mipi_host_diag_faults[10]",   16U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit10, (uint32_t)EventId_RegAcessErr),
	MIPI_CSI_STL_ERNCE_D(14U, "mipi_host_diag_faults[11]",   17U, NCF_LEVEL, 0x01e000U, mipi_host_fusa_vmask_bit11, (uint32_t)EventId_ProtocolErr),
	MIPI_CSI_STL_ERNCE_D(15U, "mipi_host_diag_faults[12]",   18U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bit12, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERR_END(),
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_error_desp mipi_host_cpel_stl_errors[] = {
	MIPI_CSI_STL_ERNCE_D( 0U, "mipi_host_diag_int",          85U, NCF_LEVEL, 0x3ffffffU, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 1U, "mipi_host_ipi0_crc_line_err", 86U, NCF_LEVEL, 0x000001U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 2U, "mipi_host_ipi1_crc_line_err", 87U, NCF_LEVEL, 0x000002U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 3U, "mipi_host_ipi2_crc_line_err", 88U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCL_D( 4U, "mipi_host_ipi3_crc_line_err", 89U, NCF_LEVEL, 0x000008U, mipi_host_fusa_vmask_bits, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 5U, "mipi_host_diag_faults[0]",    90U, NCF_LEVEL, 0x3e00000U, mipi_host_fusa_vmask_bit0, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 6U, "mipi_host_diag_faults[1]",    91U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit1, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 7U, "mipi_host_diag_faults[2]",    92U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit2, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 8U, "mipi_host_diag_faults[3]",    93U, NCF_LEVEL, 0x3c00000U, mipi_host_fusa_vmask_bit3, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D( 9U, "mipi_host_diag_faults[4]",    94U, NCF_LEVEL, 0x000084U, mipi_host_fusa_vmask_bit4, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERRCE_D(10U, "mipi_host_diag_faults[5]",    95U, CF_LEVEL,  0x0200000U, mipi_host_fusa_vmask_bit5, (uint32_t)EventId_ParityErr),
	MIPI_CSI_STL_ERNCE_D(11U, "mipi_host_diag_faults[6]",    96U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit6, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(12U, "mipi_host_diag_faults[7]",    97U, NCF_LEVEL, 0x000402U, mipi_host_fusa_vmask_bit7, (uint32_t)EventId_CheckErr),
	MIPI_CSI_STL_ERNCE_D(13U, "mipi_host_diag_faults[8]",    98U, NCF_LEVEL, 0x000070U, mipi_host_fusa_vmask_bit8, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(14U, "mipi_host_diag_faults[9]",    99U, NCF_LEVEL, 0x001300U, mipi_host_fusa_vmask_bit9, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERNCE_D(15U, "mipi_host_diag_faults[10]",   100U, NCF_LEVEL, 0x0200000U, mipi_host_fusa_vmask_bit10, (uint32_t)EventId_RegAcessErr),
	MIPI_CSI_STL_ERNCE_D(16U, "mipi_host_diag_faults[11]",   101U, NCF_LEVEL, 0x01e000U, mipi_host_fusa_vmask_bit11, (uint32_t)EventId_ProtocolErr),
	MIPI_CSI_STL_ERNCE_D(17U, "mipi_host_diag_faults[12]",   102U, NCF_LEVEL, 0x000004U, mipi_host_fusa_vmask_bit12, (uint32_t)EventId_HardwareStatusErr),
	MIPI_CSI_STL_ERR_END(),
};
#endif

#define MIPI_HOST_ERRORBIT_CNT		(sizeof(mipi_host_cpe_stl_errors)/sizeof(mipi_host_cpe_stl_errors[0]))

/* events table */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct mipi_csi_stl_event_desp mipi_host_stl_events[] = {
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostAccessErr",       EventId_RegAcessErr,       CF_LEVEL),
	MIPI_CSI_STL_EVTUP_D("EventIdStlMipiHostRBackErr",        EventId_RBackErr,          NCF_LEVEL, 1U, 3U),
	MIPI_CSI_STL_EVTUP_D("EventIdStlMipiHostIRBackErr",       EventId_ParityErr,         NCF_LEVEL, 1U, 3U),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostIntStimulateErr", EventId_SelfcheckFail,     CF_LEVEL),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostCaliCheckErr",    EventId_CalcErr,           NCF_LEVEL),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostDphyCheckErr",    EventId_CheckErr,          NCF_LEVEL),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostIntInvalidErr",   EventId_IrqErr,            NCF_LEVEL),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostIntFailedErr",    EventId_IntMisinfoErr,     NCF_LEVEL),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostIntFatalErr",     EventId_HardwareStatusErr, CF_LEVEL),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostFaultInjectErr",  EventId_InjectErr,         CF_LEVEL),
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostSanityCheckErr",  EventId_ProtocolErr,       CF_LEVEL),
#ifdef __QNX__
	MIPI_CSI_STL_EVENT_D("EventIdStlMipiHostMaskregCheckErr",  EventId_MaskRegErr,       NCF_LEVEL),
#endif
};

#define MIPI_HOST_ERRCNT_NUM	((uint32_t)ESTL_MipiHostEventCnt + MIPI_HOST_ERRORBIT_CNT) /* qacfix: conversion */

/* env to save regs, see mipi_host_fusa_envs[] */
struct mipi_host_fusa_env {
	osal_sem_t int_sem;
	struct mipi_csi_stl_priv *stl;
	uint16_t cb_errvalid;
	uint16_t cb_errcode;
	uint32_t int_status;
	uint32_t int_fatal;
	osal_atomic_t int_enable;
	uint32_t start_invalid;
	uint32_t count_invalid;
	uint32_t version;
	uint32_t regs[MIPI_HOST_FUSA_REG_NUM];
	uint32_t error_cnt[MIPI_HOST_ERRCNT_NUM];
	uint32_t ignore_cnt[ESTL_MipiHostEventCnt];
	int32_t	(*int_cb)(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal);
#ifdef MIPI_HOST_STL_POLL_TIMER
	osal_timer_t poll_timer;
#endif
	osal_mutex_t reg_periodic_mutex;
};

/* check access by VERSION register */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_access_check(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];
	uint32_t ver;

	if (mstl_isen(stl, ESTL_MipiHostAccessErr) == 0) {
		return 0;
	}

	ver = mstl_getreg(stl, REG_MIPI_HOST_VERSION);
	if ((env->version == 0U) && (ver != 0U)) {
		mstl_dbg(stl, "access version %c%c%c%c\n",
			MIPI_BYTE3(ver), MIPI_BYTE2(ver),
			MIPI_BYTE1(ver), MIPI_BYTE0(ver));
		env->version = ver;
		return 0;
	}
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
	if (mstl_ispile(stl, ESTL_MipiHostAccessErr) != 0)
		ver = MIPI_CSI_PILE_VER_ERROR;
#endif
	if ((env->version != 0U) && (env->version == ver)) {
		/* access version ok */
		return 0;
	}
	mstl_err(stl, "access version 0x%08x error\n", ver);
	MIPI_TOBYTES(ver, payload, (uint32_t)sizeof(payload));
	mipi_csi_stli_failsend(stl, ESTL_MipiHostAccessErr, 0U,
		payload, (uint32_t)sizeof(payload));
	return -1;
}

/* take a snapshot of regs */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_host_fusa_regs_snapshot(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	int32_t i;

	if (mstl_isen(stl, ESTL_MipiHostIRBackErr) == 0) {
		return;
	}

	for (i = 0; i < (int32_t)MIPI_HOST_FUSA_REG_NUM; i++) {
		env->regs[i] = mstl_getreg(stl, mipi_host_fusa_regs[i].offset) & mipi_host_fusa_regs[i].mask;
		mstl_dbg(stl, "snapshot 0x%04x: 0x%08x\n", mipi_host_fusa_regs[i].offset, env->regs[i]);
	}

	osal_set_bit((uint32_t)HOST_STL_FLAGS_REGSNAP, &stl->flags);
	return;
}

/* reset the snapshot of regs */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_host_fusa_regs_reset(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;

	if (mstl_isen(stl, ESTL_MipiHostIRBackErr) == 0) {
		return;
	}

	(void)memset((void *)env->regs, 0, sizeof(env->regs));
	mstl_dbg(stl, "snapshot reset\n");
	osal_clear_bit((uint32_t)HOST_STL_FLAGS_REGSNAP, &stl->flags);
	return;
}

/* check regs with snapshot */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_regs_check(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	int32_t ret = 0, i, retry_cnt, err_cnt;
	uint32_t regv;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];

	if (mstl_isen(stl, ESTL_MipiHostIRBackErr) == 0) {
		return 0;
	}

	if (osal_test_bit((uint32_t)HOST_STL_FLAGS_REGSNAP, &stl->flags) == false) {
		return 0;
	}

	for (i = 0; i < (int32_t)MIPI_HOST_FUSA_REG_NUM; i++) {
		retry_cnt = 0;
		err_cnt = 0;
		/* retry if comp failed */
		do {
			retry_cnt++;
			regv = mstl_getreg(stl, mipi_host_fusa_regs[i].offset) & mipi_host_fusa_regs[i].mask;
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
			if (mstl_ispile(stl, ESTL_MipiHostIRBackErr) != 0)
				regv = ~regv;
#endif
			if (regv != env->regs[i]) {
				err_cnt++;
			}
		} while ((err_cnt > 0) && (retry_cnt <= MIPI_HOST_RCMP_RETRY_MAX));
		/* verify error if failed >= MIPI_HOST_RCMP_RETRY_ERR */
		if (err_cnt >= MIPI_HOST_RCMP_RETRY_ERR) {
			mstl_err(stl, "reg check 0x%04x: 0x%08x != 0x%08x\n",
					mipi_host_fusa_regs[i].offset, regv, env->regs[i]);
			MIPI_TOBYTES(mipi_host_fusa_regs[i].offset, payload, MIPI_CSI_DIAG_PAYLOAD_2);
			MIPI_TOBYTES(regv, &payload[MIPI_CSI_DIAG_PAYLOAD_2], MIPI_CSI_DIAG_PAYLOAD_2);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIRBackErr, 0U,
				payload, (uint32_t)sizeof(payload));
			ret = -1;
		}
	}

	return ret;
}

/* fusa clear by icnt mask */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_int_clear_imask(struct mipi_csi_stl_priv *stl, uint32_t imask)
{
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	const struct mipi_csi_stl_ireg *ireg;
	uint32_t st;
	uint32_t i;

	if ((ieap == NULL) || (stl->iomem == NULL)) {
		if (ieap == NULL) {
			mstl_err(stl, "%s ieap == NULL\n", __func__);
		} else {
			mstl_err(stl, "%s stl->iomem \n", __func__);
		}
		return -EINVAL;
	}

	st = mstl_getreg(stl, ieap->st_main);
	for (i = 0; i < ieap->num; i++) {
		ireg = &ieap->iregs[i];
		if (((imask & ((uint32_t)0x1 << ireg->icnt_n)) != 0U) &&
			((st & ireg->st_mask) != 0U))
			(void)mstl_getreg(stl, ireg->reg_st);
	}

	return 0;
}

/* fusa clear by lcrc mask */
static int32_t mipi_host_fusa_int_clear_lmask(struct mipi_csi_stl_priv *stl, uint32_t lmask)
{
	int32_t ret = 0;

	if (stl->ops_cb != NULL)
		ret = (stl->ops_cb(stl, MIPI_HOST_OPS_IPIMIS_STATUS, 1) != 0) ? 0 : -1;

	return ret;
}

#if 0
/* fusa clear by code mask */
static int32_t mipi_host_fusa_int_clear_cmask(struct mipi_csi_stl_priv *stl, uint32_t cmask)
{
	const struct mipi_csi_stl_error_desp *desp = stl->error_desp;
	uint32_t imask = 0U, lmask = 0U;
	int32_t ret;

	while (desp->name != NULL) {
		if ((cmask & (0x1U << desp->bit)) != 0U) {
			imask |= desp->imask;
			lmask |= desp->lmask;
		}
		desp++;
	}

	if (imask != 0U)
		ret = mipi_host_fusa_int_clear_imask(stl, imask);
	if (lmask != 0U)
		ret |= mipi_host_fusa_int_clear_lmask(stl, lmask);

	return ret;
}
#endif

/* fusa mask enable */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_host_fusa_int_enable(struct mipi_csi_stl_priv *stl)
{
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	const struct mipi_csi_stl_ireg *ireg;
	uint32_t temp;
	uint32_t i;

	if ((ieap == NULL) || (stl->iomem == NULL)) {
		return;
	}

	if (osal_atomic_inc_return(&env->int_enable) != 1) {
		return;
	}

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) {
		mstl_dbg(stl, "fusa collect mask enable drop\n");
		return;
	}

	mstl_dbg(stl, "fusa collect mask enable\n");
	(void)mstl_getreg(stl, ieap->st_main);
	for (i = 0; i < ieap->num; i++) {
		ireg = &ieap->iregs[i];
		(void)mstl_getreg(stl, ireg->reg_st);
		temp = mstl_getreg(stl, ireg->reg_mask);
		temp &= ~(ireg->err_mask);
		temp |= ireg->err_mask;
		mstl_putreg(stl, ireg->reg_mask, temp);
	}
}

/* fusa mask disable */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_host_fusa_int_disable(struct mipi_csi_stl_priv *stl)
{
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	const struct mipi_csi_stl_ireg *ireg;
	uint32_t temp;
	uint32_t i;

	if ((ieap == NULL) || (stl->iomem == NULL)) {
		return;
	}

	if (osal_atomic_dec_return(&env->int_enable) != 0) {
		return;
	}

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) {
		mstl_dbg(stl, "fusa collect mask disable drop\n");
		return;
	}

	mstl_dbg(stl, "fusa collect mask disable\n");
	for (i = 0; i < ieap->num; i++) {
		ireg = &ieap->iregs[i];
		temp = mstl_getreg(stl, ireg->reg_mask);
		temp &= ~(ireg->err_mask);
		mstl_putreg(stl, ireg->reg_mask, temp);
	}
}

#if 0
static int32_t mipi_host_fusa_int_stimulate_one(struct mipi_csi_stl_priv *stl, const struct mipi_csi_stl_ireg *ireg)
{
	int32_t r, ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];

	mstl_dbg(stl, "int stimu %d(%s) ...\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
	env->int_status = 0U;
	mstl_putreg(stl, ireg->reg_force, ireg->err_mask);

	r = osal_sema_down_timeout(&env->int_sem, MIPI_HOST_INT_WAIT_MS);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
	if (mstl_ispile(stl, ESTL_MipiHostIntStimulateErr) != 0)
		env->int_status = 0U;
#endif
	mstl_dbg(stl, "int status 0x%x\n", env->int_status);
	if ((r < 0) || ((env->int_status & (0x1UL << ireg->icnt_n)) == 0U)) {
		/* timout(no interrupt cb) or status not match */
		mstl_err(stl, "int stimu %d(%s) error\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
		MIPI_TOBYTES(ireg->icnt_n, payload, MIPI_CSI_DIAG_PAYLOAD_1);
		MIPI_TOBYTES(ireg->reg_st, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
		if (env->cb_errvalid != 0U) {
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntStimulateErr, env->cb_errcode,
								   payload, (uint32_t)sizeof(payload));
			env->cb_errvalid = 0U;
		} else {
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntStimulateErr, 0U,
								   payload, (uint32_t)sizeof(payload));
		}
		ret = -1;
	} else {
		mstl_dbg(stl, "int stimu %d(%s) done\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
		if (env->cb_errvalid != 0U) {
			mipi_csi_stli_succsend(stl, ESTL_MipiHostIntStimulateErr, env->cb_errcode); env->cb_errvalid = 0U;
		}
	}

	return ret;
}
#endif

static int32_t mipi_host_fusa_int_stimulate_do(struct mipi_csi_stl_priv *stl, int32_t *p_cnt, int32_t *p_err)
{
	int32_t ret = 0;
#if 0
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	const struct mipi_csi_stl_ireg *ireg;
	int32_t i, ret = 0;

	*p_cnt = 0;
	*p_err = 0;
	for (i = 0; i < ieap->num; i++) {
		ireg = &ieap->iregs[i];
		if (((0x1UL << ireg->icnt_n) & MIPI_HOST_INT_STIMU_MASK) == 0U) {
			continue;
		}

		(*p_cnt)++;
		if (mipi_host_fusa_int_stimulate_one(stl, ireg) < 0) {
			ret = -1;
			(*p_err)++;
		}
	}
#endif

	return ret;
}

/* interrupt stimulation test */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_int_stimulate(struct mipi_csi_stl_priv *stl)
{
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	int32_t ret, cnt = 0, err = 0;

	if (mstl_isen(stl, ESTL_MipiHostIntStimulateErr) == 0) {
		return 0;
	}

	if ((ieap == NULL) || (stl->iomem == NULL)) {
		return 0;
	}

	mipi_csi_stl_inhook(stl, 0,
		((osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) ? (int32_t)MIPI_HOST_INT_STIMU_MASK : 0),  /* qacfix: conversion */
		MIPI_CSI_VMASK_ALLBITS);
	mipi_host_fusa_int_enable(stl);
	osal_set_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags);

	ret = mipi_host_fusa_int_stimulate_do(stl, &cnt, &err);

	osal_clear_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags);
	mipi_host_fusa_int_disable(stl);
	mipi_csi_stl_inhook(stl, 1,
		((osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) ? (int32_t)MIPI_HOST_INT_STIMU_MASK : 0), /* qacfix: conversion */
		MIPI_CSI_VMASK_ALLBITS);

	if (ret != 0) {
		mstl_err(stl, "int stimu %d/%d error\n", err, cnt);
	} else {
		mstl_info(stl, "int stimu %d/%d done\n", cnt, ieap->num);
	}
	return ret;
}

/* interrupt failed check */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_int_failed_check(struct mipi_csi_stl_priv *stl)
{
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	const struct mipi_csi_stl_ireg *ireg;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];
	int32_t ret = 0;
	uint32_t fatal, val, i;

	if (mstl_isen(stl, ESTL_MipiHostIntFailedErr) == 0) {
		return 0;
	}

	if ((ieap == NULL) || (stl->iomem == NULL)) {
		return 0;
	}

	for (i = 0; i < ieap->num; i++) {
		ireg = &ieap->iregs[i];
		val = mstl_getreg(stl, ireg->reg_st);
		fatal = mstl_getreg(stl, ireg->reg_mask);
		fatal = fatal & val;
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
		if (mstl_ispile(stl, ESTL_MipiHostIntFailedErr) != 0)
			fatal = 1U;
#endif
		if (fatal != 0U) {
			mstl_err(stl, "int failed %d(%s) error 0x%x\n", ireg->icnt_n, stl->iname[ireg->icnt_n], fatal);
			MIPI_TOBYTES(ireg->icnt_n, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(fatal, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntFailedErr, 0U,
				payload, (uint32_t)sizeof(payload));
			ret = -1;
		}
	}
	return ret;
}

/* fault reinject test */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_fault_reinject_test(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	const struct mipi_csi_stl_ireg *ireg;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];
	int32_t r, ret = 0, cnt = 0, err = 0;
	uint32_t i;

	if (mstl_isen(stl, ESTL_MipiHostFaultInjectErr) == 0) {
		return 0;
	}

	if ((ieap == NULL) || (stl->iomem == NULL)) {
		return 0;
	}

	mipi_csi_stl_inhook(stl, 0,
		((osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) ? (int32_t)MIPI_HOST_INT_REINJ_MASK : 0), /* qacfix: conversion */
		MIPI_CSI_VMASK_ALLBITS);
	mipi_host_fusa_int_enable(stl);
	osal_set_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags);
	for (i = 0; i < ieap->num; i++) {
		ireg = &ieap->iregs[i];
		if (((0x1UL << ireg->icnt_n) & MIPI_HOST_INT_REINJ_MASK) == 0U) {
			continue;
		}
		mstl_dbg(stl, "reinject %d(%s) ...\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
		cnt++;
		env->int_status = 0U;
		mstl_putreg(stl, ireg->reg_force, ireg->err_mask);

		r = osal_sema_down_timeout(&env->int_sem, MIPI_HOST_INT_WAIT_MS);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
		if (mstl_ispile(stl, ESTL_MipiHostFaultInjectErr) != 0)
			env->int_status = 0U;
#endif
		mstl_dbg(stl, "in status 0x%x\n", env->int_status);
		if ((r < 0) || ((env->int_status & (0x1UL << ireg->icnt_n)) == 0U)) {
			/* timout(no interrupt cb) or status not match */
			mstl_err(stl, "reinject %d(%s) error\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
			MIPI_TOBYTES(ireg->icnt_n, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(ireg->reg_st, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			if (env->cb_errvalid != 0U) {
				mipi_csi_stli_failsend(stl, ESTL_MipiHostFaultInjectErr, env->cb_errcode,
					payload, (uint32_t)sizeof(payload));
				env->cb_errvalid = 0U;
			} else {
				mipi_csi_stli_failsend(stl, ESTL_MipiHostFaultInjectErr, 0U,
					payload, (uint32_t)sizeof(payload));
			}
			err++;
			ret = -1;
		} else {
			mstl_dbg(stl, "reinject %d(%s) done\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
			if (env->cb_errvalid != 0U) {
				mipi_csi_stli_succsend(stl, ESTL_MipiHostFaultInjectErr, env->cb_errcode);
				env->cb_errvalid = 0U;
			}
		}
	}
	osal_clear_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags);
	mipi_host_fusa_int_disable(stl);
	mipi_csi_stl_inhook(stl, 1,
		((osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) ? (int32_t)MIPI_HOST_INT_REINJ_MASK : 0), /* qacfix: conversion */
		MIPI_CSI_VMASK_ALLBITS);

	if (ret != 0) {
		mstl_err(stl, "reinject %d/%d error\n", err, cnt);
	} else {
		mstl_info(stl, "reinject %d/%d done\n", cnt, ieap->num);
	}
	return ret;
}

/* sanity idle check */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_sanity_idle_check(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];
	int32_t reg_st;
	int8_t icnt_x;

	if (mstl_isen(stl, ESTL_MipiHostSanityCheckErr) == 0) {
		return 0;
	}

	if ((ieap == NULL) || (icnt >= (uint32_t)MIPI_CSI_ICNT_MAX)) {
		return 0;
	}
	icnt_x = stl->icnt_x[icnt];
	if (icnt_x == (int8_t)MIPI_CSI_ICNT_INVALID) {
		return 0;
	}

	reg_st = (int32_t)(ieap->iregs[icnt_x].reg_st);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
	if (mstl_ispile(stl, ESTL_MipiHostSanityCheckErr) != 0)
		fatal |= MIPI_HOST_FIFO_NEMPTY_FS;
#endif
	if (((fatal & MIPI_HOST_FIFO_NEMPTY_FS) != 0U) &&
		((reg_st == REG_MIPI_HOST_INT_ST_FAP_IPI) ||
		 (reg_st == REG_MIPI_HOST_INT_ST_FAP_IPI2) ||
		 (reg_st == REG_MIPI_HOST_INT_ST_FAP_IPI3) ||
		 (reg_st == REG_MIPI_HOST_INT_ST_FAP_IPI4))) {
		mstl_err(stl, "sanity fifo %d(%s):0x%x error\n", icnt, stl->iname[icnt], fatal);
		MIPI_TOBYTES(icnt, payload, MIPI_CSI_DIAG_PAYLOAD_1);
		MIPI_TOBYTES((uint32_t)reg_st, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3); /* qacfix: conversion */
		if (env->cb_errvalid != 0U) {
			mipi_csi_stli_failsend(stl, ESTL_MipiHostSanityCheckErr,  env->cb_errcode,
				payload, (uint32_t)sizeof(payload));
			env->cb_errvalid = 0U;
		} else {
			mipi_csi_stli_failsend(stl, ESTL_MipiHostSanityCheckErr, 0U,
				payload, (uint32_t)sizeof(payload));
		}
		return -1;
	}
	return 0;
}
#ifdef __QNX__
extern void mipi_host_fusa_mask_check(struct mipi_csi_stl_priv *stl);
#endif
/**
 * @NO{S10E03C03}
 * @ASIL{B}
 * @brief mipi host stl callback: periodic_check
 *
 * @param[in] stl_p: mipi host stl struct pointer of host device
 * @param[in] cb_info: diag callback info struct pointer
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_periodic_check_cb(void *stl_p, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_csi_stl_priv *stl = (struct mipi_csi_stl_priv *)stl_p;
	struct mipi_host_fusa_env *env;

	if ((stl_p == NULL) || (cb_info == NULL))
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	env = (struct mipi_host_fusa_env *)stl->priv;
	if (env == NULL)
		return -EINVAL;

	mstl_dbg(stl, "%s %d\n", __func__, cb_info->fchm_err.fchm_err_code);

	osal_mutex_lock(&env->reg_periodic_mutex);
	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags) != false) {
		(void)mipi_host_fusa_access_check(stl);
	}
	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_START, &stl->flags) != false) {
		(void)mipi_host_fusa_regs_check(stl);
		(void)mipi_host_fusa_int_failed_check(stl);
#ifdef __QNX__
		(void)mipi_host_fusa_mask_check(stl);
#endif
	}

	if (cb_info->fchm_err.fchm_err_code != 0U) {
		mstl_dbg(stl, "fusa periodic check cb error=0x%x id=0x%x\n",
			cb_info->fchm_err.fchm_err_code, cb_info->fchm_err.fchm_id);
	}
	osal_mutex_unlock(&env->reg_periodic_mutex);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void mipi_host_ipi_auto_ignore(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal)
{
#if MIPI_HOST_IGN_IPI_PORT_EN > 0U
	/*
	 * ignore followed error only if:
	 * port masked by: MIPI_HOST_IGN_IPI_PORT_EN
	 * fatal valid: not 0U
	 * icnt=0(erm ipi) or icnt masked by MIPI_HOST_INT_IPI_MASK
	 * not in ignore time now
	 */
	if (((MIPI_HOST_IGN_IPI_PORT_EN & (0x1U << (uint32_t)stl->port)) == 0U) ||
		(fatal == 0U) || ((icnt != 0U) && ((MIPI_HOST_INT_IPI_MASK & (uint32_t)(0x01UL << icnt)) == 0U))) /* qacfix: conversion */
		return;
	if (mipi_csi_stli_isignore(stl))
		return;

	mstl_info(stl, "ipi auto ignore %ums\n", MIPI_HOST_IGN_IPI_US);
	(void)mipi_csi_stl_ignore(stl, MIPI_HOST_IGN_IPI_US);
#endif
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_lcrc_cb(struct mipi_csi_stl_priv *stl, const struct mipi_csi_stl_error_desp *desp, int32_t isinvalid)
{
	uint32_t fatal = 0u;
	uint16_t errcode;
	struct mipi_host_fusa_env *env;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];

	if (desp != NULL) {
		if (stl->ops_cb != NULL)
			fatal = (uint32_t)stl->ops_cb(stl, MIPI_HOST_OPS_IPIMIS_STATUS, 1);

		errcode = desp->code;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		env = (struct mipi_host_fusa_env *)stl->priv;
		if (stl->err_cb != NULL) {
			/* drop cb: as ap_ipi# */
			stl->err_cb(stl, MIPI_HOST_APIPI_ICNT_NUM + (uint32_t)desp->code - (uint32_t)stl->error_desp[0].code - 1U, 0U);
		}
		if (isinvalid != 0) {
			mstl_dbg(stl, "  %s(%d) = 0x%x invalid %u/%u and drop\n",
					desp->name, desp->code, fatal,
					env->start_invalid, env->count_invalid);
			/* invalid clear */
			mipi_csi_stli_succsend(stl, ESTL_MipiHostIntFatalErr, errcode);
			return MIPI_NO_ERROR_PRINT;
		}
		mstl_dbg(stl, "  %s(%d) = 0x%x\n",
				desp->name, desp->code, fatal);
		env->cb_errcode = errcode;

		if (fatal == 0U) {
			if (mstl_isen(stl, ESTL_MipiHostIntInvalidErr) == 0) {
				return 0;
			}
			if (mipi_csi_stli_isignore(stl))
				mstl_dbg(stl, "int invalid %d(%s) error", errcode, desp->name);
			else
				mstl_err(stl, "int invalid %d(%s) error", errcode, desp->name);
			MIPI_TOBYTES(errcode, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(fatal, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntInvalidErr, env->cb_errcode,
				payload, (uint32_t)sizeof(payload));
		} else {
			if (mstl_isen(stl, ESTL_MipiHostIntFatalErr) == 0) {
				return 0;
			}
			MIPI_TOBYTES(errcode, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(fatal, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			if (mipi_csi_stli_isignore(stl))
				mstl_dbg(stl, "int fatal %d(%s):0x%x error", errcode, desp->name, fatal);
			else
				mstl_err(stl, "int fatal %d(%s):0x%x error", errcode, desp->name, fatal);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntFatalErr, env->cb_errcode,
				payload, (uint32_t)sizeof(payload));
			mipi_host_ipi_auto_ignore(stl, 0, fatal);

			/* if cleared? */
			if (stl->ops_cb != NULL) {
				fatal = (uint32_t)stl->ops_cb(stl, MIPI_HOST_OPS_IPIMIS_STATUS, 0);
				if (fatal == 0U) {
					mipi_csi_stli_succsend(stl, ESTL_MipiHostIntFatalErr, env->cb_errcode);
				}
			}
		}
		if (osal_test_bit((uint32_t)HOST_STL_FLAGS_INTFAULT, &stl->flags) != false) {
			osal_sema_up(&env->int_sem);
		}
	} else {
		mstl_err(stl, "lcrc stl desp invalid\n");
	}

	return 0;
}

static int32_t mipi_host_fusa_err_isinvalid(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;

	/* test: fusa test or inject */
	if ((osal_test_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags) != false) ||
		(osal_test_bit((uint32_t)HOST_STL_FLAGS_INTFAULT, &stl->flags) != false)) {
		return 0;
	}
	/* running: start and before invalid frames */
	if ((osal_test_bit((uint32_t)CSI_STL_FLAGS_START, &stl->flags) != false)) {
		if (!mipi_csi_stli_isinvalid(stl)) {
			return 0;
		}
		env->start_invalid ++;
	}
	/* otherwise: invalid */
	env->count_invalid ++;
	return 1;
}

/**
 * @NO{S10E03C03}
 * @ASIL{B}
 * @brief mipi host stl callback: check_cb
 *
 * @param[in] stl_p: mipi host stl struct pointer of host device
 * @param[in] cb_info: diag callback info struct pointer
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_check_cb(void *stl_p, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_csi_stl_priv *stl = (struct mipi_csi_stl_priv *)stl_p;
	struct mipi_host_fusa_env *env;
	struct mipi_csi_stl_ierr *ieap;
	const struct mipi_csi_stl_ireg *ireg;
	const struct mipi_csi_stl_error_desp *desp;
	uint32_t status, fatal, i;
	int32_t isinvalid;
	uint16_t errcode;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM] = {0};

	if ((stl_p == NULL) || (cb_info == NULL))
		return -EINVAL;

	mstl_dbg(stl, "%s %d\n", __func__, cb_info->fchm_err.fchm_err_code);

	errcode = cb_info->fchm_err.fchm_err_code;
	stl->fchm_id = cb_info->fchm_err.fchm_id;
	stl->fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	isinvalid = mipi_host_fusa_err_isinvalid(stl);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	env = (struct mipi_host_fusa_env *)stl->priv;
	if (errcode < MIPI_PHY_RX0_PARITY_ERR) {
		desp = mipi_csi_stli_error_desp(stl, errcode);
		if (desp != NULL) {
			stl->event_id = desp->event_id;
			mstl_dbg(stl, "fusa err cb error=%d id=0x%x: b%d %s %s\n",
				errcode, stl->fchm_id,
				desp->bit, (desp->is_ce != 0U) ? "ce" : "nce", desp->name);
			if (desp->imask == 0U) {
				return mipi_host_fusa_lcrc_cb(stl, desp, isinvalid);
			}
		} else {
			mstl_dbg(stl, "fusa err cb error=%d id=0x%x\n",
				errcode, stl->fchm_id);
		}
		ieap = stl->ieap;
		if (ieap == NULL) {
			return -1;
		}
		status = mstl_getreg(stl, ieap->st_main);
		mstl_dbg(stl, "  ST_AP_MAIN(0x%03X) = 0x%x\n",
			ieap->st_main, status);
#ifdef __QNX__
		if (status == 0U) {
			mstl_info(stl, "interrupt status is 0, enable %d, %d fusa\n",
					stl->fchm_id, errcode);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntFatalErr, errcode,
						payload, (uint32_t)sizeof(payload));
			mipi_csi_stli_succsend(stl, ESTL_MipiHostIntFatalErr, errcode);
			return 0;
		}
#endif
		for (i = 0; i < ieap->num; i++) { /* qacfix: conversion */
			ireg = &ieap->iregs[i];
			if ((status & ireg->st_mask) == 0U) {
				continue;
			}
			fatal = mstl_getreg(stl, ireg->reg_st);
			if (stl->err_cb != NULL) {
				/* drop cb */
				stl->err_cb(stl, ireg->icnt_n, fatal);
			}
			if (isinvalid == 0) {
				/* do fusa interrupt only if valid */
				mstl_dbg(stl, "    %s(0x%03X): 0x%x\n",
					stl->iname[ireg->icnt_n], ireg->reg_st, fatal);
				env->cb_errcode = errcode;
				env->cb_errvalid = 1U;
				(void)mipi_csi_stl_interrupt(stl, ireg->icnt_n, fatal);
			} else {
				/* print it as debug and do nothing if invalid */
				mstl_dbg(stl, "    %s(0x%03X): 0x%x invalid %u/%u and drop\n",
					stl->iname[ireg->icnt_n], ireg->reg_st, fatal,
					env->start_invalid, env->count_invalid);
				/* invalid clear */
				mipi_csi_stli_failsend(stl, ESTL_MipiHostIntFatalErr, errcode,
						payload, (uint32_t)sizeof(payload));
				mipi_csi_stli_succsend(stl, ESTL_MipiHostIntFatalErr, errcode);
			}
			status &= ~ireg->st_mask;
			if (status == 0U)
				break;
		}
	}else {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
			if (cb_info->fchm_err.fchm_err_code >= MIPI_PHY_RX0_PARITY_ERR || cb_info->fchm_err.fchm_err_code <= MIPI_PHY_RX2_PARITY_ERR) {
#else
			if (cb_info->fchm_err.fchm_err_code >= MIPI_PHY_RX0_PARITY_ERR || cb_info->fchm_err.fchm_err_code <= MIPI_PHY_RX5_PARITY_ERR) {
#endif
			desp = mipi_csi_stli_error_desp(stl, errcode);
			if (desp != NULL)
				stl->event_id = desp->event_id;
			fatal = mphystl_getreg(stl, MIPI_PHY_PPI_RW_PARITY_TEST);
			if (stl->err_cb != NULL) {
				/* drop cb */
				stl->err_cb(stl, ESTL_MipiHostSanityCheckErr, fatal);
			}

			if (isinvalid == 0) {
				/* do fusa interrupt only if valid */
				env->cb_errcode = errcode;
				env->cb_errvalid = 1U;
				mphystl_putreg(stl, MIPI_PHY_PPI_RW_PARITY_TEST, 0x1);
				(void)mipi_csi_stl_interrupt(stl, ESTL_MipiHostSanityCheckErr, fatal);

			} else {
				/* print it as debug and do nothing if invalid */
				mstl_dbg(stl, "   fault: 0x%x invalid %u/%u and drop\n",
					fatal, env->start_invalid, env->count_invalid);
				/* invalid clear */
				mipi_csi_stli_failsend(stl, ESTL_MipiHostIntFatalErr, errcode,
						payload, (uint32_t)sizeof(payload));
				mipi_csi_stli_succsend(stl, ESTL_MipiHostIntFatalErr, errcode);
			}
		}
	}

	/* tell fchm do not print if invalid */
	return (isinvalid == 0) ? 0 : MIPI_NO_ERROR_PRINT;
}

#ifdef MIPI_HOST_STL_POLL_TIMER
static void mipi_host_fusa_poll_timer_func(osal_tiemr_t *t)
{
	struct mipi_host_fusa_env *env = from_timer(env, t, poll_timer);
	struct mipi_csi_stl_priv *stl;
	struct diag_cb_info cb_info = { 0 };

	if ((env == NULL) || (env->stl == NULL)) {
		return;
	}
	stl = env->stl;

	(void)mipi_host_fusa_periodic_check_cb(stl, &cb_info);
	osal_timer_start(&env->poll_timer, MIPI_HOST_STL_POLL_MS);
}
#endif

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_disable(struct mipi_csi_stl_priv *stl, uint32_t mask)
{
	int32_t ret = 0;

	if (stl->disable_mask == mask) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		mstl_debug(stl, "fusa has 0x%x %s\n", mask, (mask == 0U) ? "enable" : "disable");
		return 0;
	}

	if (mask == 0U) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		mstl_debug(stl, "clear before enable\n");
		mipi_host_fusa_int_clear_imask(stl, 0xFFFFFFFFU);
		mipi_host_fusa_int_clear_lmask(stl, 0xFFFFFFFFU);
	}

	if (stl->ops_cb != NULL) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		mstl_debug(stl, "set mask 0x%x %s\n", mask, (mask == 0U) ? "enable" : "disable");
		ret = stl->ops_cb(stl, MIPI_HOST_OPS_DISABLE_MASK, mask);
		if (ret == 0)
			stl->disable_mask = mask;
		if (mask == 0U)
			stl->ops_cb(stl, MIPI_HOST_OPS_IPIMIS_MASK, 0x0U);
		else
			stl->ops_cb(stl, MIPI_HOST_OPS_IPIMIS_MASK, 0xFU);
	}

	if ((ret == 0) && (mask != 0U)) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		mstl_debug(stl, "clear after disable 0x%x\n", mask);
		mipi_host_fusa_int_clear_imask(stl, 0xFFFFFFFFU);
		mipi_host_fusa_int_clear_lmask(stl, 0xFFFFFFFFU);
	}

	return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_init(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;

	(void)mipi_host_fusa_access_check(stl);

	(void)mipi_host_fusa_int_stimulate(stl);

#ifdef MIPI_HOST_STL_POLL_TIMER
	{
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;

		mstl_dbg(stl, "add poll timer\n");
		osal_timer_init(&env->poll_timer, mipi_host_fusa_poll_timer_func, stl);
	}
#endif

	env->count_invalid = 0U;
	env->start_invalid = 0U;
	mstl_info(stl, "init done\n");
	return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mipi_host_fusa_start(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	struct mipi_csi_stl_ierr *ieap;
	uint32_t status, fatal, i;
	const struct mipi_csi_stl_ireg *ireg;

	(void)mipi_host_fusa_access_check(stl);

	(void)mipi_host_fusa_fault_reinject_test(stl);

	(void)mipi_host_fusa_regs_snapshot(stl);

	ieap = stl->ieap;
	if (ieap != NULL) {
		status = mstl_getreg(stl, ieap->st_main);
		if (status != 0u) {
			mstl_info(stl, "ST_AP_MAIN(0x%03X) = 0x%x\n",
				ieap->st_main, status);
			for (i = 0; i < ieap->num; i++) { /* qacfix: conversion */
				ireg = &ieap->iregs[i];
				if ((status & ireg->st_mask) == 0U) {
					continue;
				}
				fatal = mstl_getreg(stl, ireg->reg_st);
				mstl_dbg(stl, "mipi fusa occur before stop %s(0x%03X): 0x%x\n",
					stl->iname[ireg->icnt_n], ireg->reg_st, fatal);
			}
		}
	}

	//mipi_host_fusa_int_enable(stl);
	mipi_host_fusa_disable(stl, MIPI_HOST_FUSA_ENABLE_ALL);

	env->start_invalid = 0U;
	mstl_info(stl, "start done\n");
	return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_stop(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	osal_mutex_lock(&env->reg_periodic_mutex);

	(void)mipi_host_fusa_regs_reset(stl);

	//mipi_host_fusa_int_disable(stl);
	mipi_host_fusa_disable(stl, MIPI_HOST_FUSA_DISABLE_ALL);
	if (env->start_invalid != 0U)
		mstl_info(stl, "stop done inv %u\n", env->start_invalid);
	else
		mstl_info(stl, "stop done\n");
	osal_mutex_unlock(&env->reg_periodic_mutex);

	return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mipi_host_fusa_deinit(struct mipi_csi_stl_priv *stl)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	struct mipi_csi_stl_ierr *ieap;
	uint32_t status, fatal, i;
	const struct mipi_csi_stl_ireg *ireg;

#ifdef MIPI_HOST_STL_POLL_TIMER
	mstl_dbg(stl, "del poll timer\n");
	osal_timer_stop(&env->poll_timer);
#endif

	ieap = stl->ieap;
	if (ieap != NULL) {
		status = mstl_getreg(stl, ieap->st_main);
		if (status != 0u) {
			mstl_info(stl, "ST_AP_MAIN(0x%03X) = 0x%x\n",
				ieap->st_main, status);
			for (i = 0; i < ieap->num; i++) { /* qacfix: conversion */
				ireg = &ieap->iregs[i];
				if ((status & ireg->st_mask) == 0U) {
					continue;
				}
				fatal = mstl_getreg(stl, ireg->reg_st);
				mstl_dbg(stl, "mipi fusa occur after stop %s(0x%03X): 0x%x\n",
					stl->iname[ireg->icnt_n], ireg->reg_st, fatal);
			}
		}
	}

	if (env->count_invalid != 0U)
		mstl_info(stl, "deinit done inv %u\n", env->count_invalid);
	else
		mstl_info(stl, "deinit done\n");
	return 0;
}

/* host phy check:
 * lane_clk=0: stop stae check.
 * lane_clk=1: hs stae check.
 * lane_clk=#: phy cal check.
 **/
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_phychk(struct mipi_csi_stl_priv *stl, uint32_t lane, uint32_t lane_clk)
{
	int32_t ret = 0;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];
	uint16_t ncount = 0;
	uint32_t phystate;

#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
	if ((mstl_ispile(stl, ESTL_MipiHostDphyCheckErr) == 0) &&
		(lane_clk == MIPI_CSI_PILE_PHYCHK)) {
		return 0;
	}
#endif

	if ((lane_clk == 0U) || (lane_clk == MIPI_CSI_PILE_PHYCHK)) {
		if (mstl_isen(stl, ESTL_MipiHostDphyCheckErr) == 0) {
			return 0;
		}
		/* phy stop state check */
		phystate = mstl_getreg(stl, REG_MIPI_HOST_PHY_STOPSTATE);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
		if (mstl_ispile(stl, ESTL_MipiHostDphyCheckErr) != 0)
			phystate &= ~HOST_DPHY_STOP_DMASK;
#endif
		if ((phystate & HOST_DPHY_STOP_DMASK) != HOST_DPHY_LANE_STOP(lane)) {
			mstl_err(stl, "phy stop chk error state: 0x%x\n", phystate);
			MIPI_TOBYTES(MIPI_HOST_PHYCHK_STOP, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(phystate, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostDphyCheckErr, 0U,
				payload, (uint32_t)sizeof(payload));
			ret = -1;
		}
	} else if (lane_clk == 1U) {
		if (mstl_isen(stl, ESTL_MipiHostDphyCheckErr) == 0) {
			return 0;
		}
		/* phy hs state check */
		phystate = mstl_getreg(stl, REG_MIPI_HOST_PHY_RX);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
		if (mstl_ispile(stl, ESTL_MipiHostDphyCheckErr) != 0)
			phystate &= ~HOST_DPHY_RX_HS;
#endif
		if ((phystate & HOST_DPHY_RX_HS) != HOST_DPHY_RX_HS) {
			mstl_err(stl, "phy hs chk error state: 0x%x\n", phystate);
			MIPI_TOBYTES(MIPI_HOST_PHYCHK_HS, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(phystate, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostDphyCheckErr, 0U,
				payload, (uint32_t)sizeof(payload));
			ret = -1;
		}
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
	} else if ((lane_clk >= MIPI_HOST_PHY_CAL_LANECLK_M)
			|| (mstl_ispile(stl, ESTL_MipiHostCaliCheckErr) != 0)) {
#else
	} else if (lane_clk >= MIPI_HOST_PHY_CAL_LANECLK_M) {
#endif
		if (mstl_isen(stl, ESTL_MipiHostCaliCheckErr) == 0) {
			return 0;
		}
		/* phy hs cali check */
		do {
			phystate = mstl_getreg(stl, REG_MIPI_HOST_PHY_CAL);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
			if (mstl_ispile(stl, ESTL_MipiHostCaliCheckErr) != 0)
				phystate &= ~MIPI_HOST_PHY_CAL_SKEWCALHS;
#endif
			if ((phystate & MIPI_HOST_PHY_CAL_SKEWCALHS) != 0U) {
				break;
			}
			osal_mdelay(1); /* PRQA S 2877,2880 */ /* mdelay macro */
			ncount++;
		} while (ncount <= HOST_DPHY_CHECK_MAX);
		if (ncount > HOST_DPHY_CHECK_MAX) {
			mstl_err(stl, "phy %uHz cali chk error\n", lane_clk);
			MIPI_TOBYTES(MIPI_HOST_PHYCHK_CALI, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(lane_clk, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			mipi_csi_stli_failsend(stl, ESTL_MipiHostCaliCheckErr, 0U,
				payload, (uint32_t)sizeof(payload));
			ret = -1;
		}
	} else {
		/* check drop */
	}

	mstl_info(stl, "phychk %s", (ret != 0) ? "error" : "done\n");
	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_ioctl(struct mipi_csi_stl_priv *stl, void __user *data)
{
	int32_t ret = 0;
	mstl_dbg(stl, "fusa ioctl %pK\n", data);
	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_interrupt(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal)
{
	int32_t ret = 0;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	mstl_dbg(stl, "int icnt=%d(%s) fatal=0x%x\n", icnt, stl->iname[icnt], fatal);

	env->int_status |= ((uint32_t)0x1 << icnt);
	env->int_fatal = fatal;
	if (osal_test_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags) != false) {
		/* interrupt testing */
		osal_sema_up(&env->int_sem);
	} else {

		if (osal_test_bit((uint32_t)HOST_STL_FLAGS_INTFAULT, &stl->flags) != false)
			stl->ignore_ns = 0UL;
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
		if (mstl_ispile(stl, ESTL_MipiHostIntInvalidErr) != 0)
			fatal = 0U;
#endif
		/* interrupt fatal */
		if (fatal == 0U) {
			if (mstl_isen(stl, ESTL_MipiHostIntInvalidErr) == 0) {
				return 0;
			}
			if (mipi_csi_stli_isignore(stl))
				mstl_dbg(stl, "int invalid %d(%s) ignore", icnt, stl->iname[icnt]);
			else
				mstl_err(stl, "int invalid %d(%s) error", icnt, stl->iname[icnt]);
			MIPI_TOBYTES(icnt, payload, MIPI_CSI_DIAG_PAYLOAD_1);
			MIPI_TOBYTES(env->int_status, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
			if (env->cb_errvalid != 0U) {
				mipi_csi_stli_failsend(stl, ESTL_MipiHostIntInvalidErr, env->cb_errcode,
					payload, (uint32_t)sizeof(payload));
				mipi_csi_stli_succsend(stl, ESTL_MipiHostIntInvalidErr, env->cb_errcode);
				env->cb_errvalid = 0U;
			} else {
				mipi_csi_stli_failsend(stl, ESTL_MipiHostIntInvalidErr, 0U,
					payload, (uint32_t)sizeof(payload));
				mipi_csi_stli_succsend(stl, ESTL_MipiHostIntInvalidErr, 0U);
			}
		} else {
			if (mipi_host_fusa_sanity_idle_check(stl, icnt, fatal) == 0){
				if (mstl_isen(stl, ESTL_MipiHostIntFatalErr) == 0) {
					return 0;
				}
				MIPI_TOBYTES(icnt, payload, MIPI_CSI_DIAG_PAYLOAD_1);
				MIPI_TOBYTES(fatal, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);

				if (icnt == 1u && (((fatal & MIPI_HOST_FUSA_PHY_FATAL_MASK) != 0u) && ((fatal & MIPI_HOST_FUSA_PHY_MASK) == 0u))) {
					//fchm_code_detect_switch(stl->fchm_id, env->cb_errcode, 1);
					if (osal_test_bit((uint32_t)HOST_STL_FLAGS_INTFAULT, &stl->flags) != false)
						osal_sema_up(&env->int_sem);
					return ret;
				}

				if (mipi_csi_stli_isignore(stl))
					mstl_dbg(stl, "int fatal %d(%s):0x%x ignore", icnt, stl->iname[icnt], fatal);
				else
					mstl_err(stl, "int fatal %d(%s):0x%x error", icnt, stl->iname[icnt], fatal);

				if (env->cb_errvalid != 0U) {
					mipi_csi_stli_failsend(stl, ESTL_MipiHostIntFatalErr, env->cb_errcode,
						payload, (uint32_t)sizeof(payload));
					/* auto clear? */
					mipi_csi_stli_succsend(stl, ESTL_MipiHostIntFatalErr, env->cb_errcode);
					env->cb_errvalid = 0U;
				} else {
					mipi_csi_stli_failsend(stl, ESTL_MipiHostIntFatalErr, 0U,
						payload, (uint32_t)sizeof(payload));
					mipi_csi_stli_succsend(stl, ESTL_MipiHostIntFatalErr, 0U);
				}

				mipi_host_ipi_auto_ignore(stl, icnt, fatal);
			}
		}
		if (osal_test_bit((uint32_t)HOST_STL_FLAGS_INTFAULT, &stl->flags) != false) {
			osal_sema_up(&env->int_sem);
		}
	}

	return ret;
}

static int32_t mipi_host_fusa_rcompare_isneed(struct mipi_csi_stl_priv *stl, uint32_t reg)
{
	struct mipi_csi_stl_ierr *ierr = stl->ierr;
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	uint32_t i;

	if (mstl_isen(stl, ESTL_MipiHostRBackErr) == 0) {
		return 0;
	}

	/* drop force regs compare */
	if (ierr != NULL) {
		for (i = 0; i < ierr->num; i++) {
			if (reg == ierr->iregs[i].reg_force) {
				return 0;
			}
		}
	}
	if (ieap != NULL) {
		for (i = 0; i < ieap->num; i++) {
			if (reg == ieap->iregs[i].reg_force) {
				return 0;
			}
		}
	}

	return 1;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t mipi_host_fusa_rcompare(struct mipi_csi_stl_priv *stl, uint32_t reg, uint32_t value)
{
	int32_t ret = 0, retry_cnt = 0, err_cnt = 0, i;
	uint32_t regv, regm = MIPI_CSI_RCMP_REGV_MASK;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];

	if (mipi_host_fusa_rcompare_isneed(stl, reg) == 0) {
		return 0;
	}

	for (i = 0; i < (int32_t)MIPI_HOST_FUSA_RCSPEC_REG_NUM; i++) { /* qacfix: conversion */
		if (reg == mipi_host_fusa_rcspec_regs[i].offset) {
			regm = mipi_host_fusa_rcspec_regs[i].mask;
			break;
		}
	}

	/* retry if comp failed */
	do {
		retry_cnt++;
		regv = mstl_getreg(stl, reg);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
		if (mstl_ispile(stl, ESTL_MipiHostRBackErr) != 0)
			regv = ~regv;
#endif
		if ((regv & regm) != (value & regm)) {
			err_cnt++;
		}
	} while ((err_cnt > 0) && (retry_cnt <= MIPI_HOST_RCMP_RETRY_MAX));
	/* verify error if failed >= MIPI_HOST_RCMP_RETRY_ERR */
	if (err_cnt >= MIPI_HOST_RCMP_RETRY_ERR) {
		mstl_err(stl, "reg rcomp 0x%04x: 0x%08x != 0x%08x\n",
				reg, regv, value);
		MIPI_TOBYTES(reg, payload, MIPI_CSI_DIAG_PAYLOAD_2);
		MIPI_TOBYTES(regv, &payload[MIPI_CSI_DIAG_PAYLOAD_2], MIPI_CSI_DIAG_PAYLOAD_2);
		mipi_csi_stli_failsend(stl, ESTL_MipiHostRBackErr, 0U,
			payload, (uint32_t)sizeof(payload));
		ret = -1;
	}

	return ret;
}

static void mipi_host_stl_auto_do(struct mipi_csi_stl_priv *stl, uint32_t fun_mask)
{
	uint32_t fun_back = 0U;

	if (stl->fun_mask != NULL) {
		fun_back = *stl->fun_mask;
		*stl->fun_mask = ~fun_mask;
	}

	(void)mipi_host_fusa_access_check(stl);

	(void)mipi_host_fusa_int_stimulate(stl);

	(void)mipi_host_fusa_fault_reinject_test(stl);

	if (stl->fun_mask != NULL) {
		*stl->fun_mask = fun_back;
	}

	return;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_inject_fault(struct mipi_csi_stl_priv *stl, const struct mipi_csi_stl_ireg *ireg,
		uint32_t vmask, const char *buf, int32_t nowait)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	int32_t r, ret = 0;

	mstl_info(stl, "inject %s fault: %d(%s) ...\n",
		buf, ireg->icnt_n, stl->iname[ireg->icnt_n]);
	mipi_host_fusa_int_enable(stl);
	if (nowait == 0)
		osal_set_bit((uint32_t)HOST_STL_FLAGS_INTFAULT, &stl->flags);

	env->int_status = 0U;
	mstl_putreg(stl, ireg->reg_force, ireg->err_mask & vmask);

	if (nowait == 0) {
		r = osal_sema_down_timeout(&env->int_sem, MIPI_HOST_INT_WAIT_MS);
		if ((r < 0) ||
			(((env->int_status & (0x1UL << ireg->icnt_n)) == 0U) && (osal_test_bit((uint32_t)HOST_STL_FLAGS_SELFCHECK, &stl->flags) == false)) ) {
			ret = (r < 0) ? r : -EFAULT;
		}
	}

	if (nowait == 0)
		osal_clear_bit((uint32_t)HOST_STL_FLAGS_INTFAULT, &stl->flags);
	mipi_host_fusa_int_disable(stl);

	if (ret != 0)
		mstl_err(stl, "inject %s fault: %d(%s) error\n",
			buf, ireg->icnt_n, stl->iname[ireg->icnt_n]);
	else
		mstl_info(stl, "inject %s fault: %d(%s) done\n",
			buf, ireg->icnt_n, stl->iname[ireg->icnt_n]);
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t mipi_host_fusa_inject_lcrc_fault(struct mipi_csi_stl_priv *stl, uint32_t lmask)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;

	if (stl->ops_cb != NULL)
		ret = stl->ops_cb(stl, MIPI_HOST_OPS_IPIMIS_SET, lmask);

	if (0 != osal_sema_down_timeout(&env->int_sem, MIPI_HOST_INT_WAIT_MS)) {
		mstl_err(stl, "osal_sema_down_timeout timeout \n");
		return -1;
	}

	return ret;
}

#if 0
static int32_t mipi_host_fusa_inject_test(struct mipi_csi_stl_priv *stl, const struct mipi_csi_stl_ireg *ireg, uint32_t vmask)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_host_fusa_env *env = (struct mipi_host_fusa_env *)stl->priv;
	uint8_t payload[MIPI_CSI_DIAG_PAYLOAD_NUM];
	int32_t r, ret = 0;

	mstl_info(stl, "inject %d(%s) ...\n",
			ireg->icnt_n, stl->iname[ireg->icnt_n]);
	mipi_csi_stl_inhook(stl, 0, (int32_t)ireg->icnt_n, vmask); /* qacfix: conversion */
	mipi_host_fusa_int_enable(stl);
	osal_set_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags);

	env->int_status = 0U;
	mstl_putreg(stl, ireg->reg_force, ireg->err_mask & vmask);

	r = osal_sema_down_timeout(&env->int_sem, MIPI_HOST_INT_WAIT_MS);
	mstl_dbg(stl, "int status 0x%x\n", env->int_status);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
	if (mstl_ispile(stl, ESTL_MipiHostIntStimulateErr) != 0)
		env->int_status = 0;
#endif
	if ((r < 0) || ((env->int_status & (0x1UL << ireg->icnt_n)) == 0U)) {
		/* timout(no interrupt cb) or status not match */
		mstl_dbg(stl, "inject %d(%s) error r=%d status=0x%x\n",
				ireg->icnt_n, stl->iname[ireg->icnt_n], r, env->int_status);
		MIPI_TOBYTES(ireg->icnt_n, payload, MIPI_CSI_DIAG_PAYLOAD_1);
		MIPI_TOBYTES(ireg->reg_st, &payload[MIPI_CSI_DIAG_PAYLOAD_1], MIPI_CSI_DIAG_PAYLOAD_3);
		if (env->cb_errvalid != 0U) {
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntStimulateErr, env->cb_errcode,
								   payload, (uint32_t)sizeof(payload));
			env->cb_errvalid = 0U;
		} else {
			mipi_csi_stli_failsend(stl, ESTL_MipiHostIntStimulateErr, 0U,
								   payload, (uint32_t)sizeof(payload));
		}
		ret = -EFAULT;
	} else {
		mstl_dbg(stl, "inject %d(%s) done\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
		if (env->cb_errvalid != 0U) {
			mipi_csi_stli_succsend(stl, ESTL_MipiHostIntStimulateErr, env->cb_errcode);
			env->cb_errvalid = 0U;
		}
	}

	osal_clear_bit((uint32_t)HOST_STL_FLAGS_INTTEST, &stl->flags);
	mipi_host_fusa_int_disable(stl);
	mipi_csi_stl_inhook(stl, 1, (int32_t)ireg->icnt_n, vmask); /* qacfix: conversion */

	if (ret != 0)
		mstl_err(stl, "inject %d(%s) error\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);
	else
		mstl_info(stl, "inject %d(%s) done\n", ireg->icnt_n, stl->iname[ireg->icnt_n]);

	return ret;
}
#endif

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_inject(struct mipi_csi_stl_priv *stl, int32_t inap, uint32_t vmask, const char *buf, int32_t fault)
{
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	const struct mipi_csi_stl_ireg *ireg;
	int32_t intmask_set = 0, ret = 0;

	if (inap == MIPI_CSI_INJECT_AUTO) {
		mstl_info(stl, "inject auto ...\n");
		mipi_host_stl_auto_do(stl, MIPI_HOST_STL_INJ_AUTO_DEFAULT);
		return 0;
	} else if (inap == MIPI_CSI_INJECT_NOMATCH) {
		mstl_dbg(stl, "inject %s fault: 0x%x(%s) ...\n",
			buf, vmask, "ipi#_crc_line_err");
		ret = mipi_host_fusa_inject_lcrc_fault(stl, vmask);
		if (ret < 0) {
			mstl_err(stl, "inject %s fault: 0x%x(%s) error\n",
				buf, vmask, "ipi#_crc_line_err");

		} else {
			mstl_dbg(stl, "inject %s fault: 0x%x(%s) done\n",
				buf, vmask, "ipi#_crc_line_err");
		}
		return ret;
	} else {
		/*do nothing*/
	}

	/* disable collect mask for one fault */
	if ((fault > 2) && (osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) == false)) {
		osal_set_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
		intmask_set = 1;
	}

	if ((inap >= 0) && (ieap != NULL) && ((uint32_t)inap < ieap->num)) { /* qacfix: conversion */
		ireg = &ieap->iregs[inap];

		if (vmask == 0U) {
			mstl_info(stl, "inject %d(%s) vmaske ignored\n",
					ireg->icnt_n, stl->iname[ireg->icnt_n]);
		} else if (fault != 0) {
			ret = mipi_host_fusa_inject_fault(stl, ireg, vmask, buf, fault - 1);
		// } else if (((0x1UL << ireg->icnt_n) & (MIPI_HOST_INT_STIMU_MASK | MIPI_HOST_INT_REINJ_MASK)) == 0U) {
		// 	mstl_info(stl, "inject %d(%s) masked ignore\n",
		// 		ireg->icnt_n, stl->iname[ireg->icnt_n]);
		// } else {
		//	ret = mipi_host_fusa_inject_test(stl, ireg, vmask);
		} else {
			/*do nothing*/
		}
	} else {
		mstl_err(stl, "inject not support: %s\n", buf);
		ret = -EINVAL;
	}

	if (intmask_set != 0)
		osal_clear_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
	return ret;
}

/**
 * @NO{S10E03C03}
 * @ASIL{B}
 * @brief mipi host stl callback: inject_cb
 *
 * @param[in] stl_p: mipi host stl struct pointer of host device
 * @param[in] cb_info: diag callback info struct pointer
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mipi_host_fusa_inject_cb(void *stl_p, struct diag_cb_info *cb_info)
{
	struct mipi_csi_stl_priv *stl = NULL;
	struct mipi_csi_stl_ierr *ieap = NULL;
	const struct mipi_csi_stl_ireg *ireg;
	const struct mipi_csi_stl_error_desp *desp;
	int32_t ret = -ERANGE, inap;
	uint32_t vmask;
	struct mipi_host_fusa_env *env;

	if ((stl_p == NULL) || (cb_info == NULL))
		return -EINVAL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	stl = (struct mipi_csi_stl_priv *)stl_p;
	ieap = stl->ieap;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	env = (struct mipi_host_fusa_env *)stl->priv;
	if (env == NULL)
		return -EINVAL;

	mstl_dbg(stl, "%s %d\n", __func__, cb_info->fchm_err.fchm_err_code);

	mipi_host_fusa_disable(stl, MIPI_HOST_FUSA_ENABLE_ALL);
	osal_set_bit(HOST_STL_FLAGS_INTFAULT, &stl->flags);

	desp = mipi_csi_stli_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if (desp->imask != 0U) {
			for (inap = 0; (uint32_t)inap < ieap->num; inap++) {
				ireg = &ieap->iregs[inap];
				if ((desp->imask & (0x1UL << ireg->icnt_n)) != 0U) {
					vmask = desp->vmask[ireg->icnt_n];
					// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
					ret = mipi_host_fusa_inject(stl, inap, vmask, "inject", desp->prio);
				}
			}
		} else if (desp->lmask != 0U) {
			// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			ret = mipi_host_fusa_inject(stl, MIPI_CSI_INJECT_NOMATCH, desp->lmask, "inject", desp->prio);
		} else {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
			if ((desp->code == MIPI_PHY_RX0_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx0) ||
				(desp->code == MIPI_PHY_RX1_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx1) ||
				(desp->code == MIPI_PHY_RX2_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx4) ) {
#else
				if ((desp->code == MIPI_PHY_RX0_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx0) ||
					(desp->code == MIPI_PHY_RX1_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx1) ||
					(desp->code == MIPI_PHY_RX2_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx2) ||
					(desp->code == MIPI_PHY_RX3_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx3) ||
					(desp->code == MIPI_PHY_RX4_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx4) ||
					(desp->code == MIPI_PHY_RX5_PARITY_ERR && stl->module_id == (uint16_t)ModuleId_Mipirx5)) {
#endif
				mphystl_putreg(stl, MIPI_PHY_PPI_RW_PARITY_TEST, 0x2);
				ret = 0;
				if (0 != osal_sema_down_timeout(&env->int_sem, MIPI_HOST_INT_WAIT_MS)) {
					mstl_info(stl, "osal_sema_down_timeout\n");
				}
			} else {
				mstl_err(stl, "%s %d invalid code\n", __func__, cb_info->fchm_err.fchm_err_code);
			}

		}
	} else {
			mstl_err(stl, "%s %d invalid code\n", __func__, cb_info->fchm_err.fchm_err_code);
	}

	/* wait for interrupt */
	osal_clear_bit(HOST_STL_FLAGS_INTFAULT, &stl->flags);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	mipi_host_fusa_disable(stl, MIPI_HOST_FUSA_DISABLE_ALL);
#endif

	return ret;
}

/**
 * @NO{S10E03C03}
 * @ASIL{B}
 * @brief mipi host stl callback: selfcheck_cb
 *
 * @param[in] stl_p: mipi host stl struct pointer of host device
 * @param[in] cb_info: diag callback info struct pointer
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t mipi_host_fusa_selfcheck_cb(void *stl_p, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_csi_stl_priv *stl = (struct mipi_csi_stl_priv *)stl_p;
	struct mipi_csi_stl_ierr *ieap;
	int32_t inap;
	const struct mipi_csi_stl_ireg *ireg;
	const struct mipi_csi_stl_error_desp *desp = NULL;
	uint32_t vmask;

	if ((stl_p == NULL) || (cb_info == NULL))
		return -EINVAL;
	ieap = stl->ieap;
	if (ieap == NULL)
		return -EINVAL;

	mstl_dbg(stl, "%s %d\n", __func__, cb_info->fchm_err.fchm_err_code);

	osal_set_bit((uint32_t)HOST_STL_FLAGS_SELFCHECK, &stl->flags);

	mipi_host_fusa_disable(stl, MIPI_HOST_FUSA_ENABLE_ALL);

	if (stl->ops_cb != NULL)
		stl->ops_cb(stl, MIPI_HOST_OPS_DISABLE_MASK, MIPI_HOST_FUSA_MASK_DIAG_INT);

	desp = stl->error_desp;
	while (desp->name != NULL) {
		if (strcmp(desp->name, "mipi_host_diag_int") == 0) {
			mstl_dbg(stl, "%s %d mipi fusa donot need selfcheck\n", __func__, cb_info->fchm_err.fchm_err_code);
			desp++;
			continue;
		}
		mstl_dbg(stl, "%s %d desp->name = %s, desp->code = %d, desp->imask = %#x\n",
			__func__, cb_info->fchm_err.fchm_err_code, desp->name, desp->code, desp->imask);
		if (desp->imask != 0U) {
			for (inap = 0; (uint32_t)inap < ieap->num; inap++) {
				ireg = &ieap->iregs[inap];
				if ((desp->imask & (0x1UL << ireg->icnt_n)) != 0U) {
					vmask = desp->vmask[ireg->icnt_n];
					mipi_host_fusa_inject(stl, inap, vmask, "selfcheck", 1);
					break;
				}
			}
		} else if (desp->lmask != 0U) {
			mipi_host_fusa_inject(stl, MIPI_CSI_INJECT_NOMATCH, desp->lmask, "selfcheck", 1);
		} else {
			mstl_dbg(stl, "%s %d not support\n", __func__, cb_info->fchm_err.fchm_err_code);
		}

		desp++;
	}
	if (stl->ops_cb != NULL)
		stl->ops_cb(stl, MIPI_HOST_OPS_DISABLE_MASK, MIPI_HOST_FUSA_ENABLE_ALL);

	/* wait all effect */
	osal_clear_bit((uint32_t)HOST_STL_FLAGS_SELFCHECK, &stl->flags);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	mipi_host_fusa_disable(stl, MIPI_HOST_FUSA_DISABLE_ALL);
#endif

	return 0;
}

/**
 * @NO{S10E03C03}
 * @ASIL{B}
 * @brief mipi host stl callback: clear_cb
 *
 * @param[in] stl_p: mipi host stl struct pointer of host device
 * @param[in] cb_info: diag callback info struct pointer
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_host_fusa_clear_cb(void *stl_p, struct diag_cb_info *cb_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct mipi_csi_stl_priv *stl = (struct mipi_csi_stl_priv *)stl_p;
	struct mipi_host_fusa_env *env;
	const struct mipi_csi_stl_error_desp *desp;
	int32_t ret = 0;
	int32_t retval = 0;

	if ((stl_p == NULL) || (cb_info == NULL))
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	env = (struct mipi_host_fusa_env *)stl->priv;

	if (osal_test_bit((uint32_t)HOST_STL_FLAGS_SELFCHECK, &stl->flags) == false) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		mstl_dbg(stl, "%s %d selfcheck ignore\n", __func__, cb_info->fchm_err.fchm_err_code);
		return ret;
	}

	mstl_dbg(stl, "%s %d\n", __func__, cb_info->fchm_err.fchm_err_code);

	desp = mipi_csi_stli_error_desp(stl, cb_info->fchm_err.fchm_err_code);
	if (desp != NULL) {
		if (desp->imask != 0U)
			ret = mipi_host_fusa_int_clear_imask(stl, desp->imask);
		if (desp->lmask != 0U)
			retval = mipi_host_fusa_int_clear_lmask(stl, desp->lmask);
	}

	if (osal_test_bit((uint32_t)HOST_STL_FLAGS_SELFCHECK, &stl->flags) != false) {
		osal_sema_up(&env->int_sem);
	}

	return ret == 0 ? retval : ret;
}

/**
 * @var mipi_host_stl_callback
 * mipi host stl diag callback func to register to diag.
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct mipi_csi_stl_callback mipi_host_stl_callback = {
	.fusa_handler_cb = mipi_host_fusa_check_cb,
	.inject_cb = mipi_host_fusa_inject_cb,
	.selfcheck_cb = mipi_host_fusa_selfcheck_cb,
	.clear_cb = mipi_host_fusa_clear_cb,
	.periodic_check_cb = mipi_host_fusa_periodic_check_cb,
};

/**
 * @var mipi_host_stl_ops
 * mipi host stl ops func to register to csi stl to call.
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static struct mipi_csi_stl_ops mipi_host_stl_ops = {
	.stl_init = mipi_host_fusa_init,
	.stl_start = mipi_host_fusa_start,
	.stl_stop = mipi_host_fusa_stop,
	.stl_deinit = mipi_host_fusa_deinit,
	.stl_phychk = mipi_host_fusa_phychk,
	.stl_ioctl = mipi_host_fusa_ioctl,
	.stl_interrupt = mipi_host_fusa_interrupt,
	.stl_rcompare = mipi_host_fusa_rcompare,
	.stl_inject = mipi_host_fusa_inject,
	.stl_disable = mipi_host_fusa_disable,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t mipi_host_stl_port_init(struct mipi_csi_stl_priv *stl, int32_t port)
{
	/* stl envs */
	static struct mipi_host_fusa_env mipi_host_fusa_envs[MIPI_HOST_MAX_NUM];

	if (port >= MIPI_HOST_MAX_NUM) {
		mstl_err(stl, "%s port %d overflow\n", __func__, port);
		return -1;
	}

	(void)memset((void *)stl, 0, sizeof(struct mipi_csi_stl_priv));
	stl->port = port;
	switch (port) {
		case MIPI_HOST_PORT0:
			stl->module_id = (uint16_t)ModuleId_Mipirx0;
			stl->error_desp = mipi_host_cpe_stl_errors;
			break;
		case MIPI_HOST_PORT1:
			stl->module_id = (uint16_t)ModuleId_Mipirx1;
			stl->error_desp = mipi_host_cpe_stl_errors;
			break;
		case MIPI_HOST_PORT2:
			stl->module_id = (uint16_t)ModuleId_Mipirx2;
			stl->error_desp = mipi_host_cpe_stl_errors;
			break;
		case MIPI_HOST_PORT3:
			stl->module_id = (uint16_t)ModuleId_Mipirx3;
			stl->error_desp = mipi_host_cpe_stl_errors;
			break;
		case MIPI_HOST_PORT4:
			stl->module_id = (uint16_t)ModuleId_Mipirx4;
			stl->error_desp = mipi_host_cpel_stl_errors;
			break;
		case MIPI_HOST_PORT5:
			stl->module_id = (uint16_t)ModuleId_Mipirx5;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
			stl->error_desp = mipi_host_cpel_stl_errors;
#else
			stl->error_desp = mipi_host_cpel_1_stl_errors;
#endif
			break;
		default:
			/*do nothing*/
			break;
	}
	stl->event_cnt = ESTL_MipiHostEventCnt;
	stl->event_desp = mipi_host_stl_events;
	stl->callback = &mipi_host_stl_callback;
	stl->ops = &mipi_host_stl_ops;

	(void)memset((void *)&mipi_host_fusa_envs[port], 0, sizeof(struct mipi_host_fusa_env));
	stl->error_cnt = mipi_host_fusa_envs[port].error_cnt;
	stl->ignore_cnt = mipi_host_fusa_envs[port].ignore_cnt;
	stl->priv = (void *)&mipi_host_fusa_envs[port];

	return 0;
}

/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi host stl driver setup for host devices
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] setup: setup info struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_host_stl_setup(struct mipi_csi_stl_priv *stl, struct mipi_csi_stl_setup_s *setup)
{
	int32_t ret = -1;
	struct mipi_host_fusa_env *env;

	if ((stl == NULL) || (setup == NULL) ||
	    (setup->iomem == NULL) || (setup->osdev == NULL)) {
		return ret;
	}

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) != false) {
		mstl_info(stl, "setuped\n");
		return 0;
	}

	if (mipi_host_stl_port_init(stl, setup->port) != 0) {
		return ret;
	}

	stl->port = setup->port;
	stl->iomem = setup->iomem;
	stl->phy_iomem = setup->phy_iomem;
	stl->osdev = setup->osdev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	stl->ierr = (struct mipi_csi_stl_ierr *)setup->ierr;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	stl->ieap = (struct mipi_csi_stl_ierr *)setup->ieap;
	stl->iname = setup->iname;
	stl->dbg_level = setup->dbg_level;
	stl->fun_mask = setup->fun_mask;
	stl->fun_pile = setup->fun_pile;
	stl->err_cb = setup->err_cb;
	stl->ops_cb = setup->ops_cb;
	stl->disable_mask = MIPI_HOST_FUSA_DISABLE_ALL;
	mstl_icntx_init(stl);
#ifdef MIPI_HOST_STL_DBG_LEVEL_DEFAULT
	if ((stl->dbg_level != NULL) && (*stl->dbg_level == 0U))
		*stl->dbg_level = MIPI_HOST_STL_DBG_LEVEL_DEFAULT;
#endif
#ifdef MIPI_HOST_STL_FUN_MASK_DEFAULT
	if ((stl->fun_mask != NULL) && (*stl->fun_mask == 0U))
		*stl->fun_mask = MIPI_HOST_STL_FUN_MASK_DEFAULT;
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	env = (struct mipi_host_fusa_env *)stl->priv;
	env->stl = stl;
	osal_sema_init(&env->int_sem, 0);
	osal_mutex_init(&env->reg_periodic_mutex);

	ret = mipi_csi_stli_register(stl);
	if (ret != 0) {
		mstl_err(stl, "%s setup %d reg error %d\n", __func__, setup->port, ret);
		return ret;
	}

	osal_atomic_set(&env->int_enable, 0);
	osal_set_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags);

#ifdef MIPI_HOST_STL_SETUP_DO_DEFAULT
	mipi_host_stl_auto_do(stl, MIPI_HOST_STL_SETUP_DO_DEFAULT);
#endif
	mstl_info(stl, "setup done\n");
	return ret;
}

