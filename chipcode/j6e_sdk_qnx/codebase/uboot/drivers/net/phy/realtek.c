// SPDX-License-Identifier: GPL-2.0+
/*
 * RealTek PHY drivers
 *
 * Copyright 2010-2011, 2015 Freescale Semiconductor, Inc.
 * author Andy Fleming
 * Copyright 2016 Karsten Merker <merker@debian.org>
 */
#include <common.h>
#include <linux/bitops.h>
#include <phy.h>
#include <linux/delay.h>

#define PHY_RTL8211x_FORCE_MASTER BIT(1)
#define PHY_RTL8211F_FORCE_EEE_RXC_ON BIT(3)
#define PHY_RTL8201F_S700_RMII_TIMINGS BIT(4)

#define PHY_AUTONEGOTIATE_TIMEOUT 5000

/* RTL8211x 1000BASE-T Control Register */
#define MIIM_RTL8211x_CTRL1000T_MSCE BIT(12);
#define MIIM_RTL8211x_CTRL1000T_MASTER BIT(11);

/* RTL8211x PHY Status Register */
#define MIIM_RTL8211x_PHY_STATUS       0x11
#define MIIM_RTL8211x_PHYSTAT_SPEED    0xc000
#define MIIM_RTL8211x_PHYSTAT_GBIT     0x8000
#define MIIM_RTL8211x_PHYSTAT_100      0x4000
#define MIIM_RTL8211x_PHYSTAT_DUPLEX   0x2000
#define MIIM_RTL8211x_PHYSTAT_SPDDONE  0x0800
#define MIIM_RTL8211x_PHYSTAT_LINK     0x0400

/* RTL8211x PHY Interrupt Enable Register */
#define MIIM_RTL8211x_PHY_INER         0x12
#define MIIM_RTL8211x_PHY_INTR_ENA     0x9f01
#define MIIM_RTL8211x_PHY_INTR_DIS     0x0000

/* RTL8211x PHY Interrupt Status Register */
#define MIIM_RTL8211x_PHY_INSR         0x13

/* RTL8211F PHY Status Register */
#define MIIM_RTL8211F_PHY_STATUS       0x1a
#define MIIM_RTL8211F_AUTONEG_ENABLE   0x1000
#define MIIM_RTL8211F_PHYSTAT_SPEED    0x0030
#define MIIM_RTL8211F_PHYSTAT_GBIT     0x0020
#define MIIM_RTL8211F_PHYSTAT_100      0x0010
#define MIIM_RTL8211F_PHYSTAT_DUPLEX   0x0008
#define MIIM_RTL8211F_PHYSTAT_SPDDONE  0x0800
#define MIIM_RTL8211F_PHYSTAT_LINK     0x0004

#define MIIM_RTL8211E_CONFREG		0x1c
#define MIIM_RTL8211E_CTRL_DELAY	BIT(13)
#define MIIM_RTL8211E_TX_DELAY		BIT(12)
#define MIIM_RTL8211E_RX_DELAY		BIT(11)

#define MIIM_RTL8211E_EXT_PAGE_SELECT  0x1e

#define MIIM_RTL8211F_PAGE_SELECT      0x1f
#define MIIM_RTL8211F_TX_DELAY		0x100
#define MIIM_RTL8211F_RX_DELAY		0x8
#define MIIM_RTL8211F_LCR		0x10

#define RTL8201F_RMSR			0x10

#define RMSR_RX_TIMING_SHIFT		BIT(2)
#define RMSR_RX_TIMING_MASK		GENMASK(7, 4)
#define RMSR_RX_TIMING_VAL		0x4
#define RMSR_TX_TIMING_SHIFT		BIT(3)
#define RMSR_TX_TIMING_MASK		GENMASK(11, 8)
#define RMSR_TX_TIMING_VAL		0x5

/* RTL9010A PHY*/
#define MIIM_RTL9010A_PAGE_SELECT      0x1f
#define MIIM_RTL9010A_DEFAULT_PAGE     0x0a42

/* RTL9010A PHY Status Register */
#define MIIM_RTL9010A_PHY_STATUS         0x1a
#define MIIM_RTL9010A_PHYSTAT_MM         0x0800
#define MIIM_RTL9010A_PHYSTAT_SPEED      0x0030
#define MIIM_RTL9010A_PHYSTAT_GBIT       0x0020
#define MIIM_RTL9010A_PHYSTAT_100        0x0010
#define MIIM_RTL9010A_PHYSTAT_DUPLEX     0x0008
#define MIIM_RTL9010A_PHYSTAT_LINK       0x0004

/* RTL9010A PHY Interrupt Enable Register*/
#define MIIM_RTL9010A_PHY_INER         0x12
#define MIIM_RTL9010A_PHY_INTR_DIS     0x0000

static int rtl8211f_phy_extread(struct phy_device *phydev, int addr,
				int devaddr, int regnum)
{
	int oldpage = phy_read(phydev, MDIO_DEVAD_NONE,
			       MIIM_RTL8211F_PAGE_SELECT);
	int val;

	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT, devaddr);
	val = phy_read(phydev, MDIO_DEVAD_NONE, regnum);
	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT, oldpage);

	return val;
}

