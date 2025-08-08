/**
 * @file regmap-ipc-drv_qnx.c
 *
 * @NO{S18E15C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <devctl.h>
#include <linux_compat.h>
#include <osal_log_ctx.h>

#include "regmap-ipc_qnx.h"
#include "regmap-tee.h"

#define SHARE_MEM_MCU_MAGIC 0xdeadbeef
#define SHARE_MEM_ACORE_MAGIC 0xbeefdead

#define SZ_4G	(0x100000000UL)

typedef struct os_dev_st {
	dispatch_t *dpp;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	resmgr_io_funcs_t io_funcs;
	int32_t device_id;
	// struct sigevent irq_event;
	iofunc_attr_t attr_base;
	// bool run_in_irq;
	// os_list_t tasks_list;
} os_dev_t;


static int32_t syscon_ipc_device_tree_get_addr(struct device_node *np, uint32_t addr_cell,
			      uint32_t *addr);

/**
 * @NO{S18E15C02U}
 * @ASIL{B}
 * @brief Callback function for regmap_config's member volatile_reg
 *
 * @param[in] dev: the pointer of device
 * 	      range: (0, ~); default: not 0
 * @param[in] reg: the register's address
 * 	      range: do not care
 *
 * @retval 1: always return true
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static bool syscon_ipc_volatile_reg(struct device *dev, unsigned int reg)
{
	return true;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct regmap_config syscon_tee_regmap_config = {
	.reg_bits = 32,
	.val_bits = 32,
	.reg_stride = 4,
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	.fast_io = true,
	.cache_type = REGCACHE_NONE,
	.volatile_reg = syscon_ipc_volatile_reg,
	// coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	.use_raw_spinlock = true,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason  SYSSW_V_8.9_03
static const struct regmap_config syscon_ipc_regmap_config = {
	.reg_bits 		= 32,
	/**< 32 bit long register length */
	.val_bits 		= 32,
	/**< 32 bit long value length */
	.reg_stride		= 4,
	/**< 4 byte long register length */
	.fast_io		= (bool)true,
	/**< Do not sleep */
	.cache_type		= REGCACHE_NONE,
	/**< Do not cache anythin */
	.volatile_reg		= syscon_ipc_volatile_reg,
	/**< Reg is volatile, do not cache it */
	.lock 			= NULL,
	/**< Do not use lock */
	.unlock 		= NULL,
	/**< Do not use unlock */
	.can_sleep		= (bool)false,
	/**< Do not sleep */
};

#if 0
static const struct regmap_config syscon_regmap_config = {
	.reg_bits = 32,
	.val_bits = 32,
	.reg_stride = 4,
};

static int regmap_addr_get(char *node_name, uint64_t *addr, uint64_t *size)
{
	int i = 0;
	struct regmap_node_st *regmap_node = NULL;

	if (!node_name) {
		regmap_err("Can not find regmap node by name:%s\n", node_name);
		return -EINVAL;
	}

	for (i = 0; i < ARRAY_SIZE(regmap_node_array); i++) {
		regmap_node = &regmap_node_array[i];
		if (strcmp(regmap_node->node_name, node_name) == 0) {
			*addr = regmap_node->reg_addr;
			*size = regmap_node->reg_size;
			return 0;
		}
	}

	return -EINVAL;
}

static int regmap_addr_get_by_parent(char *node_name, int idx, uint64_t *addr, uint64_t *size)
{
	int i = 0;
	int ret = 0;
	struct regmap_user_st *user_node = NULL;
	char *regmap_node_name = NULL;

	if (idx >= REGMAP_MAX_PER_DEV) {
		regmap_err("idx %d is too big\n", idx);
		return -EINVAL;
	}

	for (i = 0; i < ARRAY_SIZE(regregmap_user_array); i++) {
		user_node = &regregmap_user_array[i];
		if (strcmp(user_node->node_name, node_name) == 0) {
			regmap_node_name = user_node->regmap_node_name[idx];
			break;
		}
	}

	if (!regmap_node_name) {
		regmap_err("Can not find regmap node by name:%s\n", node_name);
		return -EINVAL;
	}

	ret = regmap_addr_get(regmap_node_name, addr, size);
	if (ret) {
		regmap_err("Can not find regmap node by name:%s\n", node_name);
	}

	return ret;
}

