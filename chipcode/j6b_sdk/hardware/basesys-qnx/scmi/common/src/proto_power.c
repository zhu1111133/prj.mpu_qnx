#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "hb_hwctrl_ioctl.h"
#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"
#include "../../scmi_inter.h"

enum scmi_power_protocol_cmd {
	POWER_DOMAIN_ATTRIBUTES = 0x3,
	POWER_STATE_SET = 0x4,
	POWER_STATE_GET = 0x5,
	POWER_STATE_NOTIFY = 0x6,
	POWER_DOMAIN_NAME_GET = 0x8,
};

#define SCMI_POWER_STATE_TYPE_SHIFT	30
#define SCMI_POWER_STATE_ID_MASK	(BIT(28) - 1)
#define SCMI_POWER_STATE_PARAM(type, id) \
	((((type) & BIT(0)) << SCMI_POWER_STATE_TYPE_SHIFT) | \
		((id) & SCMI_POWER_STATE_ID_MASK))
#define SCMI_POWER_STATE_GENERIC_ON	SCMI_POWER_STATE_PARAM(0, 0)
#define SCMI_POWER_STATE_GENERIC_OFF	SCMI_POWER_STATE_PARAM(1, 0)

struct scmi_msg_resp_power_attributes {
	uint16_t num_domains;
	uint16_t reserved;
	uint16_t stats_addr_low;
	uint16_t stats_addr_high;
	uint16_t stats_size;
};

struct scmi_msg_resp_power_domain_attributes {
	uint32_t flags;
#define SUPPORTS_STATE_SET_NOTIFY(x)	((x) & BIT(31))
#define SUPPORTS_STATE_SET_ASYNC(x)	((x) & BIT(30))
#define SUPPORTS_STATE_SET_SYNC(x)	((x) & BIT(29))
#define SUPPORTS_EXTENDED_NAMES(x)	((x) & BIT(27))
	char name[SCMI_NAME_MAX_SIZE];
};

struct scmi_power_set_state {
	uint32_t flags;
#define STATE_SET_ASYNC		BIT(0)
	uint32_t domain;
	uint32_t state;
};

struct power_dom_info {
	bool state_set_sync;
	bool state_set_async;
	bool state_set_notify;
	char name[SCMI_MAX_STR_SIZE];
};

struct power_info {
	int num_domains;
	uint64_t stats_addr;
	uint32_t stats_size;
	struct power_dom_info *dom_info;
};

static int scmi_power_attributes_get(struct scmi_protocol *proto,
				     struct power_info *pi)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_msg_resp_power_attributes *attr;

	ret = proto->xfer_ops->xfer_get_init(proto, PROTOCOL_ATTRIBUTES,
				      0, sizeof(*attr), &t);
	if (ret)
		return ret;

	attr = (struct scmi_msg_resp_power_attributes *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		pi->num_domains = attr->num_domains;
		pi->stats_addr = attr->stats_addr_low |
				(uint64_t)attr->stats_addr_high << 32;
		pi->stats_size = attr->stats_size;
	}

	return ret;
}

static int
scmi_power_domain_attributes_get(struct scmi_protocol *proto,
				 uint32_t domain, struct power_dom_info *dom_info,
				 uint32_t version)
{
	int ret;
	uint32_t flags;
	struct scmi_xfer t;
	struct scmi_msg_resp_power_domain_attributes *attr;

	ret = proto->xfer_ops->xfer_get_init(proto, POWER_DOMAIN_ATTRIBUTES,
				      sizeof(domain), sizeof(*attr), &t);
	if (ret)
		return ret;

	put_unaligned_t(uint32_t, domain, t.tx.buf);
	attr = (struct scmi_msg_resp_power_domain_attributes *)t.rx.buf;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		flags = attr->flags;

		dom_info->state_set_notify = SUPPORTS_STATE_SET_NOTIFY(flags);
		dom_info->state_set_async = SUPPORTS_STATE_SET_ASYNC(flags);
		dom_info->state_set_sync = SUPPORTS_STATE_SET_SYNC(flags);
		strncpy(dom_info->name, attr->name, SCMI_MAX_STR_SIZE);
	}

	/*
	 * If supported overwrite short name with the extended one;
	 * on error just carry on and use already provided short name.
	 */
	if (!ret && PROTOCOL_REV_MAJOR(version) >= 0x3 &&
	    SUPPORTS_EXTENDED_NAMES(flags)) {
		proto->hops->extended_name_get(proto, POWER_DOMAIN_NAME_GET,
					    domain, dom_info->name,
					    SCMI_MAX_STR_SIZE);
	}

	return ret;
}

static int scmi_power_state_set(struct scmi_protocol *proto,
				uint32_t domain, uint32_t state)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_power_set_state *st;

	ret = proto->xfer_ops->xfer_get_init(proto, POWER_STATE_SET, sizeof(*st), 0, &t);
	if (ret)
		return ret;

	st = (struct scmi_power_set_state *)t.tx.buf;
	st->flags = 0;
	st->domain = domain;
	st->state = state;

	ret = proto->xfer_ops->do_xfer(proto, &t);

	return ret;
}

