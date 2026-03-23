/*
 * Copyright (C) 2020 Horizon Robotics
 *
 * Zhu Xin <xin01.zhu@horizon.ai>
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */

#include <common.h>
#include <dm.h>
#include <linux/io.h>
#include <dm/lists.h>
#include <dm/device-internal.h>
#include <reset-uclass.h>
#include "reset-j6x.h"

#define HB_MAX_NR_RESETS (256u)
#define RESET_N_CELLS (1)
struct rb_root rs_tree = RB_ROOT;
#define to_j6x_reset_data(p) container_of((p), struct j6x_reset_data, rcdev)

/**
 * j6x_reset_assert() - assert device reset
 * @rcdev: reset controller entity
 * @id: ID of the reset to be asserted
 *
 * This function implements the reset driver op to assert a device's reset
 * using the hobot protocol.
 *
 * Return: 0 for successful request, else a corresponding error value
 */
static int32_t j6x_reset_assert(struct reset_ctl *rcdev)
{
	uint32_t id;
	int32_t ret;

	if (rcdev == NULL) {
		pr_err("%s input invalid\n", __func__);
		return -EINVAL;
	}

	id = lower_32_bits(rcdev->id);
	ret = j6x_rsdev_assert(id);

	return ret;
}

/**
 * j6x_reset_deassert() - deassert device reset
 * @rcdev: reset controller entity
 * @id: ID of the reset to be deasserted
 *
 * This function implements the reset driver op to deassert a device's reset
 * using the hobot protocol.
 *
 * Return: 0 for successful request, else a corresponding error value
 */
static int32_t j6x_reset_deassert(struct reset_ctl *rcdev)
{
	uint32_t id;
	int32_t ret;

	if (rcdev == NULL) {
		pr_err("%s input invalid\n", __func__);
		return -EINVAL;
	}

	id = lower_32_bits(rcdev->id);
	ret = j6x_rsdev_deassert(id);

	return ret;
}


/**
 * j6x_reset_of_xlate() - translate a set of OF arguments to a reset ID
 * @rcdev: reset controller entity
 * @reset_spec: OF reset argument specifier
 *
 * This function performs the translation of the reset argument specifier
 * values defined in a reset consumer device node. The function allocates a
 * reset control structure for that device reset, and will be used by the
 * driver for performing any reset functions on that reset.
 *
 * Return: 0 for successful request, else a corresponding error value
 */
static int32_t j6x_reset_of_xlate(struct reset_ctl *rcdev,
			struct ofnode_phandle_args *args)
{
	if ((rcdev == NULL) || (args == NULL)) {
		pr_err("%s input invalid\n", __func__);
		return -EINVAL;
	}

	if (args->args[0] > HB_MAX_NR_RESETS) {
		pr_err("input invalid\n");
		return -EINVAL;
	}

	rcdev->id = args->args[0];

	return 0;
}

static int j6x_reset_request(struct reset_ctl *reset_ctl)
{
	debug("%s(reset_ctl=%p) (dev=%p, id=%lu)\n", __func__, reset_ctl,
	      reset_ctl->dev, reset_ctl->id);

	return 0;
}

static int j6x_reset_free(struct reset_ctl *reset_ctl)
{
	debug("%s(reset_ctl=%p) (dev=%p, id=%lu)\n", __func__, reset_ctl,
	      reset_ctl->dev, reset_ctl->id);

	return 0;
}

static const struct reset_ops j6x_reset_ops = {
	.rst_assert = j6x_reset_assert,
	.rst_deassert = j6x_reset_deassert,
	.of_xlate = j6x_reset_of_xlate,
	.request = j6x_reset_request,
	.rfree = j6x_reset_free,
};

static const struct udevice_id j6x_reset_dt_ids[] = {
	{
		.compatible = "hobot,j6x-reset",
	},
	{},
};

static int j6x_reset_probe(struct udevice *dev)
{
	return 0;
}

static int j6x_reset_bind(struct udevice *dev)
{
	int ret;
	j6x_reset_dev *entry;
	j6x_reset_dev *start_entry = ll_entry_start(
		j6x_reset_dev, j6x_reset_controller_list);
	int entry_count = ll_entry_count(
		j6x_reset_dev, j6x_reset_controller_list);

	for (entry = start_entry; entry != start_entry + entry_count; entry++) {
		ret = j6x_rsdev_init(entry);
		if (ret) {
			pr_err("Failed to init reset device %s %d\n", entry->name, entry->id);
			continue;
		}
		debug("Register reset device %s %d\n", entry->name, entry->id);
	}

	return 0;
}

U_BOOT_DRIVER(j6x_reset) = {
	.name = "j6x_reset",
	.id = UCLASS_RESET,
	.of_match = j6x_reset_dt_ids,
	.probe = j6x_reset_probe,
	.bind = j6x_reset_bind,
	.ops = &j6x_reset_ops,
};