static int regmap_tee_addr_get(char *node_name, uint64_t *addr, uint64_t *size)
{
	int i = 0;
	struct regmap_node_st *regmap_node = NULL;

	if (!node_name) {
		regmap_err("Can not find regmap node by name:%s\n", node_name);
		return -EINVAL;
	}

	for (i = 0; i < ARRAY_SIZE(regmap_node_tee_array); i++) {
		regmap_node = &regmap_node_tee_array[i];
		if (strcmp(regmap_node->node_name, node_name) == 0) {
			*addr = regmap_node->reg_addr;
			*size = regmap_node->reg_size;
			return 0;
		}
	}

	return -EINVAL;
}
#endif

struct regmap_ginfo {
	struct platform_device *regmap_ipc_pdev;
	struct platform_device *regmap_tee_pdev;
	struct os_dev_st os_dev;
};

struct regmap_file_st {
	struct regmap_ginfo *regmap_infor;
};

static struct regmap_ginfo g_regmap_info;


static struct device *regmap_ipc_dev(void)
{
	struct device *dev = NULL;

	dev = &g_regmap_info.regmap_ipc_pdev->dev;
	if (dev == NULL) {
		regmap_err("regmap ipc dev is null!\n");
		return NULL;
	}

	return dev;
}

static struct device *regmap_tee_dev(void)
{
	struct device *dev = NULL;

	dev = &g_regmap_info.regmap_tee_pdev->dev;
	if (dev == NULL) {
		regmap_err("regmap tee dev is null!\n");
		return NULL;
	}

	return dev;
}

void *__devm_alloc_percpu(struct device *dev, size_t size)
{
	void __percpu *pcpu;

	pcpu = osal_kzalloc(size, 0);
	if (pcpu == NULL)
		return NULL;

	return pcpu;
}

static int QNX_priv_enable(void)
{
	int ret;

	// ret = procmgr_ability(0, PROCMGR_AID_MEM_PHYS |PROCMGR_AID_IO | PROCMGR_AOP_ALLOW |
	// 		PROCMGR_ADN_ROOT | PROCMGR_AID_EOL);
	// if(ret != EOK) {
	// 	printf("res not ok, res %d\n", ret);
	// 	return ret;
	// }

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = ThreadCtl(_NTO_TCTL_IO_LEVEL , (void*)_NTO_IO_LEVEL_2);
	if(ret != EOK) {
		printf("res not ok, errno %d\n", errno);
		return ret;
	}
	return ret;
}

#if 0
/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Get info from device tree
 *
 * @param[in] dev: the pointer of device
 * @param[in] core_data: Core data of regmap
 *
 * @retval None
 *
 * @data_read g_remote_ok: wheather remote is ok
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
regmap_ipc_get_info_from_node(struct device *dev,
			     struct regmap_ipc_core_data *core_data)
{
	int32_t ret;
	void __iomem *ipc_base;
	struct regmap_share_mem	*share_mem;

	core_data->tx_chn_idx = regmap_ipc_dts.chan_local;
	core_data->rx_chn_idx = regmap_ipc_dts.chan_remote;

	ipc_base = osal_iomap(regmap_ipc_dts.reg_addr, regmap_ipc_dts.reg_size);
	if (ipc_base == NULL) {
		dev_err(dev, "unable map register\n");
		return -EINVAL;
	}
	core_data->ipc_base = ipc_base;

	dev_dbg(dev, "reg_addr:0x%x, size:0x%x, base:0x%x\n", 
			regmap_ipc_dts.reg_addr, regmap_ipc_dts.reg_size, ipc_base);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	share_mem = (struct regmap_share_mem *)osal_iomap(regmap_ipc_dts.shm_addr, regmap_ipc_dts.shm_size);
	if (share_mem == NULL) {
		dev_err(dev, "unable get share mem\n");
		return -EINVAL;
	}
	core_data->share_mem = share_mem;

