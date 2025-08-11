/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Horizon Robotics j6x PCIe EP controller driver
 *
 * Copyright 2023 Horizon Robotics, Inc.
 *
 */

#include <common.h>
#include <command.h>
#include <init.h>
#include <asm/io.h>
#include <linux/io.h>
#include <linux/delay.h>
#include <dm.h>
#include <errno.h>
#include <pci.h>
#include <pci_ep.h>
#include <asm/global_data.h>
#include <dm/device_compat.h>
#include <linux/sizes.h>
#include <linux/log2.h>
#include <pcie_hobot.h>
#include "hobot-pcie.h"

DECLARE_GLOBAL_DATA_PTR;

static int g_boot_ctrl_idx = -1;

static int hobot_write_header(struct hobot_pcie *hdev, uint fn,
			     struct pci_ep_header *hdr)
{
	if (NULL == hdr) {
		dev_err(hdev->udev, "invalid pcie header.\n");
		return -EINVAL;
	}
	dbi_writew(hdev, PCI_VENDOR_ID, hdr->vendorid);
	dbi_writew(hdev, PCI_DEVICE_ID, hdr->deviceid);
	dbi_writeb(hdev, PCI_REVISION_ID, hdr->revid);
	dbi_writew(hdev, PCI_CLASS_DEVICE, (hdr->baseclass_code << 8) | hdr->subclass_code);
	dbi_writeb(hdev, PCI_INTERRUPT_PIN, hdr->interrupt_pin);
	return 0;
}

static int ep_write_header(struct udevice *dev, uint fn,
			     struct pci_ep_header *hdr)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	return hobot_write_header(hdev, fn, hdr);
}

static int hobot_read_header(struct hobot_pcie *hdev, uint fn,
			     struct pci_ep_header *hdr)
{
	if (NULL == hdr) {
		dev_err(hdev->udev, "invalid pcie header.\n");
		return -EINVAL;
	}
	hdr->vendorid = dbi_readw(hdev, PCI_VENDOR_ID);
	hdr->deviceid = dbi_readw(hdev, PCI_DEVICE_ID);
	hdr->revid    = dbi_readb(hdev, PCI_REVISION_ID);
	hdr->subclass_code = dbi_readb(hdev, PCI_CLASS_DEVICE);
	hdr->baseclass_code = dbi_readb(hdev, PCI_CLASS_CODE);
	hdr->interrupt_pin = dbi_readb(hdev, PCI_INTERRUPT_PIN);
	return 0;
}
static int ep_read_header(struct udevice *dev, uint func_num,
			       struct pci_ep_header *hdr)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	return hobot_read_header(hdev, func_num, hdr);
}

static int ep_set_bar(struct udevice *dev, uint fn, struct pci_bar *ep_bar)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);
	int ret = 0;

	ret = hobot_pcie_bar_setup(hdev, fn, ep_bar);
	if (ret < 0) {
		return ret;
	}
	memcpy(&hdev->bar[ep_bar->barno], ep_bar, sizeof(struct pci_bar));
	return 0;
}

static int ep_read_bar(struct udevice *dev, uint func_num,
			    struct pci_bar *bar, enum pci_barno barno)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	memcpy(bar, &hdev->bar[barno], sizeof(struct pci_bar));
	return 0;
}


int32_t ep_msi_config(struct hobot_pcie *hdev, u8 func_no, uint interrupts)
{
    u16 val;
    u32 reg;
    u32 cap_offset;

    cap_offset = hdev->cap.msi + hobot_pcie_func_offset(func_no);

    reg = cap_offset + PCI_MSI_FLAGS;
    val = dbi_readw(hdev, reg);
    val &= ~PCI_MSI_FLAGS_QMASK;
    val |= (__ilog2_u32(interrupts) << 1) & PCI_MSI_FLAGS_QMASK;
    dbi_writew(hdev, reg, val);

    return 0;
}

static int ep_set_msi(struct udevice *dev, uint fn, uint interrupts)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	return ep_msi_config(hdev, fn, interrupts);
}

