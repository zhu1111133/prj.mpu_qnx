// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2023 HORIZON Inc.
 *   Author: Qiang Wang <qiang.wang@horizon.ai>
 */

#include <stdlib.h>
#include <common.h>
#include <dm.h>
#include <dm/device_compat.h>
#include <linux/bitfield.h>
#include <linux/io.h>
#include <linux/iopoll.h>
#include <linux/sizes.h>
#include <linux/libfdt.h>
#include <linux/delay.h>
#include <dm/pinctrl.h>
#include <mmc.h>
#include <sdhci.h>
#include <reset.h>
#include <mach/hb_regmap.h>
#include "hobot_mmc_pinmux.h"
#ifdef CONFIG_MMC_SDHCI_HOBOT_PHY_SUPPORTS
#include "hobot-sdhci-phy.h"
#endif

/* HRS - Host Register Set (specific to Cadence) */
#define SDHCI_HOBOT_HRS04                       0x10        /* PHY access port */
#define   SDHCI_HOBOT_HRS04_ACK                 BIT(26)
#define   SDHCI_HOBOT_HRS04_RD                  BIT(25)
#define   SDHCI_HOBOT_HRS04_WR                  BIT(24)
#define   SDHCI_HOBOT_HRS04_RDATA               GENMASK(23, 16)
#define   SDHCI_HOBOT_HRS04_WDATA               GENMASK(15, 8)
#define   SDHCI_HOBOT_HRS04_ADDR                GENMASK(5, 0)

#define SDHCI_HOBOT_HRS06                       0x18        /* eMMC control */
#define   SDHCI_HOBOT_HRS06_TUNE_UP             BIT(15)
#define   SDHCI_HOBOT_HRS06_TUNE                GENMASK(13, 8)
#define   SDHCI_HOBOT_HRS06_MODE                GENMASK(2, 0)
#define   SDHCI_HOBOT_HRS06_MODE_SD             0x0
#define   SDHCI_HOBOT_HRS06_MODE_MMC_SDR        0x2
#define   SDHCI_HOBOT_HRS06_MODE_MMC_DDR        0x3
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS200      0x4
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS400      0x5
#define   SDHCI_HOBOT_HRS06_MODE_MMC_HS400ES    0x6
#define   SDHCI_HOBOT_HRS06_MODE_MMC_LEGACY     0x7

/* PHY */
#define SDHCI_HOBOT_PHY_DLY_SD_HS               0x00
#define SDHCI_HOBOT_PHY_DLY_SD_DEFAULT          0x01
#define SDHCI_HOBOT_PHY_DLY_UHS_SDR12           0x02
#define SDHCI_HOBOT_PHY_DLY_UHS_SDR25           0x03
#define SDHCI_HOBOT_PHY_DLY_UHS_SDR50           0x04
#define SDHCI_HOBOT_PHY_DLY_UHS_DDR50           0x05
#define SDHCI_HOBOT_PHY_DLY_EMMC_LEGACY         0x06
#define SDHCI_HOBOT_PHY_DLY_EMMC_SDR            0x07
#define SDHCI_HOBOT_PHY_DLY_EMMC_DDR            0x08
#define SDHCI_HOBOT_PHY_DLY_SDCLK               0x0b
#define SDHCI_HOBOT_PHY_DLY_HSMMC               0x0c
#define SDHCI_HOBOT_PHY_DLY_STROBE              0x0d

/* SRS - Slot Register Set (SDHCI-compatible) */
#define SDHCI_HOBOT_SRS_BASE                    0x200

struct sdhci_hobot_plat {
	void __iomem *hrs_addr;
	struct mmc mmc;
	struct mmc_config cfg;
	struct reset_ctl_bulk reset_bulk; //peripheral sys reset
	bool fast_tuning;
	int hs200_tuning_point;
};

struct sdhci_hobot_phy_cfg {
	const char *property;
	u8 addr;
};

