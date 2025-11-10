/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Horizon Robotics j6x PCIe controller driver
 *
 * Copyright 2023 Horizon Robotics, Inc.
 *
 */

#include <dm/read.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <asm/io.h>
#include <fs.h>
#include <malloc.h>
#include <env.h>
#include <pci.h>
#include <pci_ep.h>
#include <linux/log2.h>
#include <linux/bitops.h>
#include <asm-generic/io.h>
#include <dm/device_compat.h>
#include <fdt_support.h>
#include <command.h>
#include <linux/printk.h>
#include <linux/delay.h>
#include <pcie_hobot.h>
#include "hobot-pcie.h"
DECLARE_GLOBAL_DATA_PTR;

extern short pcie_fw_array[];

static inline void dbi_write_enable(struct hobot_pcie *hdev)
{
    u32 reg;
    u32 val;

    reg = MISC_CONTROL_1_OFF;
    val = dbi_readl(hdev, reg);
    val |= DBI_RO_WR_EN;
    dbi_writel(hdev, reg, val);
}

static inline void dbi_write_disable(struct hobot_pcie *hdev)
{
    u32 reg;
    u32 val;

    reg = MISC_CONTROL_1_OFF;
    val = dbi_readl(hdev, reg);
    val &= ~DBI_RO_WR_EN;
    dbi_writel(hdev, reg, val);
}

static int32_t outbound_space_init(struct hobot_pcie *hdev)
{
	hdev->outbound_phys = dev_read_addr_size_name(hdev->udev,
			hdev->is_rc? "config": "addr_space", &hdev->outbound_size);
	if (FDT_ADDR_T_NONE == hdev->outbound_phys) {
		pr_err("get outbound space failed !\n");
		return -ENOMEM;
	}

	hdev->outbound_base = map_physmem(hdev->outbound_phys, hdev->outbound_size, MAP_NOCACHE);
	if (NULL == hdev->outbound_base) {
		pr_err("map config failed !\n");
		return -ENOMEM;
	}
	hdev->num_ibws = HOBOT_PCIE_INBOUND_SIZE;
	hdev->num_obws = HOBOT_PCIE_OUTBOUND_SIZE;

	hdev->ob_window_map = calloc(BITS_TO_LONGS(hdev->num_obws), sizeof(*hdev->ob_window_map));
	if (NULL == hdev->ob_window_map) {
		dev_err(hdev->udev, "alloc ob window map failed .\n");
		unmap_physmem(hdev->outbound_base, MAP_NOCACHE);
		return -ENOMEM;
	}

	hdev->ob = calloc(hdev->num_obws, sizeof(struct outbound_info));
	if(NULL == hdev->ob) {
		dev_err(hdev->udev, "alloc ob info failed .\n");
		unmap_physmem(hdev->outbound_base, MAP_NOCACHE);
		free(hdev->ob_window_map);
		return -ENOMEM;
	}

	return 0;
}

static void outbound_space_release(struct hobot_pcie *hdev)
{
	free(hdev->ob);
	free(hdev->ob_window_map);
	unmap_physmem(hdev->outbound_base, MAP_NOCACHE);
}

static int32_t resource_init(struct hobot_pcie *hdev)
{
	int ret = 0;

	hdev->ctl_index = dev_read_u32_default(hdev->udev, "ctrl-index", 0);
	if (hdev->ctl_index < 0) {
		pr_err("read ctrl-index fail\n");
		return -EINVAL;
	}
	hdev->dbi_base = dev_remap_addr_name(hdev->udev, "dbi");
	if (IS_ERR(hdev->dbi_base)) {
		pr_err("init dbi_base failed !\n");
		return -ENOMEM;
	}
	hdev->dbi2_base = hdev->dbi_base + HOBOT_PCIE_DBI2_OFFSET;
	hdev->atu_base = hdev->dbi_base + DEFAULT_DBI_ATU_OFFSET;
	dev_info(hdev->udev, "dbi_base: %lx .\n", (unsigned long)hdev->dbi_base);

	hdev->apb_base = dev_remap_addr_name(hdev->udev, "apb");
	if (IS_ERR(hdev->apb_base)) {
		pr_err("init apb base failed !\n");
		ret = -ENOMEM;
		goto err_unmap_dbi;
	}
	dev_info(hdev->udev, "apb_base: %lx .\n", (unsigned long)hdev->apb_base);

	hdev->hsi_base = dev_remap_addr_name(hdev->udev, "hsi");
	if (IS_ERR(hdev->hsi_base)) {
		pr_err("init hsi base failed !\n");
		ret = -ENOMEM;
		goto err_unmap_apb;
	}
	dev_info(hdev->udev, "hsi_base: %lx .\n", (unsigned long)hdev->hsi_base);

	ret = outbound_space_init(hdev);
	if (ret < 0) {
		pr_err("outbound space init failed .\n");
		goto err_unmap_hsi;
	}

	if (0u == hdev->ctl_index) {
		hdev->apb_phy_base = dev_remap_addr_name(hdev->udev, "apb_phy");
		if (IS_ERR(hdev->apb_phy_base)) {
			pr_err("init apb phy base failed !\n");
			ret = -ENOMEM;
			goto err_unmap_outbound_space;
		}
		dev_info(hdev->udev, "apb_phy_base: %lx .\n", (unsigned long)hdev->apb_phy_base);
	}

	return 0;
err_unmap_outbound_space:
	outbound_space_release(hdev);
err_unmap_hsi:
	unmap_physmem(hdev->hsi_base, MAP_NOCACHE);
err_unmap_apb:
	unmap_physmem(hdev->apb_base, MAP_NOCACHE);
err_unmap_dbi:
	unmap_physmem(hdev->dbi_base, MAP_NOCACHE);
	return ret;
}