static int ep_map_addr(struct udevice *dev, uint func_num,
            phys_addr_t addr, u64 pci_addr, size_t size)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	return hobot_pci_map(hdev, func_num, &addr, pci_addr, size);
}

static int ep_unmap_addr(struct udevice *dev, uint func_num, phys_addr_t addr)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	return hobot_pci_unmap(hdev, addr);
}

int32_t ep_raise_msi(struct hobot_pcie *hdev, u8 func_no, u8 id)
{
	u32 aligned_offset;
	u16 msg_ctrl, msg_data;
	u32 msg_addr_lower, msg_addr_upper, reg;
	u64 msg_addr;
	bool has_upper;
	int32_t ret;
	u32 cap_offset = 0;
	uint64_t msi_phys = 0;
	void __iomem *msi_addr = NULL;

	cap_offset = hdev->cap.msi + hobot_pcie_func_offset(func_no);

	/* Raise MSI per the PCI Local Bus Specification Revision 3.0, 6.8.1. */
	reg = cap_offset + PCI_MSI_FLAGS;
	msg_ctrl = dbi_readw(hdev, reg);
	has_upper = !!(msg_ctrl & PCI_MSI_FLAGS_64BIT);
	reg = cap_offset + PCI_MSI_ADDRESS_LO;
	msg_addr_lower = dbi_readl(hdev, reg);
	if (has_upper) {
		reg = cap_offset + PCI_MSI_ADDRESS_HI;
		msg_addr_upper = dbi_readl(hdev, reg);
		reg = cap_offset + PCI_MSI_DATA_64;
		msg_data = dbi_readw(hdev, reg);
	} else {
		msg_addr_upper = 0;
		reg = cap_offset + PCI_MSI_DATA_32;
		msg_data = dbi_readw(hdev, reg);
	}
	aligned_offset = msg_addr_lower & (PAGE_SIZE - 1);
	msg_addr = ((u64)msg_addr_upper) << 32 |
			(msg_addr_lower & ~aligned_offset);
	ret = hobot_pci_map(hdev, func_no, &msi_phys, msg_addr, PAGE_SIZE);
	if (ret) {
		dev_err(hdev->udev, "map msg_addr failed .\n");
		return ret;
	}

	msi_addr = ioremap(msi_phys, 0x1000);
	if (NULL == msi_addr) {
		dev_err(hdev->udev, "map msi phy failed .\n");
		ret = -ENOMEM;
		goto err_umap_msi_phys;
	}

	msg_data |= id;
	writel(msg_data, msi_addr + aligned_offset);

	iounmap(msi_addr);
err_umap_msi_phys:
	hobot_pci_unmap(hdev, msi_phys);
	return ret;
}

int32_t ep_raise_msix_doorbell(struct hobot_pcie *hdev, u8 func_no, u16 id)
{
	u32 msg_data = 0x0;

	if (func_no != 0) {
		msg_data |= 0x1 << PCIE_MSIX_DOORBELL_VF_ACTIVE;
		msg_data |= (func_no - 1) << PCIE_MSIX_DOORBELL_VF_ID;
	}

	msg_data |= id;
	dbi_writel(hdev, PCIE_MSIX_DOORBELL, msg_data);
	return 0;
}

static int ep_raise_irq(struct udevice *dev, uint func_num,
		enum pci_ep_irq_type type, uint interrupt_num)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	if(PCI_EP_IRQ_MSI == type) {
		return ep_raise_msi(hdev, func_num, interrupt_num);
	} else if (PCI_EP_IRQ_MSIX == type) {
		return ep_raise_msix_doorbell(hdev, func_num, interrupt_num);
	}

	return 0;
}

static int ep_start(struct udevice *dev)
{
	ltssm_enable(dev_get_priv(dev));
	return 0;
}

static int ep_stop(struct udevice *dev)
{
	ltssm_disable(dev_get_priv(dev));
	return 0;
}