static int rtl8211f_phy_extwrite(struct phy_device *phydev, int addr,
				 int devaddr, int regnum, u16 val)
{
	int oldpage = phy_read(phydev, MDIO_DEVAD_NONE,
			       MIIM_RTL8211F_PAGE_SELECT);

	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT, devaddr);
	phy_write(phydev, MDIO_DEVAD_NONE, regnum, val);
	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT, oldpage);

	return 0;
}

static int rtl8211b_probe(struct phy_device *phydev)
{
#ifdef CONFIG_RTL8211X_PHY_FORCE_MASTER
	phydev->flags |= PHY_RTL8211x_FORCE_MASTER;
#endif

	return 0;
}

static int rtl8211e_probe(struct phy_device *phydev)
{
	return 0;
}

static int rtl8211f_probe(struct phy_device *phydev)
{
#ifdef CONFIG_RTL8211F_PHY_FORCE_EEE_RXC_ON
	phydev->flags |= PHY_RTL8211F_FORCE_EEE_RXC_ON;
#endif

	return 0;
}

static int rtl8210f_probe(struct phy_device *phydev)
{
#ifdef CONFIG_RTL8201F_PHY_S700_RMII_TIMINGS
	phydev->flags |= PHY_RTL8201F_S700_RMII_TIMINGS;
#endif

	return 0;
}

/* RealTek RTL8211x */
static int rtl8211x_config(struct phy_device *phydev)
{
	phy_write(phydev, MDIO_DEVAD_NONE, MII_BMCR, BMCR_RESET);

	/* mask interrupt at init; if the interrupt is
	 * needed indeed, it should be explicitly enabled
	 */
	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211x_PHY_INER,
		  MIIM_RTL8211x_PHY_INTR_DIS);

	if (phydev->flags & PHY_RTL8211x_FORCE_MASTER) {
		unsigned int reg;

		reg = phy_read(phydev, MDIO_DEVAD_NONE, MII_CTRL1000);
		/* force manual master/slave configuration */
		reg |= MIIM_RTL8211x_CTRL1000T_MSCE;
		/* force master mode */
		reg |= MIIM_RTL8211x_CTRL1000T_MASTER;
		phy_write(phydev, MDIO_DEVAD_NONE, MII_CTRL1000, reg);
	}
	/* read interrupt status just to clear it */
	phy_read(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211x_PHY_INER);

	genphy_config_aneg(phydev);

	return 0;
}

/* RealTek RTL8201F */
static int rtl8201f_config(struct phy_device *phydev)
{
	unsigned int reg;

	if (phydev->flags & PHY_RTL8201F_S700_RMII_TIMINGS) {
		phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT,
			  7);
		reg = phy_read(phydev, MDIO_DEVAD_NONE, RTL8201F_RMSR);
		reg &= ~(RMSR_RX_TIMING_MASK | RMSR_TX_TIMING_MASK);
		/* Set the needed Rx/Tx Timings for proper PHY operation */
		reg |= (RMSR_RX_TIMING_VAL << RMSR_RX_TIMING_SHIFT)
		       | (RMSR_TX_TIMING_VAL << RMSR_TX_TIMING_SHIFT);
		phy_write(phydev, MDIO_DEVAD_NONE, RTL8201F_RMSR, reg);
		phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT,
			  0);
	}

	genphy_config_aneg(phydev);

	return 0;
}

static int rtl8211e_config(struct phy_device *phydev)
{
	int reg, val;

	/* enable TX/RX delay for rgmii-* modes, and disable them for rgmii. */
	switch (phydev->interface) {
	case PHY_INTERFACE_MODE_RGMII:
		val = MIIM_RTL8211E_CTRL_DELAY;
		break;
	case PHY_INTERFACE_MODE_RGMII_ID:
		val = MIIM_RTL8211E_CTRL_DELAY | MIIM_RTL8211E_TX_DELAY |
		      MIIM_RTL8211E_RX_DELAY;
		break;
	case PHY_INTERFACE_MODE_RGMII_RXID:
		val = MIIM_RTL8211E_CTRL_DELAY | MIIM_RTL8211E_RX_DELAY;
		break;
	case PHY_INTERFACE_MODE_RGMII_TXID:
		val = MIIM_RTL8211E_CTRL_DELAY | MIIM_RTL8211E_TX_DELAY;
		break;
	default: /* the rest of the modes imply leaving delays as is. */
		goto default_delay;
	}

	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT, 7);
	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211E_EXT_PAGE_SELECT, 0xa4);

	reg = phy_read(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211E_CONFREG);
	reg &= ~(MIIM_RTL8211E_TX_DELAY | MIIM_RTL8211E_RX_DELAY);
	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211E_CONFREG, reg | val);

	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT, 0);

default_delay:
	genphy_config_aneg(phydev);

	return 0;
}

