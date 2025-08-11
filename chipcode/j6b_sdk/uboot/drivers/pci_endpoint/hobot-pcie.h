/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Horizon Robotics j6x PCIe controller driver
 *
 * Copyright 2023 Horizon Robotics, Inc.
 *
 */

#ifndef __PCI_ENDPOINT_HOBOT_PCIE_H__
#define __PCI_ENDPOINT_HOBOT_PCIE_H__
#include <linux/bitops.h>
#include <linux/bitfield.h>
#include <generated/autoconf.h>

#define PCI_STD_NUM_BARS    6
#define HOBOT_PCIE_INBOUND_SIZE     32
#define HOBOT_PCIE_OUTBOUND_SIZE    48

#if defined(CONFIG_HOBOT_J6P)
#define HSI_SYS_BASE                0x33000000
#define PCIE0_APB_BASE              0x330a0000
#define PCIE1_APB_BASE              0x330b0000
#define PCIE_APB_PHY_BASE           0x330d0000
#define PCIE_PHY0_BASE              0x33c00000
#define PCIE_PHY1_BASE              0x33c20000
#define PCIE0_OATU_REGION0_BASE     0x60000000
#define PCIE1_OATU_REGION0_BASE     0x70000000
#define PCIE0_OATU_REGION1_BASE     0xc000000000
#define PCIE1_OATU_REGION1_BASE     0xe000000000

#elif defined(CONFIG_HOBOT_J6E)
#define HSI_SYS_BASE                0x33000000
#define PCIE0_APB_BASE              0x330a0000
#define PCIE1_APB_BASE              0x330b0000
#define PCIE_APB_PHY_BASE           0x330d0000
#define PCIE_PHY0_BASE              0x33c00000
#define PCIE0_OATU_REGION0_BASE     0x40000000
#define PCIE1_OATU_REGION0_BASE     0x60000000
#define PCIE0_OATU_REGION1_BASE     0x8000000000
#define PCIE1_OATU_REGION1_BASE     0xa000000000
#endif

/* PCIE APB PHY */
#define PHY0_REG_CTRL_REG                   0x0u
 #define PHY0_REF_USE_PAD                   BIT(16)
#define PHY0_SRAM_CTRL_REG                  0x8u
#define PHY0_ROM_CEB                        (u32)BIT(0)
#define PHY0_SRAM_EXT_LD_DONE               (u32)BIT(4)
#define PHY0_SRAM_BYPASS                    (u32)BIT(5)
#define PHY0_SRAM_BOOTLOAD_BYPASS           (u32)BIT(6)
#define PHY0_SRAM_INIT_DONE                 (u32)BIT(16)

#define PHY_SRC_SEL_REG                     0x20u

/* PCIE PHY */
#define PCIE_PHY0_SRAM_ADDR_START           (0xc000u << 1)
#define PCIE_PHY0_SRAM_ADDR_END             (0xffffu << 1)

#define PCIE_PHY_FW_UPDATE_TIMEOUT          2000u  ///< 2s

#define REBAR_CAP_REG(n)             (0x4 + 0x8*(n))
#define REBAR_CTRL_REG(n)            (0x8 + 0x8*(n))

#define DWC_PORT_LOGIC_BASE           0x700
#define PORT_LINK_CTRL_OFF      (DWC_PORT_LOGIC_BASE + 0x10)
#define PCIE_PORT_LOOPBACK_ENABLE   BIT(2)
#define PORT_LINK_DLL_LINK_EN       BIT(5)
#define PORT_LINK_FAST_LINK_MODE    BIT(7)
#define PORT_LINK_MODE_MASK     GENMASK(21, 16)
#define PORT_LINK_MODE(n)       FIELD_PREP(PORT_LINK_MODE_MASK, n)
#define PORT_LINK_MODE_1_LANES      PORT_LINK_MODE(0x1)
#define PORT_LINK_MODE_2_LANES      PORT_LINK_MODE(0x3)
#define PORT_LINK_MODE_4_LANES      PORT_LINK_MODE(0x7)
#define PORT_LINK_MODE_8_LANES      PORT_LINK_MODE(0xf)

