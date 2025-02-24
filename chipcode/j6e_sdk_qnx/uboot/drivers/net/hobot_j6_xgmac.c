/*
 * Copyright (c) 2020, HORIZON.AI  CORPORATION.
 *
 * SPDX-License-Identifier: GPL-2.0
 *
 */

/*
 * This driver supports journey 6 Ethernet  The IP supports multiple options
 * for bus type, clocking reset structure, and feature list.
 *
 * The driver is written such that generic core logic is kept separate from
 * configuration-specific logic. Code that interacts with configuration-
 * specific resources is split out into separate functions to avoid polluting
 * common code. If/when this driver is enhanced to support multiple
 * configurations, the core code should be adapted to call all configuration-
 * specific functions through function pointers, with the definition of those
 * function pointers being supplied by struct udevice_id xgmac_ids[]'s .data
 * field.
 */
//#define DEBUG

#include <common.h>
#include <clk.h>
#include <dm.h>
#include <errno.h>
#include <memalign.h>
#include <miiphy.h>
#include <net.h>
#include <netdev.h>
#include <phy.h>
#include <reset.h>
#include <syscon.h>
#include <regmap.h>
#include <wait_bit.h>
#include <asm/gpio.h>
#include <asm/io.h>



/* Core registers */

#define XGMAC_REGS_BASE 0x000
struct xgmac_regs {
	uint32_t tx_configuration;				/* 0x000 */
	uint32_t rx_configuration;				/* 0x004 */
	uint32_t unused_0a0[(0x0a0 - 0x008) / 4];	/* 0x08 */
	uint32_t rxq_ctrl0;				/* 0x0a0 */
	uint32_t unused_0a4;				/* 0x0a4 */
	uint32_t rxq_ctrl2;				/* 0x0a8 */
	uint32_t unused_0ac[(0x0dc - 0x0ac) / 4];	/* 0x0ac */
	uint32_t us_tic_counter;			/* 0x0dc */
	uint32_t unused_0e0[(0x11c - 0x0e0) / 4];	/* 0x0e0 */
	uint32_t hw_feature0;				/* 0x11c */
	uint32_t hw_feature1;				/* 0x120 */
	uint32_t hw_feature2;				/* 0x124 */
	uint32_t unused_128[(0x200 - 0x128) / 4];	/* 0x128 */
	uint32_t mdio_address;				/* 0x200 */
	uint32_t mdio_data;				/* 0x204 */
	uint32_t unused_208[(0x220 - 0x208) / 4];	/* 0x208 */
	uint32_t mdio_c22p;						/* 0x220 */
	uint32_t unused_224[(0x300 - 0x224) / 4];	/* 0x224 */
	uint32_t address0_high;				/* 0x300 */
	uint32_t address0_low;				/* 0x304 */
};

#define XGMAC_TX_CONFIG_SS_MASK		0x7
#define XGMAC_TX_CONFIG_SS_SHIFT		29
#define XGMAC_CONFIGURATION_JD			BIT(16)
#define XGMAC_CONFIGURATION_TE			BIT(0)

#define XGMAC_CONFIGURATION_JE			BIT(8)
#define XGMAC_CONFIGURATION_WD			BIT(7)
#define XGMAC_CONFIGURATION_GPSLCE			BIT(6)
#define XGMAC_CONFIGURATION_CST			BIT(2)
#define XGMAC_CONFIGURATION_ACS			BIT(1)
#define XGMAC_CONFIGURATION_RE			BIT(0)

#define XGMAC_Q0_TX_FLOW_CTRL_PT_SHIFT		16
#define XGMAC_Q0_TX_FLOW_CTRL_PT_MASK		0xffff
#define XGMAC_Q0_TX_FLOW_CTRL_TFE			BIT(1)

#define XGMAC_RX_FLOW_CTRL_RFE			BIT(0)

#define XGMAC_TXQ_PRTY_MAP0_PSTQ0_SHIFT		0
#define XGMAC_TXQ_PRTY_MAP0_PSTQ0_MASK		0xff

#define XGMAC_RXQ_CTRL0_RXQ0EN_SHIFT			0
#define XGMAC_RXQ_CTRL0_RXQ0EN_MASK			3
#define XGMAC_RXQ_CTRL0_RXQ0EN_NOT_ENABLED		0
#define XGMAC_RXQ_CTRL0_RXQ0EN_ENABLED_DCB		2

#define XGMAC_RXQ_CTRL2_PSRQ0_SHIFT			0
#define XGMAC_RXQ_CTRL2_PSRQ0_MASK			0xff

#define XGMAC_HW_FEATURE1_TXFIFOSIZE_SHIFT		6
#define XGMAC_HW_FEATURE1_TXFIFOSIZE_MASK		0x1f
#define XGMAC_HW_FEATURE1_RXFIFOSIZE_SHIFT		0
#define XGMAC_HW_FEATURE1_RXFIFOSIZE_MASK		0x1f

#define XGMAC_MDIO_ADDRESS_DA_SHIFT			21
#define XGMAC_MDIO_ADDRESS_PA_SHIFT			16


#define XGMAC_MDIO_DATA_SBUY			BIT(22)
#define XGMAC_MDIO_DATA_CR_250_300		2
#define XGMAC_MDIO_DATA_CR_300_350		3
#define XGMAC_MDIO_DATA_CR_350_400		4
#define XGMAC_MDIO_DATA_CR_400_450		5
#define XGMAC_MDIO_DATA_CR_SHIFT			19
#define XGMAC_MDIO_DATA_SADDR			BIT(18)
#define XGMAC_MDIO_DATA_READ_SHIFT		16
#define XGMAC_MDIO_DATA_READ			(3 << XGMAC_MDIO_DATA_READ_SHIFT)
#define XGMAC_MDIO_DATA_WRITE			(1 << XGMAC_MDIO_DATA_READ_SHIFT)

#define MII_XGMAC_MAX_C22ADDR		3
#define MII_XGMAC_C22P_MASK		GENMASK(MII_XGMAC_MAX_C22ADDR, 0)



#define XGMAC_MTL_REGS_BASE 0x1100
struct xgmac_mtl_regs {
	uint32_t txq0_operation_mode;			/* 0x1100 */
	uint32_t unused_d04;				/* 0x1104 */
	uint32_t txq0_debug;				/* 0x1108 */
	uint32_t unused_d0c[(0x1140 - 0x110c) / 4];	/* 0x110c */
	uint32_t rxq0_operation_mode;			/* 0x1140 */
	uint32_t unused_1144;				/* 0x1144 */
	uint32_t rxq0_debug;				/* 0x1148 */
};


#define XGMAC_MTL_TXQ0_OPERATION_MODE_TQS_SHIFT		16
#define XGMAC_MTL_TXQ0_OPERATION_MODE_TQS_MASK		0x1ff
#define XGMAC_MTL_TXQ0_OPERATION_MODE_TXQEN_SHIFT	2
#define XGMAC_MTL_TXQ0_OPERATION_MODE_TXQEN_MASK		3
#define XGMAC_MTL_TXQ0_OPERATION_MODE_TXQEN_ENABLED	2
#define XGMAC_MTL_TXQ0_OPERATION_MODE_TSF		BIT(1)
#define XGMAC_MTL_TXQ0_OPERATION_MODE_FTQ		BIT(0)

#define XGMAC_MTL_TXQ0_DEBUG_TXQSTS			BIT(4)
#define XGMAC_MTL_TXQ0_DEBUG_TRCSTS_SHIFT		1
#define XGMAC_MTL_TXQ0_DEBUG_TRCSTS_MASK			3

