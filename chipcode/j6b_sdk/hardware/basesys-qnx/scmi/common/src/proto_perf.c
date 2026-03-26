#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <types.h>

#include "aarch64/inout.h"
#include "hb_hwctrl_ioctl.h"
#include "osal_debug.h"
#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"
#include "../../scmi_inter.h"

#define MAX_OPPS		16

enum scmi_performance_protocol_cmd {
	PERF_DOMAIN_ATTRIBUTES = 0x3,
	PERF_DESCRIBE_LEVELS = 0x4,
	PERF_LIMITS_SET = 0x5,
	PERF_LIMITS_GET = 0x6,
	PERF_LEVEL_SET = 0x7,
	PERF_LEVEL_GET = 0x8,
	PERF_NOTIFY_LIMITS = 0x9,
	PERF_NOTIFY_LEVEL = 0xa,
	PERF_DESCRIBE_FASTCHANNEL = 0xb,
	PERF_DOMAIN_NAME_GET = 0xc,
};

struct scmi_opp {
	uint32_t perf;
	uint32_t power;
	uint32_t trans_latency_us;
};

struct scmi_perf_set_level {
	uint32_t domain;
	uint32_t level;
};

enum {
	PERF_FC_LEVEL,
	PERF_FC_LIMIT,
	PERF_FC_MAX,
};

struct scmi_msg_resp_perf_attributes {
	uint16_t num_domains;
	uint16_t flags;
#define POWER_SCALE_IN_MILLIWATT(x)	((x) & BIT(0))
#define POWER_SCALE_IN_MICROWATT(x)	((x) & BIT(1))
	uint32_t stats_addr_low;
	uint32_t stats_addr_high;
	uint32_t stats_size;
};

struct scmi_msg_resp_perf_domain_attributes {
	uint32_t flags;
#define SUPPORTS_SET_LIMITS(x)		((x) & BIT(31))
#define SUPPORTS_SET_PERF_LVL(x)	((x) & BIT(30))
#define SUPPORTS_PERF_LIMIT_NOTIFY(x)	((x) & BIT(29))
#define SUPPORTS_PERF_LEVEL_NOTIFY(x)	((x) & BIT(28))
#define SUPPORTS_PERF_FASTCHANNELS(x)	((x) & BIT(27))
#define SUPPORTS_EXTENDED_NAMES(x)	((x) & BIT(26))
	uint32_t rate_limit_us;
	uint32_t sustained_freq_khz;
	uint32_t sustained_perf_level;
	char name[SCMI_MAX_STR_SIZE];
};

struct scmi_msg_perf_describe_levels {
	uint32_t domain;
	uint32_t level_index;
};

struct scmi_msg_resp_perf_describe_levels {
	uint16_t num_returned;
	uint16_t num_remaining;
	struct {
		uint32_t perf_val;
		uint32_t power;
		uint16_t transition_latency_us;
		uint16_t reserved;
	} opp[];
};

struct perf_dom_info {
	bool set_limits;
	bool set_perf;
	bool perf_limit_notify;
	bool perf_level_notify;
	bool perf_fastchannels;
	uint32_t opp_count;
	uint32_t sustained_freq_khz;
	uint32_t sustained_perf_level;
	unsigned long mult_factor;
	char name[SCMI_MAX_STR_SIZE];
	struct scmi_opp opp[MAX_OPPS];
	struct scmi_fc_info *fc_info;
};

struct perf_info {
	uint32_t version;
	uint16_t num_domains;
	enum scmi_power_scale power_scale;
	uint64_t stats_addr;
	uint32_t stats_size;
	struct perf_dom_info *dom_info;
};