static void resource_release(struct hobot_pcie *hdev)
{
	unmap_physmem(hdev->apb_phy_base, MAP_NOCACHE);
	outbound_space_release(hdev);
	unmap_physmem(hdev->hsi_base, MAP_NOCACHE);
	unmap_physmem(hdev->apb_base, MAP_NOCACHE);
	unmap_physmem(hdev->dbi_base, MAP_NOCACHE);
}

static int32_t pcie_reset_all(struct hobot_pcie *hdev)
{
	uint32_t val = 0;

	val = hsi_readl(hdev, HSI_CFG);
	val &= HSI_PCIE_MASK;
	if ((HSI_PCIE_2X1 == val || HSI_PCIE_2X2 == val) && (0u == hdev->ctl_index)) {
		apb_phy_writel(hdev, PHY_SRC_SEL_REG, 0x50000u);  ///< for pcie1 set 4 links, 2 pcie and 2 eth
		val = hsi_readl(hdev, PCIE_PHY_SOFT_RESET_REG);
		val |= PCIE_PHY_SOFT_POWER_UP_RST;
		hsi_writel(hdev, PCIE_PHY_SOFT_RESET_REG, val);
		udelay(1000);
		val = hsi_readl(hdev, PCIE_PHY_SOFT_RESET_REG);
		val &= ~PCIE_PHY_SOFT_POWER_UP_RST;
		hsi_writel(hdev, PCIE_PHY_SOFT_RESET_REG, val);
	}

	///< for ep mode
	if ((0u == hdev->is_rc) && (0 == hdev->ctl_index)) {
		val = apb_phy_readl(hdev, PHY0_REG_CTRL_REG);
		val &= ~(PHY0_REF_USE_PAD); ///< refclk from pad
		apb_phy_writel(hdev, PHY0_REG_CTRL_REG, val);
	}

	val = hsi_readl(hdev, PCIE_NOC_TBU_RESET_REG);
	val |= (0xf << hdev->ctl_index * 8u);
	hsi_writel(hdev, PCIE_NOC_TBU_RESET_REG, val);
	udelay(1000);
	val = hsi_readl(hdev, PCIE_NOC_TBU_RESET_REG);
	val &= ~(0xf << (8 * hdev->ctl_index));
	hsi_writel(hdev, PCIE_NOC_TBU_RESET_REG, val);

	return 0;
}

static void pcie_mode_setup(struct hobot_pcie *hdev)
{
    u32 val;

    val = apb_readl(hdev, APB_CTL0);

    if (!hobot_pcie_is_rc(hdev)) {
        val |= DEV_TYPE_EP;
    } else {
        val |= DEV_TYPE_RC;
    }

    apb_writel(hdev, APB_CTL0, val);
}

static void link_set_max_speed(struct hobot_pcie *hdev)
{
	u32 cap, ctrl2, link_speed;
	struct udevice *dev = hdev->udev;
	u8 offset = hdev->cap.exp;

	hdev->link_gen = dev_read_u32_default(hdev->udev, "max-link-speed", 0);
	if (hdev->link_gen <= 0) {
		dev_warn(dev, "Using h/w default link speed\n");
		hdev->link_gen = 1;
	}

	dev_dbg(dev, "setup speed to gen%d\n", hdev->link_gen);

	switch (hdev->link_gen) {
	case 1:
		link_speed = PCI_EXP_LNKCTL2_TLS_2_5GT;
		break;
	case 2:
		link_speed = PCI_EXP_LNKCTL2_TLS_5_0GT;
		break;
	case 3:
		link_speed = PCI_EXP_LNKCTL2_TLS_8_0GT;
		break;
	default:
		link_speed = PCI_EXP_LNKCTL2_TLS_16_0GT;
	}

	ctrl2 = dbi_readl(hdev, offset + PCI_EXP_LNKCTL2);
	ctrl2 &= ~PCI_EXP_LNKCTL2_TLS;
	dbi_writel(hdev, offset + PCI_EXP_LNKCTL2, ctrl2 | link_speed);

	cap = dbi_readl(hdev, offset + PCI_EXP_LNKCAP);
	cap &= ~((u32)PCI_EXP_LNKCAP_SLS);
	dbi_writel(hdev, offset + PCI_EXP_LNKCAP, cap | link_speed);
}

