// SPDX-License-Identifier: GPL-2.0+
/*
 * drivers/net/phy/motorcomm.c
 *
 * Driver for Motorcomm PHYs
 *
 * Author: Jie Han<jie.han@motor-comm.com>
 *
 * Copyright (c) 2025 Motorcomm, Inc.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * Support Motorcomm Automotive Phys:
 * 1000M Phys: YT8011
 * 100M Phys: YT8010, YT8010AN, YT8010AS, YT8522
 */
#include <common.h>
#include <linux/bitops.h>
#include <phy.h>
#include <linux/delay.h>
#include <stdio.h>
#include <stdlib.h>
#define YTPHY_LINUX_VERSION "2.2.51735"

#define PHY_LINK_STATE "phylink_state"
#define PHYREG_DUMP "dump"
#define DRV_STRENGTH "drive_strength"
#define PHYDRV_VER "phydrv_ver"
#define TEMPLATE "template"
#define LOOPBACK "loopback"
#define CHECKER "checker"
#define GENERATOR "generator"
#define PHYREG "phyreg"
#define MODULE_NAME "yt"
#define CSD "csd"
#define SNR "snr"
#define DELIMITER " \t\n"

#define MOTORCOMM_PHY_ID_MASK		0xffffffff

#define PHY_ID_YT8010			0x00000309
#define PHY_ID_YT8010AS			0x4f51eb19
#define PHY_ID_YT8011			0x4f51eb01
#define PHY_ID_YT8522			0x4f51e928
#define PHY_ID_YT8010AN			0x4f51eb02
#define PHY_ID_YT8011AS			0x4f51eb01

#define REG_PHY_SPEC_STATUS		0x11
#define REG_DEBUG_ADDR_OFFSET		0x1e
#define REG_DEBUG_DATA			0x1f
#define REG_MII_MMD_CTRL		0x0D
#define REG_MII_MMD_DATA		0x0E
#define YT8522_EXTREG_SLEEP_CONTROL1	0x2027
#define YT8522_EN_SLEEP_SW_BIT		15

#define YT8522_TX_CLK_DELAY		0x4210
#define YT8522_ANAGLOG_IF_CTRL		0x4008
#define YT8522_DAC_CTRL			0x2057
#define YT8522_INTERPOLATOR_FILTER_1	0x14
#define YT8522_INTERPOLATOR_FILTER_2	0x15
#define YT8522_EXTENDED_COMBO_CTRL_1	0x4000
#define YT8522_TX_DELAY_CONTROL		0x19
#define YT8522_EXTENDED_PAD_CONTROL	0x4001
#define YTXXXX_SPEED_MODE		0xc000
#define YTXXXX_SPEED_MODE_BIT		14
#define YTXXXX_DUPLEX_BIT		13
#define YTXXXX_LINK_STATUS_BIT		10

#define YTPHY_UTP_INTR_REG		0x12
#define YTPHY_UTP_INTR_STATUS_REG	0x13
#define YTPHY_INTR_LINK_STATUS		(BIT(11) | BIT(10))
#define YTPHY_REG_SPACE_UTP		0

#define YT801X_REG_SMI_MUX		0x9000

#define SUCCESS      0
#define ERROR        -1

typedef unsigned long long  u64;
// typedef unsigned long  u32;
typedef unsigned short u16;
typedef unsigned char  u8;
typedef short  s16;
/* PS:
 * Enable phy gptp(1588v2) feature, please ensure:
 * a) Disable SoC MAC hardware ts if it supports and
 * b) Enable phy hardware ts(CONFIG_NETWORK_PHY_TIMESTAMPING)
 */
//#define YT8011_PTP_SUPPORT

struct yt8xxx_priv {
	u8 chip_mode;
	// u8 role;
};

enum yt8011_reg_space_type {
	YT8011_REG_SPACE_UTP,
	YT8011_REG_SPACE_SDS,
};
typedef enum {
	RXC_delay_100T1 =1,
	TXC_delay_100T1 =2,
	RXC_delay_1000T1 =3,
	TXC_delay_1000T1 =4,
} Direc_delay_Speed;

static int yt8011_select_page(struct phy_device *phydev, int page);
static int yt8011_restore_page(struct phy_device *phydev, int oldpage, int ret);

