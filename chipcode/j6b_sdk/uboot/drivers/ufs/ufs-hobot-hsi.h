/**
 * @file ufs-hobot-hsi.h
 *
 * @NO{S03E02C03}
 * @ASIL{B}
 */

#ifndef _UFS_HOBOT_HSI_H_
#define _UFS_HOBOT_HSI_H_

#define BRING_UP

typedef unsigned int	uint32_t;
typedef int				int32_t;
typedef unsigned short	uint16_t;
typedef signed short	int16_t;
typedef unsigned char	uint8_t;
typedef signed char		int8_t;
typedef unsigned long	size_t;

#define HSI_NULL 			((void *)0)
#define HSI_EINVAL 			22
#define HSI_ARRAY_SIZE(x)	(sizeof(x) / sizeof((x)[0]))
#define HSI_GENMASK32(h, l)	(((~0U) >> (31U - ((uint32_t)(h)))) & (~0U << ((uint32_t)(l))))
#define HSI_BIT(n)   		(1U << ((uint32_t)(n)))

#define HSI_UIC_ARG_MIB_SEL(attr, sel)	(((((uint32_t)attr) & 0xFFFFU) << 16) | (((uint32_t)sel) & 0xFFFFU))
#define HSI_UIC_ARG_MIB(attr)			HSI_UIC_ARG_MIB_SEL(attr, 0)

#define REG_16_LSB(x)		(((uint32_t)x) & 0xffU)
#define REG_16_MSB(x)		((((uint32_t)x) >> 8) & 0x00ffU)

/* host caps type */
#define UFS_HOBOT_CAPS_RATEB		(uint32_t)(0x1)

/* M-TX Configuration Attributes */
#define MPHY_TX_FSM_STATE		0x41
#define MPHY_RX_FSM_STATE		0xC1
#define FSM_HIBERN8				0x1

/* Selector Index */
#define SELIND_LN0_TX 			0x00
#define SELIND_LN1_TX 			0x01
#define SELIND_LN0_RX 			0x04
#define SELIND_LN1_RX 			0x05

/* VS_MPHY attributes */
#define VS_MPHY_CFGUPDT			0xD085
#define VS_MPHY_DISABLE 		0xD0C1
#define VS_MPHY_LNAECFGUPDT		0xd0fa

/* RMMI Registers */
#define RMMI_CBRATSEL			0x8114
	#define RATE_A				0x0
	#define RATE_B				0x1
#define RMMI_CBCRCTRL			0x811f
#define RMMI_RXSQCONTROL		0x8009
#define RMMI_RXRHOLDCTRLOPT		0x8013
#define RMMI_CBREFCLKCTRL2		0x8132
/* C10 Interface */
#define TC_CBC_REG_ADDR_LSB		0x8116
#define TC_CBC_REG_ADDR_MSB		0x8117
#define TC_CBC_REG_WR_LSB		0x8118
#define TC_CBC_REG_WR_MSB		0x8119
#define TC_CBC_REG_RD_LSB		0x811a
#define TC_CBC_REG_RD_MSB		0x811b
#define CBC_REG_RD_WR_SEL		0x811c
	#define CBC_REG_READ		0x00
	#define CBC_REG_WRITE		0x01

/* C10 configurable Registers */
#define RAWAONLANEN_DIG_FAST_FLAGS0				0x401c
#define RAWAONLANEN_DIG_FAST_FLAGS1				0x411c
#define RAWAONLANEN_DIG_AFE_ATT_IDAC_OFST0 		0x4000
#define RAWAONLANEN_DIG_AFE_ATT_IDAC_OFST1 		0x4100
#define RAWAONLANEN_DIG_AFE_CTLE_IDAC_OFST0 	0x4001
#define RAWAONLANEN_DIG_AFE_CTLE_IDAC_OFST1 	0x4101
#define LANEN_DIG_ANA_RX_DAC_CTRL_OVRD0			0x10b0
#define LANEN_DIG_ANA_RX_DAC_CTRL0				0x10af
#define LANEN_DIG_ANA_RX_DAC_CTRL_SEL0			0x10b1
#define LANEN_DIG_ANA_RX_ANA_CAL_DAC_CTRL_EN0	0x10b8
#define LANEN_DIG_ANA_RX_DAC_CTRL_OVRD1			0x11b0
#define LANEN_DIG_ANA_RX_DAC_CTRL1				0x11af
#define LANEN_DIG_ANA_RX_DAC_CTRL_SEL1			0x11b1
#define LANEN_DIG_ANA_RX_ANA_CAL_DAC_CTRL_EN1	0x11b8