static int rtl8211f_config(struct phy_device *phydev)
{
	u16 reg;

	if (phydev->flags & PHY_RTL8211F_FORCE_EEE_RXC_ON) {
		unsigned int reg;

		reg = phy_read_mmd(phydev, MDIO_MMD_PCS, MDIO_CTRL1);
		reg &= ~MDIO_PCS_CTRL1_CLKSTOP_EN;
		phy_write_mmd(phydev, MDIO_MMD_PCS, MDIO_CTRL1, reg);
	}

	phy_write(phydev, MDIO_DEVAD_NONE, MII_BMCR, BMCR_RESET);

	phy_write(phydev, MDIO_DEVAD_NONE,
		  MIIM_RTL8211F_PAGE_SELECT, 0xd08);
	reg = phy_read(phydev, MDIO_DEVAD_NONE, 0x11);

	/* enable TX-delay for rgmii-id and rgmii-txid, otherwise disable it */
	if (phydev->interface == PHY_INTERFACE_MODE_RGMII_ID ||
	    phydev->interface == PHY_INTERFACE_MODE_RGMII_TXID)
		reg |= MIIM_RTL8211F_TX_DELAY;
	else
		reg &= ~MIIM_RTL8211F_TX_DELAY;

	phy_write(phydev, MDIO_DEVAD_NONE, 0x11, reg);

	/* enable RX-delay for rgmii-id and rgmii-rxid, otherwise disable it */
	reg = phy_read(phydev, MDIO_DEVAD_NONE, 0x15);
	if (phydev->interface == PHY_INTERFACE_MODE_RGMII_ID ||
	    phydev->interface == PHY_INTERFACE_MODE_RGMII_RXID)
		reg |= MIIM_RTL8211F_RX_DELAY;
	else
		reg &= ~MIIM_RTL8211F_RX_DELAY;
	phy_write(phydev, MDIO_DEVAD_NONE, 0x15, reg);

	/* restore to default page 0 */
	phy_write(phydev, MDIO_DEVAD_NONE,
		  MIIM_RTL8211F_PAGE_SELECT, 0x0);

	/* Set green LED for Link, yellow LED for Active */
	phy_write(phydev, MDIO_DEVAD_NONE,
		  MIIM_RTL8211F_PAGE_SELECT, 0xd04);
	phy_write(phydev, MDIO_DEVAD_NONE, 0x10, 0x617f);
	phy_write(phydev, MDIO_DEVAD_NONE,
		  MIIM_RTL8211F_PAGE_SELECT, 0x0);

	genphy_config_aneg(phydev);

	return 0;
}

static int rtl8211x_parse_status(struct phy_device *phydev)
{
	unsigned int speed;
	unsigned int mii_reg;

	mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211x_PHY_STATUS);

	if (!(mii_reg & MIIM_RTL8211x_PHYSTAT_SPDDONE)) {
		int i = 0;

		/* in case of timeout ->link is cleared */
		phydev->link = 1;
		puts("Waiting for PHY realtime link");
		while (!(mii_reg & MIIM_RTL8211x_PHYSTAT_SPDDONE)) {
			/* Timeout reached ? */
			if (i > PHY_AUTONEGOTIATE_TIMEOUT) {
				puts(" TIMEOUT !\n");
				phydev->link = 0;
				break;
			}

			if ((i++ % 1000) == 0)
				putc('.');
			udelay(1000);	/* 1 ms */
			mii_reg = phy_read(phydev, MDIO_DEVAD_NONE,
					MIIM_RTL8211x_PHY_STATUS);
		}
		puts(" done\n");
		udelay(500000);	/* another 500 ms (results in faster booting) */
	} else {
		if (mii_reg & MIIM_RTL8211x_PHYSTAT_LINK)
			phydev->link = 1;
		else
			phydev->link = 0;
	}

	if (mii_reg & MIIM_RTL8211x_PHYSTAT_DUPLEX)
		phydev->duplex = DUPLEX_FULL;
	else
		phydev->duplex = DUPLEX_HALF;

	speed = (mii_reg & MIIM_RTL8211x_PHYSTAT_SPEED);

	switch (speed) {
	case MIIM_RTL8211x_PHYSTAT_GBIT:
		phydev->speed = SPEED_1000;
		break;
	case MIIM_RTL8211x_PHYSTAT_100:
		phydev->speed = SPEED_100;
		break;
	default:
		phydev->speed = SPEED_10;
	}

	return 0;
}

static int rtl8211f_parse_status(struct phy_device *phydev)
{
	unsigned int speed;
	unsigned int mii_reg;
	int i = 0;

	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PAGE_SELECT, 0xa43);
	mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MIIM_RTL8211F_PHY_STATUS);

	phydev->link = 1;
	while (!(mii_reg & MIIM_RTL8211F_PHYSTAT_LINK)) {
		if (i > PHY_AUTONEGOTIATE_TIMEOUT) {
			puts(" TIMEOUT !\n");
			phydev->link = 0;
			break;
		}

		if ((i++ % 1000) == 0)
			putc('.');
		udelay(1000);
		mii_reg = phy_read(phydev, MDIO_DEVAD_NONE,
				   MIIM_RTL8211F_PHY_STATUS);
	}

	if (mii_reg & MIIM_RTL8211F_PHYSTAT_DUPLEX)
		phydev->duplex = DUPLEX_FULL;
	else
		phydev->duplex = DUPLEX_HALF;

	speed = (mii_reg & MIIM_RTL8211F_PHYSTAT_SPEED);

	switch (speed) {
	case MIIM_RTL8211F_PHYSTAT_GBIT:
		phydev->speed = SPEED_1000;
		break;
	case MIIM_RTL8211F_PHYSTAT_100:
		phydev->speed = SPEED_100;
		break;
	default:
		phydev->speed = SPEED_10;
	}

	return 0;
}

