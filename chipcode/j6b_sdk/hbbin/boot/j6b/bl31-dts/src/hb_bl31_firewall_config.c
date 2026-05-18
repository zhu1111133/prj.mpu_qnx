/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <libfdt.h>
#include <stdbool.h>
#include <common/fdt_wrappers.h>
#include <errno.h>
#include <assert.h>
#include <hb_bl31_config.h>

static hb_bl31_firewall_config_t conf = {
	.header = CONF_TP_INFO(conf_none, TPD_PROPERTY_ONE(sizeof(hb_bl31_firewall_config_t))),
	.instances_conf = {
		.header = CONF_TP_INFO(CONF_FIREWALL_TYPE_NONE, TPD_PROPERTY_MULTI(sizeof(conf_fw_instance_t), PLATFORM_FIREWALL_INSTANCE_MAX)),
	},
	.sys_info_reg = CONF_TPD_INFO_INIT_PROC_SINGLE(CONF_FIREWALL_TYPE_SYS_INFO_REG),
};

#define list_for_fw(instance) \
	for ((instance) = &conf.instances_conf.instances[0]; \
		 (instance) != &conf.instances_conf.instances[PLATFORM_FIREWALL_INSTANCE_MAX - 1]; \
		 (instance)++)

#define SYS_NOT_EXIST(_sysinfo, _mask) \
	(((_sysinfo) & (_mask)) != 0U)

#define GET_BIT(value, bit) \
	((((value) >> (bit)) & 0x1U) == 1U ? 1 : 0)

static bool fw_is_free(conf_firewall_instance_t *instance)
{
	if (instance->bases.bases[0] == 0x0UL)
		return true;

	return false;
}

static conf_firewall_instance_t *alloc_firewall_instance(void)
{
	conf_firewall_instance_t *instance;

	list_for_fw(instance) {
		if (fw_is_free(instance))
			return instance;
	}

	printf("%s: %d: no free firewall instance, please enlarge it\n",
		__func__, __LINE__);

	return NULL;
}

/*******************************************************************************
 * This function return global node status (generic use of fdt library).
 ******************************************************************************/
static bool fdt_is_enabled(void *fdt, int node)
{
	const char *cchar;
	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	cchar = (const char *) fdt_getprop(fdt, node, "status", NULL);
	if ((cchar == NULL) ||
		(strncmp(cchar, "okay", strlen("okay")) == 0)) {
		return true;
	}

	return false;
}

/**
 * @brief parse firewall id remap
 * @param  fdt: dtb
 * @param  node: sys firewall node offset
 * @param  instance: firewall instance
 * @param  cchar: sys firewall name
 */
static void hb_fw_fdt_parse_id_remap(void *fdt, int node,
			conf_firewall_instance_t *instance,  const char* cchar)
{
	int i, ret;
	int len;
	int mc = 1, rmc = 1;
	uint32_t width;
	uint64_t maxnum;
	const fdt32_t *prop;
	conf_firewall_idremap_t *remap = instance->remaps.idremaps;
	uint32_t ori_id;
	uint32_t remap_id;
	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	prop = (const fdt32_t *) fdt_getprop(fdt, node, "hobot,id_remap", &len);
	if (prop == NULL) {
		printf("skip firewall id remap setup\n");
		return;
	}

	ret = fdt_read_uint32(fdt, node, "hobot,remap_id_width", &width);
	if(ret) {
		printf("Failed to get id remap width property for firewall %s\n", cchar);
		return;
	}

	SET_TP_HEADER(remap->header,
				  CONF_FIREWALL_TYPE_INS_REMAPS,
				  TPD_PROPERTY_ONE(sizeof(conf_firewall_idremap_t)));
	len /= 8;
	maxnum = MIN(HB_FW_MAX_ID_REMAP, ((uint32_t)0x1U << width) - 1U);
	if (((int) maxnum) < len) {
		printf("id remap exceed the max num %ld\n", maxnum);
		return;
	}

	for (i = 0; i < len; i++) {
		SET_TP_HEADER(remap[i].header,
					CONF_FIREWALL_TYPE_INS_REMAPS,
					TPD_PROPERTY_ONE(sizeof(conf_firewall_idremap_t)));

		ori_id = fdt32_to_cpu(prop[i * (mc + rmc)]);
		INIT_TPD_MEMBER(&remap[i], ori_id, CONF_FIREWALL_TYPE_INS_REMAP_ORI_ID);
		SET_TPD_MEMBER(&remap[i], ori_id, ori_id);

		remap_id = fdt32_to_cpu(prop[i * (mc + rmc) + mc]);
		INIT_TPD_MEMBER(&remap[i], remap_id, CONF_FIREWALL_TYPE_INS_REMAP_REMAP_ID);
		SET_TPD_MEMBER(&remap[i], remap_id, remap_id);
		printf("id remap %d: ori_id 0x%x, remap_id 0x%x\n", i, ori_id, remap_id);
	}

	instance->num_remaps.data[0] = (uint32_t) len;
	// hb_firewall_set_id_remap(instance);
}