static int scmi_perf_attributes_get(struct scmi_protocol *proto,
				    struct perf_info *pi)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_msg_resp_perf_attributes *attr;

	ret = proto->xfer_ops->xfer_get_init(proto, PROTOCOL_ATTRIBUTES, 0,
				      sizeof(*attr), &t);
	if (ret)
		return ret;

	attr = (struct scmi_msg_resp_perf_attributes *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		uint16_t flags = attr->flags;

		pi->num_domains = attr->num_domains;

		if (POWER_SCALE_IN_MILLIWATT(flags))
			pi->power_scale = SCMI_POWER_MILLIWATTS;
		if (PROTOCOL_REV_MAJOR(pi->version) >= 0x3)
			if (POWER_SCALE_IN_MICROWATT(flags))
				pi->power_scale = SCMI_POWER_MICROWATTS;

		pi->stats_addr = attr->stats_addr_low |
				(uint64_t)attr->stats_addr_high << 32;
		pi->stats_size = attr->stats_size;
	}

	return ret;
}

static int
scmi_perf_domain_attributes_get(struct scmi_protocol *proto,
				uint32_t domain, struct perf_dom_info *dom_info,
				uint32_t version)
{
	int ret;
	uint32_t flags;
	struct scmi_xfer t;
	struct scmi_msg_resp_perf_domain_attributes *attr;

	ret = proto->xfer_ops->xfer_get_init(proto, PERF_DOMAIN_ATTRIBUTES,
				     sizeof(domain), sizeof(*attr), &t);
	if (ret)
		return ret;

	put_unaligned_t(uint32_t, domain, t.tx.buf);
	attr = (struct scmi_msg_resp_perf_domain_attributes *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		flags = attr->flags;

		dom_info->set_limits = SUPPORTS_SET_LIMITS(flags);
		dom_info->set_perf = SUPPORTS_SET_PERF_LVL(flags);
		dom_info->perf_limit_notify = SUPPORTS_PERF_LIMIT_NOTIFY(flags);
		dom_info->perf_level_notify = SUPPORTS_PERF_LEVEL_NOTIFY(flags);
		dom_info->perf_fastchannels = SUPPORTS_PERF_FASTCHANNELS(flags);
		dom_info->sustained_freq_khz = attr->sustained_freq_khz;
		dom_info->sustained_perf_level = attr->sustained_perf_level;
		if (!dom_info->sustained_freq_khz ||
		    !dom_info->sustained_perf_level)
			/* CPUFreq converts to kHz, hence default 1000 */
			dom_info->mult_factor =	1000;
		else
			dom_info->mult_factor =
					(dom_info->sustained_freq_khz * 1000UL)
					/ dom_info->sustained_perf_level;
		strncpy(dom_info->name, attr->name, SCMI_MAX_STR_SIZE);
	}

	/*
	 * If supported overwrite short name with the extended one;
	 * on error just carry on and use already provided short name.
	 */
	if (!ret && PROTOCOL_REV_MAJOR(version) >= 0x3 &&
	    SUPPORTS_EXTENDED_NAMES(flags))
		proto->hops->extended_name_get(proto, PERF_DOMAIN_NAME_GET, domain,
					    dom_info->name, SCMI_MAX_STR_SIZE);

	return ret;
}

static int opp_cmp_func(const void *opp1, const void *opp2)
{
	const struct scmi_opp *t1 = opp1, *t2 = opp2;

	return t1->perf - t2->perf;
}

struct scmi_perf_ipriv {
	uint32_t domain;
	struct perf_dom_info *perf_dom;
};

static void iter_perf_levels_prepare_message(void *message,
					     unsigned int desc_index,
					     const void *priv)
{
	struct scmi_msg_perf_describe_levels *msg = message;
	const struct scmi_perf_ipriv *p = priv;

	msg->domain = p->domain;
	/* Set the number of OPPs to be skipped/already read */
	msg->level_index = desc_index;
}

static int iter_perf_levels_update_state(struct scmi_iterator_state *st,
					 const void *response, void *priv)
{
	const struct scmi_msg_resp_perf_describe_levels *r = response;

	st->num_returned = r->num_returned;
	st->num_remaining = r->num_remaining;

	return 0;
}

