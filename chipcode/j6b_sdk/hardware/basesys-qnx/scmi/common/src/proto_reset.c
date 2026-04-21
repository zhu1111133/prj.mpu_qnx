#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "hb_hwctrl_ioctl.h"
#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"
#include "../../scmi_inter.h"

enum scmi_reset_protocol_cmd {
	RESET_DOMAIN_ATTRIBUTES = 0x3,
	RESET = 0x4,
	RESET_NOTIFY = 0x5,
	RESET_DOMAIN_NAME_GET = 0x6,
};

#define NUM_RESET_DOMAIN_MASK	0xffff

struct scmi_msg_resp_reset_domain_attributes {
	uint32_t attributes;
#define SUPPORTS_ASYNC_RESET(x)		((x) & BIT(31))
#define SUPPORTS_NOTIFY_RESET(x)	((x) & BIT(30))
#define SUPPORTS_EXTENDED_NAMES(x)	((x) & BIT(29))
	uint32_t latency;
	char name[SCMI_NAME_MAX_SIZE];
};

struct scmi_msg_reset_domain_reset {
	uint32_t domain_id;
	uint32_t flags;
#define AUTONOMOUS_RESET	BIT(0)
#define EXPLICIT_RESET_ASSERT	BIT(1)
#define ASYNCHRONOUS_RESET	BIT(2)
	uint32_t reset_state;
#define ARCH_COLD_RESET		0
};

struct reset_dom_info {
	bool async_reset;
	bool reset_notify;
	uint32_t latency_us;
	char name[SCMI_MAX_STR_SIZE];
};

struct scmi_reset_info {
	int num_domains;
	struct reset_dom_info *dom_info;
};

static int scmi_reset_attributes_get(struct scmi_protocol *proto,
				     struct scmi_reset_info *rinfo)
{
	int ret;
	struct scmi_xfer t;
	uint32_t attr;

	ret = proto->xfer_ops->xfer_get_init(proto, PROTOCOL_ATTRIBUTES,
				      0, sizeof(attr), &t);
	if (ret)
		return ret;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		attr = get_unaligned_t(uint32_t, t.rx.buf);
		rinfo->num_domains = attr & NUM_RESET_DOMAIN_MASK;
	}

	return ret;
}

static int
scmi_reset_domain_attributes_get(struct scmi_protocol *proto,
				 uint32_t domain, struct reset_dom_info *dom_info,
				 uint32_t version)
{
	int ret;
	uint32_t attributes;
	struct scmi_xfer t;
	struct scmi_msg_resp_reset_domain_attributes *attr;

	ret = proto->xfer_ops->xfer_get_init(proto, RESET_DOMAIN_ATTRIBUTES,
				      sizeof(domain), sizeof(*attr), &t);
	if (ret)
		return ret;

	put_unaligned_t(uint32_t, domain, t.tx.buf);
	attr = (struct scmi_msg_resp_reset_domain_attributes *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		attributes = attr->attributes;

		dom_info->async_reset = SUPPORTS_ASYNC_RESET(attributes);
		dom_info->reset_notify = SUPPORTS_NOTIFY_RESET(attributes);
		dom_info->latency_us = attr->latency;
		if (dom_info->latency_us == ((uint32_t)~0U))
			dom_info->latency_us = 0;
		strncpy(dom_info->name, attr->name, SCMI_NAME_MAX_SIZE);
	}

	if (!ret && PROTOCOL_REV_MAJOR(version) >= 0x3 &&
	    SUPPORTS_EXTENDED_NAMES(attributes))
		proto->hops->extended_name_get(proto, RESET_DOMAIN_NAME_GET, domain,
					    dom_info->name, SCMI_MAX_STR_SIZE);

	return ret;
}

static int scmi_domain_reset(struct scmi_protocol *proto, uint32_t domain,
			     uint32_t flags, uint32_t state)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_msg_reset_domain_reset *dom;
	struct scmi_reset_info *rinfo = proto->proto_priv;
	struct reset_dom_info *rdom;

	if (domain >= rinfo->num_domains)
		return -EINVAL;

	rdom = rinfo->dom_info + domain;
	if (rdom->async_reset && flags & AUTONOMOUS_RESET)
		flags |= ASYNCHRONOUS_RESET;

	ret = proto->xfer_ops->xfer_get_init(proto, RESET, sizeof(*dom), 0, &t);
	if (ret)
		return ret;

	dom = (struct scmi_msg_reset_domain_reset *)t.tx.buf;
	dom->domain_id = domain;
	dom->flags = flags;
	dom->reset_state = state;

	if (flags & ASYNCHRONOUS_RESET)
		ret = proto->xfer_ops->do_xfer_with_response(proto, &t);
	else
		ret = proto->xfer_ops->do_xfer(proto, &t);

	return ret;
}

