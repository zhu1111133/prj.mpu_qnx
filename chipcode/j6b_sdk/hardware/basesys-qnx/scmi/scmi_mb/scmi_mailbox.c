#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/mman.h>
#include <aarch64/inout.h>
#include <osal.h>

#include "../common/include/scmi_common.h"
#include "../common/include/scmi_protocol.h"

#define PL320_BASE_SIZE 0x40UL	/**< Mailbox base register size */

#define IPCMxSOURCE(m) (PL320_BASE_SIZE * (m) + 0UL)	/**< Mailbox source register address */
#define IPCMxDSET(m) (PL320_BASE_SIZE * (m) + 0x004UL)	/**< Mailbox dest register address */
#define IPCMxDCLEAR(m) (PL320_BASE_SIZE * (m) + 0x008)	/**< Mailbox clear register address */
#define IPCMxDSTATUS(m) (PL320_BASE_SIZE * (m) + 0x00C)	/**< Mailbox status register address */
#define IPCMxMODE(m) (PL320_BASE_SIZE * (m) + 0x010)	/**< Mailbox mode register address */
#define IPCMxMSET(m) (PL320_BASE_SIZE * (m) + 0x014UL)	/**< Mailbox mask set register address */
#define IPCMxMCLEAR(m) (PL320_BASE_SIZE * (m) + 0x018)	/**< Mailbox mask clean register address */
#define IPCMxMSTATUS(m) (PL320_BASE_SIZE * (m) + 0x01C)	/**< Mailbox mask status register address */
#define IPCMxSEND(m) (PL320_BASE_SIZE * (m) + 0x020UL)	/**< Mailbox send register address */
#define IPCMxDR(m, dr) (PL320_BASE_SIZE * (m) + ((dr)*4) + 0x024)	/**< Mailbox data register address */

#define PL320_INT_OFF (0x800)	/**< Mailbox interrupt register address */
#define PL320_INT_SIZE (0x8)	/**< Mailbox interrupt register size */

#define IPCMMISx(m) (PL320_INT_OFF + PL320_INT_SIZE * (m) + 0)	/**< Mailbox Masked Interrupt Status Register */
#define IPCMRISx(m) (PL320_INT_OFF + PL320_INT_SIZE * (m) + 0x4) /**< Mailbox Raw Interrupt Status Registers */

#define CHAN_MASK(n) ((unsigned int)1 << (n))	/**< Mailbox channel mask */
#define SCMI_VERSION_MAGIC (0xdead0001U)

/**
 * @struct scmi_mailbox
 * Structure representing a SCMI mailbox transport
 * @NO{S15E03C01}
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct scmi_mailbox {
	struct scmi_chan *cinfo; /**< Mailbox channel information */
	struct scmi_shm *shmem; /**< Mailbox share memory */
	osal_mutex_t shm_lock; /**< Mailbox share memory lock */
	void __iomem *base; /**< Mailbox register base address */
	uint32_t tx_chn_id; /**< Mailbox tx channel index */
	uint32_t rx_chn_id; /**< Mailbox rx channel index */
	uint32_t version; /**< Mailbox version magic */
};