static void link_set_lane(struct hobot_pcie *hdev)
{
	u32 val;
	struct udevice *dev = hdev->udev;

	hdev->num_lanes = dev_read_u32_default(hdev->udev, "num-lanes", 0);
	if (hdev->num_lanes <= 0) {
		dev_warn(dev, "Using h/w default number of lanes\n");
		hdev->num_lanes = 2;
	}

	dev_dbg(dev, "setup lane to x%d\n", hdev->num_lanes);

	val = dbi_readl(hdev, PORT_LINK_CTRL_OFF);
	val &= ~PORT_LINK_FAST_LINK_MODE;
	val |= PORT_LINK_DLL_LINK_EN;

	/* Set the number of lanes */
	val &= ~PORT_LINK_MODE_MASK;
	switch (hdev->num_lanes) {
	case 1:
		val |= PORT_LINK_MODE_1_LANES;
		break;
	case 2:
		val |= PORT_LINK_MODE_2_LANES;
		break;
	default:
		val |= PORT_LINK_MODE_4_LANES;
	}
	dbi_writel(hdev, PORT_LINK_CTRL_OFF, val);

	/* Set link width speed control register */
	val = dbi_readl(hdev, GEN2_CTRL_OFF);
	val &= ~LINK_WIDTH_MASK;
	switch (hdev->num_lanes) {
	case 1:
		val |= LINK_WIDTH_1_LANES;
		break;
	case 2:
		val |= LINK_WIDTH_2_LANES;
		break;
	default:
		val |= LINK_WIDTH_4_LANES;
	}
	dbi_writel(hdev, GEN2_CTRL_OFF, val);
}

static int32_t link_setup(struct hobot_pcie *hdev)
{
	link_set_max_speed(hdev);

	link_set_lane(hdev);

	return 0; //on HAPS
}

void ltssm_enable(struct hobot_pcie *hdev)
{
	u32 val;

	val = apb_readl(hdev, APB_CTL0);
	val |= APP_LTSSM_ENABLE;
	// val &= ~APP_HOLD_PHY_RST;
	apb_writel(hdev, APB_CTL0, val);
}

void ltssm_disable(struct hobot_pcie *hdev)
{
	u32 val;

	val = apb_readl(hdev, APB_CTL0);
	val &= ~APP_LTSSM_ENABLE; /* disable ltssm */
	//val |= APP_HOLD_PHY_RST; /* app hold phy rst reset */
	apb_writel(hdev, APB_CTL0, val);
}

void hobot_pcie_block_cfg_request(struct hobot_pcie *hdev)
{
    u32 val;

    val = apb_readl(hdev, APB_READINESS_CFG);
    val |= APB_APP_REQ_RETRY_EN;
    apb_writel(hdev, APB_READINESS_CFG, val);
}

void hobot_pcie_unblock_cfg_request(struct hobot_pcie *hdev)
{
    u32 val;

    val = apb_readl(hdev, APB_READINESS_CFG);
    val &= ~APB_APP_REQ_RETRY_EN;
    apb_writel(hdev, APB_READINESS_CFG, val);
}

int32_t hobot_pcie_is_link_up(struct hobot_pcie *hdev)
{
	u32 val;

	val = apb_readl(hdev, APB_DBG0);
	if (((val & SMLH_LINK_UP) != 0u) &&
			((val & RDLH_LINK_UP) != 0u)) {
		return 1;
	}

	return 0;
}

static int pcie_refclk_internal_mode_set(void *phy_base, bool use_internal)
{
	u32 val = 0;

	val = readl(phy_base + 0x0);
	if (use_internal) {
		val &= ~(0x1 << 16);
	} else {
		val |= (0x1 << 16);
	}
	writel(val, phy_base + 0x0);

	return 0;
}

static int pcie_refclk_cc_mode_set(void *phy_base)
{
#ifdef CONFIG_HOBOT_J6E
	u32 val = 0;

	pcie_refclk_internal_mode_set(phy_base, false);

	writel(0x7bdef, phy_base + 0xbc);
	writel(0xaaaa0000, phy_base + 0xcc);
	writel(0x550000, phy_base + 0x68);
	writel(0xf000, phy_base + 0x6c);
	writel(0xf6db5500, phy_base + 0x28);

	val = readl(phy_base + 0x0);
	val |= (0x1 << 4);
	writel(val, phy_base + 0x0);

#endif
	return 0;
}

static int pcie_refclk_sris_mode_set(void *phy_base, u32 apb_addr)
{
	u32 val = 0;
	void __iomem *apb_base = NULL;

	apb_base = map_physmem(apb_addr, 0x1000, MAP_NOCACHE);
	if (IS_ERR(apb_base)) {
		pr_err("map pcie phy: %x failed .\n", apb_addr);
		return -ENOMEM;
	}

#ifdef CONFIG_HOBOT_J6E
	pcie_refclk_internal_mode_set(phy_base, false);
#elif defined(CONFIG_HOBOT_J6P)
	val = readl(phy_base + 0x0);
	val &= ~(0x1u << 29);
	val |= (0x1u << 28);
	writel(val, phy_base + 0x0);
#endif

	writel(0x1, apb_base + 0xe4);
	val = readl(phy_base + 0x10);
	val |= (0x1 << 5) | (0x1 << 17);
	writel(val, phy_base + 0x10);

	unmap_physmem(apb_base, MAP_NOCACHE);
	return 0;
}

