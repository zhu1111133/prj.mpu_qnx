/*
 *			 COPYRIGHT NOTICE
 *		 Copyright 2020 Horizon Robotics, Inc.
 *			 All rights reserved.
 */
#ifdef __linux__
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/err.h>
#include <linux/platform_device.h>
#include <linux/dma-mapping.h>
#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/remoteproc.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/of_platform.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/slab.h>
#include <linux/cpu.h>
#include <linux/delay.h>
#include <linux/list.h>
#include <linux/genalloc.h>
#include <linux/pfn.h>
#include <linux/idr.h>
#include <linux/completion.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/time.h>
#include <linux/time64.h>
#include <linux/timekeeping.h>
#include <linux/io.h>
// #include <linux/rpmsg/hobot_rpmsg.h>
#include "remoteproc_internal.h"
#include <linux/hwspinlock.h>
#include <linux/kthread.h>
#include <linux/sched/signal.h>
#include <linux/debugfs.h>
#include <linux/uaccess.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include "hobot_mcu_remoteproc.h"
#define MCU_LOG_PROC_NAME "mcu_log"
#if !defined __read_mostly
#define __read_mostly
#endif
#endif

#ifdef __QNX__
#include <osal.h>
#include <rpmsg/idr.h>
// #include <hobot_rpmsg.h>
#include <hobot_remoteproc_compat_qnx.h>
#include <regmap.h>
#include <remoteproc/remoteproc.h>
#include <remoteproc/remoteproc_internal.h>
#endif


#define IPI_REASON_LOG (0x20u)

#define MCU_VERSION_BASE_ADDRESS (0xA0000000U)
#define SBL_VERSION_OFFSET       (0x300U)
#define MCU_VERSION_OFFSET       (0x400U)
#define SBL_VERSION_ADDRESS 	 (MCU_VERSION_BASE_ADDRESS + SBL_VERSION_OFFSET)
#define SBL_VERSION_LENGTH       (0x60)
#define MCU_VERSION_ADDRESS 	 (MCU_VERSION_BASE_ADDRESS + MCU_VERSION_OFFSET)
#define MCU_VERSION_LENGTH       (0x60)

#define MCU_REMOTEPROC_INT_RANGE	(0x30)
#define REGISTER_SIZE	(0x4u)


// #define RSC_CARVEOUT   0u
// #define RSC_DEVMEM  1u
// #define RSC_TRACE   2u
// #define RSC_VDEV  3u
// #define RSC_RPROC_MEM   4u
// #define RSC_FW_CHKSUM   5u
// #define RSC_VERSION 	6u
// #define RSC_LAST   7u
#if (defined CONFIG_ARCH_HOBOT_SOC_SIGIP) || (defined CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define FIX_MCUVERSION_SSW_ADDR			(0x0C804000)
#define FIX_TASK_COUNTER_AU32_ADDR		(0x0C804004)
#define FIX_LOADS_AU32_ADDR				(0x0C804008) /* !! cpuloads type uint8 here */
#define MCU_SRAM_START_ADDR				(0x0C800000)
#define MCU_SRAM_END_ADDR				(0x0CDFFFFF)
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define FIX_MCUVERSION_SSW_ADDR			(0x40004000)
#define FIX_TASK_COUNTER_AU32_ADDR		(0x40004004)
#define FIX_LOADS_AU32_ADDR				(0x40004008) /* !! cpuloads type uint8 here */
#define MCU_SRAM_START_ADDR				(0x40000000)
#define MCU_SRAM_END_ADDR				(0x405FFFFF)
#endif
#define NUM_TABLE_ENTRIES           	(6)
#define REMOTEPROC_MCU_CORE_NUM			(3)
#define FIX_MCUVERSION_SSW_SIZE			(32)
#define FIX_TASK_COUNTER_AU32_SIZE		(120)
#define FIX_LOADS_AU32_SIZE				(REMOTEPROC_MCU_CORE_NUM * 2)
#define MEM_NODE_SIZE					(0x4)
#define CHAR_BUFFER_SIZE				(500)
/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
static struct remote_resource_table resources ;
// static void __iomem *mcu_setting_va;
// static void __iomem *mcu_debug_va;

struct log_readindex_addr_pid {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	int32_t pid;
	uint32_t read_index;
};
#define MAX_R_INDEX_NUM 16

struct rproc_ipc_ops {
	int (*interrupt_judge)(void *ipc_int_va);
	void (*trigger_interrupt)(void *ipc_int_va);
	void (*clear_interrupt)(void *ipc_int_va);
	void (*start_remoteproc)(void *ipc_int_va);
	// void (*test_start_remoteproc)(void *ipc_int_va);
	void (*reset_remoteproc)(void *ipc_int_va);
	void (*release_remoteproc)(void *ipc_int_va);
	// void (*test_release_remoteproc)(void *ipc_int_va);
	// void (*pre_load_remoteproc)(void *ipc_int_va);
	// void (*test_pre_load_remoteproc)(void *ipc_int_va);
	// void (*pre_stop_remoteproc)(void *ipc_int_va);
};

#ifdef __QNX__
struct mcu_miscs {
	uint32_t loads[REMOTEPROC_MCU_CORE_NUM];
	uint32_t max_loads[REMOTEPROC_MCU_CORE_NUM];
	uint32_t task_counter_a32u[FIX_TASK_COUNTER_AU32_SIZE/4];
	uint32_t mem_addr_before;
	char mcu_version[200];
	void __iomem *io_mem_task_counter_a32u;
	void __iomem *io_mem_cores_counter;
	void __iomem *io_mem_loads[REMOTEPROC_MCU_CORE_NUM];
	void __iomem *io_mem_maxloads[REMOTEPROC_MCU_CORE_NUM];
	void __iomem *io_mem_mcu_version;
	void __iomem *io_mem_mem;
};
#else
struct mcu_miscs {
	uint32_t loads[REMOTEPROC_MCU_CORE_NUM];
	uint32_t max_loads[REMOTEPROC_MCU_CORE_NUM];
	void __iomem *io_mem_loads[REMOTEPROC_MCU_CORE_NUM];
	void __iomem *io_mem_maxloads[REMOTEPROC_MCU_CORE_NUM];
	void __iomem *io_mem_mcu_version;
};

enum mcu_trace_fun{
	MCU_FUN_ALIVE = 0,
	MCU_FUN_TASKCOUNTER,
	MCU_FUN_CPULOADS,
	MCU_FUN_MAX
};
#endif

/**
 * struct hobot_rproc_pdata - hobot remote processor instance state
 * @rproc: rproc handle
 * @fw_ops: local firmware operations
 * @default_fw_ops: default rproc firmware operations
 * @mem_pools: list of gen_pool for firmware mmio_sram memory and their
 *             power domain IDs
 * @mems: list of rproc_mem_entries for firmware
 * @vring0: IRQ number used for vring0, just trigger rvq interrupt
 * @ipi_dest_mask: IPI destination mask for the IPI channel
 * @device_index: identify mcu remoteproc instance
 * @ipc_int_pa: ipc interrupt register base physical address
 * @ipc_int_va: ipc interrupt register base virtual address
 * @work_queue: interrupt bottom half singlethread workqueue
 * @work: interrupt bottom half work
 * @notify_complete: synchronization method between interrupt top & bottom half
 * @should_stop: work stop identification
 * @statistics: debug statistics
 * @top_entry: proc filesystem top entry
 * @info_entry: proc filesystem info entry
 * @statistics_entry: proc filesystem statistics entry
 * @fix_map_mode: whether use fix map mode
 * @ipc_ops: ipc memory operations
 */