static struct sdhci_hobot_phy_cfg sdhci_hobot_phy_cfgs[] = {
	{ "cdns,phy-input-delay-sd-highspeed", SDHCI_HOBOT_PHY_DLY_SD_HS, },
	{ "cdns,phy-input-delay-legacy", SDHCI_HOBOT_PHY_DLY_EMMC_LEGACY, },
	{ "cdns,phy-input-delay-sd-uhs-sdr12", SDHCI_HOBOT_PHY_DLY_UHS_SDR12, },
	{ "cdns,phy-input-delay-sd-uhs-sdr25", SDHCI_HOBOT_PHY_DLY_UHS_SDR25, },
	{ "cdns,phy-input-delay-sd-uhs-sdr50", SDHCI_HOBOT_PHY_DLY_UHS_SDR50, },
	{ "cdns,phy-input-delay-sd-uhs-ddr50", SDHCI_HOBOT_PHY_DLY_UHS_DDR50, },
	{ "cdns,phy-input-delay-mmc-highspeed", SDHCI_HOBOT_PHY_DLY_EMMC_SDR, },
	{ "cdns,phy-input-delay-mmc-ddr", SDHCI_HOBOT_PHY_DLY_EMMC_DDR, },
	{ "cdns,phy-dll-delay-sdclk", SDHCI_HOBOT_PHY_DLY_SDCLK, },
	{ "cdns,phy-dll-delay-sdclk-hsmmc", SDHCI_HOBOT_PHY_DLY_HSMMC, },
	{ "cdns,phy-dll-delay-strobe", SDHCI_HOBOT_PHY_DLY_STROBE, },
};

#define SDHCI_HOBOT_MAX_TUNING_LOOP	40

#ifndef CONFIG_TARGET_VIRT
#define REG_OFFSET_IN_BITS(reg) ((reg) << 3 & 0x18)

static inline u32 sdhci_hobot_readl(struct sdhci_host *host, int reg)
{
	u32 val = readl(host->ioaddr + reg);

	//pr_debug("%s: readl [0x%02x] 0x%08x\n", mmc_hostname(host->mmc), reg, val);
	return val;
}

static u16 sdhci_hobot_readw(struct sdhci_host *host, int reg)
{
	u32 val;
	u16 word;

	if ((reg == SDHCI_TRANSFER_MODE) && host->is_cmd_shadowed) {
		/* Get the saved transfer mode */
		val = host->shadow_cmd;
	} else if ((reg == SDHCI_BLOCK_SIZE || reg == SDHCI_BLOCK_COUNT) &&
		   host->is_blk_shadowed) {
		/* Get the saved block info */
		val = host->shadow_blk;
	} else {
		val = sdhci_hobot_readl(host, (reg & ~3));
	}
	word = val >> REG_OFFSET_IN_BITS(reg) & 0xffff;
	return word;
}

static u8 sdhci_hobot_readb(struct sdhci_host *host, int reg)
{
	u32 val = sdhci_hobot_readl(host, (reg & ~3));
	u8 byte = val >> REG_OFFSET_IN_BITS(reg) & 0xff;
	return byte;
}

static inline void sdhci_hobot_writel(struct sdhci_host *host, u32 val, int reg)
{
	//pr_debug("%s: writel [0x%02x] 0x%08x\n", mmc_hostname(host->mmc), reg, val);

	writel(val, host->ioaddr + reg);

	if (host->clock <= 400000) {
		/* Round up to micro-second four SD clock delay */
		if (host->clock)
			udelay((4 * 1000000 + host->clock - 1) / host->clock);
		else
			udelay(10);
	}
}

/*
 * The Cadence SD IP for horizon j5 has a bugette whereby it may lose the content of successive
 * writes to the same register that are within two SD-card clock cycles of
 * each other (a clock domain crossing problem). The data
 * register does not have this problem, which is just as well - otherwise we'd
 * have to nobble the DMA engine too.
 *
 * This wouldn't be a problem with the code except that we can only write the
 * controller with 32-bit writes.  So two different 16-bit registers are
 * written back to back creates the problem.
 *
 * In reality, this only happens when SDHCI_BLOCK_SIZE and SDHCI_BLOCK_COUNT
 * are written followed by SDHCI_TRANSFER_MODE and SDHCI_COMMAND.
 * The BLOCK_SIZE and BLOCK_COUNT are meaningless until a command issued so
 * the work around can be further optimized. We can keep shadow values of
 * BLOCK_SIZE, BLOCK_COUNT, and TRANSFER_MODE until a COMMAND is issued.
 * Then, write the BLOCK_SIZE+BLOCK_COUNT in a single 32-bit write followed
 * by the TRANSFER+COMMAND in another 32-bit write.
 */