static int pcie_refclk_srns_mode_set(void *phy_base)
{
#ifdef CONFIG_HOBOT_J6P
	u32 val = 0;

	val = readl(phy_base + 0x0);
	val &= ~(0x1u << 29);
	val &= ~(0x1u << 28);
	writel(val, phy_base + 0x0);
#endif
	return 0;
}

int pcie_refclk_mode_set(int refclk_mode, int hsi_mode)
{
	int ret = 0;
	void __iomem *phy_base = NULL;

	pr_info("set pcie phy refclk mode %d\n", refclk_mode);

	phy_base = map_physmem(PCIE_APB_PHY_BASE, 0x1000, MAP_NOCACHE);
	if (IS_ERR(phy_base)) {
		pr_err("map pcie phy: %x failed .\n", PCIE_APB_PHY_BASE);
		return -ENOMEM;
	}

	switch (refclk_mode) {
	case 0:
		ret = pcie_refclk_internal_mode_set(phy_base, true);
		break;
	case 1:
		ret = pcie_refclk_cc_mode_set(phy_base);
		break;
	case 2:
		ret = pcie_refclk_srns_mode_set(phy_base);
		break;
	case 3:
		ret = pcie_refclk_sris_mode_set(phy_base, PCIE0_APB_BASE);
		if (0x2 == hsi_mode || 0x8 == hsi_mode) {
			ret += pcie_refclk_sris_mode_set(phy_base, PCIE1_APB_BASE);
		}
		break;
	default:
		break;
	}

	unmap_physmem(phy_base, MAP_NOCACHE);
	return ret;
}

int pcie_bypass_sram_bootload_phy_fw(void)
{
	void *apb_phy_base = NULL;

	apb_phy_base = map_physmem(PCIE_APB_PHY_BASE, 0x1000, MAP_NOCACHE);
	if (NULL == apb_phy_base) {
		pr_err("map hsisys base failed .\n");
		return -ENOMEM;
	}

	writel(PHY0_SRAM_BOOTLOAD_BYPASS, apb_phy_base + PHY0_SRAM_CTRL_REG);

	unmap_physmem(apb_phy_base, MAP_NOCACHE);
	return 0;
}

static int pcie_phy_fw_download(unsigned int pcie_phy_addr)
{
	void *pcie_phy_base = NULL;
	unsigned int pos = 0;

	pcie_phy_base = map_physmem(pcie_phy_addr, 0x20000, MAP_NOCACHE);
	if (NULL == pcie_phy_base) {
		pr_err("map pcie phy base failed .\n");
		return -ENOMEM;
	}

	while (pos < (PCIE_PHY0_SRAM_ADDR_END - PCIE_PHY0_SRAM_ADDR_START + 1u) / 2u) {
		writew(pcie_fw_array[pos], pcie_phy_base + PCIE_PHY0_SRAM_ADDR_START + pos * 2u);
		pos++;
	}

	unmap_physmem(pcie_phy_base, MAP_NOCACHE);
	return 0;
}

int pcie_phy_fw_update(void)
{
	void *apb_phy_base = NULL;
	unsigned int val = 0, timeout = PCIE_PHY_FW_UPDATE_TIMEOUT;
	int ret = 0;

	apb_phy_base = map_physmem(PCIE_APB_PHY_BASE, 0x1000, MAP_NOCACHE);
	if (NULL == apb_phy_base) {
		pr_err("map hsisys base failed .\n");
		return -ENOMEM;
	}

	while (timeout--) {
		val = readl(apb_phy_base + PHY0_SRAM_CTRL_REG);
		if (0u != (val & PHY0_SRAM_INIT_DONE)) {
			break;
		}
		udelay(1000);
	}

	ret = pcie_phy_fw_download(PCIE_PHY0_BASE);
	if (ret < 0) {
		pr_err("pcie phy fw download failed .\n");
		unmap_physmem(apb_phy_base, MAP_NOCACHE);
		return ret;
	}

	writel(PHY0_SRAM_BOOTLOAD_BYPASS | PHY0_SRAM_EXT_LD_DONE, apb_phy_base + PHY0_SRAM_CTRL_REG);
	unmap_physmem(apb_phy_base, MAP_NOCACHE);
	return 0;
}

