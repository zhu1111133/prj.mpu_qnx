// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2019-2020 Linaro Limited
 */

#define LOG_CATEGORY UCLASS_CLK

#include <common.h>
#include <dm.h>
#include <power-domain-uclass.h>
#include <scmi_agent.h>
#include <scmi_protocols.h>
#include <asm/types.h>

static int32_t scmi_power_domain_request(struct power_domain *power_domain)
{
	log_debug("%s(power_domain=%p)\n", __func__, power_domain);

	return 0;
}

static int32_t scmi_power_domain_free(struct power_domain *power_domain)
{
	log_debug("%s(power_domain=%p)\n", __func__, power_domain);

	return 0;
}

static int32_t scmi_power_domain_set(struct power_domain *power_domain, int32_t state)
{
	int32_t ret;
	struct scmi_power_state_out out;
	struct scmi_power_set_state in = {
		.flags = STATE_SET_SYNC,
		.domain = power_domain->id,
		.state = state,
	};

	struct scmi_msg msg = SCMI_MSG_IN(SCMI_PROTOCOL_ID_POWER_DOMAIN,
					  SCMI_POWER_STATE_SET,
					  in, out);

	ret = devm_scmi_process_msg(power_domain->dev->parent, &msg);
	if (ret) {
		log_err("%s failed to domain ctrl %ld with %d\n",
			__func__, power_domain->id, ret);
		return ret;
	}

	return scmi_to_linux_errno(out.status);
}

static int32_t scmi_power_domain_on(struct power_domain *power_domain)
{
	int32_t ret;

	log_debug("%s(power_domain=%p)\n", __func__, power_domain);

	ret = scmi_power_domain_set(power_domain, 1);
	if(ret) {
		panic("%s failed to domain on %ld with %d\n",
			__func__, power_domain->id, ret);
	}

	return ret;
}

static int32_t scmi_power_domain_off(struct power_domain *power_domain)
{
	int32_t ret;

	log_debug("%s(power_domain=%p)\n", __func__, power_domain);

	ret = scmi_power_domain_set(power_domain, 0);
	if(ret) {
		log_err("%s failed to domain off %ld with %d\n",
			__func__, power_domain->id, ret);
	}

	return ret;
}

static const struct power_domain_ops scmi_power_domain_ops = {
	.request = scmi_power_domain_request,
	.rfree = scmi_power_domain_free,
	.on = scmi_power_domain_on,
	.off = scmi_power_domain_off,
};

static int32_t scmi_power_domain_probe(struct udevice *dev)
{
	log_debug("%s(dev=%p)\n", __func__, dev);

	return 0;
}

U_BOOT_DRIVER(scmi_power_domain) = {
	.name = "scmi_power_domain",
	.id = UCLASS_POWER_DOMAIN,
	.ops = &scmi_power_domain_ops,
	.probe = scmi_power_domain_probe,
};
