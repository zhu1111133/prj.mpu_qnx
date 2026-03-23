/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <libfdt.h>
#include <common/fdt_wrappers.h>
#include <errno.h>
#include <hb_bl31_config.h>

static void hb_get_fmu_base(void *fdt, hb_bl31_int_router_config_t *conf)
{
	int node;
	int err;
	uintptr_t fmu_base;

	node = fdt_node_offset_by_compatible(fdt, -1, "arm,gic-v3-fmu");
	if (node < 0) {
		printf("Can not found fmu node from dtb\n");
		return;
	}
	SET_TPD_TYPE(&conf->fmu_base, CONF_INT_ROUTER_TYPE_FMU_BASE);

	err = fdt_get_reg_props_by_index(
		fdt, node, 0, &fmu_base, NULL);
	if (err < 0) {
		printf("Can not found fmu base from node\n");
		return;
	}

	SET_TPD_MEMBER_64(conf, fmu_base, fmu_base);
}

static int hb_fdt_to_int_router_config(void *fdt)
{
	int err;
	int node;
	uint32_t sys_info_reg_addr;
	hb_bl31_int_router_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_int_router_config_t))),
		.sys_info_reg = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_INT_ROUTER_TYPE_NONE),
		.fmu_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_INT_ROUTER_TYPE_NONE),
	};

	node = fdt_path_offset(fdt, "/int-router");
	if (node < 0) {
		printf("%s: skip int router setup\n", __func__);
		return 0;
	}

	conf.header.type = conf_int_router;

	err = fdt_read_uint32(fdt, node, "sys_info_reg", &sys_info_reg_addr);
	if (err == 0) {
		TPD_POPULATE(conf.sys_info_reg, CONF_INT_ROUTER_TYPE_SYS_INFO_REG, sys_info_reg_addr);
	}

	hb_get_fmu_base(fdt, &conf);

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_int_router]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_add_int_router_func(void) __attribute__((constructor));

static void fconf_add_int_router_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_int_router_config,
		.name = CONF_INT_ROUTER,
	};

	bl31_conf_vector[conf_int_router] = &conf;
}