#define XGMAC_MTL_RXQ0_OPERATION_MODE_RQS_SHIFT		20
#define XGMAC_MTL_RXQ0_OPERATION_MODE_RQS_MASK		0x3ff
#define XGMAC_MTL_RXQ0_OPERATION_MODE_RFD_SHIFT		14
#define XGMAC_MTL_RXQ0_OPERATION_MODE_RFD_MASK		0x3f
#define XGMAC_MTL_RXQ0_OPERATION_MODE_RFA_SHIFT		8
#define XGMAC_MTL_RXQ0_OPERATION_MODE_RFA_MASK		0x3f
#define XGMAC_MTL_RXQ0_OPERATION_MODE_EHFC		BIT(7)
#define XGMAC_MTL_RXQ0_OPERATION_MODE_RSF		BIT(5)

#define XGMAC_MTL_RXQ0_DEBUG_PRXQ_SHIFT			16
#define XGMAC_MTL_RXQ0_DEBUG_PRXQ_MASK			0x7fff
#define XGMAC_MTL_RXQ0_DEBUG_RXQSTS_SHIFT		4
#define XGMAC_MTL_RXQ0_DEBUG_RXQSTS_MASK			3

#define XGMAC_DMA_REGS_BASE 0x3000
struct xgmac_dma_regs {
	uint32_t mode;					/* 0x3000 */
	uint32_t sysbus_mode;				/* 0x3004 */
	uint32_t unused_1008[(0x3100 - 0x3008) / 4];	/* 0x3008 */
	uint32_t ch0_control;				/* 0x3100 */
	uint32_t ch0_tx_control;			/* 0x3104 */
	uint32_t ch0_rx_control;			/* 0x3108 */
	uint32_t unused_110c;				/* 0x310c */
	uint32_t ch0_txdesc_list_haddress;		/* 0x3110 */
	uint32_t ch0_txdesc_list_address;		/* 0x3114 */
	uint32_t ch0_rxdesc_list_haddress;		/* 0x3118 */
	uint32_t ch0_rxdesc_list_address;		/* 0x311c */
	uint32_t unused_1120;
	uint32_t ch0_txdesc_tail_pointer;		/* 0x3124 */
	uint32_t unused_1128;				/* 0x3128 */
	uint32_t ch0_rxdesc_tail_pointer;		/* 0x312c */
	uint32_t ch0_txdesc_ring_length;		/* 0x3130 */
	uint32_t ch0_rxdesc_ring_length;		/* 0x3134 */
};

#define XGMAC_DMA_MODE_SWR				BIT(0)

#define XGMAC_DMA_SYSBUS_MODE_RD_OSR_LMT_SHIFT		16
#define XGMAC_DMA_SYSBUS_MODE_RD_OSR_LMT_MASK		0xf
#define XGMAC_DMA_SYSBUS_MODE_EAME			BIT(11)
#define XGMAC_DMA_SYSBUS_MODE_BLEN16			BIT(3)
#define XGMAC_DMA_SYSBUS_MODE_BLEN8			BIT(2)
#define XGMAC_DMA_SYSBUS_MODE_BLEN4			BIT(1)

#define XGMAC_DMA_CH0_CONTROL_PBLX8			BIT(16)

#define XGMAC_DMA_CH0_TX_CONTROL_TXPBL_SHIFT		16
#define XGMAC_DMA_CH0_TX_CONTROL_TXPBL_MASK		0x3f
#define XGMAC_DMA_CH0_TX_CONTROL_OSP			BIT(4)
#define XGMAC_DMA_CH0_TX_CONTROL_ST			BIT(0)

#define XGMAC_DMA_CH0_RX_CONTROL_RXPBL_SHIFT		16
#define XGMAC_DMA_CH0_RX_CONTROL_RXPBL_MASK		0x3f
#define XGMAC_DMA_CH0_RX_CONTROL_RBSZ_SHIFT		1
#define XGMAC_DMA_CH0_RX_CONTROL_RBSZ_MASK		0x3fff
#define XGMAC_DMA_CH0_RX_CONTROL_SR			BIT(0)

/* Descriptors */

#define XGMAC_DESCRIPTOR_WORDS	4
#define XGMAC_DESCRIPTOR_SIZE	(XGMAC_DESCRIPTOR_WORDS * 4)
/* We assume ARCH_DMA_MINALIGN >= 16; 16 is the XGMAC HW minimum */
#define XGMAC_DESCRIPTOR_ALIGN	ARCH_DMA_MINALIGN
#define XGMAC_DESCRIPTORS_TX		4
#define XGMAC_DESCRIPTORS_RX		4
#define XGMAC_DESCRIPTORS_NUM	(XGMAC_DESCRIPTORS_TX + XGMAC_DESCRIPTORS_RX)
#define XGMAC_DESCRIPTORS_SIZE	ALIGN(XGMAC_DESCRIPTORS_NUM * \
				      XGMAC_DESCRIPTOR_SIZE, ARCH_DMA_MINALIGN)
#define XGMAC_BUFFER_ALIGN	ARCH_DMA_MINALIGN
#define XGMAC_MAX_PACKET_SIZE	ALIGN(1568, ARCH_DMA_MINALIGN)
#define XGMAC_RX_BUFFER_SIZE	(XGMAC_DESCRIPTORS_RX * XGMAC_MAX_PACKET_SIZE)

/*
 * Warn if the cache-line size is larger than the descriptor size. In such
 * cases the driver will likely fail because the CPU needs to flush the cache
 * when requeuing RX buffers, therefore descriptors written by the hardware
 * may be discarded. Architectures with full IO coherence, such as x86, do not
 * experience this issue, and hence are excluded from this condition.
 *
 * This can be fixed by defining CONFIG_SYS_NONCACHED_MEMORY which will cause
 * the driver to allocate descriptors from a pool of non-cached memory.
 */
#if XGMAC_DESCRIPTOR_SIZE < ARCH_DMA_MINALIGN
#if !defined(CONFIG_SYS_NONCACHED_MEMORY) && \
	!defined(CONFIG_SYS_DCACHE_OFF) && !defined(CONFIG_X86)
#warning Cache line size is larger than descriptor size
#endif
#endif

struct xgmac_desc {
	u32 des0;
	u32 des1;
	u32 des2;
	u32 des3;
};

#define XGMAC_DESC3_OWN		BIT(31)
#define XGMAC_DESC3_FD		BIT(29)
#define XGMAC_DESC3_LD		BIT(28)
#define XGMAC_DESC3_BUF1V	BIT(24)

struct xgmac_config {
	bool reg_access_always_ok;
};

struct xgmac_priv {
	struct udevice *dev;
	const struct xgmac_config *config;
	fdt_addr_t regs;
	struct xgmac_regs *mac_regs;
	struct xgmac_mtl_regs *mtl_regs;
	struct xgmac_dma_regs *dma_regs;
	struct reset_ctl_bulk reset_bulk;
	struct gpio_desc phy_reset_gpio;
	struct clk clk_master_bus;
	struct clk clk_rx;
	struct clk clk_ptp_ref;
	struct clk clk_tx;
	struct clk clk_slave_bus;
	struct mii_dev *mii;
	struct phy_device *phy;
	void *descs;
	struct xgmac_desc *tx_descs;
	struct xgmac_desc *rx_descs;
	int tx_desc_idx, rx_desc_idx;
	void *tx_dma_buf;
	void *rx_dma_buf;
	bool started;
	bool reg_access_ok;
	phy_interface_t interface;
};

