// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2023 Horizon, Inc
 * Written by Ming.yu <ming.yu@horizon.cc>
 */

#include <common.h>
#include <dm.h>
#include <fdtdec.h>
#include <fdt_support.h>
#include <log.h>
#include <malloc.h>
#include <linux/libfdt.h>
#include <dm/of_access.h>
#include <dm/of_addr.h>
#include <dm/ofnode.h>
#include <linux/err.h>
#include <linux/ioport.h>
#include <asm/global_data.h>

int hb_ofnode_read_u32_index(ofnode node, const char *propname, int index,
			  u32 *outp)
{
	const fdt32_t *cell;
	int len;

	assert(ofnode_valid(node));
	debug("%s: %s: ", __func__, propname);

	cell = fdt_getprop(gd->arch.hw_config_fdt, ofnode_to_offset(node), propname,
			   &len);
	if (!cell) {
		debug("(not found)\n");
		return -EINVAL;
	}

	if (len < (sizeof(int) * (index + 1))) {
		debug("(not large enough)\n");
		return -EOVERFLOW;
	}

	*outp = fdt32_to_cpu(cell[index]);
	debug("%#x (%d)\n", *outp, *outp);

	return 0;
}

int hb_ofnode_read_u32(ofnode node, const char *propname, u32 *outp)
{
	return hb_ofnode_read_u32_index(node, propname, 0, outp);
}

int hb_ofnode_read_u32_array(ofnode node, const char *propname,
			  u32 *out_values, size_t sz)
{
	assert(ofnode_valid(node));
	debug("%s: %s: ", __func__, propname);

        return fdtdec_get_int_array(gd->arch.hw_config_fdt,
                                        ofnode_to_offset(node), propname,
                                        out_values, sz);

}

ofnode hb_ofnode_path(const char *path)
{
	return offset_to_ofnode(fdt_path_offset(gd->arch.hw_config_fdt, path));
}

const void *hb_ofnode_read_prop(ofnode node, const char *propname, int *sizep)
{
	const char *val = NULL;
	int len;

	assert(ofnode_valid(node));
	debug("%s: %s: ", __func__, propname);

        val = fdt_getprop(gd->arch.hw_config_fdt, ofnode_to_offset(node),
                                propname, &len);

	if (!val) {
		debug("<not found>\n");
		if (sizep)
			*sizep = -FDT_ERR_NOTFOUND;
		return NULL;
	}
	if (sizep)
		*sizep = len;

	return val;
}

const char *hb_ofnode_read_string(ofnode node, const char *propname)
{
	const char *str;
	int len;

	str = hb_ofnode_read_prop(node, propname, &len);
	if (!str)
		return NULL;

	if (strnlen(str, len) >= len) {
		debug("<invalid>\n");
		return NULL;
	}
	debug("%s\n", str);

	return str;
}

ofnode hb_ofnode_by_compatible(ofnode from, const char *compat)
{
        return offset_to_ofnode(fdt_node_offset_by_compatible(
                        gd->arch.hw_config_fdt, ofnode_to_offset(from), compat));
}
