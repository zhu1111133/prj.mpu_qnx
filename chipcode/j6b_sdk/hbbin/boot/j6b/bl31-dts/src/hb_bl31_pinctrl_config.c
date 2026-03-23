/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <libfdt.h>
#include <hb_bl31_config.h>

static void fconf_pinctrl_register(void) __attribute__((constructor));

static int32_t hb_fdt_to_pinctrl_config(void *fdt)
{
	int32_t node;
	tpd_t conf = CONF_TPD_INFO_INIT(conf_pinctrl, TPD_PROPERTY_ONE(sizeof(tpd_t)));

    node = fdt_path_offset(fdt, "/pinctrl");
    if (node >= 0) {
        return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_pinctrl]->name,
                                       (void *)&conf, sizeof(conf));
    }

    return 0;
}

static void fconf_pinctrl_register(void)
{
    static bl31_config_t conf = {
        .func = hb_fdt_to_pinctrl_config,
        .name = CONF_PINCTRL,
    };

    bl31_conf_vector[conf_pinctrl] = &conf;
}