static inline int __phy_read(struct phy_device *phydev, u32 regnum)
{
    return phy_read(phydev, MDIO_DEVAD_NONE, regnum);
}

static inline int __phy_write(struct phy_device *phydev, u32 regnum, u16 val)
{
    return phy_write(phydev, MDIO_DEVAD_NONE, regnum, val);
}

static int __ytphy_read_ext(struct phy_device *phydev, u32 regnum)
{
	int ret;

	ret = __phy_write(phydev, REG_DEBUG_ADDR_OFFSET, regnum);
	if (ret < 0)
		return ret;

	return __phy_read(phydev, REG_DEBUG_DATA);
}

static int ytphy_read_ext(struct phy_device *phydev, u32 regnum)
{
	int ret;
	ret = __phy_write(phydev, REG_DEBUG_ADDR_OFFSET, regnum);
	if (ret < 0)
		goto err_handle;

	ret = __phy_read(phydev, REG_DEBUG_DATA);
	if (ret < 0)
		goto err_handle;

err_handle:
	return ret;
}

static int ytphy_write_ext(struct phy_device *phydev, u32 regnum, u16 val)
{
	int ret;

	ret = __phy_write(phydev, REG_DEBUG_ADDR_OFFSET, regnum);
	if (ret < 0)
		goto err_handle;

	ret = __phy_write(phydev, REG_DEBUG_DATA, val);
	if (ret < 0)
		goto err_handle;

err_handle:
	return ret;
}

static int __ytphy_write_ext(struct phy_device *phydev, u32 regnum, u16 val)
{
	int ret;

	ret = __phy_write(phydev, REG_DEBUG_ADDR_OFFSET, regnum);
	if (ret < 0)
		return ret;

	ret = __phy_write(phydev, REG_DEBUG_DATA, val);
	if (ret < 0)
		return ret;

	return 0;
}
__attribute__((unused))
static int ytphy_read_mmd(struct phy_device* phydev, u16 device, u16 reg)
{
	int val;

	__phy_write(phydev, REG_MII_MMD_CTRL, device);
	__phy_write(phydev, REG_MII_MMD_DATA, reg);
	__phy_write(phydev, REG_MII_MMD_CTRL, device | 0x4000);
	val = __phy_read(phydev, REG_MII_MMD_DATA);
	if (val < 0) {
// #if (KERNEL_VERSION(4, 5, 0) > LINUX_VERSION_CODE)
// 		dev_err(&phydev->dev, "error read mmd device(%u) reg (%u)\n",
// 			device, reg);
// #else
// 		dev_err(&phydev->mdio.dev,
// 			"error read mmd device(%u) reg (%u)\n", device, reg);
// #endif
        // printf("phy soft-reset complete at: %d\n", count);

		goto err_handle;
	}

err_handle:

	return val;
}

__attribute__((unused))
static int ytphy_write_mmd(struct phy_device* phydev, u16 device, u16 reg,
			   u16 value)
{
	int ret = 0;

	__phy_write(phydev, REG_MII_MMD_CTRL, device);
	__phy_write(phydev, REG_MII_MMD_DATA, reg);
	__phy_write(phydev, REG_MII_MMD_CTRL, device | 0x4000);
	__phy_write(phydev, REG_MII_MMD_DATA, value);

	return ret;
}

__attribute__((unused))
static int __ytphy_write_mmd(struct phy_device* phydev, u16 device, u16 reg,
			     u16 value)
{
	__phy_write(phydev, REG_MII_MMD_CTRL, device);
	__phy_write(phydev, REG_MII_MMD_DATA, reg);
	__phy_write(phydev, REG_MII_MMD_CTRL, device | 0x4000);
	__phy_write(phydev, REG_MII_MMD_DATA, value);

	return 0;
}

static int ytphy_soft_reset(struct phy_device *phydev)
{
	int ret = 0, val = 0;

	val = __phy_read(phydev, MII_BMCR);
	if (val < 0)
		return val;

	ret = __phy_write(phydev, MII_BMCR, val | BMCR_RESET);
	if (ret < 0)
		return ret;

	return ret;
}


// static int yt8010_aneg_done(struct phy_device *phydev)
// {
// 	int val = 0;

