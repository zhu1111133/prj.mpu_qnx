#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "../include/scmi_common.h"
#include "../include/scmi_protocol.h"

enum scmi_base_protocol_cmd {
	BASE_DISCOVER_VENDOR = 0x3,
	BASE_DISCOVER_SUB_VENDOR = 0x4,
	BASE_DISCOVER_IMPLEMENT_VERSION = 0x5,
	BASE_DISCOVER_LIST_PROTOCOLS = 0x6,
	BASE_DISCOVER_AGENT = 0x7,
	BASE_NOTIFY_ERRORS = 0x8,
	BASE_SET_DEVICE_PERMISSIONS = 0x9,
	BASE_SET_PROTOCOL_PERMISSIONS = 0xa,
	BASE_RESET_AGENT_CONFIGURATION = 0xb,
};

struct scmi_msg_resp_base_attributes {
	uint8_t num_protocols;
	uint8_t num_agents;
	uint16_t reserved;
};

static int scmi_proto_base_attributes_get(struct scmi_protocol *proto)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_msg_resp_base_attributes *attr_info;
	struct scmi_version *ver = proto->proto_priv;

	ret = proto->xfer_ops->xfer_get_init(proto, PROTOCOL_ATTRIBUTES,
				      0, sizeof(*attr_info), &t);
	if (ret)
		return ret;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret) {
		attr_info = (struct scmi_msg_resp_base_attributes *)t.rx.buf;
		ver->num_proto = attr_info->num_protocols;
		ver->num_agent = attr_info->num_agents;
	}

	return ret;
}

static int
scmi_proto_base_vendor_id_get(struct scmi_protocol *proto, bool sub_vendor)
{
	uint8_t cmd;
	int ret, size;
	char *vendor_id;
	struct scmi_xfer t;
	struct scmi_version *ver = proto->proto_priv;

	if (sub_vendor) {
		cmd = BASE_DISCOVER_SUB_VENDOR;
		vendor_id = ver->sub_vend_id;
		size = ARRAY_SIZE(ver->sub_vend_id);
	} else {
		cmd = BASE_DISCOVER_VENDOR;
		vendor_id = ver->vend_id;
		size = ARRAY_SIZE(ver->vend_id);
	}

	ret = proto->xfer_ops->xfer_get_init(proto, cmd, 0, size, &t);
	if (ret)
		return ret;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (ret == 0) {
		ret = snprintf(vendor_id, size, "%s", t.rx.buf);
		if (ret > SCMI_NAME_MAX_SIZE) {
			osal_pr_err("%s: string copy overflow\n", __func__);
		}
	}

	return ret;
}

static int
scmi_proto_base_implementation_version_get(struct scmi_protocol *proto)
{
	int ret;
	struct scmi_xfer t;
	struct scmi_version *ver = proto->proto_priv;

	ret = proto->xfer_ops->xfer_get_init(proto, BASE_DISCOVER_IMPLEMENT_VERSION,
				      0, sizeof(uint32_t), &t);
	if (ret)
		return ret;

	ret = proto->xfer_ops->do_xfer(proto, &t);
	if (!ret)
		ver->impl_ver = *(uint32_t *)t.rx.buf;

	return ret;
}

static int
scmi_base_implementation_list_get(struct scmi_protocol *proto,
				  uint8_t *protocols_imp)
{
	uint8_t *list;
	int ret, loop;
	struct scmi_xfer t;
	uint32_t *num_skip, *num_ret;
	uint32_t tot_num_ret = 0, loop_num_ret;
	struct scmi_version *ver = proto->proto_priv;

	ret = proto->xfer_ops->xfer_get_init(proto, BASE_DISCOVER_LIST_PROTOCOLS,
				      sizeof(*num_skip), 0, &t);
	if (ret)
		return ret;

	num_skip = (uint32_t *)t.tx.buf;
	num_ret = (uint32_t *)t.rx.buf;
	list = (uint8_t *)t.rx.buf + sizeof(*num_ret);

	do {
		size_t real_list_sz;
		uint32_t calc_list_sz;

		/* Set the number of protocols to be skipped/already read */
		*num_skip = tot_num_ret;

		ret = proto->xfer_ops->do_xfer(proto, &t);
		if (ret)
			break;

		loop_num_ret = *num_ret;
		if (!loop_num_ret)
			break;

		if (loop_num_ret > ver->num_proto - tot_num_ret) {
			osal_pr_info("No. Returned protocols > Total protocols.\n");
			break;
		}

		if (t.rx.len < (sizeof(uint32_t) * 2)) {
			osal_pr_err("Truncated reply - rx.len:%zd\n",t.rx.len);
			ret = -EPROTO;
			break;
		}

		real_list_sz = t.rx.len - sizeof(uint32_t);
		calc_list_sz = (1 + (loop_num_ret - 1) / sizeof(uint32_t)) *
				sizeof(uint32_t);
		if (calc_list_sz != real_list_sz) {
			osal_pr_info("Malformed reply - real_sz:%zd  calc_sz:%u  (loop_num_ret:%d)\n",
				 real_list_sz, calc_list_sz, loop_num_ret);
			/*
			 * Bail out if the expected list size is bigger than the
			 * total payload size of the received reply.
			 */
			if (calc_list_sz > real_list_sz) {
				ret = -EPROTO;
				break;
			}
		}

		for (loop = 0; loop < loop_num_ret; loop++)
			protocols_imp[tot_num_ret + loop] = *(list + loop);

		tot_num_ret += loop_num_ret;

		proto->xfer_ops->reset_rx_to_maxsz(proto, &t);
	} while (tot_num_ret < ver->num_proto);

	return ret;
}

int scmi_proto_base_init(struct scmi_drv *scmi_drv)
{
	int ret;
	uint32_t result;
	struct scmi_protocol *proto = &scmi_drv->proto[0];
	struct scmi_version *version = &scmi_drv->version;

	proto->id = SCMI_PROTOCOL_BASE;
	proto->drv = scmi_drv;
	proto->xfer_ops = scmi_drv->xfer_ops;

	ret = proto->xfer_ops->version_get(proto, &result);
	if (ret)
		return ret;

	version->major = PROTOCOL_REV_MAJOR(result),
	version->minor = PROTOCOL_REV_MINOR(result);
	proto->proto_priv = &scmi_drv->version;

	ret = scmi_proto_base_attributes_get(proto);
	if (ret)
		return ret;

	scmi_drv->proto_supported = calloc(version->num_proto, sizeof(uint8_t));
	if (!scmi_drv->proto_supported)
		return -ENOMEM;

	scmi_proto_base_vendor_id_get(proto, false);
	scmi_proto_base_vendor_id_get(proto, true);
	scmi_proto_base_implementation_version_get(proto);

	scmi_base_implementation_list_get(proto, scmi_drv->proto_supported);

	osal_pr_info("SCMI Protocol v%d.%d '%s:%s' Firmware version 0x%x\n",
		 version->major, version->minor, version->vend_id,
		 version->sub_vend_id, version->impl_ver);
	osal_pr_info("Found %d protocol(s) %d agent(s)\n", version->num_proto,
		version->num_agent);

	return 0;
}