/**
 * @brief Parse fdt master cfg property
 * @param  master_cfg: master read/write disable reg
 * @param  len: master cfg reg len
 * @param  prop: master cfg fdt array
 * @param  type: firewall type
 * @param  ctype: master cfg type
 */
static void hb_fdt_parse_master_cfg(uint32_t *master_cfg, int len, const fdt32_t *prop,
					uint32_t type, hb_fw_master_cfg_t ctype)
{
	size_t i;
	uint32_t mid = 0U;
	uint32_t idx, bit;

	if (ctype == HB_FW_MASTER_CFG_DEFAULT) {
		for (i = 0UL; i < HB_FW_MAX_MASTER_REGS; i++) {
			if (i < ((uint64_t) len) / sizeof(uint32_t))
				master_cfg[i] = fdt32_to_cpu(prop[i]);
			else
				master_cfg[i] = 0U;
		}
		return;
	}

	for (i = 0UL; i < HB_FW_MAX_MASTER_REGS; ++i) {
		master_cfg[i] = ctype == HB_FW_MASTER_CFG_ENABLE ? \
				HB_FW_MASTER_DISABLE : HB_FW_MASTER_ENABLE;
		if (type != HB_FIREWALL_TYPE_AXI && 0UL < i)
			master_cfg[i] = 0U;
	}

	for (i = 0UL; i < ((uint64_t) len) / sizeof(uint32_t); i++) {
		mid = fdt32_to_cpu(prop[i]);
		if (HB_FW_MAX_MASTERS < mid) {
			printf("%s: master id %d out of range\n", __func__, mid);

		}

		if (type != HB_FIREWALL_TYPE_AXI) {
			idx = 0U;
			bit = MIN(mid, HB_FW_REG_BIT_NUM - 1U);
		} else {
			idx = mid / HB_FW_REG_BIT_NUM;
			bit = mid % HB_FW_REG_BIT_NUM;
		}

		if (ctype == HB_FW_MASTER_CFG_ENABLE)
			master_cfg[idx] &= ~((uint32_t) 0x1U << bit);
		else
			master_cfg[idx] |= ((uint32_t) 0x1U << bit);
	}
}

/**
 * @brief set master read disable cfg
 * @param  fdt: dtb
 * @param  node: region node offset
 * @param  name: region name
 * @param  master_cfg: master read/write disable array
 * @param  type: firewall type
 */
static void hb_fdt_parse_master_read_cfg(void *fdt, int node, const char* name,
					 uint32_t *master_cfg, uint32_t type)
{

	int len;
	const fdt32_t *prop;
	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	prop = (const fdt32_t *) fdt_getprop(fdt, node, "read_disable", &len);
	if (prop != NULL) {
		hb_fdt_parse_master_cfg(master_cfg, len, prop, type, HB_FW_MASTER_CFG_DEFAULT);
		return;
	}

	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	prop = (const fdt32_t *) fdt_getprop(fdt, node, "read-enable-ids", &len);
	if (prop != NULL) {
		hb_fdt_parse_master_cfg(master_cfg, len, prop, type, HB_FW_MASTER_CFG_ENABLE);
		return;
	}

	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	prop = (const fdt32_t *) fdt_getprop(fdt, node, "read-disable-ids", &len);
	if (prop != NULL) {
		hb_fdt_parse_master_cfg(master_cfg, len, prop, type, HB_FW_MASTER_CFG_DISABLE);
		return;
	}

	printf("No read_disable/read-disable-ids/read-enable-ids property \
		  for firewall %s\n", name);

}

