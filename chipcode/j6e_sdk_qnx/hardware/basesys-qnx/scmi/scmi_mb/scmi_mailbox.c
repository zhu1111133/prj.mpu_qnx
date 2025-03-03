
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>
#include <aarch64/inout.h>
#include <osal.h>

#include "../common/include/scmi_common.h"
#include "../common/include/scmi_protocol.h"

#define PL320_MAX_CHANS 16
#define PL320_CHAN_OFF 16
#define PL320_BASE_SIZE 0x40

#define IPCMxSOURCE(m) (PL320_BASE_SIZE * (m) + 0)
#define IPCMxDSET(m) (PL320_BASE_SIZE * (m) + 0x004)
#define IPCMxDCLEAR(m) (PL320_BASE_SIZE * (m) + 0x008)
#define IPCMxDSTATUS(m) (PL320_BASE_SIZE * (m) + 0x00C)
#define IPCMxMODE(m) (PL320_BASE_SIZE * (m) + 0x010)
#define IPCMxMSET(m) (PL320_BASE_SIZE * (m) + 0x014)
#define IPCMxMCLEAR(m) (PL320_BASE_SIZE * (m) + 0x018)
#define IPCMxMSTATUS(m) (PL320_BASE_SIZE * (m) + 0x01C)
#define IPCMxSEND(m) (PL320_BASE_SIZE * (m) + 0x020)
#define IPCMxDR(m, dr) (PL320_BASE_SIZE * (m) + ((dr)*4) + 0x024)

#define PL320_INT_OFF (0x800)
#define PL320_INT_SIZE (0x8)

#define IPCMMISx(m) (PL320_INT_OFF + PL320_INT_SIZE * (m) + 0)
#define IPCMRISx(m) (PL320_INT_OFF + PL320_INT_SIZE * (m) + 0x4)

#define CHAN_MASK(n) (1 << (n))

struct scmi_mailbox {
	struct scmi_chan *cinfo;
	struct scmi_shm *shmem;
	osal_mutex_t shm_lock;
	void __iomem *base;
	uint32_t tx_chn_id;
	uint32_t rx_chn_id;
};

static int32_t scmi_mb_chan_init(struct scmi_mailbox *scmi_mb, struct device_node *np)
{
	int32_t ret;
	struct resource res;

	ret = of_address_to_resource(np, 0, &res);
	if (ret < 0) {
		osal_pr_warn("get pl320 mem resource fail, reg is %d\n", ret);
		return ret;
	}

	scmi_mb->base = osal_iomap(res.start, res.end - res.start);
	if (IS_ERR(scmi_mb->base)) {
		osal_pr_err("%s, failed to remap mb addr\n", __func__);
		return PTR_ERR(scmi_mb->base);
	}

	ret = of_property_read_u32_index(np, "channel", 0, &scmi_mb->tx_chn_id);
	if (ret) {
		osal_pr_err("Failed to read tx channel values from device tree\n");
		return ret;
	}
	ret = of_property_read_u32_index(np, "channel", 1, &scmi_mb->rx_chn_id);
	if (ret) {
		osal_pr_err("Failed to read tx channel values from device tree\n");
		return ret;
	}

	out32((_Uintptrt)scmi_mb->base + IPCMxSOURCE(scmi_mb->tx_chn_id), 0);
	out32((_Uintptrt)scmi_mb->base + IPCMxSOURCE(scmi_mb->tx_chn_id), CHAN_MASK(scmi_mb->tx_chn_id));
	out32((_Uintptrt)scmi_mb->base + IPCMxDSET(scmi_mb->tx_chn_id), CHAN_MASK(scmi_mb->rx_chn_id));

	out32((_Uintptrt)scmi_mb->base + IPCMxMSET(scmi_mb->tx_chn_id),
				CHAN_MASK(scmi_mb->tx_chn_id) | CHAN_MASK(scmi_mb->rx_chn_id));

	return 0;
}