/**
 * @NO{S15E03C01U}
 * @ASIL{B}
 * @brief: Initialize mailbox channel
 *
 * @param[in] scmi_mb: Scmi channel info
 * @param[in] np: Channel device tree node
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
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
		return (int32_t)PTR_ERR(scmi_mb->base);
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

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	out32((_Uintptrt)scmi_mb->base + (_Uintptrt)IPCMxSOURCE(scmi_mb->tx_chn_id), 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	out32((_Uintptrt)scmi_mb->base + (_Uintptrt)IPCMxSOURCE(scmi_mb->tx_chn_id),  CHAN_MASK(scmi_mb->tx_chn_id));
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	out32((_Uintptrt)scmi_mb->base + (_Uintptrt)IPCMxDSET(scmi_mb->tx_chn_id), CHAN_MASK(scmi_mb->rx_chn_id));

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	out32((_Uintptrt)scmi_mb->base + (_Uintptrt)IPCMxMSET(scmi_mb->tx_chn_id),
				CHAN_MASK(scmi_mb->tx_chn_id) | CHAN_MASK(scmi_mb->rx_chn_id));

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t scmi_mb_shm_chan_init(struct scmi_mailbox *scmi_mb)
{
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	writel(0U, (void *)((uintptr_t)scmi_mb->shmem));

	return 0;
}

/**
 * @NO{S15E03C01U}
 * @ASIL{B}
 * @brief: Setup mailbox and channels
 *
 * @param[in] cinfo: Scmi channel info
 * @param[in] dev: Channel device
 * @param[in] tx: Channel is tx or not
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int scmi_mb_chan_setup(struct scmi_chan *cinfo, struct device *dev, bool tx)
{
	struct scmi_mailbox *scmi_mb;
	struct device_node *np;
	struct resource res;
	resource_size_t size;
	int32_t ret;

	if (!tx)
		return -ENODEV;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	scmi_mb = calloc(1, sizeof(*scmi_mb));
	if (scmi_mb == NULL)
		return -ENOMEM;

	np = of_parse_phandle(dev->of_node, "shmem", 0);
	if (of_device_is_compatible(np, "arm,scmi-shmem") == 0) {
		of_node_put(np);
		osal_pr_err("Faile to get scmi shmem\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(scmi_mb);
		scmi_mb = NULL;
		return -ENXIO;
	}

	ret = of_address_to_resource(np, 0, &res);
	of_node_put(np);
	if (ret != 0) {
		osal_pr_err("failed to get scmi tx shared memory\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(scmi_mb);
		scmi_mb = NULL;
		return ret;
	}

	size = resource_size(&res);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	scmi_mb->shmem = osal_iomap(res.start, size);
	if (scmi_mb->shmem == NULL) {
		osal_pr_err("%s, failed to remap scmi tx shmem\n", __func__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(scmi_mb);
		scmi_mb = NULL;
		return -EADDRNOTAVAIL;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	scmi_mb->version = readl((void *)((uintptr_t)scmi_mb->shmem + 8U));
	if (scmi_mb->version == SCMI_VERSION_MAGIC)
		ret = scmi_mb_shm_chan_init(scmi_mb);
	else
		ret = scmi_mb_chan_init(scmi_mb, dev->of_node);

	if (ret != 0) {
		osal_pr_err("%s, failed to initialize scmi_mb channel\n", __func__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(scmi_mb);
		scmi_mb = NULL;
		return ret;
	}

	cinfo->poll_completion = true;

	scmi_mb->cinfo = cinfo;
	osal_mutex_init(&scmi_mb->shm_lock);
	cinfo->trans_info = scmi_mb;

	return 0;
}

/**
 * @NO{S15E03C01U}
 * @ASIL{B}
 * @brief: Free a channel
 *
 * @param[in] p: Scmi channel info
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int scmi_mb_chan_free(void *p)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct scmi_chan *cinfo = p;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	if (scmi_mb == NULL)
		return 0;

	osal_iounmap(scmi_mb->base);
	osal_iounmap(scmi_mb->shmem);

	cinfo->trans_info = NULL;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(scmi_mb);

	return 0;
}

/**
 * @NO{S15E03C01U}
 * @ASIL{B}
 * @brief: Callback to send a message
 *
 * @param[in] cinfo: Structure representing a SCMI channel information
 * @param[in] xfer: Structure representing a message flow
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int scmi_mb_send_message(struct scmi_chan *cinfo,
			    struct scmi_xfer *xfer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	/*
	 * Channel will be released only once response has been
	 * surely fully retrieved, so after .mark_txdone()
	 */
	osal_mutex_lock(&scmi_mb->shm_lock);
	shm_tx_prepare(scmi_mb->shmem, xfer, cinfo);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (scmi_mb->version == SCMI_VERSION_MAGIC) {
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		writel(0x1U, (void *)(_Uintptrt)(scmi_mb->shmem));
	} else {
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS] ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		writel(0x1U, (void *)((uintptr_t)scmi_mb->base + (uintptr_t)IPCMxSEND(scmi_mb->tx_chn_id)));
	}

	return 0;
}

/**
 * @NO{S15E03C01U}
 * @ASIL{B}
 * @brief: Callback to fetch response
 *
 * @param[in] cinfo: Structure representing a SCMI channel information
 * @param[in] xfer: Structure representing a message flow
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void scmi_mb_fetch_response(struct scmi_chan *cinfo,
			       struct scmi_xfer *xfer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	shm_fetch_response(scmi_mb->shmem, xfer);
}

/**
 * @NO{S15E03C01U}
 * @ASIL{B}
 * @brief: Callback to mark tx as done
 *
 * @param[in] cinfo: Structure representing a SCMI channel information
 * @param[in] ret: Result of ransfer
 * @param[in] __unused: unused argument
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void scmi_mb_mark_txdone(struct scmi_chan *cinfo, int ret,
			    struct scmi_xfer *__unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct scmi_mailbox *scmi_mb = cinfo->trans_info;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (scmi_mb->version != SCMI_VERSION_MAGIC)
		out32((_Uintptrt)scmi_mb->base + (_Uintptrt)IPCMxSEND(scmi_mb->tx_chn_id), 0);

	osal_mutex_unlock(&scmi_mb->shm_lock);
}

/**
 * @NO{S15E03C01U}
 * @ASIL{B}
 * @brief: Callback to poll transfer status
 *
 * @param[in] cinfo: Structure representing a SCMI channel information
 * @param[in] xfer: Structure representing a message flow
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static bool
scmi_mb_poll_done(struct scmi_chan *cinfo, struct scmi_xfer *xfer)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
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

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_02
const struct scmi_xport_desc scmi_xport_mailbox = {
	.ops = &scmi_mb_ops,
	.max_rx_timeout = 1000,
	.max_msg = 20,
	.max_msg_size = SCMI_MAX_MSG_SIZE,
	.sync_cmds_completed_on_ret = (bool)false,
};