static int scmi_power_state_get(struct scmi_protocol *proto,
				uint32_t domain, uint32_t *state)
{
	int ret;
	struct scmi_xfer t;

	ret = proto->xfer_ops->xfer_get_init(
		proto, POWER_STATE_GET, sizeof(uint32_t), sizeof(uint32_t), &t);
	if (ret)
		return ret;

	put_unaligned_t(uint32_t, domain, t.tx.buf);

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret)
		*state = get_unaligned_t(uint32_t, t.rx.buf);

	return ret;
}

int scmi_proto_pd_power(struct scmi_protocol *proto, uint32_t id, bool power_on)
{
	int ret;
	uint32_t state, ret_state;

	if (power_on)
		state = SCMI_POWER_STATE_GENERIC_ON;
	else
		state = SCMI_POWER_STATE_GENERIC_OFF;

	ret = scmi_power_state_set(proto, id, state);
	if (!ret)
		ret = scmi_power_state_get(proto, id, &ret_state);
	if (!ret && state != ret_state) {
		osal_pr_err("%s failed, id %d, power on %d\n", __func__, id, power_on);
		return -EIO;
	}

	return ret;
}

size_t scmi_proto_power_dump(struct scmi_protocol *proto, char *buf, char *name)
{
	size_t len = 0;
	int ret = 0;
	int domain;
	struct power_info *pinfo = NULL;

	if (!proto) {
		osal_pr_err("%s: proto is NULL\n", __func__);
		return 0;
	}

	pinfo = proto->proto_priv;
	if (!pinfo) {
		return 0;
	}

	for (domain = 0; domain < pinfo->num_domains; domain++) {
		struct power_dom_info *dom = pinfo->dom_info + domain;
		uint32_t state =  0;

		/* dump all when name is null. */
		if (name && strncmp(name, dom->name, strlen(name))) {
			continue;
		}

		ret = scmi_power_state_get(proto, domain, &state);
		if (ret) {
			osal_pr_err("scmi_power_state_get err: %s, ret:%d\n",
								dom->name, ret);
			continue;
		}

		len += snprintf(buf + len, SCMI_DUMP_SIZE_POWER,
				"power: %s, dom_id:%d, state:%u\n", dom->name, domain, state);
	}

	return len;
}

int scmi_proto_pd_handle(struct scmi_protocol *proto, void *setting)
{
	int ret = 0;
	struct power_info *pinfo = proto->proto_priv;
	struct hb_hwctrl_pd_setting *pd_setting = setting;

	if (pd_setting->id >= pinfo->num_domains) {
		osal_pr_err("%s err, pd id %d is invalid\n", __func__, pd_setting->id);
		return -EINVAL;
	}

	switch (pd_setting->cmd) {
		case HB_HWCTRL_PD_CMD_ON:
			ret = scmi_proto_pd_power(
				proto, pd_setting->id, true);
			break;
		case HB_HWCTRL_PD_CMD_OFF:
			ret = scmi_proto_pd_power(
				proto, pd_setting->id, false);
			break;
		default:
			osal_pr_err("invalid pd cmd\n");
			return -EINVAL;
	}

	return ret;
}

int scmi_proto_power_init(struct scmi_drv *scmi_drv)
{
	int domain, ret;
	uint32_t version;
	struct power_info *pinfo;
	struct scmi_protocol *proto =
		&scmi_drv->proto[SCMI_PROTOCOL_POWER - SCMI_PROTOCOL_BASE];

	proto->id = SCMI_PROTOCOL_POWER;
	proto->drv = scmi_drv;
	proto->xfer_ops = scmi_drv->xfer_ops;

	ret = proto->xfer_ops->version_get(proto, &version);
	if (ret)
		return ret;

	osal_pr_info("Scmi Power Version %d.%d\n",
		PROTOCOL_REV_MAJOR(version), PROTOCOL_REV_MINOR(version));

	pinfo = calloc(1, sizeof(*pinfo));
	if (!pinfo)
		return -ENOMEM;

	ret = scmi_power_attributes_get(proto, pinfo);
	if (ret) {
		free(pinfo);
		return ret;
	}

	osal_pr_info("scmi power proto, support %d power\n", pinfo->num_domains);

	pinfo->dom_info = calloc(pinfo->num_domains, sizeof(*pinfo->dom_info));
	if (!pinfo->dom_info) {
		free(pinfo);
		return -ENOMEM;
	}

	for (domain = 0; domain < pinfo->num_domains; domain++) {
		struct power_dom_info *dom = pinfo->dom_info + domain;

		scmi_power_domain_attributes_get(proto, domain, dom, version);
	}
	proto->proto_priv = pinfo;

	return 0;
}