static int
iter_perf_levels_process_response(struct scmi_protocol *proto,
				  const void *response,
				  struct scmi_iterator_state *st, void *priv)
{
	struct scmi_opp *opp;
	const struct scmi_msg_resp_perf_describe_levels *r = response;
	struct scmi_perf_ipriv *p = priv;

	opp = &p->perf_dom->opp[st->desc_index + st->loop_idx];
	opp->perf = r->opp[st->loop_idx].perf_val;
	opp->power = r->opp[st->loop_idx].power;
	opp->trans_latency_us =
		r->opp[st->loop_idx].transition_latency_us;
	p->perf_dom->opp_count++;

//	printf("Level %d Power %d Latency %dus\n",
//		opp->perf, opp->power, opp->trans_latency_us);

	return 0;
}

static int
scmi_perf_describe_levels_get(struct scmi_protocol *proto, uint32_t domain,
			      struct perf_dom_info *perf_dom)
{
	int ret;
	void *iter;
	struct scmi_iterator_ops ops = {
		.prepare_message = iter_perf_levels_prepare_message,
		.update_state = iter_perf_levels_update_state,
		.process_response = iter_perf_levels_process_response,
	};
	struct scmi_perf_ipriv ppriv = {
		.domain = domain,
		.perf_dom = perf_dom,
	};

	iter = proto->hops->iter_response_init(proto, &ops, MAX_OPPS,
					    PERF_DESCRIBE_LEVELS,
					    sizeof(struct scmi_msg_perf_describe_levels),
					    &ppriv);
	if (!iter)
		return -EINVAL;

	ret = proto->hops->iter_response_run(iter);
	if (ret)
		return ret;

	if (perf_dom->opp_count)
		qsort(perf_dom->opp, perf_dom->opp_count,
		     sizeof(struct scmi_opp), opp_cmp_func);

	return ret;
}

static void scmi_perf_domain_init_fc(struct scmi_protocol *proto,
				     uint32_t domain, struct scmi_fc_info **p_fc)
{
	struct scmi_fc_info *fc;

	fc = calloc(PERF_FC_MAX, sizeof(*fc));
	if (!fc)
		return;

	proto->hops->fastchannel_init(proto, PERF_DESCRIBE_FASTCHANNEL,
				   PERF_LEVEL_SET, 4, domain,
				   &fc[PERF_FC_LEVEL].set_addr,
				   &fc[PERF_FC_LEVEL].set_db);

	proto->hops->fastchannel_init(proto, PERF_DESCRIBE_FASTCHANNEL,
				   PERF_LEVEL_GET, 4, domain,
				   &fc[PERF_FC_LEVEL].get_addr, NULL);

	proto->hops->fastchannel_init(proto, PERF_DESCRIBE_FASTCHANNEL,
				   PERF_LIMITS_SET, 8, domain,
				   &fc[PERF_FC_LIMIT].set_addr,
				   &fc[PERF_FC_LIMIT].set_db);

	proto->hops->fastchannel_init(proto, PERF_DESCRIBE_FASTCHANNEL,
				   PERF_LIMITS_GET, 8, domain,
				   &fc[PERF_FC_LIMIT].get_addr, NULL);

	*p_fc = fc;
}

static inline struct perf_dom_info *
scmi_perf_domain_lookup(struct scmi_protocol *proto, uint32_t domain)
{
	struct perf_info *pinfo = proto->proto_priv;

	if (domain >= pinfo->num_domains)
		return ERR_PTR(-EINVAL);

	return pinfo->dom_info + domain;
}