/**
 * @brief set master write disable cfg
 * @param  fdt: dtb
 * @param  node: region node offset
 * @param  name: region name
 * @param  master_cfg: master read/write disable array
 * @param  type: firewall type
 */
static void hb_fdt_parse_master_write_cfg(void *fdt, int node, const char* name,
					  uint32_t *master_cfg, uint32_t type)
{

	int len;
	const fdt32_t *prop;
	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	prop = (const fdt32_t *) fdt_getprop(fdt, node, "write_disable", &len);
	if (prop != NULL) {
		hb_fdt_parse_master_cfg(master_cfg, len, prop, type, HB_FW_MASTER_CFG_DEFAULT);
		return;
	}

	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	prop = (const fdt32_t *) fdt_getprop(fdt, node, "write-disable-ids", &len);
	if (prop != NULL) {
		hb_fdt_parse_master_cfg(master_cfg, len, prop, type, HB_FW_MASTER_CFG_DISABLE);
		return;
	}

	/* coverity[misra_c_2012_rule_11_5_violation], ## violation reason SYSSW_V_11.5_01 */
	prop = (const fdt32_t *) fdt_getprop(fdt, node, "write-enable-ids", &len);
	if (prop != NULL) {
		hb_fdt_parse_master_cfg(master_cfg, len, prop, type, HB_FW_MASTER_CFG_ENABLE);
		return;
	}

	printf("No write_disable/write-disable-ids/write-enable-ids property \
		  for firewall %s\n", name);

}

static void hb_fdt_parse_region_index(void *fdt, int node, uint32_t type,
					  struct conf_firewall_region *region, const char *cchar)
{
	INIT_TPD_MEMBER(region, index, CONF_FIREWALL_TYPE_REGION_INDEX);
	if (type == HB_FIREWALL_TYPE_AXI) {
		region->index.data[0] = HB_FIREWALL_REGION_COUNT;
		return;
	}

	if (fdt_read_uint32(fdt, node,
				"region_index", (uint32_t *) &region->index.data)) {
		printf("Failed to get region index for apb firewall %s\n", cchar);
		SET_TPD_MEMBER(region, index, CONF_INVAILD);
	}

	assert(region->index.data[0] < HB_FIREWALL_REGION_COUNT);
}

static void hb_fdt_parse_region_base(void *fdt, int node,
					 struct conf_firewall_region *region, const char *cchar)
{
	uint64_t region_size;

	INIT_TPD_MEMBER(region, region_addr, CONF_FIREWALL_TYPE_REGION_NONE);
	if (fdt_get_reg_props_by_index(fdt, node, 0,
					   (uint64_t *) &region->region_addr.data, &region_size)) {
		printf("Failed to get region base for firewall %s\n", cchar);
		return;
	}

	SET_TPD_TYPE(&region->region_addr, CONF_FIREWALL_TYPE_REGION_ADDR);

	printf("region base: 0x%016lx size: 0x%016lx\n",
		   TPD_READ_64(region->region_addr.data), region_size);

	INIT_TPD_MEMBER(region, region_end, CONF_FIREWALL_TYPE_REGION_END);
	TPD_WRITE_64(region->region_end.data,
				 TPD_READ_64(region->region_addr.data) + region_size);
}

/**
 * @brief Parse fdt region boardid arrays
 * @param  fdt: dtb
 * @param  node: region node offset
 * @param  region: region pointer
 * @param  cchar: region name
 */
