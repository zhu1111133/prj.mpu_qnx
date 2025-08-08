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
static int hb_fdt_to_suspend_mode_config(void *fdt)
{
	int32_t node, err;
	hb_bl31_suspend_mode_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_suspend_mode_config_t))),
        .conf_version = {
            .header = CONF_TP_INFO(CONF_REBOOT_MODE_TYPE_NONE, TPD_PROPERTY_ONE(sizeof(hb_conf_version_t))),
        },
	};
	uint32_t suspend_mode_version[3] = {0};

	node = fdt_node_offset_by_compatible(fdt, -1, "j6x,suspend-mode");
	if (node < 0) {
		printf("Can't found suspend mode node, please setup it\n");
		return 0;
	}
	conf.header.type = conf_suspend_mode;

	err = fdt_read_uint32_array(fdt, node, "version", 3, suspend_mode_version);
	if (err < 0) {
		printf("Can't found version from node%d,"
				"please setup it\n", node);
		return 0;
	}
	SET_TP_HEADER(conf.conf_version.header,
				  CONF_SUSPEND_MODE_TYPE_VERSION,
				  TPD_PROPERTY_ONE(sizeof(hb_conf_version_t)));

	TPD_POPULATE(conf.conf_version.major,
				 CONF_SUSPEND_MODE_TYPE_VERSION_MAJOR,
				 suspend_mode_version[0]);
	TPD_POPULATE(conf.conf_version.minor,
				 CONF_SUSPEND_MODE_TYPE_VERSION_MINOR,
				 suspend_mode_version[1]);
	TPD_POPULATE(conf.conf_version.patch,
				 CONF_SUSPEND_MODE_TYPE_VERSION_PATCH,
				 suspend_mode_version[2]);

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_suspend_mode]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_add_suspend_mode_func(void) __attribute__((constructor));

static void fconf_add_suspend_mode_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_suspend_mode_config,
		.name = CONF_SUSPEND_MODE,
	};

	bl31_conf_vector[conf_suspend_mode] = &conf;
}