static int scmi_perf_mb_level_set(struct scmi_protocol *proto,
				  uint32_t domain, uint32_t level, bool poll)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_perf_set_level *lvl;

	ret = proto->xfer_ops->xfer_get_init(proto, PERF_LEVEL_SET, sizeof(*lvl), 0, &t);
	if (ret)
		return ret;

	t.hdr.poll_completion = poll;
	if (poll)
		osal_pr_warn("%s, sorry, not support poll mode\n", __func__);

	lvl = (struct scmi_perf_set_level *)t.tx.buf;
	lvl->domain = domain;
	lvl->level = level;

	ret = proto->xfer_ops->do_xfer(proto, &t);

	return ret;
}

static int scmi_perf_level_set(struct scmi_protocol *proto,
			       uint32_t domain, uint32_t level, bool poll)
{
	struct perf_dom_info *dom;

	dom = scmi_perf_domain_lookup(proto, domain);
	if (IS_ERR(dom))
		return PTR_ERR(dom);

	if (dom->fc_info && dom->fc_info[PERF_FC_LEVEL].set_addr) {
		struct scmi_fc_info *fci = &dom->fc_info[PERF_FC_LEVEL];

		out32((_Uintptrt)fci->set_addr, level);
		proto->hops->fastchannel_db_ring(fci->set_db);
		return 0;
	}

	return scmi_perf_mb_level_set(proto, domain, level, poll);
}

static int scmi_perf_mb_level_get(struct scmi_protocol *proto,
				  uint32_t domain, uint32_t *level, bool poll)
{
	int ret;
	struct scmi_xfer t;

	ret = proto->xfer_ops->xfer_get_init(proto, PERF_LEVEL_GET,
				     sizeof(uint32_t), sizeof(uint32_t), &t);
	if (ret)
		return ret;

	t.hdr.poll_completion = poll;
	if (poll)
		osal_pr_warn("%s, sorry, not support poll mode\n", __func__);

	put_unaligned_t(uint32_t, domain, t.tx.buf);

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret)
		*level = get_unaligned_t(uint32_t, t.rx.buf);

	return ret;
}

static int scmi_perf_level_get(struct scmi_protocol *proto,
			       uint32_t domain, uint32_t *level, bool poll)
{
	struct perf_dom_info *dom;

	dom = scmi_perf_domain_lookup(proto, domain);
	if (IS_ERR(dom))
		return PTR_ERR(dom);

	if (dom->fc_info && dom->fc_info[PERF_FC_LEVEL].get_addr) {
		*level = in32((_Uintptrt)dom->fc_info[PERF_FC_LEVEL].get_addr);
		return 0;
	}

	return scmi_perf_mb_level_get(proto, domain, level, poll);
}

#if 0
/* Device specific ops */
static int scmi_dev_domain_id(struct device *dev)
{
	struct of_phandle_args clkspec;

	if (of_parse_phandle_with_args(dev->of_node, "clocks", "#clock-cells",
				       0, &clkspec))
		return -EINVAL;

	return clkspec.args[0];
}
#endif

static int scmi_dvfs_freq_set(struct scmi_protocol *proto, u32 domain,
			      unsigned long freq, bool poll)
{
	struct perf_dom_info *dom;

	dom = scmi_perf_domain_lookup(proto, domain);
	if (IS_ERR(dom))
		return PTR_ERR(dom);

	return scmi_perf_level_set(proto, domain, freq / dom->mult_factor, poll);
}

static int scmi_dvfs_freq_get(struct scmi_protocol *proto, uint32_t domain,
			      unsigned long *freq, bool poll)
{
	int ret = 0;
	u32 level = 0;
	struct perf_info *pinfo = proto->proto_priv;

	ret = scmi_perf_level_get(proto, domain, &level, poll);
	if (!ret) {
		struct perf_dom_info *dom = pinfo->dom_info + domain;
		*freq = level * dom->mult_factor;
	}

	return ret;
}

