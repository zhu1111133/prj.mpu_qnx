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

static int get_system_addr_from_fdt(void *fdt, mem_scan_range_t *systemaddr)
{
	int node;
	int err;
	int32_t idx = 0;
	size_t i;
	uint64_t reg_base;
	uint64_t reg_size;

	node = fdt_path_offset(fdt, "/mem-scan/system-memory");
	if (node < 0) {
		printf("%s: cannot find system-memory\n", __func__);
		return -1;
	}

	for (i = 0; i < MAX_RANGES; ++i) {
		systemaddr->ranges[idx].header.property = TPD_PROPERTY_ONE(sizeof(Range_tpd_t));
		systemaddr->ranges[idx].header.type = CONF_MEM_SCAN_TYPE_SYSTEMADDR;

		systemaddr->ranges[idx].start.tp.type = CONF_MEM_SCAN_TYPE_RANGE_START;
		systemaddr->ranges[idx].start.tp.property = TPD_PROPERTY_ONE(sizeof(tpd_t));

		systemaddr->ranges[idx].end.tp.type = CONF_MEM_SCAN_TYPE_RANGE_END;
		systemaddr->ranges[idx].end.tp.property = TPD_PROPERTY_ONE(sizeof(tpd_t));
	}

	while (1) {
		err = fdt_get_reg_props_by_index(fdt, node, idx, &reg_base,
						&reg_size);
		if (err < 0)
			break;

		systemaddr->ranges[idx].start.data[0] = (uint32_t) reg_base;
		systemaddr->ranges[idx].start.data[1] = (uint32_t) (reg_base >> 32);
		systemaddr->ranges[idx].end.data[0] = (uint32_t) (reg_base + reg_size);
		systemaddr->ranges[idx].end.data[1] = (uint32_t) ((reg_base + reg_size) >> 32);

		idx++;
	}

	if (err != (-FDT_ERR_BADVALUE)) {
		printf("%s: system-memory not correct, error is %d\n", __func__, err);
		return -1;
	}

	systemaddr->header.property = TPD_PROPERTY_MULTI(sizeof(mem_scan_range_t), idx);

	return 0;
}

static int get_reserve_addr_from_fdt(void *fdt, mem_scan_range_t *reserveaddr)
{
	int node;
	int err;
	int32_t idx = 0;
	int i;
	uint64_t reg_base;
	uint64_t reg_size;

	node = fdt_path_offset(fdt, "/mem-scan/reserve-memory");
	if (node < 0) {
		printf("%s: cannot find reserve-memory\n", __func__);
		return -1;
	}

	for (i = 0; i < MAX_RANGES; ++i) {
		reserveaddr->ranges[idx].header.property = TPD_PROPERTY_ONE(sizeof(Range_tpd_t));
		reserveaddr->ranges[idx].header.type = CONF_MEM_SCAN_TYPE_RESERVEADDR;

		reserveaddr->ranges[idx].start.tp.type = CONF_MEM_SCAN_TYPE_RANGE_START;
		reserveaddr->ranges[idx].start.tp.property = TPD_PROPERTY_ONE(sizeof(tpd_t));

		reserveaddr->ranges[idx].end.tp.type = CONF_MEM_SCAN_TYPE_RANGE_END;
		reserveaddr->ranges[idx].end.tp.property = TPD_PROPERTY_ONE(sizeof(tpd_t));
	}

	while (1) {
		err = fdt_get_reg_props_by_index(fdt, node, idx, &reg_base,
						&reg_size);
		if (err < 0)
			break;

		reserveaddr->ranges[idx].start.data[0] = (uint32_t) reg_base;
		reserveaddr->ranges[idx].start.data[1] = (uint32_t) (reg_base >> 32);
		reserveaddr->ranges[idx].end.data[0] = (uint32_t) (reg_base + reg_size);
		reserveaddr->ranges[idx].end.data[1] = (uint32_t) ((reg_base + reg_size) >> 32);

		idx++;
	}

	if (err != (-FDT_ERR_BADVALUE)) {
		printf("%s: system-memory not correct, error is %d\n", __func__, err);
		return -1;
	}

	reserveaddr->header.property = TPD_PROPERTY_MULTI(sizeof(mem_scan_range_t), idx);

	return 0;
}

int hb_fdt_to_mem_scan_config(void *fdt)
{
	int err;
	int node;
	hb_bl31_mem_scan_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_mem_scan_config_t))),
		.systemaddr = {
			.header = CONF_TP_INFO(CONF_MEM_SCAN_TYPE_NONE, TPD_PROPERTY_MULTI(sizeof(mem_scan_range_t), MAX_RANGES)),
		},
		.reserveaddr = {
			.header = CONF_TP_INFO(CONF_MEM_SCAN_TYPE_NONE, TPD_PROPERTY_MULTI(sizeof(mem_scan_range_t), MAX_RANGES)),
		},
	};

	node = fdt_path_offset(fdt, "/mem-scan");
	if (node < 0) {
		printf("%s: skip memory scan\n", __func__);
		return 0;
	}

	conf.header.type = conf_mem_scan;

	err = get_system_addr_from_fdt(fdt, &conf.systemaddr);
	if (err) {
		printf("%s: get system addr failed, ret is %d\n", __func__, err);
		return 0;
	}

	conf.systemaddr.header.type = CONF_MEM_SCAN_TYPE_SYSTEMADDR;

	err = get_reserve_addr_from_fdt(fdt, &conf.reserveaddr);
	if (err) {
		printf("%s: get reserve addr failed, ret is %d\n", __func__, err);
		return 0;
	}

	conf.systemaddr.header.type = CONF_MEM_SCAN_TYPE_RESERVEADDR;

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_mem_scan]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_mem_scan_register(void) __attribute__((constructor));

static void fconf_mem_scan_register(void)
{
    static bl31_config_t conf = {
        .func = hb_fdt_to_mem_scan_config,
        .name = CONF_MEM_SCAN,
    };

    bl31_conf_vector[conf_mem_scan] = &conf;
}