static int scmi_reset_domain_reset(struct scmi_protocol *proto,
				   uint32_t domain)
{
	return scmi_domain_reset(proto, domain, AUTONOMOUS_RESET,
				 ARCH_COLD_RESET);
}

static int
scmi_reset_domain_assert(struct scmi_protocol *proto, uint32_t domain)
{
	return scmi_domain_reset(proto, domain, EXPLICIT_RESET_ASSERT,
				 ARCH_COLD_RESET);
}

static int
scmi_reset_domain_deassert(struct scmi_protocol *proto, uint32_t domain)
{
	return scmi_domain_reset(proto, domain, 0, ARCH_COLD_RESET);
}

size_t scmi_proto_reset_dump(struct scmi_protocol *proto, char *buf, char *name)
{
	size_t len = 0;
	int domain = 0;
	struct scmi_reset_info *rinfo = NULL;

	if (!proto) {
		osal_pr_err("%s: proto is NULL\n", __func__);
		return 0;
	}

	rinfo = proto->proto_priv;
	if (!rinfo) {
		return 0;
	}

	for (domain = 0; domain < rinfo->num_domains; domain++) {
		struct reset_dom_info *dom = rinfo->dom_info + domain;

		/* dump all when name is null. */
		if (name && strncmp(name, dom->name, strlen(name))) {
			continue;
		}

		len += snprintf(buf + len, SCMI_DUMP_SIZE_RESET,
				"reset: %s, dom_id:%d\n", dom->name, domain);
	}

	return len;
}

int scmi_proto_reset_handle(struct scmi_protocol *proto, void *setting)
{
	int ret;
	struct scmi_reset_info *rinfo = proto->proto_priv;
	struct hb_hwctrl_reset_setting *rst_setting = setting;

	if (rst_setting->id >= rinfo->num_domains) {
		osal_pr_err("%s err, reset id %d is invalid\n", __func__, rst_setting->id);
		return -EINVAL;
	}

	switch (rst_setting->cmd) {
		case HB_HWCTRL_RESET_CMD_RESET:
			ret = scmi_reset_domain_reset(proto, rst_setting->id);
			break;
		case HB_HWCTRL_RESET_CMD_ASSERT:
			ret = scmi_reset_domain_assert(proto, rst_setting->id);
			break;
		case HB_HWCTRL_RESET_CMD_DEASSERT:
			ret = scmi_reset_domain_deassert(proto, rst_setting->id);
			break;
		default:
			osal_pr_err("invalid reset cmd\n");
			return -EINVAL;
	}

	return ret;
}

int scmi_proto_reset_init(struct scmi_drv *scmi_drv)
{
	int ret, domain;
	uint32_t version;
	struct scmi_reset_info *rinfo;
	struct scmi_protocol *proto =
		&scmi_drv->proto[SCMI_PROTOCOL_RESET - SCMI_PROTOCOL_BASE];

	proto->id = SCMI_PROTOCOL_RESET;
	proto->drv = scmi_drv;
	proto->xfer_ops = scmi_drv->xfer_ops;

	ret = proto->xfer_ops->version_get(proto, &version);
	if (ret)
		return ret;

	osal_pr_info("Reset Version %d.%d\n",
		PROTOCOL_REV_MAJOR(version), PROTOCOL_REV_MINOR(version));

	rinfo = calloc(1, sizeof(*rinfo));
	if (!rinfo)
		return -ENOMEM;

	ret = scmi_reset_attributes_get(proto, rinfo);
	if (ret) {
		free(rinfo);
		return ret;
	}

	osal_pr_info("scmi reset proto, support %d resets\n", rinfo->num_domains);

	rinfo->dom_info = calloc(rinfo->num_domains, sizeof(*rinfo->dom_info));
	if (!rinfo->dom_info) {
		free(rinfo);
		return -ENOMEM;
	}

	for (domain = 0; domain < rinfo->num_domains; domain++) {
		struct reset_dom_info *dom = rinfo->dom_info + domain;
		scmi_reset_domain_attributes_get(proto, domain, dom, version);
	}
	proto->proto_priv = rinfo;

	return 0;
}
