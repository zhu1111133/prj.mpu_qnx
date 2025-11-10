/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Horizon Robotics j6x PCIe driver
 *
 * Copyright 2023 Horizon Robotics, Inc.
 *
 */

#ifndef __INCLUDE_PCIE_HOBOT_H__
#define __INCLUDE_PCIE_HOBOT_H__
#include <common.h>
#include <asm/io.h>
#include <linux/bitops.h>
#include <pci_ep.h>
 
#define BAR_MAX_NUM    6
#define EP_PMSI_NUM    32
#define DMA_MAX_CHANNEL 8
#define HOBOT_PCIE_DMA_ELEMENT_SIZE 8
#define HOBOT_PCIE_OUTBOUND_SIZE    48
struct ep_status {
	u32 status;
};

struct dma_ele_desc {
    union {
        struct {
            //LSB
            uint32_t    CB          :1;    // 0
            uint32_t    reserved    :1;    // 1
            uint32_t    LLP         :1;    // 2
            uint32_t    LIE         :1;    // 3
            uint32_t    RIE         :1;    // 4
            //MSB
        };
        uint32_t raw;
    } ctrl;
    uint32_t size;
    uint32_t src_low;
    uint32_t src_high;
    uint32_t dest_low;
    uint32_t dest_high;
};

struct dma_eles {
    struct dma_ele_desc rchan[DMA_MAX_CHANNEL][HOBOT_PCIE_DMA_ELEMENT_SIZE + 1]; /* last element for end */
    struct dma_ele_desc wchan[DMA_MAX_CHANNEL][HOBOT_PCIE_DMA_ELEMENT_SIZE + 1];
};

struct dma_info {
	uint32_t				alloced_chan; /**< channel alloced in function */
	struct dma_eles			eles; /**< Link-list elements for DMA controller */
};

struct pmsi_info {
	uint32_t data; /**< PMSI data */
	uint32_t uirq_id; /**< each pMSI need id for RC2EP or EP2EP UIRQ */
};

struct reserved_bar {
	uint32_t			fun_type; /**< refer hobot_pcie_fun_type */
	uint32_t			download_mode; /**< download mode in u-boot */
	uint32_t			dev_status; /**< device status */
	uint32_t			domain; /**< domain id */
	uint32_t			bus; /**< bus id */
	uint64_t			bar_iova[BAR_MAX_NUM];  /**< IOVA of BAR */
	uint32_t			dma_bar_offset;  /**< DMA register offset in BAR */
	uint32_t			dma_bar_id; /**< DMA register BAR ID */
	uint32_t			pmsi_bar_offset; /**< PMSI register offset in BAR */
	uint32_t			pmsi_bar_id; /**< PMSI register BAR ID */
	struct dma_info		dma; /**< DMA information */
	struct pmsi_info	pmsi[EP_PMSI_NUM]; /**< pMSI information: RC/EP -> EP */
	uint32_t			apb_bar_offset;
	uint32_t			apb_bar_id;
};

struct cap_offset {
    u8 pm;
    u8 msi;
    u8 msix;
    u8 exp;
    u16 vc;
    u16 rebar;
    u16 vfrebar;
    u16 aer;
    u16 sriov;
    u16 ptm;
    u16 rasdp;
    u16 rasdes;
    u16 ptmrex;
    u16 pl16ecs;
};

struct outbound_info {
	uint64_t    pci_phys;
	uint32_t    size;
	uint64_t    local_phys;
};

struct hobot_pcie {
	int ctl_index;
	int first_busno;
	struct udevice *udev;
	ofnode old_node;
	void __iomem *apb_base;
	void __iomem *hsi_base;
	void __iomem *dbi_base;
	void __iomem *dbi2_base;
	void __iomem *atu_base;
	void __iomem *apb_phy_base;
	void __iomem *outbound_base;
	uint64_t outbound_phys;
	uint64_t outbound_size;
	unsigned long *ob_window_map;
	struct outbound_info *ob;
	struct pci_bar bar[BAR_MAX_NUM];
	uint32_t version;
	uint32_t is_rc;
	uint32_t link_gen;
	uint32_t num_lanes;
	uint32_t num_ibws;
	uint32_t num_obws;
	struct cap_offset cap;
	volatile struct reserved_bar *rbar;
};

static inline u32 dbi_readl(struct hobot_pcie *hdev, u32 reg)
{
	return readl(hdev->dbi_base + reg);
}

static inline u16 dbi_readw(struct hobot_pcie *hdev, u32 reg)
{
	return readw(hdev->dbi_base + reg);
}

static inline u8 dbi_readb(struct hobot_pcie *hdev, u32 reg)
{
	return readb(hdev->dbi_base + reg);
}

static inline void dbi_writel(struct hobot_pcie *hdev, u32 reg, u32 val)
{
	writel(val, hdev->dbi_base + reg);
}

static inline void dbi_writew(struct hobot_pcie *hdev, u32 reg, u16 val)
{
	writew(val, hdev->dbi_base + reg);
}

static inline void dbi_writeb(struct hobot_pcie *hdev, u32 reg, u8 val)
{
	writeb(val, hdev->dbi_base + reg);
}

static inline u32 dbi2_readl(struct hobot_pcie *hdev, u32 reg)
{
	return readl(hdev->dbi2_base + reg);
}

static inline void dbi2_writel(struct hobot_pcie *hdev, u32 reg, u32 val)
{
	writel(val, hdev->dbi2_base + reg);
}

static inline u32 apb_readl(struct hobot_pcie *hdev, u32 reg)
{
	return readl(hdev->apb_base + reg);
}

static inline void apb_writel(struct hobot_pcie *hdev, u32 reg, u32 val)
{
	writel(val, hdev->apb_base + reg);
}

static inline u32 atu_readl(struct hobot_pcie *hdev, u32 reg)
{
	return readl(hdev->atu_base + reg);
}

static inline void atu_writel(struct hobot_pcie *hdev, u32 reg, u32 val)
{
	writel(val, hdev->atu_base + reg);
}

static inline u32 hsi_readl(struct hobot_pcie *hdev, u32 reg)
{
	return readl(hdev->hsi_base + reg);
}

static inline void hsi_writel(struct hobot_pcie *hdev, u32 reg, u32 val)
{
	writel(val, hdev->hsi_base + reg);
}

static inline u32 apb_phy_readl(struct hobot_pcie *hdev, u32 reg)
{
	return readl(hdev->apb_phy_base + reg);
}

static inline void apb_phy_writel(struct hobot_pcie *hdev, u32 reg, u32 val)
{
	writel(val, hdev->apb_phy_base + reg);
}

static inline int32_t hobot_pcie_is_rc(struct hobot_pcie *hdev)
{
    return hdev->is_rc;
}


#endif