struct hobot_rproc_pdata {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc *rproc;
//	struct rproc_fw_ops fw_ops;
//	const struct rproc_fw_ops *default_fw_ops;
	int device_index;
	void __iomem *ipc_int_va;
	void __iomem *log_addr_va;
	u32 log_size;
	void __iomem *log_write_index_reg_va;
	void __iomem *log_read_index_reg_va;
	void __iomem *command_addr_va;
	u32 command_size;
	void __iomem *command_write_index_reg_va;
	void __iomem *ipi_reason_from_a_va;
	void __iomem *ipi_reason_to_a_va;
	void __iomem *mem_reserved[4];
	u32 mem_reserved_size[4];
	struct mutex log_read_mutex;
	struct hwspinlock *shm_log_lock;
#ifdef __linux__
	spinlock_t r_index_lock;
#else
	osal_spinlock_t r_index_lock;
#endif

	struct log_readindex_addr_pid r_index_array[MAX_R_INDEX_NUM];
	uint32_t shm_log_lock_id;
	struct workqueue_struct *work_queue;
	struct work_struct work;
	struct completion log_complete;
	struct proc_dir_entry *top_entry;
	struct proc_dir_entry *info_entry;
	int fix_map_mode;
	struct rproc_ipc_ops ipc_ops;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct mcu_miscs mcu_miscs;
	struct regmap *map;
#ifdef __linux__
	struct regmap *mcu_fun_flag_map;
#endif
	int32_t map_count;
};

#ifdef __linux__
static struct proc_dir_entry *mcu_log_proc_file;
#endif

/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
static bool autoboot __read_mostly;
// static void __iomem *ipc_int_va_global;
// static void __iomem *ipi_reason_from_a_va_global;
// static void __iomem *ipi_reason_to_a_va_global;

