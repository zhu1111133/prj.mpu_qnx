#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <osal.h>
#include <hb_hwctrl_ioctl.h>

#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"
#include "../../scmi_inter.h"

enum scmi_clock_protocol_cmd {
	CLOCK_ATTRIBUTES = 0x3,
	CLOCK_DESCRIBE_RATES = 0x4,
	CLOCK_RATE_SET = 0x5,
	CLOCK_RATE_GET = 0x6,
	CLOCK_CONFIG_SET = 0x7,
	CLOCK_NAME_GET = 0x8,
	CLOCK_RATE_NOTIFY = 0x9,
	CLOCK_RATE_CHANGE_REQUESTED_NOTIFY = 0xA,
};

struct scmi_msg_resp_clock_protocol_attributes {
	uint16_t num_clocks;
	uint8_t max_async_req;
	uint8_t reserved;
};

struct scmi_msg_resp_clock_attributes {
	uint32_t attributes;
#define	CLOCK_ENABLE	BIT(0)
#define SUPPORTS_RATE_CHANGED_NOTIF(x)		((x) & BIT(31))
#define SUPPORTS_RATE_CHANGE_REQUESTED_NOTIF(x)	((x) & BIT(30))
#define SUPPORTS_EXTENDED_NAMES(x)		((x) & BIT(29))
	char name[SCMI_NAME_MAX_SIZE];
	uint32_t clock_enable_latency;
};

struct scmi_clock_set_config {
	uint32_t id;
	uint32_t attributes;
};

struct scmi_msg_clock_describe_rates {
	uint32_t id;
	uint32_t rate_index;
};

struct scmi_msg_resp_set_rate_complete {
	uint32_t id;
	uint32_t rate_low;
	uint32_t rate_high;
};

struct scmi_msg_resp_clock_describe_rates {
	uint32_t num_rates_flags;
#define NUM_RETURNED(x)		((x) & 0xfff)
#define RATE_DISCRETE(x)	!((x) & BIT(12))
#define NUM_REMAINING(x)	((x) >> 16)
	struct {
		uint32_t value_low;
		uint32_t value_high;
	} rate[];
#define RATE_TO_U64(X)		\
({				\
	__typeof__(X) x = (X);	\
	((x).value_low) | (uint64_t)((x).value_high) << 32; \
})
};

struct scmi_clock_set_rate {
	uint32_t flags;
#define CLOCK_SET_ASYNC		BIT(0)
#define CLOCK_SET_IGNORE_RESP	BIT(1)
#define CLOCK_SET_ROUND_UP	BIT(2)
#define CLOCK_SET_ROUND_AUTO	BIT(3)
	uint32_t id;
	uint32_t value_low;
	uint32_t value_high;
};

struct scmi_clock_info {
	char name[SCMI_MAX_STR_SIZE];
	unsigned int enable_latency;
	bool rate_discrete;
	bool rate_changed_notifications;
	bool rate_change_requested_notifications;
	union {
		struct {
			int num_rates;
			uint64_t rates[SCMI_MAX_NUM_RATES];
		} list;
		struct {
			uint64_t min_rate;
			uint64_t max_rate;
			uint64_t step_size;
		} range;
	};
};

struct clock_info {
	uint32_t version;
	int num_clocks;
	int max_async_req;
	osal_atomic_t cur_async_req;
	struct scmi_clock_info *clk;
};

static int
scmi_clock_protocol_attributes_get(struct scmi_protocol *proto,
				   struct clock_info *ci)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_msg_resp_clock_protocol_attributes *attr;

	ret = proto->xfer_ops->xfer_get_init(proto, PROTOCOL_ATTRIBUTES,
				      0, sizeof(*attr), &t);
	if (ret)
		return ret;

	attr = (struct scmi_msg_resp_clock_protocol_attributes *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		ci->num_clocks = attr->num_clocks;
		ci->max_async_req = attr->max_async_req;
	}

	return ret;
}