static struct pci_ep_ops hobot_ep_ops = {
	.write_header = ep_write_header,
	.read_header  = ep_read_header,
	.set_bar      = ep_set_bar,
	.read_bar     = ep_read_bar,
	.set_msi      = ep_set_msi,
	.map_addr     = ep_map_addr,
	.unmap_addr   = ep_unmap_addr,
	.raise_irq    = ep_raise_irq,
	.start        = ep_start,
	.stop         = ep_stop,
};

static struct pci_ep_header hobot_ep_header = {
	.vendorid = HOBOT_PCIE_EP_VID,
	.deviceid = HOBOT_PCIE_EP_PF_DID,
	.revid    = HOBOT_PCIE_EP_REV_ID,
	.subclass_code  = 0xf,
	.baseclass_code = 0xf,
	.interrupt_pin  = PCI_INTERRUPT_INTA,
};


static int32_t bar_resource_init(struct hobot_pcie *hdev, int bar_id)
{
	struct pci_bar *bar = &hdev->bar[bar_id];
	char bar_region_str[16] = {0};
	ofnode node;
	int offset = 0;
	char path[128] = {0};
	int ret = 0;

	ret = snprintf(path, 128, "/soc/%s/fun0", hdev->udev->name);
	if (ret < 0) {
		printf("failed set path name \n");
		return -1;
	}
	node = ofnode_path(path);
	bar->barno = bar_id;
	bar->flags = PCI_BASE_ADDRESS_SPACE_MEMORY;
	if (BAR_2 == bar_id || BAR_4 == bar_id) {
		bar->flags |= PCI_BASE_ADDRESS_MEM_TYPE_64;
	}
	snprintf(bar_region_str, sizeof(bar_region_str) - 1, "bar%d-region", bar_id);
	offset = fdtdec_lookup_phandle(gd->fdt_blob, ofnode_to_offset(node), bar_region_str);
	if (offset < 0) {
		printf("can't get %s offset: %d \n", bar_region_str, offset);
		return -1;
	}
	if (!fdt_node_check_compatible(gd->fdt_blob, offset, "hobot-ep-bar-res-list")) {
		bar->size = fdtdec_get_uint64(gd->fdt_blob, offset, "size", 0);
		bar->phys_addr = fdtdec_get_addr(gd->fdt_blob, offset, "reg");
	} else {
		bar->phys_addr = fdtdec_get_addr_size(gd->fdt_blob, offset, "reg", (u64 *)(unsigned long)&bar->size);
	}
	bar->phys_addr = round_down(bar->phys_addr, bar->size);
	dev_dbg(hdev->udev, "bar%d, bar->phys_addr: %llx, bar_size: %lx\n", bar_id, bar->phys_addr, bar->size);
	return 0;
}

static int32_t bar_init(struct hobot_pcie *hdev)
{
	int i = 0, ret = 0;

	for (i = 0; i < PCI_STD_NUM_BARS; i++) {
		if (BAR_0 == i || BAR_3 == i || BAR_5 == i) {
			continue;
		}
		ret = bar_resource_init(hdev, i);
		if (ret < 0) {
			printf("bar resource init failed .\n");
			return -1;
		}
		ret = hobot_pcie_bar_setup(hdev, 0, &hdev->bar[i]);
		if (ret < 0) {
			dev_err(hdev->udev, "BAR%d set failed .\n", i);
			return ret;
		}
	}

	return 0;
}

static int32_t bar_reinit(struct hobot_pcie *hdev)
{
	int i = 0, ret = 0;

	for (i = 0; i < PCI_STD_NUM_BARS; i++) {
		if (BAR_0 == i || BAR_3 == i || BAR_5 == i) {
			continue;
		}
		ret = hobot_pcie_bar_setup(hdev, 0, &hdev->bar[i]);
		if (ret < 0) {
			dev_err(hdev->udev, "BAR%d set failed .\n", i);
			return ret;
		}
	}

	return 0;
}

