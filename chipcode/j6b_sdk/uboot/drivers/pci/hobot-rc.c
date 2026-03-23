// SPDX-License-Identifier: GPL-2.0
/*
 * Hobot J6x PCIe driver: detect PCIe mode and setup EP PERST.
 *
 * Copyright (C) 2023 Horizon Robotics Inc.
 */

#include <common.h>
#include <command.h>
#include <dm.h>
#include <asm/io.h>
#include <dm/device_compat.h>
#include <pci.h>
#include <init.h>
#include <pci_ep.h>
#include <pcie_hobot.h>
#include "../pci_endpoint/hobot-pcie.h"

static int rc_pcie_addr_map(const struct udevice *udev, pci_dev_t bdf, uint offset, void **addrp)
{
	struct hobot_pcie *hdev = dev_get_priv(udev);
	uint32_t bus = PCI_BUS(bdf);
	uint32_t dev = PCI_DEV(bdf);
	uint32_t fun = PCI_FUNC(bdf);
	uint32_t busdev;
	int32_t type;

	if (bus == hdev->first_busno && dev == 0) {
		*addrp = hdev->dbi_base + offset;
		return 0;
	}

	busdev = PCIE_ATU_BUS(bus) | PCIE_ATU_DEV(dev) | PCIE_ATU_FUNC(fun);
	if (bus == (hdev->first_busno + 1)) {
		type = PCIE_ATU_TYPE_CFG0;
	} else {
		type = PCIE_ATU_TYPE_CFG1;
	}

	hobot_pcie_outbound_setup(hdev, 0, 0, type, hdev->outbound_phys, busdev, 0x2000);
	*addrp = hdev->outbound_base + offset;
	return 0;
}

static int pcie_hobot_read_config(const struct udevice *bus, pci_dev_t bdf,
				 uint offset, ulong *valuep, enum pci_size_t size)
{
	return pci_generic_mmap_read_config(bus, rc_pcie_addr_map, bdf, offset, valuep, size);
}

static int pcie_hobot_write_config(const struct udevice *bus, pci_dev_t bdf,
				  uint offset, ulong value, enum pci_size_t size)
{
	return pci_generic_mmap_write_config(bus, rc_pcie_addr_map, bdf, offset, value, size);
}

static void rc_cfg_setup(struct hobot_pcie *hdev)
{
	u32 val;

	/*set version*/
	dbi_writeb(hdev, PCI_REVISION_ID, HOBOT_PCIE_EP_REV_ID);
	dbi_writew(hdev, PCI_CLASS_DEVICE, PCI_CLASS_BRIDGE_PCI);
	dbi_writeb(hdev, PCI_INTERRUPT_PIN, PCI_INTERRUPT_INTA);

	/* Setup RC BARs */
	dbi_writel(hdev, PCI_BASE_ADDRESS_0, 0x00000004);
	dbi_writel(hdev, PCI_BASE_ADDRESS_1, 0x00000000);

	/* Setup interrupt pins */
	val = dbi_readl(hdev, PCI_INTERRUPT_LINE);
	val &= 0xffff00ff;
	val |= 0x00000100;
	dbi_writel(hdev, PCI_INTERRUPT_LINE, val);

	/* Setup bus numbers */
	val = dbi_readl(hdev, PCI_PRIMARY_BUS);
	val &= 0xff000000;
	val |= 0x00ff0100;
	dbi_writel(hdev, PCI_PRIMARY_BUS, val);

	/* Setup command register */
	val = dbi_readl(hdev, PCI_COMMAND);
	val &= 0xffff0000;
	val |= PCI_COMMAND_IO | PCI_COMMAND_MEMORY |
			PCI_COMMAND_MASTER | PCI_COMMAND_SERR;
	dbi_writel(hdev, PCI_COMMAND, val);

	// TODO(yuqiang): check why
	dbi_writel(hdev, PCI_BASE_ADDRESS_0, 0);

	/* Program correct class for RC */
	dbi_writew(hdev, PCI_CLASS_DEVICE, PCI_CLASS_BRIDGE_PCI);

	// TODO(yuqiang): check direct speed change
	val = dbi_readl(hdev, GEN2_CTRL_OFF);
	val |= DIRECT_SPEED_CHANGE;
	dbi_writel(hdev, GEN2_CTRL_OFF, val);
}

static int rc_hw_init(struct hobot_pcie *hdev)
{
	rc_cfg_setup(hdev);
	return 0;
}

static int hobot_rc_probe(struct udevice *dev)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);
	int ret = 0;

	hdev->udev = dev;
	hdev->first_busno = dev_seq(dev);
	hobot_fdt_init(hdev);
	ret = hobot_pcie_init(hdev, 1);
	if (ret < 0) {
		dev_err(dev, "hobot rc init failed .\n");
		hobot_fdt_deinit(hdev);
		return ret;
	}

	ret = rc_hw_init(hdev);
	if (ret < 0) {
		dev_err(dev, "rc hw init failed .\n");
		hobot_fdt_deinit(hdev);
		return ret;
	}
	printf("hobot pcie probe success !\n");
	hobot_fdt_deinit(hdev);
	return 0;
}

int hobot_rc_remove(struct udevice *dev)
{
	struct hobot_pcie *hdev = dev_get_priv(dev);

	hobot_pcie_release(hdev);
	return 0;
}

static const struct dm_pci_ops hobot_rc_ops = {
	.read_config	= pcie_hobot_read_config,
	.write_config	= pcie_hobot_write_config,
};

static const struct udevice_id hobot_rc_of_match[] = {
	{ .compatible = "hobot,pcie-rc" },
	{ }
};

U_BOOT_DRIVER(hobot_pci) = {
	.name			= "hobot-pci",
	.id				= UCLASS_PCI,
	.of_match		= hobot_rc_of_match,
	.ops			= &hobot_rc_ops,
	.probe			= hobot_rc_probe,
	.remove         = hobot_rc_remove,
	.priv_auto  = sizeof(struct hobot_pcie),
};