static int rtl8211x_startup(struct phy_device *phydev)
{
	int ret;

	/* Read the Status (2x to make sure link is right) */
	ret = genphy_update_link(phydev);
	if (ret)
		return ret;

	return rtl8211x_parse_status(phydev);
}

static int rtl8211e_startup(struct phy_device *phydev)
{
	int ret;

	ret = genphy_update_link(phydev);
	if (ret)
		return ret;

	return genphy_parse_link(phydev);
}

static int rtl8211f_startup(struct phy_device *phydev)
{
	int ret;

	/* Read the Status (2x to make sure link is right) */
	ret = genphy_update_link(phydev);
	if (ret)
		return ret;
	/* Read the Status (2x to make sure link is right) */

	return rtl8211f_parse_status(phydev);
}


/**
 * phy_read_mmd_indirect - reads data from the MMD registers
 * @phydev: The PHY device bus
 * @prtad: MMD Address
 * @devad: MMD DEVAD
 * @addr: PHY address on the MII bus
 *
 * Description: it reads data from the MMD registers (clause 22 to access to
 * clause 45) of the specified phy address.
 * To read these registers we have:
 * 1) Write reg 13 // DEVAD
 * 2) Write reg 14 // MMD Address
 * 3) Write reg 13 // MMD Data Command for MMD DEVAD
 * 3) Read  reg 14 // Read MMD data
 */
static int phy_read_mmd_indirect(struct phy_device *phydev, int devad, int prtad, int addr)
{
	int value = -1;

	/* Write the desired MMD Devad */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_MMD_CTRL, devad);

	/* Write the desired MMD register address */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_MMD_DATA, prtad);

	/* Select the Function : DATA with no post increment */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_MMD_CTRL, (devad | MII_MMD_CTRL_NOINCR));

	/* Read the content of the MMD's selected register */
	value = phy_read(phydev, MDIO_DEVAD_NONE, MII_MMD_DATA);
	return value;
}
#if 0
/**
 * phy_write_mmd_indirect - writes data to the MMD registers
 * @phydev: The PHY device
 * @prtad: MMD Address
 * @devad: MMD DEVAD
 * @addr: PHY address on the MII bus
 * @data: data to write in the MMD register
 *
 * Description: Write data from the MMD registers of the specified
 * phy address.
 * To write these registers we have:
 * 1) Write reg 13 // DEVAD
 * 2) Write reg 14 // MMD Address
 * 3) Write reg 13 // MMD Data Command for MMD DEVAD
 * 3) Write reg 14 // Write MMD data
 */
static void phy_write_mmd_indirect(struct phy_device *phydev, int devad,
			    int prtad, int addr, u16 data)
{
	/* Write the desired MMD Devad */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_MMD_CTRL, devad);

	/* Write the desired MMD register address */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_MMD_DATA, prtad);

	/* Select the Function : DATA with no post increment */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_MMD_CTRL, (devad | MII_MMD_CTRL_NOINCR));

	/* Write the data into MMD's selected register */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_MMD_DATA, data);
}
#endif
static inline void rtl9010a_spr_write(struct phy_device *phydev, int devad,
                                    int addr, u16 val)
{
	phy_write(phydev, devad, 27, addr);
	phy_write(phydev, devad, 28, val);
}

static inline int rtl9010a_spr_read(struct phy_device *phydev, int devad, int addr)
{
	phy_write(phydev, devad, 27, addr);
	return phy_read(phydev, devad, 28);
}

static inline void rtl9010_page_write(struct phy_device *phydev, int page, int addr, u16 val)
{
	phy_write(phydev, MDIO_DEVAD_NONE, 31, page);
	phy_write(phydev, MDIO_DEVAD_NONE, addr, val);
}

static inline int rtl9010_page_read(struct phy_device *phydev, int page, int addr)
{
	phy_write(phydev, MDIO_DEVAD_NONE, 31, page);
	return phy_read(phydev, MDIO_DEVAD_NONE, addr);
}

static inline int rtl9010a_soft_reset(struct phy_device *phydev)
{
	int count;

	/* software reset*/
	phy_write(phydev, MDIO_DEVAD_NONE, MII_BMCR, BMCR_RESET);

	/* Check soft-reset complete*/
	for (count = 50; count > 0; count--) {
		if (phy_read(phydev, MDIO_DEVAD_NONE, MII_BMCR) == 0x0140) {
			break;
		}
	}
	printf("phy soft-reset complete at: %d\n", count);
	return 0;
}