static void pcie_gen3_eq(struct hobot_pcie *hdev)
{
	struct udevice *dev = hdev->udev;
	u32 val =  0;

	dev_dbg(dev, "Configure Gen2+ N_FTS \n");
	val = dbi_readl(hdev, GEN2_CTRL_OFF);
	val |= N_FTS(1);
	val |= PHY_TX_CHG_SWING;
	dbi_writel(hdev, GEN2_CTRL_OFF, val);

	val = dbi_readl(hdev, GEN3_RELATED_OFF);
	val |= GEN3_RXEQ_RGRDLESS_RXTS;
	dbi_writel(hdev, GEN3_RELATED_OFF, val);

	val = dbi_readl(hdev, GEN3_EQ_CTRL_OFF);
	val &= GEN3_EQ_DC_MODE;
	val &= GEN3_EQ_PRESET_ALL;
	val |= GEN3_EQ_PRESET;
	val |= GEN3_EQ_FOM_INC_INITIAL_EVAL;
	val &= ~GEN3_EQ_REQ_NUM_MASK;
	val |= GEN3_EQ_REQ_NUM_MAX;
	val |= GEN3_EQ_SUPT_FINITE_REQ;
	dbi_writel(hdev, GEN3_EQ_CTRL_OFF, val);

	val = dbi_readl(hdev, GEN3_EQ_FB_MODE_DIR_CHANGE_OFF);
	val &= ~GEN3_EQ_FMDC_T_MIN_PHASE23;
	val |= GEN3_EQ_FMDC_T_MIN_PHASE23_10MS;
	val &= ~GEN3_EQ_FMDC_N_EVAL;
	val |= GEN3_EQ_FMDC_N_EVAL_3;
	val &= ~GEN3_EQ_FMDC_MAX_PRE_CUSROR_DELTA;
	val |= GEN3_EQ_FMDC_MAX_PRE_CUSROR_DELTA_1;
	val &= ~GEN3_EQ_FMDC_MAX_POST_CUSROR_DELTA;
	val |= GEN3_EQ_FMDC_MAX_POST_CUSROR_DELTA_1;
	dbi_writel(hdev, GEN3_EQ_FB_MODE_DIR_CHANGE_OFF, val);
}

static int32_t establish_link(struct hobot_pcie *hdev)
{
	unsigned long timeout = 1;
	struct udevice *dev = hdev->udev;

	dev_dbg(dev, "establish link\n");

	/* config link, lane */
	if (link_setup(hdev) !=0) {
		return -1;
	}
	pcie_gen3_eq(hdev);
	dbi_writel(hdev, hdev->cap.pl16ecs + 0x20u, 0x88888888u); ///< for gen4 eq

	ltssm_enable(hdev);

	/* wait link up */
	while (timeout < 100) {
		if (hobot_pcie_is_link_up(hdev) != 0) {
			dev_notice(dev, "link up!\n");
			return 0;
		}
		mdelay(1);
		timeout++;
	}
	dev_info(dev, "link up failed!\n");

	return -1;
}

uint32_t hobot_pcie_func_offset(u8 func_no)
{
	if (func_no != 0) {
		return DBI_FUNC_OFFSET(func_no);
	}

	return 0;
}

static u8 find_next_cap(struct hobot_pcie *hdev, u8 func_no, u8 cap_ptr, u8 cap)
{
	u8 cap_id, next_cap_ptr;
	u16 reg;

	if (!cap_ptr)
		return 0;

	reg = dbi_readw(hdev, hobot_pcie_func_offset(func_no) + cap_ptr);
	cap_id = (reg & 0x00ff);

	if (cap_id > PCI_CAP_ID_MAX)
		return 0;

	if (cap_id == cap)
		return cap_ptr;

	next_cap_ptr = (reg & 0xff00) >> 8;
	return find_next_cap(hdev, func_no, next_cap_ptr, cap);
}

static u8 find_capability(struct hobot_pcie *hdev, u8 func_no, u8 cap)
{
	u8 next_cap_ptr;
	u16 reg;

	reg = dbi_readw(hdev, hobot_pcie_func_offset(func_no) + PCI_CAPABILITY_LIST);
	next_cap_ptr = (reg & 0x00ff);

	return find_next_cap(hdev, func_no, next_cap_ptr, cap);
}

static u16 find_ext_capability(struct hobot_pcie *hdev, u8 func_no, u8 cap)
{
	u32 header;
	int32_t ttl;
	int32_t pos = PCI_CFG_SPACE_SIZE;

	/* minimum 8 bytes per capability */
	ttl = (PCI_CFG_SPACE_EXP_SIZE - PCI_CFG_SPACE_SIZE) / 8;

	header = dbi_readl(hdev, hobot_pcie_func_offset(func_no) + pos);
	/*
	 * If we have no capabilities, this is indicated by cap ID,
	 * cap version and next pointer all being 0.
	 */
	if (header == 0)
		return 0;

	while (ttl-- > 0) {
		if (PCI_EXT_CAP_ID(header) == cap)
			return pos;

		pos = PCI_EXT_CAP_NEXT(header);
		if (pos < PCI_CFG_SPACE_SIZE)
			break;

		header = dbi_readl(hdev, hobot_pcie_func_offset(func_no) + pos);
	}

	return 0;
}