static void hb_fdt_parse_region_boardid(void *fdt, int node,
					struct conf_firewall_region *region,
					const char *cchar)
{
	int len;
	const fdt32_t *prop;
	int count, i;

	/* Init default boardids */
	for (i = 0; i < HB_FW_REGION_MAX_BOARDIDS; i++) {
		region->boardids.boardid[i] = CONF_FIREWALL_REGION_BOARDID_DEFAULT;
	}
	SET_TP_HEADER(region->boardids.header,
		      CONF_FIREWALL_TYPE_REGION_BOARDID,
		      TPD_PROPERTY_MULTI(sizeof(conf_fw_boardid_t), HB_FW_REGION_MAX_BOARDIDS));

	prop = fdt_getprop(fdt, node, "boardid", &len);
	if (prop == NULL) {
		printf("INFO: %s: couldn't find boardid property, skip it\n", cchar);
		return;
	}

	/* len check */
	if (len % sizeof(fdt32_t)) {
		printf("ERROR: %s: Invalid property length %d\n", __func__, len);
		exit(1);
	}

	count = len / sizeof(fdt32_t);
	if (count > HB_FW_REGION_MAX_BOARDIDS) {
		printf("ERROR: %s: Boardid nums %d exceed max size %d\n",
		       __func__, count, HB_FW_REGION_MAX_BOARDIDS);
		exit(1);
	}

	printf("%s region's boardids:", cchar);
	for (i = 0; i < count; i++) {
		region->boardids.boardid[i] = fdt32_to_cpu(prop[i]);
		printf(" 0x%x", region->boardids.boardid[i]);
	}
	printf("\n");

	SET_TP_HEADER(region->boardids.header,
		      CONF_FIREWALL_TYPE_REGION_BOARDID,
		      TPD_PROPERTY_MULTI(sizeof(conf_fw_boardid_t), i));
}

/**
 * @brief set region
 * @param  fdt: dtb
 * @param  type: firewall type
 * @param  region: firewall instance region
 * @return int32_t
 */
static int32_t hb_fw_fdt_parse_region(void *fdt, int node, uint32_t type,
					  struct conf_firewall_region *region)
{
	int ret;
	const char *cchar;

	cchar = fdt_get_name(fdt, node, &ret);
	if (cchar == NULL) {
		return ret;
	}

	SET_TP_HEADER(region->header, CONF_FIREWALL_TYPE_INS_REGIONS, TPD_PROPERTY_ONE(sizeof(conf_firewall_region_t)));

	hb_fdt_parse_region_base(fdt, node, region, cchar);

	INIT_TPD_MEMBER(region, security_cfg, CONF_FIREWALL_TYPE_REGION_NONE);
	if (fdt_read_uint32(fdt, node, "security_cfg", (uint32_t *) &region->security_cfg.data)) {
		printf("Failed to get security cfg for firewall %s\n", cchar);
	}
	SET_TPD_TYPE(&region->security_cfg, CONF_FIREWALL_TYPE_REGION_SECURITY_CFG);

	hb_fdt_parse_region_index(fdt, node, type, region, cchar);

	SET_TP_HEADER(region->master_read_disable.header,
				  CONF_FIREWALL_TYPE_REGION_MASTER_READ_DISABLE,
				  TPD_PROPERTY_MULTI(sizeof(conf_fw_master_disable_t), HB_FW_MAX_MASTER_REGS));
	hb_fdt_parse_master_read_cfg(fdt, node, cchar,
					 region->master_read_disable.master_disable, type);

	SET_TP_HEADER(region->master_write_disable.header,
				  CONF_FIREWALL_TYPE_REGION_MASTER_WRITE_DISABLE,
				  TPD_PROPERTY_MULTI(sizeof(conf_fw_master_disable_t), HB_FW_MAX_MASTER_REGS));
	hb_fdt_parse_master_write_cfg(fdt, node, cchar,
					  region->master_write_disable.master_disable, type);

	hb_fdt_parse_region_boardid(fdt, node, region, cchar);

	printf("Setup %s Region %u\n", cchar, region->index.data[0]);

	// hb_fw_set_region(region, 1, type);

	return 0;
}

static int32_t hb_fdt_node_check(void *fdt, int node, const char *cchar)
{
	uint32_t mask = 0xFFFFFFFFU;

	if (!fdt_is_enabled(fdt, node))
		return -ENOENT;

	return 0;
}

static void hb_fw_fdt_parse_base(void *fdt, int node,
				  conf_firewall_instance_t *fwin, const char *cchar)
{
	int ret;
	uint32_t i;
	size_t size;

	INIT_TPD_MEMBER(fwin, num_base, CONF_FIREWALL_TYPE_INS_NUM_BASE);
	SET_TP_HEADER(fwin->bases.header, CONF_FIREWALL_TYPE_INS_NONE, TPD_PROPERTY_ONE(sizeof(conf_fw_base_t)));

	for (i = 0; i < HB_FIREWALL_MAX_REGS; i++) {
		ret = fdt_get_reg_props_by_index(fdt, node, ((int) i) + 1, &fwin->bases.bases[i], &size);
		if (ret) {
			if (i == 0U) {
				printf("Failed to get register base for firewall %s\n", cchar);
			}
			break;
		}

		printf("Firewall base: 0x%016lx size: 0x%016lx bypass: %d\n",
			fwin->bases.bases[i], size, fwin->bypass.data[0]);

		fwin->num_base.data[0]++;
		assert(fwin->num_base.data[0] <= HB_FIREWALL_MAX_REGS);
	}

	if (0UL < fwin->num_base.data) {
		SET_TP_HEADER(fwin->bases.header,
					  CONF_FIREWALL_TYPE_INS_BASES,
					  TPD_PROPERTY_MULTI(sizeof(conf_fw_base_t), fwin->num_base.data[0]));
	}
}

