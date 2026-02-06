/**
 * @file regmap-ipc-drv.c
 *
 * @NO{S18E15C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#define pr_fmt(fmt) "regmap-ipc: " fmt

#ifdef __QNX__
#include "regmap-ipc_qnx.h"
#endif
#include "internal.h"
#include "regmap-ipc.h"

/**
 * @def PL320_BASE_SIZE
 * Base size of pl320
*/
#define PL320_BASE_SIZE 0x40U

/**
 * @def IPCMxSOURCE
 * @brief Source address of specific mailbox, m: index of mailbox
 */
#define IPCMxSOURCE(m) (PL320_BASE_SIZE * (m) + 0U)
/**
 * @def IPCMxDSET
 * @brief Destination address of specific mailbox, m: index of mailbox
 */
#define IPCMxDSET(m) (PL320_BASE_SIZE * (m) + 0x004U)
/**
 * @def IPCMxMSET
 * @brief Mask set address of specific mailbox, m: index of mailbox
 */
#define IPCMxMSET(m) (PL320_BASE_SIZE * (m) + 0x014U)
/**
 * @def IPCMxSEND
 * @brief Send address of specific mailbox, m: index of mailbox
 */
#define IPCMxSEND(m) (PL320_BASE_SIZE * (m) + 0x020U)
/**
 * @def CHAN_MASK
 * @brief Mask of channel
 */
#define CHAN_MASK(n) (1UL << (n))

/**
 * @def TIMEOUT_CNT
 * @brief Timeout cnt of wait ack
 */
#define TIMEOUT_CNT (300U)

/**
 * @def SHARE_MEM_MCU_MAGIC
 * Magic of mcu init
 */
#define SHARE_MEM_MCU_MAGIC 0xdeadbeef
/**
 * @def SHARE_MEM_ACORE_MAGIC
 * Magic of acore init
 */
#define SHARE_MEM_ACORE_MAGIC 0xbeefdead
/**
 * @def REGMAP_IPC_OPERATION_MASK
 * Mask bit of ipc operation
 */
#define REGMAP_IPC_OPERATION_MASK (0x3U)
/**
 * @def REGMAP_IPC_HOST_DONE_BIT
 * Regmap done bit
 */
#define REGMAP_IPC_HOST_DONE_BIT (0x3U)

static struct regmap_ipc_core_data *g_core_data;
static int32_t g_remote_ok;

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Send irq to destination
 *
 * @param[in] core_data: pointer of regmap ipc core data structure
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t
regmap_send_irq(struct regmap_ipc_core_data *core_data)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel(0x1, core_data->ipc_base + IPCMxSEND(core_data->tx_chn_idx));

	return 0;
}


