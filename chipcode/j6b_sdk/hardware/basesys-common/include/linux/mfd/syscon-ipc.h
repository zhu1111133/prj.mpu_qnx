/**
 * @file syscon-ipc.h
 *
 * @NO{S18E15C02}
 *
 * @ASIL{D}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef __LINUX_MFD_SYSCON_IPC_H__
#define __LINUX_MFD_SYSCON_IPC_H__

#include <linux/err.h>
#include <linux/errno.h>
#include <linux/mfd/syscon.h>
#include <linux/regmap.h>
#include <linux/module.h>
#include <linux/of.h>

extern struct regmap *(_syscon_ipc_node_to_regmap)(struct device_node *np);

static inline
struct regmap *syscon_ipc_node_to_regmap(struct device_node *np, uint32_t idx)
{
	struct regmap *(*scon_func)(struct device_node *np);
	phandle regmap_phandle;
	struct device_node *regmap_node;
	int32_t ret;
	struct regmap *map;

	ret = of_property_read_u32_index(np, "regmap-reg", idx,
					 &regmap_phandle);
	if (ret) {
		pr_err("%pOF reg regmap-reg failed, ret is %d\n", np, ret);
		return ERR_PTR(ret);
	}

	regmap_node = of_find_node_by_phandle(regmap_phandle);
	if (regmap_node == NULL) {
		pr_err("%pOF find idx %u phandle failed\n", np, idx);
		return ERR_PTR(-EINVAL);
	}

	scon_func = symbol_get(_syscon_ipc_node_to_regmap);
	if (scon_func) {
		map = scon_func(regmap_node);
	} else {
		pr_info("%s: %pOF use fallback mode\n", __func__, np);
		map =  syscon_node_to_regmap(regmap_node);
	}

	return map;
}

#endif /* __LINUX_MFD_SYSCON_IPC_H__ */
