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

//hsis apb

//pcie phy apb
#define PHY0_SRAM_CTRL_REG 0x8
#define PHY0_SRAM_INIT_DONE BIT(16)
#define PHY0_SRAM_EXT_LD_DONE BIT(4)

#define PHY0_SRC_SEL_REG   0x20
#define PHY0_SRC_FOUR_LINK   0x50000

//eth phy apb
#define PCS_CLK_CTRL 0x100
#define PCS_CLK_CTRL_EN_ALL BIT(0)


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

extern int pcie_refclk_mode_set(int refclk_mode, int hsi_mode);
extern int pcie_phy_fw_update(void);
extern int pcie_bypass_sram_bootload_phy_fw(void);


struct hobot_hsis_priv {
	struct udevice *dev;
	fdt_addr_t xpcs_regs0;
	fdt_addr_t xpcs_regs1;
	fdt_addr_t eth_phy_apb_regs;
	fdt_addr_t pcie_phy_apb_regs;
	fdt_addr_t hsis_regs;
	struct regmap *regmap;
	u32 hsi_mode;
	u32 refclk_mode;
};

static struct hobot_hsis_priv g_hb_hsis_priv;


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

static void xcps_refclk_config(void * hsis_base, void * xpcs_base0, void * xpcs_base1, void * pcie_phy_apb_base)
{
	//eth reset
	iowritel(hsis_base, 0x2c, 0);
	debug("%s: line=%d val[hsis_base + 0x2c]:0x%08x\n\n", __func__, __LINE__, readl(hsis_base + 0x2c));
	udelay(10);

	/*bypass power up seq*/
	iosetbits(xpcs_base0, XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_BYP_PWRUP);
	debug("%s: line=%d val[xpcs_base + XPCS_VR_DIG_CTRL1]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base0 + XPCS_VR_DIG_CTRL1));
	iosetbits(xpcs_base1, XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_BYP_PWRUP);
	debug("%s: line=%d val[xpcs_base1 + XPCS_VR_DIG_CTRL1]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base1 + XPCS_VR_DIG_CTRL1));

	/*vco ppm*/
	iowritel(xpcs_base0, XPCS_VR_MII_VCO_CAL_LD0, VR_VCO_CAL_LD0_VAL);
	debug("%s: line=%d val[xpcs_base + XPCS_VR_MII_VCO_CAL_LD0]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base0 + XPCS_VR_MII_VCO_CAL_LD0));
	iowritel(xpcs_base0, XPCS_VR_MII_VCO_CAL_REF0, VR_MII_VCO_CAL_REF0_VAL);
	debug("%s: line=%d val[xpcs_base + XPCS_VR_MII_VCO_CAL_REF0]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base0 + XPCS_VR_MII_VCO_CAL_REF0));
	iowritel(xpcs_base0, XPCS_VR_MII_RX_PPM_CTRL0, VR_MII_RX_PPM_CTRL0_RX0_CDR_MAX);
	debug("%s: line=%d val[xpcs_base + XPCS_VR_MII_RX_PPM_CTRL0]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base0 + XPCS_VR_MII_RX_PPM_CTRL0));

	iowritel(xpcs_base1, XPCS_VR_MII_VCO_CAL_LD0, VR_VCO_CAL_LD0_VAL);
	debug("%s: line=%d val[xpcs_base1 + XPCS_VR_MII_VCO_CAL_LD0]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base1 + XPCS_VR_MII_VCO_CAL_LD0));
	iowritel(xpcs_base1, XPCS_VR_MII_VCO_CAL_REF0, VR_MII_VCO_CAL_REF0_VAL);
	debug("%s: line=%d val[xpcs_base1 + XPCS_VR_MII_VCO_CAL_REF0]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base1 + XPCS_VR_MII_VCO_CAL_REF0));
	iowritel(xpcs_base1, XPCS_VR_MII_RX_PPM_CTRL0, VR_MII_RX_PPM_CTRL0_RX0_CDR_MAX);
	debug("%s: line=%d val[xpcs_base1 + XPCS_VR_MII_RX_PPM_CTRL0]:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base1 + XPCS_VR_MII_RX_PPM_CTRL0));

	/*enable power up seq and vr reset*/
	clrbits_le32(xpcs_base0 + XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_BYP_PWRUP);
	debug("%s: line=%d XPCS_VR_DIG_CTRL1:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base0 + XPCS_VR_DIG_CTRL1));
	iosetbits(xpcs_base0, XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_VR_RST);
	debug("%s: line=%d XPCS_VR_DIG_CTRL1:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base0 + XPCS_VR_DIG_CTRL1));

	clrbits_le32(xpcs_base1 + XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_BYP_PWRUP);
	debug("%s: line=%d XPCS_VR_DIG_CTRL1:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base1 + XPCS_VR_DIG_CTRL1));
	iosetbits(xpcs_base1, XPCS_VR_DIG_CTRL1, VR_DIG_CTRL1_VR_RST);
	debug("%s: line=%d XPCS_VR_DIG_CTRL1:0x%08x\n\n", __func__, __LINE__, readl(xpcs_base1 + XPCS_VR_DIG_CTRL1));

	//wait signal good
	udelay(10);
}

static void hobot_hsis_init(struct hobot_hsis_priv *hb_hsis_priv, void * hsis_base, void * xpcs_base0, void * xpcs_base1, void * pcie_phy_apb_base)
{
	//phy0 reset
	// pcie_bypass_sram_bootload_phy_fw();
	if ((hb_hsis_priv->hsi_mode == 0x4u) || (hb_hsis_priv->hsi_mode == 0x8u)) {
		if (hb_hsis_priv->refclk_mode == 0u) {
			//eth internal ref clock
			clrbits_le32(pcie_phy_apb_base, BIT(16));
		} else {
			setbits_le32(pcie_phy_apb_base, BIT(16));
		}
		xcps_refclk_config(hsis_base, xpcs_base0, xpcs_base1, pcie_phy_apb_base);
	}

	if (hb_hsis_priv->hsi_mode == 0x8u) {
		///< for link 2 pcie 2 eth
		iowritel(pcie_phy_apb_base, PHY0_SRC_SEL_REG, PHY0_SRC_FOUR_LINK);
	}

	iowritel(hsis_base, 0x0, hb_hsis_priv->hsi_mode);
	debug("%s: line=%d hsis_base + 0x0:0x%08x\n\n", __func__, __LINE__, readl(hsis_base));
	udelay(2);

	// pcie_refclk_mode_set(hb_hsis_priv->refclk_mode, hb_hsis_priv->hsi_mode);
	// pcie_phy_fw_update();

	//data path reset(smmu,poweron,button)
	iowritel(hsis_base, 0x20, 0);
	debug("%s: line=%d hsis_base + 0x20:0x%08x\n\n", __func__, __LINE__, readl(hsis_base + 0x20));
}

/*j6e read serdes phy apb, j6p need modify*/
static int hobot_xpcs_phy_boot(void *pcie_phy_apb_base, void *eth_phy_apb_base)
{
	int ret;
	/*serdes phy load firmware*/
	ret = wait_for_bit_le32(pcie_phy_apb_base + PHY0_SRAM_CTRL_REG,
							PHY0_SRAM_INIT_DONE, true,
							100, false);
	if (ret < 0) {
		pr_err("%p: serdes phy boot timeout\n", pcie_phy_apb_base);
		return ret;
	}
	iosetbits(pcie_phy_apb_base, PHY0_SRAM_CTRL_REG, PHY0_SRAM_EXT_LD_DONE);

	/*clock enable*/
	iosetbits(eth_phy_apb_base, PCS_CLK_CTRL, PCS_CLK_CTRL_EN_ALL);

	return 0;
}


int hobot_config_xpcs(void * xpcs_base)
{
	int ret;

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

	/*VCO PPM need config befor reset*/

	/*close clause37 auto negotiation*/
	clrbits_le32(xpcs_base + XPCS_SR_MII_CTRL, SR_MII_CTRL_AN_ENABLE);


	return 0;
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

int hobot_get_xpcs_link(void * xpcs_base)
{
	int ret;

	/*wait link up*/
	ret = wait_for_bit_le32(xpcs_base + XPCS_SR_MII_STS,
							SR_MII_STS_LINK_UP, true,
							100, false);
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
					"refclk-mode", 4);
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


	hobot_hsis_init(hb_hsis_priv, (void *)hb_hsis_priv->hsis_regs, (void *)hb_hsis_priv->xpcs_regs0, (void *)hb_hsis_priv->xpcs_regs1,
					(void *)hb_hsis_priv->pcie_phy_apb_regs);
	ret = hobot_xpcs_phy_boot((void *)hb_hsis_priv->pcie_phy_apb_regs, (void *)hb_hsis_priv->eth_phy_apb_regs);
	if (ret < 0) {
		pr_err("%s: serdes_phy_boot failed: %d\n", dev->name, ret);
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