#define GEN2_CTRL_OFF   (DWC_PORT_LOGIC_BASE + 0x10c)
#define  N_FTS_MASK     GENMASK(7, 0)
#define  N_FTS(n)       FIELD_PREP(N_FTS_MASK, n)
#define  DIRECT_SPEED_CHANGE    BIT(17)
#define  PHY_TX_CHG_SWING       BIT(18)
#define  LINK_WIDTH_MASK        GENMASK(12, 8)
#define  LINK_WIDTH(n)          FIELD_PREP(LINK_WIDTH_MASK, n)
#define  LINK_WIDTH_1_LANES     LINK_WIDTH(0x1)
#define  LINK_WIDTH_2_LANES     LINK_WIDTH(0x2)
#define  LINK_WIDTH_4_LANES     LINK_WIDTH(0x4)
#define  LINK_WIDTH_8_LANES     LINK_WIDTH(0x8)

#define GEN3_RELATED_OFF       (DWC_PORT_LOGIC_BASE + 0x190)
#define  GEN3_RXEQ_RGRDLESS_RXTS        BIT(13)
#define  GEN3_EQUALIZATION_DISABLE      BIT(16)

#define GEN3_EQ_LOCAL_FS_LF_OFF (DWC_PORT_LOGIC_BASE + 0x194)

#define GEN3_EQ_PSET_COEF_MAP (DWC_PORT_LOGIC_BASE + 0x198)

#define GEN3_EQ_PSET_INDEX_OFF (DWC_PORT_LOGIC_BASE + 0x19c)

#define GEN3_EQ_COEFF_LEGALITY_STATUS_OFF (DWC_PORT_LOGIC_BASE + 0x1a4)

#define GEN3_EQ_FB_MODE_DIR_CHANGE_OFF (DWC_PORT_LOGIC_BASE + 0x1ac)
#define  GEN3_EQ_FMDC_T_MIN_PHASE23        (0x1f)
#define  GEN3_EQ_FMDC_T_MIN_PHASE23_10MS       (0xa)
#define  GEN3_EQ_FMDC_N_EVAL       ((u32)0x1f << 5)
#define  GEN3_EQ_FMDC_N_EVAL_3     ((u32)0x3 << 5)
#define  GEN3_EQ_FMDC_MAX_PRE_CUSROR_DELTA     ((u32)0xf << 10)
#define  GEN3_EQ_FMDC_MAX_PRE_CUSROR_DELTA_1       ((u32)0x1 << 10)
#define  GEN3_EQ_FMDC_MAX_POST_CUSROR_DELTA    ((u32)0xf << 14)
#define  GEN3_EQ_FMDC_MAX_POST_CUSROR_DELTA_1  ((u32)0x1 << 14)

#define GEN3_EQ_CTRL_OFF        (DWC_PORT_LOGIC_BASE + 0x1a8)
#define  GEN3_EQ_DC_MODE   (~((u32)0xf))
#define  GEN3_EQ_PRESET_ALL    (~((u32)0xffff << 8))
#define  GEN3_EQ_PRESET    ((u32)0x3f0 << 8)
#define  GEN3_EQ_FOM_INC_INITIAL_EVAL ((u32)0x1 << 24)
#define  GEN3_EQ_REQ_NUM_MASK  (0x7 << 27)
#define  GEN3_EQ_REQ_NUM_MAX   (0x7 << 27)
#define  GEN3_EQ_SUPT_FINITE_REQ (0x1 << 30)

#define PIPE_LOOPBACK_CONTROL_OFF     (DWC_PORT_LOGIC_BASE + 0x1b8)
#define  PIPE_LOOPBACK_EN             BIT(31)
#define  LOOPBACK_ENABLE              BIT(2)

#define MISC_CONTROL_1_OFF            (DWC_PORT_LOGIC_BASE + 0x1bc)
#define  DBI_RO_WR_EN                 BIT(0)
#define  UR_CA_MASK_4_TRGT1           BIT(2)

#define MULTI_LANE_CONTROL_OFF        (DWC_PORT_LOGIC_BASE + 0x1c0)
#define RELIABILITY_LINK_WIDTH_CHANGE_ENABLE   BIT(8)
#define DIRECT_LINK_WIDTH_CHANGE               BIT(6)
#define TARGET_LINK_WIDTH(x)                   FIELD_PREP(GENMASK(5, 0), x)