/*
 * TX and RX descriptors are 16 bytes. This causes problems with the cache
 * maintenance on CPUs where the cache-line size exceeds the size of these
 * descriptors. What will happen is that when the driver receives a packet
 * it will be immediately requeued for the hardware to reuse. The CPU will
 * therefore need to flush the cache-line containing the descriptor, which
 * will cause all other descriptors in the same cache-line to be flushed
 * along with it. If one of those descriptors had been written to by the
 * device those changes (and the associated packet) will be lost.
 *
 * To work around this, we make use of non-cached memory if available. If
 * descriptors are mapped uncached there's no need to manually flush them
 * or invalidate them.
 *
 * Note that this only applies to descriptors. The packet data buffers do
 * not have the same constraints since they are 1536 bytes large, so they
 * are unlikely to share cache-lines.
 */
static void *xgmac_alloc_descs(unsigned int num)
{
#ifdef CONFIG_SYS_NONCACHED_MEMORY
	return (void *)noncached_alloc(XGMAC_DESCRIPTORS_SIZE,
	                               XGMAC_DESCRIPTOR_ALIGN);
#else
	return memalign(XGMAC_DESCRIPTOR_ALIGN, XGMAC_DESCRIPTORS_SIZE);
#endif
}

static void xgmac_free_descs(void *descs)
{
#ifdef CONFIG_SYS_NONCACHED_MEMORY
	/* FIXME: noncached_alloc() has no opposite */
#else
	free(descs);
#endif
}

static void xgmac_inval_desc(void *desc)
{
#ifndef CONFIG_SYS_NONCACHED_MEMORY
	invalidate_dcache_range(
		(uintptr_t) desc, (uintptr_t) (desc + XGMAC_DESCRIPTOR_SIZE));
#endif
}

static void xgmac_flush_desc(void *desc)
{
#ifndef CONFIG_SYS_NONCACHED_MEMORY
	flush_cache((uint64_t)desc, XGMAC_DESCRIPTOR_SIZE);
#endif
}

static void xgmac_inval_buffer(void *buf, size_t size)
{
	unsigned long start = (unsigned long)buf & ~(ARCH_DMA_MINALIGN - 1);
	unsigned long end = ALIGN(start + size, ARCH_DMA_MINALIGN);

	invalidate_dcache_range(start, end);
}

static void xgmac_flush_buffer(void *buf, size_t size)
{
	flush_cache((uint64_t)buf, size);
}

static int xgmac_mdio_wait_idle(struct xgmac_priv *xgmac)
{
	return wait_for_bit_le32(&xgmac->mac_regs->mdio_data,
	                         XGMAC_MDIO_DATA_SBUY, false,
	                         1000000, true);
}


static int xgmac_c22_format(struct mii_dev *bus, int phyaddr,
				    int phyreg, u32 *hw_addr)
{
	u32 tmp;
	struct xgmac_priv *xgmac = bus->priv;

	/* to do HW does not support C22 addr >= 4 */
	//if (phyaddr > MII_XGMAC_MAX_C22ADDR)
	//	return -ENODEV;

	/* Set port as Clause 22 */
	tmp = readl(&xgmac->mac_regs->mdio_c22p);
	tmp &= ~MII_XGMAC_C22P_MASK;
	tmp |= BIT(phyaddr);
	writel(tmp, &xgmac->mac_regs->mdio_c22p);

	*hw_addr = (phyaddr << XGMAC_MDIO_ADDRESS_PA_SHIFT) | (phyreg & 0x1f);
	return 0;
}

static int xgmac_c45_format(struct mii_dev *bus, int phyaddr, int devaddr,
				    int phyreg, u32 *hw_addr)
{
	u32 tmp;
	struct xgmac_priv *xgmac = bus->priv;

	/* to do HW does not support C22 addr >= 4 */
	//if (phyaddr > MII_XGMAC_MAX_C22ADDR)
	//	return -ENODEV;

	/* Set port as Clause 22 */
	tmp = readl(&xgmac->mac_regs->mdio_c22p);
	tmp &= ~BIT(phyaddr);
	writel(tmp, &xgmac->mac_regs->mdio_c22p);

	*hw_addr = (phyaddr << XGMAC_MDIO_ADDRESS_PA_SHIFT) | (phyreg & 0xffff)
				| (devaddr << XGMAC_MDIO_ADDRESS_DA_SHIFT);
	
	return 0;
}

static int xgmac_mdio_read(struct mii_dev *bus, int mdio_addr, int mdio_devad,
                          int mdio_reg)
{
	struct xgmac_priv *xgmac = bus->priv;
	u32 val = 0;
	int ret;
	u32 addr;

	debug("%s(dev=%p, mii addr=%x, device addr=%d, reg=%d):\n", __func__, xgmac->dev, mdio_addr,
	    mdio_devad, mdio_reg);

	ret = xgmac_mdio_wait_idle(xgmac);
	if (ret) {
		pr_err("%s: MDIO not idle at entry\n", bus->name);
		return ret;
	}

	if (mdio_devad == MDIO_DEVAD_NONE) {/*c22*/
		xgmac_c22_format(bus, mdio_addr, mdio_reg, &addr);
		val |= XGMAC_MDIO_DATA_SADDR;
	} else {/*c45*/
		xgmac_c45_format(bus, mdio_addr, mdio_devad, mdio_reg, &addr);
	}

	val |=	XGMAC_MDIO_DATA_READ |
			(XGMAC_MDIO_DATA_CR_400_450 << XGMAC_MDIO_DATA_CR_SHIFT);
	
	writel(addr, &xgmac->mac_regs->mdio_address);
	writel(val, &xgmac->mac_regs->mdio_data);

	udelay(10);

	ret = xgmac_mdio_wait_idle(xgmac);
	if (ret) {
		pr_err("%s: MDIO read didn't complete\n", bus->name);
		return ret;
	}

	val = readl(&xgmac->mac_regs->mdio_data);
	val &= 0xffff;

	debug("%s: val=%x\n", __func__, val);

	return val;
}

static int xgmac_mdio_write(struct mii_dev *bus, int mdio_addr, int mdio_devad,
                           int mdio_reg, u16 mdio_val)
{
	struct xgmac_priv *xgmac = bus->priv;
	u32 val = 0;
	int ret;
	u32 addr;

	debug("%s(dev=%p, mii addr=%x, device addr=%d, reg=%d, val=%x):\n", __func__, xgmac->dev,
	      mdio_addr, mdio_devad, mdio_reg, mdio_val);

	ret = xgmac_mdio_wait_idle(xgmac);
	if (ret) {
		pr_err("%s: MDIO not idle at entry\n", bus->name);
		return ret;
	}

	writel(mdio_val, &xgmac->mac_regs->mdio_data);

	if (mdio_devad == MDIO_DEVAD_NONE) {/*c22*/
		xgmac_c22_format(bus, mdio_addr, mdio_reg, &addr);
		val |= XGMAC_MDIO_DATA_SADDR;
	} else {/*c45*/
		xgmac_c45_format(bus, mdio_addr, mdio_devad, mdio_reg, &addr);
	}
	val |=	XGMAC_MDIO_DATA_WRITE | mdio_val |
			(XGMAC_MDIO_DATA_CR_400_450 << XGMAC_MDIO_DATA_CR_SHIFT);

	writel(val, &xgmac->mac_regs->mdio_address);
	writel(val, &xgmac->mac_regs->mdio_data);

	udelay(10);

	ret = xgmac_mdio_wait_idle(xgmac);
	if (ret) {
		pr_err("%s: MDIO write didn't complete\n", bus->name);
		return ret;
	}

	return 0;
}