// 	val = phy_read(phydev, 0x1);
// 	val = phy_read(phydev, 0x1);

// 	return (val < 0) ? val : (val & BMSR_LSTATUS);
// }

// struct phy_device {
// 	/* Information about the PHY type */
// 	/* And management functions */
// 	struct mii_dev *bus;
// 	struct phy_driver *drv;
// 	void *priv;

// #ifdef CONFIG_DM_ETH
// 	struct udevice *dev;
// 	ofnode node;
// #else
// 	struct eth_device *dev;
// #endif

static int yt8011_probe(struct phy_device *phydev)
{
	struct yt8xxx_priv *priv;
	int chip_config;
	// u16 role;

	priv = (struct yt8xxx_priv *)malloc(sizeof(struct yt8xxx_priv));
	if (!priv)
		return -1;

	phydev->priv = priv;

	/* ext reg 0x9030 bit0 
	 * 0 = chip works in RGMII mode; 1 = chip works in SGMII mode 
	 */
	chip_config = ytphy_read_ext(phydev, 0x9030);
	priv->chip_mode = chip_config & 0x1;

	return 0;
}

static int yt8011_soft_reset_paged(struct phy_device *phydev, int page)
{
	int ret = 0, oldpage;

	oldpage = yt8011_select_page(phydev, page);
	if (oldpage >= 0)
		ret = ytphy_soft_reset(phydev);

	return yt8011_restore_page(phydev, oldpage, ret);
}

static int yt8011_soft_reset(struct phy_device *phydev)
{
	struct yt8xxx_priv *priv = phydev->priv;

	/* utp */
	yt8011_soft_reset_paged(phydev, YT8011_REG_SPACE_UTP);

	if (priv->chip_mode) {	/* sgmii */
		yt8011_soft_reset_paged(phydev, YT8011_REG_SPACE_SDS);
	}

	return 0;
}

static int yt8011_aneg_done(struct phy_device *phydev)
{
	int link_utp = 0;

	/* UTP */
	ytphy_write_ext(phydev, 0x9000, 0);
	link_utp = !!(__phy_read(phydev, REG_PHY_SPEC_STATUS) &
			(BIT(YTXXXX_LINK_STATUS_BIT)));

	return !!(link_utp);
}

static int yt8011_config_paged(struct phy_device *phydev, int page)
{
	int ret = 0, oldpage;

	oldpage = yt8011_select_page(phydev, page);
	if (oldpage < 0)
		goto err_restore_page;

	ret = __ytphy_write_ext(phydev, 0x1008, 0x2119);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x1092, 0x712);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x90bc, 0x7676);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x90b9, 0x620b);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x2001, 0x6418);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x1019, 0x3712);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x101a, 0x3713);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x2005, 0x810);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x2015, 0x1012);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x2013, 0xff06);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x3017, 0x4);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x3027, 0xffe8);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x3026, 0x1b58);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x301e, 0xb40);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x3019, 0xffd4);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x3014, 0x1115);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x301a, 0x7800);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x1000, 0x28);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x1053, 0xf);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x105e, 0xa46c);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x1088, 0x2b);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x1088, 0x2b);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x1088, 0xb);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x3008, 0x141);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x3009, 0x1918);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x9095, 0x1a1a);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x9096, 0x1a10);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x9097, 0x101a);
	if (ret < 0)
		goto err_restore_page;
	ret = __ytphy_write_ext(phydev, 0x9098, 0x01ff);
	if (ret < 0)
		goto err_restore_page;
err_restore_page:
	return yt8011_restore_page(phydev, oldpage, ret);
}

static s16 yt8011_rgmii_tx_delay(struct phy_device *phydev) {
    u16 mdio_data = ytphy_read_ext(phydev, 0x9001);
    mdio_data = mdio_data | (1 << 4);
	mdio_data = mdio_data | (1 << 5);
	mdio_data = mdio_data | (1 << 6);
	mdio_data = mdio_data | (1 << 7);
    ytphy_write_ext(phydev, 0x9001, mdio_data);
    return 0;
}