static int32_t capability_offset_init(struct hobot_pcie *hdev)
{
	hdev->cap.pm = find_capability(hdev, 0, PCI_CAP_ID_PM);
	hdev->cap.msi = find_capability(hdev, 0, PCI_CAP_ID_MSI);
	hdev->cap.exp = find_capability(hdev, 0, PCI_CAP_ID_EXP);
	hdev->cap.msix = find_capability(hdev, 0, PCI_CAP_ID_MSIX);
	hdev->cap.aer = find_ext_capability(hdev, 0, PCI_EXT_CAP_ID_ERR);
	hdev->cap.vc = find_ext_capability(hdev, 0, PCI_EXT_CAP_ID_VC);
	hdev->cap.sriov = find_ext_capability(hdev, 0, PCI_EXT_CAP_ID_SRIOV);
	hdev->cap.rebar = find_ext_capability(hdev, 0, PCI_EXT_CAP_ID_REBAR);
	hdev->cap.vfrebar = find_ext_capability(hdev, 0, 0x24);
	hdev->cap.pl16ecs = find_ext_capability(hdev, 0, 0x26);
	dev_dbg(hdev->udev, "PF caps: pm %x, msi %x, exp %x, msix %x, aer %x, vc %x, sriov %x, "
			"rebar %x, vfrebar %x, pl16ecs %x\n",
			hdev->cap.pm, hdev->cap.msi, hdev->cap.exp, hdev->cap.msix,
			hdev->cap.aer, hdev->cap.vc, hdev->cap.sriov, hdev->cap.rebar,
			hdev->cap.vfrebar, hdev->cap.pl16ecs);
	return 0;
}

static int32_t bar_resize_config(struct hobot_pcie *hdev, u8 func_no, int32_t bar_id, int32_t bar_size)
{
	int32_t size;
	u32 val, reg;
	u32 cap;
	struct udevice *dev = hdev->udev;

	/* just set the PF & VF0 resize BAR cap */
	if (func_no == 0) {
		cap = hdev->cap.rebar + hobot_pcie_func_offset(0);
	} else if (func_no == 1) {
		cap = hdev->cap.vfrebar + hobot_pcie_func_offset(0);
	} else {
		return 0;
	}

	switch (bar_id) {
	case 1:
		reg = cap + REBAR_CTRL_REG(0);
		break;
	case 2:
		reg = cap + REBAR_CTRL_REG(1);
		break;
	case 4:
		reg = cap + REBAR_CTRL_REG(2);
		break;
	default:
		dev_err(dev, "un-support BAR%d\n", bar_id);
		return -1;
	}

	size = ilog2(bar_size) - 20;
	if (size < 0) {
		dev_err(dev, "invalid bar size: %x\n", bar_size);
		return -1;
	}
	val = dbi_readl(hdev, reg);
	val &= ~(0x3fu << 8);
	val |= (size << 8);
	dbi_writel(hdev, reg, val);
	dbi_writel(hdev, reg - 0x4, 0x1 << (size + 4));

	return 0;
}

static int32_t get_bar_atu_index(u8 func_no, int32_t bar_id)
{
	return func_no * PCI_STD_NUM_BARS + bar_id;
}


static u32 readl_ob_unroll(struct hobot_pcie *hdev, u32 index, u32 reg)
{
    u32 offset = PCIE_GET_ATU_OUTB_UNR_REG_OFFSET(index);

    return atu_readl(hdev, offset + reg);
}

static void writel_ob_unroll(struct hobot_pcie *hdev, u32 index, u32 reg,
                     u32 val)
{
    u32 offset = PCIE_GET_ATU_OUTB_UNR_REG_OFFSET(index);

    atu_writel(hdev, offset + reg, val);
}

static u32 readl_ib_unroll(struct hobot_pcie *hdev, u32 index, u32 reg)
{
    u32 offset = PCIE_GET_ATU_INB_UNR_REG_OFFSET(index);

    return atu_readl(hdev, offset + reg);
}

static void writel_ib_unroll(struct hobot_pcie *hdev, u32 index, u32 reg, u32 val)
{
    u32 offset = PCIE_GET_ATU_INB_UNR_REG_OFFSET(index);

    atu_writel(hdev, offset + reg, val);
}

void hobot_pcie_disable_atu(struct hobot_pcie *hdev, int32_t index, int32_t is_ob)
{
	int32_t region = PCIE_ATU_REGION_INBOUND;

	if (is_ob) {
		region = PCIE_ATU_REGION_OUTBOUND;
	}

	dbi_writel(hdev, PCIE_ATU_VIEWPORT, region | index);
	dbi_writel(hdev, PCIE_ATU_CR2, ~(u32)PCIE_ATU_ENABLE);
}

int32_t hobot_pcie_outbound_setup(struct hobot_pcie *hdev, int32_t index, u8 func_no,
							int32_t type, u64 local_phys, u64 target_phys, u64 size)
{
	u32 retries, val;
	u64 limit_addr;

	limit_addr = local_phys + size - 1;

	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_LOWER_BASE,
				 lower_32_bits(local_phys));
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_UPPER_BASE,
				 upper_32_bits(local_phys));
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_LOWER_LIMIT,
				 lower_32_bits(limit_addr));
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_UPPER_LIMIT,
				 upper_32_bits(limit_addr));
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_LOWER_TARGET,
				 lower_32_bits(target_phys));
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_UPPER_TARGET,
				 upper_32_bits(target_phys));
	val = type;
	val = upper_32_bits(size - 1) ?
		val | PCIE_ATU_INCREASE_REGION_SIZE : val;
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL1, val);
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL2,
				 PCIE_ATU_ENABLE);
	val = 0;
	if (func_no) {
		val = (0x1 << 31) | (func_no - 1);
	}
	writel_ob_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL3, val);
	/*
	 * Make sure ATU enable takes effect before any subsequent config
	 * and I/O accesses.
	 */
	for (retries = 0; retries < LINK_WAIT_MAX_IATU_RETRIES; retries++) {
		val = readl_ob_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL2);
		if (val & PCIE_ATU_ENABLE)
			return 0;

		mdelay(LINK_WAIT_IATU);
	}
	dev_err(hdev->udev, "Outbound iATU is not being enabled\n");

	return -1;
}