static int scmi_clock_attributes_get(struct scmi_protocol *proto,
				     uint32_t clk_id, struct scmi_clock_info *clk,
				     uint32_t version)
{
	int ret;
	uint32_t attributes;
	struct scmi_xfer t;
	struct scmi_msg_resp_clock_attributes *attr;

	ret = proto->xfer_ops->xfer_get_init(proto, CLOCK_ATTRIBUTES,
				      sizeof(clk_id), sizeof(*attr), &t);
	if (ret)
		return ret;

	put_unaligned_t(uint32_t, clk_id, t.tx.buf);

	attr = (struct scmi_msg_resp_clock_attributes *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		uint32_t latency = 0;
		attributes = attr->attributes;
		strncpy(clk->name, attr->name, SCMI_NAME_MAX_SIZE);
		/* clock_enable_latency field is present only since SCMI v3.1 */
		if (PROTOCOL_REV_MAJOR(version) >= 0x2)
			latency = attr->clock_enable_latency;
		clk->enable_latency = latency ? : ((uint32_t)~0U);
	}

	/* clock version == 1.0 on j6e right now */
	if (!ret && PROTOCOL_REV_MAJOR(version) >= 0x2) {
		if (SUPPORTS_EXTENDED_NAMES(attributes))
			proto->hops->extended_name_get(proto, CLOCK_NAME_GET, clk_id,
						    clk->name,
						    SCMI_MAX_STR_SIZE);

		if (SUPPORTS_RATE_CHANGED_NOTIF(attributes))
			clk->rate_changed_notifications = true;
		if (SUPPORTS_RATE_CHANGE_REQUESTED_NOTIF(attributes))
			clk->rate_change_requested_notifications = true;
	}

	return ret;
}

static int rate_cmp_func(const void *_r1, const void *_r2)
{
	const uint64_t *r1 = _r1, *r2 = _r2;

	if (*r1 < *r2)
		return -1;
	else if (*r1 == *r2)
		return 0;
	else
		return 1;
}

struct scmi_clk_ipriv {
	uint32_t clk_id;
	struct scmi_clock_info *clk;
};

static void iter_clk_describe_prepare_message(void *message,
					      const unsigned int desc_index,
					      const void *priv)
{
	struct scmi_msg_clock_describe_rates *msg = message;
	const struct scmi_clk_ipriv *p = priv;

	msg->id = p->clk_id;
	/* Set the number of rates to be skipped/already read */
	msg->rate_index = desc_index;
}

static int
iter_clk_describe_update_state(struct scmi_iterator_state *st,
			       const void *response, void *priv)
{
	uint32_t flags;
	struct scmi_clk_ipriv *p = priv;
	const struct scmi_msg_resp_clock_describe_rates *r = response;

	flags = r->num_rates_flags;
	st->num_remaining = NUM_REMAINING(flags);
	st->num_returned = NUM_RETURNED(flags);
	p->clk->rate_discrete = RATE_DISCRETE(flags);

	/* Warn about out of spec replies ... */
	if (!p->clk->rate_discrete &&
	    (st->num_returned != 3 || st->num_remaining != 0)) {
		osal_pr_warn("Out-of-spec CLOCK_DESCRIBE_RATES reply for %s - returned:%d remaining:%d rx_len:%zd\n",
			 p->clk->name, st->num_returned, st->num_remaining,
			 st->rx_len);

		if (st->num_returned != 3 && st->num_remaining == 0 &&
		    st->rx_len == sizeof(*r) + sizeof(uint32_t) * 2 * 3) {
			st->num_returned = 3;
			st->num_remaining = 0;
		} else {
			osal_pr_err("Cannot fix out-of-spec reply !\n");
			return -EPROTO;
		}
	}

	return 0;
}

static int
iter_clk_describe_process_response(struct scmi_protocol *proto,
				   const void *response,
				   struct scmi_iterator_state *st, void *priv)
{
	int ret = 0;
	struct scmi_clk_ipriv *p = priv;
	const struct scmi_msg_resp_clock_describe_rates *r = response;

	if (!p->clk->rate_discrete) {
		switch (st->desc_index + st->loop_idx) {
		case 0:
			p->clk->range.min_rate = RATE_TO_U64(r->rate[0]);
			break;
		case 1:
			p->clk->range.max_rate = RATE_TO_U64(r->rate[1]);
			break;
		case 2:
			p->clk->range.step_size = RATE_TO_U64(r->rate[2]);
			break;
		default:
			ret = -EINVAL;
			break;
		}
	} else {
		uint64_t *rate = &p->clk->list.rates[st->desc_index + st->loop_idx];

		*rate = RATE_TO_U64(r->rate[st->loop_idx]);
		p->clk->list.num_rates++;
	}

	return ret;
}

static int
scmi_clock_describe_rates_get(struct scmi_protocol *proto, uint32_t clk_id,
			      struct scmi_clock_info *clk)
{
	int ret;
	void *iter;
	struct scmi_iterator_ops ops = {
		.prepare_message = iter_clk_describe_prepare_message,
		.update_state = iter_clk_describe_update_state,
		.process_response = iter_clk_describe_process_response,
	};
	struct scmi_clk_ipriv cpriv = {
		.clk_id = clk_id,
		.clk = clk,
	};

	iter = proto->hops->iter_response_init(proto, &ops, SCMI_MAX_NUM_RATES,
					    CLOCK_DESCRIBE_RATES,
					    sizeof(struct scmi_msg_clock_describe_rates),
					    &cpriv);
	if (!iter)
		return -EINVAL;

