/*
 * Copyright (c) 2023, HORIZON.AI  CORPORATION.
 *
 * SPDX-License-Identifier: GPL-2.0
 *
 */

/*
 * This driver supports journey 6 Ethernet xpcs. The IP supports xpcs config,
 * phy boot and feature list.
 */
//#define DEBUG 1
#include <common.h>
#include <clk.h>
#include <dm.h>
#include <errno.h>
#include <memalign.h>
#include <miiphy.h>
#include <net.h>
#include <netdev.h>
#include <phy.h>
#include <eth_phy.h>
#include <reset.h>
#include <syscon.h>
#include <regmap.h>
#include <wait_bit.h>
#include <asm/gpio.h>
#include <asm/io.h>
#include <generic-phy.h>
#include <dm/device.h>
#include <malloc.h>

#define PCIE0_4LANE					0x1U
#define PCIE0_2LANE_PCIE1_2LANE		0x2U
#define PCIE0_2LANE_GMAC01			0x4U
#define PCIE0_PCIE1_GMAC01			0x8U



//hsis apb


//pcie phy apb
#define PHY0_SRAM_CTRL_REG 0x8
#define PHY0_SRAM_INIT_DONE BIT(16)
#define PHY0_SRAM_EXT_LD_DONE BIT(4)

#define PHY0_SRC_SEL_REG   0x20
#ifdef CONFIG_HOBOT_J6E
#define PHY0_SRC_FOUR_LINK   0x50000
#elif defined(CONFIG_HOBOT_J6P)
#define PHY0_SRC_FOUR_LINK   0x30000
#endif

//eth phy apb
#define PCS_CLK_CTRL 0x100
#define PCS_CLK_CTRL_EN_ALL BIT(0)

//xpcs 10g
#define XPCS_XS_TX_GENCTRL1				0x60c4
#define XPCS_XS_TX_BOOST_CTRL			0x60cc

#define XPCS_XS_TX_RATE_CTRL			0x60d0
#define XPCS_XS_TX_EQ_CTRL0				0x60d8
#define XPCS_XS_TX_EQ_CTRL1				0x60dc

#define XPCS_XS_TX_TERM_CTRL			0x6110
#define XPCS_XS_TX_WIDTH_CTRL			0x6118
#define XPCS_XS_RX_GENCTRL1				0x6144
#define RX_DIV16P5_CLK_EN_0				BIT(12)
#define XPCS_XS_RX_RATE_CTRL			0x6150
#define XPCS_XS_RX_CDR_CTRL				0x6158
#define CDR_SSC_EN_0					BIT(4)

#define XPCS_XS_RX_EQ_CTRL0				0x6160
#define XPCS_XS_RX_EQ_CTRL5				0x6174
#define XPCS_XS_DFE_TAP_CTRL0			0x6178

#define XPCS_XS_RX_PPM_CTRL0			0x6194
#define XPCS_XS_RX_GENCTRL4				0x61a0
#define XPCS_XS_RX_MISC_CTRL0			0x61a4

#define XPCS_XS_RX_IQ_CTRL0				0x61ac

#define XPCS_XS_MPLL_CMN_CTRL			0x61C0
#define MPLLB_SEL_0						BIT(4)
#define XPCS_XS_VCO_CAL_LD0				0x6248


#define XPCS_XS_MPLLB_CTRL0				0x61D0
#define MPLLB_W_CLK_DIV					BIT(12)
#define MPLLB_MULTIPLIER				128U

#define XPCS_XS_MPLLB_CTRL2				0x61D8
#define MPLLB_DIV_MULT					40

#define XPCS_XS_REF_CLK_CTRL			0x6244
#define REF_MPLLB_DIV					BIT(13)

#define XPCS_XS_VCO_CAL_REF0			0x6258

#define XPCS_PMA_MP_SRAM				0x626c
#define SRAM_INIT_DN					BIT(0)
#define SRAM_EXT_LD_DN					BIT(1)

#define XPCS_RX_WIDTH_CTRL					0x62c0
#define XPCS_PMARX_AFE_RATE_CTRL			0x62c4
#define XPCS_RX_VCO_CFG0					0x62d0

#define XPCS_XS_PCS_CTRL1				0xc000
#define KX_MODE							BIT(13)

#define SR_XS_PCS_STS1					0xc004
#define RX_LINK_UP						BIT(2)

#define XPCS_XS_PCS_CTRL2				0xc01c

#define XPCS_XS_DIG_CTRL1		0xE000
#define USXG_EN					BIT(9)
#define EN_2_5G_MODE			BIT(2)

#define XPCS_XS_DIG_STS			0xE040

#define XPCS_XS_DBG_CTRL		0xE014
#define RX_SYNC_CTL				BIT(7)
#define RX_DT_EN_CTL			BIT(6)
#define SUPRESS_LOS_DET			BIT(4)

#define XPCS_XS_KR_CTRL			0xE01c
#define USXG_MODE_5G			BIT(10) //[12:10] 001

#define XPCS_XS_AM_CTRL			0xE028



#define XPCS_XS_SFTY_TMR_CTRL			0xE3d4



//xpcs 1g
#define XPCS_VR_DIG_CTRL1				0x7E000
#define VR_DIG_CTRL1_BYP_PWRUP			BIT(1)
#define VR_DIG_CTRL1_VR_RST				BIT(15)
#define VR_DIG_CTRL1_AUTO_SW			BIT(9)

#define XPCS_VR_MII_DIG_STS 0x7E040
#define VR_MII_DIG_STS_PSEQ_STATE_MASK 0x1C
#define VR_MII_DIG_STS_PSEQ_STATE BIT(4)

#define XPCS_VR_MII_DBG_CTRL 0x7E014
#define VR_MII_DBG_CTRL_RX_SYNC_CTL BIT(7)

#define XPCS_VR_MII_AN_CTR 0x7E004
#define VR_MII_AN_CTR_PCS_MODE_MASK 0xe
#define VR_MII_AN_CTR_PCS_MODE	BIT(2)	//BIT[2:1] = 0x10
#define VR_MII_AN_CTR_TX_CONFIG	BIT(3)	//bit3 =  0
#define VR_MII_AN_CTR_TX_EN		BIT(9)
#define VR_MII_AN_CTR_MII_CTRL	BIT(8)
#define VR_MII_AN_CTR_INT_EN	BIT(0)

#define XPCS_VR_MII_INTR_STS 0x7E008
#define VR_MII_INTR_STS_ANCMPLT_INTR	BIT(0)
#define VR_MII_INTR_STS_LINK			BIT(4)
#define VR_MII_INTR_STS_FD				BIT(1)
#define VR_MII_INTR_STS_SPEED			(BIT(2) | BIT(3))
#define VR_MII_INTR_STS_1000M			BIT(3)
#define VR_MII_INTR_STS_100M			BIT(2)


#define XPCS_VR_MII_TIMER_CTRL 0x7E028
#define VR_MII_TIMER_CTRL_LINK_TIME 0x1

#define XPCS_VR_MII_TX_GENCTRL2		0x7E0c8
#define XPCS_VR_MII_TX_STS			0x7E100
#define XPCS_VR_MII_RX_GENCTRL2		0x7E148
#define XPCS_VR_MII_RX_STS			0x7E180