static void sdhci_hobot_writew(struct sdhci_host *host, u16 val, int reg)
{
	/* struct sdhci_pltfm_host *pltfm_host = sdhci_priv(host); */
	u32 word_shift = REG_OFFSET_IN_BITS(reg);
	u32 mask = 0xffff << word_shift;
	u32 oldval, newval;

	if (reg == SDHCI_COMMAND) {
		/* Write the block now as we are issuing a command */
		if (host->is_blk_shadowed) {
			sdhci_hobot_writel(host, host->shadow_blk,
				SDHCI_BLOCK_SIZE);
			host->is_blk_shadowed = false;
		}
		oldval = host->shadow_cmd;
		host->is_cmd_shadowed = false;
	} else if ((reg == SDHCI_BLOCK_SIZE || reg == SDHCI_BLOCK_COUNT) &&
		   host->is_blk_shadowed) {
		/* Block size and count are stored in shadow reg */
		oldval = host->shadow_blk;
	} else {
		/* Read reg, all other registers are not shadowed */
		oldval = sdhci_hobot_readl(host, (reg & ~3));
	}
	newval = (oldval & ~mask) | (val << word_shift);

	if (reg == SDHCI_TRANSFER_MODE) {
		/* Save the transfer mode until the command is issued */
		host->shadow_cmd = newval;
		host->is_cmd_shadowed = true;
	} else if (reg == SDHCI_BLOCK_SIZE || reg == SDHCI_BLOCK_COUNT) {
		/* Save the block info until the command is issued */
		host->shadow_blk = newval;
		host->is_blk_shadowed = true;
	} else {
		/* Command or other regular 32-bit write */
		sdhci_hobot_writel(host, newval, reg & ~3);
	}
}

static void sdhci_hobot_writeb(struct sdhci_host *host, u8 val, int reg)
{
	u32 oldval = sdhci_hobot_readl(host, (reg & ~3));
	u32 byte_shift = REG_OFFSET_IN_BITS(reg);
	u32 mask = 0xff << byte_shift;
	u32 newval = (oldval & ~mask) | (val << byte_shift);

	sdhci_hobot_writel(host, newval, reg & ~3);
}
#endif

#if CONFIG_IS_ENABLED(TARGET_EVM)
static int sdhci_hobot_peripheral_reset(struct udevice *dev)
{
#ifndef CONFIG_MMC_SDHCI_HOBOT_DISABLE_PERI_RST
	int ret;
	struct sdhci_hobot_plat *plat = dev_get_plat(dev);


	ret = reset_get_bulk(dev, &plat->reset_bulk);
	if (ret) {
		return -ret;
	}
	ret = reset_assert_bulk(&plat->reset_bulk);
	if (ret) {
		return -ret;
	}
	udelay(5000);
	ret = reset_deassert_bulk(&plat->reset_bulk);
	if (ret) {
		return -ret;
	}
#endif

	return 0;
}
#endif

#if defined(CONFIG_SPL_BUILD) && defined(CONFIG_HOBOT_J6B)
static int sdhci_hobot_device_reset(void)
{
	u32 val = 0;

	val = readl(PERI_SD_DEVICE_RST);
	val &= ~(1 << PERI_SD_DEVICE_RST_BIT);
	writel(val, PERI_SD_DEVICE_RST);

	udelay(50);

	val = readl(PERI_SD_DEVICE_RST);
	val |= (1 << PERI_SD_DEVICE_RST_BIT);
	writel(val, PERI_SD_DEVICE_RST);

	udelay(1000);

	return 0;
}
#endif

static int sdhci_hobot_write_phy_reg(struct sdhci_hobot_plat *plat, u8 addr, u8 data)
{
	void __iomem *reg = plat->hrs_addr + SDHCI_HOBOT_HRS04;
	u32 tmp;
	int ret;

	tmp = FIELD_PREP(SDHCI_HOBOT_HRS04_WDATA, data) | FIELD_PREP(SDHCI_HOBOT_HRS04_ADDR, addr);
	writel(tmp, reg);

	tmp |= SDHCI_HOBOT_HRS04_WR;
	writel(tmp, reg);

	ret = readl_poll_timeout(reg, tmp, tmp & SDHCI_HOBOT_HRS04_ACK, 100);
	if (ret)
		return ret;

	tmp &= ~SDHCI_HOBOT_HRS04_WR;
	writel(tmp, reg);

	return 0;
}

static int sdhci_hobot_phy_init(struct sdhci_hobot_plat *plat, const void *fdt, int nodeoffset)
{
	const fdt32_t *prop;
	int ret, i;

	for (i = 0; i < ARRAY_SIZE(sdhci_hobot_phy_cfgs); i++) {
		prop = fdt_getprop(fdt, nodeoffset, sdhci_hobot_phy_cfgs[i].property, NULL);
		if (!prop)
			continue;

		ret = sdhci_hobot_write_phy_reg(plat, sdhci_hobot_phy_cfgs[i].addr, fdt32_to_cpu(*prop));
		if (ret)
			return ret;
	}

	return 0;
}