static void rtl9010a_1000m_txc_delay(struct phy_device *phydev, u16 txc_timing, u16 ajust_speed)
{
	u16 reg_tr2;
	u16 reg_tr3;

	reg_tr2 = rtl9010a_spr_read(phydev, MDIO_DEVAD_NONE, 0xD084);

	reg_tr3 = rtl9010a_spr_read(phydev, MDIO_DEVAD_NONE, 0xD082);

	/* use the following step to change the level of 1000M_RGMII_TX_Timing*/


	/* step1: Set 1000M_TXC_nodelay_en(bit7) to 0*/
	reg_tr2 &= ~0x0080;
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD084, reg_tr2);

	/* step2: Set 1000M_RGMII_TXC_timing_delay_adjust_speed(bit[1:0]) to 2'b11*/
	reg_tr3 |= 0x0003;
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD082, reg_tr3);

	/* step3: Change 1000M_RGMII_TXC_Timing(bit[15:14]) to desired level*/
	reg_tr2 &= ~0xC000;
	reg_tr2 |= ((txc_timing << 14) & 0xC000);
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD084, reg_tr2);

	/* step4: Set 1000M_RGMII_TXC_timing_delay_en(bit[2:0]) to 3'b111*/
	reg_tr2 |= 0x0007;
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD084, reg_tr2);

	/* step5: if the user want to change the level, set
	* 1000M_RGMII_TXC_timing_delay_en(bit[2:0]) to 3'b000
	*/
	if (ajust_speed != 0x0003) {
	reg_tr2 &= ~0x0007;
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD084, reg_tr2);

	/* step6: change 1000M_RGMII_TXC_timing_delay_adjust_speed(bit[1:0]) to desired level*/
	reg_tr3 &= ~0x0003;
	reg_tr3 |= (ajust_speed & 0x0003);
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD082, reg_tr3);

	/* step7: set 1000M_RGMII_TXC_timing_delay_en(bit[2:0]) to 3'b111 again*/
	reg_tr2 |= 0x0007;
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD084, reg_tr2);
	}

	/* step8: Set 1000M_TXC_nodelay_en(bit7) to 1*/
	// reg_tr2 |= 0x0080;
	// rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD084, reg_tr2);
}



static void rtl9010a_rxc_delay(struct phy_device *phydev, u16 rxc_timing)
{
	u16 reg_tr1;

	reg_tr1 = rtl9010a_spr_read(phydev, MDIO_DEVAD_NONE, 0xD04A);

	if (rxc_timing) {
		reg_tr1 |= 0x0004;
	} else {
		reg_tr1 &= ~0x0004;
	}
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD04A, reg_tr1);
}



#define mdio_write(addr, val)   phy_write(phydev, MDIO_DEVAD_NONE, addr, val)
#define mdio_read(addr)         phy_read(phydev, MDIO_DEVAD_NONE, addr)
typedef enum {
	Weak_RGMII_3V3 =1,
	Typical_RGMII_3V3 =2,
	Strong_RGMII_3V3 =3,
	Weak_RGMII_2V5 =4,
	Typical_RGMII_2V5 =5,
	Strong_RGMII_2V5 =6,
	Weak_RGMII_1V8 =7,
	Typical_RGMII_1V8 =8,
	Strong_RGMII_1V8 =9
} RGMII_Voltage;

#if 0
// Refer to Errata_List_v0.4.pdf, Erratum#1
static int RTL9010Ax_Initial_Configuration(struct phy_device *phydev)
{
	u32 mdio_data = 0;
	u32 timer = 2000; // set a 2ms timer

	// PHY Parameter Start //
	mdio_write(31,0x0BC4);
	mdio_write(21,0x16FE);

	mdio_write(27, 0xB820);
	mdio_write(28, 0x0010);
	mdio_write(27, 0xB830);
	mdio_write(28, 0x8000);
	mdio_write(27, 0xB800);
	mdio_data = ((u16) mdio_read(28) & 0x0040);
	while (mdio_data != 0x0040)	{
		mdio_write(27, 0xB800);
		mdio_data = ((u16) mdio_read(28) & 0x0040);
		timer--;
		if (timer == 0) {
			return -1;
		}
	}

	mdio_write(27, 0x8020);
	mdio_write(28, 0x9100);
	mdio_write(27, 0xB82E);
	mdio_write(28, 0x0001);

	mdio_write(27, 0xB820);
	mdio_write(28, 0x0290);
	mdio_write(27, 0xA012);
	mdio_write(28, 0x0000);
	mdio_write(27, 0xA014);
	mdio_write(28, 0xD700);
	mdio_write(28, 0x880F);
	mdio_write(28, 0x262D);
	mdio_write(27, 0xA01A);
	mdio_write(28, 0x0000);
	mdio_write(27, 0xA000);
	mdio_write(28, 0x162C);
	mdio_write(27, 0xB820);
	mdio_write(28, 0x0210);
	mdio_write(27, 0xB82E);
	mdio_write(28, 0x0000);
	mdio_write(27, 0x8020);
	mdio_write(28, 0x0000);
	mdio_write(27, 0xB820);
	mdio_write(28, 0x0000);

	mdio_write(27, 0xB800);
	mdio_data = mdio_read(28)& 0x0040;
	timer = 2000; // set a 2ms timer
	while (mdio_data != 0x0000) {
		mdio_write(27, 0xB800);
		mdio_data = ((u16) mdio_read(28) & 0x0040);
		timer--;
		if (timer == 0) {
			return -1;
		}
	}
	// End //

    // soft reset
    rtl9010a_soft_reset(phydev);

	return 0;
}