static int xgmac_start_clks(struct udevice *dev)
{
	int ret = 0;

	debug("%s(dev=%p):\n", __func__, dev);

	return ret;
}

void xgmac_stop_clks(struct udevice *dev)
{
	debug("%s(dev=%p):\n", __func__, dev);
}

static int xgmac_start_resets(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	int ret;

	debug("%s(dev=%p):\n", __func__, dev);
	if (xgmac->phy_reset_gpio.dev) {
		/* phy reset by gpio in furture */
		ret = dm_gpio_set_value(&xgmac->phy_reset_gpio, 0);
		if (ret < 0) {
			pr_err("%s: dm_gpio_set_value(phy_reset, assert) failed: %d\n", dev->name, ret);
			return ret;
		}

		mdelay(10);

		ret = dm_gpio_set_value(&xgmac->phy_reset_gpio, 1);
		if (ret < 0) {
			pr_err("%s: dm_gpio_set_value(phy_reset, deassert) failed: %d\n", dev->name, ret);
			return ret;
		}
	}
#if 0
	ret = reset_assert_bulk(&xgmac->reset_bulk);
	if (ret < 0) {
		pr_err("%s: reset_assert() failed: %d\n", dev->name, ret);
		return ret;
	}

	udelay(100 * 1000);

	ret = reset_deassert_bulk(&xgmac->reset_bulk);
	if (ret < 0) {
		pr_err("%s: reset_deassert() failed: %d\n", dev->name, ret);
		return ret;
	}
#endif
	debug("%s: OK\n", __func__);
	return 0;
}

static int xgmac_stop_resets(struct udevice *dev)
{
	//struct xgmac_priv *xgmac = dev_get_priv(dev);
	//reset_assert_bulk(&xgmac->reset_bulk);

	return 0;
}

static ulong xgmac_get_tick_clk_rate(struct udevice *dev)
{
	return 0;
}

static int xgmac_set_full_duplex(struct udevice *dev)
{
	return 0;
}

static int xgmac_set_half_duplex(struct udevice *dev)
{
	return 0;
}

static int xgmac_set_xgmii_speed(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);

	debug("%s(dev=%p):\n", __func__, dev);

	clrbits_le32(&xgmac->mac_regs->tx_configuration,
	             XGMAC_TX_CONFIG_SS_MASK << XGMAC_TX_CONFIG_SS_SHIFT);

	return 0;
}


static int xgmac_set_tx_clk_speed(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	struct ofnode_phandle_args args;
	char *config_prop = NULL;
	int ret = 0;

	debug("%s(dev=%p):\n", __func__, dev);

	switch (xgmac->phy->speed) {
	case SPEED_1000:
		config_prop = "hobot,1000m-config";
		break;
	case SPEED_100:
		config_prop = "hobot,100m-config";
		break;
	case SPEED_10:
		break;
	default:
		pr_err("%s: invalid speed %d\n", dev->name, xgmac->phy->speed);
		return -EINVAL;
	}


	if (NULL == config_prop) {
		return 0;
	}
	//to do write syscon clock tree
#if 0
	ret = ofnode_parse_phandle_with_args(
		dev->node, config_prop, NULL, 3, 0, &args);
	if (!ret) {
		struct regmap *regmap;

		regmap = syscon_node_to_regmap(args.node);
		if (IS_ERR(regmap)) {
			pr_err("%s: unable to find regmap (%ld)\n", __func__,
				PTR_ERR(regmap));
			return PTR_ERR(regmap);
		}

		regmap_update_bits(regmap, args.args[0], args.args[1], args.args[2]);
	}
#endif
#if 0
	//ret = clk_set_rate(&xgmac->clk_tx, rate);
	if (ret < 0) {
		pr_err("%s: clk_set_rate(tx_clk, %lu) failed: %d\n", dev->name, rate, ret);
		return ret;
	}
#endif
	return 0;
}

static int xgmac_adjust_link(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	int ret;

	debug("%s(dev=%p):\n", __func__, dev);

	if (xgmac->phy->duplex)
		ret = xgmac_set_full_duplex(dev);
	else
		ret = xgmac_set_half_duplex(dev);
	if (ret < 0) {
		pr_err("%s: xgmac_set_*_duplex() failed: %d\n", dev->name, ret);
		return ret;
	}

	switch (xgmac->phy->speed) {
	case SPEED_10000:
		ret = xgmac_set_xgmii_speed(dev);
		break;
	default:
		pr_err("%s: invalid speed %d\n", dev->name, xgmac->phy->speed);
		return -EINVAL;
	}
	if (ret < 0) {
		pr_err("%s: xgmac_set_*mii_speed*() failed: %d\n", dev->name, ret);
		return ret;
	}

	ret = xgmac_set_tx_clk_speed(dev);
	if (ret < 0) {
		pr_err("%s: xgmac_set_tx_clk_speed() failed: %d\n", dev->name, ret);
		return ret;
	}

	return 0;
}

static int xgmac_write_hwaddr(struct udevice *dev)
{
	struct eth_pdata *plat = dev_get_plat(dev);
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	uint32_t val;

	/*
	 * This function may be called before start() or after stop(). At that
	 * time, on at least some configurations of the xgmac HW, all clocks to
	 * the xgmac HW block will be stopped, and a reset signal applied. If
	 * any register access is attempted in this state, bus timeouts or CPU
	 * hangs may occur. This check prevents that.
	 *
	 * A simple solution to this problem would be to not implement
	 * write_hwaddr(), since start() always writes the MAC address into HW
	 * anyway. However, it is desirable to implement write_hwaddr() to
	 * support the case of SW that runs subsequent to U-Boot which expects
	 * the MAC address to already be programmed into the xgmac registers,
	 * which must happen irrespective of whether the U-Boot user (or
	 * scripts) actually made use of the xgmac device, and hence
	 * irrespective of whether start() was ever called.
	 *
	 * Note that this requirement by subsequent SW is not valid,
	 * and is likely not valid for any non-PCI instantiation of
	 * the xgmac HW block. This function is implemented solely as
	 * future-proofing with the expectation the driver will eventually be
	 * ported to some system where the expectation above is true.
	 */
	if (!xgmac->config) {
		fprintf(stderr, "xgmac->config is NULL, skiping\n");
	} else if (!xgmac->config->reg_access_always_ok && !xgmac->reg_access_ok)
		return 0;

	/* Update the MAC address */
	val = (plat->enetaddr[5] << 8) |
		(plat->enetaddr[4]);
	writel(val, &xgmac->mac_regs->address0_high);
	val = (plat->enetaddr[3] << 24) |
		(plat->enetaddr[2] << 16) |
		(plat->enetaddr[1] << 8) |
		(plat->enetaddr[0]);

	fprintf(stdout, "\nSet Mac Address:%02x:%02x:%02x:%02x:%02x:%02x\n",
		plat->enetaddr[0], plat->enetaddr[1], plat->enetaddr[2],
		plat->enetaddr[3], plat->enetaddr[4], plat->enetaddr[5]);
	debug("val = %x, addr = %p\n", val, &xgmac->mac_regs->address0_low);
	writel(val, &xgmac->mac_regs->address0_low);

	return 0;
}