#define XPCS_SR_MII_CTRL 0x7c000
#define SR_MII_CTRL_S13 BIT(13)
#define SR_MII_CTRL_S6 BIT(6)
#define SR_MII_CTRL_S5 BIT(5)
#define SR_MII_CTRL_AN_ENABLE BIT(12)

#define XPCS_SR_MII_STS 0x7c004
#define SR_MII_STS_LINK_UP BIT(2)

#define XPCS_SR_AN_ADV		0x7c010
#define SR_AN_ADV_RF		(BIT(12) | BIT(13))
#define SR_AN_ADV_PAUSE		(BIT(7) | BIT(8))
#define SR_AN_ADV_HD		BIT(6)
#define SR_AN_ADV_FD		BIT(5)

#define XPCS_SR_AN_EXPN 0x7c018
#define SR_AN_EXPN_PG_RCVD BIT(1)



#define XPCS_VR_MII_VCO_CAL_LD0				0x7E248
#define VR_VCO_CAL_LD0_VAL					1400

#define XPCS_VR_MII_VCO_CAL_REF0			0x7E258
#define VR_MII_VCO_CAL_REF0_VAL		14

#define XPCS_VR_MII_RX_PPM_CTRL0			0x7E194
#define VR_MII_RX_PPM_CTRL0_RX0_CDR_MAX		19

#define GMAC0_XPCS_BASE						0x33400000
#define GMAC1_XPCS_BASE						0x33480000
#define GMAC2_XPCS_BASE						0x33380000

extern int pcie_refclk_mode_set(int refclk_mode, int hsi_mode);
extern int pcie_phy_fw_update(int fw_update);
extern int pcie_bypass_sram_bootload_phy_fw(void);

#define XGMAC_XPCS_MAX		6U

struct hobot_hsis_priv {
	struct udevice *dev;
	fdt_addr_t xpcs_regs0;
	fdt_addr_t xpcs_regs1;
	fdt_addr_t eth_phy_apb_regs;
	fdt_addr_t pcie_phy_apb_regs;
	fdt_addr_t hsis_regs;

	fdt_addr_t xpcs_regs2;
	fdt_addr_t xpcs_regs3;
	fdt_addr_t xpcs_regs4;
	fdt_addr_t xpcs_regs5;

	struct regmap *regmap;
	u32 hsi_mode;
	u32 refclk_mode;
	s32 xpcs_speed[XGMAC_XPCS_MAX];
	u32 tx_eq[XGMAC_XPCS_MAX];
	u32 vboost[XGMAC_XPCS_MAX];
};

static struct hobot_hsis_priv g_hb_hsis_priv;
#define TX_EQ_MAX 11
static u32 g_eq[TX_EQ_MAX][3] = {
	{0x1200, 0, 24},
	{0x1400, 0, 16},
	{0x1300, 0, 20},
	{0x1500, 0, 12},
	{0x1800, 0, 0},
	{0x1600, 8, 0},
	{0x1500, 12, 0},
	{0x1100, 10, 18},
	{0x1200, 12, 12},
	{0x1400, 16, 0},
	{0x1000, 0, 32},
};

static int wait_for_bits(const void *reg, const unsigned int mask, unsigned int bits,
									const bool set, const unsigned int timeout_ms)
{
	unsigned int val;
	unsigned long start = get_timer(0);

	while (1) {
		val = readl(reg);

		if (!set)
			val = ~val;

		if ((val & mask) == bits)
			return 0;

		if (get_timer(start) > timeout_ms)
			break;
		udelay(1);
	}

	debug("%s: Timeout (reg=%p mask=%x wait_set=%i)\n", __func__,
	      reg, mask, set);
	return -ETIMEDOUT;
}

static inline void iosetbits(void * base, int offset, int val)
{
	setbits_le32(base + offset, val);
}

static inline void iowritel(void * base, u32 offset, u32 val)
{
	writel(val, base + offset);
}
static inline u32 ioreadl(void * base, u32 offset)
{
	return readl(base + offset);
}

