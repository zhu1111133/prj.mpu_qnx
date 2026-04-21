/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <libfdt.h>
#include <errno.h>
#include <common/fdt_wrappers.h>
#include <hb_bl31_config.h>

static void hb_fdt_to_rdistif_num(void *fdt, hb_bl31_gic_config_t *conf)
{
	unsigned int *rdistif_num = (unsigned int *) &conf->rdistif_num.data;
	int node = -1;

	*rdistif_num = 0;
	do {
		node = fdt_node_offset_by_compatible(fdt, node, "arm,cortex-a520ae");
		if (node > 0)
			(*rdistif_num)++;
	} while (node >= 0);

	if (*rdistif_num == 0U)
		*rdistif_num = 1;
}

static int hb_fdt_to_gic_config(void *fdt)
{
	int err;
	int node;
	hb_bl31_gic_config_t conf = {
		.header = CONF_TP_INFO(conf_gic, TPD_PROPERTY_ONE(sizeof(hb_bl31_gic_config_t))),
		.gicd_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_GIC_TYPE_GICD_BASE),
		.gicr_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_GIC_TYPE_GICR_BASE),
		.rdistif_num = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_GIC_TYPE_RDISTIF_NUM),
	};

	node = fdt_node_offset_by_compatible(fdt, -1, "arm,gic-v3");
	if (node < 0) {
		printf("Can't found gic node, please setup it\n");
		return -EAGAIN;
	}

	err = fdt_get_reg_props_by_index(
		fdt, node, 0, (uint64_t *)&conf.gicd_base.data, NULL);
	if (err < 0) {
		printf("Can't found gicd base from node, please setup it\n");
		return -EAGAIN;
	}

	err = fdt_get_reg_props_by_index(
		fdt, node, 1, (uint64_t *)&conf.gicr_base.data, NULL);
	if (err < 0) {
		printf("Can't found gicd base from node, please setup it\n");
		return -EAGAIN;
	}

	hb_fdt_to_rdistif_num(fdt, &conf);

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_gic]->name,
                                   (void *)&conf, sizeof(conf));
}

static void fconf_add_gic_func(void) __attribute__((constructor));

static void fconf_add_gic_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_gic_config,
		.name = CONF_GIC,
	};

	bl31_conf_vector[conf_gic] = &conf;
}