/* MPHY TX Equalization Registers */
#define EQ_INVALID_VAL 0xffffffff
#define EQ_MAX   64U
// eq_main, bit 4~9 is tx_eq_main
#define LANEN_DIG_ASIC_TX_OVRD_IN_1_LANE0 0x1002
#define LANEN_DIG_ASIC_TX_OVRD_IN_1_LANE1 0x1102
#define EQ_MAIN_MASK HSI_GENMASK32(9, 4)
#define EQ_MAIN_SHIFT 4U
#define EQ_MAIN_SET HSI_BIT(10)
// eq_pre/eq_post, bit 0~5 is tx_eq_pre, bit 7~12 is tx_eq_post
#define LANEN_DIG_ASIC_TX_OVRD_IN_2_LANE0 0x1003
#define LANEN_DIG_ASIC_TX_OVRD_IN_2_LANE1 0x1103
#define EQ_PRE_MASK HSI_GENMASK32(5, 0)
#define EQ_PRE_SHIFT 0U
#define EQ_PRE_SET HSI_BIT(6)
#define EQ_POST_MASK HSI_GENMASK32(12, 7)
#define EQ_POST_SHIFT 7U
#define EQ_POST_SET HSI_BIT(13)

/* MPHY RATEB */
#define RAWLANEN_DIG_PCS_XF_RX_OVRD_IN_1_LANE0 0x3006
#define RAWLANEN_DIG_PCS_XF_RX_OVRD_IN_1_LANE1 0x3106
#define RX_REQ_OVRD_VAL HSI_BIT(2)
#define RX_REQ_OVRD_EN HSI_BIT(3)
#define RAWLANEN_DIG_PCS_XF_RX_PCS_OUT_LANE0 0x300f
#define RAWLANEN_DIG_PCS_XF_RX_PCS_OUT_LANE1 0x310f
#define RX_REQ_ACK HSI_BIT(0)


/* L4 */
#define T_CONNECTION_STATE		0x4020
#define T_CPORT_FLAGS 			0x4025

/* Hobot UFSHCI Registers */
#define HSI_REG_CONTROLLER_CAPABILITIES				0x00
#define HSI_REG_UFS_VERSION							0x08
#define HSI_REG_CONTROLLER_DEV_ID					0x10
#define HSI_REG_CONTROLLER_PROD_ID					0x14
#define HSI_REG_AUTO_HIBERNATE_IDLE_TIMER			0x18
#define HSI_REG_INTERRUPT_STATUS					0x20
#define HSI_REG_INTERRUPT_ENABLE					0x24
#define HSI_REG_CONTROLLER_STATUS					0x30
#define HSI_REG_CONTROLLER_ENABLE					0x34
#define HSI_REG_UIC_ERROR_CODE_PHY_ADAPTER_LAYER	0x38
#define HSI_REG_UIC_ERROR_CODE_DATA_LINK_LAYER		0x3C
#define HSI_REG_UIC_ERROR_CODE_NETWORK_LAYER		0x40
#define HSI_REG_UIC_ERROR_CODE_TRANSPORT_LAYER		0x44
#define HSI_REG_UIC_ERROR_CODE_DME					0x48
#define HSI_REG_UTP_TRANSFER_REQ_INT_AGG_CONTROL	0x4C
#define HSI_REG_UTP_TRANSFER_REQ_LIST_BASE_L		0x50
#define HSI_REG_UTP_TRANSFER_REQ_LIST_BASE_H		0x54
#define HSI_REG_UTP_TRANSFER_REQ_DOOR_BELL			0x58
#define HSI_REG_UTP_TRANSFER_REQ_LIST_CLEAR			0x5C
#define HSI_REG_UTP_TRANSFER_REQ_LIST_RUN_STOP		0x60
#define HSI_REG_UTP_TASK_REQ_LIST_BASE_L			0x70
#define HSI_REG_UTP_TASK_REQ_LIST_BASE_H			0x74
#define HSI_REG_UTP_TASK_REQ_DOOR_BELL				0x78
#define HSI_REG_UTP_TASK_REQ_LIST_CLEAR				0x7C
#define HSI_REG_UTP_TASK_REQ_LIST_RUN_STOP			0x80
#define HSI_REG_UIC_COMMAND							0x90
#define HSI_REG_UIC_COMMAND_ARG_1					0x94
#define HSI_REG_UIC_COMMAND_ARG_2					0x98
#define HSI_REG_UIC_COMMAND_ARG_3					0x9C
#define HSI_REG_BUS_THROTTLING						0xc0
	#define LP_AH8_PGE	(1U << 17)
	#define LP_PGE		(1U << 16)