// Refer to Errata_List_v0.4.pdf, Erratum#3
static int RTL9010Ax_RGMII_driving_strength(struct phy_device *phydev,
               u16 RGMII_Voltage)
{
	switch (RGMII_Voltage){
	case Weak_RGMII_3V3:
		mdio_write(0x1B,0xD414);
		mdio_write(0x1C,0x0605);
		mdio_write(0x1B,0xD416);
		mdio_write(0x1C,0x0505);
		mdio_write(0x1B,0xD418);
		mdio_write(0x1C,0x0600);
		mdio_write(0x1B,0xD41A);
		mdio_write(0x1C,0x0500);
		mdio_write(0x1B,0xD42E);
		mdio_write(0x1C,0xA3A3);
		break;

	case Typical_RGMII_3V3:
		mdio_write(0x1B,0xD414);
		mdio_write(0x1C,0x1615);
		mdio_write(0x1B,0xD416);
		mdio_write(0x1C,0x1515);
		mdio_write(0x1B,0xD418);
		mdio_write(0x1C,0x1600);
		mdio_write(0x1B,0xD41A);
		mdio_write(0x1C,0x1500);
		mdio_write(0x1B,0xD42E);
		mdio_write(0x1C,0x80A4);
		break;

	case Weak_RGMII_2V5:
		mdio_write(0x1B,0xD414);
		mdio_write(0x1C,0x0201);
		mdio_write(0x1B,0xD416);
		mdio_write(0x1C,0x0101);
		mdio_write(0x1B,0xD418);
		mdio_write(0x1C,0x0200);
		mdio_write(0x1B,0xD41A);
		mdio_write(0x1C,0x0100);
		mdio_write(0x1B,0xD42E);
		mdio_write(0x1C,0x2525);
		break;

	case Typical_RGMII_2V5:
		mdio_write(0x1B,0xD414);
		mdio_write(0x1C,0x0201);
		mdio_write(0x1B,0xD416);
		mdio_write(0x1C,0x0101);
		mdio_write(0x1B,0xD418);
		mdio_write(0x1C,0x0200);
		mdio_write(0x1B,0xD41A);
		mdio_write(0x1C,0x0100);
		mdio_write(0x1B,0xD42E);
		mdio_write(0x1C,0xFFFF);
		break;

	case Weak_RGMII_1V8:
		mdio_write(0x1B,0xD414);
		mdio_write(0x1C,0x0201);
		mdio_write(0x1B,0xD416);
		mdio_write(0x1C,0x0101);
		mdio_write(0x1B,0xD418);
		mdio_write(0x1C,0x0200);
		mdio_write(0x1B,0xD41A);
		mdio_write(0x1C,0x0100);
		mdio_write(0x1B,0xD42E);
		mdio_write(0x1C,0xC8C8);
		break;

	case Typical_RGMII_1V8:
		mdio_write(0x1B,0xD414);
		mdio_write(0x1C,0x1211);
		mdio_write(0x1B,0xD416);
		mdio_write(0x1C,0x1111);
		mdio_write(0x1B,0xD418);
		mdio_write(0x1C,0x1200);
		mdio_write(0x1B,0xD41A);
		mdio_write(0x1C,0x1100);
		mdio_write(0x1B,0xD42E);
		mdio_write(0x1C,0x7E7E);
		break;

	default:
		break;
	}
    return 0;
}
#endif

