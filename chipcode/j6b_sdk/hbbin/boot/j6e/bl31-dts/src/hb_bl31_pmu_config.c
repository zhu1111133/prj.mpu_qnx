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

static int hb_fdt_to_pmu_config(void *fdt)
{
	int32_t node, err;
	hb_bl31_pmu_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_pmu_config_t))),
		.cpu_pmu_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_CPUPMU_BASE),
		.pmu_version = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_PMU_VERSION),
		.pmu_type = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_PMU_TYPE),
		.top_pmu_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_TOP_PMU_BASE),
		.chip_top_rst_reg = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_CHIP_TOP_RST_REG),
		.chip_top_rst_bit = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_CHIP_TOP_RST_BIT),
		.cpu_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_CPU_BASE),
		.fchm_base = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_FCHM_BASE),
		.fchm_reg_fault_en = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_FCHM_REG_FAULT_EN),
		.fchm_reg_fault = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_PMU_TYPE_FCHM_REG_FAULT),
	};

	node = fdt_node_offset_by_compatible(fdt, -1, "hobot,j6x-pmu");
	if (node < 0) {
		printf("Can't found hobot,j6x-pmu from node, please setup it\n");
		return 0;
	}

	conf.header.type = conf_pmu;

	err = fdt_read_uint32(fdt, node, "pmu_version", &conf.pmu_version.data[0]);
	if (err < 0 || !conf.pmu_version.data[0]) {
		conf.pmu_version.data[0] = UINT32_MAX;
		printf("use older pmu config\n");
	}

	err = fdt_get_reg_props_by_index(fdt, node, 0, (uint64_t *) &conf.cpu_pmu_base.data,
				NULL);
	if (err < 0) {
		printf("Can't found cpu_pmu base from node, please setup it\n");
		return 0;
	}

	err = fdt_read_uint32(fdt, node, "hobot,pmu_type", (uint32_t *) &conf.pmu_type.data);
	if (err < 0) {
		conf.pmu_type.data[0] = (uint32_t) UINT32_MAX;
		printf("Can't get pmu type from node, please setup it\n");
		return 0;
	}

	if (conf.pmu_version.data[0] != 0UL) {
		err = fdt_get_reg_props_by_index(fdt, node, 1, (uint64_t *) &conf.top_pmu_base.data,
					 NULL);
		if (err < 0) {
			printf("Can't found top pmu base from node, please setup it\n");
			return 0;
		}

		err = fdt_read_uint32(fdt, node, "chip_top_rst_reg",
						   &conf.chip_top_rst_reg.data[0]);
		if (err < 0) {
			printf("Can't get chip_top_rst offset from node, please setup it\n");
			return 0;
		}

		err = fdt_read_uint32(fdt, node, "chip_top_rst_bit",
							  &conf.chip_top_rst_bit.data[0]);
		if (err < 0) {
			conf.chip_top_rst_bit.data[0] = (uint32_t) UINT32_MAX;
			printf("Can't get chip_top_rst bit from node, please setup it\n");
			return 0;
		}
	} else {
		node = fdt_node_offset_by_compatible(fdt, -1, "hobot,j6x-cpusys");
		if (node < 0) {
			printf("Can't found cpusys register from node, please setup it\n");
			return 0;
		}

		err = fdt_get_reg_props_by_index(fdt, node, 0, (uint64_t *) &conf.cpu_base.data, NULL);
		if (err < 0) {
			printf("Can't found cpu base from node, please setup it\n");
			return 0;
		}

		/*
		* PMU related
		*/
		node = fdt_node_offset_by_compatible(fdt, -1, "hobot,j6x-fchm");
		if (node < 0) {
			printf("Can't found fchm register from node, please setup it\n");
			return 0;
		}

		err = fdt_get_reg_props_by_index(fdt, node, 0, (uint64_t *) &conf.fchm_base.data, NULL);
		if (err < 0) {
			printf("Can't found fchm base from node, please setup it\n");
			return 0;
		}

		err = fdt_read_uint32(fdt, node, "fchm_reg_fault_en",
							  &conf.fchm_reg_fault_en.data[0]);
		if (err < 0) {
			conf.fchm_reg_fault_en.data[0] = (uint32_t) UINT32_MAX;
			printf("Can't get fchm fault_en offset from node, please setup it\n");
			return 0;
		}

		err = fdt_read_uint32(fdt, node, "fchm_reg_fault",
							  &conf.fchm_reg_fault.data[0]);
		if (err < 0) {
			conf.fchm_reg_fault.data[0] = (uint32_t) UINT32_MAX;
			printf("Can't get fchm fault offset from node, please setup it\n");
			return 0;
		}
	}

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_pmu]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_pmu_register(void) __attribute__((constructor));

static void fconf_pmu_register(void)
{
    static bl31_config_t conf = {
        .func = hb_fdt_to_pmu_config,
        .name = CONF_PMU,
    };

    bl31_conf_vector[conf_pmu] = &conf;
}
