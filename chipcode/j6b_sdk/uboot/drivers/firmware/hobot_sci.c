/*
 * hobot_sci.c --- Horizon System Control Interface
 *
 * Copyright (C) 2020, , all rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#include <common.h>
#include <syscon.h>
#include <regmap.h>
#include <errno.h>
#include <mailbox.h>
#include <dm/device.h>
#include <linux/err.h>
#include <reset-uclass.h>
#include <dm/lists.h>
#include <dm/uclass.h>
#include <asm/arch/hb_regmap.h>
#include "hobot_sci.h"

/**
 * struct hobot_sci_info - Structure representing a Horizon SCI instance
 * @dev:	Device pointer
 * @regmap:	regmap to access register.
 */
struct hobot_sci_info {
	struct udevice *dev;
	struct regmap *regmap;
};

struct regmap *hobot_sci_regmap(char *name)
{
	struct hobot_sci_info *info = NULL;
	int i;
	static struct {
		const char *name;
		struct hobot_sci_info *info;
	} devs[] = {
		{ .name = SCI_BOOT_FLAGS, .info = NULL},
		{ .name = SCI_ANO_BOOTCNT, .info = NULL},
	};

	for (i = 0; i < ARRAY_SIZE(devs); i++) {
		if (strcmp(devs[i].name, name)) {
			continue;
		}
		info = devs[i].info;
		break;
	}
	if (i == ARRAY_SIZE(devs)) {
		printf("invalid device name:%s\n", name);
		return NULL;
	}
	if (!info) {
		struct udevice *dev = NULL;
		int ret;

		ret = uclass_get_device_by_name(UCLASS_FIRMWARE,
						name,
						&dev);
		if (ret) {
			printf("get %s devcie failed, ret=%d,"
				"please setup properly!\n", name, ret);
			return NULL;
		}

		info = dev_get_priv(dev);
		if (i < ARRAY_SIZE(devs))
			devs[i].info = info;
	}

	return info->regmap;
}

/**
 * hobot_sci_probe() - Basic probe
 * @dev:	corresponding system controller interface device
 *
 * Return: 0 if all goes good, else appropriate error message.
 */
static int hobot_sci_probe(struct udevice *dev)
{
	struct hobot_sci_info *info = dev_get_priv(dev);
	struct regmap *regmap;

	debug("%s(dev=%p)\n", __func__, dev);

	regmap = syscon_node_to_regmap(dev->node_);
	if (IS_ERR(regmap)) {
		pr_err("%s: unable to find regmap (%ld)\n", __func__,
		       PTR_ERR(regmap));
		return PTR_ERR(regmap);
	}

	info->regmap = regmap;

	return 0;
}

static const struct udevice_id hobot_sci_ids[] = {
	{
		.compatible = "hobot,j6-sci",
	},
	{ /* Sentinel */ },
};

U_BOOT_DRIVER(hobot_sci) = {
	.name = "hobot_sci",
	.id = UCLASS_FIRMWARE,
	.of_match = hobot_sci_ids,
	.probe = hobot_sci_probe,
	.priv_auto = sizeof(struct hobot_sci_info),
};