static void sdhci_hobot_fast_tuning_setup(struct sdhci_hobot_plat *plat, struct udevice *dev)
{

	plat->fast_tuning = dev_read_bool(dev, "hs200-fast-tuning");

	if (plat->fast_tuning)
		plat->hs200_tuning_point = dev_read_s32_default(dev, "hs200-tuning-point", -1);
	if (plat->hs200_tuning_point < 0)
		 plat->fast_tuning = false;
}

static s32 sdhci_hobot_enable_internal_clk(struct sdhci_host *host)
{
	u16 clk;
	int timeout;

	clk = sdhci_readw(host, SDHCI_CLOCK_CONTROL);
	if ((clk & (u16)SDHCI_CLOCK_INT_EN) != 0U)
		return 0;

	clk |= (u16)SDHCI_CLOCK_INT_EN;
	sdhci_writew(host, clk, SDHCI_CLOCK_CONTROL);

	/* Wait max 20 ms */
	timeout = 20;
	while (!(sdhci_readw(host, SDHCI_CLOCK_CONTROL) & (u16)SDHCI_CLOCK_INT_STABLE)) {
		if (timeout == 0) {
			printf("%s: Internal clock never stabilised.\n", __func__);
			return -ETIMEDOUT;
		}
		timeout--;
		udelay(1000);
	}
	udelay(10);

	return 0;
}

static void sdhci_hobot_set_control_reg(struct sdhci_host *host)
{
	debug("%s\n", __func__);

	struct mmc *mmc = host->mmc;
	struct sdhci_hobot_plat *plat = dev_get_plat(mmc->dev);
	unsigned int clock = mmc->clock;
	u32 mode, tmp;

	/*
	 * REVISIT:
	 * The mode should be decided by MMC_TIMING_* like Linux, but
	 * U-Boot does not support timing.  Use the clock frequency instead.
	 */
	if (clock <= 26000000) {
		mode = SDHCI_HOBOT_HRS06_MODE_MMC_LEGACY; /* use this for Legacy */
	} else if (clock <= 52000000) {
		if (mmc->ddr_mode)
			mode = SDHCI_HOBOT_HRS06_MODE_MMC_DDR;
		else
			mode = SDHCI_HOBOT_HRS06_MODE_MMC_SDR;
	} else {
		if (mmc->ddr_mode)
			mode = SDHCI_HOBOT_HRS06_MODE_MMC_HS400;
		else
			mode = SDHCI_HOBOT_HRS06_MODE_MMC_HS200;
	}

	tmp = readl(plat->hrs_addr + SDHCI_HOBOT_HRS06);
	tmp &= ~SDHCI_HOBOT_HRS06_MODE;
	tmp |= FIELD_PREP(SDHCI_HOBOT_HRS06_MODE, mode);
	writel(tmp, plat->hrs_addr + SDHCI_HOBOT_HRS06);
}

#ifdef MMC_SUPPORTS_TUNING
static int sdhci_hobot_set_tune_val(struct sdhci_hobot_plat *plat, unsigned int val)
{
	void __iomem *reg = plat->hrs_addr + SDHCI_HOBOT_HRS06;
	u32 tmp;

	if (WARN_ON(!FIELD_FIT(SDHCI_HOBOT_HRS06_TUNE, val)))
		return -EINVAL;

	tmp = readl(reg);
	tmp &= ~SDHCI_HOBOT_HRS06_TUNE;
	tmp |= FIELD_PREP(SDHCI_HOBOT_HRS06_TUNE, val);
	tmp |= SDHCI_HOBOT_HRS06_TUNE_UP;
	writel(tmp, reg);

	return 0;
}

static int sdhci_hobot_mmc_fast_tuning_test(struct udevice *dev)
{
	struct sdhci_hobot_plat *plat = dev_get_plat(dev);
	struct sdhci_host *host = dev_get_priv(dev);
	struct mmc *mmc = host->mmc;
	/* test golden value*/
	if (sdhci_hobot_set_tune_val(plat, plat->hs200_tuning_point) || mmc_send_tuning(mmc, MMC_CMD_SEND_TUNING_BLOCK_HS200, NULL))
		return -EIO;

	return 0;
}