/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Check wheather parameter is valid
 *
 * @param[in] per_dev_data: pointer of struct regmap_ipc_per_dev_data
 * @param[in] offset: the offset of register to operate
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read g_core_data: core data of regmap
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t
regmap_ipc_check_valid(struct regmap_ipc_per_dev_data *per_dev_data,
		       uint32_t offset)
{
	if (NULL == per_dev_data) {
		osal_pr_err("per dev data is NULL\n");
		return -1;
	}

	if (g_core_data == NULL) {
		osal_pr_err("regmap ipc not init.\n");
		return -1;
	}

	/* Make sure reg is in device's reg range */
	/* Register should be 32bit, so max register is size - 4 */
	if (offset > (per_dev_data->size - 4U)) {
		osal_pr_err("offset %u is bigger than size %u\n",
			offset, per_dev_data->size);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (!IS_ALIGNED(offset, 4U)) {
		osal_pr_err("offset %u not align with 4\n", offset);
		return -1;
	}

	return 0;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Read 64bit value from sram
 *
 * @param[in] addr: address of sram
 *
 * @retval return_value: 64bit value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline uint64_t sram_readq(volatile uint64_t* addr)
{
	volatile uint32_t *addr_low = (volatile uint32_t *)addr;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	volatile uint32_t *addr_high = addr_low + 1;
	uint64_t val64;

	val64 = (uint64_t)(readl(addr_low));
	val64 |= (uint64_t)(readl(addr_high)) << 32;

	return val64;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Write 64bit value to two 32bit value address
 *
 * @param[in] value: 64bit value
 * @param[in] addr: address of sram
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void sram_writeq(uint64_t value, volatile uint64_t *addr)
{
	volatile uint32_t *addr_low = (volatile uint32_t *)addr;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	volatile uint32_t *addr_high = addr_low + 1;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel((uint32_t)value, addr_low);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel((uint32_t)(value >> 32), addr_high);
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Core function of ipc, it will do follow things:
 * 1. get entry from share mem
 * 2. put operation information into entry
 * 3. write active to share mem config area and send irq
 * 4. poll for ack
 * 5. end operation
 *
 * @param[in] context: pointer of device's ipc context
 * @param[in] ops: type of operation, refer to enum regmap_ipc_ops_type
 * @param[in] val: value of write/update_bits
 * @param[out] val: buffer of read
 * @param[in] mask: mask of update_bits
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read g_core_data: core data of regmap
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
regmap_ipc_ops(void *context, enum regmap_ipc_ops_type ops, uint32_t offset,
		uint32_t* val, uint32_t mask)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct regmap_ipc_per_dev_data *per_dev_data = context;
	int32_t ret;
	struct regmap_ipc_core_data *core_data = g_core_data;
	struct regmap_ipc_entry *entry;
	uint32_t cpu_idx;
	osal_spinlock_t *lock;
	uint64_t flags;
#ifdef __linux__
	unsigned long timeout_jiffies;
	unsigned long start_jiffies;
	unsigned long now_jiffies;
#else
	uint32_t timeout_us = (uint32_t)TIMEOUT_CNT * (uint32_t)USEC_PER_MSEC;
#endif
	uint32_t is_timeout = 0U;
	uint32_t addr;
	uint32_t timestamp_idx;
	uint64_t send_count;
	struct regmap_share_mem		*share_mem;
	struct regmap_ipc_request_timestamp *timestamp_ptr;
	uint32_t i;
	uint64_t syscnt_val;
	uint64_t val64;
	uint64_t debug_count;

	ret = regmap_ipc_check_valid(per_dev_data, offset);
	if (ret < 0) {
		osal_pr_err("ipc write check valid failed, ret is %d\n", ret);
		return ret;
	}

	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	migrate_disable();
	/* coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01 */
	cpu_idx = (uint32_t)smp_processor_id();
	/* coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01  */
	lock = per_cpu_ptr(core_data->percpu_lock, cpu_idx);
	osal_spin_lock_irqsave(lock, &flags);

	share_mem = core_data->share_mem;
	entry = &share_mem->entry[cpu_idx];
	if (ops == REGMAP_OPS_WRITE || ops == REGMAP_OPS_UPDATE)
		entry->value = *val;
	if (ops == REGMAP_OPS_UPDATE)
		entry->mask = mask;
	entry->addr = (offset + per_dev_data->addr) | (uint32_t)ops;

	osal_spin_lock(&core_data->lock);

	if (g_remote_ok == 0) {
		osal_pr_info("addr 0x%x sent.\n", entry->addr);
	}

	share_mem->config.active_idx = cpu_idx;

	send_count = sram_readq(&share_mem->config.send_count);
	send_count++;
	sram_writeq(send_count, &share_mem->config.send_count);

	timestamp_idx = (uint32_t)(send_count % (uint64_t)REGMAP_IPC_TIMESTAMP_SIZE);
	timestamp_ptr = &core_data->debug_info->timestamp[timestamp_idx];
	sram_writeq(send_count, &timestamp_ptr->send_count);

	mb();
	regmap_send_irq(core_data);

	syscnt_val = __arch_counter_get_cntpct();
	sram_writeq(syscnt_val, &timestamp_ptr->guest_request_sent);
	syscnt_val = 0;

#ifdef __linux__
	start_jiffies = jiffies;
	timeout_jiffies = start_jiffies + msecs_to_jiffies(TIMEOUT_CNT);
#endif
	while(1) {
		addr = readl(&entry->addr);
		if ((addr & REGMAP_IPC_OPERATION_MASK) == REGMAP_IPC_HOST_DONE_BIT) {
			syscnt_val = __arch_counter_get_cntpct();
			break;
		}

#ifdef __linux__
		/* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01 */
		now_jiffies = jiffies;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
		if (time_after(now_jiffies, timeout_jiffies)) {
			is_timeout = 1U;
			break;
		}
#else
		if (--timeout_us == 0U) {
			is_timeout = 1U;
			break;
		}
#endif
		/* coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01 */
		osal_udelay(1);
	}

	/* might preempt by other process, so should check again */
	if (is_timeout == 1U) {
		addr = readl(&entry->addr);
		if ((addr & REGMAP_IPC_OPERATION_MASK) ==
			REGMAP_IPC_HOST_DONE_BIT) {
			syscnt_val = __arch_counter_get_cntpct();
			is_timeout = 0U;
		}
	}

	sram_writeq(syscnt_val, &timestamp_ptr->guest_receive_done);

	if (is_timeout == 1U) {
		osal_pr_err("ipc timeout, begin dump debug msg:\n");

		val64 = sram_readq(&share_mem->config.send_count);
		osal_pr_err("global send_count: \t\t%llu\n", val64);

		val64 = sram_readq(&share_mem->config.receive_count);
		osal_pr_err("global receive_count: \t%llu\n", val64);

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		debug_count = min((uint64_t)REGMAP_IPC_TIMESTAMP_SIZE, send_count);
		for (i = 1; i <= debug_count; i++) {
			timestamp_ptr = &core_data->debug_info->timestamp[(send_count - debug_count + i) % REGMAP_IPC_TIMESTAMP_SIZE];
			val64 = sram_readq(&timestamp_ptr->send_count);
			osal_pr_err("%llu:\n", val64);

			val64 = sram_readq(&timestamp_ptr->guest_request_sent);
			osal_pr_err("\tguest_request_sent: \t%llu\n", val64);

			val64 = sram_readq(&timestamp_ptr->host_begin_handle);
			osal_pr_err("\thost_begin_handle: \t%llu\n", val64);

			val64 = sram_readq(&timestamp_ptr->host_end_handle);
			osal_pr_err("\thost_end_handle: \t%llu\n", val64);

			val64 = sram_readq(&timestamp_ptr->guest_receive_done);
			osal_pr_err("\tguest_receive_done: \t%llu\n", val64);
		}
		ret = -ETIMEDOUT;
		osal_spin_unlock(&core_data->lock);
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		goto err;
	}

	osal_spin_unlock(&core_data->lock);

	if (entry->mask != 0U) {
		osal_pr_err("ipc host side failed, ret is %u\n", entry->mask);
		ret = -ECOMM;
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (ops == REGMAP_OPS_READ)
		*val = entry->value;
	ret = 0;
err:
	osal_spin_unlock_irqrestore(lock, &flags);
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	migrate_enable();
	if (ret) {
		osal_pr_err("regmap ops[%d] 0x%x, val 0x%x failed, ret is %d\n",
				ops, offset + per_dev_data->addr, *val, ret);
	}

	return ret;
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Write callback function for regmap framework,
 * it calls ipc  function to complete write operation.
 *
 * @param[in] context: pointer of device's ipc context
 * 	      range: (0, ~); default: not 0
 * @param[in] reg: the offset of register
 * 	      range: [0, register length - 4]; default: 0
 * @param[in] val: the value wait to be write into register
 * 	      range: [0, 2^32 - 1]; default: 0
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int regmap_ipc_write(void *context, uint32_t offset, uint32_t val)
{
	return regmap_ipc_ops(context, REGMAP_OPS_WRITE, offset, &val, 0);
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Read callback function for regmap framework,
 * it calls ipc function to complete read operation.
 *
 * @param[in] context: pointer of device's ipc context
 * 	      range: (0, ~); default: not 0
 * @param[in] reg: the offset of register
 * 	      range: [0, register length - 4]; default: 0
 * @param[out] val: the pointer of buf stored read data
 * 	      range: (0, ~); default: not 0
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int
regmap_ipc_read(void *context, unsigned int offset, unsigned int *val)
{
	return regmap_ipc_ops(context, REGMAP_OPS_READ, offset, val, 0);
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Update callback function for regmap framework,
 * it calls ipc function to complete update operation.
 *
 * @param[in] context: pointer of device's ipc context
 * 	      range: (0, ~); default: not 0
 * @param[in] reg: the offset of register
 * 	      range: [0, register length - 4]; default: 0
 * @param[in] mask: the mask of data to update
 * 	      range: [0, 2^32 - 1]; default: 0
 * @param[in] val: the value wait to be update to register
 * 	      range: [0, 2^32 - 1]; default: 0
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t
regmap_ipc_update_bits(void *context, uint32_t offset,
			uint32_t mask, uint32_t val)
{
	return regmap_ipc_ops(context, REGMAP_OPS_UPDATE, offset, &val, mask);
}

static const struct regmap_bus regmap_ipc = {
	.fast_io = (bool)true,
	.reg_write = regmap_ipc_write,
	.reg_read = regmap_ipc_read,
	.reg_update_bits = regmap_ipc_update_bits,
	.val_format_endian_default = REGMAP_ENDIAN_LITTLE,
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	.free_on_exit = false,
};

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Generate ipc context for specific device node and regmap config.
 *
 * @param[in] dev: the pointer of device
 * @param[in] addr: Start addr of reg range
 * @param[in] size: Length of reg range
 *
 * @retval "IS_ERR(retval)": failure
 * @retval "!IS_ERR(retval)": success
 *
 * @data_read g_remote_ok: wheather remote is ok
 * 		g_core_data: core data of regmap
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static struct regmap_ipc_per_dev_data *
regmap_ipc_gen_context(struct device *dev, uint32_t addr, uint32_t size)
{
	struct regmap_ipc_per_dev_data *per_dev_data = NULL;
	struct regmap_ipc_core_data *core_data = g_core_data;

	if (core_data == NULL) {
		osal_pr_err("regmap ipc core data not init\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}

	if (g_remote_ok == 0) {
		osal_pr_err("regmap ipc remote not ok, stop gen context.\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}

	if (dev == NULL) {
		osal_pr_err("regmap ipc generate ctx, dev is NULL\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	per_dev_data = devm_kzalloc(dev, sizeof(*per_dev_data), OSAL_KMALLOC_KERNEL);
	if (per_dev_data == NULL) {
		dev_err(dev, "alloc mem for regmap ipc failed\n");
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOMEM);
	}

	per_dev_data->addr = addr;
	per_dev_data->size = size;

	return per_dev_data;
}

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Generate IPC context for specific device and call __regmap_init to
 *	  init.
 *
 * @param[in] dev: the pointer of device
 * 	      range: (0, ~); default: not 0
 * @param[in] addr: Start addr of reg range
 * 	      range: (0, ~); default: not 0
 * @param[in] size: Length of reg range
 *            range: (0, ~); default: not 0
 * @param[in] config: the config of regmap, generated by ipc framework
 * 	      range: (0, ~); default: not 0
 * @param[in] lock_key: param pass to __regmap_init
 * 	      range: (0, ~); default: not 0
 * @param[in] lock_name: param pass to __regmap_init
 * 	      range: (0, ~); default: not 0
 *
 * @retval "> 0": the pointer of struct regmap_ipc_context
 * @retval <=0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
struct regmap * __regmap_init_ipc(struct device *dev, uint32_t addr, uint32_t size,
		  const struct regmap_config *config,
		  struct lock_class_key *lock_key,
		  const char *lock_name)
{
	struct regmap_ipc_per_dev_data *per_dev_data;
	void *res;

	per_dev_data = regmap_ipc_gen_context(dev, addr, size);

	if (IS_ERR(per_dev_data))
		res = ERR_CAST(per_dev_data);
	else
		res = __regmap_init(dev, &regmap_ipc, per_dev_data, config,
				    lock_key, lock_name);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	return res;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL_GPL(__regmap_init_ipc);

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Generate IPC context for specific device and call __devm_regmap_init
 * 	  to init.
 *
 * @param[in] dev: the pointer of device
 * 	      range: (0, ~); default: not 0
 * @param[in] addr: Start addr of reg range
 * 	      range: (0, ~); default: not 0
 * @param[in] size: Length of reg range
 *            range: (0, ~); default: not 0
 * @param[in] config: the config of regmap, generated by ipc framework
 * 	      range: (0, ~); default: not 0
 * @param[in] lock_key: param pass to __regmap_init
 * 	      range: (0, ~); default: not 0
 * @param[in] lock_name: param pass to __regmap_init
 * 	      range: (0, ~); default: not 0
 *
 * @retval "> 0": the pointer of struct regmap_ipc_context
 * @retval <=0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */

struct regmap *
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
__devm_regmap_init_ipc(struct device *dev, uint32_t addr, uint32_t size,
		       const struct regmap_config *config,
		       struct lock_class_key *lock_key,
		       const char *lock_name)
{
	struct regmap_ipc_per_dev_data *per_dev_data;
	void *res;

	per_dev_data = regmap_ipc_gen_context(dev, addr, size);
	if (IS_ERR(per_dev_data))
		res = ERR_CAST(per_dev_data);
	else
		res = __devm_regmap_init(dev, &regmap_ipc, per_dev_data,
					 config, NULL, NULL);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	return res;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL_GPL(__devm_regmap_init_ipc);

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Init regmap ipc for specific syscon
 *
 * @param[in] dev: the pointer of syscon's device
 * 	      range: (0, ~); default: not 0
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
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
int32_t regmap_syscon_ipc_init(struct device *dev)
{
	(void)dev;

	if (g_remote_ok == 0) {
		dev_info(dev, "remote not ok\n");
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL_GPL(regmap_syscon_ipc_init);

/**
 * @NO{S18E15C01U}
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
static int32_t
regmap_ipc_init_share_mem(struct platform_device *pdev,
			     struct regmap_ipc_core_data *core_data)
{
	uint32_t possible_cpu_num;
	uint32_t need_share_mem;
	uint32_t share_mem_len;
	struct resource share_mem_resource;
	int32_t ret;
	struct device *dev = &pdev->dev;
	struct device_node *np = dev->of_node;

	possible_cpu_num = num_possible_cpus();

	need_share_mem = (uint32_t)(sizeof(struct regmap_ipc_config) +
		possible_cpu_num * sizeof(struct regmap_ipc_entry) + sizeof(struct regmap_share_mem_debug_info));

	ret = of_address_to_resource(np, 1, &share_mem_resource);
	if (ret < 0) {
		dev_warn(&pdev->dev,
				"get share mem resource fail, ret is %d\n",
				ret);
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		goto err;
	}

	share_mem_len = (uint32_t)(share_mem_resource.end -
				   share_mem_resource.start + 1U);
	if (need_share_mem > share_mem_len) {
		dev_warn(&pdev->dev,
				"share mem need 0x%x, but onlyhave 0x%x\n",
				need_share_mem, share_mem_len);
		// coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		goto err;
	} else {
		core_data->share_mem->config.entry_num =
						possible_cpu_num;
		core_data->share_mem->config.magic =
						SHARE_MEM_ACORE_MAGIC;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		core_data->debug_info = (void*)core_data->share_mem + share_mem_len
					- sizeof(struct regmap_share_mem_debug_info);
	}

err:
	return ret;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Init regmap ipc hardware reg for specific syscon
 *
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
static void
regmap_ipc_init_ipc(struct regmap_ipc_core_data *core_data)
{
	void __iomem *ipc_base = core_data->ipc_base;
	uint32_t tx_chn_idx = core_data->tx_chn_idx;
	uint32_t rx_chn_idx = core_data->rx_chn_idx;
	uint32_t offset = IPCMxSOURCE(tx_chn_idx);
	uint32_t tx_mask_val = (uint32_t)CHAN_MASK(tx_chn_idx);
	uint32_t rx_mask_val = (uint32_t)CHAN_MASK(rx_chn_idx);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel_relaxed(0, ipc_base + offset);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel_relaxed(tx_mask_val, ipc_base + offset);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel_relaxed(rx_mask_val, ipc_base + IPCMxDSET(tx_chn_idx));
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	writel_relaxed(tx_mask_val | rx_mask_val, ipc_base + IPCMxMSET(tx_chn_idx));
}

/**
 * @NO{S18E15C01U}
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t
regmap_ipc_get_info_from_node(struct device *dev,
			     struct regmap_ipc_core_data *core_data)
{
	int32_t ret;
	struct device_node *np = dev->of_node;
	void __iomem *ipc_base;
	struct regmap_share_mem	*share_mem;

	ret = of_property_read_u32_index(np, "channel", 0,
					 &core_data->tx_chn_idx);
	if (ret) {
		dev_err(dev,
			"Failed to read tx channel values from device tree\n");
		return -EINVAL;
	}
	ret = of_property_read_u32_index(np, "channel", 1,
					 &core_data->rx_chn_idx);
	if (ret) {
		dev_err(dev,
			"Failed to read rx channel values from device tree\n");
		return -EINVAL;
	}

	ipc_base = of_iomap(np, 0);
	if (ipc_base == NULL) {
		dev_err(dev, "unable map register\n");
		return -EINVAL;
	}
	core_data->ipc_base = ipc_base;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	share_mem = (struct regmap_share_mem *)of_iomap(np, 1);
	if (share_mem == NULL) {
		dev_err(dev, "unable get share mem\n");
		return -EINVAL;
	}
	core_data->share_mem = share_mem;

	return 0;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Init ipc resource of regmap
 *
 * @param[in] pdev: the pointer of struct platform_device
 * @param[in] core_data: Core data of regmap
 *
 * @retval "= 0": success
 * @retval "< 0": failure
 *
 * @data_read None
 * @data_updated g_remote_ok: wheather remote is ok
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t
regmap_ipc_init_ipc_resource(struct platform_device *pdev,
			     struct regmap_ipc_core_data *core_data)
{
	struct device *dev = &pdev->dev;
	int32_t ret;
	struct regmap_share_mem	*share_mem;

	ret = regmap_ipc_get_info_from_node(dev, core_data);
	if (ret < 0) {
		dev_err(dev, "get channel idx failed, ret is %d\n", ret);
		return ret;
	}

	share_mem = core_data->share_mem;
	// coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(dev, "share_mem->config.magic:0x%x\n", share_mem->config.magic);

#ifdef __QNX__
	/* For regmap restart */
	if (share_mem->config.magic == SHARE_MEM_ACORE_MAGIC) {
		share_mem->config.magic = SHARE_MEM_MCU_MAGIC;
	}
#endif

	if (share_mem->config.magic != SHARE_MEM_MCU_MAGIC) {
		dev_warn(&pdev->dev, "host is not ready\n");
		g_remote_ok = 0;
	} else {
		ret = regmap_ipc_init_share_mem(pdev, core_data);
		if (ret < 0) {
			dev_err(dev, "init share mem failed, ret is %d\n", ret);
			return ret;
		}
		regmap_ipc_init_ipc(core_data);
		g_remote_ok = 1;
	}

	return ret;
}

/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Probe function for regmap ipc
 * It will init regmap based on device tree and
 * malloc memory for necceary struct.
 *
 * @param[in] pdev: The platform device to init
 * @param[out] pdev: The platform device to init
 *
 * @retval = 0: success
 * @retval <0: failure
 *
 * @data_read g_core_data: Core data of regmap
 * @data_updated g_core_data: Core data of regmap
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
#ifdef __linux__
static int regmap_ipc_probe(struct platform_device *pdev)
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int regmap_ipc_probe(struct platform_device *pdev)
#endif
{
	struct device *dev = &pdev->dev;
	int32_t ret;
	struct regmap_ipc_core_data *core_data;
	uint32_t cpu_id;
	osal_spinlock_t *lock;

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	core_data = devm_kzalloc(dev, sizeof(*core_data), OSAL_KMALLOC_KERNEL);
	if (NULL == core_data) {
		dev_err(dev, "Alloc memory failed!\n");
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	core_data->percpu_lock = devm_alloc_percpu(dev, osal_spinlock_t);
	if (core_data->percpu_lock == NULL) {
		dev_err(dev, "alloc per cpu lock failed\n");
		devm_kfree(dev, core_data);
		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for_each_possible_cpu(cpu_id) {
		/* coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01 */
		lock = per_cpu_ptr(core_data->percpu_lock, cpu_id);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		osal_spin_init(lock);
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&core_data->lock);
	dev_set_drvdata(dev, core_data);
	platform_set_drvdata(pdev, core_data);
	core_data->pdev = pdev;

	ret = regmap_ipc_init_ipc_resource(pdev, core_data);
	if (ret < 0) {
		dev_err(dev, "init ipc resource failed, ret is %d\n", ret);
		devm_kfree(dev, core_data);
		return ret;
	}
	g_core_data = core_data;

	dev_info(dev, "init OK\n");

	return 0;
}

#ifdef __linux__
/**
 * @NO{S18E15C01U}
 * @ASIL{B}
 * @brief Remove function for regmap ipc. It reset magic of share mem.
 *
 * @param[in] pdev: The platform device to remove
 *
 * @retval 0: success
 *
 * @data_read g_remote_ok: wheather remote is ok
 * @data_updated g_remote_ok: wheather remote is ok
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int regmap_ipc_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct regmap_ipc_core_data *core_data = platform_get_drvdata(pdev);

	if (g_remote_ok == 1) {
		if (core_data != NULL && core_data->share_mem != NULL) {
			core_data->share_mem->config.magic =
							SHARE_MEM_MCU_MAGIC;
		}
		g_remote_ok = 0;
	}

	return 0;
}

static int regmap_ipc_suspend(struct device *dev)
{
	struct regmap_ipc_core_data *core_data = g_core_data;

	dev_info(dev, "suspend begin\n");

	osal_spin_lock(&core_data->lock);
	g_remote_ok = 0;
	osal_spin_unlock(&core_data->lock);

	return 0;
}


static int regmap_ipc_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct regmap_ipc_core_data *core_data = dev_get_drvdata(dev);
	int32_t ret;

	dev_info(dev, "resume begin\n");

	ret = regmap_ipc_init_share_mem(core_data->pdev, core_data);
	if (ret < 0) {
		dev_err(dev, "init share mem failed, ret is %d\n", ret);
		return ret;
	}
	regmap_ipc_init_ipc(core_data);
	g_remote_ok = 1;

	return 0;
}


//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
_DEFINE_DEV_PM_OPS(regmap_ipc_pm, regmap_ipc_suspend, regmap_ipc_resume,
			NULL, NULL, NULL);

static const struct of_device_id regmap_ipc_of_match[] = {
	{
	 .compatible = "regmap-ipc",
	 .data = NULL,
	 },
	{}, /* PRQA S 1041 */
};

static struct platform_driver regmap_ipc_driver = {
	.probe = regmap_ipc_probe,
	.remove = regmap_ipc_remove,
	.driver = {
		.name = "regmap-ipc",
		.of_match_table = regmap_ipc_of_match,
		.pm = &regmap_ipc_pm,
	},
};

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Init function for regmap ipc
 * It will register regmap-ipc driver into kernel module platform.
 *
 * @retval return_value: description
 *
 * @data_read regmap_ipc_driver: platform_driver of regmap ipc
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int __init regmap_ipc_init(void)
{
	return platform_driver_register(&regmap_ipc_driver);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
arch_initcall(regmap_ipc_init);

/**
 * @NO{S18E15C01I}
 * @ASIL{B}
 * @brief Remove function for regmap ipc.
 * It will remove regmap ipc driver from kernel module platform.
 *
 *
 * @data_read regmap_ipc_driver: platform_driver of regmap ipc
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit regmap_ipc_exit(void)
{
	platform_driver_unregister(&regmap_ipc_driver);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_exit(regmap_ipc_exit);

MODULE_AUTHOR("Zhipeng.Shi <zhipeng.shi@horizon.cc>");
MODULE_DESCRIPTION("Regmap IPC Driver");
MODULE_LICENSE("GPL v2");
#endif