int32_t hobot_pci_map(struct hobot_pcie *hdev, u8 func_no, uint64_t *local_phys,
	   	uint64_t pci_phys, u32 size)
{
	int32_t ret;
	u32 index;

	if (0 == *local_phys) {
		if (hdev->ctl_index) {
			*local_phys = PCIE1_OATU_REGION0_BASE;
		} else {
			*local_phys = PCIE0_OATU_REGION0_BASE;
		}
	}

	index = find_first_zero_bit(hdev->ob_window_map, hdev->num_obws);
	if (index >= hdev->num_obws) {
		dev_err(hdev->udev, "No free outbound window\n");
		return -ENOMEM;
	}

	ret = hobot_pcie_outbound_setup(hdev, index, func_no, PCIE_ATU_TYPE_MEM, *local_phys, pci_phys, size);
	if (ret < 0) {
		dev_err(hdev->udev, "hobot outbound setup failed\n");
		return -ENOMEM;
	}

	generic_set_bit(index, hdev->ob_window_map);
	hdev->ob[index].local_phys = *local_phys;
	hdev->ob[index].pci_phys = pci_phys;
	hdev->ob[index].size = size;
	return 0;
}

int32_t hobot_pci_unmap(struct hobot_pcie *hdev, uint64_t local_phys)
{
	u32 index;

	if (!local_phys) {
		if (hdev->ctl_index) {
			local_phys = PCIE1_OATU_REGION0_BASE;
		} else {
			local_phys = PCIE0_OATU_REGION0_BASE;
		}
	}

	for (index = 0; index < hdev->num_obws; index++) {
		if (hdev->ob[index].local_phys == local_phys) {
			generic_clear_bit(index, hdev->ob_window_map);

			hdev->ob[index].local_phys = 0;
			hdev->ob[index].pci_phys = 0;
			hdev->ob[index].size = 0;
			return index;
		}
	}

	return -EINVAL;
}


int32_t hobot_pcie_inbound_setup(struct hobot_pcie *hdev, u8 func_no,
					   int32_t index, int32_t bar_id, u64 local_phys)
{
	u32 retries, val;

	writel_ib_unroll(hdev, index, PCIE_ATU_UNR_LOWER_TARGET,
				 	lower_32_bits(local_phys));
	writel_ib_unroll(hdev, index, PCIE_ATU_UNR_UPPER_TARGET,
				 	upper_32_bits(local_phys));

	writel_ib_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL1, PCIE_ATU_TYPE_MEM);

	val = PCIE_ATU_FUNC_NUM_MATCH_EN;
	val |= PCIE_ATU_ENABLE;
	val |= PCIE_ATU_BAR_MODE_ENABLE;
	val |= bar_id << 8;
	if (func_no != 0) {
		val |= PCIE_ATU_VF_MATCH_EN;
		writel_ib_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL3, (func_no - 1));
	}
	writel_ib_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL2, val);

	/*
	 * Make sure ATU enable takes effect before any subsequent config
	 * and I/O accesses.
	 */
	for (retries = 0; retries < LINK_WAIT_MAX_IATU_RETRIES; retries++) {
		val = readl_ib_unroll(hdev, index, PCIE_ATU_UNR_REGION_CTRL2);
		if (val & PCIE_ATU_ENABLE)
			return 0;

		mdelay(LINK_WAIT_IATU);
	}
	dev_err(hdev->udev, "Inbound iATU is not being enabled\n");

	return -1;
}

void hobot_pcie_bar_disabled(struct hobot_pcie *hdev, u8 func_no, int bar_no)
{
	u32 func_offset;
	u32 reg;

	func_offset = hobot_pcie_func_offset(func_no);

	reg = PCI_BASE_ADDRESS_0 + (4 * bar_no) + func_offset;
	dbi2_writel(hdev, reg, 0);
}

