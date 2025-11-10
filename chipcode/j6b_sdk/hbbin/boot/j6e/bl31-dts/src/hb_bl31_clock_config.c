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
 * @brief Parse clock config
 *
 * @param[in] fdt: device fdt
 * @param[in] node: clock node
 *
 * @retval 0: success
 * @retval < 0: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_fdt_to_clock_config(void *fdt)
{
	int ret;
	uint32_t clock_id;
	const char *cchar;
	uint64_t rate = 0UL;
	int node;
	hb_bl31_clock_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_clock_config_t))),
		.clock_frequency = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_CLOCK_TYPE_CLOCK_FREQUENCY),
		.clock_id = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_CLOCK_TYPE_CLOCK_ID),
	};

	node = fdt_node_offset_by_compatible(fdt, -1, "hobot,syscnt/arch-timer");
	if (node < 0) {
		printf("%s: Can't find clock node, use defult clock\n", __func__);
		return 0;
	}

	conf.header.type = conf_clock;

	cchar = fdt_get_name(fdt, node, &ret);
	if (cchar == NULL) {
		printf("FCONF: Failed to get clock node name\n");
		return ret;
	}

	ret = fdt_read_uint64(fdt, node, "clock-frequency", &rate);
	if (rate != 0UL) {
		printf("FCONF: Use dtb's clock frequency %ld as syscnt frequency\n", rate);
		return 0;
	}
	SET_TPD_MEMBER_64(&conf, clock_frequency, rate);

	ret = fdt_read_uint32(fdt, node, "clock-id", &clock_id);
	if (ret < 0) {
		SET_TPD_MEMBER(&conf, clock_id, CONF_INVAILD);
		printf("FCONF: Can't find clock-id from node %s, use defult clock frequency\n", cchar);
		return 0;
	}
	SET_TPD_MEMBER(&conf, clock_id, clock_id);

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_clock]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_add_clock_func(void) __attribute__((constructor));

static void fconf_add_clock_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_clock_config,
		.name = CONF_CLOCK,
	};

	bl31_conf_vector[conf_clock] = &conf;
}