#define PCIE_MSIX_DOORBELL      (DWC_PORT_LOGIC_BASE + 0x248)
#define PCIE_MSIX_DOORBELL_VF_ACTIVE    15
#define PCIE_MSIX_DOORBELL_VF_ID        16
#define PCIE_MSIX_DOORBELL_PF_SHIFT 24
#define PCIE_MSIX_DOORBELL_VECTOR_MASK 0x7ff


#define PCIE_ATU_VIEWPORT       (DWC_PORT_LOGIC_BASE + 0x200)
#define PCIE_ATU_REGION_INBOUND     BIT(31)
#define PCIE_ATU_REGION_OUTBOUND    0
#define PCIE_ATU_CR1            (DWC_PORT_LOGIC_BASE + 0x204)
#define PCIE_ATU_INCREASE_REGION_SIZE   BIT(13)
#define PCIE_ATU_TYPE_MEM       0x0
#define PCIE_ATU_TYPE_IO        0x2
#define PCIE_ATU_TYPE_CFG0      0x4
#define PCIE_ATU_TYPE_CFG1      0x5
#define PCIE_ATU_TD         BIT(8)
#define PCIE_ATU_FUNC_NUM(pf)           ((pf) << 20)
#define PCIE_ATU_CR2            (DWC_PORT_LOGIC_BASE + 0x208)

#define PCIE_ATU_UNR_REGION_CTRL1   0x00
#define PCIE_ATU_UNR_REGION_CTRL2   0x04
#define PCIE_ATU_ENABLE             BIT(31)
#define PCIE_ATU_BAR_MODE_ENABLE    BIT(30)
#define PCIE_ATU_VFBAR_MATCH_MODE_EN BIT(26)
#define PCIE_ATU_VF_MATCH_EN        BIT(20)
#define PCIE_ATU_FUNC_NUM_MATCH_EN  BIT(19)
#define PCIE_ATU_UNR_LOWER_BASE     0x08
#define PCIE_ATU_UNR_UPPER_BASE     0x0C
#define PCIE_ATU_UNR_LOWER_LIMIT    0x10
#define PCIE_ATU_UNR_LOWER_TARGET   0x14
#define PCIE_ATU_UNR_UPPER_TARGET   0x18
#define PCIE_ATU_UNR_REGION_CTRL3   0x1c
#define PCIE_ATU_VF_ACTIVE          BIT(31)
#define PCIE_ATU_UNR_UPPER_LIMIT    0x20
#define PCIE_ATU_BUS(x)         FIELD_PREP(GENMASK(31, 24), x)
#define PCIE_ATU_DEV(x)         FIELD_PREP(GENMASK(23, 19), x)
#define PCIE_ATU_FUNC(x)        FIELD_PREP(GENMASK(18, 16), x)


