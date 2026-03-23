/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hobot_smmu_api.c
 *
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E08C02-00027}
 */

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
//#include <err.h>
#include <debugfs.h>

#include "osal.h"
#include "arm-smmu-v3.h"
#include "hobot_smmu_api.h"
#include "regmap.h"
#include "iommu.h"
#include "sizes.h"
#include "smmu_common.h"
#include "hobot_iovmm.h"

struct smmu_server {
	struct qnx_cdev cdev_smmu;
	struct arm_smmu_device *smmu;
	const struct iommu_domain_ops *ops;
	int32_t major;
};

#define HOBOT_SMMU_MASTER_NAME_LEN	32U
#define SID_OFFSET_SIZE				2U
struct smmu_sid_data {
	uint32_t	regbase;
	uint32_t	sid_regbase;
	int32_t		sid;
	uint32_t	offset[SID_OFFSET_SIZE];
	uint32_t	smmu_regmap_flag;
	const char	dev_name[HOBOT_SMMU_MASTER_NAME_LEN];
};

struct smmu_client_t {
	struct rb_node			node;
	struct smmu_server		*server;
	struct rb_root			masters;
	osal_mutex_t			client_lock;
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct smmu_sid_data hb_smmu_sid_data[] = {
	/*camsys*/
	{.regbase = 0x37430000, .sid_regbase = 0x37400000, .sid = 0x1, .smmu_regmap_flag = 0, .offset = {0x8, 0x10},.dev_name = "cim0"},
	{.regbase = 0x37440000, .sid_regbase = 0x37400000, .sid = 0x2, .smmu_regmap_flag = 0, .offset = {0x18, 0x20}, .dev_name = "isp"},
	{.regbase = 0x37470000, .sid_regbase = 0x37400000, .sid = 0x3, .smmu_regmap_flag = 0, .offset = {0x28, 0x30}, .dev_name = "pym0"},
	{.regbase = 0x37660000, .sid_regbase = 0x37600000, .sid = 0x4, .smmu_regmap_flag = 0, .offset = {0x38, 0x0}, .dev_name = "ynr1"},
	{.regbase = 0x37630000, .sid_regbase = 0x37600000, .sid = 0x5, .smmu_regmap_flag = 0, .offset = {0x8, 0x10}, .dev_name = "cim1"},
	{.regbase = 0x37640000, .sid_regbase = 0x37600000, .sid = 0x6, .smmu_regmap_flag = 0, .offset = {0x18, 0x20}, .dev_name = "isp_hw1"},
	{.regbase = 0x37670000, .sid_regbase = 0x37600000, .sid = 0x7, .smmu_regmap_flag = 0, .offset = {0x28, 0x30}, .dev_name = "pym1"},
	{.regbase = 0x37C30000, .sid_regbase = 0x37C00000, .sid = 0x8, .smmu_regmap_flag = 0, .offset = {0x4, 0x10}, .dev_name = "cim4"},
	{.regbase = 0x37C90000, .sid_regbase = 0x37C00000, .sid = 0x9, .smmu_regmap_flag = 0, .offset = {0x24, 0x30}, .dev_name = "pym4"},
	{.regbase = 0x37c50000, .sid_regbase = 0x37C00000, .sid = 0xA, .smmu_regmap_flag = 0, .offset = {0x48, 0x0}, .dev_name = "videostitch"},
	{.regbase = 0x37C80000, .sid_regbase = 0x37C00000, .sid = 0xB, .smmu_regmap_flag = 0, .offset = {0x58, 0x0}, .dev_name = "gdc0"},
	{.regbase = 0X37e70000, .sid_regbase = 0x37E00000, .sid = 0xC, .smmu_regmap_flag = 0, .offset = {0x34, 0x0}, .dev_name = "display_subsystem0"},
	{.regbase = 0X37e80000, .sid_regbase = 0x37E00000, .sid = 0xD, .smmu_regmap_flag = 0, .offset = {0x44, 0x0}, .dev_name = "display_subsystem1"},
	/*bpu*/
	{.regbase = 0x28100000, .sid_regbase = 0x28100000, .sid = 0x1, .smmu_regmap_flag = 0, .offset = {0x304, 0x308}, .dev_name = "bpu_hp0"},
	{.regbase = 0x28108000, .sid_regbase = 0x28100000, .sid = 0x2, .smmu_regmap_flag = 0, .offset = {0x30C, 0x310}, .dev_name = "bpu0"},
	/*media bottom*/
	{.regbase = 0x36020000, .sid_regbase = 0x36010000, .sid = 0x1, .smmu_regmap_flag = 1, .offset = {0x10, 0x0}, .dev_name = "vpu"},
	{.regbase = 0x36030000, .sid_regbase = 0x36010000, .sid = 0x2, .smmu_regmap_flag = 1, .offset = {0x1C, 0x0}, .dev_name = "jpu"},
	{.regbase = 0x35010000, .sid_regbase = 0x35010000, .sid = 0x3, .smmu_regmap_flag = 1, .offset = {0x24, 0x0}, .dev_name = "vdsp0"},
	{.regbase = 0x2a2e1000, .sid_regbase = 0x2a2e0000, .sid = 0x5, .smmu_regmap_flag = 0, .offset = {0x8, 0x0}, .dev_name = "dmac0"},
	{.regbase = 0x2a2f1000, .sid_regbase = 0x2a2f0000, .sid = 0x6, .smmu_regmap_flag = 0, .offset = {0x8, 0x0}, .dev_name = "dmac1"},
	/*hsisys*/
};

static int32_t hobot_smmu_get_sid_by_reg(uint32_t reg_base, struct smmu_sid_data **sid_data)
{
	int32_t sid = -1, i = 0;
	int32_t array_range = 0;
	
	array_range = (int32_t)sizeof(hb_smmu_sid_data) /  (int32_t)sizeof(hb_smmu_sid_data[0]);
	for (i = 0; i < array_range; i++) {
		if (hb_smmu_sid_data[i].regbase == reg_base) {
			*sid_data = &hb_smmu_sid_data[i];
			return hb_smmu_sid_data[i].sid;
		}
	}

	return sid;
}

static int smmu_master_add(struct smmu_client_t *client, struct arm_smmu_master *master)
{
	struct rb_node **p = &client->masters.rb_node;
	struct rb_node *parent = NULL;
	struct arm_smmu_master *entry;

	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct arm_smmu_master, hb_node);

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)master < (uint64_t)entry)
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if ((uint64_t)master > (uint64_t)entry)
			p = &(*p)->rb_right;
		else {
			osal_pr_err("%s(%d): master already in rbtree.", __func__, __LINE__);
			return -EINVAL;
		}
	}

	rb_link_node(&master->hb_node, parent, p);
	rb_insert_color(&master->hb_node, &client->masters);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int hobot_smmu_insert_master(struct arm_smmu_device *smmu,
				  struct arm_smmu_master *master, int32_t sid)
{
	int ret = 0;
	struct arm_smmu_stream *new_stream, *cur_stream;
	struct rb_node **new_node, *parent_node = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	master->streams = osal_kzalloc(sizeof(*master->streams), GFP_KERNEL);
	if (master->streams == NULL) {
		osal_pr_err("%s(%d) failed to alloc master stream\n", __func__, __LINE__);
		return -ENOMEM;
	}
	master->num_streams = 1;