	dev_dbg(dev, "shm_addr:0x%x, size:0x%x, base:0x%x\n", 
			regmap_ipc_dts.shm_addr, regmap_ipc_dts.shm_size, share_mem);

	return 0;
}

#if 0
/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Init regmap share mem for specific syscon
 *
 * @param[in] pdev: the pointer of struct platform_device
 * @param[in] core_data: Core data of regmap
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read g_remote_ok: wheather remote is ok
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
regmap_ipc_init_share_mem(struct platform_device *pdev,
			     struct regmap_ipc_core_data *core_data)
{
	uint32_t possible_cpu_num;
	uint32_t need_share_mem;
	uint32_t share_mem_len;
	int32_t ret = 0;
	struct device *dev = &pdev->dev;

	possible_cpu_num = 6; //num_possible_cpus();
	need_share_mem = (uint32_t)(sizeof(struct regmap_ipc_config) +
		possible_cpu_num * sizeof(struct regmap_ipc_entry));

	share_mem_len = (uint32_t)(regmap_ipc_dts.shm_size + 1U);
	if (need_share_mem > share_mem_len) {
		dev_warn(&pdev->dev,
				"share mem need 0x%x, but onlyhave 0x%x\n",
				need_share_mem, share_mem_len);
		ret = -EINVAL;
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		goto err;
	} else {
		core_data->share_mem->config.entry_num =
						possible_cpu_num;
		core_data->share_mem->config.magic =
						SHARE_MEM_ACORE_MAGIC;
	}

err:
	return ret;
}
#endif
#endif

/**
 * @NO{S18E15C02U}
 * @ASIL{B}
 * @brief Get addresss from device tree node
 *
 * @param[in] np: the pointer of device tree node
 * @param[in] addr_cell: How many cell of addr
 * @param[out] addr: Length of reg range
 *
 * @retval =0: success
 * @retval <=0: failure
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t
syscon_ipc_device_tree_get_addr(struct device_node *np, uint32_t addr_cell,
			      uint32_t *addr)
{
	int32_t ret;
	uint64_t node_addr = 0;
	uint32_t node_addr_32 = 0;

	if (addr_cell == 2U)
		ret = of_property_read_u64_index(np, "reg", 0, &node_addr);
	else
		ret = of_property_read_u32_index(np, "reg", 0, &node_addr_32);
	if (ret < 0) {
		regmap_err("node:%s get addr failed, ret is %d\n", np->full_name, ret);
		return ret;
	}

	/* Addr is not allowed exceed 32bit */
	if (node_addr >= SZ_4G) {
		regmap_err("node:%s addr 0x%lx exceed 4G\n",
			np->full_name, node_addr);
		return -EINVAL;
	}
	*addr = (uint32_t)max(node_addr, (uint64_t)node_addr_32);

	return 0;
}