/* PCIe APB reg */
#define APB_CTL0            0x0
#define  RX_FILP_ENABLE         BIT(0)
#define  TX_FILP_ENABLE         BIT(1)
#define  APP_DBI_RO_DISABLE     BIT(12)
#define  APP_HOLD_PHY_RST       BIT(16)
#define  APP_INIT_RST           BIT(17)
#define  APP_LTSSM_ENABLE       BIT(20)
#define  DEV_TYPE_MASK          GENMASK(27, 24)
#define  DEV_TYPE_EP            FIELD_PREP(DEV_TYPE_MASK, 0x0)
#define  DEV_TYPE_RC            FIELD_PREP(DEV_TYPE_MASK, 0x4)
#define APB_CTL1            0x4
#define  BUS_NUM_MASK           GENMASK(7, 0)
#define  APP_BUS_NUM(n)         FIELD_PREP(BUS_NUM_MASK, n)
#define APB_DBG0            0x20
#define  SMLH_LINK_UP           BIT(0)
#define  RDLH_LINK_UP           BIT(4)
#define  SMLH_LTSSM_STATUS_MASK GENMASK(13, 8)
#define  SMLH_LTSSM_STATUS(v)   FIELD_GET(SMLH_LTSSM_STATUS_MASK, v)
#define  SMLH_REQ_RST_NOT       BIT(15)
#define  LINK_REQ_RST_NOT       BIT(16)
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define APB_LINK_REQ_RST    0x24
#endif
#define APB_CDM_REG_CHK_CTL 0xac
#define  CDM_CMP_ENABLE BIT(0)
#define APB_RASDP_CHK_STATS 0xb0
#define  CDM_CMP_DONE           BIT(0)
#define  CDM_CMP_ERR            BIT(4)
#define  CDM_LOGIC_ERR          BIT(8)
#define  RASDP_MSTR_ERR         BIT(12)
#define  RASDP_SLV_ERR          BIT(13)
#define  RASDP_DBI_ERR          BIT(14)
#define APB_DBG1            0xb4
#define  IF_TIMEOUT_STATUS      BIT(16)
#define  RADM_TIMEOUT_STATUS    BIT(17)
#define APB_PHY_SRIS_CTRL   0xe4
#define APB_ERR_STATS       0xe8
#define  SURPRISE_DOWN          BIT(0)
#define  CFG_SEND_COR_ERR       BIT(5)
#define  CFG_SEND_NF_ERR        BIT(6)
#define  CFG_SEND_F_ERR         BIT(7)
#define APB_PWR_MGMT        0x100
#define  APPS_PM_XMT_PME        BIT(0)
#define  APPS_PM_VF_XMT_PME(n)  BIT(1 + n)
#define  APP_READY_ENTRY_L1     BIT(5)
#define  APP_READY_ENTRY_L23    BIT(6)
#define  APP_READY_EXIT_L1      BIT(7)
#define APB_PM_UNLOCK       0x104
#define  PM_XMT_TURNOFF         BIT(0)
#define APB_SYSINT          0x108
#define APB_DBI_CFG_CTRL    0x120
#define APB_PWR_STS         0x198
#define  PM_L1SUB_STATUS_MASK   GENMASK(15, 13)
#define  PM_L1SUB_STATUS(v)     FIELD_GET(PM_L1SUB_STATUS_MASK, v)
#define APB_MSG_STS         0x19c
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define  LSP_CFG_PME_MSI            BIT(0)
#define  LSP_RADM_PM_PME            BIT(1)
#define  LSP_RADM_PM_TO_ACK         BIT(2)
#define  LSP_RADM_PM_TURNOFF        BIT(3)
#define APB_REG_FLR_CTRL    0x22c
#define  CFG_FLR_PF_ACTIVE      BIT(0)
#define  CFG_FLR_VF_ACTIVE(n)   BIT(1 + n)
#define  APP_FLR_PF_DONE        BIT(12)
#define  APP_FLR_VF_DONE(n)     BIT(13 + n)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
#define  CFG_FLR_PF_ACTIVE      BIT(0)
#define  CFG_FLR_VF_ACTIVE(n)   BIT(1 + n)
#define  APP_FLR_PF_DONE        BIT(11)
#define  APP_FLR_VF_DONE(n)     BIT(12 + n)
#endif
#define  HP_INT                 BIT(5)
#define  CFG_LINK_AUTO_BW_INT   BIT(8)
#define  CFG_BW_MGT_INT         BIT(9)
#define  CFG_LINK_EQ_REQ_INT    BIT(10)
#define APB_TLP_INT_ERR_STS 0x1a4
#define APB_APP_ERR_BUS     0x224
#define APB_APP_ERR_ADVSRY  0x228
#define APB_TARGET_ADDR_ITS_C   0x240
#define APB_TARGET_ADDR_ITS_B   0x244
#define APB_MSTR_SID_PF     0x260
#define APB_MSTR_SID_VF01   0x264
#define  VF1_OFF    0
#define  VF0_OFF    16
#define APB_MSTR_SID_VF23   0x268
#define  VF3_OFF    0
#define  VF2_OFF    16
#define APB_MSTR_SID_DMA01  0x26c
#define  DMA1_OFF   0
#define  DMA0_OFF   16
#define APB_MSTR_SID_DMA23  0x270
#define  DMA3_OFF   0
#define  DMA2_OFF   16
#define APB_MSTR_SID_DMA45  0x274
#define  DMA5_OFF   0
#define  DMA4_OFF   16
#define APB_MSTR_SID_DMA67  0x278
#define  DMA7_OFF   0
#define  DMA6_OFF   16
#define APB_MSTR_RID_OVRD   0x27c
#define APB_READINESS_CFG   0x2c0
#define  APB_APP_REQ_RETRY_EN       BIT(16)