	osal_mutex_lock(&smmu->streams_mutex);
	new_stream = master->streams;
	new_stream->id = (uint32_t)sid;
	new_stream->master = master;
	//osal_pr_info("insert the sid 0x%x to rbtree\n", new_stream->id);
	ret = arm_smmu_init_sid_strtab(smmu, (uint32_t)sid);
	if (ret != 0) {
		osal_pr_err("init the master sid %d strtab entry failed\n", sid);
		osal_mutex_unlock(&smmu->streams_mutex);
		osal_kfree(master->streams);
		return ret;
	}

	/* Insert into SID tree */
	new_node = &(smmu->streams.rb_node);
	while (*new_node != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cur_stream = rb_entry(*new_node, struct arm_smmu_stream,
						node);
		parent_node = *new_node;
		if (cur_stream->id > new_stream->id) {
			new_node = &((*new_node)->rb_left);
		} else if (cur_stream->id < new_stream->id) {
			new_node = &((*new_node)->rb_right);
		} else {
			osal_pr_warn("stream %u already in tree\n",
					cur_stream->id);
			osal_mutex_unlock(&smmu->streams_mutex);
			osal_kfree(master->streams);
			ret = -EINVAL;
			return ret;
		}
	}

	rb_link_node(&new_stream->node, parent_node, new_node);
	rb_insert_color(&new_stream->node, &smmu->streams);
	osal_mutex_unlock(&smmu->streams_mutex);

	return ret;
}

static void hobot_smmu_remove_master(struct arm_smmu_master *master)
{

	struct arm_smmu_device *smmu = master->smmu;

	if ((smmu == NULL) || (master->streams == NULL)) {
		osal_pr_err("%s(%d) invalid parameters\n", __func__, __LINE__);
		return;
	}

	osal_mutex_lock(&smmu->streams_mutex);
	rb_erase(&master->streams->node, &smmu->streams);
	osal_mutex_unlock(&smmu->streams_mutex);

	osal_kfree(master->streams);
	master->streams = NULL;
}

static struct arm_smmu_master *hobot_smmu_find_master(struct arm_smmu_device *smmu, u32 sid)
{
	struct rb_node *node;
	struct arm_smmu_stream *stream;

	node = smmu->streams.rb_node;
	while (node != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		stream = rb_entry(node, struct arm_smmu_stream, node);
		if (stream->id < sid)
			node = node->rb_right;
		else if (stream->id > sid)
			node = node->rb_left;
		else
			return stream->master;
	}

	return NULL;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_smmu_set_sid_with_regmap_qnx(struct arm_smmu_device *smmu,
			struct smmu_sid_data *sid_data)
{
	struct device_node *np = NULL;
	int32_t ret = 0, map_count = 0, i;
	uint32_t sid;
	uint32_t val;
	uint32_t same_sid_flag = 0;
	struct regmap **array;
#ifdef __QNX__
	int32_t err_index = 0;
#endif

	np = of_find_node_by_name(NULL, sid_data->dev_name);
	if (np == NULL) {
		osal_pr_err("failed to get device node by device name:%s\n",
			sid_data->dev_name);
		return -ENODEV;
	}

	map_count = of_property_count_elems_of_size(np, "regmap-reg", (int)sizeof(uint32_t));
	if (map_count <= 0) {
		osal_pr_err("Miss regmap-reg property\n");

		return -ENODEV;
	}
	//osal_pr_info("%s(%d) regmap-reg map count:%d", __func__, __LINE__, map_count);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	array = (struct regmap **)osal_kzalloc((size_t)map_count * sizeof(struct regmap *), GFP_KERNEL);
	if (array == NULL) {
		osal_pr_err("Alloc regmap array memory failed\n");

		return -ENOMEM;
	}

	//whether use same id
	if (of_property_read_u32(np, "iommu_same_sid", &same_sid_flag)) {
		osal_pr_info("Miss iommu_same_sid property\n");
	}

	//get regmap struct
	for (i = 0; i < map_count; i++) {
		array[i] = syscon_ipc_node_to_regmap(np, (uint32_t)i);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		if (IS_ERR(array[i])) {
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
			osal_pr_err("Get regmap %d failed, ret is %d", i, (int32_t)PTR_ERR(array[i]));
#ifdef __QNX__
			err_index = i;
			ret = -EFAULT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto exit;
#else
			osal_kfree(array);
			return -EFAULT;
#endif
		}
	}

	for (i = 0; i < (int32_t)SID_OFFSET_SIZE; i++) {
		if (sid_data->offset[i] == 0U) {
			break;
		}
		sid = (uint32_t)sid_data->sid;

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ret = regmap_write_bits(array[0], sid_data->offset[i], (uint32_t)GENMASK(15, 0), sid);
		if (ret != 0) {
			osal_pr_err("sid %u set failed, offset %u\n", sid, sid_data->offset[i]);
#ifdef __QNX__
			err_index = map_count;
			ret = -EFAULT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto exit;
#else
			osal_kfree(array);
			return -EFAULT;
#endif
		}
		ret = regmap_read(array[0], sid_data->offset[i], &val);
		if (ret != 0) {
			osal_pr_err("read after set failed\n");
#ifdef __QNX__
			err_index = map_count;
			ret = -EFAULT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto exit;
#else
			osal_kfree(array);
			return -EFAULT;
#endif
		}
		osal_pr_info("%s: write sid okay, read val is 0x%x to reg offset 0x%x\n", __func__,
					val, sid_data->offset[i]);
	}
#ifdef __QNX__
	err_index = map_count;
exit:
	for (i = err_index - 1; i >= 0; i--) {
		regmap_exit(array[i]);
	}
#endif
	osal_kfree(array);

	return ret;
}

static int32_t hobot_smmu_set_sid_with_ioremap_qnx(struct arm_smmu_device *smmu,
			struct smmu_sid_data *sid_data)
{
	int32_t ret = 0, i = 0;
	void * base = NULL;
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	base = (void *)mmap_device_io(SZ_64K, sid_data->sid_regbase);
	if (IS_ERR(base)) {
		osal_pr_err("%s(%d): sid:%d base address:0x%x ioremap failed\n", __func__, __LINE__,
					sid_data->sid, sid_data->sid_regbase);
		ret = (int32_t)PTR_ERR(base);
		return ret;
	}