static int xgmac_start(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	int ret, i;
	ulong rate;
	u32 val, tx_fifo_sz, rx_fifo_sz, tqs, rqs, pbl;
	ulong last_rx_desc;
	const void *blob = gd->fdt_blob;
	int node = dev_of_offset(dev);
	int phy_addr = 0;
	ulong media_mode = 0;
	const char *phy_mode;

	debug("%s(dev=%p):\n", __func__, dev);

	xgmac->tx_desc_idx = 0;
	xgmac->rx_desc_idx = 0;

	ret = xgmac_start_clks(dev);
	if (ret < 0) {
		pr_err("%s: xgmac_start_clks() failed: %d\n", dev->name, ret);
		goto err;
	}

	ret = xgmac_start_resets(dev);
	if (ret < 0) {
		pr_err("%s: xgmac_start_resets() failed: %d\n", dev->name, ret);
		goto err_stop_clks;
	}

	udelay(10);

	xgmac->reg_access_ok = true;

	ret = wait_for_bit_le32(&xgmac->dma_regs->mode,
	                        XGMAC_DMA_MODE_SWR, false, 10, false);
	if (ret) {
		pr_err("%s: XGMAC_DMA_MODE_SWR stuck\n", dev->name);
		goto err_stop_resets;
	}
	//rate = xgmac_get_tick_clk_rate(dev);
	//val = (rate / 1000000) - 1;
	//writel(val, &xgmac->mac_regs->us_tic_counter);

	phy_addr = fdtdec_get_int(blob, node, "phyaddr",0);
#ifdef CONFIG_DM_ETH_PHY
	phy_addr = eth_phy_get_addr(dev);
#endif
	printf("phy_addr:%d\n", phy_addr);

	/*1 fiber, default copper*/
	media_mode = env_get_ulong("media_mode", 10, ~0UL);
	if (media_mode == ~0UL) {
		media_mode = fdtdec_get_int(blob, node, "media-mode", 0);
	}
	printf("media-mode:%s\n", media_mode ? "fiber" : "copper");

	phy_mode = fdt_getprop(blob, node, "phy-mode", NULL);
	if (phy_mode)
		xgmac->interface = phy_get_interface_by_name(phy_mode);
	else
		xgmac->interface = 0;
	xgmac->phy = phy_connect(xgmac->mii, phy_addr, dev, xgmac->interface);
	if (!xgmac->phy) {
		pr_err("%s: phy_connect() failed\n", dev->name);
		goto err_stop_resets;
	}
	debug("Phy name:%s\n",xgmac->phy->drv->name);
	debug("Phy uid:%x\n",xgmac->phy->drv->uid);
	if (media_mode) {
		xgmac->phy->supported |= SUPPORTED_FIBRE;
	} else {
		xgmac->phy->supported &= (~SUPPORTED_FIBRE);
	}
	ret = phy_config(xgmac->phy);
	if (ret < 0) {
		pr_err("%s: phy_config() failed: %d\n", dev->name, ret);
		goto err_shutdown_phy;
	}

	ret = phy_startup(xgmac->phy);
	if (ret < 0) {
		pr_err("%s: phy_startup() failed: %d\n", dev->name, ret);
		goto err_shutdown_phy;
	}

	printf("Phy speed:%dM\n",xgmac->phy->speed);
	printf("Phy duplex:%d\n",xgmac->phy->duplex);
	if (!xgmac->phy->link) {
		pr_err("%s: No link\n", dev->name);
		goto err_shutdown_phy;
	}

	ret = xgmac_adjust_link(dev);
	if (ret < 0) {
		pr_err("%s: xgmac_adjust_link() failed: %d\n", dev->name, ret);
		goto err_shutdown_phy;
	}

	/* Configure MTL */

	/* Enable Store and Forward mode for TX */
	/* Program Tx operating mode */
	setbits_le32(&xgmac->mtl_regs->txq0_operation_mode,
	             XGMAC_MTL_TXQ0_OPERATION_MODE_TSF |
	             (XGMAC_MTL_TXQ0_OPERATION_MODE_TXQEN_ENABLED <<
	              XGMAC_MTL_TXQ0_OPERATION_MODE_TXQEN_SHIFT));

	/* Transmit Queue weight */
	//writel(0x10, &xgmac->mtl_regs->txq0_quantum_weight);

	/* Enable Store and Forward mode for RX, since no jumbo frame */
	setbits_le32(&xgmac->mtl_regs->rxq0_operation_mode,
	             XGMAC_MTL_RXQ0_OPERATION_MODE_RSF);

	/* Transmit/Receive queue fifo size; use all RAM for 1 queue */
	val = readl(&xgmac->mac_regs->hw_feature1);
	tx_fifo_sz = (val >> XGMAC_HW_FEATURE1_TXFIFOSIZE_SHIFT) &
	             XGMAC_HW_FEATURE1_TXFIFOSIZE_MASK;
	rx_fifo_sz = (val >> XGMAC_HW_FEATURE1_RXFIFOSIZE_SHIFT) &
	             XGMAC_HW_FEATURE1_RXFIFOSIZE_MASK;

	/*
	 * r/tx_fifo_sz is encoded as log2(n / 128). Undo that by shifting.
	 * r/tqs is encoded as (n / 256) - 1.
	 */
	tqs = (128 << tx_fifo_sz) / 256 - 1;
	rqs = (128 << rx_fifo_sz) / 256 - 1;

	clrsetbits_le32(&xgmac->mtl_regs->txq0_operation_mode,
	                XGMAC_MTL_TXQ0_OPERATION_MODE_TQS_MASK <<
	                XGMAC_MTL_TXQ0_OPERATION_MODE_TQS_SHIFT,
	                tqs << XGMAC_MTL_TXQ0_OPERATION_MODE_TQS_SHIFT);
	clrsetbits_le32(&xgmac->mtl_regs->rxq0_operation_mode,
	                XGMAC_MTL_RXQ0_OPERATION_MODE_RQS_MASK <<
	                XGMAC_MTL_RXQ0_OPERATION_MODE_RQS_SHIFT,
	                rqs << XGMAC_MTL_RXQ0_OPERATION_MODE_RQS_SHIFT);

	/* Flow control used only if each channel gets 4KB or more FIFO */
	if (rqs >= ((4096 / 256) - 1)) {
		u32 rfd, rfa;

		setbits_le32(&xgmac->mtl_regs->rxq0_operation_mode,
		             XGMAC_MTL_RXQ0_OPERATION_MODE_EHFC);

		/*
		 * Set Threshold for Activating Flow Contol space for min 2
		 * frames ie, (1500 * 1) = 1500 bytes.
		 *
		 * Set Threshold for Deactivating Flow Contol for space of
		 * min 1 frame (frame size 1500bytes) in receive fifo
		 */
		if (rqs == ((4096 / 256) - 1)) {
			/*
			 * This violates the above formula because of FIFO size
			 * limit therefore overflow may occur inspite of this.
			 */
			rfd = 0x3;	/* Full-3K */
			rfa = 0x1;	/* Full-1.5K */
		} else if (rqs == ((8192 / 256) - 1)) {
			rfd = 0x6;	/* Full-4K */
			rfa = 0xa;	/* Full-6K */
		} else if (rqs == ((16384 / 256) - 1)) {
			rfd = 0x6;	/* Full-4K */
			rfa = 0x12;	/* Full-10K */
		} else {
			rfd = 0x6;	/* Full-4K */
			rfa = 0x1E;	/* Full-16K */
		}

		clrsetbits_le32(&xgmac->mtl_regs->rxq0_operation_mode,
		                (XGMAC_MTL_RXQ0_OPERATION_MODE_RFD_MASK <<
		                 XGMAC_MTL_RXQ0_OPERATION_MODE_RFD_SHIFT) |
		                (XGMAC_MTL_RXQ0_OPERATION_MODE_RFA_MASK <<
		                 XGMAC_MTL_RXQ0_OPERATION_MODE_RFA_SHIFT),
		                (rfd <<
		                 XGMAC_MTL_RXQ0_OPERATION_MODE_RFD_SHIFT) |
		                (rfa <<
		                 XGMAC_MTL_RXQ0_OPERATION_MODE_RFA_SHIFT));
	}

	/* Configure MAC */

	clrsetbits_le32(&xgmac->mac_regs->rxq_ctrl0,
	                XGMAC_RXQ_CTRL0_RXQ0EN_MASK <<
	                XGMAC_RXQ_CTRL0_RXQ0EN_SHIFT,
	                XGMAC_RXQ_CTRL0_RXQ0EN_ENABLED_DCB <<
	                XGMAC_RXQ_CTRL0_RXQ0EN_SHIFT);



	clrbits_le32(&xgmac->mac_regs->tx_configuration,
	                XGMAC_CONFIGURATION_JD);
	clrsetbits_le32(&xgmac->mac_regs->rx_configuration,
	                XGMAC_CONFIGURATION_GPSLCE |
	                XGMAC_CONFIGURATION_WD |
	                XGMAC_CONFIGURATION_JE,
	                XGMAC_CONFIGURATION_CST |
	                XGMAC_CONFIGURATION_ACS);

	xgmac_write_hwaddr(dev);

	/* Configure DMA */

	/* Enable OSP mode */
	setbits_le32(&xgmac->dma_regs->ch0_tx_control,
	             XGMAC_DMA_CH0_TX_CONTROL_OSP);

	/* RX buffer size. Must be a multiple of bus width */
	clrsetbits_le32(&xgmac->dma_regs->ch0_rx_control,
	                XGMAC_DMA_CH0_RX_CONTROL_RBSZ_MASK <<
	                XGMAC_DMA_CH0_RX_CONTROL_RBSZ_SHIFT,
	                XGMAC_MAX_PACKET_SIZE <<
	                XGMAC_DMA_CH0_RX_CONTROL_RBSZ_SHIFT);

	setbits_le32(&xgmac->dma_regs->ch0_control,
	             XGMAC_DMA_CH0_CONTROL_PBLX8);

	/*
	 * Burst length must be < 1/2 FIFO size.
	 * FIFO size in tqs is encoded as (n / 256) - 1.
	 * Each burst is n * 8 (PBLX8) * 16 (AXI width) == 128 bytes.
	 * Half of n * 256 is n * 128, so pbl == tqs, modulo the -1.
	 */
	pbl = tqs + 1;
	if (pbl > 32)
		pbl = 32;
	clrsetbits_le32(&xgmac->dma_regs->ch0_tx_control,
	                XGMAC_DMA_CH0_TX_CONTROL_TXPBL_MASK <<
	                XGMAC_DMA_CH0_TX_CONTROL_TXPBL_SHIFT,
	                pbl << XGMAC_DMA_CH0_TX_CONTROL_TXPBL_SHIFT);

	clrsetbits_le32(&xgmac->dma_regs->ch0_rx_control,
	                XGMAC_DMA_CH0_RX_CONTROL_RXPBL_MASK <<
	                XGMAC_DMA_CH0_RX_CONTROL_RXPBL_SHIFT,
	                8 << XGMAC_DMA_CH0_RX_CONTROL_RXPBL_SHIFT);

	/* DMA performance configuration */
	val = (2 << XGMAC_DMA_SYSBUS_MODE_RD_OSR_LMT_SHIFT) |
	      XGMAC_DMA_SYSBUS_MODE_EAME | XGMAC_DMA_SYSBUS_MODE_BLEN16 |
	      XGMAC_DMA_SYSBUS_MODE_BLEN8 | XGMAC_DMA_SYSBUS_MODE_BLEN4;
	writel(val, &xgmac->dma_regs->sysbus_mode);

	/* Set up descriptors */
	memset(xgmac->descs, 0, XGMAC_DESCRIPTORS_SIZE);
	for (i = 0; i < XGMAC_DESCRIPTORS_RX; i++) {
		struct xgmac_desc *rx_desc = &(xgmac->rx_descs[i]);
		rx_desc->des0 = (u32)(ulong)(xgmac->rx_dma_buf + (i * XGMAC_MAX_PACKET_SIZE));
		rx_desc->des1 = ((u64)(xgmac->rx_dma_buf + (i * XGMAC_MAX_PACKET_SIZE)) >> 32);
		rx_desc->des3 |= XGMAC_DESC3_OWN | XGMAC_DESC3_BUF1V;
	}
	flush_cache((unsigned long)xgmac->descs, XGMAC_DESCRIPTORS_SIZE);

	//writel(0, &xgmac->dma_regs->ch0_txdesc_list_haddress);
	writel((ulong)xgmac->tx_descs >> 32, &xgmac->dma_regs->ch0_txdesc_list_haddress);
	writel((ulong)xgmac->tx_descs, &xgmac->dma_regs->ch0_txdesc_list_address);
	writel(XGMAC_DESCRIPTORS_TX - 1,
	       &xgmac->dma_regs->ch0_txdesc_ring_length);

	//writel(0, &xgmac->dma_regs->ch0_rxdesc_list_haddress);
	writel((ulong)xgmac->rx_descs >> 32, &xgmac->dma_regs->ch0_rxdesc_list_haddress);
	writel((ulong)xgmac->rx_descs, &xgmac->dma_regs->ch0_rxdesc_list_address);
	writel(XGMAC_DESCRIPTORS_RX - 1,
	       &xgmac->dma_regs->ch0_rxdesc_ring_length);

	/* Enable everything */

	setbits_le32(&xgmac->mac_regs->tx_configuration,
	             XGMAC_CONFIGURATION_TE);
	setbits_le32(&xgmac->mac_regs->rx_configuration,
	             XGMAC_CONFIGURATION_RE);

	setbits_le32(&xgmac->dma_regs->ch0_tx_control,
	             XGMAC_DMA_CH0_TX_CONTROL_ST);
	setbits_le32(&xgmac->dma_regs->ch0_rx_control,
	             XGMAC_DMA_CH0_RX_CONTROL_SR);

	/* TX tail pointer not written until we need to TX a packet */
	/*
	 * Point RX tail pointer at last descriptor. Ideally, we'd point at the
	 * first descriptor, implying all descriptors were available. However,
	 * that's not distinguishable from none of the descriptors being
	 * available.
	 */
	last_rx_desc = (ulong) & (xgmac->rx_descs[(XGMAC_DESCRIPTORS_RX - 1)]);
	writel(last_rx_desc, &xgmac->dma_regs->ch0_rxdesc_tail_pointer);

	xgmac->started = true;

	debug("%s: OK\n", __func__);
	return 0;

err_shutdown_phy:
	phy_shutdown(xgmac->phy);
	xgmac->phy = NULL;
err_stop_resets:
	xgmac_stop_resets(dev);
err_stop_clks:
	xgmac_stop_clks(dev);
err:
	pr_err("%s: FAILED: %d\n", dev->name, ret);
	return ret;
}