/* hsi reg */
#define HSI_CFG                 0x0
 #define HSI_PCIE_MASK           0xf
 #define HSI_PCIE_1X4            0x1
 #define HSI_PCIE_2X2            0x2
 #define HSI_PCIE_1X2            0x4
 #define HSI_PCIE_2X1            0x8
#ifdef CONFIG_HOBOT_J6E
#define PCIE_NOC_TBU_RESET_REG  0x20
#define PCIE_PHY_SOFT_RESET_REG 0x28
 #define PCIE_PHY_SOFT_POWER_UP_RST   BIT(0)
#elif defined(CONFIG_HOBOT_J6P)
#define PCIE_NOC_TBU_RESET_REG  0x8
#define PCIE_PHY_SOFT_RESET_REG 0x10
 #define PCIE_PHY_SOFT_POWER_UP_RST   BIT(0)
#endif

#define DEFAULT_DBI_ATU_OFFSET BIT(21)
#define PCIE_GET_ATU_OUTB_UNR_REG_OFFSET(region) ((region) << 9)
#define PCIE_GET_ATU_INB_UNR_REG_OFFSET(region) (((region) << 9) | BIT(8))
#define HOBOT_PCIE_DBI2_OFFSET BIT(20)
#define DBI_FUNC_OFFSET(func)        (((func - 1) << 17) | (1 << 16))

int32_t hobot_pcie_bar_setup(struct hobot_pcie *hdev, u8 func_no, struct pci_bar *bar);
uint32_t hobot_pcie_func_offset(u8 func_no);
int32_t hobot_pci_map(struct hobot_pcie *hdev, u8 func_no, uint64_t *local_phys,
	   	uint64_t pci_phys, u32 size);
int32_t hobot_pci_unmap(struct hobot_pcie *hdev, uint64_t local_phys);
void ltssm_enable(struct hobot_pcie *hdev);
void ltssm_disable(struct hobot_pcie *hdev);
int32_t hobot_pcie_init(struct hobot_pcie *hdev, int32_t is_rc);
void hobot_pcie_release(struct hobot_pcie *hdev);
int32_t hobot_pcie_outbound_setup(struct hobot_pcie *hdev, int32_t index, u8 func_no,
							int32_t type, u64 local_phys, u64 target_phys, u64 size);
void hobot_pcie_block_cfg_request(struct hobot_pcie *hdev);
void hobot_pcie_unblock_cfg_request(struct hobot_pcie *hdev);

#define HOBOT_PCIE_EP_VID           0x16c3
#define HOBOT_PCIE_EP_PF_DID        0x1117
#define HOBOT_PCIE_EP_VF_DID        0x1118
#define HOBOT_PCIE_EP_REV_ID        0x1
#define HOBOT_PCIE_MSI_SIZE         32
#define RESERVED_BAR_ID             2

#define LINK_WAIT_MAX_IATU_RETRIES  5
#define LINK_WAIT_IATU          9

#define DBI_DMA_REG_OFF ((u32)0x28 << 16)
#define HDMA_EN_OFF_WRCH(i)    (0x2000 * (i) + 0x0)
#define  HDMA_EN_ENABLE        (0x1 << 0)
#define HDMA_EN_OFF_RDCH(i)    (0x2000 * (i) + 0x1000)
static inline void dma_writel(struct hobot_pcie *hdev, unsigned int reg, u32 value)
{
	dbi_writel(hdev, DBI_DMA_REG_OFF + reg, value);
}

static inline u32 dma_readl(struct hobot_pcie *hdev, unsigned int reg)
{
	return dbi_readl(hdev, DBI_DMA_REG_OFF + reg);
}

int hobot_fdt_init(struct hobot_pcie *hdev);
void hobot_fdt_deinit(struct hobot_pcie *hdev);
int32_t hobot_ctrl_init(struct hobot_pcie *hdev);

#endif