static int sdhci_hobot_execute_tuning(struct mmc *mmc, u8 opcode)
{
	struct udevice *dev = mmc->dev;
	struct sdhci_hobot_plat *plat = dev_get_plat(dev);
	int cur_streak = 0;
	int max_streak = 0;
	int end_of_streak = 0;
	int i;

	debug("%s\n", __func__);
	/*
	 * This handler only implements the eMMC tuning that is specific to
	 * this controller.  The tuning for SD timing should be handled by the
	 * SDHCI core.
	 */
	if (!IS_MMC(mmc))
		return -ENOTSUPP;

	if (WARN_ON(opcode != MMC_CMD_SEND_TUNING_BLOCK_HS200))
		return -EINVAL;

	if (plat->fast_tuning) {
		/* the fast_tuning is ok */
		if (!sdhci_hobot_mmc_fast_tuning_test(dev))
			return 0;
	}

	for (i = 0; i < SDHCI_HOBOT_MAX_TUNING_LOOP; i++) {
		if (sdhci_hobot_set_tune_val(plat, i) || mmc_send_tuning(mmc, (u32)opcode, NULL)) { /* bad */
			cur_streak = 0;
		} else { /* good */
			cur_streak++;
			if (cur_streak > max_streak) {
				max_streak = cur_streak;
				end_of_streak = i;
			}
		}
	}

	if (!max_streak) {
		dev_err(dev, "no tuning point found\n");
		return -EIO;
	}

	return sdhci_hobot_set_tune_val(plat, end_of_streak - max_streak / 2);
}
#endif

static int sdhci_hobot_execute_training(struct mmc *mmc)
{
#ifdef CONFIG_MMC_SDHCI_HOBOT_PHY_SUPPORTS
	int ret = 0;
	struct sdhci_hobot_phy this_phy;
	struct udevice *dev = mmc->dev;
	struct sdhci_hobot_plat *plat = dev_get_plat(dev);

	this_phy.hrs_addr = plat->hrs_addr;
	this_phy.mmc = mmc;
	ret = sdhci_hobot_phy_execute_training(&this_phy);

	return ret;
#else
	return 0;
#endif
}

static const struct sdhci_ops sdhci_hobot_ops = {
#ifndef CONFIG_TARGET_VIRT
	.read_l = sdhci_hobot_readl,
	.read_w = sdhci_hobot_readw,
	.read_b = sdhci_hobot_readb,
	.write_l = sdhci_hobot_writel,
	.write_w = sdhci_hobot_writew,
	.write_b = sdhci_hobot_writeb,
#endif
	.set_control_reg = sdhci_hobot_set_control_reg,
#ifdef MMC_SUPPORTS_TUNING
	.platform_execute_tuning = sdhci_hobot_execute_tuning,
#endif
	.platform_execute_training = sdhci_hobot_execute_training,
};


static int sdhci_hobot_bind(struct udevice *dev)
{

	struct sdhci_hobot_plat *plat = dev_get_plat(dev);

	return sdhci_bind(dev, &plat->mmc, &plat->cfg);
}

static int sdhci_hobot_unbind(struct udevice *dev)
{
	mmc_unbind(dev);

	return 0;
}


static void sdhci_hobot_pinmux_init(struct udevice *dev, const struct pinreg *pins, uint32_t npins, bool is_mux, bool is_conf)
{
    // Function and control
	// just feat for emmc
#ifndef CONFIG_MMC_SDHCI_HOBOT_DISABLE_POWERMODE_SET
#if defined(CONFIG_HOBOT_J6B)
	set_pinctrl_powermode_reg(POWER_MODE_MMC_1_V_8);
#else
	set_pinctrl_powermode_reg(POWER_MODE_1_V_8);
#endif
#endif
    for (int i = 0; i < npins; i++) {
        if (is_mux)
            set_pinctrl_func_reg(pins[i].func, pins[i].pmux_addr);
        if (is_conf)
            set_pinctrl_ctrl_reg(pins[i].st, pins[i].pu, pins[i].pd, pins[i].ie,
                pins[i].ds, pins[i].pconf_addr);
    }
#if 0
	pinctrl_select_state(dev, "default");
#endif
}