	for (i = 0; i < (int32_t)SID_OFFSET_SIZE; i++) {
		if (sid_data->offset[i] == 0U) {
			break;
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			writel((uint32_t)sid_data->sid, base + sid_data->offset[i]);
			osal_pr_info("%s(%d): set sid:%d to base address:0x%x success\n", __func__, __LINE__,
					sid_data->sid, sid_data->sid_regbase + sid_data->offset[i]);
		}
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	munmap_device_io((uint64_t)base, SZ_64K);

	return ret;
}

static int32_t hobot_smmu_set_sid_qnx(struct arm_smmu_device *smmu,
			struct smmu_sid_data *sid_data)
{
	int32_t ret = 0;

	if (sid_data->smmu_regmap_flag != 0U) {
		//set sid with regmap
		ret = hobot_smmu_set_sid_with_regmap_qnx(smmu, sid_data);
	} else {
		//set sid with ioremap
		ret = hobot_smmu_set_sid_with_ioremap_qnx(smmu, sid_data);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_smmu_dev_attach(struct smmu_client_t *client,
			struct smmu_attach_dev_data *attach_data)
{
	int32_t ret = 0;
	int32_t sid = -1;
	struct smmu_server *server = NULL;
	struct arm_smmu_master *master = NULL;
	struct smmu_sid_data *sid_data = NULL;
	struct arm_smmu_device *smmu = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;
	struct iommu_domain *domain = NULL;
	unsigned long flags;

	//osal_pr_info("%s(%d) attach dev:0x%x\n", __func__, __LINE__, attach_data->reg_base);
	if (client == NULL) {
		osal_pr_err("%s(%d) invalid client parameters\n", __func__, __LINE__);
		return -EINVAL;
	}

	server = client->server;
	if (IS_ERR_OR_NULL(server)) {
		osal_pr_err("%s(%d) invalid server parameters\n", __func__, __LINE__);
		return -EINVAL;
	}

	smmu = server->smmu;
	if (IS_ERR_OR_NULL(smmu)) {
		osal_pr_err("%s(%d) invalid smmu parameters\n", __func__, __LINE__);
		return -EINVAL;
	}
	//get sid by reg
	sid = hobot_smmu_get_sid_by_reg(attach_data->reg_base, &sid_data);
	if (sid < 0) {
		osal_pr_err("<%s:%d> Fail to get sid by regbase(0x%x).\n", __FUNCTION__, __LINE__, attach_data->reg_base);
		return -EINVAL;
	}
	attach_data->sid = sid;
	//osal_pr_info("%s(%d) attach sid:%d\n", __func__, __LINE__, sid);

	//create smmu_master_device
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	master = (struct arm_smmu_master *)osal_kzalloc(sizeof(struct arm_smmu_master), GFP_KERNEL);
	if (master == NULL) {
		osal_pr_err("<%s:%d> Fail to create master device.\n", __FUNCTION__, __LINE__);
		return -ENOMEM;
	}
	master->smmu = smmu;
	(void)strlcpy(master->device_name, sid_data->dev_name, HOBOT_SMMU_DEVICE_NAME_LEN);
	//osal_pr_info("%s(%d) attach dev:%s\n", __func__, __LINE__, master->device_name);

	//insert master
	ret = hobot_smmu_insert_master(smmu, master, sid);
	if (ret != 0) {
		osal_pr_err("<%s:%d> Fail to insert master device.\n", __FUNCTION__, __LINE__);
		osal_kfree(master);
		return ret;
	}

	//alloc smmu domain
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	smmu_domain = (struct arm_smmu_domain *)osal_kzalloc(sizeof(*smmu_domain), GFP_KERNEL);
	if (smmu_domain == NULL) {
		osal_pr_err("<%s:%d> Fail to alloc smmu domain struct.\n", __FUNCTION__, __LINE__);
		hobot_smmu_remove_master(master);
		osal_kfree(master);
		return ret;
	}
	osal_mutex_init(&smmu_domain->init_mutex);
	osal_list_head_init(&smmu_domain->devices);
	osal_spin_init(&smmu_domain->devices_lock);
	osal_list_head_init(&smmu_domain->mmu_notifiers);

	smmu_domain->domain.ops = server->ops;
	domain = &smmu_domain->domain;

	//set sid
	ret = hobot_smmu_set_sid_qnx(smmu, sid_data);
	if (ret != 0) {
		osal_pr_err("<%s:%d> Fail to set sid.\n", __FUNCTION__, __LINE__);
		osal_kfree(smmu_domain);
		hobot_smmu_remove_master(master);
		osal_kfree(master);
		return ret;
	}

	//cd table init and page table init
	if (smmu_domain->smmu == NULL) {
		smmu_domain->smmu = smmu;
		ret = arm_smmu_domain_finalise(domain, master);
		if (ret) {
			smmu_domain->smmu = NULL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01	
			goto out_unlock;
		}
	} else if (smmu_domain->smmu != smmu) {
		osal_pr_err("cannot attach to SMMU %s (upstream of %s)\n",
			dev_name(smmu_domain->smmu->dev),
			dev_name(smmu->dev));
		ret = -ENXIO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_unlock;
	} else if (smmu_domain->stage == ARM_SMMU_DOMAIN_S1 &&
		   master->ssid_bits != smmu_domain->s1_cfg.s1cdmax) {
		osal_pr_err("cannot attach to incompatible domain (%u SSID bits != %u)\n",
			smmu_domain->s1_cfg.s1cdmax, master->ssid_bits);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_unlock;
	} else {
		if (smmu_domain->stage == ARM_SMMU_DOMAIN_S1 &&
			smmu_domain->stall_enabled != master->stall_enabled) {
			osal_pr_err("cannot attach to stall-%s domain\n",
				smmu_domain->stall_enabled ? "enabled" : "disabled");
			ret = -EINVAL;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out_unlock;
	 	}
	}
	master->domain = smmu_domain;

	//ste init
	arm_smmu_install_ste_for_dev(master);

	//create iovmm debugfs
	(void)hobot_iommu_create_vmm(master, domain);

	osal_spin_lock_irqsave(&smmu_domain->devices_lock, &flags);
	osal_list_add(&master->domain_head, &smmu_domain->devices);
	osal_spin_unlock_irqrestore(&smmu_domain->devices_lock, &flags);

	osal_mutex_lock(&client->client_lock);
	ret = smmu_master_add(client, master);
	osal_mutex_unlock(&client->client_lock);
	if (ret != 0) {
		osal_pr_err("%s(%d) add master into rbtree failed\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_detach;
	}

	return ret;

out_detach:
	osal_spin_lock_irqsave(&smmu_domain->devices_lock, &flags);
	osal_list_del(&master->domain_head);
	osal_spin_unlock_irqrestore(&smmu_domain->devices_lock, &flags);
	master->domain = NULL;

	//destory iovmm debugfs
	hobot_iommu_destroy_vmm(master);

	//ste bypass
	arm_smmu_install_ste_for_dev(master);

out_unlock:
	arm_smmu_domain_free(domain);
	hobot_smmu_remove_master(master);
	osal_kfree(master);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_smmu_dev_detach(struct smmu_client_t *client,
			struct smmu_detach_dev_data *detach_data)
{
	struct smmu_server *server = NULL;
	struct arm_smmu_master *master = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;
	struct arm_smmu_device *smmu = NULL;
	struct iommu_domain *domain = NULL;
	unsigned long flags;

	if (client == NULL) {
		osal_pr_err("%s(%d) invalid client parameters\n", __func__, __LINE__);
		return -EINVAL;
	}

	server = client->server;
	if (IS_ERR_OR_NULL(server)) {
		osal_pr_err("%s(%d) invalid server parameters\n", __func__, __LINE__);
		return -EINVAL;
	}

	smmu = server->smmu;
	if (IS_ERR_OR_NULL(smmu)) {
		osal_pr_err("%s(%d) invalid smmu parameters\n", __func__, __LINE__);
		return -EINVAL;
	}

	master = hobot_smmu_find_master(smmu, (uint32_t)detach_data->sid);
	if (IS_ERR_OR_NULL(master)) {
		osal_pr_err("<%s:%d> Fail to find master with sid(%d).\n", __FUNCTION__, __LINE__, detach_data->sid);
		return -EINVAL;
	}

	osal_mutex_lock(&client->client_lock);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01	
	if (!RB_EMPTY_NODE(&master->hb_node))
		rb_erase(&master->hb_node, &client->masters);
	osal_mutex_lock(&client->client_lock);

	smmu_domain = master->domain;
	domain = &smmu_domain->domain;

	osal_spin_lock_irqsave(&smmu_domain->devices_lock, &flags);
	osal_list_del(&master->domain_head);
	osal_spin_unlock_irqrestore(&smmu_domain->devices_lock, &flags);
	master->domain = NULL;

	//destory iovmm debugfs
	hobot_iommu_destroy_vmm(master);

	//ste bypass
	arm_smmu_install_ste_for_dev(master);

	//domain free
	arm_smmu_domain_free(domain);
	//arm_smmu_free_cd_tables(smmu_domain);

	//remove master
	hobot_smmu_remove_master(master);
	osal_kfree(master);

	return 0;
}

static size_t iommu_pgsize(struct iommu_domain *domain, unsigned long iova,
			   phys_addr_t paddr, size_t size, size_t *count)
{
	unsigned long pgsize_idx, pgsize_idx_next;
	unsigned long pgsizes;
	size_t offset, pgsize, pgsize_next;
	unsigned long addr_merge = paddr | iova;

	/* Page sizes supported by the hardware and small enough for @size */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pgsizes = domain->pgsize_bitmap & GENMASK(__fls(size), 0U);

	/* Constrain the page sizes further based on the maximum alignment */
	if (likely(addr_merge))
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		pgsizes &= GENMASK(__ffs(addr_merge), 0U);

	/* Make sure we have at least one suitable page size */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	BUG_ON(pgsizes == 0UL);

	/* Pick the biggest page size remaining */
	pgsize_idx = __fls(pgsizes);
	pgsize = BIT(pgsize_idx);
	if (count == NULL)
		return pgsize;

	/* Find the next biggest support page size, if it exists */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pgsizes = domain->pgsize_bitmap & ~GENMASK(pgsize_idx, 0U);
	if (pgsizes == 0UL)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_set_count;

	pgsize_idx_next = __ffs(pgsizes);
	pgsize_next = BIT(pgsize_idx_next);

	/*
	 * There's no point trying a bigger page size unless the virtual
	 * and physical addresses are similarly offset within the larger page.
	 */
	if ((iova ^ paddr) & (pgsize_next - 1UL))
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_set_count;

	/* Calculate the offset to the next page size alignment boundary */
	offset = pgsize_next - (addr_merge & (pgsize_next - 1UL));

	/*
	 * If size is big enough to accommodate the larger page, reduce
	 * the number of smaller pages.
	 */
	if (offset + pgsize_next <= size)
		size = offset;

out_set_count:
	*count = size >> pgsize_idx;
	return pgsize;
}

static size_t __iommu_unmap_pages(struct iommu_domain *domain,
				  unsigned long iova, size_t size,
				  struct iommu_iotlb_gather *iotlb_gather)
{
	const struct iommu_domain_ops *ops = domain->ops;
	size_t pgsize, count;

	pgsize = iommu_pgsize(domain, iova, iova, size, &count);
	return (ops->unmap_pages != NULL) ?
	       ops->unmap_pages(domain, iova, pgsize, count, iotlb_gather) :
	       ops->unmap(domain, iova, pgsize, iotlb_gather);
}

static size_t __iommu_unmap(struct iommu_domain *domain,
			    unsigned long iova, size_t size,
			    struct iommu_iotlb_gather *iotlb_gather)
{
	const struct iommu_domain_ops *ops = domain->ops;
	size_t unmapped_page, unmapped = 0;
#ifndef __QNX__
	unsigned long orig_iova = iova;
#endif
	unsigned int min_pagesz;

	if (unlikely(!(ops->unmap != NULL || ops->unmap_pages != NULL)||
		     domain->pgsize_bitmap == 0UL))
		return 0;

#ifndef __QNX__
	if (unlikely(!(domain->type & __IOMMU_DOMAIN_PAGING)))
		return 0;
#endif

	/* find out the minimum page size supported */
	min_pagesz = (uint32_t)1 << __ffs(domain->pgsize_bitmap);

	/*
	 * The virtual address, as well as the size of the mapping, must be
	 * aligned (at least) to the size of the smallest page supported
	 * by the hardware
	 */
	if (!IS_ALIGNED(iova | size, min_pagesz)) {
		osal_pr_err("unaligned: iova 0x%lx size 0x%zx min_pagesz 0x%x\n",
		       iova, size, min_pagesz);
		return 0;
	}

	//osal_pr_info("unmap this: iova 0x%lx size 0x%zx\n", iova, size);

	/*
	 * Keep iterating until we either unmap 'size' bytes (or more)
	 * or we hit an area that isn't mapped.
	 */
	while (unmapped < size) {
		unmapped_page = __iommu_unmap_pages(domain, iova,
						    size - unmapped,
						    iotlb_gather);
		if (unmapped_page == 0U)
			break;


		iova += unmapped_page;
		unmapped += unmapped_page;
	}
#ifndef __QNX__
	trace_unmap(orig_iova, size, unmapped);
#endif
	return unmapped;
}

static size_t iommu_unmap(struct iommu_domain *domain,
		   unsigned long iova, size_t size)
{
	struct iommu_iotlb_gather iotlb_gather;
	size_t ret;

	iommu_iotlb_gather_init(&iotlb_gather);
	ret = __iommu_unmap(domain, iova, size, &iotlb_gather);
	iommu_iotlb_sync(domain, &iotlb_gather);

	return ret;
}

static int32_t hobot_iommu_align_contiguous_pages(struct iommu_domain *domain, unsigned long iova,
				phys_addr_t paddr, size_t size, size_t *map_size, size_t *count, size_t *pgsize)
{
	int32_t ret = 0;
	unsigned long pgsize_idx;
	unsigned long pgsizes, granule;
	unsigned long block_size1 = 0UL;
	unsigned long up_align_iova;
	size_t offset, hb_pgsize;

	pgsizes = domain->pgsize_bitmap;
	pgsize_idx = __ffs(pgsizes);

	//get support smmu page size
	if (pgsizes & (unsigned long)PAGE_SIZE) {
		granule = PAGE_SIZE;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01	
	} else if (pgsizes & ~(unsigned long)PAGE_MASK) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		granule = 1UL << __fls(pgsizes & ~(unsigned long)PAGE_MASK);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	} else if (pgsizes & (unsigned long)PAGE_MASK) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		granule = 1UL << __ffs(pgsizes & (unsigned long)PAGE_MASK);
	} else {
		osal_pr_err("%s(%d): invalid bitmap 0x%lx\n", __func__, __LINE__, domain->pgsize_bitmap);
		ret = -EINVAL;
		return ret;
	}

	//calculate contiguous page number
	switch(granule) {
		case SZ_4K:
			block_size1 = SZ_64K;
			hb_pgsize = SZ_4K;
			break;
		case SZ_16K:
			block_size1 = SZ_2M;
			//block_size2 = SZ_1G;
			hb_pgsize = SZ_16K;
			break;
		case SZ_64K:
			block_size1 = SZ_2M;
			hb_pgsize = SZ_64K;
			break;
		default:
			osal_pr_err("%s(%d): granule 0x%lx\n", __func__, __LINE__, granule);
			ret = -EINVAL;
			return ret;
	}

	// osal_pr_info("%s(%d) granule:0x%lx, block_size1:0x%lx\n", __func__, __LINE__, granule, block_size1);

	//align up
	up_align_iova = ALIGN(iova, block_size1);
	offset = up_align_iova - iova;
	//osal_pr_info("up_align_iova: 0x%lx, offset: 0x%lx, pgsize_idx: %d\n", up_align_iova, offset, pgsize_idx);
	*map_size = size;
	*count = 0;

	//check whether can use contiguous,
	//if iova offset != paddr offset, can't user contiguous bit
	if ((iova ^ paddr) & (block_size1 - 1UL))
		return ret;
	if (offset > 0UL) {
		//if size < offset , mapsize use input size
		//if reserved size < block size, can't use contiguous pages config
		if ((size > offset) && (size - offset >= block_size1)) {
			//first map offset iova, reserved size can use contiguous config
			*map_size = offset;
		}
	} else {
		//when size < block size, can't use contiguous config
		if (size >= block_size1) {
			//calculate contiguous page count
			*count = block_size1 >> pgsize_idx;
			*map_size = block_size1;
		}
	}
	*pgsize = hb_pgsize;
	//osal_pr_info("%s(%d):pgsize 0x%zx count %zu\n", __func__, __LINE__, *pgsize, *count);

	return ret;
}

static int __iommu_map_pages(struct iommu_domain *domain, unsigned long iova,
			     phys_addr_t paddr, size_t size, int prot,
			     gfp_t gfp, size_t *mapped)
{
	const struct iommu_domain_ops *ops = domain->ops;
	size_t pgsize, count, contig_pgsize = 0UL, contig_count;
	size_t map_size = 0, contig_mapsize = 0;
	int ret, iommu_prot;
	uint32_t summu_tmp;

	iommu_prot = prot;
	pgsize = iommu_pgsize(domain, iova, paddr, size, &count);
	// osal_pr_info("%s(%d)iommu_pgsize: iova 0x%lx pa 0x%lx pgsize 0x%zx count %zu\n", __func__, __LINE__,
	// 	 iova, paddr, pgsize, count);

	ret = hobot_iommu_align_contiguous_pages(domain, iova, paddr, size,
					&contig_mapsize, &contig_count, &contig_pgsize);
	if (ret < 0) {
		osal_pr_err("%s(%d): align contiguou pages failed\n", __func__, __LINE__);
		return ret;
	}

	//if iommu_pgsize > contiguous pgsize, indicate that iommu_pgsize is block size(huge page)
	if (pgsize <= contig_pgsize) {
		if (contig_count == 0U) {
			map_size = contig_mapsize;
			pgsize = iommu_pgsize(domain, iova, paddr, map_size, &count);
		} else {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			summu_tmp =((uint32_t)prot | (uint32_t)IOMMU_CONTIG);
			iommu_prot =  (int32_t)summu_tmp;
			pgsize = contig_pgsize;
			count = contig_count;
		}
	}

	// osal_pr_info("%s(%d)mapping: iova 0x%lx pa 0x%lx pgsize 0x%zx count %zu\n", __func__, __LINE__,
	// 	 iova, paddr, pgsize, count);

	if (ops->map_pages != NULL) {
		ret = ops->map_pages(domain, iova, paddr, pgsize, count, iommu_prot,
				     gfp, mapped);
	} else {
		ret = ops->map(domain, iova, paddr, pgsize, iommu_prot, gfp);
		*mapped = ret != 0 ? 0UL : pgsize;
	}

	return ret;
}

static int __iommu_map(struct iommu_domain *domain, unsigned long iova,
		       phys_addr_t paddr, size_t size, int prot, gfp_t gfp)
{
	const struct iommu_domain_ops *ops = domain->ops;
	unsigned long orig_iova = iova;
	unsigned int min_pagesz;
	size_t orig_size = size;
#ifndef __QNX__
	phys_addr_t orig_paddr = paddr;
#endif
	int ret = 0;

	if (unlikely(!(ops->map != NULL || ops->map_pages != NULL) ||
		     domain->pgsize_bitmap == 0UL))
		return -ENODEV;

#ifndef __QNX__
	if (unlikely(!(domain->type & __IOMMU_DOMAIN_PAGING)))
		return -EINVAL;
#endif

	/* find out the minimum page size supported */
	min_pagesz = (uint32_t)1 << __ffs(domain->pgsize_bitmap);

	/*
	 * both the virtual address and the physical one, as well as
	 * the size of the mapping, must be aligned (at least) to the
	 * size of the smallest page supported by the hardware
	 */
	if (!IS_ALIGNED(iova | paddr | size, min_pagesz)) {
		osal_pr_err("unaligned: iova 0x%lx pa %pa size 0x%zx min_pagesz 0x%x\n",
		       iova, &paddr, size, min_pagesz);
		return -EINVAL;
	}

	//osal_pr_info("map: iova 0x%lx pa 0x%lx size 0x%zx\n", iova, paddr, size);

	while (size) {
		size_t mapped = 0;

		ret = __iommu_map_pages(domain, iova, paddr, size, prot, gfp,
					&mapped);
		/*
		 * Some pages may have been mapped, even if an error occurred,
		 * so we should account for those so they can be unmapped.
		 */
		size -= mapped;

		if (ret)
			break;

		iova += mapped;
		paddr += mapped;
	}

	/* unroll mapping in case something went wrong */
	if (ret)
		iommu_unmap(domain, orig_iova, orig_size - size);
#ifndef __QNX__
	else
		trace_map(orig_iova, orig_paddr, orig_size);
#endif

	return ret;
}

static int iommu_map(struct iommu_domain *domain, unsigned long iova,
		      phys_addr_t paddr, size_t size, int prot)
{
	const struct iommu_domain_ops *ops = domain->ops;
	int ret;

	ret = __iommu_map(domain, iova, paddr, size, prot, GFP_KERNEL);
	if (ret == 0 && ops->iotlb_sync_map != NULL)
		ops->iotlb_sync_map(domain, iova, size);

	return ret;
}

static phys_addr_t iommu_iova_to_phys(struct iommu_domain *domain, dma_addr_t iova)
{
#ifndef __QNX__
	if (domain->type == IOMMU_DOMAIN_IDENTITY)
		return iova;

	if (domain->type == IOMMU_DOMAIN_BLOCKED)
		return 0;
#endif

	return domain->ops->iova_to_phys(domain, iova);
}

static dma_addr_t hobot_iovmm_map_page_internal(struct arm_smmu_master *master,
		dma_addr_t start_phys, dma_addr_t hb_iova, size_t iova_map_size, phys_addr_t phys, phys_addr_t offset,
		size_t size, int32_t iommu_prot)
{
	dma_addr_t mapped_phys;
	int32_t ret = 0;
	struct hobot_iovmm *vmm;
	osal_spinlock_t *sp_vmlist_lock;
	unsigned long flags;
	struct iommu_domain *domain = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;

	smmu_domain = master->domain;
	domain = &smmu_domain->domain;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	vmm = (struct hobot_iovmm *)master->vmm_data;
	ret = iommu_map(domain, hb_iova, start_phys, iova_map_size, iommu_prot);
	if (ret != 0) {
		osal_pr_err("%s(%d): iommu_map failed w/ err: %d\n", __func__, __LINE__, ret);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return (dma_addr_t)ret;
	}

	mapped_phys = iommu_iova_to_phys(domain, hb_iova);
	if (mapped_phys != start_phys) {
		ret = -EINVAL;
		(void)iommu_unmap(domain, hb_iova, iova_map_size);
		osal_pr_err(
			"%s(%d): Failed(%d) to map IOVMM REGION 0x%lx (SIZE: %#zx, mapped_phys: 0x%lx, phys: 0x%lx)\n",
			__func__, __LINE__, ret, hb_iova, iova_map_size, mapped_phys, start_phys);
		return (dma_addr_t)ret;/*PRQA S 2896*//*kernel macro*/
	}

	sp_vmlist_lock = &vmm->vmlist_lock;
	osal_spin_lock_irqsave(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	if (add_iovm_region(vmm, hb_iova + offset, phys, size) != (hb_iova + offset)) {
		osal_spin_unlock_irqrestore(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
		(void)iommu_unmap(domain, hb_iova, iova_map_size);
		osal_pr_err("%s(%d): Failed to add iovm region!\n", __func__, __LINE__);
		ret = -EFAULT;
		return (dma_addr_t)ret;/*PRQA S 2890*//*kernel macro*/
	}
	vmm->num_map++;
	osal_spin_unlock_irqrestore(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/

	return hb_iova;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static dma_addr_t hobot_iovmm_map_page(struct arm_smmu_master *master,
		phys_addr_t phys_addr, size_t size, dma_addr_t iova, int32_t iommu_prot)
{
	dma_addr_t start_phys;
	phys_addr_t offset;
	size_t len;
	int32_t ret;
	size_t iova_off;
	dma_addr_t hb_iova;
	size_t iova_map_size;

	if (size <= 0U) {
		osal_pr_err("%s: input size is invalid, size:0x%lx\n", __func__, size);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return (dma_addr_t)ret;
	}
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01 
	iova_off = phys_addr - ALIGN_DOWN(phys_addr, PAGE_SIZE);
	iova_map_size = ALIGN(size + iova_off, PAGE_SIZE);

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	start_phys = ALIGN_DOWN(phys_addr, PAGE_SIZE);
	offset = phys_addr - start_phys;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	len = ALIGN(size + offset, PAGE_SIZE);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	osal_pr_debug("%s: the phys: 0x%lx, start phys: 0x%lx, offset: 0x%lx, input size:0x%lx, align size:0x%lx\n",
		__func__, phys_addr, start_phys, offset, size, len);

	if (iova_map_size != len) {
		osal_pr_err("%s(%d): calculated iova size is different form phys size, \
			iova size:0x%lx, phys size: 0x%lx\n", __func__, __LINE__, iova_map_size, len);
		ret = -EFAULT;
		return (dma_addr_t)ret;
	}

	hb_iova = hobot_iovmm_map_page_internal(master, start_phys, iova, iova_map_size, phys_addr, offset, size, iommu_prot);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	if (IS_ERR_VALUE(hb_iova)) {
		osal_pr_err("%s(%d): hobot iommu map failed\n", __func__, __LINE__);
		return hb_iova;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	osal_pr_debug("%s(%d): IOVMM iova 0x%lx to phys 0x%lx, size (%#zx) bytes\n", __func__, __LINE__,/*PRQA S 0685, 1294*//*kernel function*/
		hb_iova, start_phys, size);

	return hb_iova + offset;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_iovmm_unmap_page(struct arm_smmu_master *master,
		dma_addr_t hb_iova, size_t size)
{
	size_t unmap_size;
	struct hobot_iovmm *vmm = NULL;
	struct iommu_domain *domain;
	struct hobot_vm_region *region;
	unsigned long flags;
	dma_addr_t dma_addr = hb_iova;
	size_t iova_off;
	size_t iova_map_size = size;
	osal_spinlock_t *sp_vmlist_lock;
	int32_t ret = 0;

	if (size <= 0U) {
		osal_pr_err("%s: input size is invalid, size:0x%lx\n", __func__, size);
		ret = -EINVAL;/*PRQA S 2890*//*kernel macro*/
		return ret;
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	vmm = (struct hobot_iovmm *)master->vmm_data;
	domain = vmm->domain;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	iova_off = hb_iova - ALIGN_DOWN(hb_iova, PAGE_SIZE);
	dma_addr -= iova_off;
	iova_map_size = ALIGN(iova_map_size + iova_off, PAGE_SIZE);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	osal_pr_debug("%s:free input iova 0x%lx, align iova 0x%lx, size:0x%lx, \n",
		__func__, hb_iova, dma_addr, iova_map_size);

	sp_vmlist_lock = &vmm->vmlist_lock;
	osal_spin_lock_irqsave(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	region = find_iovm_region(vmm, hb_iova, size);
	if (region == NULL) {
		osal_spin_unlock_irqrestore(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
		osal_pr_err("%s: Can't find vmm region 0x%lx %ld\n", __func__,
			hb_iova, size);
		return -EINVAL;
	}
	osal_spin_unlock_irqrestore(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/

	unmap_size = iommu_unmap(domain, dma_addr, region->size);
	if (unlikely(unmap_size != region->size)) {
		osal_pr_err(
			"%s: Failed to unmap REGION "
			"(SIZE: %zx, iova: %lx, unmapped: %zx)\n", __func__,
			region->size, dma_addr, unmap_size);
		//return -EINVAL;
	}

	osal_spin_lock_irqsave(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_unmap++;
	remove_iovm_region(vmm, hb_iova, region->size);
	osal_spin_unlock_irqrestore(sp_vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	osal_pr_debug("%s:free iova 0x%lx done, size:0x%lx\n", __func__, dma_addr, unmap_size);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int32_t hobot_smmu_map_pages(struct arm_smmu_device *smmu,
			struct smmu_map_pages_data *map_data)
{
	dma_addr_t ret_iova = 0;
	struct arm_smmu_master *master = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;
	struct iommu_domain *domain = NULL;
	dma_addr_t phys_addr, iova_addr;
	size_t size;
	int32_t map_port;

	master = hobot_smmu_find_master(smmu, (uint32_t)map_data->sid);
	if (master == NULL) {
		osal_pr_err("<%s:%d> Fail to find master with sid(%d).\n", __FUNCTION__, __LINE__, map_data->sid);
		return -EINVAL;
	}

	smmu_domain = master->domain;
	domain = &smmu_domain->domain;
	phys_addr = map_data->phys_addr;
	iova_addr = map_data->vaddr;
	size = map_data->size;
	map_port = map_data->port;

	osal_pr_debug("%s(%d) map vaddr:0x%lx to phsy:0x%lx, size:0x%lx, port:0x%x\n", __func__, __LINE__,
			iova_addr, phys_addr, size, map_port);

	//mapping
	ret_iova = hobot_iovmm_map_page(master, phys_addr, size, iova_addr, map_port);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	if (IS_ERR_VALUE(ret_iova)) {
		osal_pr_err("<%s:%d> Fail to map iova:0x%lx to phys:0x%lx size:0x%lx, ret(%ld).\n",
				__FUNCTION__, __LINE__, iova_addr, phys_addr, size, ret_iova);
		return (int32_t)ret_iova;
	}
	map_data->vaddr = ret_iova;

	return 0;
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int32_t hobot_smmu_unmap_pages(struct arm_smmu_device *smmu,
			struct smmu_unmap_pages_data *unmap_data)
{
	int32_t ret = 0;
	struct arm_smmu_master *master = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;
	struct iommu_domain *domain = NULL;
	dma_addr_t iova_addr;
	size_t size;

	master = hobot_smmu_find_master(smmu, (uint32_t)unmap_data->sid);
	if (master == NULL) {
		osal_pr_err("<%s:%d> Fail to find master with sid(%d).\n", __FUNCTION__, __LINE__, unmap_data->sid);
		return -EINVAL;
	}
	smmu_domain = master->domain;
	domain = &smmu_domain->domain;
	iova_addr = unmap_data->vaddr;
	size = unmap_data->size;

	//unmap
	ret = hobot_iovmm_unmap_page(master, iova_addr, size);
	if (ret != 0) {
		osal_pr_err("<%s:%d> Fail to map iova:0x%lx size:0x%lx.\n",
				__FUNCTION__, __LINE__, iova_addr, size);
		return ret;
	}

	return 0;
}

static int32_t hobot_smmu_iova_to_pa(struct arm_smmu_device *smmu,
			struct smmu_va_to_pa *addr_data)
{
	struct arm_smmu_master *master = NULL;
	struct arm_smmu_domain *smmu_domain = NULL;
	struct iommu_domain *domain = NULL;
	dma_addr_t phys_addr;

	master = hobot_smmu_find_master(smmu, (uint32_t)addr_data->sid);
	if (master == NULL) {
		osal_pr_err("<%s:%d> Fail to find master with sid(%d).\n", __FUNCTION__, __LINE__, addr_data->sid);
		return -EINVAL;
	}
	smmu_domain = master->domain;
	domain = &smmu_domain->domain;

	phys_addr = iommu_iova_to_phys(domain, addr_data->vaddr);
	if (phys_addr == 0ULL) {
		osal_pr_err("<%s:%d> Fail to get phys_addr by iova:0x%lx.\n", __FUNCTION__, __LINE__, addr_data->vaddr);
		return -EINVAL;
	}
	addr_data->phys_addr = phys_addr;

	return 0;
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static struct smmu_client_t *smmu_client_create(struct smmu_server *server)
{
	struct smmu_client_t *client = NULL;

	if (server == NULL) {
		osal_pr_err("%s(%d) invalid parameters\n", __func__, __LINE__);
		return NULL;
	}

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	client = (struct smmu_client_t*)osal_kzalloc(sizeof(struct smmu_client_t), GFP_KERNEL);
	if (client == NULL) {
		osal_pr_err("%s(%d) invalid parameters\n", __func__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		return (struct smmu_client_t *)ERR_PTR(-ENOMEM);;
	}

	client->server = server;
	client->masters = RB_ROOT;
	osal_mutex_init(&client->client_lock);

	return client;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static void smmu_client_destroy(struct smmu_client_t *client)
{
	struct rb_node *n = NULL;
	struct smmu_server *server = NULL;
	unsigned long flags;

	server = client->server;
	osal_mutex_lock(&client->client_lock);
	while ((n = rb_first(&client->masters)) != NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct arm_smmu_master *master = rb_entry(n, struct arm_smmu_master,
						     hb_node);
		struct arm_smmu_domain *smmu_domain = NULL;
		struct iommu_domain *domain = NULL;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		if (!RB_EMPTY_NODE(&master->hb_node))
			rb_erase(&master->hb_node, &client->masters);

		smmu_domain = master->domain;
		if (IS_ERR_OR_NULL(smmu_domain))
			continue;

		domain = &smmu_domain->domain;

		osal_spin_lock_irqsave(&smmu_domain->devices_lock, &flags);
		osal_list_del(&master->domain_head);
		osal_spin_unlock_irqrestore(&smmu_domain->devices_lock, &flags);
		master->domain = NULL;

		//destory iovmm debugfs
		hobot_iommu_destroy_vmm(master);

		//ste bypass
		arm_smmu_install_ste_for_dev(master);

		//domain free
		arm_smmu_domain_free(domain);
		//arm_smmu_free_cd_tables(smmu_domain);

		//remove master
		hobot_smmu_remove_master(master);
		osal_kfree(master);
	}
	osal_mutex_unlock(&client->client_lock);
}

static int32_t hb_smmu_server_open(struct inode *inode_info, struct file *file_info)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct smmu_server *hb_smmu_server = container_of(inode_info->i_cdev, /* PRQA S 0662, 1021, 0497, 0306 */
			struct smmu_server, cdev_smmu);
	struct smmu_client_t *client = NULL;

	//osal_pr_info("in %s\n", __func__);
	client = smmu_client_create(hb_smmu_server);
	if (IS_ERR_OR_NULL(client)) {
		osal_pr_err("%s(%d) failed to create smmu client\n", __func__, __LINE__);
		return (int32_t)PTR_ERR(client);
	}

	file_info->private_data = (void *)client;

	return 0;
}

static ssize_t hb_smmu_server_read(struct file *file_info, char __user *buf, /* PRQA S 3673 */
				 size_t size, loff_t *ppos)
{
	return (ssize_t)size;
}

static ssize_t hb_smmu_server_write(struct file *file_info, const char __user *buf, /* PRQA S 3673 */
				size_t count, loff_t *ppos)
{
	return (ssize_t)count;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long hb_smmu_server_ioctl(struct file *file_info, unsigned int cmd, /* PRQA S 3673 */
			       unsigned long args)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct smmu_client_t *client = (struct smmu_client_t *)(file_info->private_data);
	struct smmu_server *server = client->server;
	struct arm_smmu_device *smmu = server->smmu;

	union {
		struct smmu_attach_dev_data attach_data;
		struct smmu_detach_dev_data detach_data;
		struct smmu_map_pages_data page_data;
		struct smmu_unmap_pages_data unpage_data;
		struct smmu_va_to_pa addr_data;
	} data;
	(void)memset(&data, 0x00, sizeof(data));
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	 //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	ret = copy_from_user(&data, (void *)args, sizeof(data));
	if (ret != 0) {
		osal_pr_err("%s(%d) Failed to copy from user\n", __FUNCTION__, __LINE__);
		return ret;
	}

	switch (cmd) {
		case HOBOT_SMMU_DEV_ATTACH:
			ret = hobot_smmu_dev_attach(client, &data.attach_data);
			if (ret != 0) {
				osal_pr_err("%s(%d) attach device failed\n", __FUNCTION__, __LINE__);
			}
			break;
		case HOBOT_SMMU_DEV_DETACH:
			ret = hobot_smmu_dev_detach(client, &data.detach_data);
			if (ret != 0) {
				osal_pr_err("%s(%d) detach device failed\n", __FUNCTION__, __LINE__);
			}
			break;
		case HOBOT_SMMU_MAP_PAGES:
			ret = hobot_smmu_map_pages(smmu, &data.page_data);
			if (ret != 0) {
				osal_pr_err("%s(%d) map pages failed\n", __FUNCTION__, __LINE__);
			}
			break;
		case HOBOT_SMMU_UNMAP_PAGES:
			ret = hobot_smmu_unmap_pages(smmu, &data.unpage_data);
			if (ret != 0) {
				osal_pr_err("%s(%d) unmap pages failed\n", __FUNCTION__, __LINE__);
			}
			break;
		case HOBOT_SMMU_IOVA_TO_PA:
			ret = hobot_smmu_iova_to_pa(smmu, &data.addr_data);
			if (ret != 0) {
				osal_pr_err("%s(%d) get pa by iova failed\n", __FUNCTION__, __LINE__);
			}
			break;
		default:
			osal_pr_err("<%s:%d> Fail to do devctl(%d).\n", __FUNCTION__, __LINE__, ret);
			return -EFAULT;
	}

    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_02
	(void)copy_to_user((void *)args, (void *)(&data), sizeof(data));

	return ret;
}

static int32_t hb_smmu_server_release(struct inode *inode_info, struct file *file_info)
{
	struct smmu_client_t *client = NULL;

	//osal_pr_info("in %s\n", __func__);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	client = (struct smmu_client_t *)(file_info->private_data);

	smmu_client_destroy(client);

	return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct file_operations smmu_fops = {
	.owner = THIS_MODULE,
	.open = hb_smmu_server_open,
	.release = hb_smmu_server_release,
	.read = hb_smmu_server_read,
	.write = hb_smmu_server_write,
	.unlocked_ioctl = hb_smmu_server_ioctl,
	.compat_ioctl   = hb_smmu_server_ioctl,
};

int32_t init_smmu_chrdev(struct arm_smmu_device *smmu, const struct iommu_domain_ops *ops)
{
	char dev_path[OS_DEV_NAME_LEN + 8];
	int32_t ret = 0;
	struct smmu_server *hb_smmu_server = NULL;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	hb_smmu_server = (struct smmu_server *)osal_calloc(1, sizeof(struct smmu_server));
	if (hb_smmu_server == NULL) {
		osal_pr_err("<%s:%d> Fail to allocate mem_server.\n", __FUNCTION__, __LINE__);
		ret = -ENOMEM;
		return ret;
	}
	hb_smmu_server->smmu = smmu;
	hb_smmu_server->ops = ops;
	hb_smmu_server->major = (int32_t)MAJOR((uint32_t)1);

	snprintf(dev_path, sizeof(dev_path), "%s", smmu->dev->of_node->full_name);
	ret = qnx_drv_register_ops_unlocked(&hb_smmu_server->cdev_smmu, dev_path, MKDEV((uint32_t)hb_smmu_server->major, 1U), &smmu_fops);
	if (ret != 0) {
		osal_pr_err("<%s:%d> Fail to register ops.\n", __FUNCTION__, __LINE__);
		ret = -ENOMEM;
		osal_free(hb_smmu_server);
		return ret;
	}

	return ret;
}