static int32_t reserved_bar_init(struct hobot_pcie *hdev)
{
    int32_t i;

	dev_dbg(hdev->udev, "sizeof rbar: %x\n", (u32)sizeof(struct reserved_bar));
	hdev->rbar = (struct reserved_bar *)ioremap(hdev->bar[RESERVED_BAR_ID].phys_addr, 0x1000);
	if (NULL == hdev->rbar) {
		dev_err(hdev->udev, "ioremap %lx failed \n", (unsigned long)hdev->rbar);
		return -1;
	}

    /* write BAR CPU address */
    for (i = 0; i < BAR_MAX_NUM; i++) {
        dev_dbg(hdev->udev, "BAR%d physics addr: 0x%llx\n", i, hdev->bar[i].phys_addr);
        hdev->rbar->bar_iova[i] = hdev->bar[i].phys_addr;
    }

    hdev->rbar->dma.alloced_chan = 0xff;
    hdev->rbar->dma_bar_id = 1;
    hdev->rbar->dma_bar_offset = 0x80000; ///< 0x34280000
	flush_dcache_all();

    return 0;
}

static void ep_dma_init(struct hobot_pcie *hdev)
{
	int i = 0;

	for (i = 0; i < DMA_MAX_CHANNEL; i++) {
		dma_writel(hdev, HDMA_EN_OFF_WRCH(i), HDMA_EN_ENABLE);
		dma_writel(hdev, HDMA_EN_OFF_RDCH(i), HDMA_EN_ENABLE);
	}
}


static int32_t ep_hw_init(struct hobot_pcie *hdev)
{
	int ret = 0;

	hobot_write_header(hdev, 0, &hobot_ep_header);
	ep_msi_config(hdev, 0, HOBOT_PCIE_MSI_SIZE);
	ep_dma_init(hdev);
	ret = bar_init(hdev);
	if (ret < 0) {
		dev_err(hdev->udev, "bar init failed .\n");
		return ret;
	}

	ret = reserved_bar_init(hdev);
	if (ret < 0) {
		dev_err(hdev->udev, "reserved bar init failed .\n");
		return ret;
	}
	return 0;
}

static int32_t ep_hw_reinit(struct hobot_pcie *hdev)
{
	int ret = 0;

	hobot_write_header(hdev, 0, &hobot_ep_header);
	ep_msi_config(hdev, 0, HOBOT_PCIE_MSI_SIZE);
	ep_dma_init(hdev);
	ret = bar_reinit(hdev);
	if (ret < 0) {
		dev_err(hdev->udev, "bar init failed .\n");
		return ret;
	}

	ret = reserved_bar_init(hdev);
	if (ret < 0) {
		dev_err(hdev->udev, "reserved bar init failed .\n");
		return ret;
	}
	return 0;
}

enum cmd_enum {
    READY = 1,   ///< ep ready to receive data
    BOOT,        ///< rc let ep to boot
};

static int pcieboot(struct hobot_pcie *hdev)
{
    int ret = 0;

	dcache_disable();
	hdev->rbar->download_mode = READY;
    while (1) {
        if (ctrlc()) {
            printf("Abort .\n");
            return 0;
        }

		if (BOOT != hdev->rbar->download_mode) {
			mdelay(10);
			continue;
		}

		dcache_enable();
        ret = run_command("run bootpcie", 0);
        if (ret) {
            printf("boot failed !\n");
            return ret;
        }
    }

	return 0;
}

int hobot_ep_reinit(int ctrl_idx)
{
	struct uclass *uc;
	struct udevice *dev;
	struct hobot_pcie *hdev = NULL, *tmp = NULL;
	int ret = 0;

	uclass_id_foreach_dev(UCLASS_PCI_EP, dev, uc) {
		tmp = dev_get_priv(dev);
		if (tmp->ctl_index == ctrl_idx) {
			hdev = tmp;
			break;
		}
	}

	if (NULL == hdev) {
		printf("can't find idx %d device \n", ctrl_idx);
		return -EINVAL;
	}
	ret = hobot_ctrl_init(hdev);
	if (ret < 0) {
		pr_err("ctrl init failed .\n");
		return ret;
	}

	ret = ep_hw_reinit(hdev);
	if (ret < 0) {
		dev_err(dev, "ep hw init failed .\n");
		hobot_fdt_deinit(hdev);
		return ret;
	}
	return 0;
}