#define MCU_TIMEOUT_SECONDS   10
/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02*/
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02*/
void mcu_trigger_interrupt(void *ipc_int_va)
{
}
/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02*/
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02*/
void mcu_clear_interrupt(void *ipc_int_va)
{
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int hobot_mcu_rproc_start(struct rproc *rproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_rproc_pdata *pdata = rproc->priv;

	pdata->ipc_ops.start_remoteproc(pdata->ipc_int_va);

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int hobot_mcu_rproc_stop(struct rproc *rproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_rproc_pdata *pdata = rproc->priv;

	pdata->ipc_ops.release_remoteproc(pdata->ipc_int_va);

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static void hobot_mcu_rproc_reset(struct rproc *rproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_rproc_pdata *pdata = rproc->priv;

	pdata->ipc_ops.reset_remoteproc(pdata->ipc_int_va);

}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static void hobot_mcu_rproc_kick(struct rproc *rproc, int vqid)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_rproc_pdata *pdata = rproc->priv;

	wmb();
	pdata->ipc_ops.trigger_interrupt(pdata->ipc_int_va);
}

#ifdef __linux__

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static void *hobot_mcu_rproc_da_to_va(struct rproc *rproc, u64 da, size_t len, bool *is_iomem)
{
	struct rproc_mem_entry *mem = NULL;
	void *va = NULL;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	list_for_each_entry(mem, &rproc->mappings, node) {
		u64 mem_da = (u64)mem->da;
		size_t offset = 0;
		if (da >= mem_da) {
			offset = (size_t)(da - mem_da);
		} else {
    		continue;
		}

		if (offset + len > mem->len)
			continue;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		va = mem->va + offset;
		break;
	}

	return va;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int hobot_mcu_rproc_pre_load(struct rproc *rproc)
{
	struct rproc_mem_entry *mem = NULL;

	// mcu boot sequence
	// pdata->ipc_ops.pre_load_remoteproc(pdata->ipc_int_va);

	// clear sram
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	list_for_each_entry(mem, &rproc->mappings, node)
		memset_io(mem->va, 0, mem->len);

	return 0;
}
#endif

static int hobot_debug(struct device *dev, struct device_attribute *attr,
			  const char *buf)
{

	return 0;
}

// static void hobot_mcu_setting(struct device *dev, struct device_attribute *attr,
// 			  const char *buf)
// {
// 	uint32_t value;
// 	uint32_t *p=(uint32_t *)buf;/*PRQA S 3305, 0497, 0311*/

// 	value=*(p);

// 	if(!mcu_setting_va){
// 		dev_err(dev, "mcu_setting_va NULL\n");
// 		return;
// 	}

// 	writel(value, mcu_setting_va);
// }

static void *log_memcpy(void *dest, const void *src, uint32_t num)
{
	char *pdest;
	char *psrc;

	if((dest == NULL) || (src == NULL)){
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	pdest = (char *)dest;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	psrc = (char *)src;
	while (num--) {
		*pdest = *psrc;
		pdest++;
		psrc++;
	}
	return (void *)dest;
}

/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static void get_read_index_by_pid(struct hobot_rproc_pdata *pdata, int32_t pid, uint32_t *r_i)
{
	uint32_t i;
	/*coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01*/
	bool read_index_got = (bool)false;
	struct log_readindex_addr_pid *r_index_p;
	r_index_p = pdata->r_index_array;

	/* if read index is found, return */
	for (i = 0; i < (uint32_t)MAX_R_INDEX_NUM; i++) {
		if (r_index_p[i].pid == pid) {
			*r_i = r_index_p[i].read_index;
			/*coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01*/
			read_index_got = (bool)true;
			break;
		}
	}

	if (read_index_got == false) {
		/* if read index is not found, find a space in the array to
		* assign a read index to the pid
		*/
#ifdef __linux__
		spin_lock(&(pdata->r_index_lock));
#else
		osal_spin_lock(&(pdata->r_index_lock));
#endif
		for (i = 0; i < (uint32_t)MAX_R_INDEX_NUM; i++) {
			if (r_index_p[i].pid == 0) {
				r_index_p[i].pid = pid;
				*r_i = r_index_p[i].read_index;
				/*coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01*/
				read_index_got = (bool)true;
				break;
			}
		}
#ifdef __linux__
		spin_unlock(&(pdata->r_index_lock));
#else
		osal_spin_unlock(&(pdata->r_index_lock));
#endif
	}
	/*coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01*/
	if (read_index_got == (bool)false) {
		/* The index array is full */
		*r_i = r_index_p[MAX_R_INDEX_NUM - 1].read_index;
	}
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static void set_read_index_by_pid(struct hobot_rproc_pdata *pdata, int32_t pid, uint32_t r_i)
{
	uint32_t i;
	struct log_readindex_addr_pid *r_index_p;
	r_index_p=pdata->r_index_array;

	for(i = 0; i < (uint32_t)MAX_R_INDEX_NUM; i++) {
		if(r_index_p[i].pid == pid){
			r_index_p[i].read_index = r_i;
			break;
		}
	}
	if(i == (uint32_t)MAX_R_INDEX_NUM) {
		r_index_p[MAX_R_INDEX_NUM - 1].read_index = r_i;
	}
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static void clr_read_index_by_pid(struct hobot_rproc_pdata *pdata, int32_t pid)
{
	uint32_t i;
	struct log_readindex_addr_pid *r_index_p;
	r_index_p = pdata->r_index_array;

	for(i = 0; i < (uint32_t)MAX_R_INDEX_NUM; i++){
		if (r_index_p[i].pid == pid) {
			r_index_p[i].pid = 0;
			r_index_p[i].read_index = 0;
			break;
		}
	}
}

#ifdef __linux__
static void hobot_mcu_log_seq_write(struct seq_file *m, uint8_t *p, uint32_t need_read)
{
	uint32_t i;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
  	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
 	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!m || !p || need_read == 0) {
		return;
	}

	for (i = 0; i < need_read; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		seq_putc(m, *(p + i));
	}
}

/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
static int hobot_log_show(struct seq_file *m, void *v)
{
	uint32_t write_index = 0;
	uint32_t read_index = 0;
	uint32_t pos;
	uint8_t *p;
	uint32_t need_read;
	void __iomem* log_write_index_reg_va;
	void __iomem* log_addr_va;
	uint32_t log_size;
	int32_t ret;
 	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)m->private;

	log_write_index_reg_va = pdata->log_write_index_reg_va;
	log_addr_va = pdata->log_addr_va;
	log_size = pdata->log_size;

	write_index = readl(log_write_index_reg_va);
	get_read_index_by_pid(pdata, current->pid, &read_index);

	current->flags |= (uint32_t)PF_NOFREEZE;

	/* wait for mcu to write log */
	while (write_index == read_index) {
		if (signal_pending(current)) {
			clr_read_index_by_pid(pdata,current->pid);
			return -EINTR;
		}
		msleep(10);
		write_index = readl(log_write_index_reg_va);
	}

	ret = mutex_lock_interruptible(&(pdata->log_read_mutex));
	if (ret) {
		clr_read_index_by_pid(pdata,current->pid);
		return -EINVAL;
	}

	write_index = readl(log_write_index_reg_va);

	if (write_index < log_size) {
		if (read_index > write_index) {
			read_index = 0;
		}
		need_read = write_index - read_index;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		p = (uint8_t *)(log_addr_va + read_index);
		hobot_mcu_log_seq_write(m, p, need_read);
	} else {
		if ((write_index - read_index) < log_size) {
			if ((write_index / log_size) == (read_index / log_size)) {
				pos = (read_index) % log_size;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				p = (uint8_t *)(log_addr_va + pos);
				need_read = write_index - read_index;
				hobot_mcu_log_seq_write(m, p, need_read);
			} else {
				pos = (read_index) % log_size;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				p = (uint8_t *)(log_addr_va + pos);

				need_read = log_size - (read_index % log_size);
				hobot_mcu_log_seq_write(m, p, need_read);
				//coverity[copy_paste_error:SUPPRESS]
				need_read = write_index % log_size;
				if (need_read != 0U) {
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					p = (uint8_t *)(log_addr_va);
					hobot_mcu_log_seq_write(m, p, need_read);
				}
			}
		} else {
			pos = (write_index) % log_size;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			p = (uint8_t *)(log_addr_va + pos);
			need_read = log_size - (write_index % log_size);
			hobot_mcu_log_seq_write(m, p, need_read);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			need_read = write_index % log_size;
			if (need_read != 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				p = (uint8_t *)(log_addr_va);
				hobot_mcu_log_seq_write(m, p, need_read);
			}
		}
	}

	mutex_unlock(&(pdata->log_read_mutex));

	set_read_index_by_pid(pdata, current->pid, write_index);

	if (signal_pending(current)) {
		clr_read_index_by_pid(pdata, current->pid);
	}

	return 0;
}
#endif

#ifdef __QNX__
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
static int hobot_log_show(struct device *dev, struct device_attribute *attr,
			  char *buf)
{
	uint32_t write_index = 0;
	uint32_t read_index = 0;
	uint32_t pos;
	uint8_t *p;
	uint32_t len = 0;
	uint32_t need_read;
	void __iomem* log_write_index_reg_va;
	void __iomem* log_addr_va;
	uint32_t log_size;
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = rproc->priv;
	char *buftmp;

	log_write_index_reg_va = pdata->log_write_index_reg_va;
	log_addr_va = pdata->log_addr_va;
	log_size = pdata->log_size;

	write_index = readl(log_write_index_reg_va);
	get_read_index_by_pid(pdata, current->pid, &read_index);
	/* wait for mcu to write log */
	if (write_index == read_index) {
		return 0;
	}

	ret = pthread_mutex_lock((pthread_mutex_t *)&(pdata->log_read_mutex));
	if (ret) {
		clr_read_index_by_pid(pdata,current->pid);
		return -EINVAL;
	}

	write_index = readl(log_write_index_reg_va);

	if (write_index < log_size) {
		if (read_index > write_index) {
			read_index = 0;
		}
		need_read = write_index - read_index;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		p = (uint8_t *)(log_addr_va + read_index);
		log_memcpy(buf, p, need_read);
		len += need_read;
	} else {
		if ((write_index - read_index) < log_size) {
			if ((write_index / log_size) == (read_index / log_size)) {
				pos = (read_index) % log_size;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				p = (uint8_t *)(log_addr_va + pos);
				need_read = write_index - read_index;
				len += need_read;
				log_memcpy(buf, p, need_read);
			} else {
				pos = (read_index) % log_size;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				p = (uint8_t *)(log_addr_va + pos);

				need_read = log_size - (read_index % log_size);
				len += need_read;
				log_memcpy(buf, p, need_read);
				buftmp = buf;
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				buftmp = buftmp + need_read;
				need_read = write_index % log_size;
				if (need_read != 0U) {
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
					p = (uint8_t *)(log_addr_va);
					log_memcpy(buftmp, p, need_read);
					len += need_read;
				}
			}
		} else {
			pos = (write_index) % log_size;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			p = (uint8_t *)(log_addr_va + pos);
			need_read = log_size - (write_index % log_size);
			len += need_read;
			log_memcpy(buf, p, need_read);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			buf = buf + need_read;
			need_read = write_index % log_size;
			if (need_read != 0U) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				p = (uint8_t *)(log_addr_va);
				log_memcpy(buf, p, need_read);
				len += need_read;
			}
		}
	}

	osal_mutex_unlock((osal_mutex_t *)&(pdata->log_read_mutex));

	set_read_index_by_pid(pdata, current->pid, write_index);

	if (signal_pending(current)) {
		clr_read_index_by_pid(pdata, current->pid);
	}

	if (len > log_size) {
		len = log_size;
	}
	return (int)len;
}

static void mcu_rproc_sbl_version_qnx(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	struct rproc_mcu_version *sbl_version = NULL;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	sbl_version = mmap_device_memory(NULL, SBL_VERSION_LENGTH, PROT_READ | PROT_NOCACHE, 0, SBL_VERSION_ADDRESS);

	if (sbl_version != NULL) {
		strncpy(rproc->sbl_version.version, sbl_version->version, MCU_VERSION_LEN - 1);
		rproc->sbl_version.version[MCU_VERSION_LEN - 1] = '\0';
		strncpy(rproc->sbl_version.build_time, sbl_version->build_time, MCU_VERSION_LEN - 1);
		rproc->sbl_version.build_time[MCU_VERSION_LEN - 1] = '\0';
		strncpy(rproc->sbl_version.commoit_info, sbl_version->commoit_info, MCU_VERSION_LEN - 1);
		rproc->sbl_version.commoit_info[MCU_VERSION_LEN - 1] = '\0';

		printf("sbl version = %s\nsbl build_time = %s\n",
			rproc->sbl_version.version,
			rproc->sbl_version.build_time);

		munmap_device_memory(sbl_version, SBL_VERSION_LENGTH);
	}
}

static void mcu_rproc_mcu_version_qnx(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	struct rproc_mcu_version *mcu_version = NULL;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	mcu_version = mmap_device_memory(NULL, MCU_VERSION_LENGTH, PROT_READ | PROT_NOCACHE, 0, MCU_VERSION_ADDRESS);

	if (mcu_version != NULL) {
		strncpy(rproc->mcu_version.version, mcu_version->version, MCU_VERSION_LEN - 1);
		rproc->mcu_version.version[MCU_VERSION_LEN - 1] = '\0';
		strncpy(rproc->mcu_version.build_time, mcu_version->build_time, MCU_VERSION_LEN - 1);
		rproc->mcu_version.build_time[MCU_VERSION_LEN - 1] = '\0';
		strncpy(rproc->mcu_version.commoit_info, mcu_version->commoit_info, MCU_VERSION_LEN - 1);
		rproc->mcu_version.commoit_info[MCU_VERSION_LEN - 1] = '\0';

		printf("mcu version = %s\nmcu build_time = %s\n",
			rproc->mcu_version.version,
			rproc->mcu_version.build_time);

		munmap_device_memory(mcu_version, MCU_VERSION_LENGTH);
	}

}

#endif

static int hobot_shell_store(struct device *dev, struct device_attribute *attr,
			  const char *buf, size_t count)
{
	void __iomem* command_write_index_reg_va;
	void __iomem* command_addr_va;
	uint32_t command_size;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = rproc->priv;
	uint32_t cur_command_write_index;
	uint32_t tmp;

	command_write_index_reg_va = pdata->command_write_index_reg_va;
	command_addr_va = pdata->command_addr_va;
	command_size = pdata->command_size;

	cur_command_write_index = readl(command_write_index_reg_va);

	if (cur_command_write_index + count > command_size)
	{
		tmp = command_size - cur_command_write_index;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		log_memcpy(command_addr_va + cur_command_write_index, buf, tmp);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		log_memcpy(command_addr_va, buf + tmp, (uint32_t)(count - tmp));
		writel((uint32_t)(count - tmp), command_write_index_reg_va);
	} else {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		log_memcpy(command_addr_va + cur_command_write_index, buf, (uint32_t)count);
		writel((uint32_t)(cur_command_write_index + count), command_write_index_reg_va);
	}
	return (int)count;
}

#ifdef __linux__
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
static int32_t mcu_miscs_fix_size_ioremap(struct hobot_rproc_pdata* pdata) {
	int ret = 0;
	// struct mcu_miscs* mcu_miscs = &pdata->mcu_miscs;

	/* Get MCU_VERSION physical address */
	pdata->mcu_miscs.io_mem_mcu_version
	 = ioremap(FIX_MCUVERSION_SSW_ADDR, FIX_MCUVERSION_SSW_SIZE);
	if (NULL == pdata->mcu_miscs.io_mem_mcu_version ) {
		pr_err("ioremap fix mcu_version addr failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_fix_version;
	}

	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto exit;

err_fix_version:
	iounmap(pdata->mcu_miscs.io_mem_mcu_version);
	ret = -EINVAL;
exit:
	return ret;
}

static int32_t mcu_miscs_init(struct hobot_rproc_pdata* pdata) {
	return mcu_miscs_fix_size_ioremap(pdata);
}

/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01*/
static void mcu_miscs_deinit(struct hobot_rproc_pdata* pdata) {
	iounmap(pdata->mcu_miscs.io_mem_mcu_version);
}

/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
static struct rproc_ops hobot_mcu_rproc_ops = {
	.start = hobot_mcu_rproc_start,
	.stop = hobot_mcu_rproc_stop,
	.reset = hobot_mcu_rproc_reset,
	.kick = hobot_mcu_rproc_kick,
	.da_to_va = hobot_mcu_rproc_da_to_va,
//	.prepare = hobot_mcu_rproc_pre_load,
	.pre_load = hobot_mcu_rproc_pre_load,
	.log = NULL,
	.shell = hobot_shell_store,
	.timesync = NULL,
	.debug = hobot_debug,
	.live = NULL,
	.load = rproc_elf_load_segments,
	.parse_fw = rproc_elf_load_rsc_table,
	.find_loaded_rsc_table = rproc_elf_find_loaded_rsc_table,
	.sanity_check = rproc_elf_sanity_check,
	// .get_chksum = rproc_elf_get_chksum,
	.get_boot_addr = rproc_elf_get_boot_addr,
};
#endif

#ifdef __QNX__
static int32_t update_mcu_alive(struct hobot_rproc_pdata *pdata,
	uint32_t cores_counter[REMOTEPROC_MCU_CORE_NUM])
{
	int32_t ret = 0;
	int32_t i;

	for (i = 0; i < REMOTEPROC_MCU_CORE_NUM; i++) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		if (!IS_ERR(pdata->map)) {
			/*coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03*/
			ret = regmap_read(pdata->map, i * 4, &cores_counter[i]);
			if (ret) {
				osal_pr_warn("regmap read from 0x%x failed, ret %d\n",
						i * 4, ret);
				return ret;
			}
		}
	}

	return ret;
}

static int32_t hobot_read_loads(struct hobot_rproc_pdata *pdata)
{
	int32_t i = 0;
	uint32_t *loads = pdata->mcu_miscs.loads;
	uint32_t *max_loads = pdata->mcu_miscs.max_loads;

	for (i = 0; i < REMOTEPROC_MCU_CORE_NUM; i++) {
		loads[i] = readb(pdata->mcu_miscs.io_mem_loads[i]);
		max_loads[i] = readb(pdata->mcu_miscs.io_mem_maxloads[i]);
	}

	return 1;
}

static int hobot_cpuloads_show(struct device *dev, struct device_attribute *attr,
			  char *buf) {
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = rproc->priv;
	int idx = 0;
	char char_buf[CHAR_BUFFER_SIZE];
	int len = 0;

	hobot_read_loads(pdata);
	for(idx = 0; idx < REMOTEPROC_MCU_CORE_NUM; idx++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		/*coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01*/
		len += snprintf(char_buf + len, (size_t)(CHAR_BUFFER_SIZE - len),
		"mcu core%d: load %4d%% max_load %4d%%\n",
			idx,
			pdata->mcu_miscs.loads[idx],
			pdata->mcu_miscs.max_loads[idx]
		);
		if (len >= CHAR_BUFFER_SIZE)
			break;
	}
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = sprintf(buf, "%s", char_buf);

	return len;
}

static int hobot_alive_show(struct device *dev, struct device_attribute *attr,
			  char *buf)
{
	int len = 0;
	int idx = 0;
	int ret;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = rproc->priv;
	uint32_t cores_counter[REMOTEPROC_MCU_CORE_NUM];
	char char_buf[CHAR_BUFFER_SIZE];

	ret = update_mcu_alive(pdata, cores_counter);
	if (ret < 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	for(idx = 0; idx < REMOTEPROC_MCU_CORE_NUM; idx++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		/*coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01*/
		len += snprintf(char_buf + len, (size_t)(CHAR_BUFFER_SIZE - len),
				"0x%x\n",
				cores_counter[idx]);
		if (len >= CHAR_BUFFER_SIZE)
			break;
	}
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = sprintf(buf, "%s", char_buf);

err:
	return len;
}

/* TODO defend out of MCU memory accessing */
static int is_mem_da_legal(uint32_t addr) {
	int ret = 1;
	if (addr == 0U)
		ret = 0;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (addr > MCU_SRAM_END_ADDR || addr < MCU_SRAM_START_ADDR)
		ret = 0;

	return ret;
}

static int hobot_mem_show(struct device *dev, struct device_attribute *attr,
			  char *buf)
{
	uint32_t data;
	int ret = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = rproc->priv;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct mcu_miscs* mcu_miscs = &pdata->mcu_miscs;
	void __iomem * va = mcu_miscs->io_mem_mem;
	if(va == NULL) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	data = readl(va);
	if (mcu_miscs->mem_addr_before != 0U) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		ret = sprintf(buf, "0x%x\n", data);
	}
exit:
	return ret;
}

#if 0
/* parse buf into addr array and u32 array */
static int mem_parse_buf(const char *buf, u32* address, u32* au32, u32* len) {
	char *address_str, *values_str;
	char *str = kstrdup(buf, OSAL_KMALLOC_KERNEL);
	len = 0;

	address_str = strsep(&str, " ");
	if (kstrtouint(address_str, 16, address) == 0) {
		while ((values_str = strsep(&str, ",")) != NULL) {
			unsigned int value;
			char *token = values_str;

			while (*token == ' ') {
				token++;
			}

			if (sscanf(token, "%u", &value) == 1) {
				osal_pr_info(KERN_INFO "Address: 0x%x, Value: %u\n", *address, value);
				len++;
			}
		}
	}
	osal_kfree(address_str);

    return 0;
}
#endif

static int hobot_mem_store(struct device *dev, struct device_attribute *attr,
			const char *buf, size_t count)
{
	unsigned int addr;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc *rproc;
	struct hobot_rproc_pdata *pdata;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct mcu_miscs* mcu_miscs;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	rproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pdata = rproc->priv;
	mcu_miscs = &pdata->mcu_miscs;
    if (kstrtouint(buf, 0, &addr)) {
    	return -EINVAL;
	}
	/*coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02*/
	if (!is_mem_da_legal(addr)) {
		osal_pr_err("echo an valid mcu addr first!\n");
    	return -EINVAL;
	}

	if (mcu_miscs->mem_addr_before != addr) {
		osal_iounmap(mcu_miscs->io_mem_mem);
		mcu_miscs->io_mem_mem = osal_iomap(addr, sizeof(u32));
		/*coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02*/
		if (NULL == mcu_miscs->io_mem_mem) {
			osal_pr_err("get mem virtual addr failed\n");
			return -ENOMEM;
		}
		mcu_miscs->mem_addr_before = addr;
	}

	return (int)count;
}

static int hobot_taskcounter_show(struct device *dev, struct device_attribute *attr,
			  					  char *buf)
{
	char char_buf[CHAR_BUFFER_SIZE];
	int len = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct rproc *rproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = rproc->priv;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct mcu_miscs* mcu_miscs = &pdata->mcu_miscs;
	int idx = 0;
	/* update task_counter */
	for (idx = 0; idx < FIX_TASK_COUNTER_AU32_SIZE / 4; idx++) {
		mcu_miscs->task_counter_a32u[idx] = readl(
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			mcu_miscs->io_mem_task_counter_a32u + 4 * idx);
	}
	/* safely print to char_buf */
	for (idx = 0; idx < FIX_TASK_COUNTER_AU32_SIZE / 4; idx++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		/*coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01*/
		len += snprintf(char_buf + len, (size_t)(CHAR_BUFFER_SIZE - len),
			"task%d: 0x%x\n",
			idx,
			mcu_miscs->task_counter_a32u[idx]
			);
		if (len >= CHAR_BUFFER_SIZE)
			break;
	}
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = sprintf(buf, "%s", char_buf);

	return len;
}
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
static int32_t mcu_miscs_fix_size_ioremap(struct hobot_rproc_pdata* pdata) {
	int ret = 0;
	int i;
	// struct mcu_miscs* mcu_miscs = &pdata->mcu_miscs;
	uint32_t tmp_addr;
	void __iomem * real_da_mcu_version;
	void __iomem * real_da_task_count;
	void __iomem * real_da_loads;

	/* Get MCU_VERSION physical address */
	real_da_mcu_version = osal_iomap(FIX_MCUVERSION_SSW_ADDR, 0x4);
	if (NULL == real_da_mcu_version) {
		osal_pr_err("osal_iomap fix mcu_version addr failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_fix_version;
	}

	/* Get Task_Counter_au32 physical address */
	real_da_task_count = osal_iomap(FIX_TASK_COUNTER_AU32_ADDR, 0x4);
	if (NULL == real_da_task_count) {
		osal_pr_err("osal_iomap fix task addr failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_fix_task;
	}

	/* Get Loads_Au32 physical address */
	real_da_loads = osal_iomap(FIX_LOADS_AU32_ADDR, FIX_LOADS_AU32_SIZE);
	if (NULL == real_da_loads) {
		osal_pr_err("osal_iomap fix loads addr failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_fix_loads;
	}

	/* get version paddr */
	tmp_addr = readl(real_da_mcu_version);
	pdata->mcu_miscs.io_mem_mcu_version
		= osal_iomap(tmp_addr, FIX_MCUVERSION_SSW_SIZE);
	/*coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02*/
	if (NULL == pdata->mcu_miscs.io_mem_mcu_version){
		osal_pr_err("osal_iomap fix loads addr failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_version;
	}

	/* get task_counter paddr */
	tmp_addr = readl(real_da_task_count);
	pdata->mcu_miscs.io_mem_task_counter_a32u
		= osal_iomap(tmp_addr, FIX_TASK_COUNTER_AU32_SIZE);
	/*coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02*/
	if (NULL == pdata->mcu_miscs.io_mem_task_counter_a32u) {
		osal_pr_err("osal_iomap fix loads addr failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_taskcounter;
	}

	/* get loads paddr */
	for (i = 0; i < REMOTEPROC_MCU_CORE_NUM; i++) {
		/* cpu loads */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		tmp_addr = readl(real_da_loads + i * 8);
		pdata->mcu_miscs.io_mem_loads[i] = osal_iomap(tmp_addr, 1);
		/* max_loads */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		tmp_addr = readl(real_da_loads + i * 8 + 4);
		pdata->mcu_miscs.io_mem_maxloads[i] = osal_iomap(tmp_addr, 1);
		/*coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02*/
		if (NULL == pdata->mcu_miscs.io_mem_loads[i] ||
			NULL == pdata->mcu_miscs.io_mem_maxloads[i]) {
			osal_pr_err("osal_iomap fix loads addr failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_loads;
		}
	}

	osal_iounmap(real_da_mcu_version);
	osal_iounmap(real_da_task_count);
	osal_iounmap(real_da_loads);
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto exit;

err_loads:
	for (i -= 1; i >=0; i--) {
		osal_iounmap(pdata->mcu_miscs.io_mem_loads[i]);
		osal_iounmap(pdata->mcu_miscs.io_mem_maxloads[i]);
	}
err_taskcounter:
	osal_iounmap(pdata->mcu_miscs.io_mem_task_counter_a32u);
err_version:
	osal_iounmap(pdata->mcu_miscs.io_mem_mcu_version);
err_fix_loads:
	osal_iounmap(real_da_loads);
err_fix_task:
	osal_iounmap(real_da_task_count);
err_fix_version:
	osal_iounmap(real_da_mcu_version);
	ret = -EINVAL;
exit:
	return ret;
}

static int32_t mcu_miscs_init(struct hobot_rproc_pdata* pdata) {
	int ret = 0;
	ret = mcu_miscs_fix_size_ioremap(pdata);
	return ret;
}
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01*/
static void mcu_miscs_deinit(struct hobot_rproc_pdata* pdata) {
	osal_iounmap(pdata->mcu_miscs.io_mem_mcu_version);
	osal_iounmap(pdata->mcu_miscs.io_mem_task_counter_a32u);
	osal_iounmap(pdata->mcu_miscs.io_mem_loads);
	osal_iounmap(pdata->mcu_miscs.io_mem_mem);
	osal_iounmap(pdata->mcu_miscs.io_mem_cores_counter);
}

/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
static struct rproc_ops hobot_mcu_rproc_ops = {
	.start = hobot_mcu_rproc_start,
	.stop = hobot_mcu_rproc_stop,
	.reset = hobot_mcu_rproc_reset,
	.kick = hobot_mcu_rproc_kick,
	.log = hobot_log_show,
	.shell = hobot_shell_store,
	.cpuloads = hobot_cpuloads_show,
	.alive = hobot_alive_show,
	.mem_show = hobot_mem_show,
	.mem_store = hobot_mem_store,
	.taskcounter = hobot_taskcounter_show,
	.timesync = NULL,
	.debug = hobot_debug,
	.live = NULL,
	.load = rproc_elf_load_segments,
	.parse_fw = rproc_elf_load_rsc_table,
	.find_loaded_rsc_table = rproc_elf_find_loaded_rsc_table,
	.sanity_check = rproc_elf_sanity_check,
	// .get_chksum = rproc_elf_get_chksum,
	.get_boot_addr = rproc_elf_get_boot_addr,
};
#endif


/*coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02*/
extern struct debug_dynamic_control *debug_dynamic_p;
/*coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02*/
extern struct debug_remoteproc_dts *debug_remoteproc_p;
/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02*/
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02*/
void mcu_start_remoteproc(void *ipc_int_va)
{
	int timeout = MCU_TIMEOUT_SECONDS;

	debug_dynamic_p->flag_dyload_start = 1;

	while (debug_dynamic_p->flag_dyload_start){
		timeout--;
		msleep(1000);
		if (timeout==0){
			pr_err("mcu_start_remoteproc timeout err\n");
			break;
		}
	}
}
/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02*/
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02*/
void mcu_release_remoteproc(void *ipc_int_va)
{
	debug_dynamic_p->flag_dyload_start = 0;
}
/*coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02*/
/*coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02*/
void mcu_reset_remoteproc(void *ipc_int_va)
{
	unsigned int val = 0;
	volatile uint32_t *reset_register;
	volatile uint32_t *exception_vec;

	debug_dynamic_p->flag_dyload_reset = 1;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	reset_register = ioremap(debug_remoteproc_p->reset_register, REGISTER_SIZE);
	if (NULL == reset_register){
		pr_err("mcu reset_register err\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_reset_register;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	exception_vec = ioremap(debug_remoteproc_p->vector_table_register, REGISTER_SIZE);
	if (NULL == exception_vec){
		pr_err("mcu exception_vec err\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exception_vec;
	}

	//cold reset select
	val = readl(reset_register);
	val |= (0x1U << 4);
	writel(val, reset_register);
	msleep(5);

	//enable reset
	val &= ~(0x1U << 3);
	writel(val, reset_register);
	writel(debug_remoteproc_p->vector_table_base_addr, exception_vec);
	msleep(5);

	val |= (0x1U << 3);
	writel(val, reset_register);

err_exception_vec:
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	iounmap((void *)exception_vec);
err_reset_register:
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	iounmap((void *)reset_register);
}
/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
static struct rproc_ipc_ops hobot_mcu_ipc_ops = {
	.interrupt_judge = NULL,
	.trigger_interrupt = mcu_trigger_interrupt,
	.clear_interrupt = mcu_clear_interrupt,
	// .test_start_remoteproc = test_start_remoteproc,
	// .test_release_remoteproc = test_release_remoteproc,
	// .test_pre_load_remoteproc = test_pre_load_remoteproc,
	.reset_remoteproc = mcu_reset_remoteproc,
	.start_remoteproc = mcu_start_remoteproc,
	.release_remoteproc = mcu_release_remoteproc,
	// .pre_load_remoteproc = mcu_pre_load_remoteproc,
};
/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
static struct mcu_miscs hobot_mcu_miscs = {
#ifdef __QNX__
	.mem_addr_before = 0,
#endif
};
/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
static const struct of_device_id hobot_remoteproc_dt_ids[] = {
	{ .compatible = "hobot,remoteproc-mcu",  },
	{ /* sentinel */ }
};
/*coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01*/
/*coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01*/
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01*/
static int remoteproc_dts_init(struct platform_device *pdev)
{
	int ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)(
	pdev->dev.driver_data);
	uint32_t log_addr;
	uint32_t log_size;
	uint32_t log_write_index_reg;
	uint32_t command_addr;
	uint32_t command_size;
	uint32_t command_write_index_reg;

	ret = of_property_read_u32(pdev->dev.of_node, "log-addr", &log_addr);

	if (ret) {
		dev_err(&pdev->dev, "get log-addr error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	ret = of_property_read_u32(pdev->dev.of_node, "log-size", &log_size);

	if (ret) {
		dev_err(&pdev->dev, "get log-size error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}

	pdata->log_addr_va = ioremap(log_addr, log_size);
	if(pdata->log_addr_va == NULL) {
		dev_err(&pdev->dev, "ioremap log_addr error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	pdata->log_size = log_size;

	ret = of_property_read_u32(pdev->dev.of_node, "log-write-index-reg",
							   &log_write_index_reg);
	if (ret) {
		dev_err(&pdev->dev, "get log-write-index-reg error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_log_addr_va;
	}

	pdata->log_write_index_reg_va = ioremap(log_write_index_reg, 0x4);
	if (pdata->log_write_index_reg_va == NULL) {
		dev_err(&pdev->dev, "ioremap log_write_index_reg_va error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_log_addr_va;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "command-addr", &command_addr);

	if (ret) {
		dev_err(&pdev->dev, "get command-addr error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_log_write_index_reg_va;
	}
	ret = of_property_read_u32(pdev->dev.of_node, "command-size", &command_size);

	if (ret) {
		dev_err(&pdev->dev, "get command-size error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_log_write_index_reg_va;
	}

	pdata->command_addr_va = ioremap(command_addr, command_size);
	if(pdata->command_addr_va == NULL){
		dev_err(&pdev->dev, "ioremap command_addr error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_log_write_index_reg_va;
	}
	pdata->command_size = command_size;

	ret = of_property_read_u32(pdev->dev.of_node, "command-write-index-reg",
							   &command_write_index_reg);
	if (ret) {
		dev_err(&pdev->dev, "get command-write-index-reg error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_command_addr_va;
	}

	pdata->command_write_index_reg_va = ioremap(command_write_index_reg, 0x4);
	if(pdata->command_write_index_reg_va == NULL){
		dev_err(&pdev->dev, "ioremap command_write_index_reg error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_command_addr_va;
	}

	pdata->ipc_ops = hobot_mcu_ipc_ops;
	pdata->mcu_miscs = hobot_mcu_miscs;

	pdata->map = syscon_ipc_node_to_regmap(pdev->dev.of_node, 0);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(pdata->map))
		pr_err("pdata's regmap init failed");
#ifdef __linux__
	pdata->mcu_fun_flag_map = syscon_ipc_node_to_regmap(pdev->dev.of_node, 1);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(pdata->mcu_fun_flag_map))
		pr_err("pdata's mcu_fun_flag_map init failed");
#endif
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	goto exit;

err_command_addr_va:
	iounmap(pdata->command_addr_va);
err_log_write_index_reg_va:
	iounmap(pdata->log_write_index_reg_va);
err_log_addr_va:
	iounmap(pdata->log_addr_va);
exit:
	return ret;
}

static void remoteproc_dts_deinit(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)(
	pdev->dev.driver_data);
	iounmap(debug_remoteproc_p);
	iounmap(debug_dynamic_p);
	iounmap(pdata->command_write_index_reg_va);
	iounmap(pdata->command_addr_va);
	iounmap(pdata->log_write_index_reg_va);
	iounmap(pdata->log_addr_va);
}

// static void ipc_interrupt_deinit(struct platform_device *pdev)
// {
// 	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)(
// 	pdev->dev.driver_data);

// 	iounmap(pdata->ipc_int_va);
// }

// static int hobot_remoteproc_work_cb(int id, void *ptr, void *data)
// {
// 	struct rproc *rproc = (struct rproc *)data;
// 	rproc_virtio_interrupt(rproc, id);

// 	return 0;
// }
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void mcu_rproc_version(struct rproc *rproc)
{
	struct rproc_mcu_version *mcu_version = NULL;
	struct rproc_mcu_version *sbl_version = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sbl_version = ioremap(SBL_VERSION_ADDRESS, SBL_VERSION_LENGTH);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mcu_version = ioremap(MCU_VERSION_ADDRESS, MCU_VERSION_LENGTH);
	strncpy(rproc->sbl_version.version, sbl_version->version, MCU_VERSION_LEN - 1);
	rproc->sbl_version.version[MCU_VERSION_LEN - 1] = '\0';
	strncpy(rproc->sbl_version.build_time, sbl_version->build_time, MCU_VERSION_LEN - 1);
	rproc->sbl_version.build_time[MCU_VERSION_LEN - 1] = '\0';
	strncpy(rproc->sbl_version.commoit_info, sbl_version->commoit_info, MCU_VERSION_LEN - 1);
	rproc->sbl_version.commoit_info[MCU_VERSION_LEN - 1] = '\0';

	strncpy(rproc->mcu_version.version, mcu_version->version, MCU_VERSION_LEN - 1);
	rproc->mcu_version.version[MCU_VERSION_LEN - 1] = '\0';
	strncpy(rproc->mcu_version.build_time, mcu_version->build_time, MCU_VERSION_LEN - 1);
	rproc->mcu_version.build_time[MCU_VERSION_LEN - 1] = '\0';
	strncpy(rproc->mcu_version.commoit_info, mcu_version->commoit_info, MCU_VERSION_LEN - 1);
	rproc->mcu_version.commoit_info[MCU_VERSION_LEN - 1] = '\0';

	iounmap(sbl_version);
	iounmap(mcu_version);

	pr_info("sbl version = %s\nsbl build_time = %s\nsbl commoit_info = %s\n",
		rproc->sbl_version.version, rproc->sbl_version.build_time, rproc->sbl_version.commoit_info);
	pr_info("mcu version = %s\nmcu build_time = %s\nmcu commoit_info = %s\n",
		rproc->mcu_version.version, rproc->mcu_version.build_time, rproc->mcu_version.commoit_info);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
/*coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02*/
/*coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01*/
EXPORT_SYMBOL(mcu_rproc_version);

// static irqreturn_t hobot_remoteproc_isr(int irq, void *param)
// {
// 	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)param;

// 	pdata->ipc_ops.clear_interrupt(pdata->ipc_int_va);
// 	goto exit;


// exit:
// 	return IRQ_HANDLED;
// }

// static int proc_info_show(struct seq_file *m, void *v)
// {

// 	return 0;
// }

// static ssize_t proc_info_write(struct file *file, const char __user *buffer,
// size_t count, loff_t *ppos)
// {
	// do nothing, prevent modifing hobot_rproc_pdata

// 	return (ssize_t)count;
// }

// static int proc_info_open(struct inode *inode, struct file *file)
// {
// 	return single_open(file, proc_info_show, pde_data(inode));
// }

// static const struct proc_ops info_ops = {
//	.owner = THIS_MODULE,
// 	.proc_open = proc_info_open,
// 	.proc_read = seq_read,
// 	.proc_write = proc_info_write,
// 	.proc_lseek = seq_lseek,
// 	.proc_release = single_release,
// };

// static int proc_node_init(struct platform_device *pdev)
// {
// 	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)(
// 	pdev->dev.driver_data);

// 	// make top_entry
// 	pdata->top_entry = proc_mkdir("mcu", NULL);

// 	if (!pdata->top_entry) {
// 		pr_err("create top_entry error\n");
// 		goto err_create_top_entry;
// 	}

// 	// make info entry
// 	pdata->info_entry = proc_create_data("info", 0777,
// 	pdata->top_entry, &info_ops, pdata);
// 	if (!pdata->info_entry) {
// 		pr_err("create info_entry error\n");
// 		goto err_create_info_entry;
// 	}

// 	return 0;

// err_create_info_entry:
// 	remove_proc_entry("mcu", NULL);
// err_create_top_entry:
// 	return -EINVAL;
// }

static void proc_node_deinit(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)(
	pdev->dev.driver_data);

	remove_proc_entry("info", pdata->top_entry);
	remove_proc_entry("mcu", NULL);
}

#ifdef __linux__
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int mcu_log_open(struct inode *inode, struct file *file)
{
	return single_open_size(file, hobot_log_show, pde_data(inode), 64 * 1024);
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int mcu_log_release(struct inode *inode, struct file *file)
{
	return single_release(inode, file);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops mcu_log_proc_ops = {
	.proc_open = mcu_log_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = mcu_log_release,
};
#endif
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
/*coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01*/
static int hobot_remoteproc_probe(struct platform_device *pdev)
{
	const struct of_device_id *device_id = NULL;
	int device_index = 0;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc *rproc = NULL;
	struct hobot_rproc_pdata *pdata = NULL;
	int ret = 0;

	device_id = of_match_device(hobot_remoteproc_dt_ids, &pdev->dev);
	if (NULL == device_id) {
		pr_err("invalid match device\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_no_revoke;
	}

	if (0 == strcmp(device_id->compatible, "hobot,remoteproc-mcu")) {
		pr_info("mcu hobot_remoteproc_probe start\n");
	}

	rproc = rproc_alloc(&pdev->dev, dev_name(&pdev->dev),
	/*coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03*/
	&hobot_mcu_rproc_ops, NULL, sizeof(struct hobot_rproc_pdata));
//	dev_err(&pdev->dev, "firmware name %s dev name %s\n",rproc->firmware,dev_name(&pdev->dev));
	if (NULL == rproc) {
		dev_err(&pdev->dev, "rproc_alloc error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_no_revoke;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pdata = rproc->priv;
	pdata->rproc = rproc;
	pdata->device_index = device_index;

#ifdef __linux__
	spin_lock_init(&(pdata->r_index_lock));
#endif

	rproc->table_ptr = (struct resource_table *)&resources;
	rproc->table_sz = sizeof(struct remote_resource_table);

	mcu_rproc_version(pdata->rproc);

	platform_set_drvdata(pdev, pdata);

	ret = remoteproc_dts_init(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "remoteproc_dts_init error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_rproc_out;
	}
	rproc->auto_boot = autoboot;
/*
	memcpy(&pdata->fw_ops, rproc->fw_ops, sizeof(pdata->fw_ops));
	pdata->fw_ops.find_rsc_table = hobot_rproc_find_rsc_table;
	pdata->default_fw_ops = rproc->fw_ops;
	rproc->fw_ops = &pdata->fw_ops;
*/
	ret = rproc_add(pdata->rproc);
	if (ret) {
		dev_err(&pdev->dev, "rproc_add error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_deinit_proc_out;
	}

	mutex_init(&(pdata->log_read_mutex));/*PRQA S 3334*//*kernel function*/
#ifdef __linux__
	mcu_log_proc_file = proc_create_data(MCU_LOG_PROC_NAME, 0666, NULL, &mcu_log_proc_ops, (void *)pdata);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
 	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (!mcu_log_proc_file) {
	 	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_deinit_proc_out;
	}
#endif
	ret = mcu_miscs_init(pdata);
	if(ret < 0)
		pr_err("mcu_miscs_init failed: %d\n", ret);

	return 0;
err_deinit_proc_out:
	proc_node_deinit(pdev);
err_free_rproc_out:
	remoteproc_dts_deinit(pdev);
	rproc_free(pdata->rproc);
err_no_revoke:
	return -EINVAL;
}

static int hobot_remoteproc_remove(struct platform_device *pdev)
{
	struct hobot_rproc_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_pdata *)dev_get_drvdata(&pdev->dev);
#ifdef __linux__
	remove_proc_entry(MCU_LOG_PROC_NAME, NULL);
	mcu_log_proc_file = NULL;
#endif
	mcu_miscs_deinit(pdata);
	proc_node_deinit(pdev);
	remoteproc_dts_deinit(pdev);
	rproc_free(pdata->rproc);

	return 0;
}

#ifdef __linux__
/*coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02*/
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static struct platform_driver hobot_remoteproc_driver = {
	.driver = {
		.owner = THIS_MODULE,
		.name = "hobot-mcu-remoteproc",
		.of_match_table = hobot_remoteproc_dt_ids,
	},
	.probe = hobot_remoteproc_probe,
	.remove = hobot_remoteproc_remove,
};

static int __init hobot_mcu_remoteproc_init(void)
{
	int ret = 0;

	pr_info("hobot_mcu_remoteproc_init start\n");

	ret = platform_driver_register(&hobot_remoteproc_driver);
	if (ret){
		pr_err("platform_driver_register error\n");
		return -ENODEV;
	}

	pr_info("hobot_mcu_remoteproc_init end\n");

	return 0;
}

MODULE_AUTHOR("Horizon Robotics, Inc");
MODULE_DESCRIPTION("Hobot mcu remote processor device");
MODULE_LICENSE("GPL_v2");
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_init(hobot_mcu_remoteproc_init);/*PRQA S 0605, 0307*//*kernel function*/
#endif

#ifdef __QNX__
static struct sysfs g_sysfs_remoteproc0;

static int32_t hobot_mcu_remoteproc_sysfs_log_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)sys->priv;

	return hobot_log_show(&pdata->rproc->dev, NULL, buf);
}

static void hobot_mcu_remoteproc_sysfs_sbl_version_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)sys->priv;

	mcu_rproc_sbl_version_qnx(&pdata->rproc->dev);
}

static void hobot_mcu_remoteproc_sysfs_mcu_version_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	struct hobot_rproc_pdata *pdata = (struct hobot_rproc_pdata *)sys->priv;

	mcu_rproc_mcu_version_qnx(&pdata->rproc->dev);
}

static int hobot_mcu_remoteproc_init_qnx_sysfs(
	struct sysfs *_sysfs, const char *sysfs_dir, const struct sysfs_node *_sysfs_node)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	(void)snprintf(_sysfs->path, sizeof(_sysfs->path), (char *)sysfs_dir);
	_sysfs->nbytes = 40960;
	_sysfs->exit = 0;
	_sysfs->root = _sysfs_node;

	ret = os_sysfs_init(_sysfs);

	return ret;
}

static int hobot_mcu_remoteproc_init_qnx_sysfs_all()
{
	// "/sys/class/remoteproc/remoteproc0/*"
	SYSFS_DIR_START(remoteproc0)
	// "/sys/class/remoteproc/remoteproc0/log"
	SYSFS_DIR_ADD_FILE(log, hobot_mcu_remoteproc_sysfs_log_show, NULL),
	// "/sys/class/remoteproc/remoteproc0/sbl_version"
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	SYSFS_DIR_ADD_FILE(sbl_version, (void *)hobot_mcu_remoteproc_sysfs_sbl_version_show, NULL),
	// "/sys/class/remoteproc/remoteproc0/mcu_version"
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	SYSFS_DIR_ADD_FILE(mcu_version, (void *)hobot_mcu_remoteproc_sysfs_mcu_version_show, NULL),
	SYSFS_DIR_END();

	hobot_mcu_remoteproc_init_qnx_sysfs(&g_sysfs_remoteproc0, "/sys/class/remoteproc/remoteproc0", SYSFS_DIR_USE(remoteproc0));

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int hobot_mcu_remoteproc_probe_qnx(void)
{
	int ret = -1;
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,remoteproc-mcu", hobot_remoteproc_probe);
	if (pdev != NULL) {
		g_sysfs_remoteproc0.priv = platform_get_drvdata(pdev);
		ret = hobot_mcu_remoteproc_init_qnx_sysfs_all();
	}
	return ret;
}
#endif
