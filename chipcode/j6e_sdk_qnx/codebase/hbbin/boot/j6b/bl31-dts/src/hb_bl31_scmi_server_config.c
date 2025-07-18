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

static int hb_fdt_to_scmi_server_config(void *fdt)
{
	int err;
	int node;
	uintptr_t base;
	size_t size;
	unsigned int i;
	hb_bl31_scmi_server_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_scmi_server_config_t))),
		.channels = {
			.header = CONF_TP_INFO(CONF_SCMI_SERVER_TYPE_NONE, TPD_PROPERTY_ONE(sizeof(conf_scmi_server_channels_t))),
		},
	};
	conf_scmi_server_channel_t *channels = conf.channels.channel;

	node = fdt_node_offset_by_compatible(fdt, -1, "hobot,scmi-smc-server");
	if (node < 0) {
		printf("Can't found scmi server from node, please setup it\n");
		return 0;
	}

	conf.header.type = conf_scmi_server;

	for (i = 0; i < MAX_SCMI_SERVER_CHANNEL; i++) {
		err = fdt_get_reg_props_by_index(fdt, node, 0, &base, &size);
		if (err != 0 || size == 0U) {
			printf("%s: can't find scmi_server shmem\n", __func__);
			return 0;
		}
		SET_TP_HEADER(channels[i].header,
					  CONF_SCMI_SERVER_TYPE_CHANNEL,
					  TPD_PROPERTY_ONE(sizeof(conf_scmi_server_channel_t)));
		TPD_POPULATE_64(channels[i].shm_base,
					CONF_SCMI_SERVER_TYPE_CHANNEL_SHM_BASE,
					base);
		TPD_POPULATE_64(channels[i].shm_size,
					CONF_SCMI_SERVER_TYPE_CHANNEL_SHM_SIZE,
					size);
	}

	if (0U < i) {
		SET_TP_HEADER(conf.channels.header,
					CONF_SCMI_SERVER_TYPE_CHANNEL,
					TPD_PROPERTY_MULTI(sizeof(conf_scmi_server_channels_t), i));
	}

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_scmi_server]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_add_scmi_server_func(void) __attribute__((constructor));

static void fconf_add_scmi_server_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_scmi_server_config,
		.name = CONF_SCMI_SERVER,
	};

	bl31_conf_vector[conf_scmi_server] = &conf;
}