static int hobot_ep_probe(struct udevice *dev)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);
	int ret = 0;

	hdev->udev = dev;
	dev_info(dev, "entry hobot ep probe .\n");
	hdev->first_busno = dev_seq(dev);
	hobot_fdt_init(hdev);
	ret = hobot_pcie_init(hdev, 0);
	if (ret < 0) {
		dev_err(dev, "hobot ep init failed .\n");
		hobot_fdt_deinit(hdev);
		return ret;
	}

	ret = ep_hw_init(hdev);
	if (ret < 0) {
		dev_err(dev, "ep hw init failed .\n");
		hobot_fdt_deinit(hdev);
		return ret;
	}
	hobot_pcie_unblock_cfg_request(hdev);

	hobot_fdt_deinit(hdev);
	dev_info(dev, "hobot ep probe success .\n");
	if (hdev->ctl_index == g_boot_ctrl_idx) {
		pcieboot(hdev);
	}
	return 0;
}

static int hobot_ep_remove(struct udevice *dev)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	hobot_pcie_release(hdev);
	return 0;
}

const struct udevice_id hobot_ep_of_match[] = {
	{ .compatible = "hobot,pcie-ep" },
	{ }
};

U_BOOT_DRIVER(hobot_ep) = {
	.name	= "hobot-ep",
	.id	= UCLASS_PCI_EP,
	.of_match = hobot_ep_of_match,
	.ops = &hobot_ep_ops,
	.probe = hobot_ep_probe,
	.remove = hobot_ep_remove,
	.priv_auto	= sizeof(struct hobot_pcie),
};

int pcieload(int idx)
{
	g_boot_ctrl_idx = idx;
    pci_ep_init();

    return CMD_RET_SUCCESS;
}

int pci_ep_write_cfg(struct udevice *dev, uint32_t off, uint32_t val, int size)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	switch (size) {
	case 1:
		dbi_writeb(hdev, off, val & 0xff);
		break;
	case 2:
		if (off & 0x1) {
			dev_err(dev, "addr not align for 2 bytes\n");
			return -EINVAL;
		}
		dbi_writew(hdev, off, val & 0xffff);
		break;
	case 4:
		if (off & 0x3) {
			dev_err(dev, "addr not align for 4 bytes\n");
			return -EINVAL;
		}
		dbi_writel(hdev, off, val);
		break;
	default:
		dev_err(dev, "unsupported size .\n");
		return -EINVAL;
	}
	return 0;
}

int pci_ep_read_cfg(struct udevice *dev, uint32_t off, int size)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);
	u32 val = 0;

	switch (size) {
	case 1:
		val = dbi_readb(hdev, off);
		printf("offset: %08x -> val: %02x\n", off, val);
		break;
	case 2:
		if (off & 0x1) {
			dev_err(dev, "addr not align for 2 bytes\n");
			return -EINVAL;
		}
		val = dbi_readw(hdev, off);
		printf("offset: %08x -> val: %04x\n", off, val);
		break;
	case 4:
		if (off & 0x3) {
			dev_err(dev, "addr not align for 4 bytes\n");
			return -EINVAL;
		}
		val = dbi_readl(hdev, off);
		printf("offset: %08x -> val: %08x\n", off, val);
		break;
	default:
		dev_err(dev, "unsupported size .\n");
		return -EINVAL;
	}
	return 0;
}

int pci_ep_list_cfg(struct udevice *dev, uint32_t start, uint32_t len)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);
	int i = 0;

	if (start & 0x3) {
		dev_err(dev, "addr not align for 4 bytes\n");
		return -EINVAL;
	}

	for (i = 0; i < len; i += 4) {
		if ((i % 16) == 0) {
			if (i) {
				printf("\n");
			}
			printf("%08x: %08x", start + i, dbi_readl(hdev, start + i));
			continue;
		}
		printf(" %08x", dbi_readl(hdev, start + i));
	}
	printf("\n");
	return 0;
}