static int sdhci_hobot_probe(struct udevice *dev)
{
	DECLARE_GLOBAL_DATA_PTR;
	struct mmc_uclass_priv *upriv = dev_get_uclass_priv(dev);
	struct sdhci_hobot_plat *plat = dev_get_plat(dev);
	struct sdhci_host *host = dev_get_priv(dev);
	fdt_addr_t base;
	int ret;

	base = dev_read_addr(dev);
	if (base == FDT_ADDR_T_NONE)
		return -EINVAL;

	plat->hrs_addr = devm_ioremap(dev, base, SZ_1K);
	if (!plat->hrs_addr)
		return -ENOMEM;

	host->name = dev->name;
	host->ioaddr = plat->hrs_addr + SDHCI_HOBOT_SRS_BASE;
	host->ops = &sdhci_hobot_ops;
	host->quirks |= SDHCI_QUIRK_WAIT_SEND_CMD;
#if CONFIG_IS_ENABLED(TARGET_FPGA)
	host->max_clk = 12000000;
#else
	host->max_clk = 200000000;
#endif

	ret = mmc_of_parse(dev, &plat->cfg);
	if (ret)
		return ret;

#if CONFIG_IS_ENABLED(TARGET_EVM)
	ret = sdhci_hobot_peripheral_reset(dev);
	if (ret)
		return ret;
#endif

	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;
	if ((boot_flags_p->boardid_adc_ch0 == 0x07)          // for 1B-B0 [B1]
	   || (boot_flags_p->boardid_adc_ch0 == 0x05))       // for 2B-B  [B0]
	{
		sdhci_hobot_pinmux_init(dev, sdemmc_pins_DS_4, ARRAY_SIZE(sdemmc_pins_DS_4), true, true);
	}
	else if ((boot_flags_p->boardid_adc_ch0 == 0x17)     // for 1B-B  [B2]
			|| (boot_flags_p->boardid_adc_ch0 == 0x04)   // for 2B-B  [B1]
			|| (boot_flags_p->boardid_adc_ch0 == 0x14)   // for 2B-B  [B2]
			|| (boot_flags_p->boardid_adc_ch0 == 0xCC1)  // for 2B-B  [B2] Chery
			|| (boot_flags_p->boardid_adc_ch0 == 0xCC2)) // for 2B-B  [B2] Chery
	{
		sdhci_hobot_pinmux_init(dev, sdemmc_pins_DS_5, ARRAY_SIZE(sdemmc_pins_DS_5), true, true);
	}	
	else // for others
	{
		sdhci_hobot_pinmux_init(dev, sdemmc_pins_DS_5, ARRAY_SIZE(sdemmc_pins_DS_5), true, true);
	}

#if defined(CONFIG_SPL_BUILD) && defined(CONFIG_HOBOT_J6B)
	sdhci_hobot_device_reset();
#endif

	// enable sd internal clock
	ret = sdhci_hobot_enable_internal_clk(host);
	if (ret)
		return ret;

	(void)sdhci_hobot_fast_tuning_setup(plat, dev);
	ret = sdhci_hobot_phy_init(plat, gd->fdt_blob, dev_of_offset(dev));
	if (ret)
		return ret;

	host->mmc = &plat->mmc;
	host->mmc->dev = dev;

#if CONFIG_IS_ENABLED(TARGET_FPGA)
	// limit speed less than 3MHz for fpga
	ret = sdhci_setup_cfg(&plat->cfg, host, 12000000, 100000);
#else
	// limit speed less than 50MHz for bring up
#if CONFIG_IS_ENABLED(CONFIG_MMC_HS200_SUPPORT)
	ret = sdhci_setup_cfg(&plat->cfg, host, 200000000, 100000);  // up to 200M
#else
	ret = sdhci_setup_cfg(&plat->cfg, host, 200000000, 100000);  // up to 50M
#endif
#endif

	if (ret)
		return ret;

	upriv->mmc = &plat->mmc;
	host->mmc->priv = host;

//	printf("host->mmc->clock = %d\n", host->mmc->clock);

	return sdhci_probe(dev);
}

static const struct udevice_id sdhci_hobot_match[] = {
	{ .compatible = "hobot,sd4hc" },
	{ /* sentinel */ }
};

U_BOOT_DRIVER(sdhci_hobot) = {
	.name = "sdhci-hobot",
	.id = UCLASS_MMC,
	.of_match = sdhci_hobot_match,
	.bind = sdhci_hobot_bind,
	.unbind = sdhci_hobot_unbind,
	.probe = sdhci_hobot_probe,
	.priv_auto	= sizeof(struct sdhci_host),
	.plat_auto	= sizeof(struct sdhci_hobot_plat),
	.ops = &sdhci_ops,
};
