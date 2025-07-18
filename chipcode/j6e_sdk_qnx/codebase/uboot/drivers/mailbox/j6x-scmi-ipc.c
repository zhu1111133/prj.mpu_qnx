// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) STMicroelectronics 2019 - All Rights Reserved
 */

#include <common.h>
#include <dm.h>
#include <log.h>
#include <mailbox-uclass.h>
#include <malloc.h>
#include <asm/io.h>
#include <dm/device_compat.h>
#include <linux/bitops.h>

#define PL320_MAX_CHANS		16
#define PL320_CHAN_OFF		16
#define PL320_BASEREG_SIZE	0x40

#define IPCMxSOURCE(x)		(PL320_BASEREG_SIZE * (x) + 0)
#define IPCMxDSET(x)		(PL320_BASEREG_SIZE * (x) + 0x004)
#define IPCMxDCLEAR(x)		(PL320_BASEREG_SIZE * (x) + 0x008)
#define IPCMxDSTATUS(x)		(PL320_BASEREG_SIZE * (x) + 0x00C)
#define IPCMxMODE(x)		(PL320_BASEREG_SIZE * (x) + 0x010)
#define IPCMxMSET(x)		(PL320_BASEREG_SIZE * (x) + 0x014)
#define IPCMxMCLEAR(x)		(PL320_BASEREG_SIZE * (x) + 0x018)
#define IPCMxMSTATUS(x)		(PL320_BASEREG_SIZE * (x) + 0x01C)
#define IPCMxSEND(x)		(PL320_BASEREG_SIZE * (x) + 0x020)
#define IPCMxDR(x, dr)		(PL320_BASEREG_SIZE * (x) + ((dr) * 4) + 0x024)

#define PL320_INTREG_OFF	(0x800)
#define PL320_INTREG_SIZE	(0x8)

#define IPCMMISx(x)		(PL320_INTREG_SIZE * (x) + 0)
#define IPCMRISx(x)		(PL320_INTREG_SIZE * (x) + 0x004)

#define CHAN_MASK(n)		(1 << (n))

struct j6x_scmi_ipc {
	void __iomem *reg_base;
	u32 n_chans;
	u32 chans[PL320_MAX_CHANS];
};

static int j6x_scmi_ipc_recv(struct mbox_chan *chan, void *data);

static int j6x_scmi_ipc_request(struct mbox_chan *chan)
{
	struct j6x_scmi_ipc *ipcc = dev_get_priv(chan->dev);
	uint32_t id = chan->id;

	dev_dbg(chan->dev, "chan=%p\n", chan);

	if (id >= ipcc->n_chans) {
		dev_err(chan->dev, "failed to request channel: %d\n", id);
		return -EINVAL;
	}

	writel_relaxed(0, ipcc->reg_base + IPCMxSOURCE(ipcc->chans[id]));
	writel_relaxed(CHAN_MASK(ipcc->chans[id]),
		ipcc->reg_base + IPCMxSOURCE(ipcc->chans[id]));
	writel_relaxed(CHAN_MASK(ipcc->chans[id] - PL320_CHAN_OFF),
		ipcc->reg_base + IPCMxDSET(ipcc->chans[id]));
	writel_relaxed(CHAN_MASK(ipcc->chans[id]) |
		CHAN_MASK(ipcc->chans[id] - PL320_CHAN_OFF),
		ipcc->reg_base + IPCMxMSET(ipcc->chans[id]));

	return 0;
}

static int j6x_scmi_ipc_free(struct mbox_chan *chan)
{
	dev_dbg(chan->dev, "chan=%p\n", chan);

	return 0;
}

static int j6x_scmi_ipc_send(struct mbox_chan *chan, const void *data)
{
	int32_t ret;
	struct j6x_scmi_ipc *ipcc = dev_get_priv(chan->dev);

	dev_dbg(chan->dev, "chan=%p, data=%p\n", chan, data);

	if (readl(ipcc->reg_base + IPCMxSEND(ipcc->chans[chan->id]))) {
		dev_warn(chan->dev, "channel %ld busy, try to recovery\n", chan->id);
		ret = j6x_scmi_ipc_recv(chan, NULL);
		if (ret != 0)
			return -EBUSY;
	}

	writel_relaxed(0x1, ipcc->reg_base + IPCMxSEND(ipcc->chans[chan->id]));

	return 0;
}

static int j6x_scmi_ipc_recv(struct mbox_chan *chan, void *data)
{
	struct j6x_scmi_ipc *ipcc = dev_get_priv(chan->dev);

	dev_dbg(chan->dev, "chan=%p, data=%p\n", chan, data);

	if (!(readl_relaxed(ipcc->reg_base + IPCMxSEND(ipcc->chans[chan->id]))
		& BIT(1)))
		return -ENODATA;
	writel_relaxed(0, ipcc->reg_base + IPCMxSEND(ipcc->chans[chan->id]));

	return 0;
}

static int j6x_scmi_ipc_probe(struct udevice *dev)
{
	struct j6x_scmi_ipc *ipcc = dev_get_priv(dev);
	fdt_addr_t addr;
	int32_t ret;
	int32_t i;

	dev_dbg(dev, "\n");

	addr = dev_read_addr(dev);
	if (addr == FDT_ADDR_T_NONE)
		return -EINVAL;

	ipcc->reg_base = (void __iomem *)addr;

	ret = ofnode_read_size(dev->node_, "channel");
	if (ret < 0) {
		pr_err("Failed to get channel!!!\n");
		return -EINVAL;
	}
	ipcc->n_chans = ret / sizeof(u32);

	if (ofnode_read_u32_array(dev->node_, "channel",
		ipcc->chans, ipcc->n_chans) < 0) {
		pr_err("Failed to read channel values from device tree\n");
		return -EINVAL;
	}

	for (i = 0; i < ipcc->n_chans; i++) {
		if (ipcc->chans[i] < PL320_CHAN_OFF) {
			pr_err("invalid mailbox:%d\n", ipcc->chans[i]);
			return -EINVAL;
		}
	}

	return 0;
}

static const struct udevice_id j6x_scmi_ipc_ids[] = {
	{ .compatible = "hobot,j6x-scmi-ipc" },
	{ }
};

struct mbox_ops j6x_scmi_ipc_mbox_ops = {
	.request = j6x_scmi_ipc_request,
	.rfree = j6x_scmi_ipc_free,
	.send = j6x_scmi_ipc_send,
	.recv = j6x_scmi_ipc_recv,
};

U_BOOT_DRIVER(j6x_scmi_ipc) = {
	.name = "j6x_scmi_ipc",
	.id = UCLASS_MAILBOX,
	.of_match = j6x_scmi_ipc_ids,
	.probe = j6x_scmi_ipc_probe,
	.priv_auto	= sizeof(struct j6x_scmi_ipc),
	.ops = &j6x_scmi_ipc_mbox_ops,
};
