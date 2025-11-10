#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <poll.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <sys/mman.h>
#include <osal.h>
#include <aarch64/inout.h>
#include <of_fdt.h>

#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"
#include "osal_debug.h"
#include "types.h"

extern __attribute__((__weak__)) const struct scmi_xport_desc scmi_xport_mailbox;
extern __attribute__((__weak__)) const struct scmi_xport_desc scmi_xport_smc;

static int scmi_drv_chan_setup(struct scmi_drv *scmi_driver, bool tx)
{
	struct scmi_chan **cinfo = tx ? &scmi_driver->tx_cinfo : &scmi_driver->rx_cinfo;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	*cinfo = calloc(1, sizeof(struct scmi_chan));
	if (*cinfo == NULL) {
		osal_pr_err("Err, allocate scmi chan failed\n");
		return -ENOMEM;
	}

	(*cinfo)->rx_timeout = (uint32_t)scmi_driver->xport_desc->max_rx_timeout;
	if ((*cinfo)->rx_timeout == 0U)
		(*cinfo)->rx_timeout = 100;

	return scmi_driver->xport_desc->ops->chan_setup(*cinfo, scmi_driver->dev, tx);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void scmi_drv_chan_free(struct scmi_drv *scmi_driver)
{
	if (scmi_driver->rx_cinfo != NULL) {
		scmi_driver->xport_desc->ops->chan_free(scmi_driver->rx_cinfo);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(scmi_driver->rx_cinfo);
	}
	if (scmi_driver->tx_cinfo != NULL) {
		scmi_driver->xport_desc->ops->chan_free(scmi_driver->tx_cinfo);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(scmi_driver->tx_cinfo);
	}
}

static void xfer_put(struct scmi_protocol *proto,
		     struct scmi_xfer *xfer)
{
	// const struct scmi_protocol_instance *pi = ph_to_pi(ph);
	// struct scmi_info *info = handle_to_scmi_info(pi->handle);

	// __scmi_xfer_put(&info->tx_minfo, xfer);
}

/* we only support xfer in serial, not check xfer lock/status/completion for parallel */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int do_xfer(struct scmi_protocol *proto, struct scmi_xfer *xfer)
{
	int ret;
	bool done = false;
	struct scmi_drv *scmi_driver = proto->drv;
	struct scmi_chan *cinfo = scmi_driver->tx_cinfo;
	int timeout_us = (int)(cinfo->rx_timeout) * 1000;

	xfer->hdr.poll_completion = cinfo->poll_completion;
	xfer->hdr.protocol_id = proto->id;

	ret = scmi_driver->xport_desc->ops->send_message(cinfo, xfer);
	if (ret < 0) {
		osal_pr_err("Failed to send message %d\n", ret);
		return ret;
	}

	if (xfer->hdr.poll_completion) {
		if (!scmi_driver->xport_desc->sync_cmds_completed_on_ret) {
			do {
				done = scmi_driver->xport_desc->ops->poll_done(cinfo, xfer);
				if (done)
					break;
				usleep(10);
				timeout_us -= 10;
			} while(timeout_us > 0);
			if (!done) {
				ret = -ETIMEDOUT;
			}
		}
	} else {
		/* interrupt mode, not imple yet */
		osal_pr_warn("SCMI xport not support irq mode now\n");
		delay(10);
	}

	if (ret == 0)
		scmi_driver->xport_desc->ops->fetch_response(cinfo, xfer);

	if (ret == 0 && xfer->hdr.status != 0U)
		ret = (int)xfer->hdr.status;

	if (scmi_driver->xport_desc->ops->mark_txdone != NULL)
		scmi_driver->xport_desc->ops->mark_txdone(cinfo, ret, xfer);

	return ret;
}

static int xfer_get_init(struct scmi_protocol *proto,
			 uint8_t msg_id, size_t tx_size, size_t rx_size,
			 struct scmi_xfer *p)
{
	struct scmi_drv *scmi_driver = proto->drv;

	/* Ensure we have sane transfer sizes */
	if (rx_size > (size_t)scmi_driver->xport_desc->max_msg_size ||
	    tx_size > (size_t)scmi_driver->xport_desc->max_msg_size)
		return -ERANGE;

	p->tx.len = tx_size;
	p->rx.len = (rx_size != 0U) ? rx_size : (size_t)scmi_driver->xport_desc->max_msg_size;
	p->hdr.type = MSG_TYPE_COMMAND;
	p->hdr.id = msg_id;
	p->hdr.poll_completion = false;

	return 0;
}

static void reset_rx_to_maxsz(struct scmi_protocol *proto,
			      struct scmi_xfer *xfer)
{
	xfer->rx.len = (size_t)proto->drv->xport_desc->max_msg_size;
}


static int version_get(struct scmi_protocol *proto, uint32_t *version)
{
	int ret;
	struct scmi_xfer t;

	ret = xfer_get_init(proto, (uint8_t)PROTOCOL_VERSION, 0, sizeof(*version), &t);
	if (ret)
		return ret;

	ret = do_xfer(proto, &t);
	if (ret == 0)
		*version = *(uint32_t *)t.rx.buf;

	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct scmi_xfer_ops xfer_ops = {
	.version_get = version_get,
	.xfer_get_init = xfer_get_init,
	.reset_rx_to_maxsz = reset_rx_to_maxsz,
	.do_xfer = do_xfer,
	.do_xfer_with_response = do_xfer,/* TODO, imple real do_xfer_with_response */
	.xfer_put = xfer_put,
};

struct scmi_msg_resp_domain_name_get {
	uint32_t flags;
	char name[SCMI_MAX_STR_SIZE];
};

static int scmi_common_extended_name_get(struct scmi_protocol *proto,
					 uint8_t cmd_id, uint32_t res_id, char *name,
					 size_t len)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_msg_resp_domain_name_get *resp;

	ret = proto->xfer_ops->xfer_get_init(proto, cmd_id, sizeof(res_id),
				      sizeof(*resp), &t);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	put_unaligned_t(uint32_t, res_id, t.tx.buf);
	resp = (struct scmi_msg_resp_domain_name_get *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (ret == 0)
		strncpy(name, resp->name, len);
out:
	if (ret)
		osal_pr_err("Failed to get extended name - id:%u (ret:%d). Using %s\n",
			 res_id, ret, name);
	return ret;
}

struct scmi_iterator {
	void *msg;
	void *resp;
	struct scmi_xfer t;
	struct scmi_protocol *proto;
	struct scmi_iterator_ops *ops;
	struct scmi_iterator_state state;
	void *priv;
};

static void *scmi_iterator_init(struct scmi_protocol *proto,
				struct scmi_iterator_ops *ops,
				unsigned int max_resources, uint8_t msg_id,
				size_t tx_size, void *priv)
{
	int ret;
	struct scmi_iterator *i;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	i = calloc(1, sizeof(*i));
	if (i == NULL)
		return NULL;

	i->proto = proto;
	i->ops = ops;
	i->priv = priv;

	ret = proto->xfer_ops->xfer_get_init(proto, msg_id, tx_size, 0, &i->t);
	if (ret) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(i);
		return NULL;
	}

	i->state.max_resources = max_resources;
	i->msg = i->t.tx.buf;
	i->resp = i->t.rx.buf;

	return i;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int scmi_iterator_run(void *iter)
{
	int ret = -EINVAL;
	struct scmi_iterator_ops *iops;
	struct scmi_protocol *proto;
	struct scmi_iterator_state *st;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct scmi_iterator *i = iter;

	if (i == NULL || i->ops == NULL || i->proto == NULL)
		return ret;

	iops = i->ops;
	proto = i->proto;
	st = &i->state;

	do {
		iops->prepare_message(i->msg, st->desc_index, i->priv);
		ret = proto->xfer_ops->do_xfer(proto, &i->t);
		if (ret)
			break;

		st->rx_len = i->t.rx.len;
		ret = iops->update_state(st, i->resp, i->priv);
		if (ret)
			break;

		if (st->num_returned > st->max_resources - st->desc_index) {
			osal_pr_err("No. of resources can't exceed %d\n",
				st->max_resources);
			ret = -EINVAL;
			break;
		}

		for (st->loop_idx = 0; st->loop_idx < st->num_returned;
		     st->loop_idx++) {
			ret = iops->process_response(proto, i->resp, st, i->priv);
			if (ret)
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto out;
		}

		st->desc_index += st->num_returned;
		proto->xfer_ops->reset_rx_to_maxsz(proto, &i->t);
		/*
		 * check for both returned and remaining to avoid infinite
		 * loop due to buggy firmware
		 */
	} while (st->num_returned != 0U && st->num_remaining != 0U);

out:
	/* Finalize and destroy iterator */
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(i);

	return ret;
}

struct scmi_msg_get_fc_info {
	uint32_t domain;
	uint32_t message_id;
};

struct scmi_msg_resp_desc_fc {
	uint32_t attr;
#define SUPPORTS_DOORBELL(x)		((x) & BIT(0))
#define DOORBELL_REG_WIDTH(x)		FIELD_GET(GENMASK(2U, 1U), (x))
	uint32_t rate_limit;
	uint32_t chan_addr_low;
	uint32_t chan_addr_high;
	uint32_t chan_size;
	uint32_t db_addr_low;
	uint32_t db_addr_high;
	uint32_t db_set_lmask;
	uint32_t db_set_hmask;
	uint32_t db_preserve_lmask;
	uint32_t db_preserve_hmask;
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void
scmi_common_fastchannel_init(struct scmi_protocol *proto,
			     uint8_t describe_id, uint32_t message_id, uint32_t valid_size,
			     uint32_t domain, void **p_addr,
			     struct scmi_fc_db_info **p_db)
{
	int ret;
	uint32_t flags;
	uint64_t phys_addr;
	uint8_t size;
	void *addr;
	struct scmi_xfer t;
	struct scmi_fc_db_info *db = NULL;
	struct scmi_msg_get_fc_info *info;
	struct scmi_msg_resp_desc_fc *resp;

	if (p_addr == NULL) {
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_out;
	}

	ret = proto->xfer_ops->xfer_get_init(proto, describe_id,
				      sizeof(*info), sizeof(*resp), &t);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_out;

	info = (struct scmi_msg_get_fc_info *)t.tx.buf;
	info->domain = domain;
	info->message_id = message_id;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_out;

	resp = (struct scmi_msg_resp_desc_fc *)t.rx.buf;
	flags = resp->attr;
	size = (uint8_t)resp->chan_size;
	if (size != valid_size) {
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_out;
	}

	phys_addr = resp->chan_addr_low;
	phys_addr |= (uint64_t)resp->chan_addr_high << 32;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	addr = (void *)mmap_device_io(size, (_Uintptrt)phys_addr);
	if (addr == NULL) {
		ret = -EADDRNOTAVAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_out;
	}

	*p_addr = addr;

	if (p_db != NULL && SUPPORTS_DOORBELL(flags) != 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		db = calloc(1, sizeof(*db));
		if (db == NULL) {
			ret = -ENOMEM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_db;
		}

		size = 1U << DOORBELL_REG_WIDTH(flags);
		phys_addr = resp->db_addr_low;
		phys_addr |= (uint64_t)resp->db_addr_high << 32;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		addr = (void *)mmap_device_io(size, phys_addr);
		if (addr == NULL) {
			ret = -EADDRNOTAVAIL;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_db_mem;
		}

		db->addr = addr;
		db->width = (int)size;
		db->set = resp->db_set_lmask;
		db->set |= (uint64_t)resp->db_set_hmask << 32;
		db->mask = resp->db_preserve_lmask;
		db->mask |= (uint64_t)resp->db_preserve_hmask << 32;

		*p_db = db;
	}

	osal_pr_info("Using valid FC for protocol %X [MSG_ID:%u / RES_ID:%u]\n",
		proto->id, message_id, domain);

	return;

err_db_mem:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(db);

err_db:
	*p_addr = NULL;

err_out:
	osal_pr_err("Failed to get FC for protocol %X [MSG_ID:%u / RES_ID:%u] - ret:%d. Using regular messaging.\n",
		 proto->id, message_id, domain, ret);
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SCMI_PROTO_FC_RING_DB(w)			\
do {							\
	uint##w##_t val = 0;					\
							\
	if (db->mask)					\
		val = (uint##w##_t)(in##w((_Uintptrt)db->addr) & db->mask);	\
	out##w((_Uintptrt)db->addr, (uint##w##_t)db->set | val);	\
} while (0)

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void scmi_common_fastchannel_db_ring(struct scmi_fc_db_info *db)
{
	if (db == NULL || db->addr == NULL)
		return;

	if (db->width == 1)
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		SCMI_PROTO_FC_RING_DB(8);
	else if (db->width == 2)
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		SCMI_PROTO_FC_RING_DB(16);
	else if (db->width == 4)
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		SCMI_PROTO_FC_RING_DB(32);
	else /* db->width == 8 */
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		SCMI_PROTO_FC_RING_DB(64);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct scmi_proto_helpers_ops helpers_ops = {
	.extended_name_get = scmi_common_extended_name_get,
	.iter_response_init = scmi_iterator_init,
	.iter_response_run = scmi_iterator_run,
	.fastchannel_init = scmi_common_fastchannel_init,
	.fastchannel_db_ring = scmi_common_fastchannel_db_ring,
};

static bool
scmi_is_protocol_implemented(struct scmi_drv *scmi_driver, uint8_t prot_id)
{
	int i;
	struct scmi_version *rev = &scmi_driver->version;

	if (scmi_driver->proto_supported == NULL)
		return false;

	for (i = 0; i < (int)rev->num_proto; i++)
		if (scmi_driver->proto_supported[i] == prot_id)
			return true;
	return false;
}

static struct scmi_proto_init_array {
	uint32_t proto_id;
	int (*init)(struct scmi_drv *scmi_drv);
	//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
} scmi_proto_inits[] = {
	{ .proto_id = (uint32_t)SCMI_PROTOCOL_POWER, .init = scmi_proto_power_init },
	{ .proto_id = (uint32_t)SCMI_PROTOCOL_SYSTEM, .init = scmi_proto_system_init },
	{ .proto_id = (uint32_t)SCMI_PROTOCOL_PERF, .init = scmi_proto_perf_init },
	{ .proto_id = (uint32_t)SCMI_PROTOCOL_CLOCK, .init = scmi_proto_clock_init },
	{ .proto_id = (uint32_t)SCMI_PROTOCOL_SENSOR, .init = scmi_sensors_protocol_init },
	{ .proto_id = (uint32_t)SCMI_PROTOCOL_RESET, .init = scmi_proto_reset_init },
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct of_device_id scmi_of_match[] = {
	{ .compatible = "arm,scmi-smc", .data = &scmi_xport_smc},
	{ .compatible = "hobot,scmi", .data = &scmi_xport_mailbox},
	{},
};

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],  ## violation reason SYSSW_V_8.4_02
//coverity[HIS_CCM:SUPPRESS],  ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS],  ## violation reason SYSSW_V_HIS_STMT_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int scmi_drv_init(struct platform_device *pdev)
{
	bool matched = false;
	int ret, i, match_num = (int)ARRAY_SIZE(scmi_of_match);
	struct scmi_drv *scmi_driver;
	struct device_node *child, *np = pdev->dev.of_node;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	scmi_driver = calloc(1, sizeof(struct scmi_drv));
	if (scmi_driver == NULL) {
		osal_pr_err("%s, Fail to alloc scmi_drv\n", __func__);
		return -ENOMEM;
	}

	scmi_driver->dev = &pdev->dev;
	for (i = 0; i < match_num; i++) {
		if (scmi_of_match[i].data != NULL  && of_device_is_compatible(np,scmi_of_match[i].compatible) != 0) {
			matched = true;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			scmi_driver->xport_desc = scmi_of_match[i].data;
			break;
		}
	}
	if (!matched) {
		osal_pr_err("%s, Fail to get xport desc, expect name %s\n",
			__func__, of_node_full_name(np));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(scmi_driver);
		scmi_driver = NULL;
		return -ENOENT;
	}

	scmi_driver->xfer_ops = &xfer_ops;
	scmi_driver->hops = &helpers_ops;

	ret = scmi_drv_chan_setup(scmi_driver, true);
	if (ret == 0) {
		ret = scmi_drv_chan_setup(scmi_driver, false);
		if (ret != 0 && ret != -ENODEV) {
			osal_pr_err("SCMI: Failed to setup rx chan\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto free_chan;
		}
	} else {
		osal_pr_err("SCMI: Failed to setup tx chan\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto free_drv;
	}

	ret = scmi_proto_base_init(scmi_driver);
	if (ret) {
		osal_pr_err("%s, fail to init base proto, %d\n", __func__, ret);
		return ret;
	}

	for_each_available_child_of_node(np, child) {
		uint32_t prot_num = (uint32_t)ARRAY_SIZE(scmi_proto_inits);
		uint32_t prot_id;

		if (of_property_read_u32(child, "reg", &prot_id))
			continue;

		if (!scmi_is_protocol_implemented(scmi_driver, (uint8_t)prot_id)) {
			osal_pr_err("SCMI protocol %d not implemented\n",
				prot_id);
			continue;
		}
		for (i = 0; i < (int)prot_num; i++) {
			if (scmi_proto_inits[i].proto_id == prot_id) {
				scmi_proto_inits[i].init(scmi_driver);
				break;
			}
		}
		if (i == (int)prot_num)
			osal_pr_warn("SCMI protocol %d init func not ready\n", prot_id);
	}

	platform_set_drvdata(pdev, scmi_driver);

	osal_pr_info("scmi drv init success\n");

	return 0;
free_chan:
	scmi_drv_chan_free(scmi_driver);
free_drv:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(scmi_driver);

	return ret;
}