static s16 yt8011_rgmii_rx_delay(struct phy_device *phydev) {
    u16 mdio_data = ytphy_read_ext(phydev, 0x9001);
    mdio_data = mdio_data | (1 << 8);
	mdio_data = mdio_data | (1 << 3);
	mdio_data = mdio_data | (1 << 2);
    ytphy_write_ext(phydev, 0x9001, mdio_data);
    return 0;
}

static s16 yt8011_rgmii_delay(struct phy_device *phydev, u16 direc_delay_Speed) // 2024/11 added for FAE's request.
{
	// u16 mdio_data = 0;

	switch (direc_delay_Speed)
	{
		case RXC_delay_100T1: // Same as RXC_delay_1000T1
			printf("yt8011_rgmii_delay: RXC_delay_100T1 \n");
			yt8011_rgmii_rx_delay(phydev);
			break;

		case TXC_delay_100T1:
			printf("yt8011_rgmii_delay: TXC_delay_100T1  \n");
			yt8011_rgmii_tx_delay(phydev);
			break;

		case RXC_delay_1000T1: // Same as RXC_delay_100T1
			printf("yt8011_rgmii_delay: RXC_delay_1000T1 \n");
			yt8011_rgmii_rx_delay(phydev);
			break;

		case TXC_delay_1000T1:
			printf("yt8011_rgmii_delay: TXC_delay_1000T1 \n");
			yt8011_rgmii_tx_delay(phydev);
			break;

		default:
			break;
	}

	return SUCCESS;
}
__attribute__((unused))
static int yt8011_config_rgmii_dvddio_3v3_paged(struct phy_device *phydev,
						int page)
{
	int ret = 0, oldpage;

	oldpage = yt8011_select_page(phydev, page);
	if (oldpage < 0)
		goto err_restore_page;

	if (page == YT8011_REG_SPACE_SDS) {
		ret = __ytphy_write_ext(phydev, 0x0062, 0x0000);
		if (ret < 0)
			goto err_restore_page;
	} else if (page == YT8011_REG_SPACE_UTP) {
		ret = __ytphy_write_ext(phydev, 0x9031, 0xb200);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x903b, 0x0040);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x903e, 0x3b3b);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x903c, 0xf);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x903d, 0x1000);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9038, 0x0000);
		if (ret < 0)
			goto err_restore_page;
	}

err_restore_page:
	return yt8011_restore_page(phydev, oldpage, ret);
}

__attribute__((unused))
static int yt8011_config_rgmii_dvddio_2v5_paged(struct phy_device *phydev,
						int page)
{
	int ret = 0, oldpage;

	oldpage = yt8011_select_page(phydev, page);
	if (oldpage < 0)
		goto err_restore_page;

	if (page == YT8011_REG_SPACE_SDS) {
		ret = __ytphy_write_ext(phydev, 0x0062, 0x0000);
		if (ret < 0)
			goto err_restore_page;
	} else if (page == YT8011_REG_SPACE_UTP) {
		ret = __ytphy_write_ext(phydev, 0x9031, 0xb200);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9111, 0x5);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9114, 0x3939);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9112, 0xf);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9110, 0x0);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9113, 0x10);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x903d, 0x2);
		if (ret < 0)
			goto err_restore_page;
	}

err_restore_page:
	return yt8011_restore_page(phydev, oldpage, ret);
}

__attribute__((unused))
static int yt8011_config_rgmii_dvddio_1v8_paged(struct phy_device *phydev,
						int page)
{
	int ret = 0, oldpage;

	oldpage = yt8011_select_page(phydev, page);
	if (oldpage < 0)
		goto err_restore_page;

	if (page == YT8011_REG_SPACE_SDS) {
		ret = __ytphy_write_ext(phydev, 0x0062, 0x0000);
		if (ret < 0)
			goto err_restore_page;
	} else if (page == YT8011_REG_SPACE_UTP) {
		ret = __ytphy_write_ext(phydev, 0x9031, 0xb200);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9116, 0x6);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9119, 0x3939);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9117, 0xf);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9115, 0x0);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x9118, 0x20);
		if (ret < 0)
			goto err_restore_page;
		ret = __ytphy_write_ext(phydev, 0x903d, 0x3);
		if (ret < 0)
			goto err_restore_page;
	}

err_restore_page:
	return yt8011_restore_page(phydev, oldpage, ret);
}

