// SPDX-License-Identifier: GPL-2.0
/*
 * Hobot PCIe EP cmd: pcie ep command
 *
 * Copyright (C) 2023 Horizon Robotics Inc.
 */

#include <common.h>
#include <bootretry.h>
#include <cli.h>
#include <command.h>
#include <console.h>
#include <dm.h>
#include <dm/device_compat.h>
#include <init.h>
#include <asm/processor.h>
#include <asm/io.h>
#include <pci.h>
#include <pci_ep.h>

extern int pci_ep_write_cfg(struct udevice *dev, uint32_t off, uint32_t val, int size);
extern int pci_ep_read_cfg(struct udevice *dev, uint32_t start, int size);
extern int pci_ep_list_cfg(struct udevice *dev, uint32_t start, uint32_t len);
extern int hobot_ep_reinit(int ctrl_idx);

static int pciep_list_all_devices(void)
{
	struct uclass *uc;
	struct udevice *dev;
	struct pci_ep_header hdr;
	int ret = 0;

	uclass_id_foreach_dev(UCLASS_PCI_EP, dev, uc) {
		ret = pci_ep_read_header(dev, 0, &hdr);
		if (ret < 0) {
			dev_err(dev, "get ep header failed .\n");
			return ret;
		}
		printf("Seq   VendorId   DeviceId   Device Class       Sub-Class\n");
		printf("________________________________________________________\n");
		printf("%d   0x%.4x     0x%.4x     %-23s 0x%.2x\n", dev_seq(dev), 
				hdr.vendorid, hdr.deviceid, pci_class_str(hdr.baseclass_code), hdr.subclass_code);
	}

	return 0;
}

static int do_pciep(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	struct udevice *dev;
	char cmd = 'e';
	u64 args[16] = {0};
	int i = 0, ret = 0, size = 0;

	if (argc <= 1) {
		pci_ep_init();
		ret = CMD_RET_SUCCESS;
		goto exit;
	}

	i = 2;
	while (i < argc) {
		args[i] = hextoul(argv[i], NULL);
		pr_debug("args[%d]: %llx\n", i, args[i]);
		i++;
	}

	cmd = argv[1][0];
	if ('e' == cmd) {
		if (3 == argc) {
			hobot_ep_reinit((int)args[2]);
			ret = CMD_RET_SUCCESS;
			goto exit;
		}
		pci_ep_init();
		pciep_list_all_devices();
		ret = CMD_RET_SUCCESS;
		goto exit;
	}

	if (argc <= 2) {
		goto usage;
	}

	ret = uclass_get_device_by_seq(UCLASS_PCI_EP, args[2], &dev);
	if (ret || (NULL == dev)) {
		printf("can't find seq %lld device .\n", args[2]);
		ret = CMD_RET_FAILURE;
		goto exit;
	}

	dev_dbg(dev, "find device.\n");
	switch (cmd) {
	case 'm':  ///< map pci addr
		ret = pci_ep_map_addr(dev, 0, args[3], args[4], args[5]);
		break;
	case 'i':  ///< raise irq
		ret = pci_ep_raise_irq(dev, 0, args[3], args[4]);
		break;
	case 'w':
		size = cmd_get_data_size(argv[1], 4);
		ret = pci_ep_write_cfg(dev, args[3], args[4], size);
		break;
	case 'r':
		size = cmd_get_data_size(argv[1], 4);
		ret = pci_ep_read_cfg(dev, args[3], size);
		break;
	case 'l':
		ret = pci_ep_list_cfg(dev, args[3], args[4]);
		break;
	default:
		goto usage;
	}

	if (ret < 0) {
		goto usage;
	}
exit:
	return ret;
 usage:
	return CMD_RET_USAGE;
}

#ifdef CONFIG_SYS_LONGHELP
static char pciep_help_text[] =
	"pci enum\n"
	"    - Enumerate PCI EP devices\n"
	"pci map seq local_addr target_addr size\n"
	"    - map local addr to target addr(outbound)\n"
	"pci irq seq [2:msi|3:msix] irqnum\n"
	"    - raise irq to rc\n"
	"pci write seq address value\n"
	"    - write to CFG address\n"
	"pci read seq address\n"
	"    - read from CFG address\n"
	"pci list seq address len\n"
	"    - read from CFG address";
#endif
U_BOOT_CMD(
	pciep,	6,	1,	do_pciep,
	"list and access PCI Configuration Space", pciep_help_text
);

extern int pcieload(int ctl_idx);
static int do_pcieload(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	unsigned int ctrl = 0;

	if (2 == argc) {
		ctrl = simple_strtoul(argv[1], NULL, 16);
	}

	return pcieload(ctrl);
}

static char pcieload_help_text[] = "pcieload [0/1] point to controller index";

U_BOOT_CMD(
	pcieload,	5,	1,	do_pcieload,
	"pcie load image", pcieload_help_text
);