	ret = proto->hops->iter_response_run(iter);
	if (ret)
		return ret;

	if (!clk->rate_discrete) {
		osal_pr_debug("Min %lu Max %lu Step %lu Hz\n",
			clk->range.min_rate, clk->range.max_rate,
			clk->range.step_size);
	} else if (clk->list.num_rates) {
//		printf("num_rates %d, min 0x%lx, max 0x%lx\n", clk->list.num_rates,
//			sizeof(clk->list.rates[0]), sizeof(clk->list.rates[clk->list.num_rates - 1]));
		qsort(clk->list.rates, clk->list.num_rates,
		     sizeof(clk->list.rates[0]), rate_cmp_func);
	}

	return ret;
}

int
scmi_clock_config_set(struct scmi_protocol *proto, uint32_t clk_id,
		      uint32_t config, bool atomic)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_clock_set_config *cfg;

	ret = proto->xfer_ops->xfer_get_init(proto, CLOCK_CONFIG_SET,
				      sizeof(*cfg), 0, &t);
	if (ret)
		return ret;

	t.hdr.poll_completion = atomic;

	cfg = (struct scmi_clock_set_config *)t.tx.buf;
	cfg->id = clk_id;
	cfg->attributes = config;

	ret = proto->xfer_ops->do_xfer(proto, &t);

	return ret;
}

static int
scmi_clock_rate_get(struct scmi_protocol *proto,
		    uint32_t clk_id, uint64_t *value)
{
	int ret;
	struct scmi_xfer t;

	ret = proto->xfer_ops->xfer_get_init(proto, CLOCK_RATE_GET,
				      sizeof(uint32_t), sizeof(uint64_t), &t);
	if (ret)
		return ret;

	put_unaligned_t(uint32_t, clk_id, t.tx.buf);

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret)
		*value = get_unaligned_t(uint64_t, t.rx.buf);

	return ret;
}

static int scmi_clock_rate_set(struct scmi_protocol *proto,
			       uint32_t clk_id, uint64_t rate)
{
	int ret;
	uint32_t flags = 0;
	struct scmi_xfer t;
	struct scmi_clock_set_rate *cfg;
	struct clock_info *ci = proto->proto_priv;

	ret = proto->xfer_ops->xfer_get_init(proto, CLOCK_RATE_SET, sizeof(*cfg), 0, &t);
	if (ret)
		return ret;

	if (ci->max_async_req &&
	    osal_atomic_inc_return(&ci->cur_async_req) < ci->max_async_req)
		flags |= CLOCK_SET_ASYNC;

	cfg = (struct scmi_clock_set_rate *)t.tx.buf;
	cfg->flags = flags;
	cfg->id = clk_id;
	cfg->value_low = rate & 0xffffffff;
	cfg->value_high = rate >> 32;

	if (flags & CLOCK_SET_ASYNC) {
		ret = proto->xfer_ops->do_xfer_with_response(proto, &t);
		if (!ret) {
			struct scmi_msg_resp_set_rate_complete *resp;

			resp = (struct scmi_msg_resp_set_rate_complete *)t.rx.buf;
			if (resp->id == clk_id)
				osal_pr_debug("Clk ID %d set async to %d\n", clk_id,
					get_unaligned_t(uint32_t, &resp->rate_low));
			else
				ret = -EPROTO;
		}
	} else {
		ret = proto->xfer_ops->do_xfer(proto, &t);
	}

	if (ci->max_async_req)
		osal_atomic_dec(&ci->cur_async_req);

	return ret;
}

static void
scmi_clock_rate_round(struct scmi_protocol *proto,
		    uint32_t clk_id, uint64_t *value)
{
	uint64_t fmin, fmax, ftmp = *value;
	struct clock_info *cinfo = proto->proto_priv;
	struct scmi_clock_info *clk = cinfo->clk + clk_id;

	if (clk->rate_discrete) {
		*value = ftmp;
		return;
	}

	fmin = clk->range.min_rate;
	fmax = clk->range.max_rate;
	if (ftmp <= fmin) {
		*value = fmin;
		return;
	} else if (ftmp >= fmax) {
		*value = fmax;
		return;
	}

	ftmp -= fmin;
	ftmp += clk->range.step_size - 1;
	do_div(ftmp, clk->range.step_size);

	*value = ftmp * clk->range.step_size + fmin;
}