size_t scmi_proto_perf_dump(struct scmi_protocol *proto, char *buf, char *name)
{
	size_t len = 0;
	int ret = 0;
	int domain = 0;
	struct perf_info *pinfo = NULL;

	if (!proto) {
		osal_pr_err("%s: proto is NULL\n", __func__);
		return 0;
	}

	pinfo = proto->proto_priv;
	if (!pinfo) {
		return 0;
	}

	for (domain = 0; domain < pinfo->num_domains; domain++) {
		unsigned long freq = 0;
		struct perf_dom_info *dom = pinfo->dom_info + domain;

		/* dump all when name is null. */
		if (name && strncmp(name, dom->name, strlen(name))) {
			continue;
		}

		ret = scmi_dvfs_freq_get(proto, domain, &freq, false);
		if (ret) {
			osal_pr_err("scmi_dvfs_freq_get error, %s, ret:%d\n",
								dom->name, ret);
			continue;
		}

		if (name) {
			len += snprintf(buf + len, SCMI_DUMP_SIZE_PERF, "%lu", freq);
		} else {
			len += snprintf(buf + len, SCMI_DUMP_SIZE_PERF,
				"perf: %s, dom_id:%d, freq: %lu\n", dom->name, domain, freq);
		}
	}

	return len;
}

int scmi_proto_perf_handle(struct scmi_protocol *proto, void *setting)
{
	int ret = 0;
	struct perf_info *pinfo = proto->proto_priv;
	struct hb_hwctrl_perf_setting *perf_setting = setting;
	uint32_t domain_id = perf_setting->domain_id;

	if (domain_id >= pinfo->num_domains) {
		osal_pr_err("%s err, perf id %d is invalid\n", __func__, domain_id);
		return -EINVAL;
	}

	switch (perf_setting->cmd) {
		case HB_HWCTRL_PERF_CMD_GET_RATE:
			ret = scmi_dvfs_freq_get(proto, domain_id, &perf_setting->rate, perf_setting->poll);
			break;
		case HB_HWCTRL_PERF_CMD_SET_RATE:
			ret = scmi_dvfs_freq_set(proto, domain_id, perf_setting->rate, perf_setting->poll);
			break;
		default:
			osal_pr_err("invalid perf cmd\n");
			return -EINVAL;
	}

	return ret;
}

int scmi_proto_perf_init(struct scmi_drv *scmi_drv)
{
	int domain, ret;
	uint32_t version;
	struct perf_info *pinfo;
	struct scmi_protocol *proto =
		&scmi_drv->proto[SCMI_PROTOCOL_PERF - SCMI_PROTOCOL_BASE];

	proto->id = SCMI_PROTOCOL_PERF;
	proto->drv = scmi_drv;
	proto->xfer_ops = scmi_drv->xfer_ops;
	proto->hops = scmi_drv->hops;

	ret = proto->xfer_ops->version_get(proto, &version);
	if (ret)
		return ret;

	osal_pr_info("Performance Version %d.%d\n",
		PROTOCOL_REV_MAJOR(version), PROTOCOL_REV_MINOR(version));

	pinfo = calloc(1, sizeof(*pinfo));
	if (!pinfo)
		return -ENOMEM;

	pinfo->version = version;

	ret = scmi_perf_attributes_get(proto, pinfo);
	if (ret) {
		free(pinfo);
		return ret;
	}

	osal_pr_info("Performance domain %d\n", pinfo->num_domains);

	pinfo->dom_info = calloc(pinfo->num_domains, sizeof(*pinfo->dom_info));
	if (!pinfo->dom_info) {
		free(pinfo);
		return -ENOMEM;
	}

	for (domain = 0; domain < pinfo->num_domains; domain++) {
		struct perf_dom_info *dom = pinfo->dom_info + domain;

		scmi_perf_domain_attributes_get(proto, domain, dom, version);
		scmi_perf_describe_levels_get(proto, domain, dom);

		if (dom->perf_fastchannels)
			scmi_perf_domain_init_fc(proto, domain, &dom->fc_info);
	}
	proto->proto_priv = pinfo;

	return 0;
}
