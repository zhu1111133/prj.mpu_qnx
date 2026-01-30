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

static int32_t hb_pwr_recovery_parse_map(void *fdt, int32_t node, uint32_t domain_idx,
										 hb_bl31_pwr_recovery_config_t *conf)
{
	int32_t ret = 0;
	int idx = 0;
	uintptr_t base;
	size_t size;
	conf_pwr_recovery_info_t *domain_info;
	conf_pwr_recovery_map_array_t *maps;

	maps = &conf->domain_infos.domain_info[domain_idx].maps;
	domain_info = conf->domain_infos.domain_info;

	SET_TP_HEADER(maps->header,
				  CONF_PWR_RECOVERY_TYPE_NONE,
				  TPD_PROPERTY_ONE(sizeof(conf_pwr_recovery_map_array_t)));
	while (1) {
		ret = fdt_get_reg_props_by_index(fdt, node, idx, &base, &size);
		if (ret != 0 || size == 0U) {
			break;
		}

		SET_TP_HEADER(maps->map[idx].header,
					  CONF_PWR_RECOVERY_TYPE_DOMAIN_MAP,
					  TPD_PROPERTY_ONE(sizeof(conf_pwr_recovery_map_t)));
		INIT_TPD_MEMBER(&maps->map[idx], base, CONF_PWR_RECOVERY_TYPE_DOMAIN_MAP_BASE);
		INIT_TPD_MEMBER(&maps->map[idx], size, CONF_PWR_RECOVERY_TYPE_DOMAIN_MAP_SIZE);
		TPD_WRITE_64(maps->map[idx].base.data, base);
		TPD_WRITE_64(maps->map[idx].size.data, size);

		printf("%s: domain_id: 0x%x, idx: %d,"
			"base: 0x%lx, size: 0x%lx\n",
			__func__, domain_info[domain_idx].domain_id.data[0], idx, base,
			size);

		idx++;
	}
	int a = sizeof(conf_pwr_recovery_map_t);
	if (0 < idx) {
		SET_TP_HEADER(maps->header,
					CONF_PWR_RECOVERY_TYPE_DOMAIN_MAP,
					TPD_PROPERTY_MULTI(sizeof(conf_pwr_recovery_map_array_t), idx));
	}

	return idx;
}

static int32_t pwr_recovery_init(void *fdt, int32_t node, uint32_t domain_idx,
								 hb_bl31_pwr_recovery_config_t *conf)
{
	int32_t ret;
	conf_pwr_recovery_info_t *domain_info;

	domain_info = conf->domain_infos.domain_info;

	SET_TP_HEADER(domain_info[domain_idx].header,
				  CONF_PWR_RECOVERY_TYPE_DOMAIN_INFO,
				  TPD_PROPERTY_ONE(sizeof(conf_pwr_recovery_info_t)));
	INIT_TPD_MEMBER(&domain_info[domain_idx], domain_id, CONF_PWR_RECOVERY_TYPE_DOMAIN_ID);
	SET_TPD_MEMBER(&domain_info[domain_idx], domain_id, CONF_INVAILD);

	ret = fdt_read_uint32(fdt, node, "domain_id",
				  (uint32_t *) &domain_info[domain_idx].domain_id.data);
	if (ret) {
		printf("failed to get node %d domain_id, err:%d\n", domain_idx,
			   ret);
		return ret;
	}

	ret = hb_pwr_recovery_parse_map(fdt, node, domain_idx, conf);
	if (ret < 0) {
		printf("failed to get node %d map, err:%d\n", domain_idx, ret);
		return ret;
	}

	printf("%s: domain_id: 0x%x num:%d\n", __func__,
		   domain_info[domain_idx].domain_id.data[0], ret);

	return 0;
}

static int hb_fdt_to_pwr_recovery_config(void *fdt)
{
	int32_t node, err, subnode;
	uint32_t domain_idx = 0;
	hb_bl31_pwr_recovery_config_t conf = {
		.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_pwr_recovery_config_t))),
		.domain_infos = {
			.header = CONF_TP_INFO(CONF_PWR_RECOVERY_TYPE_NONE, TPD_PROPERTY_ONE(sizeof(conf_pwr_recovery_info_array_t))),
		},
	};

	node = fdt_node_offset_by_compatible(fdt, -1, "j6x,pwr-recovery-atf");
	if (node < 0) {
		printf("Can't found pwr-recovery node, please setup it\n");
		return 0;
	}
	conf.header.type = conf_pwr_recovery;

	/* coverity[misra_c_2012_rule_20_7_violation], ## violation reason SYSSW_V_20.7_01 */
	fdt_for_each_subnode(subnode, fdt, node)
	{
		err = pwr_recovery_init(fdt, subnode, domain_idx, &conf);
		if (err < 0) {
			printf("pwr_recovery_init failed, err:%d\n", err);
			return err;
		}
		domain_idx++;
	}

	if (0U < domain_idx) {
		SET_TP_HEADER(conf.domain_infos.header,
					  CONF_PWR_RECOVERY_TYPE_DOMAIN_INFO,
					  TPD_PROPERTY_MULTI(sizeof(conf_pwr_recovery_info_array_t), domain_idx));
	}

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_pwr_recovery]->name,
                                   (void *)&conf, sizeof(conf));
}

static void fconf_add_pwr_recovery_func(void) __attribute__((constructor));

static void fconf_add_pwr_recovery_func(void)
{
	static bl31_config_t conf = {
		.func = hb_fdt_to_pwr_recovery_config,
		.name = CONF_PWR_RECOVERY,
	};

	bl31_conf_vector[conf_pwr_recovery] = &conf;
}