static void hb_fw_fdt_parse_type(void *fdt, int node, conf_firewall_instance_t *fwin)
{
	INIT_TPD_MEMBER(fwin, type, CONF_FIREWALL_TYPE_INS_TYPE);
	SET_TPD_MEMBER(fwin, type, HB_FIREWALL_TYPE_AXI);

	if (fdt_node_check_compatible(fdt, node, "hobot,j6x,apb-firewall") == 0) {
		SET_TPD_MEMBER(fwin, type, HB_FIREWALL_TYPE_APB);
	}
}

static void hb_fw_fdt_parse_sys_info_mask(void *fdt, int node, conf_firewall_instance_t *fwin)
{
	INIT_TPD_MEMBER(fwin, sys_info_mask, CONF_FIREWALL_TYPE_INS_SYS_INFO_MASK);
	SET_TPD_MEMBER(fwin, sys_info_mask, CONF_INVAILD);

	(void) fdt_read_uint32(fdt, node, "sys_info_bit",
					(uint32_t *) &fwin->sys_info_mask.data);
}

static void hb_fw_fdt_parse_bypass(void *fdt, int node, conf_firewall_instance_t *fwin)
{
	INIT_TPD_MEMBER(fwin, bypass, CONF_FIREWALL_TYPE_INS_BYPASS);
	if (fdt_get_property(fdt, node, "hobot,bypass", NULL) != NULL)
		SET_TPD_MEMBER(fwin, bypass, 1U);
}

static void hb_fw_fdt_parse_range(void *fdt, int node,
				  conf_firewall_instance_t *fwin, const char *cchar)
{
	int ret;

	INIT_TPD_MEMBER(fwin, range_base, CONF_FIREWALL_TYPE_INS_RANGE_BASE);
	INIT_TPD_MEMBER(fwin, range_size, CONF_FIREWALL_TYPE_INS_RANGE_SIZE);

	ret = fdt_get_reg_props_by_index(fdt, node, 0,
									 (uintptr_t *)&fwin->range_base.data, (size_t *)&fwin->range_size.data);
	if (ret) {
		printf("Failed to get memory range for firewall %s\n", cchar);
	}
}

static int hb_fw_fdt_parse_id(void *fdt, int node,
					 conf_firewall_instance_t *fwin, const char *cchar)
{
	int ret = 0;

	INIT_TPD_MEMBER(fwin, domain_id, CONF_FIREWALL_TYPE_INS_DOMAIN_ID);
	INIT_TPD_MEMBER(fwin, recovery_id, CONF_FIREWALL_TYPE_INS_NONE);
	ret = fdt_read_uint32(fdt, node, "domain-id", (uint32_t *) &fwin->domain_id.data);
	if (ret == 0)
		return 0;

	SET_TPD_MEMBER(fwin, domain_id, DOMAIN_IDX_INVAILD);

	INIT_TPD_MEMBER(fwin, recovery_id, CONF_FIREWALL_TYPE_INS_RECOVERY_ID);
	ret = fdt_read_uint32(fdt, node, "recovery-id", (uint32_t *) &fwin->recovery_id.data);
	if (ret) {
		printf("use default recovery_id for %s\n", cchar);
		SET_TPD_MEMBER(fwin, recovery_id, RECOVERY_IDX_TOP);
	}

	return 0;
}