static int rtl9010a_config(struct phy_device *phydev)
{
	unsigned int mii_reg;

	/* check phy is ready*/
	mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, 0x10);
	if ((mii_reg & 0x0003) == 0x0003) {
		printf("phy ready\n");
	} else {
		printf("phy not ready\n");
	}

	/* initialization of patch code*/
	// RTL9010Ax_Initial_Configuration(phydev);

	/* I/O Power Select DVDD 3.3V*/
	//rtl9010_page_write(phydev, 0x0A4C, 0x12, 0x10FF);
	/* I/O Power Select DVDD 1.8V*/
	mii_reg = rtl9010_page_read(phydev, 0x0A4C, 0x12);
	mii_reg |= 0x2000;//bit 11-13 0x100
	rtl9010_page_write(phydev, 0x0A4C, 0x12, mii_reg);
	/* restore to default page*/
	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL9010A_PAGE_SELECT,
						 MIIM_RTL9010A_DEFAULT_PAGE);

	/* for speed1000M enable TX-delay for rgmii-id and rgmii-txid, otherwise disable it */
	if (phydev->interface == PHY_INTERFACE_MODE_RGMII_ID ||
		phydev->interface == PHY_INTERFACE_MODE_RGMII_TXID) {
		rtl9010a_1000m_txc_delay(phydev, 0x03, 0x03);
		rtl9010a_rxc_delay(phydev, 1);
	}

	/* config driver strength*/
	//RTL9010Ax_RGMII_driving_strength(phydev, Typical_RGMII_1V8);

	/*close expand freq*/
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xd012, 0);

	rtl9010a_soft_reset(phydev);

	mii_reg = rtl9010a_spr_read(phydev, MDIO_DEVAD_NONE, 0xD084);
	printf("0xD084=%x\n",mii_reg);
	mii_reg = rtl9010a_spr_read(phydev, MDIO_DEVAD_NONE, 0xD082);
	printf("0xD082=%x\n",mii_reg);


	/* set speed to 1000Mbps */
	phy_write(phydev, MDIO_DEVAD_NONE, MII_BMCR, BMCR_FULLDPLX | BMCR_SPEED100);

	/* TODO select page 0x0A42，Page 0x0A42 is default page
	 * phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL9010A_PAGE_SELECT,
	 *                   MIIM_RTL9010A_DEFAULT_PAGE);
	 */

	/* mask interrupt at init; if the interrupt is
	 * needed indeed, it should be explicitly enabled
	 */
	// phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL9010A_PHY_INER, MIIM_RTL9010A_PHY_INTR_DIS);

	/* config led */
	rtl9010a_spr_write(phydev, MDIO_DEVAD_NONE, 0xD040, 0xC627);

	/* restore to default page*/
	phy_write(phydev, MDIO_DEVAD_NONE, MIIM_RTL9010A_PAGE_SELECT, MIIM_RTL9010A_DEFAULT_PAGE);

	//printf("disable autoneg\n");
	phydev->pause = 0;
	phydev->asym_pause = 0;
	phydev->autoneg = AUTONEG_DISABLE;

	//printf("do config aneg and restart aneg\n");
	// genphy_config_aneg(phydev);
	// genphy_restart_aneg(phydev);
	return 0;
}

#if  0
static int rtl9010a_parse_status(struct phy_device *phydev)
{
	unsigned int speed;
	unsigned int mii_reg;
	int i = 0;

	mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MIIM_RTL9010A_PHY_STATUS);
	printf("rtl9010ax status = 0x%x\n", mii_reg);

	if (mii_reg & MIIM_RTL9010A_PHYSTAT_LINK) {
		phydev->link = 1;
	} else {
		phydev->link = 0;
	}

	if (mii_reg & MIIM_RTL9010A_PHYSTAT_DUPLEX) {
		phydev->duplex = DUPLEX_FULL;
	} else {
		phydev->duplex = DUPLEX_HALF;
	}

	speed = (mii_reg & MIIM_RTL9010A_PHYSTAT_SPEED);

	switch (speed) {
	case MIIM_RTL9010A_PHYSTAT_GBIT:
		phydev->speed = SPEED_1000;
		break;
	case MIIM_RTL9010A_PHYSTAT_100:
		phydev->speed = SPEED_100;
		break;
	default:
		phydev->speed = SPEED_10;
		break;
	}

	printf("rtl9010ax link = %d, duplex = %d, speed %dM\n", phydev->link, phydev->duplex, phydev->speed);

	return 0;
}
#else

static int rtl9010a_parse_status(struct phy_device *phydev)
{
	unsigned int speed;
	unsigned int mii_reg;
	int i = 0;

	mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MIIM_RTL9010A_PHY_STATUS);
	printf("rtl9010ax status = 0x%x\n", mii_reg);

	phydev->link = 1;
	while (!(mii_reg & MIIM_RTL9010A_PHYSTAT_LINK)) {
		if (i > PHY_AUTONEGOTIATE_TIMEOUT) {
			puts(" TIMEOUT !\n");
			phydev->link = 0;
			break;
		}

		if ((i++ % 1000) == 0)
			putc('.');
		udelay(1000);
		mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MIIM_RTL9010A_PHY_STATUS);
	}

	if (mii_reg & MIIM_RTL9010A_PHYSTAT_DUPLEX) {
		phydev->duplex = DUPLEX_FULL;
	} else {
		phydev->duplex = DUPLEX_HALF;
	}

	speed = (mii_reg & MIIM_RTL9010A_PHYSTAT_SPEED);

	switch (speed) {
	case MIIM_RTL9010A_PHYSTAT_GBIT:
		phydev->speed = SPEED_1000;
		break;
	case MIIM_RTL9010A_PHYSTAT_100:
		phydev->speed = SPEED_100;
		break;
	default:
		phydev->speed = SPEED_10;
	}

	printf("rtl9010ax link = %d, duplex = %d, speed %dM\n", phydev->link, phydev->duplex, phydev->speed);

	return 0;
}

#endif

/**
 * rtl9010a_update_link - update link status in @phydev
 * @phydev: target phy_device struct
 *
 * Description: Update the value in phydev->link to reflect the
 *   current link value.  In order to do this, we need to read
 *   the status register twice, keeping the second value.
 */