/**
 * @NO{S18E15C02U}
 * @ASIL{B}
 * @brief Get size from device tree node
 *
 * @param[in] np: the pointer of device tree node
 * @param[in] addr_cell: How many cell of addr
 * @param[in] size_cell: How many cell of size
 * @param[out] size: Length of reg range
 *
 * @retval =0: success
 * @retval <=0: failure
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t
syscon_ipc_device_tree_get_size(struct device_node *np, uint32_t addr_cell,
			        uint32_t size_cell, uint32_t *size)
{
	int32_t ret;
	uint32_t size_low = 0, size_high = 0;

	if (size_cell == 2U) {
		ret = of_property_read_u32_index(np, "reg", addr_cell,
						&size_high);
		if (ret < 0) {
			regmap_err("%pOF get size low failed, ret is %d\n",
				np, ret);
			return ret;
		}
		/* Size is not allowed exceed 32bit */
		if (size_high != 0U) {
			regmap_err("%pOF size not support exceed 4G\n", np);
			return -EINVAL;
		}
		ret = of_property_read_u32_index(np, "reg", addr_cell + 1U,
						&size_low);
		if (ret < 0) {
			regmap_err("%pOF get size high failed, ret is %d\n",
				np, ret);
			return ret;
		}
		*size = size_low;
	}
	else {
		ret = of_property_read_u32_index(np, "reg", addr_cell,
						 size);
		if (ret < 0) {
			regmap_err("%pOF get size high failed, ret is %d\n",
				np, ret);
			return ret;
		}
	}

	return 0;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief regmap ioctl init
 *
 * @param[in] init_info: regmap ioctl init information
 *
 * @retval =0: success
 * @retval <=0: failure
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t regmap_ioctl_init(struct regmap_ioc_init *init_info)
{
	int ret = 0;
	uint64_t reg_addr = 0;
	uint32_t reg_size = 0;
	struct device *dev = NULL;
	struct regmap *regmap_ins = NULL;
	int node_id = 0;
	int index = 0;
	struct device_node *dev_node = NULL;

	if (init_info == NULL) {
		regmap_err("ioctl init info is null\n");
		return -EINVAL;
	}

	switch (init_info->type) {
	case REGMAP_INIT_IPC: {
		struct regmap_config syscon_config = syscon_ipc_regmap_config;

		regmap_dbg("REGMAP_INIT_IPC\n");
		node_id = init_info->node_id;
		index = init_info->dts_index;

		phandle regmap_phandle;
		struct device_node *regmap_node = NULL;
		uint32_t addr_cell, size_cell;

		dev_node = of_find_node_by_index(NULL, node_id);
		if (dev_node == NULL) {
			osal_pr_err("Can not find dev node, index:%d\n", index);
			return -EINVAL;
		}

		regmap_dbg("regmap parent node:%s\n", dev_node->full_name);

		ret = of_property_read_u32_index(dev_node, "regmap-reg", (u32)index,
						&regmap_phandle);
		if (ret) {
			regmap_err("%pOF reg regmap-reg failed, ret is %d\n", dev_node, ret);
			return ret;
		}

		regmap_node = of_find_node_by_phandle(regmap_phandle);
		if (regmap_node == NULL) {
			regmap_err("%pOF find idx %u phandle failed\n", dev_node, index	);
			return -EINVAL;
		}

		regmap_dbg("regmap_node:%s\n", regmap_node->full_name);

		if (of_device_is_compatible(regmap_node, "syscon") == 0) {
			regmap_err("%pOF compatible not correct\n", dev_node);
			return -EINVAL;
		}

		addr_cell = (uint32_t)of_n_addr_cells(regmap_node);
		size_cell = (uint32_t)of_n_size_cells(regmap_node);

		if (addr_cell > 2U) {
			regmap_err("%pOF add cell %u not valid\n", regmap_node, addr_cell);
			return -EINVAL;
		}
		if (size_cell > 2U) {
			regmap_err("%pOF size cell %u not valid\n", regmap_node, size_cell);
			return -EINVAL;
		}

		/* Get addr from device tree */
		ret = syscon_ipc_device_tree_get_addr(regmap_node, addr_cell, (uint32_t*)&reg_addr);
		if (ret < 0) {
			regmap_err("%pOF get addr failed, ret is %d\n", regmap_node, ret);
			return ret;
		}

		/* Get size from device tree */
		ret = syscon_ipc_device_tree_get_size(regmap_node, addr_cell, size_cell, &reg_size);
		if (ret < 0) {
			regmap_err("%pOF get size failed, ret is %d\n", regmap_node, ret);
			return ret;
		}

		regmap_dbg("regmap ipc name:%s reg_addr:0x%lx, reg_size:0x%lx\n",
						regmap_node->name, reg_addr, reg_size);

		dev = regmap_ipc_dev();
		if (dev == NULL) {
			regmap_err("ipc dev is NULL!\n");
			return -ENOMEM;
		}

		syscon_config.max_register = reg_size - 4U;
		syscon_config.name = "regmap_ipc";

		regmap_ins = regmap_init_ipc(dev, (uint32_t)reg_addr, reg_size, &syscon_config);
		if (regmap_ins == NULL) {
			regmap_err("regmap_init_ipc error\n");
			return -EFAULT;
		}

		regmap_ins->ops_type = (int)REGMAP_OPS_TYPE_NATIVE;

		init_info->regmap_usr.drv_map_addr = (void*)regmap_ins;
		regmap_dbg("drv_map_adrr:0x%x\n", init_info->regmap_usr.drv_map_addr);

		break;
	}
	case REGMAP_INIT_TEE: {
		struct regmap_config syscon_config = syscon_tee_regmap_config;
		struct resource res;

		regmap_dbg("REGMAP_INIT_TEE\n");
		node_id = init_info->node_id;

		dev_node = of_find_node_by_index(NULL, node_id);
		if (dev_node == NULL) {
			osal_pr_err("Can not find dev node, node_id:%d\n", node_id);
			return -EINVAL;
		}

		if (of_address_to_resource(dev_node, 0, &res)) {
			osal_pr_err("Can not get resource, name:%s\n", dev_node->full_name);
			return -EINVAL;
		}

		reg_addr = res.start;

		regmap_dbg("regmap tee name:%s reg_addr:0x%lx\n", dev_node->name, reg_addr);

		syscon_config.max_register = reg_size - 4U;
		syscon_config.name = "regmap_tee";

		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		regmap_ins = regmap_init_tee(NULL, dev_node, (void*)reg_addr, &syscon_config);
		if (regmap_ins == NULL) {
			regmap_err("regmap_init_ipc error\n");
			return -EFAULT;
		}

		regmap_ins->ops_type = (int)REGMAP_OPS_TYPE_NATIVE;

		init_info->regmap_usr.drv_map_addr = (void*)regmap_ins;
		regmap_dbg("drv_map_adrr:0x%x\n", init_info->regmap_usr.drv_map_addr);

		break;
	}

	case REGMAP_INIT_MMIO:
	case REGMAP_INIT_MMIO_REG:
		regmap_err("Regmap service do not support mmio\n");
		break;

	case REGMAP_INIT_I2C: {
		regmap_dbg("REGMAP_INIT_I2C\n");
		break;
	}
	default:
		regmap_err("ioctl init type is error: %d\n", init_info->type);
		return -EINVAL;
	}

	return 0;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t _regmap_cdev_ioctl(struct regmap_file_st *regmap_file, uint32_t cmd, void *arg)
{
	int32_t	retval = 0;
	int ret = 0;
	struct regmap_ioc_ops *regmap_ops = NULL;
	struct regmap *regmap_ins = NULL;

	ret = QNX_priv_enable();
	if (ret) {
		regmap_err("QNX_priv_enable error:%d\n", ret);
		return ret;
	}

	switch (cmd) {
	case REGMAP_IO_INIT: {
		regmap_dbg("ioctl REGMAP_IO_INIT:0x%x\n", REGMAP_IO_INIT);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		retval = regmap_ioctl_init((struct regmap_ioc_init *)arg);
		if (retval) {
			regmap_dbg("ioctl init error:%d\n", retval);
			return retval;
		}
		break;
	}

	case REGMAP_IO_READ: {
		regmap_dbg("ioctl REGMAP_IO_READ:0x%x\n", REGMAP_IO_READ);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ops = (struct regmap_ioc_ops *)arg;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ins = (struct regmap *)regmap_ops->regmap_usr.drv_map_addr;

		if (regmap_ins == NULL) {
			regmap_err("read: regmap is NULL\n");
			return -EINVAL;
		}

		retval = regmap_read(regmap_ins, regmap_ops->reg, &regmap_ops->val);
		regmap_dbg("regmap_read:reg:0x%x, val:0x%x\n",
				regmap_ops->reg, regmap_ops->val);
		break;
	}

	case REGMAP_IO_WRITE: {
		regmap_dbg("ioctl REGMAP_IO_WRITE:0x%x\n", REGMAP_IO_WRITE);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ops = (struct regmap_ioc_ops *)arg;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ins = (struct regmap *)regmap_ops->regmap_usr.drv_map_addr;

		if (regmap_ins == NULL) {
			regmap_err("read: regmap is NULL\n");
			return -EINVAL;
		}

		regmap_dbg("regmap_write:reg:0x%x, val:0x%x\n",
				regmap_ops->reg, regmap_ops->val);
		retval = regmap_write(regmap_ins, regmap_ops->reg, regmap_ops->val);
		break;
	}

	case REGMAP_IO_WRITEBITS: {
		regmap_dbg("ioctl REGMAP_IO_WRITE:0x%x\n", REGMAP_IO_WRITE);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ops = (struct regmap_ioc_ops *)arg;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ins = (struct regmap *)regmap_ops->regmap_usr.drv_map_addr;

		if (regmap_ins == NULL) {
			regmap_err("read: regmap is NULL\n");
			return -EINVAL;
		}
		regmap_dbg("regmap_write_bits:reg:0x%x, mask:0x%x, val:0x%x\n",
				regmap_ops->reg, regmap_ops->mask, regmap_ops->val);
		retval = regmap_write_bits(regmap_ins, regmap_ops->reg, regmap_ops->mask, regmap_ops->val);
		break;
	}

	case REGMAP_IO_UPDATE: {
		regmap_dbg("ioctl REGMAP_IO_UPDATE:0x%x\n", REGMAP_IO_UPDATE);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ops = (struct regmap_ioc_ops *)arg;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ins = (struct regmap *)regmap_ops->regmap_usr.drv_map_addr;

		if (regmap_ins == NULL) {
			regmap_err("read: regmap is NULL\n");
			return -EINVAL;
		}

		regmap_dbg("regmap_update_bits:reg:0x%x, mask:0x%x, val:0x%x\n",
				regmap_ops->reg, regmap_ops->mask, regmap_ops->val);
		retval = regmap_update_bits(regmap_ins, regmap_ops->reg, regmap_ops->mask, regmap_ops->val);

		break;
	}

	case REGMAP_IO_RELEASE: {
		regmap_dbg("ioctl REGMAP_IO_RELEASE:0x%x\n", REGMAP_IO_RELEASE);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct regmap *regmap_usr = (struct regmap *)arg;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		regmap_ins = (struct regmap *)regmap_usr->drv_map_addr;

		if (regmap_ins == NULL) {
			regmap_err("read: regmap is NULL\n");
			return -EINVAL;
		}

		regmap_exit(regmap_ins);

		// ret = iofunc_attr_unlock(ioattr);
		// if (ret != EOK)
		// 	osal_pr_err("iofunc_attr_unlock failed\n");

		// retval = _hal_ipc_regmap_write(hal_file_chan, buf, nbytes, NULL);
		// regmap_dbg("write ioctl ret:%lu bytes\n", retval);

		// ret = iofunc_attr_lock(ioattr);s
		// if (ret != EOK)
		// 	osal_pr_err("iofunc_attr_lock failed\n");

		break;
	}

	default:
		regmap_err("invalide ioctl cmd: 0x%x\n", cmd);
		break;
	}

	return retval;
}


static int32_t regmap_cdev_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	regmap_err("REGMAP do not support read or write, please use ioctl.\n");
	return -EIO;
}