void xgmac_stop(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	int i;

	debug("%s(dev=%p):\n", __func__, dev);

	if (!xgmac->started)
		return;
	xgmac->started = false;
	xgmac->reg_access_ok = false;

	/* Disable TX DMA */
	clrbits_le32(&xgmac->dma_regs->ch0_tx_control,
	             XGMAC_DMA_CH0_TX_CONTROL_ST);

	/* Wait for TX all packets to drain out of MTL */
	for (i = 0; i < 1000000; i++) {
		u32 val = readl(&xgmac->mtl_regs->txq0_debug);
		u32 trcsts = (val >> XGMAC_MTL_TXQ0_DEBUG_TRCSTS_SHIFT) &
		             XGMAC_MTL_TXQ0_DEBUG_TRCSTS_MASK;
		u32 txqsts = val & XGMAC_MTL_TXQ0_DEBUG_TXQSTS;
		if ((trcsts != 1) && (!txqsts))
			break;
	}

	/* Turn off MAC TX and RX */
	clrbits_le32(&xgmac->mac_regs->tx_configuration,
	             XGMAC_CONFIGURATION_TE);
	clrbits_le32(&xgmac->mac_regs->rx_configuration,
	             XGMAC_CONFIGURATION_RE);

	/* Wait for all RX packets to drain out of MTL */
	for (i = 0; i < 1000000; i++) {
		u32 val = readl(&xgmac->mtl_regs->rxq0_debug);
		u32 prxq = (val >> XGMAC_MTL_RXQ0_DEBUG_PRXQ_SHIFT) &
		           XGMAC_MTL_RXQ0_DEBUG_PRXQ_MASK;
		u32 rxqsts = (val >> XGMAC_MTL_RXQ0_DEBUG_RXQSTS_SHIFT) &
		             XGMAC_MTL_RXQ0_DEBUG_RXQSTS_MASK;
		if ((!prxq) && (!rxqsts))
			break;
	}

	/* Turn off RX DMA */
	clrbits_le32(&xgmac->dma_regs->ch0_rx_control,
	             XGMAC_DMA_CH0_RX_CONTROL_SR);

	if (xgmac->phy) {
		phy_shutdown(xgmac->phy);
		xgmac->phy = NULL;
	}
	xgmac_stop_resets(dev);
	xgmac_stop_clks(dev);

	debug("%s: OK\n", __func__);
}