int rtl9010a_update_link(struct phy_device *phydev)
{
	unsigned int mii_reg;

	/*
	 * Wait if the link is up, and autonegotiation is in progress
	 * (ie - we're capable and it's not done)
	 */
	// mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MII_BMSR);
	mii_reg = phy_read_mmd_indirect(phydev, 7, 0x01, phydev->addr);

	/*
	 * If we already saw the link up, and it hasn't gone down, then
	 * we don't need to wait for autoneg again
	 */
	if (phydev->link && mii_reg & BMSR_LSTATUS)
		return 0;

	if ((phydev->autoneg == AUTONEG_ENABLE) &&
	    !(mii_reg & BMSR_ANEGCOMPLETE)) {
		int i = 0;

		printf("%s Waiting for PHY auto negotiation to complete",
		       phydev->dev->name);
		while (!(mii_reg & BMSR_ANEGCOMPLETE)) {
			/*
			 * Timeout reached ?
			 */
			if (i > PHY_ANEG_TIMEOUT) {
				printf(" TIMEOUT !\n");
				phydev->link = 0;
				return -ETIMEDOUT;
			}
/*
			if (ctrlc()) {
				puts("user interrupt!\n");
				phydev->link = 0;
				return -EINTR;
			}
*/
			if ((i++ % 500) == 0)
				printf(".");

			udelay(1000);	/* 1 ms */
			// mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MII_BMSR);
			mii_reg = phy_read_mmd_indirect(phydev, 7, 0x01, phydev->addr);
		}
		printf(" done\n");
		phydev->link = 1;
	} else {
		/* Read the link a second time to clear the latched state */
		// mii_reg = phy_read(phydev, MDIO_DEVAD_NONE, MII_BMSR);
		mii_reg = phy_read_mmd_indirect(phydev, 7, 0x01, phydev->addr);

		if (mii_reg & BMSR_LSTATUS)
			phydev->link = 1;
		else
			phydev->link = 0;
	}

	return 0;
}


static int rtl9010a_startup(struct phy_device *phydev)
{
	int ret;

	rtl9010a_config(phydev);

	/* Read the Status (2x to make sure link is right) */
	ret = rtl9010a_update_link(phydev);
	if (ret) {
		return ret;
	}

	/* Read the Status (2x to make sure link is right) */
	return rtl9010a_parse_status(phydev);
}

/* Support for RTL8211B PHY */
static struct phy_driver RTL8211B_driver = {
	.name = "RealTek RTL8211B",
	.uid = 0x1cc912,
	.mask = 0xffffff,
	.features = PHY_GBIT_FEATURES,
	.probe = &rtl8211b_probe,
	.config = &rtl8211x_config,
	.startup = &rtl8211x_startup,
	.shutdown = &genphy_shutdown,
};

/* Support for RTL8211E-VB-CG, RTL8211E-VL-CG and RTL8211EG-VB-CG PHYs */
static struct phy_driver RTL8211E_driver = {
	.name = "RealTek RTL8211E",
	.uid = 0x1cc915,
	.mask = 0xffffff,
	.features = PHY_GBIT_FEATURES,
	.probe = &rtl8211e_probe,
	.config = &rtl8211e_config,
	.startup = &rtl8211e_startup,
	.shutdown = &genphy_shutdown,
};

/* Support for RTL8211DN PHY */
static struct phy_driver RTL8211DN_driver = {
	.name = "RealTek RTL8211DN",
	.uid = 0x1cc914,
	.mask = 0xffffff,
	.features = PHY_GBIT_FEATURES,
	.config = &rtl8211x_config,
	.startup = &rtl8211x_startup,
	.shutdown = &genphy_shutdown,
};

/* Support for RTL8211F PHY */
static struct phy_driver RTL8211F_driver = {
	.name = "RealTek RTL8211F",
	.uid = 0x1cc916,
	.mask = 0xffffff,
	.features = PHY_GBIT_FEATURES,
	.probe = &rtl8211f_probe,
	.config = &rtl8211f_config,
	.startup = &rtl8211f_startup,
	.shutdown = &genphy_shutdown,
	.readext = &rtl8211f_phy_extread,
	.writeext = &rtl8211f_phy_extwrite,
};

/* Support for RTL8201F PHY */
static struct phy_driver RTL8201F_driver = {
	.name = "RealTek RTL8201F 10/100Mbps Ethernet",
	.uid = 0x1cc816,
	.mask = 0xffffff,
	.features = PHY_BASIC_FEATURES,
	.probe = &rtl8210f_probe,
	.config = &rtl8201f_config,
	.startup = &rtl8211e_startup,
	.shutdown = &genphy_shutdown,
};

/* Support for RTL9010AA, RTL9010ARG, RTL9010AR, RTL9010AS PHYs*/
static struct phy_driver RTL9010Ax_driver = {
	.name = "RealTek RTL9010A",
	.uid = 0x1ccb30,
	.mask = 0xffffff,
	.features = PHY_GBIT_FEATURES,
	.config = &rtl9010a_config,
	.startup = &rtl9010a_startup,
	.shutdown = &genphy_shutdown,
};

int phy_realtek_init(void)
{
	phy_register(&RTL8211B_driver);
	phy_register(&RTL8211E_driver);
	phy_register(&RTL8211F_driver);
	phy_register(&RTL8211DN_driver);
	phy_register(&RTL8201F_driver);
	phy_register(&RTL9010Ax_driver);

	return 0;
}