static int32_t regmap_cdev_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	regmap_err("REGMAP do not support read or write, please use ioctl.\n");
	return -EIO;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief regmap device ioctl handler
 *
 * @param[in] ctp: the device context
 * @param[in] msg: ioctl message
 * @param[in] ocb: message control block
 * 
 * @retval =0: success
 * @retval <=0: failure
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t regmap_cdev_ioctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	int32_t retval = 0;
	struct regmap_file_st *regmap_file = NULL;
	uint16_t d_size;

	regmap_dbg("ioctl\n");

	retval = iofunc_devctl_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (retval != _RESMGR_DEFAULT) {
		regmap_err("iofunc devctrl failed\n");
		return retval;
	}

	if (ocb->reserved == NULL) {
		regmap_err("[x][x] regmap file no opend, please open it\n");
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	regmap_file = (struct regmap_file_st *)ocb->reserved;

	regmap_dbg("ioctl: cmd:0x%x\n", msg->i.dcmd);

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	retval = _regmap_cdev_ioctl(regmap_file, (uint32_t)msg->i.dcmd, _DEVCTL_DATA(msg->i));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	d_size = _IOC_SIZE(msg->i.dcmd);
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = retval;
	msg->o.nbytes = d_size;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return (_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief regmap device open handler
 *
 * @param[in] ctp: the device context
 * @param[in] msg: ioctl message
 * @param[in] handle: message handle information
 * @param[in] extra: extra information
 * 
 * @retval =0: success
 * @retval <=0: failure
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t regmap_cdev_open(resmgr_context_t *ctp, io_open_t *msg,
		RESMGR_HANDLE_T *handle, void *extra)
{
	struct os_dev_st *os_dev = NULL;
	struct regmap_ginfo *regmap_infor = NULL;
	struct regmap_file_st *regmap_file = NULL;
	iofunc_ocb_t *ocb;
	int32_t ret;

	regmap_dbg("open...\n");

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	os_dev = (struct os_dev_st *)container_of(handle, struct os_dev_st, attr_base);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	regmap_infor = (struct regmap_ginfo *)container_of(os_dev, struct regmap_ginfo, os_dev);

	if (regmap_infor == NULL) {
		regmap_err("[x][x] regmap file get inode cdev failed\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ocb = (iofunc_ocb_t *)osal_calloc(1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		regmap_err("Can't bpu user ocb  mem");
		return -ENOMEM;
	}

	ret = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	if (ret != 0) {
		osal_free(ocb);
		regmap_err("Attach ocb Failed!!\n");
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	regmap_file = (struct regmap_file_st *)osal_calloc(1, sizeof(struct regmap_file_st));
	if (regmap_file == NULL) {
		regmap_err("[x][x] regmap file calloc failed\n");
		return -ENOMEM;
	}

	/* init regmap_file member is invalid value*/
	regmap_file->regmap_infor = regmap_infor;

	ocb->reserved = (void *)regmap_file;

	regmap_dbg("open success\n");

	return 0;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief regmap device release handler
 *
 * @param[in] ctp: the device context
 * @param[in] reserved: reserved information
 * @param[in] ocb: message control block
 * 
 * @retval =0: success
 * @retval <=0: failure
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t regmap_cdev_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	int32_t	retval = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct regmap_file_st *regmap_file = (struct regmap_file_st *)ocb->reserved;

	regmap_dbg("release\n");

	if (regmap_file == NULL) {
		regmap_err("[x][x] regmap file no opend, please open it\n");
		return -EFAULT;
	}

	// if (regmap_file->regmap_ins != NULL) {
	// 	retval = hal_channel_manage_free(regmap_file->regmap_ins, regmap_file->channel_id);
	// 	if (retval < 0) {
	// 		regmap_err("[%u][%u] regmap disable manage free failed, ret %d.\n",
	// 			regmap_file->instance, regmap_file->channel_id, retval);
	// 	}
	// }

	osal_free(regmap_file);
	ocb->reserved = NULL;

	iofunc_ocb_detach(ctp, ocb);
	osal_free(ocb);

	return retval;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief regmap device init
 *
 * @param[in] regmap_infor: regmap information
 *
 * @retval =0: success
 * @retval <=0: failure
 *
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t init_regmap_chrdev(struct regmap_ginfo *regmap_infor)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct os_dev_st *os_dev = &regmap_infor->os_dev;
	char dev_path[OS_DEV_NAME_LEN + 8];
	thread_pool_attr_t pool_attr;
	thread_pool_t *tpp;

	if (name_attach(NULL, REGMAP_CHRDEV_NAME, 0) == NULL) {
		(void)osal_pr_err("[%s] device '%s' attach error\n", __func__, REGMAP_CHRDEV_NAME);
		return -EIO;
	}

	os_dev->dpp = dispatch_create();
	if (os_dev->dpp == NULL) {
		(void)osal_pr_err("[%s] dispatch_create error", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &os_dev->connect_funcs,
					_RESMGR_IO_NFUNCS, &os_dev->io_funcs);

	os_dev->connect_funcs.open = regmap_cdev_open;
	os_dev->io_funcs.read = regmap_cdev_read;
	os_dev->io_funcs.write = regmap_cdev_write;
	os_dev->io_funcs.devctl = regmap_cdev_ioctl;
	os_dev->io_funcs.close_ocb = regmap_cdev_release;

	snprintf(dev_path, sizeof(dev_path), "/dev/%s", REGMAP_CHRDEV_NAME);

	memset(&os_dev->resmgr_attr, 0, sizeof(os_dev->resmgr_attr));
	os_dev->resmgr_attr.nparts_max = 1;
	os_dev->resmgr_attr.msg_max_size = REGMAP_MAX_MSG_SIZE;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	iofunc_attr_init(&os_dev->attr_base, S_IFCHR | 0666, NULL, 0);

	os_dev->device_id = resmgr_attach(os_dev->dpp, &os_dev->resmgr_attr, dev_path, _FTYPE_ANY, 0,
				&os_dev->connect_funcs, &os_dev->io_funcs, &os_dev->attr_base);
	if (os_dev->device_id < 0) {
		dispatch_destroy(os_dev->dpp);
		(void)osal_pr_err("[%s] resmgr_attach %s error: %d\n", __func__, dev_path, os_dev->device_id);
		return -EACCES;
	}

	memset(&pool_attr, 0, sizeof(pool_attr));
	pool_attr.handle = os_dev->dpp;

	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_alloc = (resmgr_context_t *(*)(dispatch_t *))dispatch_context_alloc;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.block_func = (resmgr_context_t *(*)(resmgr_context_t *))dispatch_block;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.unblock_func = (void (*)(resmgr_context_t *))dispatch_unblock;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.handler_func = (int (*)(resmgr_context_t *))dispatch_handler;
	// coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_free = (void (*)(resmgr_context_t *))dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 10;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;

	/* allocate a thread pool handle */
	if((tpp = thread_pool_create(&pool_attr,
	                             POOL_FLAG_USE_SELF)) == NULL) {
		regmap_err("Unable to initialize thread pool.\n");
		dispatch_destroy(os_dev->dpp);
		return -EFAULT;
	}

	regmap_info("thread pool create success. start...\n");

	/* start the threads, will not return */
	thread_pool_start(tpp);

	regmap_info("thread pool start OK!\n");

	return 0;
}

static int regmap_tee_probe(struct platform_device *pdev)
{
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t main(int32_t argc, char *argv[])
{
	int32_t ret = 0;
	struct platform_device *pdev = NULL;
	struct platform_device *tee_pdev = NULL;

	regmap_info("regmap: main init...\n");

	ret = QNX_priv_enable();
	if (ret) {
		regmap_err("QNX_priv_enable error:%d\n", ret);
		return ret;
	}

	pdev = qnx_drv_register_device("regmap-ipc", "regmap-ipc", regmap_ipc_probe);
	if (pdev == NULL) {
		regmap_err("regmap_ipc_probe error:%d\n", ret);
		return ret;
	}

	tee_pdev = qnx_drv_register_device("tee_regmap_services", "syscon-tee", regmap_tee_probe);
	if (tee_pdev == NULL) {
		regmap_err("regmap_ipc_probe error:%d\n", ret);
		return ret;
	}

	g_regmap_info.regmap_ipc_pdev = pdev;
	g_regmap_info.regmap_tee_pdev = tee_pdev;

	ret = init_regmap_chrdev(&g_regmap_info);
	if (ret) {
		regmap_err("init_regmap_chrdev error:%d\n", ret);
		return ret;
	}

	regmap_info("regmap: main init: OK\n");

	return ret;
}