/* #define YT801X_RGMII_DVDDIO_3V3 */
/* #define YT801X_RGMII_DVDDIO_2V5 */
/* #define YT801X_RGMII_DVDDIO_1V8 */
#define YT801X_RGMII_DVDDIO_1V8
static int yt8011_config_init(struct phy_device *phydev)
{
	struct yt8xxx_priv *priv = phydev->priv;
	int ret;

	phydev->autoneg = 0;

	ret = yt8011_config_paged(phydev, YT8011_REG_SPACE_UTP);
	if (ret < 0)
		return ret;
	if (!(priv->chip_mode)) {	/* rgmii config */
#if defined (YT801X_RGMII_DVDDIO_3V3)
		ret = yt8011_config_rgmii_dvddio_3v3_paged(phydev,
							   YT8011_REG_SPACE_SDS);
		if (ret < 0)
			return ret;
		ret = yt8011_config_rgmii_dvddio_3v3_paged(phydev,
							   YT8011_REG_SPACE_UTP);
		if (ret < 0)
			return ret;
#elif defined (YT801X_RGMII_DVDDIO_2V5)
		ret = yt8011_config_rgmii_dvddio_2v5_paged(phydev,
							   YT8011_REG_SPACE_SDS);
		if (ret < 0)
			return ret;
		ret = yt8011_config_rgmii_dvddio_2v5_paged(phydev,
							   YT8011_REG_SPACE_UTP);
		if (ret < 0)
			return ret;
#elif defined (YT801X_RGMII_DVDDIO_1V8)
		ret = yt8011_config_rgmii_dvddio_1v8_paged(phydev,
							   YT8011_REG_SPACE_SDS);
		if (ret < 0)
			return ret;
		ret = yt8011_config_rgmii_dvddio_1v8_paged(phydev,
							   YT8011_REG_SPACE_UTP);
		if (ret < 0)
			return ret;
#endif
	}

	if (phydev->phy_id == PHY_ID_YT8011) {
        yt8011_rgmii_delay(phydev, RXC_delay_1000T1);
        yt8011_rgmii_delay(phydev, TXC_delay_1000T1);
		phydev->speed = SPEED_1000;
		phydev->duplex = DUPLEX_FULL;
        yt8011_soft_reset(phydev);
    }
	else if (phydev->phy_id == PHY_ID_YT8010AN) {
        yt8011_rgmii_delay(phydev, RXC_delay_100T1);
        yt8011_rgmii_delay(phydev, TXC_delay_100T1);
		phydev->speed = SPEED_100;
		phydev->duplex = DUPLEX_FULL;
        __phy_write(phydev, MII_BMCR, 0xa100);
    }

	return 0;
}

static int ytxxxx_automotive_adjust_status(struct phy_device *phydev, int val)
{
	int speed_mode;
	int speed = -1;
	speed_mode = (val & YTXXXX_SPEED_MODE) >> YTXXXX_SPEED_MODE_BIT;
	switch (speed_mode) {
	case 1:
		speed = SPEED_100;
		break;
	case 2:
		speed = SPEED_1000;
		break;
	default:
		speed = -1;
		break;
	}

	phydev->speed = speed;
	phydev->duplex = DUPLEX_FULL;

	return 0;
}

static int yt8011_read_status_paged(struct phy_device *phydev, int *state,
				    int page)
{
	int ret = 0, oldpage;

	oldpage = yt8011_select_page(phydev, page);
	if (oldpage < 0)
		goto err_restore_page;

	ret = __phy_read(phydev, REG_PHY_SPEC_STATUS);
	if (ret < 0)
		goto err_restore_page;
	*state = ret;

err_restore_page:
	return yt8011_restore_page(phydev, oldpage, ret < 0 ? ret : 0);
}