int hobot_config_sgmii(void * xpcs_base, bool combophy)
{
	int ret;
	u32 vboost = 0;

	/*wait power good*/
	ret = wait_for_bits(xpcs_base + XPCS_VR_MII_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout\n", xpcs_base);
		return ret;
	}

	/*enable rx_sync_ctl*/
	iosetbits(xpcs_base, XPCS_VR_MII_DBG_CTRL, VR_MII_DBG_CTRL_RX_SYNC_CTL);

	/*sgmii mac mode*/
	clrsetbits_le32(xpcs_base + XPCS_VR_MII_AN_CTR,
				VR_MII_AN_CTR_PCS_MODE_MASK, VR_MII_AN_CTR_PCS_MODE);

	/*speed*/
	clrsetbits_le32(xpcs_base + XPCS_SR_MII_CTRL,
				SR_MII_CTRL_S13 | SR_MII_CTRL_S6 | SR_MII_CTRL_S5, SR_MII_CTRL_S6);

	/*close clause37 auto negotiation*/
	clrbits_le32(xpcs_base + XPCS_SR_MII_CTRL, SR_MII_CTRL_AN_ENABLE);

	switch ((fdt_addr_t)xpcs_base) {
	case (fdt_addr_t)GMAC0_XPCS_BASE: //gmac0 xpcs
		vboost = g_hb_hsis_priv.vboost[0];
		break;
	case (fdt_addr_t)GMAC1_XPCS_BASE: //gmac1 xpcs
		vboost = g_hb_hsis_priv.vboost[1];
		break;
	case (fdt_addr_t)GMAC2_XPCS_BASE: //gmac2 xpcs
		vboost = g_hb_hsis_priv.vboost[2];
		break;
	default:
		//do nothing
		break;
	}
	if (vboost != 0 && vboost <= 7) {
		/*configure tx gen ctrl1====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_GENCTRL1, 0x700, (vboost << 8) | 0x10);
		debug("%s: line=%d XPCS_XS_TX_GENCTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_GENCTRL1));
	}


	if ( combophy ) {
		/*VCO PPM need config befor reset*/
		iowritel(xpcs_base, XPCS_VR_MII_VCO_CAL_LD0, VR_VCO_CAL_LD0_VAL);
		debug("%s: line=%d [gmac0_xpcs + XPCS_VR_MII_VCO_CAL_LD0] val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_VR_MII_VCO_CAL_LD0));
		iowritel(xpcs_base, XPCS_VR_MII_VCO_CAL_REF0, VR_MII_VCO_CAL_REF0_VAL);
		debug("%s: line=%d [gmac0_xpcs + XPCS_VR_MII_VCO_CAL_REF0] val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_VR_MII_VCO_CAL_REF0));
		iowritel(xpcs_base, XPCS_VR_MII_RX_PPM_CTRL0, VR_MII_RX_PPM_CTRL0_RX0_CDR_MAX);
		debug("%s: line=%d [gmac0_xpcs + XPCS_VR_MII_RX_PPM_CTRL0] val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_VR_MII_RX_PPM_CTRL0));

		iosetbits(xpcs_base, XPCS_VR_MII_TX_GENCTRL2, BIT(0));
		iosetbits(xpcs_base, XPCS_VR_MII_RX_GENCTRL2, BIT(0));
		udelay(100);
		ret = wait_for_bit_le32(xpcs_base + XPCS_VR_MII_TX_GENCTRL2,
								BIT(0), false, 100, false);
		if (ret < 0) {
			pr_err("%p: tx genctrl2 TX_REQ_0 timeout\n", xpcs_base);
			return ret;
		}
		ret = wait_for_bit_le32(xpcs_base + XPCS_VR_MII_RX_GENCTRL2,
								BIT(0), false, 100, false);
		if (ret < 0) {
			pr_err("%p: rx genctrl2 RX_REQ_0 timeout\n", xpcs_base);
			return ret;
		}
		ret = wait_for_bit_le32(xpcs_base + XPCS_VR_MII_TX_STS,
								BIT(0), false, 100, false);
		if (ret < 0) {
			pr_err("%p: tx sts TX_ACK_0 timeout\n", xpcs_base);
			return ret;
		}
		ret = wait_for_bit_le32(xpcs_base + XPCS_VR_MII_RX_STS,
								BIT(0), false, 100, false);
		if (ret < 0) {
			pr_err("%p: rx sts RX_ACK_0 timeout\n", xpcs_base);
			return ret;
		}
	}

	return 0;
}


static int hobot_config_usxgmii_1g(void * xpcs_base, u32 tx_eq, u32 vboost)
{
	int ret;
	/*wait power good*/
	ret = wait_for_bits(xpcs_base + XPCS_XS_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout\n", xpcs_base);
		return ret;
	}

	/*disable the kr mode in pcs*/
	clrsetbits_le32(xpcs_base + XPCS_XS_PCS_CTRL2, 0xf, 0x1);
	debug("%s: line=%d XPCS_XS_PCS_CTRL2 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_PCS_CTRL2));
	/*pcs-x kx mode*/
	clrbits_le32(xpcs_base + XPCS_XS_PCS_CTRL1, KX_MODE);
	debug("%s: line=%d XPCS_XS_DIG_CTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_PCS_CTRL1));

	/*enable the RX_SYNC_CTL*/
	iosetbits(xpcs_base, XPCS_XS_DBG_CTRL, RX_SYNC_CTL);
	debug("%s: line=%d XPCS_XS_DBG_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_DBG_CTRL));

	/*disable usxgmii and 2.5G*/
	clrbits_le32(xpcs_base + XPCS_XS_DIG_CTRL1, USXG_EN | EN_2_5G_MODE);
	debug("%s: line=%d XPCS_XS_DIG_CTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_DIG_CTRL1));


	/*configure usxgmii mode 5g*/
	//iosetbits(xpcs_base, XPCS_XS_KR_CTRL, USXG_MODE_5G);
	//debug("%s: line=%d XPCS_XS_KR_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_KR_CTRL));

	/*updateing sfty_tmr_ctrl register*/
	clrsetbits_le32(xpcs_base + XPCS_XS_SFTY_TMR_CTRL, 0xcff, 0x8fa);
	debug("%s: line=%d XPCS_XS_SFTY_TMR_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_SFTY_TMR_CTRL));

	/*vr xs pma mp mpll cmn ctrl====*/
	iosetbits(xpcs_base, XPCS_XS_MPLL_CMN_CTRL, MPLLB_SEL_0);
	debug("%s: line=%d XPCS_XS_MPLL_CMN_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_MPLL_CMN_CTRL));


	/*rx0 vco ld val====*/
	clrsetbits_le32(xpcs_base + XPCS_XS_VCO_CAL_LD0, 0x1fff, 1344);
	debug("%s: line=%d XPCS_XS_VCO_CAL_LD0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_VCO_CAL_LD0));

	/*configure tx0 width====*/
	clrsetbits_le32(xpcs_base + XPCS_XS_TX_WIDTH_CTRL, 0x7, 0x1);
	debug("%s: line=%d XPCS_XS_TX_WIDTH_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_WIDTH_CTRL));

	/*configure tx rate*/
	clrsetbits_le32(xpcs_base + XPCS_XS_TX_RATE_CTRL, 0x7, 0x3);
	debug("%s: line=%d XPCS_XS_TX_RATE_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_RATE_CTRL));

	/*configure tx boost ctrl====*/
	iosetbits(xpcs_base, XPCS_XS_TX_BOOST_CTRL, 0xf);
	debug("%s: line=%d XPCS_XS_TX_BOOST_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_BOOST_CTRL));

	if (vboost != 0 && vboost <= 7) {
		/*configure tx gen ctrl1====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_GENCTRL1, 0x700, (vboost << 8) | 0x10);
		debug("%s: line=%d XPCS_XS_TX_GENCTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_GENCTRL1));
	}

	/*configure tx eq ctrl0====*/
	clrsetbits_le32(xpcs_base + XPCS_XS_TX_EQ_CTRL0, 0x3f3f, 0x1500);
	debug("%s: line=%d XPCS_XS_TX_EQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_EQ_CTRL0));

	/*configure tx eq ctrl1====*/
	clrbits_le32(xpcs_base + XPCS_XS_TX_EQ_CTRL1, 0x3f);
	debug("%s: line=%d XPCS_XS_TX_EQ_CTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_EQ_CTRL1));


	/*updateing tx term*/
	clrsetbits_le32(xpcs_base + XPCS_XS_TX_TERM_CTRL, 0x7, 0x2);
	debug("%s: line=%d XPCS_XS_TX_TERM_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_TERM_CTRL));


	/*configure rx eq ctrl0*/
	clrsetbits_le32(xpcs_base + XPCS_XS_RX_EQ_CTRL0, 0xffff, 0x440f);
	debug("%s: line=%d XPCS_XS_RX_EQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_EQ_CTRL0));


	/*VR_XS_PMA_MP_25G_RX_AFE_RATE_CTRL*/
	iosetbits(xpcs_base, XPCS_PMARX_AFE_RATE_CTRL, 0x7);
	debug("%s: line=%d XPCS_XS_RX_EQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_PMARX_AFE_RATE_CTRL));

	/*VR_XS_PMA_MP_12G_16G_25G_DFE_TAP_CTRL0*/
	clrbits_le32(xpcs_base + XPCS_XS_DFE_TAP_CTRL0, 0xff);
	debug("%s: line=%d XPCS_XS_DFE_TAP_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_DFE_TAP_CTRL0));

	/* VR_XS_PMA_MP_16G_25G_RX_IQ_CTRL0 */
	clrbits_le32(xpcs_base + XPCS_XS_RX_IQ_CTRL0, 0xf00);
	debug("%s: line=%d XPCS_XS_RX_IQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_IQ_CTRL0));


	/* VR_XS_PMA_MP_25G_RX_VCO_CFG0*/
	clrsetbits_le32(xpcs_base + XPCS_RX_VCO_CFG0, 0xfff, 768);
	debug("%s: line=%d XPCS_RX_VCO_CFG0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_RX_VCO_CFG0));

	/* VR_XS_PMA_MP_16G_25G_VCO_CAL_REF0*/
	clrsetbits_le32(xpcs_base + XPCS_XS_VCO_CAL_REF0, 0x7f, 21);
	debug("%s: line=%d XPCS_XS_VCO_CAL_REF0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_VCO_CAL_REF0));

	/* VR_XS_PMA_MP_16G_25G_RX_PPM_CTRL0====*/
	clrsetbits_le32(xpcs_base + XPCS_XS_RX_PPM_CTRL0, 0x1f, 18);
	debug("%s: line=%d XPCS_XS_RX_PPM_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_PPM_CTRL0));


	/* VR_XS_PMA_MP_16G_25G_RX_MISC_CTRL0 ====*/
	clrbits_le32(xpcs_base + XPCS_XS_RX_MISC_CTRL0, 0xff);
	debug("%s: line=%d XPCS_XS_RX_MISC_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_MISC_CTRL0));


	/*configure rx0 width====*/
	clrsetbits_le32(xpcs_base + XPCS_RX_WIDTH_CTRL, 0x7, 0x1);
	debug("%s: line=%d XPCS_RX_WIDTH_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_RX_WIDTH_CTRL));

	/*configure rx rate*/
	clrsetbits_le32(xpcs_base + XPCS_XS_RX_RATE_CTRL, 0x7, 0x4);
	debug("%s: line=%d XPCS_XS_RX_RATE_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_RATE_CTRL));


	/* VR_XS_PMA_MP_16G_25G_RX_GENCTRL4 ====*/
	iosetbits(xpcs_base, XPCS_XS_RX_GENCTRL4, 0x100);
	debug("%s: line=%d XPCS_XS_RX_GENCTRL4 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_GENCTRL4));


	/*VR_XS_PMA_MP_12G_16G_25G_RX_GENCTRL1====*/
	iosetbits(xpcs_base, XPCS_XS_RX_GENCTRL1, RX_DIV16P5_CLK_EN_0);
	debug("%s: line=%d XPCS_XS_RX_GENCTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_GENCTRL1));

	/*VR_XS_PMA_MP_12G_16G_25G_RX_CDR_CTRL*/
	clrbits_le32(xpcs_base + XPCS_XS_RX_CDR_CTRL, CDR_SSC_EN_0);
	debug("%s: line=%d XPCS_XS_RX_CDR_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_CDR_CTRL));

	/* VR_XS_PMA_MP_16G_25G_RX_EQ_CTRL5 ====*/
	clrbits_le32(xpcs_base + XPCS_XS_RX_EQ_CTRL5, 0x30);
	debug("%s: line=%d XPCS_XS_RX_EQ_CTRL5 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_EQ_CTRL5));


	/*speed*/
	clrsetbits_le32(xpcs_base + XPCS_SR_MII_CTRL,
				SR_MII_CTRL_S13 | SR_MII_CTRL_S6 | SR_MII_CTRL_S5, SR_MII_CTRL_S6);
	debug("%s: line=%d XPCS_SR_MII_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_MII_CTRL));

	/*close clause37 auto negotiation*/
	clrbits_le32(xpcs_base + XPCS_SR_MII_CTRL, SR_MII_CTRL_AN_ENABLE);
	debug("%s: line=%d XPCS_SR_MII_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_MII_CTRL));

	return 0;
}


static int hobot_config_usxgmii_5g(void * xpcs_base, u32 tx_eq, u32 vboost)
{
	int ret;
	/*wait power good*/
	ret = wait_for_bits(xpcs_base + XPCS_XS_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout\n", xpcs_base);
		return ret;
	}

	/*vr xs pcs am ctrl*/
	iosetbits(xpcs_base, XPCS_XS_AM_CTRL, 0x1f40);
	debug("%s: line=%d XPCS_XS_AM_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_AM_CTRL));
	/*enable usxgmii*/
	iosetbits(xpcs_base, XPCS_XS_DIG_CTRL1, USXG_EN);
	debug("%s: line=%d XPCS_XS_DIG_CTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_DIG_CTRL1));

	/*supressing the phy los signal*/
	iosetbits(xpcs_base, XPCS_XS_DBG_CTRL, RX_DT_EN_CTL | SUPRESS_LOS_DET);
	debug("%s: line=%d XPCS_XS_DBG_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_DBG_CTRL));

	/*configure usxgmii mode 5g*/
	iosetbits(xpcs_base, XPCS_XS_KR_CTRL, USXG_MODE_5G);
	debug("%s: line=%d XPCS_XS_KR_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_KR_CTRL));
	/*updateing sfty_tmr_ctrl register*/
	iosetbits(xpcs_base, XPCS_XS_SFTY_TMR_CTRL, 0xfa);
	debug("%s: line=%d XPCS_XS_SFTY_TMR_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_SFTY_TMR_CTRL));

	/*vr xs pma mp mpll cmn ctrl====*/
	clrbits_le32(xpcs_base + XPCS_XS_MPLL_CMN_CTRL, 0xf0);
	debug("%s: line=%d XPCS_XS_MPLL_CMN_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_MPLL_CMN_CTRL));


	/*rx0 vco ld val====*/
	clrsetbits_le32(xpcs_base + XPCS_XS_VCO_CAL_LD0, 0x1fff, 1386);
	debug("%s: line=%d XPCS_XS_VCO_CAL_LD0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_VCO_CAL_LD0));

	/*configure tx0 width====*/
	iosetbits(xpcs_base, XPCS_XS_TX_WIDTH_CTRL, 0x3);
	debug("%s: line=%d XPCS_XS_TX_WIDTH_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_WIDTH_CTRL));

	/*configure tx rate*/
	clrsetbits_le32(xpcs_base + XPCS_XS_TX_RATE_CTRL, 0x7, 0x2);
	debug("%s: line=%d XPCS_XS_TX_RATE_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_RATE_CTRL));

	/*configure tx boost ctrl====*/
	iosetbits(xpcs_base, XPCS_XS_TX_BOOST_CTRL, 0xf);
	debug("%s: line=%d XPCS_XS_TX_BOOST_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_BOOST_CTRL));

	if (vboost != 0 && vboost <= 7) {
		/*configure tx gen ctrl1====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_GENCTRL1, 0x700, (vboost << 8) | 0x10);
		debug("%s: line=%d XPCS_XS_TX_GENCTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_GENCTRL1));
	}

	if (tx_eq < TX_EQ_MAX) {
		/*configure tx eq ctrl0====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_EQ_CTRL0, 0x3f3f, g_eq[tx_eq][0] | g_eq[tx_eq][1]);
		debug("%s: line=%d XPCS_XS_TX_EQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_EQ_CTRL0));

		/*configure tx eq ctrl1====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_EQ_CTRL1, 0x3f, g_eq[tx_eq][2]);
		debug("%s: line=%d XPCS_XS_TX_EQ_CTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_EQ_CTRL1));
	}


	/*configure rx eq ctrl0*/
	clrsetbits_le32(xpcs_base + XPCS_XS_RX_EQ_CTRL0, 0xffff, 0x7714);
	debug("%s: line=%d XPCS_XS_RX_EQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_EQ_CTRL0));


	/*VR_XS_PMA_MP_25G_RX_AFE_RATE_CTRL*/
	clrsetbits_le32(xpcs_base + XPCS_PMARX_AFE_RATE_CTRL, 0x7, 0x6);
	debug("%s: line=%d XPCS_XS_RX_EQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_PMARX_AFE_RATE_CTRL));

	/*VR_XS_PMA_MP_12G_16G_25G_DFE_TAP_CTRL0*/
	clrbits_le32(xpcs_base + XPCS_XS_DFE_TAP_CTRL0, 0xff);
	debug("%s: line=%d XPCS_XS_DFE_TAP_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_DFE_TAP_CTRL0));

	/* VR_XS_PMA_MP_16G_25G_RX_IQ_CTRL0 */
	clrbits_le32(xpcs_base + XPCS_XS_RX_IQ_CTRL0, 0xf00);
	debug("%s: line=%d XPCS_XS_RX_IQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_IQ_CTRL0));


	/* VR_XS_PMA_MP_25G_RX_VCO_CFG0*/
	clrsetbits_le32(xpcs_base + XPCS_RX_VCO_CFG0, 0xfff, 256);
	debug("%s: line=%d XPCS_RX_VCO_CFG0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_RX_VCO_CFG0));

	/* VR_XS_PMA_MP_16G_25G_VCO_CAL_REF0*/
	clrsetbits_le32(xpcs_base + XPCS_XS_VCO_CAL_REF0, 0x7f, 21);
	debug("%s: line=%d XPCS_XS_VCO_CAL_REF0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_VCO_CAL_REF0));

	/* VR_XS_PMA_MP_16G_25G_RX_PPM_CTRL0====*/
	clrsetbits_le32(xpcs_base + XPCS_XS_RX_PPM_CTRL0, 0x1f, 18);
	debug("%s: line=%d XPCS_XS_RX_PPM_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_PPM_CTRL0));


	/* VR_XS_PMA_MP_16G_25G_RX_MISC_CTRL0 ====*/
	clrbits_le32(xpcs_base + XPCS_XS_RX_MISC_CTRL0, 0xff);
	debug("%s: line=%d XPCS_XS_RX_MISC_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_MISC_CTRL0));


	/*configure rx0 width====*/
	iosetbits(xpcs_base, XPCS_RX_WIDTH_CTRL, 0x3);
	debug("%s: line=%d XPCS_RX_WIDTH_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_RX_WIDTH_CTRL));

	/*configure rx rate*/
	clrsetbits_le32(xpcs_base + XPCS_XS_RX_RATE_CTRL, 0x7, 0x2);
	debug("%s: line=%d XPCS_XS_RX_RATE_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_RATE_CTRL));


	/* VR_XS_PMA_MP_16G_25G_RX_GENCTRL4 ====*/
	clrbits_le32(xpcs_base + XPCS_XS_RX_GENCTRL4, 0x100);
	debug("%s: line=%d XPCS_XS_RX_GENCTRL4 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_GENCTRL4));


	/*VR_XS_PMA_MP_12G_16G_25G_RX_GENCTRL1====*/
	iosetbits(xpcs_base, XPCS_XS_RX_GENCTRL1, RX_DIV16P5_CLK_EN_0);
	debug("%s: line=%d XPCS_XS_RX_GENCTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_GENCTRL1));

	/*VR_XS_PMA_MP_12G_16G_25G_RX_CDR_CTRL*/
	iosetbits(xpcs_base, XPCS_XS_RX_CDR_CTRL, CDR_SSC_EN_0);
	debug("%s: line=%d XPCS_XS_RX_CDR_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_CDR_CTRL));

	/* VR_XS_PMA_MP_16G_25G_RX_EQ_CTRL5 ====*/
	iosetbits(xpcs_base, XPCS_XS_RX_EQ_CTRL5, 0x30);
	debug("%s: line=%d XPCS_XS_RX_EQ_CTRL5 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_RX_EQ_CTRL5));


	/*speed*/
	clrsetbits_le32(xpcs_base + XPCS_SR_MII_CTRL,
				SR_MII_CTRL_S13 | SR_MII_CTRL_S6 | SR_MII_CTRL_S5, SR_MII_CTRL_S13 | SR_MII_CTRL_S5);
	debug("%s: line=%d XPCS_SR_MII_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_MII_CTRL));

	/*close clause37 auto negotiation*/
	clrbits_le32(xpcs_base + XPCS_SR_MII_CTRL, SR_MII_CTRL_AN_ENABLE);
	debug("%s: line=%d XPCS_SR_MII_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_MII_CTRL));

	return 0;
}

static int hobot_config_usxgmii_10g(void * xpcs_base, u32 tx_eq, u32 vboost)
{
	int ret;
	/*wait power good*/
	ret = wait_for_bits(xpcs_base + XPCS_XS_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout\n", xpcs_base);
		return ret;
	}

	/*enable usxgmii*/
	iosetbits(xpcs_base, XPCS_XS_DIG_CTRL1, USXG_EN);
	debug("%s: line=%d XPCS_XS_DIG_CTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_DIG_CTRL1));

	/*skip signal detect, calibrate timeout counter*/

	/*configure tx boost ctrl====*/
	if (vboost != 0 && vboost <= 7) {
		/*configure tx gen ctrl1====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_GENCTRL1, 0x700, (vboost << 8) | 0x10);
		debug("%s: line=%d XPCS_XS_TX_GENCTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_GENCTRL1));
	}

	if (tx_eq < TX_EQ_MAX) {
		/*configure tx eq ctrl0====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_EQ_CTRL0, 0x3f3f, g_eq[tx_eq][0] | g_eq[tx_eq][1]);
		debug("%s: line=%d XPCS_XS_TX_EQ_CTRL0 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_EQ_CTRL0));

		/*configure tx eq ctrl1====*/
		clrsetbits_le32(xpcs_base + XPCS_XS_TX_EQ_CTRL1, 0x3f, g_eq[tx_eq][2]);
		debug("%s: line=%d XPCS_XS_TX_EQ_CTRL1 val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_TX_EQ_CTRL1));
	}

	/*updateing sfty_tmr_ctrl register*/
	iosetbits(xpcs_base, XPCS_XS_SFTY_TMR_CTRL, 0xfa);
	debug("%s: line=%d XPCS_XS_SFTY_TMR_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_XS_SFTY_TMR_CTRL));

	/*speed*/
	clrsetbits_le32(xpcs_base + XPCS_SR_MII_CTRL,
				SR_MII_CTRL_S13 | SR_MII_CTRL_S6 | SR_MII_CTRL_S5, SR_MII_CTRL_S13 | SR_MII_CTRL_S6);
	debug("%s: line=%d XPCS_SR_MII_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_MII_CTRL));

	/*close clause37 auto negotiation*/
	clrbits_le32(xpcs_base + XPCS_SR_MII_CTRL, SR_MII_CTRL_AN_ENABLE);
	debug("%s: line=%d XPCS_SR_MII_CTRL val:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_MII_CTRL));

	return 0;
}



static void hobot_hsis_init(struct hobot_hsis_priv *hb_hsis_priv, void * hsis_base, void * gmac0_xpcs_base, void * gmac1_xpcs_base, void * pcie_phy_apb_base)
{
	void * eth_phy_apb_base = (void *)hb_hsis_priv->eth_phy_apb_regs;

	//phy0 reset
	iowritel(hsis_base, 0x18, 0); //pcs reset
	debug("%s: line=%d val[hsis_base:0x18]:0x%08x\n\n", __func__, __LINE__, readl(hsis_base + 0x18));
	iowritel(hsis_base, 0x1c, 0); // mac reset
	debug("%s: line=%d val[hsis_base:0x1c]:0x%08x\n\n", __func__, __LINE__, readl(hsis_base + 0x1c));
	udelay(10);

	printf("<%s, %d> refclk mode %d, hsi_mode: %d\n", __func__, __LINE__, hb_hsis_priv->refclk_mode, hb_hsis_priv->hsi_mode);
	if (hb_hsis_priv->refclk_mode == 0u) {
		//eth internal ref clock
		clrbits_le32(pcie_phy_apb_base, BIT(16));
		clrbits_le32(eth_phy_apb_base, BIT(16));
	} else {
		setbits_le32(pcie_phy_apb_base, BIT(16));
		setbits_le32(eth_phy_apb_base, BIT(16));
	}

	//pcie_refclk_mode_set(hb_hsis_priv->refclk_mode, hb_hsis_priv->hsi_mode);
	///< hsis mode
	iowritel(hsis_base, 0x0, hb_hsis_priv->hsi_mode);
	debug("%s: line=%d hsis_base: 0x0:0x%08x\n\n", __func__, __LINE__, readl(hsis_base));
	udelay(2);

	if (hb_hsis_priv->hsi_mode == PCIE0_2LANE_PCIE1_2LANE || hb_hsis_priv->hsi_mode == PCIE0_2LANE_GMAC01) {
		///< for hsi_mode 2/4
		iowritel(pcie_phy_apb_base, PHY0_SRC_SEL_REG, PHY0_SRC_FOUR_LINK);
	}
	setbits_le32(hsis_base + 0x10, BIT(0));
	udelay(10);
	clrbits_le32(hsis_base + 0x10, BIT(0));


	//pcie noc tcu reset(smmu,poweron,button)
	iowritel(hsis_base, 0x8, 0);
	debug("%s: line=%d hsis_base: 0x8:0x%08x\n\n", __func__, __LINE__, readl(hsis_base + 0x8));

}


static int hobot_xpcs_phy_boot(struct hobot_hsis_priv *hb_hsis_priv, void *pcie_phy_apb_base, void *eth_phy_apb_base)
{
	int ret;

	/*serdes phy load firmware*/
	ret = wait_for_bit_le32(pcie_phy_apb_base + PHY0_SRAM_CTRL_REG,
							PHY0_SRAM_INIT_DONE, true,
							100, false);
	if (ret < 0) {
		pr_err("%p: phy0 serdes phy boot timeout\n", pcie_phy_apb_base);
		return ret;
	}
	iosetbits(pcie_phy_apb_base, PHY0_SRAM_CTRL_REG, PHY0_SRAM_EXT_LD_DONE);
	/*clock enable*/
	iosetbits(eth_phy_apb_base, PCS_CLK_CTRL, PCS_CLK_CTRL_EN_ALL);
	return 0;
}


static int hobot_xpcs_phy1_boot(struct hobot_hsis_priv *hb_hsis_priv)
{
	int ret;
	void * xpcs_regs0 = (void *)hb_hsis_priv->xpcs_regs0;
	void * xpcs_regs1 = (void *)hb_hsis_priv->xpcs_regs1;
	void * xpcs_regs2 = (void *)hb_hsis_priv->xpcs_regs2;
	void * xpcs_regs3 = (void *)hb_hsis_priv->xpcs_regs3;
	void * eth_phy_apb_base = (void *)hb_hsis_priv->eth_phy_apb_regs;
	u32 txeq, vboost;
	//void * phy1_base_addr = (void *)0x33c20000;

	/*sram init done*/
	ret = wait_for_bit_le32(xpcs_regs0 + XPCS_PMA_MP_SRAM,
							SRAM_INIT_DN, true,
							100, false);
	if (ret < 0) {
		pr_err("phy1 serdes phy boot timeout\n");
		return ret;
	}
	//assert sram external loading done
	iosetbits(xpcs_regs0, XPCS_PMA_MP_SRAM, SRAM_EXT_LD_DN);
	debug("%s: line=%d XPCS_PMA_MP_SRAM:0x%08x\n\n", __func__, __LINE__, readl(xpcs_regs0 + XPCS_PMA_MP_SRAM));

	/*xpcs0 usxgmii switch to sgmii*/
	//hobot_config_usxgmii_1g(xpcs_regs0);

	txeq = hb_hsis_priv->tx_eq[3];
	vboost = hb_hsis_priv->vboost[3];
	switch (hb_hsis_priv->xpcs_speed[3]) {
	case SPEED_1000:
		/*switch to sgmii 1g*/
		hobot_config_usxgmii_1g(xpcs_regs0, txeq, vboost);
		break;
	case SPEED_5000:
		/*xpcs0 usxgmii init for xgmac0 5G*/
		hobot_config_usxgmii_5g(xpcs_regs0, txeq, vboost);
		break;
	case SPEED_10000:
		/*xpcs0 usxgmii init for xgmac0 10G*/
		hobot_config_usxgmii_10g(xpcs_regs0, txeq, vboost);
		break;
	default:
		pr_err("xpcs0 serdes phy unknown speed\n");
		break;
	}

	txeq = hb_hsis_priv->tx_eq[4];
	vboost = hb_hsis_priv->vboost[4];
	switch (hb_hsis_priv->xpcs_speed[4]) {
	case SPEED_1000:
		/*switch to sgmii 1g*/
		hobot_config_usxgmii_1g(xpcs_regs1, txeq, vboost);
		break;
	case SPEED_5000:
		/*xpcs1 usxgmii init for xgmac1 5G*/
		hobot_config_usxgmii_5g(xpcs_regs1, txeq, vboost);
		break;
	case SPEED_10000:
		/*xpcs1 usxgmii init for xgmac1 10G*/
		hobot_config_usxgmii_10g(xpcs_regs1, txeq, vboost);
		break;
	default:
		pr_err("xpcs1 serdes phy unknown speed\n");
		break;
	}

	txeq = hb_hsis_priv->tx_eq[5];
	vboost = hb_hsis_priv->vboost[5];
	switch (hb_hsis_priv->xpcs_speed[5]) {
	case SPEED_1000:
		/*switch to sgmii 1g*/
		hobot_config_usxgmii_1g(xpcs_regs2, txeq, vboost);
		break;
	case SPEED_5000:
		/*xpcs2 usxgmii init for xgmac2 5G*/
		hobot_config_usxgmii_5g(xpcs_regs2, txeq, vboost);
		break;
	case SPEED_10000:
		/*xpcs2 usxgmii init for xgmac2 10G*/
		hobot_config_usxgmii_10g(xpcs_regs2, txeq, vboost);
		break;
	default:
		pr_err("xpcs2 serdes phy unknown speed\n");
		break;
	}


	/*xpcs3 sgmii init for gmac2*/
	//hobot_config_sgmii(xpcs_regs3, false);

	/*phy common config*/
	/*updating csr_e12_pma_ref_clk_ctrl value*/
	iosetbits(xpcs_regs0, XPCS_XS_REF_CLK_CTRL, REF_MPLLB_DIV);
	debug("%s: line=%d XPCS_XS_REF_CLK_CTRL:0x%08x\n\n", __func__, __LINE__, readl(xpcs_regs0 + XPCS_XS_REF_CLK_CTRL));
	/*updating mpllb multiplier vlaue,ctrl0*/
	iosetbits(xpcs_regs0, XPCS_XS_MPLLB_CTRL0, MPLLB_W_CLK_DIV | MPLLB_MULTIPLIER);
	debug("%s: line=%d XPCS_XS_MPLLB_CTRL0:0x%08x\n\n", __func__, __LINE__, readl(xpcs_regs0 + XPCS_XS_MPLLB_CTRL0));
	/*updating mpllb multiplier control2*/
	iosetbits(xpcs_regs0, XPCS_XS_MPLLB_CTRL2, MPLLB_DIV_MULT);
	debug("%s: line=%d XPCS_XS_MPLLB_CTRL0:0x%08x\n\n", __func__, __LINE__, readl(xpcs_regs0 + XPCS_XS_MPLLB_CTRL2));

	/* refresh phy config*/
	iosetbits(xpcs_regs0, XPCS_XS_DIG_CTRL1, VR_DIG_CTRL1_VR_RST);
	iosetbits(xpcs_regs1, XPCS_XS_DIG_CTRL1, VR_DIG_CTRL1_VR_RST);
	iosetbits(xpcs_regs2, XPCS_XS_DIG_CTRL1, VR_DIG_CTRL1_VR_RST);
	iosetbits(xpcs_regs3, XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_VR_RST);

	/*xpcs3 sgmii init for gmac2*/
	//hobot_config_sgmii(xpcs_regs3);

	/*sram init done*/
	ret = wait_for_bit_le32(xpcs_regs0 + XPCS_PMA_MP_SRAM,
							SRAM_INIT_DN, true,
							100, false);
	if (ret < 0) {
		pr_err("phy1 serdes phy boot timeout after refresh config\n");
		goto timeout_err;
	}
	//assert sram external loading done
	iosetbits(xpcs_regs0, XPCS_PMA_MP_SRAM, SRAM_EXT_LD_DN);
	debug("%s: line=%d XPCS_PMA_MP_SRAM:0x%08x\n\n", __func__, __LINE__, readl(xpcs_regs0 + XPCS_PMA_MP_SRAM));


	/*rewait power good*/
	ret = wait_for_bits(xpcs_regs0 + XPCS_XS_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout after refresh config\n", xpcs_regs0);
		goto timeout_err;
	}
	ret = wait_for_bits(xpcs_regs1 + XPCS_XS_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout after refresh config\n", xpcs_regs1);
		goto timeout_err;
	}
	ret = wait_for_bits(xpcs_regs2 + XPCS_XS_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout after refresh config\n", xpcs_regs0);
		goto timeout_err;
	}
	ret = wait_for_bits(xpcs_regs3 + XPCS_VR_MII_DIG_STS, VR_MII_DIG_STS_PSEQ_STATE_MASK,
							VR_MII_DIG_STS_PSEQ_STATE, true,
							100);
	if (ret < 0) {
		pr_err("%p: xpcs power good timeout after refresh config\n", xpcs_regs3);
		goto timeout_err;
	}

	/*clock enable*/
	iosetbits(eth_phy_apb_base, PCS_CLK_CTRL, PCS_CLK_CTRL_EN_ALL);

	//iowritel(phy1_base_addr, 0xa004, 0xb1f80200);
	//iowritel(phy1_base_addr, 0x40, 0x3e5);

	return 0;

timeout_err:
	return ret;
}



int hobot_xpcs_autoneg_config(void * xpcs_base)
{
	u32 val;
	int ret;

	/*
	 *config cl32_sgmii
	 */
	/*CSR_MII_AN_AOV for sgmii mac mode*/
	clrsetbits_le32(xpcs_base + XPCS_SR_AN_ADV, SR_AN_ADV_RF | SR_AN_ADV_PAUSE | SR_AN_ADV_HD,
					SR_AN_ADV_FD);
	debug("%s: line=%d XPCS_SR_AN_ADV:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_AN_ADV));

	/*enableing the clause 37 an complete interrupt*/
	clrsetbits_le32(xpcs_base + XPCS_VR_MII_AN_CTR, VR_MII_AN_CTR_PCS_MODE_MASK | VR_MII_AN_CTR_TX_EN | VR_MII_AN_CTR_MII_CTRL,
				VR_MII_AN_CTR_PCS_MODE | VR_MII_AN_CTR_INT_EN);
	debug("%s: line=%d XPCS_VR_MII_AN_CTR:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_VR_MII_AN_CTR));

	/*link time for autoneg*/
	iosetbits(xpcs_base, XPCS_VR_MII_TIMER_CTRL, VR_MII_TIMER_CTRL_LINK_TIME);
	debug("%s: line=%d XPCS_VR_MII_TIMER_CTRL:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_VR_MII_TIMER_CTRL));

	/*auto update after an*/
	iosetbits(xpcs_base, XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_AUTO_SW);
	debug("%s: line=%d XPCS_VR_DIG_CTRL1:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_VR_DIG_CTRL1));

	/*enable the clause73 an*/
	iosetbits(xpcs_base, XPCS_SR_MII_CTRL, SR_MII_CTRL_AN_ENABLE);
	debug("%s: line=%d XPCS_SR_MII_CTRL:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_MII_CTRL));


	/*wait for cl73 page to be received in DUT*/
	ret = wait_for_bit_le32(xpcs_base + XPCS_SR_AN_EXPN,
							SR_AN_EXPN_PG_RCVD, true,
							100, false);
	if (ret < 0) {
		pr_err("%p: received DUT timeout\n", xpcs_base);
		goto err_timeout;
	}
	debug("%s: line=%d XPCS_SR_AN_EXPN:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_SR_AN_EXPN));
	debug("%p: page received indicated at DUT\n", xpcs_base);

	/*check port0 cl37 an complete interrupt*/
	ret = wait_for_bit_le32(xpcs_base + XPCS_VR_MII_INTR_STS,
							VR_MII_INTR_STS_ANCMPLT_INTR, true,
							100, false);
	if (ret < 0) {
		pr_err("%p: check cl37 an complete interrupt timeout\n", xpcs_base);
		goto err_timeout;
	}
	debug("%s: line=%d XPCS_VR_MII_INTR_STS:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base + XPCS_VR_MII_INTR_STS));
	debug("%p: an complete interrupt\n", xpcs_base);

	/*clear the interrupt bit*/
	iowritel(xpcs_base, XPCS_VR_MII_INTR_STS, 0x0);

	ret = wait_for_bit_le32(xpcs_base + XPCS_VR_MII_INTR_STS, VR_MII_INTR_STS_LINK, true, 500, false);
	if (ret < 0) {
		goto err_timeout;
	}

	val = ioreadl(xpcs_base, XPCS_VR_MII_INTR_STS);
	debug("%s: line=%d XPCS_VR_MII_INTR_STS:0x%08x\n\n", __func__, __LINE__, val);
	switch(val & VR_MII_INTR_STS_LINK)
	{
	case VR_MII_INTR_STS_LINK:
		printf("SGMII link up\n");
		break;
	default:
		printf("SGMII link down\n");
		break;
	}

	switch(val & VR_MII_INTR_STS_FD)
	{
	case VR_MII_INTR_STS_FD:
		printf("SGMII duplex full\n");
		break;
	default:
		printf("SGMII duplex half\n");
		break;
	}

	switch(val & VR_MII_INTR_STS_SPEED)
	{
	case VR_MII_INTR_STS_1000M:
		printf("SGMII speed 1000M\n");
		break;
	case VR_MII_INTR_STS_100M:
		printf("SGMII speed 100M\n");
		break;
	case 0:
		printf("SGMII speed10M\n");
		break;
	default:
		printf("SGMII speed error\n");
		break;
	}

	return 0;
err_timeout:
	return ret;
}

int hobot_get_xpcs_link(void * xpcs_base, phy_interface_t interface)
{
	int ret;

	if (interface == PHY_INTERFACE_MODE_USXGMII){
		ret = wait_for_bit_le32(xpcs_base + SR_XS_PCS_STS1,
								RX_LINK_UP, true,
								100, false);
	} else {
		/*wait link up*/
		ret = wait_for_bit_le32(xpcs_base + XPCS_SR_MII_STS,
								SR_MII_STS_LINK_UP, true,
								100, false);
	}
	if (ret < 0) {
		pr_err("%p: xpcs link up timeout\n", xpcs_base);
		return ret;
	}

	return 0;
}

static int hobot_xpcs_probe(struct udevice *dev)
{
	struct hobot_hsis_priv *hb_hsis_priv =  &g_hb_hsis_priv;
	int ret;

	hb_hsis_priv->dev = dev;

	hb_hsis_priv->hsi_mode = fdtdec_get_uint(gd->fdt_blob, dev_of_offset(dev),
					"hsi-mode", 4);
	hb_hsis_priv->refclk_mode = env_get_ulong("hsis_refclk_mode", 10, 0xff);
	if (hb_hsis_priv->refclk_mode == 0xff) {
		hb_hsis_priv->refclk_mode = fdtdec_get_uint(gd->fdt_blob, dev_of_offset(dev),
					"refclk-mode", 0);
	}

	hb_hsis_priv->hsis_regs = devfdt_get_addr_index(dev, 0);
	if (hb_hsis_priv->hsis_regs == FDT_ADDR_T_NONE) {
		pr_err("%s: get hsis regs addr failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}

	hb_hsis_priv->xpcs_regs0 = devfdt_get_addr_index(dev, 1);
	if (hb_hsis_priv->xpcs_regs0 == FDT_ADDR_T_NONE) {
		pr_err("%s: get xpcs regs failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}
	hb_hsis_priv->xpcs_regs1 = devfdt_get_addr_index(dev, 2);
	if (hb_hsis_priv->xpcs_regs1 == FDT_ADDR_T_NONE) {
		pr_err("%s: get xpcs regs failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}
	hb_hsis_priv->eth_phy_apb_regs = devfdt_get_addr_index(dev, 3);
	if (hb_hsis_priv->eth_phy_apb_regs == FDT_ADDR_T_NONE) {
		pr_err("%s: get eth phy apb addr failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}
	hb_hsis_priv->pcie_phy_apb_regs = devfdt_get_addr_index(dev, 4);
	if (hb_hsis_priv->pcie_phy_apb_regs == FDT_ADDR_T_NONE) {
		pr_err("%s: get pcie phy apb addr failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}

	hb_hsis_priv->xpcs_regs2 = devfdt_get_addr_index(dev, 5);
	if (hb_hsis_priv->xpcs_regs2 == FDT_ADDR_T_NONE) {
		pr_err("%s: get xpcs2 regs failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}
	hb_hsis_priv->xpcs_regs3 = devfdt_get_addr_index(dev, 6);
	if (hb_hsis_priv->xpcs_regs3 == FDT_ADDR_T_NONE) {
		pr_err("%s: get xpcs3 regs failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}
	hb_hsis_priv->xpcs_regs4 = devfdt_get_addr_index(dev, 7);
	if (hb_hsis_priv->xpcs_regs4 == FDT_ADDR_T_NONE) {
		pr_err("%s: get xpcs4 regs failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}
	hb_hsis_priv->xpcs_regs5 = devfdt_get_addr_index(dev, 8);
	if (hb_hsis_priv->xpcs_regs5 == FDT_ADDR_T_NONE) {
		pr_err("%s: get xpcs5 regs failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}

	if (0 != fdtdec_get_int_array(gd->fdt_blob, dev_of_offset(dev), "xpcs-speed", hb_hsis_priv->xpcs_speed, XGMAC_XPCS_MAX)) {
		pr_err("%s: get xpcs speed failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}

	if (0 != fdtdec_get_int_array(gd->fdt_blob, dev_of_offset(dev), "hobot-txeq", hb_hsis_priv->tx_eq, XGMAC_XPCS_MAX)) {
		pr_err("%s: get xpcs tx eq failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}

	if (0 != fdtdec_get_int_array(gd->fdt_blob, dev_of_offset(dev), "hobot-vboost", hb_hsis_priv->vboost, XGMAC_XPCS_MAX)) {
		pr_err("%s: get xpcs vboots failed\n", dev->name);
		ret = -ENODEV;
		goto err_nodev;
	}

	hobot_hsis_init(hb_hsis_priv, (void *)hb_hsis_priv->hsis_regs, (void *)hb_hsis_priv->xpcs_regs4, (void *)hb_hsis_priv->xpcs_regs5,
					(void *)hb_hsis_priv->pcie_phy_apb_regs);


	ret = hobot_xpcs_phy_boot(hb_hsis_priv, (void *)hb_hsis_priv->pcie_phy_apb_regs, (void *)hb_hsis_priv->eth_phy_apb_regs);
	if (ret < 0) {
		pr_err("%s: phy0 serdes_phy_boot failed: %d\n", dev->name, ret);
	}

	ret = hobot_xpcs_phy1_boot(hb_hsis_priv);
	if (ret < 0) {
		pr_err("%s: phy1 serdes_phy_boot failed: %d\n", dev->name, ret);
		goto err_nodev;
	}


	debug("%s: OK\n", __func__);
	return 0;

err_nodev:

	return ret;

}


static const struct udevice_id hobot_xpcs_ids[] = {
	{
		.compatible = "hobot,j6-hsis",
	},
	{ }
};

U_BOOT_DRIVER(hobot_xpcs) = {
	.name = "hobot_xpcs",
	.id = UCLASS_ETH_PHY,
	.of_match = hobot_xpcs_ids,
	.probe = hobot_xpcs_probe,
};

int eth_phy_init(void)
{
	struct udevice *bus;

	/*
	 * Enumerate all known controller devices. Enumeration has the side-
	 * effect of probing them, so PCIe devices will be enumerated too.
	 */
	for (uclass_first_device_check(UCLASS_ETH_PHY, &bus);
	     bus;
	     uclass_next_device_check(&bus)) {
		;
	}

	return 0;
}
