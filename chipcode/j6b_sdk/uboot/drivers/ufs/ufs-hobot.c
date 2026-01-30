/**
 * @file ufs-hobot.c
 *
 * @NO{S03E02C02}
 * @ASIL{B}
 */

#define DEBUG

#include <dm.h>
#include <reset.h>
#include <ufs.h>
#include <asm/io.h>
#include <asm/gpio.h>
#include <dm/device_compat.h>
#include <dm/device-internal.h>
#include <linux/compiler_attributes.h>
#include <linux/delay.h>
#include <hb_info.h>

#include "ufs-hobot-hsi.h"
#include "ufs-hobot.h"

static inline void usleep_range(unsigned long min, unsigned long max)
{
	udelay(min);
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief reset the UFS device via a GPIO
 *
 * @param[in] hba: host bus adapter
 *
 * @retval =0: success
 * @retval -EOPNOTSUPP: device does not support reset via GPIO
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_device_reset(struct ufs_hba *hba)
{
	int32_t ret = 0;
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);

#ifndef BRING_UP
	if (!host->device_reset)
		return -EOPNOTSUPP;
#endif

	pr_debug("%s start ...\n", __func__);

#ifdef BRING_UP
	//assert peri_ufs_resetn
	ret = readl(host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	ret &= ~BIT(30);
	writel(ret, host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	usleep_range(10, 15);

	//deassert
	ret = readl(host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	ret |= BIT(30);
	writel(ret, host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	usleep_range(10, 15);
#else
	/* The UFS device shall detect reset pulses of 1us, sleep for 10us to be on the safe side */
	ret = reset_assert(host->device_reset);
	if (ret) {
		dev_err(hba->dev, "ufs device assert failed, ret: %d\n", ret);
		return ret;
	}
	usleep_range(10, 15);

	ret = reset_deassert(host->device_reset);
	if (ret) {
		dev_err(hba->dev, "ufs device deassert failed, ret: %d\n", ret);
		return ret;
	}
	usleep_range(10, 15);
#endif

	return 0;
}

static int32_t ufs_hobot_sigip_device_reset(struct ufs_hba *hba)
{
	int32_t ret = 0;
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);

#ifndef BRING_UP
	if (!host->device_reset)
		return -EOPNOTSUPP;
#endif

	pr_debug("%s start ...\n", __func__);

#ifdef BRING_UP
	//assert peri_ufs_resetn
	ret = readl(host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	ret &= ~BIT(2);
	writel(ret, host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	usleep_range(10, 15);

	//deassert
	ret = readl(host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	ret |= BIT(2);
	writel(ret, host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	usleep_range(10, 15);
#else
	/* The UFS device shall detect reset pulses of 1us, sleep for 10us to be on the safe side */
	ret = reset_assert(host->device_reset);
	if (ret) {
		dev_err(hba->dev, "ufs device assert failed, ret: %d\n", ret);
		return ret;
	}
	usleep_range(10, 15);

	ret = reset_deassert(host->device_reset);
	if (ret) {
		dev_err(hba->dev, "ufs device deassert failed, ret: %d\n", ret);
		return ret;
	}
	usleep_range(10, 15);
#endif

	return 0;
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief get reset control
 *
 * @param[in] hba: host bus adapter
 * @param[in] str: reset control name
 * @param[out] rc: reset control pointer, NULL on failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifndef BRING_UP
static void ufs_hobot_reset_control_get(struct ufs_hba *hba, struct reset_ctl **rc, char *str)
{
	*rc = devm_reset_control_get(hba->dev, str);
	if (IS_ERR(*rc)) {
		dev_info(hba->dev, "Failed to get reset control %s: %ld\n", str, PTR_ERR(*rc));
		*rc = NULL;
	}
}
#endif

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief reset the host using the reset control
 *
 * @param[in] hba: host bus adapter
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_host_reset(struct ufs_hba *hba)
{
	int32_t ret = 0;
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);
#ifdef BRING_UP
	uint32_t val = 0;
#endif

	pr_debug("%s start ...\n", __func__);

#ifdef BRING_UP
	//config clk cgm_ufs_cfg_cfg and cgm_ufs_usb_host_cfg
	writel(BIT(15), host->sys_clk_base + 0x24);
	writel(BIT(15) | BIT(0), host->sys_clk_base + 0x70);
	//config clk cgm_ufs_en
	val = readl(host->sys_base + OFST_PERI_REG_CLOCK_GATE_EN1);
	val |= BIT(18);
	writel(val, host->sys_base + OFST_PERI_REG_CLOCK_GATE_EN1);

	//config axi axcache
	val = readl(host->sys_base + OFST_PERI_REG_CLOCK_GATE_EN0);
	val |= UFS_AXI_CACHE;
	writel(val, host->sys_base + OFST_PERI_REG_CLOCK_GATE_EN0);

	//assert ufs_soft_rst and ufs_axi_soft_rst
	val = readl(host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	val |= BIT(0) | BIT(1);
	writel(val, host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	//assert mphy
	val = readl(host->sys_base + OFST_PERI_REG_UART_CFG);
	val &= ~BIT(4);
	writel(val, host->sys_base + OFST_PERI_REG_UART_CFG);
	udelay(100);
	//deassert ufs_soft_rst and ufs_axi_soft_rst
	val = readl(host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	val &= ~(BIT(0) | BIT(1));
	writel(val, host->sys_base + OFST_PERI_REG_RESET_SOFT2);
	udelay(10);

	// show reg val
	pr_info("ufsreg: cgm_ufs_cfg_cfg: 0x%x:0x%x\n", 0x24U, readl(host->sys_clk_base + 0x24));
	pr_info("ufsreg: cgm_ufs_usb_host_cfg: 0x%x:0x%x\n", 0x70U, readl(host->sys_clk_base + 0x70));
	pr_info("ufsreg: cgm_ufs_en gate: 0x%x:0x%x\n", OFST_PERI_REG_CLOCK_GATE_EN1, readl(host->sys_base + OFST_PERI_REG_CLOCK_GATE_EN1));
	pr_info("ufsreg: axi axcache: 0x%x:0x%x\n", OFST_PERI_REG_CLOCK_GATE_EN0, readl(host->sys_base + OFST_PERI_REG_CLOCK_GATE_EN0));
	pr_info("ufsreg: ufs host reset: 0x%x:0x%x\n", OFST_PERI_REG_RESET_SOFT2, readl(host->sys_base + OFST_PERI_REG_RESET_SOFT2));
	pr_info("ufsreg: mphy reset: 0x%x:0x%x\n", OFST_PERI_REG_UART_CFG, readl(host->sys_base + OFST_PERI_REG_UART_CFG));

	return ret;
#else
	/* config axi axcache */
	ret = regmap_write_bits(host->sys_map, OFST_PERI_REG_CLOCK_GATE_EN0, UFS_AXI_CACHE, UFS_AXI_CACHE);
    if (ret)
        dev_err(hba->dev, "ufs regmap update 0x%x failed, mask: 0x%lx, value: 0x%lx, ret %d\n", OFST_PERI_REG_CLOCK_GATE_EN0, UFS_AXI_CACHE, UFS_AXI_CACHE, ret);

	ufs_hobot_reset_control_get(hba, &host->device_reset, "device_reset");
	ufs_hobot_reset_control_get(hba, &host->ufs_reset, "ufs_reset");
	ufs_hobot_reset_control_get(hba, &host->ufs_axi_reset, "ufs_axi_reset");
	ufs_hobot_reset_control_get(hba, &host->ufs_mphy_reset, "ufs_mphy_reset");

	ret = reset_assert(host->ufs_reset);
	ret += reset_assert(host->ufs_axi_reset);
	ret += reset_assert(host->ufs_mphy_reset);
	if (ret)
		dev_err(hba->dev, "ufs assert failed, ret: %d\n", ret);
	usleep_range(100, 110);

	ret = reset_deassert(host->ufs_reset);
	ret += reset_deassert(host->ufs_axi_reset);
	if (ret)
		dev_err(hba->dev, "ufs deassert failed, ret: %d\n", ret);
	usleep_range(5, 10);
#endif

	return 0;
}

static int32_t ufs_hobot_sigip_host_reset(struct ufs_hba *hba)
{
	int32_t ret = 0;
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);
#ifdef BRING_UP
	uint32_t val = 0;
#endif

	pr_debug("%s start ...\n", __func__);

#ifdef BRING_UP
	//assert ufs_soft_rst and ufs_axi_soft_rst
	val = readl(host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	val |= BIT(0) | BIT(1);
	writel(val, host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	//assert mphy
	val = readl(host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	val |= BIT(4);
	writel(val, host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	udelay(100);
	//deassert ufs_soft_rst and ufs_axi_soft_rst
	val = readl(host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	val &= ~(BIT(0) | BIT(1));
	writel(val, host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	udelay(10);

	//config axi axcache
	val = readl(host->ufs_wrap_base + SIGIP_OFST_HSI_REG_AXI_CACHE);
	val |= SIGIP_UFS_AXI_CACHE;
	writel(val, host->ufs_wrap_base + SIGIP_OFST_HSI_REG_AXI_CACHE);

	// show reg val
	pr_info("ufsreg: cgm_ufs_en gate: 0x%x:0x%x\n", SIGIP_OFST_HSI_REG_CLOCK_GATE_EN_UFS, readl(host->sys_clk_base + SIGIP_OFST_HSI_REG_CLOCK_GATE_EN_UFS));
	pr_info("ufsreg: axi axcache: 0x%x:0x%x\n", SIGIP_OFST_HSI_REG_AXI_CACHE, readl(host->ufs_wrap_base + SIGIP_OFST_HSI_REG_AXI_CACHE));
	pr_info("ufsreg: ufs host reset: 0x%x:0x%x\n", SIGIP_OFST_HSI_REG_RESET_SOFT, readl(host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT));

	return ret;
#else
	/* config axi axcache */
	ret = regmap_write_bits(host->sys_map, OFST_PERI_REG_CLOCK_GATE_EN0, UFS_AXI_CACHE, UFS_AXI_CACHE);
    if (ret)
        dev_err(hba->dev, "ufs regmap update 0x%x failed, mask: 0x%lx, value: 0x%lx, ret %d\n", OFST_PERI_REG_CLOCK_GATE_EN0, UFS_AXI_CACHE, UFS_AXI_CACHE, ret);

	ufs_hobot_reset_control_get(hba, &host->device_reset, "device_reset");
	ufs_hobot_reset_control_get(hba, &host->ufs_reset, "ufs_reset");
	ufs_hobot_reset_control_get(hba, &host->ufs_axi_reset, "ufs_axi_reset");
	ufs_hobot_reset_control_get(hba, &host->ufs_mphy_reset, "ufs_mphy_reset");

	ret = reset_assert(host->ufs_reset);
	ret += reset_assert(host->ufs_axi_reset);
	ret += reset_assert(host->ufs_mphy_reset);
	if (ret)
		dev_err(hba->dev, "ufs assert failed, ret: %d\n", ret);
	usleep_range(100, 110);

	ret = reset_deassert(host->ufs_reset);
	ret += reset_deassert(host->ufs_axi_reset);
	if (ret)
		dev_err(hba->dev, "ufs deassert failed, ret: %d\n", ret);
	usleep_range(5, 10);
#endif

	return 0;
}

static int32_t ufs_hobot_mphy_deassert(struct ufs_hobot_hsi *hsi)
{
	int32_t ret = 0;
	int32_t i = 10000;
	uint32_t val = 0;
	struct ufs_hobot_host *host = hsi->host;

	pr_debug("%s start ...\n", __func__);

#ifdef BRING_UP
	//deassert mphy
	val = readl(host->sys_base + OFST_PERI_REG_UART_CFG);
	val |= BIT(4);
	writel(val, host->sys_base + OFST_PERI_REG_UART_CFG);

	//wait for sram_init_done max 1s
	for (; i > 0; i--) {
		if (readl(host->sys_base + OFST_PERI_REG_UFS_SRAM_CTRL_STATUS) & BIT(2)) {
			// set ext_ld_done
			val = readl(host->sys_base + OFST_PERI_REG_UFS_SRAM_CTRL_STATUS);
			val |= BIT_UFSPHY_SRAM_EXT_LD_DONE;
			writel(val, host->sys_base + OFST_PERI_REG_UFS_SRAM_CTRL_STATUS);
			pr_info("ufsreg: UFS_SRAM_CTRL_STATUS: 0x%x:0x%x\n", OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, readl(host->sys_base + OFST_PERI_REG_UFS_SRAM_CTRL_STATUS));
			return 0;
		}

		udelay(100);
	}

	dev_err(host->hba->dev, "wait for sram_init_done failed, ret: %d\n", ret);
	return 0;
#else
	ret = reset_deassert(host->ufs_mphy_reset);
	if (ret) {
		dev_err(host->hba->dev, "mphy deassert failed, ret: %d\n", ret);
	}

	/* Wait for sram_init_done */
	for (; i > 0; i--) {
		ret = regmap_read(host->sys_map, OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, &val);
		if (ret) {
			dev_err(host->hba->dev, "ufs regmap read from 0x%x failed, ret %d\n", OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, ret);
			return ret;
		}
		if (val & BIT_UFSPHY_SRAM_INIT_DONE) {
			ret = regmap_write_bits(host->sys_map, OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, BIT_UFSPHY_SRAM_EXT_LD_DONE, BIT_UFSPHY_SRAM_EXT_LD_DONE);
			if (ret) {
				dev_err(host->hba->dev, "ufs regmap update 0x%x failed, mask: 0x%lx, value: 0x%lx, ret %d\n", OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, BIT_UFSPHY_SRAM_EXT_LD_DONE, BIT_UFSPHY_SRAM_EXT_LD_DONE, ret);
				return ret;
			}
			return 0;
		}
		usleep_range(100, 110);
	}

	return -1;
#endif
}

static int32_t ufs_hobot_sigip_mphy_deassert(struct ufs_hobot_hsi *hsi)
{
	int32_t ret = 0;
	int32_t i = 10000;
	uint32_t val = 0;
	struct ufs_hobot_host *host = hsi->host;

	pr_debug("%s start ...\n", __func__);

#ifdef BRING_UP
	//deassert mphy
	val = readl(host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);
	val &= ~BIT(4);
	writel(val, host->sys_base + SIGIP_OFST_HSI_REG_RESET_SOFT);

	//wait for sram_init_done max 1s
	for (; i > 0; i--) {
		if (readl(host->ufs_wrap_base + SIGIP_OFST_HSI_REG_UFS_SRAM_CTRL_STATUS) & SIGIP_BIT_UFSPHY_SRAM_INIT_DONE) {
			// set ext_ld_done
			val = readl(host->ufs_wrap_base + SIGIP_OFST_HSI_REG_UFS_SRAM_CTRL_STATUS);
			val |= SIGIP_BIT_UFSPHY_SRAM_EXT_LD_DONE;
			writel(val, host->ufs_wrap_base + SIGIP_OFST_HSI_REG_UFS_SRAM_CTRL_STATUS);
			pr_info("ufsreg: UFS_SRAM_CTRL_STATUS: 0x%x:0x%x\n", SIGIP_OFST_HSI_REG_UFS_SRAM_CTRL_STATUS, readl(host->ufs_wrap_base + SIGIP_OFST_HSI_REG_UFS_SRAM_CTRL_STATUS));
			return 0;
		}

		udelay(100);
	}

	dev_err(host->hba->dev, "wait for sram_init_done failed, ret: %d\n", ret);
	return 0;
#else
	ret = reset_deassert(host->ufs_mphy_reset);
	if (ret) {
		dev_err(host->hba->dev, "mphy deassert failed, ret: %d\n", ret);
	}

	/* Wait for sram_init_done */
	for (; i > 0; i--) {
		ret = regmap_read(host->sys_map, OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, &val);
		if (ret) {
			dev_err(host->hba->dev, "ufs regmap read from 0x%x failed, ret %d\n", OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, ret);
			return ret;
		}
		if (val & BIT_UFSPHY_SRAM_INIT_DONE) {
			ret = regmap_write_bits(host->sys_map, OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, BIT_UFSPHY_SRAM_EXT_LD_DONE, BIT_UFSPHY_SRAM_EXT_LD_DONE);
			if (ret) {
				dev_err(host->hba->dev, "ufs regmap update 0x%x failed, mask: 0x%lx, value: 0x%lx, ret %d\n", OFST_PERI_REG_UFS_SRAM_CTRL_STATUS, BIT_UFSPHY_SRAM_EXT_LD_DONE, BIT_UFSPHY_SRAM_EXT_LD_DONE, ret);
				return ret;
			}
			return 0;
		}
		usleep_range(100, 110);
	}

	return -1;
#endif
}

static int32_t ufs_hobot_get_mphy_calibration(struct ufs_hobot_host *host)
{
	struct ufs_mphy_calibration *mphy_calibration = &host->hsi.mphy_calibration;
	struct udevice *dev = host->hba->dev;
	uint32_t ufstrim_flag_reg_pa = 0;
	void __iomem *ufstrim_flag_reg_va = NULL;
	uint32_t ufstrim_flag = 0;
	uint32_t ufstrim_reg_pa = 0;
	void __iomem *ufstrim_reg_va = NULL;
	uint32_t ufstrim = 0;
	int32_t ret = 0;

	pr_debug("%s start ...\n", __func__);

	/* set default value */
	mphy_calibration->att0 = 0x80;
	mphy_calibration->att1 = 0x80;
	mphy_calibration->ctle0 = 0x80;
	mphy_calibration->ctle1 = 0x80;

	/* get mphy calibration from efuse */
	ret = ofnode_read_u32(dev->node_, "ufstrim_flag_reg_pa", &ufstrim_flag_reg_pa);
	if (ret != 0) {
		dev_info(dev, "ufstrim_flag_reg_pa empty, ret: %d\n", ret);
		return 0;
	}
	ret = ofnode_read_u32(dev->node_, "ufstrim_reg_pa", &ufstrim_reg_pa);
	if (ret != 0) {
		dev_info(dev, "ufstrim_reg_pa empty, ret: %d\n", ret);
		return 0;
	}

	ufstrim_flag_reg_va = (void __iomem *)(uint64_t)ufstrim_flag_reg_pa;
	ufstrim_reg_va = (void __iomem *)(uint64_t)ufstrim_reg_pa;
	ufstrim_flag = readl(ufstrim_flag_reg_va) & BIT(15);
	ufstrim = readl(ufstrim_reg_va);
	if (ufstrim_flag == 0) {
		dev_info(dev, "ufs trim value is empty, use default config\n");
		return 0;
	}

	printf("ufs mphy trim flag: 0x%x, trim value: 0x%x\n", ufstrim_flag, ufstrim);
	mphy_calibration->att0 = ufstrim & 0xff;
	mphy_calibration->att1 = (ufstrim >> 8) & 0xff;
	mphy_calibration->ctle0 = (ufstrim >> 16) & 0xff;
	mphy_calibration->ctle1 = (ufstrim >> 24) & 0xff;

	return 0;
}

static int32_t ufs_hobot_sigip_get_mphy_calibration(struct ufs_hobot_host *host)
{
	struct ufs_mphy_calibration *mphy_calibration = &host->hsi.mphy_calibration;
	struct udevice *dev = host->hba->dev;
	uint32_t ufstrim_reg_pa = 0;
	void __iomem *ufstrim_reg_va = NULL;
	uint32_t ufstrim = 0;
	int32_t ret = 0;

	pr_debug("%s start ...\n", __func__);

	/* set default value */
	mphy_calibration->att0 = 0x80;
	mphy_calibration->att1 = 0x80;
	mphy_calibration->ctle0 = 0x80;
	mphy_calibration->ctle1 = 0x80;

	/* get mphy calibration from efuse */
	ret = ofnode_read_u32(dev->node_, "ufstrim_reg_pa", &ufstrim_reg_pa);
	if (ret != 0) {
		dev_info(dev, "ufstrim_reg_pa empty, ret: %d\n", ret);
		return 0;
	}

	ufstrim_reg_va = (void __iomem *)(uint64_t)ufstrim_reg_pa;
	ufstrim = (readl(ufstrim_reg_va) & 0xffff0000);
	ufstrim |= (readl(ufstrim_reg_va + 4) & 0xffff);

	if (ufstrim == 0 || ufstrim == 0xffffffff) {
		dev_info(dev, "ufs trim value is empty, use default config\n");
		return 0;
	}

	printf("ufs mphy trim value: 0x%x\n", ufstrim);
	mphy_calibration->att0 = ufstrim & 0xff;
	mphy_calibration->att1 = (ufstrim >> 8) & 0xff;
	mphy_calibration->ctle0 = (ufstrim >> 16) & 0xff;
	mphy_calibration->ctle1 = (ufstrim >> 24) & 0xff;
	host->hsi.caps |= UFS_HOBOT_CAPS_RATEB;

	return 0;
}

__weak uint32_t hb_get_boardidinfo(void)
{
	return 0;
}

static int32_t ufs_hobot_get_mphy_tx_equalization(struct ufs_hobot_host *host)
{
	struct ufs_mphy_tx_equalization *mphy_tx_eq = &host->hsi.mphy_tx_eq;
	struct udevice *dev = host->hba->dev;
	int32_t ret = 0;
	uint32_t eq[3] = {0};
	uint32_t boardid = 0;
	int32_t len, count, i;
	uint32_t id, main, pre, post;
	const uint32_t *prop = NULL;

	pr_debug("%s start ...\n", __func__);

	/* set default value */
	mphy_tx_eq->flag = 0;

	/* get mphy tx eq from dts */
	boardid = hb_get_boardidinfo();
	prop = ofnode_get_property(dev->node_, "tx_eq_main_pre_post_array", &len);
	if (prop && len > 0 && (len % 4 == 0)) {
		count = len / (4 * sizeof(uint32_t));
		for (i = 0; i < count; i++) {
			id   = fdt32_to_cpu(prop[i * 4 + 0]);
			main = fdt32_to_cpu(prop[i * 4 + 1]);
			pre  = fdt32_to_cpu(prop[i * 4 + 2]);
			post = fdt32_to_cpu(prop[i * 4 + 3]);

			if (id == boardid) {
				mphy_tx_eq->flag = 1;
				mphy_tx_eq->main = main;
				mphy_tx_eq->pre  = pre;
				mphy_tx_eq->post = post;
				printf("ufs eq: id:0x%x main:%d pre:%d post:%d\n", id, mphy_tx_eq->main, mphy_tx_eq->pre, mphy_tx_eq->post);
				return 0;
			}
		}
	}

	ret = ofnode_read_u32_array(dev->node_, "tx_eq_main_pre_post_default", eq, ARRAY_SIZE(eq));
	if (ret == 0) {
		mphy_tx_eq->flag = 1;
		mphy_tx_eq->main = eq[0];
		mphy_tx_eq->pre  = eq[1];
		mphy_tx_eq->post = eq[2];
		printf("ufs eq: main:%d pre:%d post:%d\n", mphy_tx_eq->main, mphy_tx_eq->pre, mphy_tx_eq->post);
	}

	return 0;
}

static int32_t ufs_hobot_io_config(struct ufs_hobot_host *host)
{
	struct udevice *dev = host->hba->dev;
	int32_t ret = 0;
	uint32_t io_config[2] = {0};

	pr_debug("%s start ...\n", __func__);

	ret = ofnode_read_u32_array(dev->node_, "pinctrl-refclk-cfg-spl", io_config, ARRAY_SIZE(io_config));
	if (ret == 0 && io_config[0] != 0) {
		writel(io_config[1], (void *)(uint64_t)io_config[0]);
		printf("ufs io ref clk: value: 0x%x\n", io_config[1]);
	}

	return 0;
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief initialize the host clock
 *
 * @param[in] hba: host bus adapter
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_clk_init(struct ufs_hba *hba)
{
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);
	struct ufs_hobot_hsi *hsi = &host->hsi;
	int32_t ret = 0;

	if (hsi->hsiops->host_clk_init)
		ret = hsi->hsiops->host_clk_init(hsi);

	return ret;
}

static int32_t ufs_hobot_sigip_clk_init(struct ufs_hba *hba)
{
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);
	struct ufs_hobot_hsi *hsi = &host->hsi;
	int32_t ret = 0;

	if (hsi->hsiops->host_writel != NULL) {
		hsi->hsiops->host_writel(hsi, HSI_SIGIP_UFS_HCLKDIV_VALUE, HSI_REG_HCLK_DIVIDER);
		udelay(3000);
	}
	return ret;
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief called before and after Link startup
 *
 * @param[in] hba: host bus adapter
 * @param[in] status: distinguish front and back signs
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_link_startup_notify(
	struct ufs_hba *hba, enum ufs_notify_change_status status)
{
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);
	struct ufs_hobot_hsi *hsi = &host->hsi;
	int32_t ret = 0;

	pr_debug("%s start ...\n", __func__);

	switch (status) {
	case PRE_CHANGE:
		/* config host PA_TACTIVATE >= 1.7ms before link */
		ufshcd_dme_set(hba, HSI_UIC_ARG_MIB(0x15A8), 0x11);

		if (hsi->hsiops->link_startup_pre)
			ret = hsi->hsiops->link_startup_pre(hsi);
		break;
	case POST_CHANGE:
		if (hsi->hsiops->link_startup_post)
			ret = hsi->hsiops->link_startup_post(hsi);

		/* config device PA_TACTIVATE > host PA_TACTIVATE > 0.2ms After link */
		ufshcd_dme_set(hba, HSI_UIC_ARG_MIB(0x15A8), 0x3);
		ufshcd_dme_peer_set(hba, HSI_UIC_ARG_MIB(0x15A8), 0x4);

		if (hsi->hsiops->pwr_change_pre)
			ret |= hsi->hsiops->pwr_change_pre(hsi);
		if (UFSHC_VER_MAJOR(hba->version) >= UFSHC_VER_MAJOR(UFSHC_V3_0)) {
			ret |= ufshcd_dme_set(hba, UIC_ARG_MIB(PA_TXHSADAPTTYPE), PA_INITIAL_ADAPT);
		}
		break;
	default:
		break;
	}

	return ret;
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief called before and after a power mode change
 *
 * @param[in] hba: host bus adapter
 * @param[in] status: distinguish front and back signs
 * @param[in] dev_max_params: maximum property configuration
 * @param[in] dev_req_params: required property configuration
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static __maybe_unused int32_t ufs_hobot_pwr_change_notify(struct ufs_hba *hba,
			    enum ufs_notify_change_status status,
			    struct ufs_pa_layer_attr *dev_max_params,
			    struct ufs_pa_layer_attr *dev_req_params)
{
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);
	struct ufs_hobot_hsi *hsi = &host->hsi;
	int32_t ret = 0;

	pr_debug("%s start ...\n", __func__);

	if (dev_req_params == NULL) {
		dev_err(hba->dev, "dev_req_params is NULL\n");
		ret = -EINVAL;
		goto out;
	}

	switch (status) {
	case PRE_CHANGE:
		if (hsi->hsiops->pwr_change_pre)
			ret = hsi->hsiops->pwr_change_pre(hsi);
		break;
	case POST_CHANGE:
		break;
	default:
		ret = -EINVAL;
		break;
	}
out:
	return ret;
}

static int ufs_hobot_get_max_pwr_mode(struct ufs_hba *hba, struct ufs_pwr_mode_info *max_pwr_info)
{
	struct ufs_hobot_host *host = dev_get_priv(hba->dev);
	struct ufs_hobot_hsi *hsi = &host->hsi;

	if (hsi->caps & UFS_HOBOT_CAPS_RATEB)
		max_pwr_info->info.hs_rate = PA_HS_MODE_B;
	else
		max_pwr_info->info.hs_rate = PA_HS_MODE_A;

	return 0;
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief provide the dme set function for hsi
 *
 * @param[in] hsi: hardware software interfaces
 * @param[in] attr_sel: genSelectorIndex of a dme command
 * @param[in] mib_val: MIBattribute of a dme command
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_dme_set(struct ufs_hobot_hsi *hsi, uint32_t attr_sel, uint32_t mib_val)
{
	struct ufs_hobot_host *host = hsi->host;
	return ufshcd_dme_set(host->hba, attr_sel, mib_val);
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief provide the dme get function for hsi
 *
 * @param[in] hsi: hardware software interfaces
 * @param[in] attr_sel: genSelectorIndex of a dme command
 * @param[out] mib_val: MIBattribute of a dme command
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_dme_get(struct ufs_hobot_hsi *hsi, uint32_t attr_sel, uint32_t *mib_val)
{
	struct ufs_hobot_host *host = hsi->host;
	return ufshcd_dme_get(host->hba, attr_sel, mib_val);
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief provide the readl function for hsi
 *
 * @param[in] reg: register address
 *
 * @retval val: value of register
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t ufs_hobot_readl(void* reg)
{
	return readl(reg);
}

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief provide the writel function for hsi
 *
 * @param[in] val: register value
 * @param[in] reg: register address
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void ufs_hobot_writel(uint32_t val, void* reg)
{
	writel(val, reg);
}

static struct hostos_ops ufs_hobot_hostos_ops = {
    .dme_set = ufs_hobot_dme_set,
    .dme_get = ufs_hobot_dme_get,
	.readl = ufs_hobot_readl,
	.writel = ufs_hobot_writel,
	.mphy_deassert = ufs_hobot_mphy_deassert,
	.usleep_range = usleep_range,
};

/**
 * @NO{S03E02C02}
 * @ASIL{B}
 * @brief called when the driver is initialized, initialize host/hsi/clock
 *
 * @param[in] hba: host bus adapter
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ufs_hobot_init(struct ufs_hba *hba)
{
	int ret = 0;
	struct udevice *dev = hba->dev;
	struct ufs_hobot_host *host = NULL;

	host = kzalloc(sizeof(*host), GFP_KERNEL);
	if (!host)
		return -ENOMEM;

	host->hba = hba;
	dev_set_priv(dev, host);
	host->hsi.host = host;
	host->hsi.osops = &ufs_hobot_hostos_ops;
	host->hsi.host_base = hba->mmio_base;

	ret = ufs_hobot_hsi_init(&host->hsi);
	if (ret < 0) {
		dev_err(dev, "init hsi failed\n");
		goto err_out;
	}

	ret = ufs_hobot_get_mphy_calibration(host);
	if (ret != 0) {
		dev_info(dev, "mphy calibration use default value\n");
	}

	ret = ufs_hobot_get_mphy_tx_equalization(host);
	if (ret != 0) {
		dev_info(dev, "mphy tx equalization use default value\n");
	}

	ret = ufs_hobot_io_config(host);
	if (ret != 0) {
		dev_err(dev, "ufs hobot io config failed\n");
	}

#ifdef BRING_UP
	host->sys_base = (void *)devfdt_get_addr_index(dev, 1);
	host->sys_clk_base = (void *)devfdt_get_addr_index(dev, 2);
#endif

#ifndef BRING_UP
	host->sys_map = syscon_ipc_node_to_regmap(dev->of_node, 0);
	if (IS_ERR_OR_NULL(host->sys_map)) {
		dev_err(dev, "%pOF: failed to get regmap with status %ld\n", dev->of_node, PTR_ERR(host->sys_map));
		ret = PTR_ERR(host->sys_map);
		goto err_out;
	}
#endif

	ret = ufs_hobot_host_reset(hba);
	if (ret < 0)
		dev_err(dev, "host reset failed\n");

	ret = ufs_hobot_clk_init(hba);
	if (ret < 0)
		dev_err(dev, "clk init failed\n");

	ufs_hobot_device_reset(hba);

	return 0;

err_out:
	dev_set_priv(dev, NULL);
	return ret;
}

static int32_t ufs_hobot_sigip_init(struct ufs_hba *hba)
{
	int ret = 0;
	struct udevice *dev = hba->dev;
	struct ufs_hobot_host *host = NULL;

	host = kzalloc(sizeof(*host), GFP_KERNEL);
	if (!host)
		return -ENOMEM;

	host->hba = hba;
	dev_set_priv(dev, host);
	host->hsi.host = host;
	host->hsi.osops = &ufs_hobot_hostos_ops;
	host->hsi.osops->mphy_deassert = ufs_hobot_sigip_mphy_deassert;
	host->hsi.host_base = hba->mmio_base;

	ret = ufs_hobot_hsi_init(&host->hsi);
	if (ret < 0) {
		dev_err(dev, "init hsi failed\n");
		goto err_out;
	}

	ret = ufs_hobot_sigip_get_mphy_calibration(host);
	if (ret != 0) {
		dev_info(dev, "mphy calibration use default value\n");
	}

	ret = ufs_hobot_get_mphy_tx_equalization(host);
	if (ret != 0) {
		dev_info(dev, "mphy tx equalization use default value\n");
	}

	ret = ufs_hobot_io_config(host);
	if (ret != 0) {
		dev_err(dev, "ufs hobot io config failed\n");
	}

#ifdef BRING_UP
	host->sys_base = (void *)devfdt_get_addr_index(dev, 1);
	host->sys_clk_base = (void *)devfdt_get_addr_index(dev, 2);
	host->ufs_wrap_base = (void *)devfdt_get_addr_index(dev, 3);
#endif

#ifndef BRING_UP
	host->sys_map = syscon_ipc_node_to_regmap(dev->of_node, 0);
	if (IS_ERR_OR_NULL(host->sys_map)) {
		dev_err(dev, "%pOF: failed to get regmap with status %ld\n", dev->of_node, PTR_ERR(host->sys_map));
		ret = PTR_ERR(host->sys_map);
		goto err_out;
	}
#endif

	ret = ufs_hobot_sigip_host_reset(hba);
	if (ret < 0)
		dev_err(dev, "host reset failed\n");

	ret = ufs_hobot_sigip_clk_init(hba);
	if (ret < 0)
		dev_err(dev, "clk init failed\n");

	ufs_hobot_sigip_device_reset(hba);

	return 0;

err_out:
	dev_set_priv(dev, NULL);
	return ret;
}

static struct ufs_hba_ops ufs_hba_j6_vops = {
	.init = ufs_hobot_init,
	.link_startup_notify = ufs_hobot_link_startup_notify,
};

static struct ufs_hba_ops ufs_hba_j6p_vops = {
	.init = ufs_hobot_sigip_init,
	.get_max_pwr_mode = ufs_hobot_get_max_pwr_mode,
	.link_startup_notify = ufs_hobot_link_startup_notify,
};

static int ufs_hobot_probe(struct udevice *dev)
{
	struct ufs_hba_ops *ops = (struct ufs_hba_ops *)dev_get_driver_data(dev);
	int ret = ufshcd_probe(dev, ops);
	if (ret)
		dev_err(dev, "ufshcd_probe() failed %d\n", ret);

	return ret;
}

static int ufs_hobot_remove(struct udevice *dev)
{
	return 0;
}

static int ufs_hobot_bind(struct udevice *dev)
{
	struct udevice *scsi_dev;

	return ufs_scsi_bind(dev, &scsi_dev);
}

static const struct udevice_id ufs_hobot_of_match[] = {
	{ .compatible = "hobot,j6-ufshc", .data = (ulong)&ufs_hba_j6_vops },
	{ .compatible = "hobot,j6p-ufshc", .data = (ulong)&ufs_hba_j6p_vops },
	{},
};

U_BOOT_DRIVER(ufs_hobot) = {
	.name		= "ufs_hobot",
	.id			= UCLASS_UFS,
	.of_match	= ufs_hobot_of_match,
	.probe		= ufs_hobot_probe,
	.remove		= ufs_hobot_remove,
	.bind		= ufs_hobot_bind,
};