#define HSI_REG_OUTSTANDING_OCP_REQ					0xc4
#define HSI_REG_FATAL_ERROR_INTERRUPT_ENABLE		0xc8
#define HSI_REG_CPORT_DIRECT_ACCESS_CONF			0xd0
#define HSI_REG_CPORT_DIRECT_ACCESS_TX1				0xd4
#define HSI_REG_CPORT_DIRECT_ACCESS_TX2				0xd8
#define HSI_REG_CPORT_DIRECT_ACCESS_RX1				0xdc
#define HSI_REG_CPORT_DIRECT_ACCESS_RX2				0xe0
#define HSI_REG_CPORT_DIRECT_ACCESS_STATUS			0xe4
#define HSI_REG_UPIU_LOOPBACK_CONF					0xf0
#define HSI_REG_UPIU_LOOPBACK_STATUS				0xf4
#define HSI_REG_DEBUG								0xf8
#define HSI_REG_HCLK_DIVIDER						0xfc

/* HSI_REG_HCLK_DIVIDER definition */
#define HSI_UFS_HCLKDIV_VALUE 	(400)
#define HSI_SIGIP_UFS_HCLKDIV_VALUE 	(250)

/**
 * @struct ufshcd_dme_attr
 * @brief dme attribute and value structure
 * @NO{S03E02C03}
 */
struct ufshcd_dme_attr {
	uint32_t attr_sel;	/**< genSelectorIndex of a dme command */
	uint32_t mib_val;	/**< MIBattribute of a dme command */
};

struct ufs_mphy_calibration {
	uint8_t att0;
	uint8_t att1;
	uint8_t ctle0;
	uint8_t ctle1;
};

struct ufs_mphy_tx_equalization {
	uint32_t flag;
	uint32_t main;
	uint32_t pre;
	uint32_t post;
};

/**
 * @struct ufs_hobot_hsi
 * @brief ufs hobot hsi structure
 * @NO{S03E02C03}
 */
struct ufs_hobot_hsi {
	void *host;					/**< ufs hobot host */
	void *host_base;			/**< host reg base */
	uint32_t caps;				/**< host capacity */
	struct hostos_ops *osops;	/**< host driver static assignment */
	struct hsi_ops *hsiops;		/**< hsi driver static assignment */
	struct ufs_mphy_calibration mphy_calibration; /**< ufs mphy calibration */
	struct ufs_mphy_tx_equalization mphy_tx_eq;   /**< ufs mphy tx equalization */
};

struct hostos_ops {
	int32_t (*dme_set)(struct ufs_hobot_hsi *hsi, uint32_t attr_sel, uint32_t mib_val);
	int32_t (*dme_get)(struct ufs_hobot_hsi *hsi, uint32_t attr_sel, uint32_t *mib_val);
	int32_t (*mphy_deassert)(struct ufs_hobot_hsi *hsi);
	uint32_t (*readl)(void* reg);
	void (*writel)(uint32_t val, void* reg);
	void (*usleep_range)(size_t min, size_t max);
};

struct hsi_ops {
	uint32_t (*host_readl)(struct ufs_hobot_hsi *hsi, uint32_t reg);
	void (*host_writel)(struct ufs_hobot_hsi *hsi, uint32_t val, uint32_t reg);
	uint32_t (*sys_readl)(struct ufs_hobot_hsi *hsi, uint32_t reg);
	void (*sys_writel)(struct ufs_hobot_hsi *hsi, uint32_t val, uint32_t reg);
	int32_t (*host_clk_init)(struct ufs_hobot_hsi *hsi);
	int32_t (*link_startup_pre)(struct ufs_hobot_hsi *hsi);
	int32_t (*link_startup_post)(struct ufs_hobot_hsi *hsi);
	int32_t (*pwr_change_pre)(struct ufs_hobot_hsi *hsi);
};

int32_t ufs_hobot_hsi_init(struct ufs_hobot_hsi *hsi);

#endif