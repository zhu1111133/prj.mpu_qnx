/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (c) 2020 Horizon, Inc
 * Written by Zhaohui Shi <zhaohui.shi@horizon.ai>
 */
#include <common.h>
#include <dm.h>
#include <errno.h>
#include <linux/libfdt.h>
#include <malloc.h>
#include <mapmem.h>
#include <regmap.h>
#include <asm/io.h>
#include <dm/of_addr.h>
#include <linux/ioport.h>
#include <linux/arm-smccc.h>
#include <asm/arch/hb_regmap.h>
#include <hb_ofnode.h>

static int regmap_tee_read32le(struct regmap *map,
					uint offset, uint *valp)
{
	struct arm_smccc_res res;

	arm_smccc_smc(map->para.tee.fid, map->para.tee.r_cmd,
				  map->ranges[0].start + offset,
				  0, 0, 0, 0, 0, &res);

	if (res.a0 != 0) {
		pr_err("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);
		return res.a0;
	}
	*valp = le32_to_cpu(res.a1);

	return 0;
}

static int regmap_tee_write32le(struct regmap *map, uint offset, uint val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(map->para.tee.fid, map->para.tee.w_cmd,
				  map->ranges[0].start + offset,
				  cpu_to_le32(val), 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		pr_err("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);
		return res.a0;
	}

	return 0;
}

static int regmap_tee_update_bits32le(struct regmap *map,
					       uint offset, uint mask, uint val)
{
	struct arm_smccc_res res;

	arm_smccc_smc(map->para.tee.fid, map->para.tee.u_cmd,
				  map->ranges[0].start + offset,
				  cpu_to_le32(val), cpu_to_le32(mask), 0, 0, 0, &res);

	if (res.a0 != 0) {
		pr_err("%s: return failed with status: %d\n", __func__, (int32_t)res.a0);
		return res.a0;
	}

	return 0;
}

int regmap_get_tee_mailbox_para(ofnode node, struct regmap *map)
{
	const char * method;
	int32_t ret = 0;
	int32_t major_version = 0;
	int32_t minor_version = 0;
	int32_t patch_version = 0;
	int32_t dtb_type = 0;
	ofnode dev_node;

	method = ofnode_read_string(node, "method");

	if (method == NULL) {
		map->method = REGMAP_OTHER;
		return 0;
	} else if (strncmp(method, "smc", strlen("smc")) == 0) {
		map->method = REGMAP_SMC;
	} else if (strncmp(method, "mailbox", strlen("mailbox")) == 0) {
		map->method = REGMAP_MAILBOX;
	} else {
		map->method = REGMAP_OTHER;
		return 0;
	}

#define GET_OFNODE_U32(type, node, name, index, dst)					\
	do {								\
		if (type == DTB_NORMAL)  \
			ret = ofnode_read_u32_index(node, name, index, dst);  \
		else  \
			ret = hb_ofnode_read_u32_index(node, name, index, dst);  \
		if (ret) {						\
			pr_err("%s: failed to get " name "\n", __func__); \
			return -1;					\
		}							\
	} while(0)

#if CONFIG_IS_ENABLED(HB_HW_CONFIG_DTB)
	dtb_type = DTB_HB_HW;
	dev_node = hb_ofnode_by_compatible(ofnode_null(), "tee-regmap");
	if (!ofnode_valid(dev_node)) {
		pr_err("can not compatible device: tee-regmap\n");
		return -1;
	}
#else
	dtb_type = DTB_NORMAL;
	dev_node = node;
#endif
	GET_OFNODE_U32(dtb_type, dev_node, "version", 0, &major_version);
	GET_OFNODE_U32(dtb_type, dev_node, "version", 1, &minor_version);
	GET_OFNODE_U32(dtb_type, dev_node, "version", 2, &patch_version);
	debug("regmap_tee_mailbox version: %d.%d.%d\n", major_version, minor_version, patch_version);
	if (REGMAP_VERSION_MATCH(major_version, minor_version) == 0) {
		printf("regmap version is not matched, device version:%d.%d.%d, driver version:%d.%d.%d\n",
			major_version, minor_version, patch_version,
			REGMAP_VER_MAJOR, REGMAP_VER_MINOR, REGMAP_VER_PATCH);
		return -1;
	}

	if (map->method == REGMAP_SMC) {
		GET_OFNODE_U32(dtb_type, dev_node, "fid", 0, &map->para.tee.fid);
		GET_OFNODE_U32(dtb_type, dev_node, "r_cmd", 0, &map->para.tee.r_cmd);
		GET_OFNODE_U32(dtb_type, dev_node, "w_cmd", 0, &map->para.tee.w_cmd);
		GET_OFNODE_U32(dtb_type, dev_node, "u_cmd", 0, &map->para.tee.u_cmd);

		map->reg_read = regmap_tee_read32le;
		map->reg_write = regmap_tee_write32le;
		map->reg_update_bits = regmap_tee_update_bits32le;
	} else if (map->method == REGMAP_MAILBOX) {
		/* TODO */
		panic("regmap mailbox method is not implemented\n");
	}
	return 0;
}
