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
#include <hb_bl31_config.h>

static int hb_fdt_to_scmi_config(void *fdt)
{
	int32_t node, err;
	hb_bl31_scmi_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_scmi_config_t))),
		.mcusram_for_atf_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_SCMI_TYPE_MCUSRAM_BASE),
		.mcusram_for_atf_size = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_SCMI_TYPE_MCUSRAM_SIZE),
		.ipc_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_SCMI_TYPE_IPC_BASE),
		.ipc_for_atf_idx = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_SCMI_TYPE_IPC_IDX),
		.timeout = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_SCMI_TYPE_MBX_TIMEOUT),
	};

	node = fdt_node_offset_by_compatible(fdt, -1, "hobot,sigi-scmi-atf");
	if (node < 0) {
		printf("Can't found sram register from node, please setup it\n");
		return 0;
	}

	conf.header.type = conf_scmi;

	err = fdt_get_reg_props_by_index(fdt, node, 0,
					 (uintptr_t *) &conf.mcusram_for_atf_base.data,
					 (size_t *) &conf.mcusram_for_atf_size.data);
	if (err)
		return 0;

	err = fdt_read_uint64(fdt, node, "ipc_base", (uint64_t *) &conf.ipc_base.data);
	if (err < 0) {
		printf("Can't found ipc base from node, please setup it\n");
		return 0;
	}

	err = fdt_read_uint32(fdt, node, "ipc_idx", &conf.ipc_for_atf_idx.data[0]);
	if (err < 0) {
		conf.ipc_for_atf_idx.data[0] = (uint32_t) UINT32_MAX;
		printf("Can't found ipc index from node, please setup it\n");
		return 0;
	}

	err = fdt_read_uint32(fdt, node, "timeout", &conf.timeout.data[0]);
	if (err < 0) {
		printf("Can't found timeout from node, set default value\n");
	}

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_scmi]->name,
                                   (void *)&conf, sizeof(conf));
}

static void fconf_add_scmi_func(void) __attribute__((constructor));

static void fconf_add_scmi_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_scmi_config,
		.name = CONF_SCMI,
	};

	bl31_conf_vector[conf_scmi] = &conf;
}