static int scmi_mb_chan_setup(struct scmi_chan *cinfo, struct device *dev, bool tx)
{
	struct scmi_mailbox *scmi_mb;
	struct device_node *np;
	struct resource res;
	resource_size_t size;
	int32_t ret;

	if (!tx)
		return -ENODEV;

	scmi_mb = calloc(1, sizeof(*scmi_mb));
	if (!scmi_mb)
		return -ENOMEM;

	ret = scmi_mb_chan_init(scmi_mb, dev->of_node);
	if (ret) {
		osal_pr_err("%s, failed to initialize scmi_mb channel\n", __func__);
		return ret;
	}

	np = of_parse_phandle(dev->of_node, "shmem", 0);
	if (!of_device_is_compatible(np, "arm,scmi-shmem")) {
		of_node_put(np);
		osal_pr_err("Faile to get scmi shmem\n");
		return -ENXIO;
	}

	ret = of_address_to_resource(np, 0, &res);
	of_node_put(np);
	if (ret) {
		osal_pr_err("failed to get scmi tx shared memory\n");
		return ret;
	}

	size = resource_size(&res);
	scmi_mb->shmem = osal_iomap(res.start, size);
	if (!scmi_mb->shmem) {
		osal_pr_err("%s, failed to remap scmi tx shmem\n", __func__);
		return -EADDRNOTAVAIL;
	}

	cinfo->poll_completion = true;

	scmi_mb->cinfo = cinfo;
	osal_mutex_init(&scmi_mb->shm_lock);
	cinfo->trans_info = scmi_mb;

	return 0;
}

static int scmi_mb_chan_free(void *p)
{
	struct scmi_chan *cinfo = p;
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	if (!scmi_mb)
		return 0;

	osal_iounmap(scmi_mb->base);
	osal_iounmap(scmi_mb->shmem);

	cinfo->trans_info = NULL;
	free(scmi_mb);

	return 0;
}

static int scmi_mb_send_message(struct scmi_chan *cinfo,
			    struct scmi_xfer *xfer)
{
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	/*
	 * Channel will be released only once response has been
	 * surely fully retrieved, so after .mark_txdone()
	 */
	osal_mutex_lock(&scmi_mb->shm_lock);
	shm_tx_prepare(scmi_mb->shmem, xfer, cinfo);
	out32((_Uintptrt)scmi_mb->base + IPCMxSEND(scmi_mb->tx_chn_id), 0x1);

	return 0;
}

static void scmi_mb_fetch_response(struct scmi_chan *cinfo,
			       struct scmi_xfer *xfer)
{
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	shm_fetch_response(scmi_mb->shmem, xfer);
}

static void scmi_mb_mark_txdone(struct scmi_chan *cinfo, int ret,
			    struct scmi_xfer *__unused)
{
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	out32((_Uintptrt)scmi_mb->base + IPCMxSEND(scmi_mb->tx_chn_id), 0);

	osal_mutex_unlock(&scmi_mb->shm_lock);
}

static bool
scmi_mb_poll_done(struct scmi_chan *cinfo, struct scmi_xfer *xfer)
{
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	return shm_poll_done(scmi_mb->shmem, xfer);
}

static const struct scmi_xport_ops scmi_mb_ops = {
	.chan_setup = scmi_mb_chan_setup,
	.chan_free = scmi_mb_chan_free,
	.send_message = scmi_mb_send_message,
	.mark_txdone = scmi_mb_mark_txdone,
	.fetch_response = scmi_mb_fetch_response,
	.poll_done = scmi_mb_poll_done,
};

const struct scmi_xport_desc scmi_mailbox = {
	.ops = &scmi_mb_ops,
	.max_rx_timeout = 1000,
	.max_msg = 20,
	.max_msg_size = SCMI_MAX_MSG_SIZE,
	.sync_cmds_completed_on_ret = false,
};