static int32_t hb_fdt_parse_firewall(void *fdt, int node)
{
	const char *cchar;
	int ret;
	int subnode;
	conf_firewall_instance_t *fwin = alloc_firewall_instance();

	cchar = fdt_get_name(fdt, node, &ret);
	if (cchar == NULL) {
		return ret;
	}

	ret = hb_fdt_node_check(fdt, node, cchar);
	if (ret < 0)
		return ret;

	printf("Setup Firewall for %s\n", cchar);

	SET_TP_HEADER(fwin->header, CONF_FIREWALL_TYPE_INSTANCES, TPD_PROPERTY_ONE(sizeof(conf_firewall_instance_t)));

	hb_fw_fdt_parse_sys_info_mask(fdt, node, fwin);

	hb_fw_fdt_parse_type(fdt, node, fwin);

	ret = hb_fw_fdt_parse_id(fdt, node, fwin, cchar);
	if (ret < 0)
		return ret;

	hb_fw_fdt_parse_range(fdt, node, fwin, cchar);
	hb_fw_fdt_parse_bypass(fdt, node, fwin);
	hb_fw_fdt_parse_base(fdt, node, fwin, cchar);
	int a = sizeof(conf_fw_base_t);
	/* coverity[misra_c_2012_rule_20_7_violation], ## violation reason SYSSW_V_20.7_01 */
	INIT_TPD_MEMBER(fwin, num_regions, CONF_FIREWALL_TYPE_INS_NUM_REGIONS);
	SET_TP_HEADER(fwin->regions.header, CONF_FIREWALL_TYPE_INS_NONE, TPD_PROPERTY_ONE(sizeof(conf_fw_region_t)));
	fdt_for_each_subnode(subnode, fdt, node) {
		assert(fwin->num_regions.data[0] < HB_FIREWALL_INSTANCE_MAX_REGIONS);
		hb_fw_fdt_parse_region(fdt, subnode, fwin->type.data[0],
			&fwin->regions.regions[fwin->num_regions.data[0]++]);
	}

	if (fwin->num_regions.data[0] != 0UL) {
		SET_TP_HEADER(fwin->regions.header, CONF_FIREWALL_TYPE_INS_REGIONS, TPD_PROPERTY_MULTI(sizeof(conf_fw_region_t), fwin->num_regions.data[0]));
	}

	INIT_TPD_MEMBER(fwin, num_remaps, CONF_FIREWALL_TYPE_INS_NUM_REMAPS);
	SET_TP_HEADER(fwin->remaps.header, CONF_FIREWALL_TYPE_INS_NONE, TPD_PROPERTY_ONE(sizeof(conf_fw_idremap_t)));
	hb_fw_fdt_parse_id_remap(fdt, node, fwin, cchar);

	if (fwin->num_remaps.data[0] != 0UL) {
		SET_TP_HEADER(fwin->remaps.header, CONF_FIREWALL_TYPE_INS_REMAPS, TPD_PROPERTY_MULTI(sizeof(conf_fw_idremap_t), fwin->num_remaps.data[0]));
	}

	return 0;
}

static int hb_fdt_to_firewall_config(void *fdt)
{
	int node, subnode;
	size_t num = 0UL;

	node = fdt_path_offset(fdt, "/firewall");
	if (node < 0) {
		printf("%s: skip firewall setup\n", __func__);
		return 0;
	}

	conf.header.type = conf_firewall;

	(void) fdt_read_uint32(fdt, node, "sys_info_reg", &conf.sys_info_reg.data[0]);
	SET_TP_HEADER(conf.instances_conf.header, CONF_FIREWALL_TYPE_NONE, TPD_PROPERTY_ONE(sizeof(conf_fw_instance_t)));
	/* coverity[misra_c_2012_rule_20_7_violation], ## violation reason SYSSW_V_20.7_01 */
	fdt_for_each_subnode(subnode, fdt, node) {
		hb_fdt_parse_firewall(fdt, subnode);
		num++;
	}

	if(0UL < num) {
		SET_TP_HEADER(conf.instances_conf.header, CONF_FIREWALL_TYPE_INSTANCES, TPD_PROPERTY_MULTI(sizeof(conf_fw_instance_t), num));
	}

	return hb_bl31_config_populate(fdt, bl31_conf_vector[conf_firewall]->name,
								   (void *)&conf, sizeof(conf));
}

static void fconf_firewall_register(void) __attribute__((constructor));

static void fconf_firewall_register(void)
{
    static bl31_config_t conf = {
        .func = hb_fdt_to_firewall_config,
        .name = CONF_FIREWALL,
    };

    bl31_conf_vector[conf_firewall] = &conf;
}