size_t scmi_proto_clock_dump(struct scmi_protocol *proto, char *buf, char *name)
{
	size_t len = 0;
	int clkid = 0;
	int ret = 0;
	struct clock_info *cinfo = NULL;

	if (!proto) {
		osal_pr_err("%s: proto is NULL\n", __func__);
		return 0;
	}

	cinfo = proto->proto_priv;
	if (!cinfo) {
		return 0;
	}

	for (clkid = 0; clkid < cinfo->num_clocks; clkid++) {
		struct scmi_clock_info *clk = cinfo->clk + clkid;
		uint64_t rate = 0;

		/* dump all when name is null. */
		if (name && strncmp(name, clk->name, strlen(name))) {
			continue;
		}

		ret = scmi_clock_rate_get(proto, clkid, &rate);
		if (ret) {
			osal_pr_err("scmi_clock_rate_get error, %s, ret:%d\n",
								clk->name, ret);
			continue;
		}

		len += snprintf(buf + len, SCMI_DUMP_SIZE_CLOCK,
				"clk: %s, clk_id:%d cur_rate:%lu, ", clk->name, clkid, rate);
		if (!clk->rate_discrete) {
			len += snprintf(buf + len, SCMI_DUMP_SIZE_CLOCK,
				"min_rate:%lu, max_rate:%lu, step_size:%lu\n",
				clk->range.min_rate, clk->range.max_rate, clk->range.step_size);
		} else {
			len += snprintf(buf + len, SCMI_DUMP_SIZE_CLOCK,
				"num_rates:%d, rate1:%lu, rate2:%lu\n",
				clk->list.num_rates, clk->list.rates[0], clk->list.rates[1]);
		}
	}

	return len;
}

int scmi_proto_clock_handle(struct scmi_protocol *proto, void *setting)
{
	int ret = 0;
	struct clock_info *cinfo = proto->proto_priv;
	struct hb_hwctrl_clk_setting *clk_setting = setting;

	if (clk_setting->id >= cinfo->num_clocks) {
		osal_pr_err("%s err, clk id %d is invalid\n", __func__, clk_setting->id);
		return -EINVAL;
	}

	switch (clk_setting->cmd) {
		case HB_HWCTRL_CLK_CMD_ENABLE:
			ret = scmi_clock_config_set(
				proto, clk_setting->id, CLOCK_ENABLE, true);
			break;
		case HB_HWCTRL_CLK_CMD_DISABLE:
			ret = scmi_clock_config_set(
				proto, clk_setting->id, 0, true);
			break;
		case HB_HWCTRL_CLK_CMD_GET_RATE:
			ret = scmi_clock_rate_get(
				proto, clk_setting->id, &clk_setting->rate);
			break;
		case HB_HWCTRL_CLK_CMD_SET_RATE:
			ret = scmi_clock_rate_set(
				proto, clk_setting->id, clk_setting->rate);
			break;
		case HB_HWCTRL_CLK_CMD_ROUND_RATE:
			scmi_clock_rate_round(
				proto, clk_setting->id, &clk_setting->rate);
			ret = 0;
			break;
		default:
			osal_pr_err("invalid clk cmd\n");
			return -EINVAL;
	}

	return ret;
}

int scmi_proto_clock_init(struct scmi_drv *scmi_drv)
{
	int ret, clkid;
	uint32_t version;
	struct clock_info *cinfo;
	struct scmi_protocol *proto =
		&scmi_drv->proto[SCMI_PROTOCOL_CLOCK - SCMI_PROTOCOL_BASE];

	proto->id = SCMI_PROTOCOL_CLOCK;
	proto->drv = scmi_drv;
	proto->xfer_ops = scmi_drv->xfer_ops;
	proto->hops = scmi_drv->hops;

	ret = proto->xfer_ops->version_get(proto, &version);
	if (ret)
		return ret;

	osal_pr_info("Scmi Clock Version %d.%d\n",
		PROTOCOL_REV_MAJOR(version), PROTOCOL_REV_MINOR(version));

	cinfo = calloc(1, sizeof(*cinfo));
	if (!cinfo)
		return -ENOMEM;

	ret = scmi_clock_protocol_attributes_get(proto, cinfo);
	if (ret) {
		free(cinfo);
		return ret;
	}

	osal_pr_info("scmi clock proto, support %d clocks\n", cinfo->num_clocks);
	cinfo->clk = calloc(cinfo->num_clocks, sizeof(*cinfo->clk));
	if (!cinfo->clk) {
		free(cinfo);
		return -ENOMEM;
	}

	for (clkid = 0; clkid < cinfo->num_clocks; clkid++) {
		struct scmi_clock_info *clk = cinfo->clk + clkid;

		ret = scmi_clock_attributes_get(proto, clkid, clk, version);
		if (!ret)
			scmi_clock_describe_rates_get(proto, clkid, clk);
	}
	proto->proto_priv = cinfo;

	return 0;
}