static int yt8011_read_status(struct phy_device *phydev)
{
	int link_utp = 0;
	int val = 0;
	int link;
	int i = 0;

	yt8011_read_status_paged(phydev, &val, YT8011_REG_SPACE_UTP);
	while (!(val & (BIT(YTXXXX_LINK_STATUS_BIT)))) {
		if (i > 5000) {
			puts(" TIMEOUT !\n");
			phydev->link = 0;
			break;
		}

		if ((i++ % 1000) == 0)
			putc('.');
		udelay(1000);
		yt8011_read_status_paged(phydev, &val, YT8011_REG_SPACE_UTP);
	}
	link = val & (BIT(YTXXXX_LINK_STATUS_BIT));
	if (link) {
		link_utp = 1;
		ytxxxx_automotive_adjust_status(phydev, val);
	} else {
		link_utp = 0;
	}
	if (link_utp) {
		if (phydev->link == 0)
		phydev->link = 1;
        printf("%s, phy addr: %d, link up, media: UTP, mii reg 0x11 = 0x%x\n", __func__, phydev->addr, (unsigned int)val);
	} else {
		if (phydev->link == 1)
        printf("%s, phy addr: %d, link down\n", __func__, phydev->addr);
		phydev->link = 0;
	}

	return 0;
}

enum stat_access_type {
	PHY,
	SDS,
	MMD,
	COMMON,
};

struct yt_hw_stat {
	const char *string;
	enum stat_access_type access_type;
	u16 reg;
	u8 bits;
};
__attribute__((unused))
static struct yt_hw_stat yt8010_hw_stats[] = {
	{ "UTP ib valid(64B~1518B)", PHY, 0x40a3, 32 },
	{ "UTP ib valid(>1518B)", PHY, 0x40a5, 32 },
	{ "UTP ib valid(<64B)", PHY, 0x40a7, 32 },
	{ "UTP ib crc err(64B~1518B)", PHY, 0x40a9, 16 },
	{ "UTP ib crc err(>1518B)", PHY, 0x40aa, 16 },
	{ "UTP ib crc err(<64B)", PHY, 0x40ab, 16 },
	{ "UTP ib no sfd", PHY, 0x40ac, 16 },

	{ "UTP ob valid(64B~1518B)", PHY, 0x40ad, 32 },
	{ "UTP ob valid(>1518B)", PHY, 0x40af, 32 },
	{ "UTP ob valid(<64B)", PHY, 0x40b1, 32 },
	{ "UTP ob crc err(64B~1518B)", PHY, 0x40b3, 16 },
	{ "UTP ob crc err(>1518B)", PHY, 0x40b4, 16 },
	{ "UTP ob crc err(<64B)", PHY, 0x40b5, 16 },
	{ "UTP ob no sfd", PHY, 0x40b6, 16 },
};
__attribute__((unused))
static struct yt_hw_stat yt8011_hw_stats[] = {
	{ "UTP ib valid(64B~1518B)", PHY, 0x40a3, 32 },
	{ "UTP ib valid(>1518B)", PHY, 0x40a5, 32 },
	{ "UTP ib valid(<64B)", PHY, 0x40a7, 32 },
	{ "UTP ib crc err(64B~1518B)", PHY, 0x40a9, 16 },
	{ "UTP ib crc err(>1518B)", PHY, 0x40aa, 16 },
	{ "UTP ib crc err(<64B)", PHY, 0x40ab, 16 },
	{ "UTP ib no sfd", PHY, 0x40ac, 16 },

	{ "UTP ob valid(64B~1518B)", PHY, 0x40ad, 32 },
	{ "UTP ob valid(>1518B)", PHY, 0x40af, 32 },
	{ "UTP ob valid(<64B)", PHY, 0x40b1, 32 },
	{ "UTP ob crc err(64B~1518B)", PHY, 0x40b3, 16 },
	{ "UTP ob crc err(>1518B)", PHY, 0x40b4, 16 },
	{ "UTP ob crc err(<64B)", PHY, 0x40b5, 16 },
	{ "UTP ob no sfd", PHY, 0x40b6, 16 },

	{ "SERDES ib valid(64B~1518B)", SDS, 0x1a3, 32 },
	{ "SERDES ib valid(>1518B)", SDS, 0x1a5, 32 },
	{ "SERDES ib valid(<64B)", SDS, 0x1a7, 32 },
	{ "SERDES ib crc err(64B~1518B)", SDS, 0x1a9, 16 },
	{ "SERDES ib crc err(>1518B)", SDS, 0x1aa, 16 },
	{ "SERDES ib crc err(<64B)", SDS, 0x1ab, 16 },
	{ "SERDES ib no sfd", SDS, 0x1ac, 16 },