int32_t hobot_pcie_bar_setup(struct hobot_pcie *hdev, u8 func_no, struct pci_bar *bar)
{
	int32_t ret;
	int32_t atu_index;
	u32 func_offset;
	u32 reg;
	struct udevice *dev = hdev->udev;

	//TODO(yuqiang): DE will remove it
	if (bar->barno == BAR_0) {
		return 0;
	}

	func_offset = hobot_pcie_func_offset(func_no);

	atu_index = get_bar_atu_index(func_no, bar->barno);
	dev_dbg(dev, "fun[%d] BAR%d use inbound[%d]\n", func_no, bar->barno, atu_index);

	hobot_pcie_disable_atu(hdev, atu_index, 0);

	ret = hobot_pcie_inbound_setup(hdev, func_no, atu_index, bar->barno, bar->phys_addr);
	if (ret < 0) {
		dev_err(dev, "inbound setup fail\n");
		return -1;
	}

	reg = PCI_BASE_ADDRESS_0 + (4 * bar->barno) + func_offset;
	dbi2_writel(hdev, reg, lower_32_bits(bar->size - 1));
	dbi_writel(hdev, reg, bar->flags);
	if (bar->flags & PCI_BASE_ADDRESS_MEM_TYPE_64) {
		dbi2_writel(hdev, reg + 4, upper_32_bits(bar->size - 1));
		dbi_writel(hdev, reg + 4, 0);
	}

	return bar_resize_config(hdev, func_no, bar->barno, bar->size);
}



static int pcie_load_dtb(void)
{
	char *dtb_load, *dtb_addr, *bootdev, *bootdevnum, *bootintf, *img_dtb;
	char dev_part_str[16];
	loff_t len_read;
	ulong addr;

	dtb_load = env_get("pcie_dtb_load_status"); ///< maybe load from 'run tftpboot_dtb'
	if (NULL == dtb_load || NULL == strstr(dtb_load, "true")) {
		return 0;
	}

	if (run_command("run ab_select_cmd;part number ${bootintf} ${bootdev} boot_${bootslot} bootdevnum;", 0)) {
		printf("prepare env failed !\n");
		return 1;
	}

	bootintf = env_get("bootintf");
	bootdev = env_get("bootdev");
	bootdevnum = env_get("bootdevnum");
	dtb_addr = env_get("fdt_addr_r");
	img_dtb = env_get("img_dtb");
	if (NULL == bootintf || NULL == bootdev || NULL == bootdevnum ||
					NULL == dtb_addr || NULL == img_dtb) {
		printf("some env not set bootintf, bootdev bootdevnum fdt_addr_r \n");
		return 1;
	}
	snprintf(dev_part_str, 16, "%s:%s", bootdev, bootdevnum);

	if (fs_set_blk_dev(bootintf, dev_part_str, FS_TYPE_ANY)) {
		return 1;
	}

	addr = simple_strtoul(dtb_addr, NULL, 16);
	if (fs_read(img_dtb, addr, 0, 0, &len_read)) {
		return 1;
	}
	return 0;
}

static const void *old_fdt_blob = NULL;
static ofnode parent_node;
int hobot_fdt_init(struct hobot_pcie *hdev)
{
	struct fdt_header *blob = NULL;
	ofnode node;
	char path[128] = {0};
	int ret = 0;

	ret = pcie_load_dtb();
	if (ret) {
		return ret;
	}

	ret = snprintf(path, 128, "/soc/%s", hdev->udev->name);
	if (ret < 0) {
		printf("failed set path name \n");
		return -1;
	}
#ifdef FDT_LOAD_ADDR
	blob = (void *)FDT_LOAD_ADDR;
#else
	blob = (void *)hextoul(env_get("fdt_addr_r"), NULL);
#endif
	if (!fdt_valid(&blob)) {
		printf("invalid kernel dtb\n");
		return -1;
	}
	old_fdt_blob = gd->fdt_blob;
	gd->fdt_blob = blob;
	node = ofnode_path("/soc");
	parent_node = dev_ofnode(hdev->udev->parent);
	dev_set_ofnode(hdev->udev->parent, node);
	node = ofnode_path(path);
	hdev->old_node = dev_ofnode(hdev->udev);
	dev_set_ofnode(hdev->udev, node);
	return 0;
}

void hobot_fdt_deinit(struct hobot_pcie *hdev)
{
	dev_set_ofnode(hdev->udev, hdev->old_node);
	dev_set_ofnode(hdev->udev->parent, parent_node);
	gd->fdt_blob = old_fdt_blob;
	old_fdt_blob = NULL;
}

int32_t hobot_ctrl_init(struct hobot_pcie *hdev)
{
//reinit:
	pcie_reset_all(hdev); ///< del to fix bar access
	dbi_write_enable(hdev);
	pcie_mode_setup(hdev);
	capability_offset_init(hdev);

	hobot_pcie_block_cfg_request(hdev);
	if (establish_link(hdev)) {
//		return -1;
//		goto reinit;
	}

	return 0;
}

int32_t hobot_pcie_init(struct hobot_pcie *hdev, int32_t is_rc)
{
	int ret = 0;

	hdev->is_rc = is_rc;
	ret = resource_init(hdev);
	if (ret < 0) {
		pr_err("resource init failed .\n");
		return ret;
	}

	ret = hobot_ctrl_init(hdev);
	if (ret < 0) {
		pr_err("ctrl init failed .\n");
		return ret;
	}

	return 0;
}

void hobot_pcie_release(struct hobot_pcie *hdev)
{
	dbi_write_disable(hdev);
	resource_release(hdev);
}