#ifdef DEBUG
#define CHECK_LEN		(400)
int analy_packet(uchar *packet, int length)
{
	int block = 0;
	int len = 0;
	int i = 0;

	if(packet[0x0c] == 0x08 && packet[0x0d] == 0x00 && packet[0x2a] == 0x00 && packet[0x2b] == 0x03) {
		len = (packet[0x26]<<8) | packet[0x27];
		block = (packet[0x2c]<<8) | packet[0x2d];
		for(i=0; i<400; i++) {
			if (packet[0x2e + i] != 0x5a) {
				fprintf(stdout, "\nBlock_%d len:%d pos:%d [0x%02x]\n", block, len, 0x2e + i, packet[0x2e + i]);
			}
		}
	} else {
		for(i=0; i<length; i++) {
			if((i+1) % 16 == 0)
				fprintf(stdout, "\n");
			fprintf(stdout, "0x%02x ", packet[i]);
		}
		fprintf(stdout, "\n");
	}
	return 0;
}
#endif

int xgmac_send(struct udevice *dev, void *packet, int length)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	struct xgmac_desc *tx_desc;
	int i;

	debug("%s(dev=%p, packet=%p, length=%d):\n", __func__, dev, packet,
	      length);
#ifdef DEBUG
	analy_packet(packet, length);
#endif
	memcpy(xgmac->tx_dma_buf, packet, length);
	xgmac_flush_buffer(xgmac->tx_dma_buf, XGMAC_MAX_PACKET_SIZE);

	tx_desc = &(xgmac->tx_descs[xgmac->tx_desc_idx]);
	xgmac->tx_desc_idx++;
	xgmac->tx_desc_idx %= XGMAC_DESCRIPTORS_TX;

	tx_desc->des0 = (ulong)xgmac->tx_dma_buf;
	//tx_desc->des1 = 0;
	tx_desc->des1 = (u64)xgmac->tx_dma_buf >> 32;
	tx_desc->des2 = length;
	/*
	 * Make sure that if HW sees the _OWN write below, it will see all the
	 * writes to the rest of the descriptor too.
	 */
	mb();
	tx_desc->des3 = XGMAC_DESC3_OWN | XGMAC_DESC3_FD | XGMAC_DESC3_LD | length;
	xgmac_flush_desc(tx_desc);

	writel((ulong)(tx_desc + 1), &xgmac->dma_regs->ch0_txdesc_tail_pointer);

	for (i = 0; i < 1000000; i++) {
		xgmac_inval_desc(tx_desc);
		if (!(readl(&tx_desc->des3) & XGMAC_DESC3_OWN)) {
			debug("%s: send ok\n", __func__);
			return 0;
		}
		udelay(1);
	}

	debug("%s: TX timeout\n", __func__);

	return -ETIMEDOUT;
}

int xgmac_recv(struct udevice *dev, int flags, uchar **packet)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	struct xgmac_desc *rx_desc;
	int length;

	rx_desc = &(xgmac->rx_descs[xgmac->rx_desc_idx]);
	if (rx_desc->des3 & XGMAC_DESC3_OWN) {
		//debug("%s: RX packet not available\n", __func__);
		return -EAGAIN;
	}

	*packet = xgmac->rx_dma_buf +
	           (xgmac->rx_desc_idx * XGMAC_MAX_PACKET_SIZE);
	length = rx_desc->des3 & 0x7fff;

	xgmac_inval_buffer(*packet, XGMAC_MAX_PACKET_SIZE);
	debug("%s: *packetp=%p, length=%d\n", __func__, *packet, length);

#ifdef DEBUG
	analy_packet(*packet, length);
#endif
	return length;
}


int xgmac_free_pkt(struct udevice *dev, uchar *packet, int length)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	uchar *packet_expected;
	struct xgmac_desc *rx_desc;

	debug("%s(packet=%p, length=%d)\n", __func__, packet, length);

//	memset(packet, 0, length);
	packet_expected = xgmac->rx_dma_buf +
	                  (xgmac->rx_desc_idx * XGMAC_MAX_PACKET_SIZE);
	if (packet != packet_expected) {
		debug("%s: Unexpected packet (expected %p)\n", __func__,
		      packet_expected);
		return -EINVAL;
	}

	xgmac_inval_buffer(packet, XGMAC_MAX_PACKET_SIZE);

	rx_desc = &(xgmac->rx_descs[xgmac->rx_desc_idx]);
	rx_desc->des0 = (u32)(ulong)packet;
	rx_desc->des1 = (u32)((ulong)packet >> 32);
	//rx_desc->des1 = 0;
	rx_desc->des2 = 0;
	/*
	 * Make sure that if HW sees the _OWN write below, it will see all the
	 * writes to the rest of the descriptor too.
	 */
	mb();
	rx_desc->des3 |= XGMAC_DESC3_OWN | XGMAC_DESC3_BUF1V;
	xgmac_flush_desc(rx_desc);

	writel((ulong)rx_desc, &xgmac->dma_regs->ch0_rxdesc_tail_pointer);

	xgmac->rx_desc_idx++;
	xgmac->rx_desc_idx %= XGMAC_DESCRIPTORS_RX;

	return 0;
}