	{ "SERDES ob valid(64B~1518B)", SDS, 0x1ad, 32 },
	{ "SERDES ob valid(>1518B)", SDS, 0x1af, 32 },
	{ "SERDES ob valid(<64B)", SDS, 0x1b1, 32 },
	{ "SERDES ob crc err(64B~1518B)", SDS, 0x1b3, 16 },
	{ "SERDES ob crc err(>1518B)", SDS, 0x1b4, 16 },
	{ "SERDES ob crc err(<64B)", SDS, 0x1b5, 16 },
	{ "SERDES ob no sfd", SDS, 0x1b6, 16 },
};



static int __yt8011_write_page(struct phy_device *phydev, int page)
{
	int ret;

	ret = __ytphy_read_ext(phydev, YT801X_REG_SMI_MUX);
	if (ret < 0)
		return ret;

	if (page == YT8011_REG_SPACE_UTP)
		return __ytphy_write_ext(phydev, YT801X_REG_SMI_MUX,
					 ret & (~BIT(15)));
	else if (page == YT8011_REG_SPACE_SDS)
		return __ytphy_write_ext(phydev, YT801X_REG_SMI_MUX,
					 ret | BIT(15));
	return 0;
}

static int __yt8011_read_page(struct phy_device *phydev)
{
	int ret;
	
	ret = __ytphy_read_ext(phydev, YT801X_REG_SMI_MUX);
	if (ret < 0)
		return ret;

	if (ret & BIT(15))
		return YT8011_REG_SPACE_SDS;
	else
		return YT8011_REG_SPACE_UTP;
}

static int yt8011_save_page(struct phy_device *phydev)
{
	return __yt8011_read_page(phydev);
}

static int yt8011_select_page(struct phy_device *phydev, int page)
{
	int ret, oldpage;

	oldpage = ret = yt8011_save_page(phydev);
	if (ret < 0)
		return ret;

	if (oldpage != page) {
		ret = __yt8011_write_page(phydev, page);
		if (ret < 0)
			return ret;
	}

	return oldpage;
}

static int yt8011_restore_page(struct phy_device *phydev, int oldpage, int ret)
{
	int r;

	if (oldpage >= 0) {
		r = __yt8011_write_page(phydev, oldpage);

		/* Propagate the operation return code if the page write
		 * was successful.
		 */
		if (ret >= 0 && r < 0)
			ret = r;
	} else {
		/* Propagate the phy page selection error code */
		ret = oldpage;
	}

	/* mutex_unlock(&phydev->mdio.bus->mdio_lock); */
	//phy_unlock_mdio_bus(phydev);

	return ret;
}

static int yt_startup(struct phy_device *phydev)
{
	// int ret;

	/* Read the Status (2x to make sure link is right) */
	// ret = rtl9010a_update_link(phydev);
	// if (ret) {
	// 	return ret;
	// }
    yt8011_read_status(phydev);
    yt8011_aneg_done(phydev);
	/* Read the Status (2x to make sure link is right) */
	// return rtl9010a_parse_status(phydev);
    return 0;
}


/* Support for YT 8010AN PHYs*/
static struct phy_driver YT8010Ax_driver = {
	.name = "YT 8010Ax Automotive PHY",
	.uid = 0x4f51eb02,
	.mask = 0xffffff,
	.features = PHY_GBIT_FEATURES,
    .probe = &yt8011_probe,
	.config = &yt8011_config_init,
	.startup = &yt_startup,
	.shutdown = &genphy_shutdown,
};

/* Support for YT 8011AN  8011AS PHYs*/
static struct phy_driver YT8011Ax_driver = {
	.name = "YT 8011Ax Automotive PHY",
	.uid = PHY_ID_YT8011AS,
	.mask = 0xffffff,
	.features = PHY_GBIT_FEATURES,
    .probe = &yt8011_probe,
	.config = &yt8011_config_init,
	.startup = &yt_startup,
	.shutdown = &genphy_shutdown,
};

int phy_yt_init(void)
{
	phy_register(&YT8010Ax_driver);
	phy_register(&YT8011Ax_driver);
	return 0;
}