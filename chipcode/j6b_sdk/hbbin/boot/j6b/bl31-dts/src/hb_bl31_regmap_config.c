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

static int32_t regmap_fdtinfo_init(const void *fdt, int32_t node,
								   hb_bl31_regmap_config_t *conf)
{
	int32_t err, child;
	uint64_t reg_base;
	uint64_t reg_size;
	uint32_t permission;
	uint32_t passwd = 0U;
	uint32_t idx = 0U;
	conf_regmap_array_t *regmaps = &conf->regmaps;

	/* coverity[misra_c_2012_rule_20_7_violation], ## violation reason SYSSW_V_20.7_01 */
	fdt_for_each_subnode(child, fdt, node) {
		SET_TP_HEADER(regmaps->regmap[idx].header,
					  CONF_REGMAP_TYPE_REGMAP,
					  TPD_PROPERTY_ONE(sizeof(conf_regmap_t)));
		err = fdt_get_reg_props_by_index(fdt, child, 0, &reg_base,
						 &reg_size);
		if (err < 0) {
			printf("Can't found reg from child%d, please setup it\n", child);
			continue;
		}
		TPD_POPULATE_64(regmaps->regmap[idx].base, CONF_REGMAP_TYPE_REGMAP_BASE, reg_base);
		TPD_POPULATE_64(regmaps->regmap[idx].size, CONF_REGMAP_TYPE_REGMAP_SIZE, reg_size);

		err = fdt_read_uint32(fdt, child, "permission", &permission);
		if (err < 0) {
			printf("Can't found reg permission from child%d, please setup it\n", child);
			continue;
		}
		TPD_POPULATE(regmaps->regmap[idx].permission, CONF_REGMAP_TYPE_REGMAP_PERM, permission);

		err = fdt_read_uint32(fdt, child, "passwd", &passwd);
		if (err < 0) {
			printf("Can't found reg passwd from child%d\n", child);
			passwd = 0U;
		}
		TPD_POPULATE(regmaps->regmap[idx].passwd, CONF_REGMAP_TYPE_REGMAP_PASSWD, passwd);

		idx++;
	}

	if (0U < idx) {
		SET_TP_HEADER(regmaps->header,
					  CONF_REGMAP_TYPE_REGMAP,
					  TPD_PROPERTY_MULTI(sizeof(conf_regmap_array_t), idx));
	}

	return 0;
}

/**
 * @NO{S02E01C05}
 * @ASIL{B}
 * @brief: fconfig for regmap drv
 *
 * @param[in] config: fdt addr
 * @retval 0 on success, error value if failed.
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int hb_fdt_to_regmap_config(void *fdt)
{
	int32_t node, err;
	hb_bl31_regmap_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_regmap_config_t))),
		.conf_version = {
			.header = CONF_TP_INFO(CONF_REGMAP_TYPE_NONE, TPD_PROPERTY_ONE(sizeof(hb_conf_version_t))),
		},
		.regmaps = {
			.header = CONF_TP_INFO(CONF_REGMAP_TYPE_NONE, TPD_PROPERTY_ONE(sizeof(conf_regmap_array_t))),
		},
	};
	uint32_t regmap_version[3] = {0};

	node = fdt_node_offset_by_compatible(fdt, -1, "tee-regmap");
	if (node < 0) {
		printf("Can't found regmap register node, please setup it\n");
		return 0;
	}
	conf.header.type = conf_regmap;

	err = fdt_read_uint32_array(fdt, node, "version", 3, regmap_version);
	if (err < 0) {
		printf("Can't found version from node%d,"
				"please setup it\n", node);
		return 0;
	}
	SET_TP_HEADER(conf.conf_version.header,
				  CONF_REGMAP_TYPE_VERSION,
				  TPD_PROPERTY_ONE(sizeof(hb_conf_version_t)));

	TPD_POPULATE(conf.conf_version.major,
				 CONF_REGMAP_TYPE_VERSION_MAJOR,
				 regmap_version[0]);
	TPD_POPULATE(conf.conf_version.minor,
				 CONF_REGMAP_TYPE_VERSION_MINOR,
				 regmap_version[1]);
	TPD_POPULATE(conf.conf_version.patch,
				 CONF_REGMAP_TYPE_VERSION_PATCH,
				 regmap_version[2]);

	err = regmap_fdtinfo_init(fdt, node, &conf);
	if (err < 0) {
		printf("Parse regmap array failed\n");
		return 0;
	}

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_regmap]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_add_regmap_func(void) __attribute__((constructor));

static void fconf_add_regmap_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_regmap_config,
		.name = CONF_REGMAP,
	};

	bl31_conf_vector[conf_regmap] = &conf;
}