static int xgmac_probe_resources_core(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	int ret;

	debug("%s(dev=%p):\n", __func__, dev);

	xgmac->descs = xgmac_alloc_descs(XGMAC_DESCRIPTORS_TX +
	                               XGMAC_DESCRIPTORS_RX);
	if (!xgmac->descs) {
		debug("%s: xgmac_alloc_descs() failed\n", __func__);
		ret = -ENOMEM;
		goto err;
	}
	xgmac->tx_descs = (struct xgmac_desc *)xgmac->descs;
	xgmac->rx_descs = (xgmac->tx_descs + XGMAC_DESCRIPTORS_TX);
	debug("%s: tx_descs=%p, rx_descs=%p\n", __func__, xgmac->tx_descs,
	      xgmac->rx_descs);

	//xgmac->tx_dma_buf = (void *)noncached_alloc(XGMAC_MAX_PACKET_SIZE,XGMAC_BUFFER_ALIGN);
	xgmac->tx_dma_buf = memalign(XGMAC_BUFFER_ALIGN, XGMAC_MAX_PACKET_SIZE);
	if (!xgmac->tx_dma_buf) {
		debug("%s: memalign(tx_dma_buf) failed\n", __func__);
		ret = -ENOMEM;
		goto err_free_descs;
	}
	debug("%s: rx_dma_buf=%p\n", __func__, xgmac->tx_dma_buf);

	//xgmac->rx_dma_buf = (void *)noncached_alloc(XGMAC_RX_BUFFER_SIZE, XGMAC_BUFFER_ALIGN);
	xgmac->rx_dma_buf = memalign(XGMAC_BUFFER_ALIGN, XGMAC_RX_BUFFER_SIZE);
	if (!xgmac->rx_dma_buf) {
		debug("%s: memalign(rx_dma_buf) failed\n", __func__);
		ret = -ENOMEM;
		goto err_free_tx_dma_buf;
	}
	debug("%s: tx_dma_buf=%p\n", __func__, xgmac->rx_dma_buf);
	eqos_inval_buffer(eqos->rx_dma_buf, EQOS_MAX_PACKET_SIZE * EQOS_DESCRIPTORS_RX);



	debug("%s: OK\n", __func__);
	return 0;


err_free_tx_dma_buf:
	free(xgmac->tx_dma_buf);
err_free_descs:
	xgmac_free_descs(xgmac->descs);
err:

	debug("%s: returns %d\n", __func__, ret);
	return ret;
}

static int xgmac_remove_resources_core(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);

	debug("%s(dev=%p):\n", __func__, dev);

	free(xgmac->rx_dma_buf);
	free(xgmac->tx_dma_buf);
	xgmac_free_descs(xgmac->descs);

	debug("%s: OK\n", __func__);
	return 0;
}

static int xgmac_probe_resources(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	int ret = 0;

	debug("%s(dev=%p):\n", __func__, dev);
	ret = gpio_request_by_name(dev, "phy-reset-gpios", 0,
				   &xgmac->phy_reset_gpio,
				   GPIOD_IS_OUT | GPIOD_IS_OUT_ACTIVE);
	if (ret) {
		debug("%s:no phy-reset-gpios\n", __func__);
	}
	return 0;
}

static int xgmac_remove_resources(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);

	debug("%s: OK\n", __func__);
	if (xgmac->phy_reset_gpio.dev) {
		dm_gpio_free(dev, &xgmac->phy_reset_gpio);
	}
	return 0;
}

static int xgmac_probe(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);
	struct ofnode_phandle_args args;
	int ret;

	debug("%s(dev=%p):\n", __func__, dev);

	xgmac->dev = dev;
	xgmac->config = (void *)dev_get_driver_data(dev);

	xgmac->regs = devfdt_get_addr(dev);
	if (xgmac->regs == FDT_ADDR_T_NONE) {
		pr_err("%s: dev_get_addr() failed\n", dev->name);
		return -ENODEV;
	}
	xgmac->mac_regs = (void *)(xgmac->regs + XGMAC_REGS_BASE);
	xgmac->mtl_regs = (void *)(xgmac->regs + XGMAC_MTL_REGS_BASE);
	xgmac->dma_regs = (void *)(xgmac->regs + XGMAC_DMA_REGS_BASE);

	ret = xgmac_probe_resources_core(dev);
	if (ret < 0) {
		pr_err("%s: xgmac_probe_resources_core() failed: %d\n", dev->name, ret);
		return ret;
	}

	ret = xgmac_probe_resources(dev);
	if (ret < 0) {
		pr_err("%s: xgmac_probe_resources() failed: %d\n", dev->name, ret);
		goto err_remove_resources_core;
	}

	xgmac->mii = mdio_alloc();
	if (!xgmac->mii) {
		pr_err("%s: mdio_alloc() failed\n", dev->name);
		goto err_remove_resources_tegra;
	}
	xgmac->mii->read = xgmac_mdio_read;
	xgmac->mii->write = xgmac_mdio_write;
	xgmac->mii->priv = xgmac;
	strcpy(xgmac->mii->name, dev->name);

	ret = mdio_register(xgmac->mii);
	if (ret < 0) {
		pr_err("%s: mdio_register() failed: %d\n", dev->name, ret);
		goto err_free_mdio;
	}

#if 0
	ret = ofnode_parse_phandle_with_args(
		dev->node_, "hobot,pin-config", NULL, 3, 0, &args);
	if (!ret) {
		struct regmap *regmap;

		regmap = syscon_node_to_regmap(args.node);
		if (IS_ERR(regmap)) {
			pr_err("%s: unable to find regmap (%ld)\n", __func__,
				PTR_ERR(regmap));
			return PTR_ERR(regmap);
		}
		regmap_update_bits(regmap, args.args[0], args.args[1], args.args[2]);
	}

	ret = reset_get_bulk(dev, &xgmac->reset_bulk);
	if (ret) {
		dev_warn(dev, "%s: Can't get reset: %d\n", dev->name, ret);
		goto err_reset_bulk;
	}
	reset_assert_bulk(&xgmac->reset_bulk);
	udelay(1);
	reset_deassert_bulk(&xgmac->reset_bulk);
#endif
	debug("%s: OK\n", __func__);
	return 0;

err_reset_bulk:
err_free_mdio:
	mdio_free(xgmac->mii);
err_remove_resources_tegra:
	xgmac_remove_resources(dev);
err_remove_resources_core:
	xgmac_remove_resources_core(dev);

	debug("%s: returns %d\n", __func__, ret);
	return ret;
}

static int xgmac_remove(struct udevice *dev)
{
	struct xgmac_priv *xgmac = dev_get_priv(dev);

	debug("%s(dev=%p):\n", __func__, dev);

	reset_release_bulk(&xgmac->reset_bulk);
	mdio_unregister(xgmac->mii);
	mdio_free(xgmac->mii);
	xgmac_remove_resources(dev);
	xgmac_probe_resources_core(dev);

	debug("%s: OK\n", __func__);
	return 0;
}

static const struct eth_ops xgmac_ops = {
	.start = xgmac_start,
	.stop = xgmac_stop,
	.send = xgmac_send,
	.recv = xgmac_recv,
	.free_pkt = xgmac_free_pkt,
	.write_hwaddr = xgmac_write_hwaddr,
};

static const struct xgmac_config xgmac_config_data = {
	.reg_access_always_ok = false,
};

static const struct udevice_id xgmac_ids[] = {
    {
        .compatible = "hobot,j6-xgmac",
		.data = (ulong)&xgmac_config_data
    },
    { }
};

U_BOOT_DRIVER(eth_xgmac) = {
	.name = "eth_xgmac",
	.id = UCLASS_ETH,
	.of_match = xgmac_ids,
	.probe = xgmac_probe,
	.remove = xgmac_remove,
	.ops = &xgmac_ops,
	.priv_auto = sizeof(struct xgmac_priv),
	.plat_auto = sizeof(struct eth_pdata),
};
