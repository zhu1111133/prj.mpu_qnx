/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_hal.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#ifdef IPC_LINUX_KERNEL
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/fs.h>
#include <linux/sysfs.h>
#include <linux/string.h>
#include <linux/cdev.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/stddef.h>
#include <linux/errno.h>
// #include <linux/mutex_rt.h>
#include <linux/mutex.h>
#include <linux/semaphore.h>
#include <asm/uaccess.h>
#include <asm/memory.h>
#include <linux/pid.h>
#include <linux/debugfs.h>
#include <linux/sched.h>
#include <linux/ioctl.h>
#include <linux/radix-tree.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/of.h>
#elif defined(IPC_QNX)
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <hw/sysinfo.h>
#include <sys/procmgr.h>
#include <hw/sysinfo.h>
#include <sys/mman.h>
#include <devctl.h>
#include <mbox_platform.h>
#include <ipc_os.h>
#include <of_fdt.h>
#include <radix-tree.h>
#endif

#include "ipc_hal.h"

#if defined(IPC_QNX)
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#define OS_DEV_NAME_LEN	32
#define TASK_COMM_LEN 16

#define IS_ERR(x) (!x)

#define access_ok(x,y) 1

#define KERN_SOH	"\001"
#define KERN_EMERG	KERN_SOH "0"	/* system is unusable */
#define KERN_ALERT	KERN_SOH "1"	/* action must be taken immediately */
#define KERN_CRIT	KERN_SOH "2"	/* critical conditions */
#define KERN_ERR	KERN_SOH "3"	/* error conditions */
#define KERN_WARNING	KERN_SOH "4"	/* warning conditions */
#define KERN_NOTICE	KERN_SOH "5"	/* normal but significant condition */
#define KERN_INFO	KERN_SOH "6"	/* informational */
#define KERN_DEBUG	KERN_SOH "7"	/* debug-level messages */


static struct cur_st {
	char *comm;
	int static_prio;
	int normal_prio;
	int rt_priority;
	int pid;
} current_s = {
	.comm = "comm_name",
	.static_prio = 0,
	.normal_prio = 0,
	.rt_priority = 0,
	.pid = 0,
};

static struct cur_st *current = &current_s;

static inline pid_t task_pid_nr(struct cur_st *current_param)
{
	return current_param->pid;
}

typedef struct os_dev {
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

//static struct platform_device pdev = {0};

#elif defined(IPC_LINUX_KERNEL)
typedef struct device os_dev_t;
#endif

/**
* @struct ipc_shm_channel_t
* ipc share memory channel information
* @NO{S17E09C06}
*/
struct ipc_shm_channel_t {
	/* task info */
	pid_t channel_pid; /**< channel task pid */
	char task_comm[TASK_COMM_LEN]; /**< channel task name */

	/* dev info */
	uint32_t users; /**< use count */
	uint32_t channel_id;  /**< channel index */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	osal_atomic_t state; /**< channel state */
	osal_mutex_t channel_lock;  /**< channel protect lock */

	/* tx */
	osal_mutex_t txbuf_lock;	/**< tx buf protect lock */

	/* rx */
	uint32_t rxfifo_type; /**< rxfifo type */
	osal_fifo_t rxfifo_len; /**< rxfifo length */
	osal_fifo_t rxfifo_data; /**< rxfifo date */
	osal_sem_t sem_read;  /**< callback ok completion */
	osal_spinlock_t rxfifo_lock;	 /**< rx fifo callback lock */

	/* statistic info */
	struct ipc_statistic_t datalink_tx; /**< tx count */
	struct ipc_statistic_t datalink_rx; /**< rx count */
};

/**
* @struct ipc_shm_data_t
* ipc share memory data information
* @NO{S17E09C06}
*/
struct ipc_shm_data_t {
	uint32_t users; /**< use count */
	uint32_t instance;  /**< instance index */
	uint32_t num_chans; /**< channel number */
	struct ipc_shm_channel_t *channel; /**< channel information */

	/* for debug */
	struct dentry *debugfs; /**< debugfs information */
	int32_t rdump; /**< read dump flag */
	int32_t wdump; /**< write dump flag */
	int32_t tsdump; /**< timestamp dump flag */
	uint32_t dumplen; /**< dump length */
};

/**
* @struct ipcfhal_res_t
* ipc instance device information
* @NO{S17E09C06}
*/
struct ipcfhal_res_t {
	struct device *dev; /**< ipc device */
#ifdef IPC_QNX
	os_dev_t osdev; /**< device for QNX */
#endif
	int32_t num_ins; /**< instance number */
	struct ipc_shm_data_t *ipcfhal_ins; /**< ipc share memory information */
	struct class *chr_class; /**< char device class */
	struct device *chr_dev; /**< char device pointer */
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	dev_t dev_num; /**< device number */
#ifdef IPC_LINUX_KERNEL
	struct cdev hal_cdev; /**< char device for linux OS */
#endif
	struct radix_tree_root ipcfhal_tree; /**< radix tree root for ipc instance */
	osal_mutex_t ioctl_lock; /**< ioctl lock */
};

/**
* @struct ipcf_ver_check_info
* ipc version check information
* @NO{S17E09C06}
*/
struct ipcf_ver_check_info {
	uint32_t major; /**< major version */
	uint32_t minor; /**< minor version */
};

/**
* @struct ipcfhal_file_chan_t
* ipc device file channel information
* @NO{S17E09C06}
*/
struct ipcfhal_file_chan_t {
	uint32_t instance; /**< instance index */
	uint32_t channel_id; /**< channel index */
	struct ipc_shm_data_t *ipcfhal_ins; /**< ipc share memory information */
	struct ipcfhal_res_t *ipcfhal_dev; /**< ipc instance device information */
};

/**
* @struct ipcfhal_write_data_t
* ipc write data information
* @NO{S17E09C06}
*/
struct ipcfhal_write_data_t {
	int32_t instance; /**< insance id */
	uint32_t channel_id; /**< channel id */
	uint64_t buffer; /**< data address */
	uint32_t len; /**< data size */
#ifdef IPC_QNX
	char data[0]; /**< data */
#endif
};

/**
* @struct ipcfhal_read_data_t
* ipc read data information
* @NO{S17E09C06}
*/
struct ipcfhal_read_data_t {
	int32_t instance; /**< insance id */
	uint32_t channel_id; /**< channel id */
	uint64_t buffer; /**< data address */
	uint32_t len; /**< data size */
	int32_t timeout; /**< timeout */
	uint32_t pkg_num; /**< package count in data */
#ifdef IPC_QNX
	char data[0]; /**< data */
#endif
};

/**
* @struct ioc_chan_cfg_en
* ipc ioctl enable information
* @NO{S17E09C06}
*/
struct ioc_chan_cfg_en {
	uint32_t instance; /**< insance id */
	uint32_t channel_id; /**< channel id */
	uint32_t fifo_size; /**< fifo size */
	uint32_t fifo_type;  /**< fifo type */
};

/**
* @struct ioc_chan_cfg_dis
* ipc ioctl disable information
* @NO{S17E09C06}
*/
struct ioc_chan_cfg_dis {
	uint32_t instance; /**< insance id */
	uint32_t channel_id; /**< channel id */
};

static int32_t hal_channel_manage_free(struct ipc_shm_data_t *ipcfhal_ins,
					uint32_t channel_id);

#if defined(IPC_QNX)
static int kstrtoint_from_user(const char __user *s, size_t count, unsigned int base, int32_t *res)
{
	/* sign, base 2 representation, newline, terminator */
	char buf[1 + sizeof(int32_t) * 8 + 1 + 1];

	count = min(count, sizeof(buf) - 1U);
	if (copy_from_user(buf, s, count))
		return -EFAULT;
	buf[count] = '\0';

	errno = 0;
	*res = (int32_t)strtoul(buf, NULL, (int)base);
	if (*res == (int32_t)ULONG_MAX) {
		return -EFAULT;
	}

	if (errno != 0) {
		osal_pr_err("%s: strtoul error!\n", __func__);
		return -EFAULT;
	}

	return 0;
}
#endif

// static uint32_t bufsiz = 4096;
// module_param(bufsiz, uint, S_IRUGO);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t rdump = DEV_DUMP_DISABLE;
module_param(rdump, int, 0644);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t wdump = DEV_DUMP_DISABLE;
module_param(wdump, int, 0644);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t dumplen = 0;
module_param(dumplen, uint, 0644);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t tsdump = DEV_DUMP_DISABLE;
module_param(tsdump, int, 0644);

static void data_callback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size);

static int32_t dev_debug_open(struct inode *inodep, struct file *filp)
{
	filp->private_data = inodep->i_private;

	return 0;
}

static ssize_t dev_get_rdump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf;
	size_t len = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found dump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, GFP_KERNEL);
	if (buf == NULL) {
		shm_err("[%u][x]Failed to alloc dump buf.\n", ipcfhal_ins->instance);
		return 0;
	}

	len += (size_t)snprintf(&buf[len], DEV_DUMP_BUFSIZE - len, "rdump: %d\n",
			ipcfhal_ins->rdump);
	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_kfree((void *)buf);

	return ret;
}

static ssize_t dev_set_rdump(struct file *filp, const char __user *buf, size_t len, loff_t *ppos)
{
	int32_t ret = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found dump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	ret = kstrtoint_from_user(buf, len, 10, &ipcfhal_ins->rdump);
	if (ret != 0) {
		shm_err("[%d][x]Failed to parse event id.\n", ipcfhal_ins->instance);
		return -EINVAL;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations dev_rdump_ops = {
	.owner		= THIS_MODULE,
	.open		= dev_debug_open,
	.read		= dev_get_rdump,
	.write		= dev_set_rdump,
#if defined(IPC_LINUX_KERNEL)
	.llseek		= default_llseek,
#endif
};

static ssize_t dev_get_wdump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf;
	size_t len = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found rdump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, GFP_KERNEL);
	if (buf == NULL) {
		shm_err("[%u][x]Failed to alloc dump buf.\n", ipcfhal_ins->instance);
		return 0;
	}

	len += (size_t)snprintf(&buf[len], DEV_DUMP_BUFSIZE - len, "wdump: %d\n",
			ipcfhal_ins->wdump);
	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_kfree((void *)buf);

	return ret;
}

static ssize_t dev_set_wdump(struct file *filp, const char __user *buf, size_t len, loff_t *ppos)
{
	int32_t ret = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found rdump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	ret = kstrtoint_from_user(buf, len, 10, &ipcfhal_ins->wdump);
	if (ret != 0) {
		shm_err("[%u][x]Failed to parse event id.\n", ipcfhal_ins->instance);
		return -EINVAL;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations dev_wdump_ops = {
	.owner		= THIS_MODULE,
	.open		= dev_debug_open,
	.read		= dev_get_wdump,
	.write		= dev_set_wdump,
#if defined(IPC_LINUX_KERNEL)
	.llseek 	= default_llseek,
#endif
};

static ssize_t dev_get_dumplen(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf;
	size_t len = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found dump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, GFP_KERNEL);
	if (buf == NULL) {
		shm_err("[%u][x]Failed to alloc dump buf.\n", ipcfhal_ins->instance);
		return 0;
	}

	len += (size_t)snprintf(&buf[len], DEV_DUMP_BUFSIZE - len, "dumplen: %u\n",
			ipcfhal_ins->dumplen);
	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_kfree((void *)buf);

	return ret;
}

static ssize_t dev_set_dumplen(struct file *filp, const char __user *buf, size_t len, loff_t *ppos)
{
	int32_t ret = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found dump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	ret = kstrtoint_from_user(buf, len, 10, &ipcfhal_ins->dumplen);
	if (ret != 0) {
		shm_err("[%u][x]Failed to parse event id.\n", ipcfhal_ins->instance);
		return -EINVAL;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations dev_dumplen_ops = {
	.owner		= THIS_MODULE,
	.open		= dev_debug_open,
	.read		= dev_get_dumplen,
	.write		= dev_set_dumplen,
#if defined(IPC_LINUX_KERNEL)
	.llseek		= default_llseek,
#endif
};

static ssize_t dev_get_tsdump(struct file *filp, char __user *user_buf, size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf;
	size_t len = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found dump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, GFP_KERNEL);
	if (buf == NULL) {
		shm_err("[%u][x]Failed to alloc dump buf.\n", ipcfhal_ins->instance);
		return 0;
	}

	len += (size_t)snprintf(&buf[len], DEV_DUMP_BUFSIZE - len, "tsdump: %d\n",
			ipcfhal_ins->tsdump);
	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_kfree((void *)buf);

	return ret;
}

static ssize_t dev_set_tsdump(struct file *filp, const char __user *buf, size_t len, loff_t *ppos)
{
	int32_t ret = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found dump file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	ret = kstrtoint_from_user(buf, len, 10, &ipcfhal_ins->tsdump);
	if (ret != 0) {
		shm_err("[%u][x]Failed to alloc dump buf.\n", ipcfhal_ins->instance);
		return -EINVAL;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations dev_tsdump_ops = {
	.owner		= THIS_MODULE,
	.open		= dev_debug_open,
	.read		= dev_get_tsdump,
	.write		= dev_set_tsdump,
#if defined(IPC_LINUX_KERNEL)
	.llseek 	= default_llseek,
#endif
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t dev_get_statistic(struct file *filp, char __user *user_buf,
				 size_t count, loff_t *ppos)
{
	ssize_t ret = 0;
	char *buf;
	size_t len = 0;
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found statistic file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_kzalloc(DEV_README_BUFSIZE, GFP_KERNEL);
	if (buf == NULL) {
		shm_err("[%u][x]Failed to alloc statistic buf.\n", ipcfhal_ins->instance);
		return 0;
	}

	len += (size_t)snprintf(&buf[len], DEV_README_BUFSIZE - len,
							"DataLink:\n");
	len += (size_t)snprintf(&buf[len], DEV_README_BUFSIZE - len,
							"\t\t\t%10s %20s %10s %10s %10s\n",
							"pkg", "pkg_len", "err_acq", "err_shm_tx", "err_cb");
	for (uint32_t ch = 0; ch < ipcfhal_ins->num_chans; ch++) {
		len += (size_t)snprintf(&buf[len], DEV_README_BUFSIZE - len,
								"\tINS%uCH%u TX:\t%10u %20llu %10u %10u %10u\n",
								ipcfhal_ins->instance, ch,
								ipcfhal_ins->channel[ch].datalink_tx.packages,
								ipcfhal_ins->channel[ch].datalink_tx.datalen,
								ipcfhal_ins->channel[ch].datalink_tx.err_acq,
								ipcfhal_ins->channel[ch].datalink_tx.err_shm_tx, 0);
		len += (size_t)snprintf(&buf[len], DEV_README_BUFSIZE - len,
								"\tINS%uCH%u RX:\t%10u %20llu %10u %10u %10u\n",
								ipcfhal_ins->instance, ch,
								ipcfhal_ins->channel[ch].datalink_rx.packages,
								ipcfhal_ins->channel[ch].datalink_rx.datalen, 0, 0,
								ipcfhal_ins->channel[ch].datalink_rx.err_cb);
	}

	ret = simple_read_from_buffer((void *)user_buf, count, ppos,
					(const void *)buf, len);
	osal_kfree((void *)buf);

	return ret;
}

static ssize_t dev_set_statistic(struct file *filp, const char __user *buf,
				 size_t len, loff_t *ppos)
{
	struct ipc_shm_data_t *ipcfhal_ins;

	if (filp->private_data == NULL) {
		shm_err("[x][x]Not found statistic file.\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = (struct ipc_shm_data_t *)filp->private_data;
	for (uint32_t ch = 0; ch < ipcfhal_ins->num_chans; ch++) {
		memset(&ipcfhal_ins->channel[ch].datalink_tx, 0, sizeof(struct ipc_statistic_t));
		memset(&ipcfhal_ins->channel[ch].datalink_rx, 0, sizeof(struct ipc_statistic_t));
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations dev_statistic_ops = {
	.owner		= THIS_MODULE,
	.open		= dev_debug_open,
	.read		= dev_get_statistic,
	.write		= dev_set_statistic,
#if defined(IPC_LINUX_KERNEL)
	.llseek 	= default_llseek,
#endif
};

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC debugfs initialization
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t dev_debugfs_init(struct ipc_shm_data_t *ipcfhal_ins)
{
	struct dentry *dentry_pointer;
	char name[64] = {0};

	snprintf(name, sizeof(name), "ipcdrv-ins-%d", ipcfhal_ins->instance);
	ipcfhal_ins->debugfs = debugfs_create_dir(name, NULL);
	if (IS_ERR_OR_NULL((const void *)ipcfhal_ins->debugfs)) {
		shm_err("[%u][x]Create dir[%s] failed, maybe no enable debugfs\n", ipcfhal_ins->instance, name);
		return -EFAULT;
	}

	ipcfhal_ins->rdump = rdump;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("rdump", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_rdump_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[rdump] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return -EFAULT;
	}

	ipcfhal_ins->wdump = wdump;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("wdump", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_wdump_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[wdump] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return -EFAULT;
	}

	ipcfhal_ins->dumplen = dumplen;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("dumplen", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_dumplen_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[dumplen] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return -EFAULT;
	}

	ipcfhal_ins->tsdump = tsdump;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("tsdump", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_tsdump_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[tsdump] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("statistic", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_statistic_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[statistic] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return -EFAULT;
	}

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC debugfs destory
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void dev_debugfs_remove(struct ipc_shm_data_t *ipcfhal_ins)
{
	debugfs_remove_recursive(ipcfhal_ins->debugfs);
	ipcfhal_ins->debugfs = NULL;
}

static inline void dev_print_timestamp(char *str, uint32_t ins, uint32_t ch)
{
	osal_time_t ts = {0};

	osal_time_get_real(&ts);

	if (str == NULL)
		shm_info("[%u][%u] %09lld.%09ld\n", ins, ch, ts.tv_sec, ts.tv_nsec);
	else
		shm_info("[%u][%u] %s: %09lld.%09ld\n", ins, ch, str, ts.tv_sec, ts.tv_nsec);
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC dump data for debug
 *
 * @param[in] str: string for dump information
 * @param[in] buf: ipc data buffer
 * @param[in] len: ipc data length
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void ipcf_dump_data(char *str, uint8_t *buf, uint32_t len)
{
	uint32_t i = 0, j = 0;
	uint32_t m = 32;
	uint32_t mul = len / m;
	uint32_t remain = len % m;
	uint8_t tmp_buf[256];
	uint32_t tmp_buf_size = 256;
	size_t tmp_len = 0;

	if (str != NULL)
		shm_info("dump info: %s len[%d] mul[%d] remain[%d]\n", str, len, mul, remain);

	for (i = 0; i < mul; i++) {
		uint32_t k = i * m;
		shm_info("0x%04x: %02X %02X %02X %02X %02X %02X %02X %02X "
			"%02X %02X %02X %02X %02X %02X %02X %02X "
			"%02X %02X %02X %02X %02X %02X %02X %02X "
			"%02X %02X %02X %02X %02X %02X %02X %02X\n", k,
			buf[k + 0U], buf[k + 1U], buf[k + 2U], buf[k + 3U],
			buf[k + 4U], buf[k + 5U], buf[k + 6U], buf[k + 7U],
			buf[k + 8U], buf[k + 9U], buf[k + 10U], buf[k + 11U],
			buf[k + 12U], buf[k + 13U], buf[k + 14U], buf[k + 15U],
			buf[k + 16U], buf[k + 17U], buf[k + 18U], buf[k + 19U],
			buf[k + 20U], buf[k + 21U], buf[k + 22U], buf[k + 23U],
			buf[k + 24U], buf[k + 25U], buf[k + 26U], buf[k + 27U],
			buf[k + 28U], buf[k + 29U], buf[k + 30U], buf[k + 31U]);
	}

	if (remain > 0U) {
		for (j = 0; j < remain; j++) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			tmp_len += snprintf(&tmp_buf[tmp_len], tmp_buf_size - tmp_len, "%02X ", buf[mul * m + j]);
		}
		shm_info("0x%04x: %s\n", mul * m, tmp_buf);
	}

	return;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC shared memory channel initialization
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hal_ipc_shm_channel_init(struct ipc_shm_data_t *ipcfhal_ins)
{
	ipcfhal_ins->users++;
	for (uint32_t ch = 0; ch < ipcfhal_ins->num_chans; ch++) {
		struct ipc_shm_channel_t *channel = &ipcfhal_ins->channel[ch];
		osal_mutex_init(&channel->channel_lock);
		osal_mutex_init(&channel->txbuf_lock);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		osal_spin_init(&channel->rxfifo_lock);
		osal_sema_init(&channel->sem_read, 0);
		osal_atomic_set(&channel->state, 0);

	}
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC shared memory channel free
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hal_ipc_shm_channel_free(struct ipc_shm_data_t *ipcfhal_ins)
{
	int32_t retval = 0;
	uint32_t ch = 0;

	ipcfhal_ins->users = 0;
	ipcfhal_ins->instance = 0;
	for (ch = 0; ch < ipcfhal_ins->num_chans; ch++) {
		retval = hal_channel_manage_free(ipcfhal_ins, ch);
		if (retval) {
			shm_err("[%u][x] channel free failed, ret %d.\n", ipcfhal_ins->instance, retval);
		}
		osal_mutex_destroy(&ipcfhal_ins->channel[ch].txbuf_lock);
		osal_mutex_destroy(&ipcfhal_ins->channel[ch].channel_lock);
	}
	ipcfhal_ins->num_chans = 0;
	ipcfhal_ins->channel = NULL;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC channel initialization
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 * @param[in] channel_id: ipc channel index
 * @param[in] fifo_size: ipc fifo size
 * @param[in] fifo_type: ipc fifo type
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_channel_manage_init(struct ipc_shm_data_t *ipcfhal_ins,
					 uint32_t channel_id, uint32_t fifo_size,
					 uint32_t fifo_type)
{
#if defined(IPC_LINUX_KERNEL)
	struct task_struct *task = current;
#endif
	struct ipc_shm_channel_t *channel = &ipcfhal_ins->channel[channel_id];
	unsigned long spinlock_flags = 0;

	osal_mutex_lock(&ipcfhal_ins->channel[channel_id].channel_lock);
	if (osal_atomic_read(&channel->state) != 0) {
		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) channel has been used.\n",
				ipcfhal_ins->instance, channel_id,
				current->comm, task_pid_nr(current));
		osal_mutex_unlock(&channel->channel_lock);
		return -EINVAL;
	}

	osal_atomic_set(&channel->state, 0); /* disable channel */
	channel->channel_id = channel_id;
#if defined(IPC_LINUX_KERNEL)
	snprintf(channel->task_comm, TASK_COMM_LEN, task->comm);
	channel->channel_pid = task->pid;
#else
	snprintf(channel->task_comm, TASK_COMM_LEN, "channel-%d", channel_id);
	channel->channel_pid = 0;
#endif

	channel->rxfifo_type = fifo_type;

	if (fifo_size == 0U) {
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
		fifo_size = DATA_FIFO_SIZE;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	if (osal_fifo_alloc(&channel->rxfifo_data, fifo_size, OSAL_KMALLOC_KERNEL)) {
		shm_err("[%u][%u] %s(%d) rx fifo alloc failed.\n",
				ipcfhal_ins->instance, channel->channel_id,
				channel->task_comm, channel->channel_pid);
		osal_mutex_unlock(&channel->channel_lock);
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	if (osal_fifo_alloc(&channel->rxfifo_len, sizeof(uint64_t) * LEN_FIFO_SIZE, OSAL_KMALLOC_KERNEL)) {
		shm_err("[%u][%u] %s(%d) rx fifo alloc failed.\n",
				ipcfhal_ins->instance, channel->channel_id,
				channel->task_comm, channel->channel_pid);
		osal_mutex_unlock(&channel->channel_lock);
		return -ENOMEM;
	}
	/*init sem read*/
	osal_spin_lock_irqsave(&channel->rxfifo_lock, &spinlock_flags);
	osal_sema_init(&channel->sem_read, 0);//init sem to 0
	osal_atomic_set(&channel->state, 1); /* enable channel */
	osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
	osal_mutex_unlock(&channel->channel_lock);
	shm_info("[%u][%u] %s(%d) channel register success.\n",
			ipcfhal_ins->instance, channel->channel_id,
			channel->task_comm, channel->channel_pid);

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC channel free
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 * @param[in] channel_id: ipc channel index
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_channel_manage_free(struct ipc_shm_data_t *ipcfhal_ins,
					uint32_t channel_id)
{
	unsigned long spinlock_flags = 0;
	struct ipc_shm_channel_t *channel = &ipcfhal_ins->channel[channel_id];

	/*lock*/
	osal_mutex_lock(&channel->channel_lock);//channel and read lock
	osal_mutex_lock(&channel->txbuf_lock);//tx lock
	osal_spin_lock_irqsave(&channel->rxfifo_lock, &spinlock_flags);//rx fifo lock
	if (osal_atomic_read(&channel->state) == 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		shm_dbg("[%u][%u] %s(%d) channel has been release.\n",
			ipcfhal_ins->instance, channel_id,
			current->comm, task_pid_nr(current));
		osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
		osal_mutex_unlock(&channel->txbuf_lock);
		osal_mutex_unlock(&channel->channel_lock);
		return 0;
	}

	osal_atomic_set(&channel->state, 0); /* disable channel */

	/*free kfifo res*/
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_fifo_free(&channel->rxfifo_len);
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_fifo_free(&channel->rxfifo_data);
	osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);

	/*free write res*/
	osal_mutex_unlock(&channel->txbuf_lock);

	/*channel member reset*/
	channel->channel_id = 0;
	memset(channel->task_comm, 0, TASK_COMM_LEN);
	channel->channel_pid = 0;
	channel->rxfifo_type = 0;

	/*unlock*/
	osal_mutex_unlock(&channel->channel_lock);

	shm_info("[%u][%u] %s(%d) channel un-register success.\n",
		 ipcfhal_ins->instance, channel_id, current->comm, task_pid_nr(current));

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Get ipc shared memory information by instance index
 *
 * @param[in] ipcfhal_dev: ipc instance device
 * @param[in] instance: ipc instance index
 * @param[in] channel_id: ipc channel index
 *
 * @return ipc shared memory information pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static struct ipc_shm_data_t *get_ipcfhal_ins_byins(struct ipcfhal_res_t *ipcfhal_dev,
						uint32_t instance, uint32_t channel_id)
{
	struct ipc_shm_data_t *ipcfhal_ins = NULL;

	/* param check */
	if (instance >= (uint32_t)IPCF_INS_NUM_MAX ||
	    channel_id >= (uint32_t)IPCF_CHAN_NUM_MAX) {
		shm_err("[x][x] %s(%d) ins[%u] out of [0, %u] or ch[%u] out of [0, %u].\n",
			current->comm, task_pid_nr(current),
			instance, IPCF_INS_NUM_MAX,
			channel_id, IPCF_CHAN_NUM_MAX);
		return NULL;
	}

#if defined(IPC_LINUX_KERNEL)
	rcu_read_lock();
#endif
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ipcfhal_ins = radix_tree_lookup(&ipcfhal_dev->ipcfhal_tree, instance);
#if defined(IPC_LINUX_KERNEL)
	rcu_read_unlock();
#endif
	if (ipcfhal_ins == NULL) {
		shm_err("[x][x] %s(%d) lookup instance %d failed\n",
			current->comm, task_pid_nr(current), instance);
		return NULL;
	}

	if (channel_id >= ipcfhal_ins->num_chans) {
		shm_err("[x][x] %s(%d) ins[%u] ch[%u] out of [0, %u].\n",
			current->comm, task_pid_nr(current),
			instance, channel_id, ipcfhal_ins->num_chans);
		return NULL;
	}

	return ipcfhal_ins;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC check callback parameter
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 * @param[in] instance: ipc instance index
 * @param[in] chan_id: ipc channel index
 * @param[in] buf: ipc data buffer
 * @param[in] size: ipc data size
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t check_callback_param(struct ipc_shm_data_t *ipcfhal_ins, int32_t instance, int32_t chan_id,
				    uint8_t *buf, uint64_t size)
{
	if (ipcfhal_ins == NULL) {
		shm_err("[x][x] %s(%d) ipcfhal_ins is null\n",
			current->comm, task_pid_nr(current));
		return -EINVAL;
	}

	if ((uint32_t)instance != ipcfhal_ins->instance ||
	    (uint32_t)chan_id >= ipcfhal_ins->num_chans ||
	    chan_id < 0) {
		shm_err("[%u][x] ipcfhal callback param[ins %d ch %d] no match with userdata[ins %u num_ch %u]\n",
			ipcfhal_ins->instance, instance, chan_id, ipcfhal_ins->instance, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	if (buf == NULL || size == 0llu) {
		shm_err("[x][x] %s(%d) buf is null or size[%lu] is 0\n",
			current->comm, task_pid_nr(current), size);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Put ipc data to fifo
 *
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 * @param[in] instance: ipc instance index
 * @param[in] chan_id: ipc channel index
 * @param[in] buf: ipc data buffer
 * @param[in] size: ipc data size
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t put_data_tofifo(struct ipc_shm_data_t *ipcfhal_ins, int32_t instance, int32_t chan_id,
			       uint8_t *buf, uint64_t size)
{
	struct ipc_shm_channel_t *channel = &ipcfhal_ins->channel[chan_id];
	unsigned long spinlock_flags = 0;
	bool save_sta = false;
	uint32_t avail = 0;

	shm_dbg("[%d][%d] size:%lu\n", instance, chan_id, size);

	/* Judge whether fifo has free space before fifo in */
	osal_spin_lock_irqsave(&channel->rxfifo_lock, &spinlock_flags);
	if (osal_atomic_read(&channel->state) == 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		shm_dbg("[%d][%d] channel is not enable, pid %d\n", instance, chan_id, channel->channel_pid);
		osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	avail = osal_fifo_avail(&channel->rxfifo_data);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (size > avail || osal_fifo_is_full(&channel->rxfifo_len)) {
		shm_dbg("[%d][%d] channel\n", instance, chan_id);
		channel->datalink_rx.err_cb++;
	} else {
		shm_dbg("[%d][%d] channel fifo in\n", instance, chan_id);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		osal_fifo_in(&channel->rxfifo_data, buf, size);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		osal_fifo_in(&channel->rxfifo_len, &size, sizeof(size));
		save_sta = true;
		channel->datalink_rx.packages++;
		channel->datalink_rx.datalen += size;
	}

	if (save_sta) {
		shm_dbg("[%d][%d] success fifo in len %llu\n", instance, chan_id, size);
		osal_sema_up(&channel->sem_read);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		shm_dbg("[%d][%d] success fifo in len %llu\n", instance, chan_id, size);
	} else {
		shm_log_ratelimited(KERN_NOTICE, "[%d][%d] failed fifo in len %lu avail %u cnt %u.\n",
					instance, chan_id, size, avail, channel->datalink_rx.err_cb);
	}
	osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC receive data callback function
 *
 * @param[in] userdata: ipc instance shared memory information
 * @param[in] instance: ipc instance index
 * @param[in] chan_id: ipc channel index
 * @param[in] buf: ipc data buffer
 * @param[in] size: ipc data size
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void data_callback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	int32_t retval = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint64_t dump_len = 0;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;

	ipcfhal_ins = (struct ipc_shm_data_t *)userdata;
	shm_dbg("data callback:%d, ch:%d\n", ipcfhal_ins->instance, chan_id);

	retval = check_callback_param(ipcfhal_ins, instance, chan_id, buf, size);
	if (retval < 0) {
		shm_err("[x][x] %s(%d) check_callback_param failed\n",
			current->comm, task_pid_nr(current));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_release_buf;
	}

	if (ipcfhal_ins->tsdump == chan_id) {
		dev_print_timestamp("rx cb sta", (uint32_t)instance, (uint32_t)chan_id);
	}

	retval = put_data_tofifo(ipcfhal_ins, instance, chan_id, buf, size);
	if (retval < 0) {
		shm_dbg("[x][x] %s(%d) put_data_tofifo failed,"
			"instance:%d, chan_id:%d, buf:0x%p, size:0x%lx\n",
			current->comm, task_pid_nr(current),  instance, chan_id, buf, size);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_release_buf;
	}

	/* for debug */
	shm_dbg("rdump:%d, ch:%d\n", ipcfhal_ins->rdump, chan_id);
	if (ipcfhal_ins->rdump == chan_id) {
		if (0UL < ipcfhal_ins->dumplen && ipcfhal_ins->dumplen < size) {
			dump_len = (uint64_t)ipcfhal_ins->dumplen;
		}
		else {
			dump_len = size;
		}
		shm_info("[%d][%d] callback size %llu\n", instance, chan_id, size);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ipcf_dump_data("callback rx", buf, (int32_t)dump_len);
	}

	retval = hb_ipc_release_buf(instance, chan_id, buf);
	if (retval < 0) {
		shm_err("[%d][%d] %s(%d) failed to release %d.\n",
			instance, chan_id, current->comm, task_pid_nr(current), retval);
	}
	if (ipcfhal_ins->tsdump == chan_id) {
		dev_print_timestamp("rx cb end", (uint32_t)instance, (uint32_t)chan_id);
	}
	return;
err_release_buf:
	retval = hb_ipc_release_buf(instance, chan_id, buf);
	if (retval < 0) {
		shm_err("[x][x] %s(%d) ins[%d] ch[%d] failed to release %d.\n",
			current->comm, task_pid_nr(current),
			instance, chan_id, retval);
	}
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC check write parameter
 *
 * @param[in] data: ipc write data
 * @param[in] hal_file_chan: ipc dev file channel information
 * @param[in] buf: ipc data buffer
 * @param[in] count: ipc data size
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t check_write_param(struct ipcfhal_write_data_t *data, struct ipcfhal_file_chan_t *hal_file_chan,
				 const char __user * buf, size_t count)
{
	uint32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

	/* copy data info from user space write() */
	if ((0 == access_ok(buf, sizeof(struct ipcfhal_write_data_t))) ||
	    (count != sizeof(struct ipcfhal_write_data_t))) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		shm_err("[x][x] %s(%d) buf[0x%lx] is invalid or count[%lu] != size[%lu]\n",
			cur_comm, cur_pid, (uint64_t)buf, count, sizeof(struct ipcfhal_write_data_t));
		return -EINVAL;
	}

#if defined(IPC_LINUX_KERNEL)
	if (copy_from_user(data, (const uint8_t __user *)buf, count)) {
		shm_err("[x][x] %s(%d) copy_from_user failed, data fail\n",
			cur_comm, cur_pid);
		return -EPERM;
	}
#endif

	ins = (uint32_t)data->instance;
	ch = data->channel_id;
	/* param check */
	if (ins >= (uint32_t)IPCF_INS_NUM_MAX ||
	    ch >= (uint32_t)IPCF_CHAN_NUM_MAX) {
		shm_err("[x][x] %s(%d) ins[%u] out of [0, %u] or ch[%u] out of [0, %u].\n",
			cur_comm, cur_pid,
			ins, IPCF_INS_NUM_MAX,
			ch, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}

	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	if (hal_file_chan->instance != ins ||
	    hal_file_chan->channel_id != ch) {
		shm_err("[%u][%u] ipcfhal chan info[ins %u ch %u] not match with file info[ins %u ch %u]\n",
			hal_file_chan->instance, hal_file_chan->channel_id,
			ins, ch,
			hal_file_chan->instance, hal_file_chan->channel_id);
		return -EINVAL;
	}

	ipcfhal_ins = hal_file_chan->ipcfhal_ins;
	if (ipcfhal_ins == NULL) {
		shm_err("[x][x] %s(%d) get ipcfhal_ins failed\n",
			cur_comm, cur_pid);
		return -EINVAL;
	}

	if (ch >= ipcfhal_ins->num_chans) {
		shm_err("[%u][%u] %s(%d) ins[%u] ch[%u] out of [0, %u].\n",
			hal_file_chan->instance, hal_file_chan->channel_id,
			cur_comm, cur_pid,
			ins, ch, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC write data to buffer
 *
 * @param[in] data: ipc write data
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t write_data_tobuf(struct ipcfhal_write_data_t *data, struct ipc_shm_data_t *ipcfhal_ins)
{
	int32_t retval = 0;
	uint8_t *tx_buf = NULL;
	uint32_t dump_len = 0;
	uint32_t ins, ch, len;
	struct ipc_shm_channel_t *channel = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

	ins = (uint32_t)data->instance;
	ch = data->channel_id;
	len = data->len;
#if defined(IPC_QNX)
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	data->buffer = (uint64_t)data->data;
#endif

	channel = &ipcfhal_ins->channel[ch];
	if (osal_atomic_read(&channel->state) == 0) {
		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) channel is not enable.\n",
			ins, ch, cur_comm, cur_pid);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	retval = hb_ipc_acquire_buf((int32_t)ins, ch, len, &tx_buf);
	if (tx_buf == NULL || retval < 0) {
		channel->datalink_tx.err_acq++;
		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) can't obtain buf size %u from channel cnt %u.\n",
				ins, ch, cur_comm, cur_pid, len,
				channel->datalink_tx.err_acq);
		return -EAGAIN;
	}
#if defined(IPC_LINUX_KERNEL)
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (copy_from_user(tx_buf, (const uint8_t __user *)data->buffer, len)) {
		shm_err("[%u][%u] %s(%d) copy_from_user failed, buffer fail.\n",
				ins, ch, cur_comm, cur_pid);
		return -EPERM;
	}
#else
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	memcpy(tx_buf, (uint8_t*)data->buffer, len);
#endif

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	retval = hb_ipc_send((int32_t)ins, ch, tx_buf, len);
	if (retval < 0) {
		channel->datalink_tx.err_shm_tx++;
		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) tx size %u failed, ret %d cnt %u.\n",
				ins, ch, cur_comm, cur_pid, len, retval,
				channel->datalink_tx.err_shm_tx);
		return -EBADE;
	}
	channel->datalink_tx.packages++;
	channel->datalink_tx.datalen += len;

	/*for debug */
	if (ipcfhal_ins->wdump == (int32_t)ch) {
		shm_info("[%u][%u] tx size %u\n", ins, ch, len);
		if (0U < ipcfhal_ins->dumplen && ipcfhal_ins->dumplen < len) {
			dump_len = ipcfhal_ins->dumplen;
		}
		else {
			dump_len = len;
		}
		ipcf_dump_data("tx data", tx_buf, dump_len);
	}

	return retval;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC share memory write function
 *
 * @param[in] hal_file_chan: ipc dev file channel information
 * @param[in] buf: ipc data buffer
 * @param[in] count: ipc data size
 * @param[in] ppos: write position
 *
 * @return size of the data write successfully
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t _hal_ipc_shm_write(struct ipcfhal_file_chan_t *hal_file_chan, const char __user * buf,
				size_t count, loff_t *ppos)
{
	int32_t retval = 0;
#if defined(IPC_LINUX_KERNEL)
	struct ipcfhal_write_data_t data = {0};
#endif
	struct ipcfhal_write_data_t *pdata = NULL;
	uint32_t ins, ch, len;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	struct ipc_shm_channel_t *channel = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

#if defined(IPC_LINUX_KERNEL)
	pdata = &data;
#elif defined(IPC_QNX)
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	pdata = (struct ipcfhal_write_data_t *)buf;
#endif

	retval = check_write_param(pdata, hal_file_chan, buf, count);
	if (retval < 0) {
		shm_err("[x][x] %s(%d) check_write_param failed\n",
			cur_comm, cur_pid);
		return retval;
	}

	ins = (uint32_t)pdata->instance;
	ch = pdata->channel_id;
	len = pdata->len;

	ipcfhal_ins = hal_file_chan->ipcfhal_ins;
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	channel = &ipcfhal_ins->channel[ch];
	if (ipcfhal_ins->tsdump == (int32_t)ch) {
		dev_print_timestamp("tx wt sta", ins, ch);
	}
	/* write buf, need lock TX Buffer */
	osal_mutex_lock( &channel->txbuf_lock);
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	retval = write_data_tobuf(pdata, ipcfhal_ins);
	if (retval < 0) {
		shm_err("[%u][%u] %s(%d) write_data_tobuf failed\n",
			ins, ch, cur_comm, cur_pid);
		osal_mutex_unlock( &channel->txbuf_lock);
		return retval;
	}
	osal_mutex_unlock( &channel->txbuf_lock);
	if (ipcfhal_ins->tsdump == (int32_t)ch) {
		dev_print_timestamp("tx wt end", ins, ch);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	shm_dbg("[%u][%u] %s(%d) tx size %u success, ret %d.\n",
			ins, ch, cur_comm, cur_pid, len, retval);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return len;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC check read parameter
 *
 * @param[in] data: ipc write data
 * @param[in] hal_file_chan: ipc dev file channel information
 * @param[in] buf: ipc data buffer
 * @param[in] count: ipc data size
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t check_read_param(struct ipcfhal_read_data_t *data, struct ipcfhal_file_chan_t *hal_file_chan,
				char __user *buf, size_t count)
{
	uint32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct ipcfhal_read_data_t *usr_data = (struct ipcfhal_read_data_t *)buf;

	/* copy data info from user space write() */
	if ((0 == access_ok(buf, sizeof(struct ipcfhal_read_data_t))) ||
	    (count != sizeof(struct ipcfhal_read_data_t))) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		shm_err("[x][x] %s(%d) buf[0x%lx] is invalid or count[%lu] != size[%lu]\n",
			cur_comm, cur_pid, (uint64_t)buf, count, sizeof(struct ipcfhal_read_data_t));
		return -EINVAL;
	}

#if defined(IPC_LINUX_KERNEL)
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (copy_from_user(data, (const uint8_t __user *)buf, count)) {
		shm_err("[x][x] [%s %d] copy_from_user failed, data fail\n",
			cur_comm, cur_pid);
		return -EPERM;
	}
#endif

	shm_dbg("usr_data:ins:%d, ch:%d\n", usr_data->instance, usr_data->channel_id);

	ins = (uint32_t)data->instance;
	ch = data->channel_id;
#if defined(IPC_QNX)
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	data->buffer = (uint64_t)data->data;
#endif

	/* param check */
	if (ins >= (uint32_t)IPCF_INS_NUM_MAX ||
	    ch >= (uint32_t)IPCF_CHAN_NUM_MAX) {
		shm_err("[x][x] %s(%d) ins[%u] out of [0, %u] or ch[%u] out of [0, %u].\n",
			cur_comm, cur_pid,
			ins, IPCF_INS_NUM_MAX,
			ch, IPCF_CHAN_NUM_MAX);
		return -EINVAL;
	}

	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}

	if (hal_file_chan->instance != ins ||
	    hal_file_chan->channel_id != ch) {
		shm_err("[%u][%u] ipcfhal chan info[ins %u ch %u] not match with file info[ins %u ch %u]\n",
			hal_file_chan->instance, hal_file_chan->channel_id,
			ins, ch,
			hal_file_chan->instance, hal_file_chan->channel_id);
		return -EINVAL;
	}

	ipcfhal_ins = hal_file_chan->ipcfhal_ins;
	if (ipcfhal_ins == NULL) {
		shm_err("[%u][%u] %s(%d) get ipcfhal_ins failed\n",
			hal_file_chan->instance, hal_file_chan->channel_id,
			cur_comm, cur_pid);
		return -EINVAL;
	}

	if (ch >= ipcfhal_ins->num_chans) {
		shm_err("[%u][%u] %s(%d) ins[%u] ch[%u] out of [0, %d].\n",
			hal_file_chan->instance, hal_file_chan->channel_id,
			cur_comm, cur_pid,
			ins, ch, ipcfhal_ins->num_chans);
		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC read data to buffer
 *
 * @param[in] data: ipc read data information
 * @param[in] ipcfhal_ins: ipc instance shared memory information
 *
 * @retval "=0": success
 * @retval "<0": failure
 * @retval ">0": size of the data read
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t read_data_tobuf(struct ipcfhal_read_data_t *data, struct ipc_shm_data_t *ipcfhal_ins)
{
	int32_t retval = 0;
	uint64_t frame_len = 0;
	uint32_t copied = 0;
	uint32_t ins, ch, len;
	struct ipc_shm_channel_t *channel = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

	ins = (uint32_t)data->instance;
	ch = data->channel_id;
	len = data->len;
	channel = &ipcfhal_ins->channel[ch];
	/* channel state check */
	if (osal_atomic_read(&channel->state) == 0) {
		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) channel is not enable.\n",
				ins, ch, cur_comm, cur_pid);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	// if (!osal_fifo_out_peek(&channel->rxfifo_len, &frame_len, sizeof(frame_len))) {
	// 	shm_err("[%u][%u] %s(%d) rx fifo no data.\n",
	// 		ins, ch, cur_comm, cur_pid);
	// 	return -EINVAL;
	// }
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (!osal_fifo_out(&channel->rxfifo_len, &frame_len, sizeof(frame_len))) {
		shm_err("[%u][%u] %s(%d) get rx fifo len failed.\n",
			ins, ch, cur_comm, cur_pid);
		return -EFAULT;
	}

	if (len < frame_len) {
		// for (uint32_t i = 0; i < frame_len; i++) {
		// 	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		// 	kfifo_skip(&channel->rxfifo_data);
		// }
		osal_fifo_skip_n(&channel->rxfifo_data, (uint32_t)frame_len);

		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) rx fifo data len too long, throw it,\n\
				data.len[%u] < frame_len[%lu].\n",
				ins, ch, cur_comm, cur_pid,
				len, frame_len);
		return -EMSGSIZE;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	retval = osal_fifo_copy_to_user(&channel->rxfifo_data, (char __user *)data->buffer, frame_len, &copied);
	return (retval < 0) ? retval : (int32_t)copied;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC share memory read function
 *
 * @param[in] hal_file_chan: ipc dev file channel information
 * @param[out] buf: ipc data buffer
 * @param[in] count: ipc data size
 * @param[in] ppos: read position
 *
 * @return size of the data read
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t _hal_ipc_shm_read(struct ipcfhal_file_chan_t *hal_file_chan, char __user *buf,
				size_t count, loff_t *ppos)
{
	int32_t retval = 0;
#if defined(IPC_LINUX_KERNEL)
	struct ipcfhal_read_data_t data = {0,0,0,0,0,0};
#endif
	struct ipcfhal_read_data_t *pdata = NULL;
	uint32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	struct ipc_shm_channel_t *channel = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

#if defined(IPC_LINUX_KERNEL)
	pdata = &data;
#elif defined(IPC_QNX)
	pdata = (struct ipcfhal_read_data_t *)buf;
#endif

	retval = check_read_param(pdata, hal_file_chan, buf, count);
	if (retval < 0) {
		shm_err("[x][x] %s(%d) check_read_param failed\n",
			cur_comm, cur_pid);
		return retval;
	}

	ins = (uint32_t)pdata->instance;
	ch = pdata->channel_id;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_ins = hal_file_chan->ipcfhal_ins;
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	channel = &ipcfhal_ins->channel[ch];
	if (ipcfhal_ins->tsdump == (int32_t)ch) {
		dev_print_timestamp("rx rd sta", ins, ch);
	}
	/* channel state check */
	if (osal_atomic_read(&channel->state) == 0) {
		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) channel is not enable.\n",
				ins, ch, cur_comm, cur_pid);
		return -EINVAL;
	}

	if (ipcfhal_ins->tsdump == (int32_t)ch) {
		dev_print_timestamp("rx sm sta", ins, ch);
	}
	if (unlikely(pdata->timeout == 0)) {
#if defined(IPC_LINUX_KERNEL)
		if (down_trylock(&channel->sem_read)) {
			return -EAGAIN;
		}
#elif defined(IPC_QNX)
		if (sem_trywait((sem_t *)&channel->sem_read)) {
			return -EAGAIN;
		}
#endif
	} else if (unlikely(pdata->timeout < 0)) {
		if (osal_sema_down_interruptible(&channel->sem_read)) {
			return -ERESTART;
		}
	} else {
		pdata->timeout = pdata->timeout > IPCF_TIMEOUT_MAX ? IPCF_TIMEOUT_MAX : pdata->timeout;
		// pdata->timeout *= 10;
		shm_dbg("osal_sema_down_timeout: time:%u\n", pdata->timeout);

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (osal_sema_down_timeout(&channel->sem_read, (uint32_t)pdata->timeout)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			shm_dbg("[%u][%u] %s(%d) read timeout %d.\n",
				ins, ch, cur_comm,
				cur_pid, pdata->timeout);
			return -ETIMEDOUT;
		}
	}

	if (ipcfhal_ins->tsdump == (int32_t)ch) {
		dev_print_timestamp("rx sm end", ins, ch);
	}
	// get frame len from len_fifo
	osal_mutex_lock(&channel->channel_lock);
	retval = read_data_tobuf(pdata, ipcfhal_ins);
	if (retval < 0) {
		shm_err("[%u][%u] %s(%d) read_data_tobuf failed\n",
			ins, ch, cur_comm, cur_pid);
		osal_mutex_unlock( &channel->channel_lock);
		return retval;
	}
	osal_mutex_unlock(&channel->channel_lock);

	if (ipcfhal_ins->tsdump == (int32_t)ch) {
		dev_print_timestamp("rx rd end", ins, ch);
	}
	shm_dbg("[%u][%u] %s(%d) channel thread priority:\n"
		"static_prio[%d] normal_prio[%d] rt_priority[%d].\n",
		ins, ch, cur_comm, cur_pid,
		current->static_prio, current->normal_prio, current->rt_priority);

	return retval;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Check version function for ioctl
 *
 * @param[in] pver: ipc code version information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ioctl_check_version(struct ipcf_ver_check_info __user* pver)
{
	int32_t ret = 0;
	struct ipcf_ver_check_info ver = {
		.major = IPCF__VER_MAJOR,
		.minor = IPCF__VER_MINOR,
	};

	shm_dbg("ioctl check version\n");

	if (0 == access_ok(pver, sizeof(struct ipcf_ver_check_info))) {
		shm_err("[x][x] pver is invalid\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = copy_to_user(pver, &ver, sizeof(struct ipcf_ver_check_info));
	if (ret < 0) {
		shm_err("[x][x] copy_to_user failed, error: %d\n", ret);
		return -EFAULT;
	}

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Enable channel function for ioctl
 *
 * @param[in] arg: information from app
 * @param[in] hal_file_chan: ipc dev file channel information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ioctl_enable_channel(unsigned long arg, struct ipcfhal_file_chan_t *hal_file_chan)
{
	int32_t	retval = 0;
	struct ipc_shm_data_t * ipcfhal_ins = NULL;
	struct ioc_chan_cfg_en chn_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (copy_from_user((void *)&chn_cfg, (void __user *)arg, sizeof(chn_cfg))) {
		shm_err("[%u][x] %s(%d) ioctl enable ipcf message invalid\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current));
		return -EFAULT;
	}

	shm_dbg("copy_from_user: instance:%u, channel_id:%u, fifo_size:%x, fifo_type:%x\n",
			chn_cfg.instance, chn_cfg.channel_id, chn_cfg.fifo_size, chn_cfg.fifo_type);

	/* param check */
	ipcfhal_ins = get_ipcfhal_ins_byins(hal_file_chan->ipcfhal_dev,
				chn_cfg.instance, chn_cfg.channel_id);
	if (ipcfhal_ins == NULL) {
		shm_err("[%u][x] %s(%d) get_ipcfhal_ins_byins failed\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current));
		return -EINVAL;
	}

	retval = hal_channel_manage_init(ipcfhal_ins,
					chn_cfg.channel_id, chn_cfg.fifo_size,
					chn_cfg.fifo_type);
	if (retval < 0) {
		shm_err("[%u][x] %s(%d) enable ins[%d] ch[%d] manage init failed, ret %d.\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current),
			chn_cfg.instance, chn_cfg.channel_id, retval);
		return retval;
	}

	/* init hal_file_chan member by chn_cfg value*/
	hal_file_chan->instance = chn_cfg.instance;
	hal_file_chan->channel_id = chn_cfg.channel_id;
	hal_file_chan->ipcfhal_ins = ipcfhal_ins;

	return retval;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Disable channel function for ioctl
 *
 * @param[in] arg: information from app
 * @param[in] hal_file_chan: ipc dev file channel information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ioctl_disable_channel(unsigned long arg, struct ipcfhal_file_chan_t *hal_file_chan)
{
	int32_t	retval = 0;
	struct ipc_shm_data_t * ipcfhal_ins = NULL;
	struct ioc_chan_cfg_dis chn_cfg;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (copy_from_user((void *)&chn_cfg, (void __user *)arg, sizeof(chn_cfg))) {
		shm_err("[%u][x] %s(%d) ioctl disable ipcf message invalid\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current));
		return -EFAULT;
	}

	/* param check */
	if (hal_file_chan->instance != chn_cfg.instance ||
		hal_file_chan->channel_id != chn_cfg.channel_id) {
		shm_err("[%u][x] ipcfhal chan info[ins %u ch %u] not match with file info[ins %u ch %u]\n",
			hal_file_chan->instance, chn_cfg.instance, chn_cfg.channel_id,
			hal_file_chan->instance, hal_file_chan->channel_id);
		return -EFAULT;
	}

	ipcfhal_ins = hal_file_chan->ipcfhal_ins;
	if (ipcfhal_ins == NULL) {
		shm_err("[%u][x] %s(%d) ipcfhal_ins failed\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current));
		return  -EINVAL;
	}

	retval = hal_channel_manage_free(ipcfhal_ins, chn_cfg.channel_id);
	if (retval < 0) {
		shm_err("[%u][x] %s(%d) disable channel %u manage free failed, ret %d.\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current), chn_cfg.channel_id, retval);
	}

	/* deinit hal_file_chan member*/
	hal_file_chan->instance = IPCF_INS_NUM_MAX ;
	hal_file_chan->channel_id = IPCF_CHAN_NUM_MAX;
	hal_file_chan->ipcfhal_ins = NULL;

	return retval;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Dispatch function for ioctl
 *
 * @param[in] hal_file_chan: ipc dev file channel information
 * @param[in] cmd: ioctl command from app
 * @param[in] arg: information from app
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static long _hal_ipc_shm_ioctl(struct ipcfhal_file_chan_t *hal_file_chan, uint32_t cmd, unsigned long arg)
{
	int32_t	retval = 0;

	if (hal_file_chan->ipcfhal_dev == NULL) {
		shm_err("[x][x] ipcfhal file get ipcfhal_dev failed\n");
		return -EFAULT;
	}

	switch (cmd) {
	/* read requests */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case IPCF_IO_MASK_CHANNEL_CONFIG: {
		osal_mutex_lock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		shm_dbg("ioctl IPCF_IO_MASK_CHANNEL_CONFIG:0x%x\n", IPCF_IO_MASK_CHANNEL_CONFIG);
		retval = ioctl_enable_channel(arg, hal_file_chan);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case IPCF_IO_MASK_CHANNEL_DISABLE: {
		osal_mutex_lock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		shm_dbg("ioctl IPCF_IO_MASK_CHANNEL_DISABLE:0x%x\n", IPCF_IO_MASK_CHANNEL_DISABLE);
		retval = ioctl_disable_channel(arg, hal_file_chan);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case IPCF_IO_CHECK_VERSION: {
		osal_mutex_lock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		shm_dbg("ioctl IPCF_IO_CHECK_VERSION:0x%x\n", IPCF_IO_CHECK_VERSION);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ioctl_check_version((struct ipcf_ver_check_info __user *)arg);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		break;
	}

	case IPCF_IO_DATA_READ: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		char *buf = (char*)arg;
		size_t nbytes = sizeof(struct ipcfhal_read_data_t);
		shm_dbg("ioctl IPCF_IO_DATA_READ:0x%x\n", IPCF_IO_DATA_READ);

		retval = (int32_t)_hal_ipc_shm_read(hal_file_chan, buf, nbytes, NULL);
		shm_dbg("read ioctl ret:%ld bytes\n", retval);

		break;
	}

	case IPCF_IO_DATA_WRITE: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		char *buf = (char*)arg;
		size_t nbytes = sizeof(struct ipcfhal_write_data_t);
		shm_dbg("ioctl IPCF_IO_DATA_WRITE:0x%x\n", IPCF_IO_DATA_WRITE);

		retval = (int32_t)_hal_ipc_shm_write(hal_file_chan, buf, nbytes, NULL);
		shm_dbg("write ioctl ret:%lu bytes\n", retval);

		break;
	}

	default:
		shm_err("[%u][x] %s(%d) invalide ioctl %u\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current), cmd);
		break;
	}

	return (long)retval;
}

#if defined(IPC_LINUX_KERNEL)
static ssize_t hal_ipc_shm_write(struct file *filp, const char __user * buf,
				size_t count, loff_t *ppos)
{
	ssize_t retval = 0;
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)filp->private_data;

	retval = _hal_ipc_shm_write(hal_file_chan, buf, count, ppos);

	return retval;
}

static ssize_t hal_ipc_shm_read(struct file *filp, char __user *buf,
				size_t count, loff_t *ppos)
{
	ssize_t retval = 0;
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)filp->private_data;

	retval = _hal_ipc_shm_read(hal_file_chan, buf, count, ppos);

	return retval;
}

static long hal_ipc_shm_ioctl(struct file *filp, uint32_t cmd, unsigned long arg)
{
	long retval = 0;
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;

	/* Check type and command number */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (_IOC_TYPE(cmd) != IPCF_IOC_MAGIC)
		return -ENOTTY;

	if (filp->private_data == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)filp->private_data;

	retval = _hal_ipc_shm_ioctl(hal_file_chan, cmd, arg);

	return retval;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hal_ipc_shm_open(struct inode *inode, struct file *filp)
{
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;
	struct ipcfhal_res_t *ipcfhal_dev = NULL;;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ipcfhal_dev = (struct ipcfhal_res_t *)container_of(inode->i_cdev,
			struct ipcfhal_res_t, hal_cdev);
	if (ipcfhal_dev == NULL) {
		shm_err("[x][x] ipcfhal file get inode cdev failed\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)osal_kzalloc(sizeof(struct ipcfhal_file_chan_t),
							GFP_KERNEL);
	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file osal_kzalloc hal_file_chan failed\n");
		return -ENOMEM;
	}

	/* init hal_file_chan member is invalid value*/
	hal_file_chan->instance = IPCF_INS_NUM_MAX ;
	hal_file_chan->channel_id = IPCF_CHAN_NUM_MAX;
	hal_file_chan->ipcfhal_ins = NULL;
	hal_file_chan->ipcfhal_dev = ipcfhal_dev;
	filp->private_data = (void *)hal_file_chan;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hal_ipc_shm_release(struct inode *inode, struct file *filp)
{
	int32_t	retval = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct ipcfhal_file_chan_t * hal_file_chan = (struct ipcfhal_file_chan_t *)filp->private_data;

	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}

	if (hal_file_chan->ipcfhal_ins != NULL) {
		retval = hal_channel_manage_free(hal_file_chan->ipcfhal_ins, hal_file_chan->channel_id);
		if (retval < 0) {
			shm_err("[%u][%u] ipcfhal disable manage free failed, ret %d.\n",
				hal_file_chan->instance, hal_file_chan->channel_id, retval);
		}
	}

	osal_kfree(filp->private_data);
	filp->private_data = NULL;

	return retval;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct file_operations hal_ipc_shm_flops = {
	.owner = THIS_MODULE,
	.write = hal_ipc_shm_write,
	.read  = hal_ipc_shm_read,
	.unlocked_ioctl = hal_ipc_shm_ioctl,
	.llseek = no_llseek,
	.open = hal_ipc_shm_open,
	.release = hal_ipc_shm_release,
};

static int32_t init_ipcfhal_chrdev(struct ipcfhal_res_t *ipcfhal_dev)
{
	int32_t ret = 0;

	/* Register ipcfhal char device*/
	// Allocate device numbers
	ret = alloc_chrdev_region(&ipcfhal_dev->dev_num, 0, 1, IPCF_CHRDEV_NAME);
	if (ret < 0) {
		shm_err("[x][x] IPCF char device ipcdrv register failed\n");
		return ret;
	}

	// Initialize cdev structure
	cdev_init(&ipcfhal_dev->hal_cdev, &hal_ipc_shm_flops);

	// Add cdev to kernel
	ret = cdev_add(&ipcfhal_dev->hal_cdev, ipcfhal_dev->dev_num, 1);
	if (ret < 0) {
		shm_err("[x][x] IPCF char device ipcdrv add failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_cdev;
	}

	// Create class and device
	ipcfhal_dev->chr_class = class_create(THIS_MODULE, IPCF_CHRDEV_NAME);
	if (IS_ERR(ipcfhal_dev->chr_class)) {
		shm_err("[x][x] IPCF creat ipcdrv class failed\n");
		ret = (int32_t)PTR_ERR(ipcfhal_dev->chr_class);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_class;
	}

	ipcfhal_dev->chr_dev = device_create(ipcfhal_dev->chr_class, NULL,
				ipcfhal_dev->dev_num, NULL, IPCF_CHRDEV_NAME);
	if (IS_ERR(ipcfhal_dev->chr_dev)) {
		shm_err("[x][x] IPCF creat ipcdrv device failed\n");
		ret = (int32_t)PTR_ERR(ipcfhal_dev->chr_dev);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_device;
	}

	return ret;

err_device:
	class_destroy(ipcfhal_dev->chr_class);
err_class:
	cdev_del(&ipcfhal_dev->hal_cdev);
err_cdev:
	unregister_chrdev_region(ipcfhal_dev->dev_num, 1);
	return ret;
}

#elif defined(IPC_QNX)
static int hal_ipc_shm_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	shm_err("IPCF on QNX donot support read or write, please use ioctl.\n");
	return EIO;

#if 0
	int32_t ret;
	char *buf, tmp_buf = NULL;
	size_t  nbytes;
	size_t  retval = 0;
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;

	ret = iofunc_write_verify(ctp, msg, (iofunc_ocb_t*)ocb, NULL);
	if (ret != EOK) {
		return ret;
	}

	if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
		shm_dbg("write error return ENOSYS\n");
		return ENOSYS;
	}

	nbytes = _IO_WRITE_GET_NBYTES(msg);
	if (nbytes <= 0) {
		_IO_SET_WRITE_NBYTES(ctp, 0);
		return _RESMGR_NPARTS(0);
	}

	shm_dbg("write size:%lu bytes\n", nbytes);

	/* check if message buffer is too short */
	if ((sizeof(msg->i) + nbytes) > ctp->msg_max_size) {
		tmp_buf = malloc(nbytes);
		if (tmp_buf == NULL) {
			return ENOMEM;
		}

		ret = resmgr_msgread(ctp, tmp_buf, nbytes, sizeof(msg->i));
		if (ret < 0) {
			free(tmp_buf);
			return ret;
		}

		buf = tmp_buf;
	} else {
		buf = ((uint8_t *)msg) + sizeof(msg->i);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)ocb->reserved;

	retval = _hal_ipc_shm_write(hal_file_chan, buf, nbytes, NULL);

	if (tmp_buf != NULL) {
		free(tmp_buf);
	}

	if (retval == 0) {
		return EAGAIN;
	}

	if (retval > 0) {
		shm_dbg("write ret:%lu bytes\n", retval);
		_IO_SET_WRITE_NBYTES(ctp, retval);
		return EOK;
	}

	return EIO;
#endif
}

static int hal_ipc_shm_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	shm_err("IPCF on QNX donot support read or write, please use ioctl.\n");
	return EIO;

#if 0
	int32_t ret = 0;
	char *buf = NULL;
	int nbytes = 0;
	ssize_t retval = 0;
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;

	shm_dbg("read\n");

	/* Verify a client's read access to a resource */
	ret = iofunc_read_verify(ctp, msg, ocb, NULL);
	if (ret != EOK) {
		return ret;
	}

	if (msg->i.nbytes < sizeof(struct ipcfhal_read_data_t)) {
		shm_err("Read buf too small (%d). Read buf need at least %d bytes!",
				msg->i.nbytes, sizeof(struct ipcfhal_read_data_t));
				return ERANGE;
	}

	/* check if message buffer is too short */
	nbytes = msg->i.nbytes;
	if (nbytes > ctp->msg_max_size) {
		nbytes = ctp->msg_max_size;
	}
	buf = (uint8_t *)msg;

	shm_dbg("read nbytes:0x%x\n", nbytes);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)ocb->reserved;

	retval = _hal_ipc_shm_read(hal_file_chan, buf, nbytes, NULL);
	if (retval >= 0) {
		_IO_SET_READ_NBYTES(ctp, retval);
		return _RESMGR_PTR(ctp, buf, retval);
	}

	return EIO;
#endif
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Ioctl function register for ipc resmgr
 *
 * @param[in] ctp: ipc resmgr context pointer
 * @param[in] msg: ipc ioctl message
 * @param[in] ocb: ipc open control block
 *
 * @retval ">=0": resmgr return value pointer
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int hal_ipc_shm_ioctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	long retval = 0;
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;
	uint16_t d_size;
	int ret = 0;
	iofunc_attr_t *ioattr = NULL;

	shm_dbg("ioctl\n");

	retval = iofunc_devctl_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (retval != _RESMGR_DEFAULT) {
		shm_err("iofunc devctrl failed\n");
		return (int)retval;
	}

	if (ocb->reserved == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)ocb->reserved;
	ioattr = &(hal_file_chan->ipcfhal_dev->osdev.attr_base);

	shm_dbg("ioctl: cmd:0x%x\n", msg->i.dcmd);

	ret = iofunc_attr_unlock(ioattr);
	if (ret != EOK)
		osal_pr_err("iofunc_attr_unlock failed\n");

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	retval = _hal_ipc_shm_ioctl(hal_file_chan, (uint32_t)msg->i.dcmd, (uint64_t)_DEVCTL_DATA((msg->i)));

	ret = iofunc_attr_lock(ioattr);
	if (ret != EOK)
		osal_pr_err("iofunc_attr_lock failed\n");

	d_size = (uint16_t)msg->i.nbytes;

	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = (int)retval;
	msg->o.nbytes = d_size;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Open function register for ipc resmgr
 *
 * @param[in] ctp: ipc resmgr context pointer
 * @param[in] msg: ipc ioctl message
 * @param[in] handle: ipc resmgr handle
 * @param[in] extra: ipc open extra information
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hal_ipc_shm_open(resmgr_context_t *ctp, io_open_t *msg,
		RESMGR_HANDLE_T *handle, void *extra)
{
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct os_dev *dev = (struct os_dev *)container_of(handle, struct os_dev, attr_base);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct ipcfhal_res_t *ipcfhal_dev = (struct ipcfhal_res_t *)container_of(dev,
								 struct ipcfhal_res_t, osdev);
	iofunc_ocb_t *ocb;
	int32_t ret;

	shm_dbg("open...\n");

	if (ipcfhal_dev == NULL) {
		shm_err("[x][x] ipcfhal file get inode cdev failed\n");
		return EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	ocb = (iofunc_ocb_t *)calloc (1, sizeof(iofunc_ocb_t));
	if (ocb == NULL) {
		shm_err("Can't bpu user ocb  mem");
		return ENOMEM;
	}

	ret = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ocb);
		shm_err("Attach ocb Failed!!\n");
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)osal_kzalloc(sizeof(struct ipcfhal_file_chan_t),
							GFP_KERNEL);
	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file osal_kzalloc hal_file_chan failed\n");
		return ENOMEM;
	}

	/* init hal_file_chan member is invalid value*/
	hal_file_chan->instance = IPCF_INS_NUM_MAX ;
	hal_file_chan->channel_id = IPCF_CHAN_NUM_MAX;
	hal_file_chan->ipcfhal_ins = NULL;
	hal_file_chan->ipcfhal_dev = ipcfhal_dev;

	ocb->reserved = (void *)hal_file_chan;

	shm_dbg("open success\n");

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief Release function register for ipc resmgr
 *
 * @param[in] ctp: ipc resmgr context pointer
 * @param[in] reserved: reserved information
 * @param[in] ocb: ipc open control block
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hal_ipc_shm_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	int32_t	retval = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct ipcfhal_file_chan_t * hal_file_chan = (struct ipcfhal_file_chan_t *)ocb->reserved;

	shm_dbg("release\n");

	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}

	if (hal_file_chan->ipcfhal_ins != NULL) {
		retval = hal_channel_manage_free(hal_file_chan->ipcfhal_ins, hal_file_chan->channel_id);
		if (retval < 0) {
			shm_err("[%u][%u] ipcfhal disable manage free failed, ret %d.\n",
				hal_file_chan->instance, hal_file_chan->channel_id, retval);
		}
	}

	osal_kfree(ocb->reserved);
	ocb->reserved = NULL;

	iofunc_ocb_detach(ctp, ocb);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ocb);

	return retval;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_ipc_common_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
	int rc = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct ipcfhal_file_chan_t * hal_file_chan = (struct ipcfhal_file_chan_t *)ocb->reserved;
	uint32_t ins, ch;
	struct ipc_shm_channel_t *channel;
	unsigned long spinlock_flags = 0;

	rc = iofunc_unblock_default(ctp, msg, ocb);

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (rc != _RESMGR_DEFAULT) {
		return rc;
	}

	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}

	ins = hal_file_chan->instance;
	ch = hal_file_chan->channel_id;
	channel = &hal_file_chan->ipcfhal_ins->channel[ch];
	shm_info("[%u][%u] ipcfhal unblock up sem\n", ins, ch);
	/* Judge whether channel has free*/
	osal_spin_lock_irqsave(&channel->rxfifo_lock, &spinlock_flags);
	if (osal_atomic_read(&channel->state) == 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		shm_err("[%u][%u] channel is not enable\n", ins, ch);
		osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
		return -EINVAL;
	}
	osal_sema_up(&channel->sem_read);
	osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
	shm_info("[%u][%u] ipcfhal unblock exit\n", ins, ch);

	return EOK;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC char device initialization
 *
 * @param[in] ipcfhal_dev: ipc instance device
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t init_ipcfhal_chrdev(struct ipcfhal_res_t *ipcfhal_dev)
{
	struct os_dev *dev = &ipcfhal_dev->osdev;
	char dev_path[OS_DEV_NAME_LEN + 8];
	thread_pool_attr_t pool_attr;
	thread_pool_t *tpp;

	if (-1 == ThreadCtl(_NTO_TCTL_IO, NULL)) {
		(void)osal_pr_err("[%s]: ThreadCtl failed\n", __func__);
		return -EIO;
	}

	if (name_attach(NULL, IPCF_CHRDEV_NAME, 0) == NULL) {
		(void)osal_pr_err("[%s] device '%s' attach error\n", __func__, IPCF_CHRDEV_NAME);
		return -EIO;
	}

	dev->dpp = dispatch_create();
	if (dev->dpp == NULL) {
		(void)osal_pr_err("[%s] dispatch_create error", __func__);
		return -EINVAL;
	}

	iofunc_func_init((uint32_t)_RESMGR_CONNECT_NFUNCS, &dev->connect_funcs,
					(uint32_t)_RESMGR_IO_NFUNCS, &dev->io_funcs);

	dev->connect_funcs.open = hal_ipc_shm_open;
	dev->io_funcs.read = hal_ipc_shm_read;
	dev->io_funcs.write = hal_ipc_shm_write;
	dev->io_funcs.devctl = hal_ipc_shm_ioctl;
	dev->io_funcs.close_ocb = hal_ipc_shm_release;
	dev->io_funcs.unblock = hal_ipc_common_unblock;

	snprintf(dev_path, sizeof(dev_path), "/dev/%s", IPCF_CHRDEV_NAME);

	memset(&dev->resmgr_attr, 0, sizeof(dev->resmgr_attr));
	dev->resmgr_attr.nparts_max = 1;
	dev->resmgr_attr.msg_max_size = IPCF_MAX_MSG_SIZE;

	iofunc_attr_init(&dev->attr_base, (uint32_t)S_IFCHR | (uint32_t)0666, NULL, NULL);

	dev->device_id = resmgr_attach(dev->dpp, &dev->resmgr_attr, dev_path, _FTYPE_ANY, 0,
				&dev->connect_funcs, &dev->io_funcs, &dev->attr_base);
	if (dev->device_id < 0) {
		dispatch_destroy(dev->dpp);
		(void)osal_pr_err("[%s] resmgr_attach %s error: %d\n", __func__, dev_path, dev->device_id);
		return -EACCES;
	}

	memset(&pool_attr, 0, sizeof(pool_attr));
	pool_attr.handle = dev->dpp;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_alloc = (void *)dispatch_context_alloc;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.block_func = (void *)dispatch_block;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.unblock_func = (void *)dispatch_unblock;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.handler_func = (void *)dispatch_handler;
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	pool_attr.context_free = (void *)dispatch_context_free;
	pool_attr.lo_water = 2;
	pool_attr.hi_water = 10;
	pool_attr.increment = 1;
	pool_attr.maximum = 50;

	/* allocate a thread pool handle */
	if((tpp = thread_pool_create(&pool_attr,
	                             POOL_FLAG_USE_SELF)) == NULL) {
		shm_err("Unable to initialize thread pool.\n");
		dispatch_destroy(dev->dpp);
		return -EFAULT;
	}

	shm_info("thread pool create success. start...\n");

	/* start the threads, will not return */
	thread_pool_start(tpp);

	shm_info("thread pool start OK!\n");

	return 0;
}
#endif

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC device resource get function
 *
 * @param[in] pdev: ipc platform device
 * @param[in] ipcfhal_node: ipc device node in device tree
 * @param[in] ipcfhal_dev: ipc instance device
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t get_ipcfhal_dev_resource(struct platform_device *pdev,
		     struct device_node *ipcfhal_node,
		     struct ipcfhal_res_t *ipcfhal_dev)
{
	int32_t ret = 0;
	struct device *dev = &pdev->dev;
	int32_t num_ins = 0;
	struct property *prop;
	uint32_t *ipc_ins_data;
	int32_t count;
	struct device_node *ipc_node;
	struct ipc_shm_channel_t *usr_ch = NULL;
	uint32_t instance = 0;
	uint32_t num_chans = 0;
	uint32_t num_bufs = 0;
	uint32_t buf_size = 0;
	struct ipc_pool_info pools;
	struct ipc_channel_info *chans = NULL;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	struct ipc_instance_cfg ipchal_usercfg = {
		.timeout = 0,
		.trans_flags = 0,
		.custom_cfg = {
			.data_local_addr = 0,
			.data_remote_addr = 0,
			.data_size = 0,
			.ctrl_local_addr = 0,
			.ctrl_remote_addr = 0,
			.ctrl_size = 0,
		},
	};

	prop = of_find_property(ipcfhal_node, "ipc-ins", NULL);
	if (prop == NULL) {
		shm_err("[x][x] ipc-ins property not found\n");
		of_node_put(ipcfhal_node);
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ipc_ins_data= (uint32_t *)prop->value;
	count = prop->length / (int32_t)sizeof(uint32_t);
	num_ins = count / (int32_t)DTS_ELE_NUM;
	if (num_ins <= 0) {
		shm_err("[x][x] Failed to find ipc-ins property, ret: %d\n", num_ins);
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ipcfhal_ins = (struct ipc_shm_data_t *)osal_kzalloc(
			(int64_t)sizeof(*ipcfhal_ins) * (int64_t)num_ins, GFP_KERNEL);
	if (ipcfhal_ins == NULL) {
		shm_err("[x][x] ipcfhal_ins alloc failed\n");
		return -ENOMEM;
	}

	ipcfhal_dev->dev = dev;
	ipcfhal_dev->num_ins = num_ins;
	ipcfhal_dev->ipcfhal_ins = ipcfhal_ins;
#if defined(IPC_LINUX_KERNEL)
	INIT_RADIX_TREE(&ipcfhal_dev->ipcfhal_tree, GFP_KERNEL);
#endif
	osal_mutex_init(&ipcfhal_dev->ioctl_lock);
	for (int32_t i = 0; i < num_ins; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		ipc_node = of_find_node_by_phandle(be32_to_cpup(ipc_ins_data +
				i * (int32_t)DTS_ELE_NUM + (int32_t)DTS_IPC_INS));
		if (ipc_node == NULL) {
			shm_err("[x][x] ipc_instance not found dev node, dts_node = %d\n",
				ipc_ins_data[i * (int32_t)DTS_ELE_NUM]);
			continue;
		}

		ret = of_device_is_compatible(ipc_node, "hobot,hobot-ipc");
		if (ret == 0) {
			shm_err("[x][x] ipc_instance compatible no hobot-ipc, dts_node = %d\n",
				ipc_ins_data[i * (int32_t)DTS_ELE_NUM]);
			of_node_put(ipc_node);
			continue;
		}

		/* get instance property from ipc_node*/
		ret = of_property_read_u32(ipc_node, "instance", &instance);
		if (ret < 0) {
			shm_err("[x][x] ipc_instance read instance property failed: %d, dts_ndoe = %d\n",
				ret, ipc_ins_data[i * (int32_t)DTS_ELE_NUM]);
			of_node_put(ipc_node);
			continue;
		}

#if defined(IPC_QNX)
		if (!is_instance_enabled((int32_t)instance)) {
			shm_info("instance:%d skip init\n", instance);
			of_node_put(ipc_node);
			continue;
		}
#endif

		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		num_chans = (uint32_t)be32_to_cpup(ipc_ins_data + i * (int32_t)DTS_ELE_NUM + (int32_t)DTS_NUM_CHANS);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		num_bufs = (uint32_t)be32_to_cpup(ipc_ins_data + i * (int32_t)DTS_ELE_NUM + (int32_t)DTS_NUM_BUFS);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		buf_size = (uint32_t)be32_to_cpup(ipc_ins_data + i * (int32_t)DTS_ELE_NUM + (int32_t)DTS_BUF_SIZE);
		if (instance >= IPCF_INS_NUM_MAX ||
		    num_chans > IPCF_CHAN_NUM_MAX ||
		    num_bufs > IPCF_BUF_NUM_MAX) {
			shm_err("[%u][x] invalid param:\
				num_chan[%u] num_bufs[%u]\n",
				instance, num_chans, num_bufs);
			of_node_put(ipc_node);
			continue;
		}

		of_node_put(ipc_node);
		shm_info("[%u][x] ipcf hal dts param:\
			num_chan[%u] num_bufs[%u] buf_size[%u]\n",
			instance, num_chans, num_bufs, buf_size);
		pools.num_bufs = (uint16_t)num_bufs;
		pools.buf_size = buf_size;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		chans = (struct ipc_channel_info *)osal_kzalloc(sizeof(*chans) * num_chans, GFP_KERNEL);
		if (chans == NULL) {
			shm_err("[%u][x] chans alloc failed\n", instance);
			continue;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		usr_ch = (struct ipc_shm_channel_t *)osal_kzalloc(sizeof(*usr_ch) * num_chans, GFP_KERNEL);
		if (usr_ch == NULL) {
			shm_err("[%u][x] usr_ch alloc failed\n", instance);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			osal_kfree(chans);
			continue;
		}

		for (uint32_t j = 0; j < num_chans; j ++) {
			chans[j].num_pools = (int32_t)IPCF_POOL_NUM_MAX;
			chans[j].pools = &pools;
			chans[j].recv_callback = data_callback;
			chans[j].userdata = (uint8_t *)(&ipcfhal_ins[i]);
		}

		ipcfhal_ins[i].instance = instance;
		ipcfhal_ins[i].num_chans = num_chans;
		ipcfhal_ins[i].channel = usr_ch;
		ipchal_usercfg.custom_cfg.num_chans = (int32_t)num_chans;
		ipchal_usercfg.custom_cfg.chans = chans;
		ipchal_usercfg.mbox_chan_idx = (int32_t)instance;
		ret = radix_tree_insert(&ipcfhal_dev->ipcfhal_tree, instance, &ipcfhal_ins[i]);
		if (ret < 0) {
			shm_err("[%u][x] insert instance failed: %d\n", instance, ret);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			osal_kfree(chans);
			continue;
		}

		shm_dbg("[%u][x] insert success\n", instance);
		ret = dev_debugfs_init(&ipcfhal_ins[i]);
		if (ret < 0) {
			shm_err("[%u][x] debugfs init failed: %d.\n", instance, ret);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)radix_tree_delete(&ipcfhal_dev->ipcfhal_tree, (int32_t)instance);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			osal_kfree(chans);
			continue;
		}

		/* ipc channel init */
		hal_ipc_shm_channel_init(&ipcfhal_ins[i]);
		ret = hb_ipc_open_instance((int32_t)ipcfhal_ins[i].instance, &ipchal_usercfg);
		if (ret < 0) {
			shm_err("[%u][x] init failed, ret %d!\n", instance, ret);
			dev_debugfs_remove(&ipcfhal_ins[i]);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)radix_tree_delete(&ipcfhal_dev->ipcfhal_tree, (int32_t)instance);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			osal_kfree(chans);
			continue;
		}
		osal_kfree(chans);
	}

	return 0;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC device resource free function
 *
 * @param[in] ipcfhal_dev: ipc instance device
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t free_ipcfhal_dev_resource(struct ipcfhal_res_t *ipcfhal_dev)
{
	struct ipc_shm_data_t *ipcfhal_ins;

	for (int32_t i = 0; i < ipcfhal_dev->num_ins; i++) {
		ipcfhal_ins = &ipcfhal_dev->ipcfhal_ins[i];
		(void)hb_ipc_close_instance((int32_t)ipcfhal_ins->instance);
		hal_ipc_shm_channel_free(ipcfhal_ins);
		radix_tree_delete(&ipcfhal_dev->ipcfhal_tree, ipcfhal_ins->instance);
		dev_debugfs_remove(ipcfhal_ins);
	}

	osal_mutex_destroy(&ipcfhal_dev->ioctl_lock);

	return 0;
}

/**
 * @NO{S17E09C06I}
 * @ASIL{B}
 * @brief IPC driver probe function
 *
 * @param[in] pdev: ipc platform device
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hb_ipcfhal_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct ipcfhal_res_t *ipcfhal_dev;
	int32_t ret = 0;

	shm_info("[x][x] ipcfhal probe...\n");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_dev = (struct ipcfhal_res_t *)osal_kzalloc(sizeof(*ipcfhal_dev), GFP_KERNEL);
	if (ipcfhal_dev == NULL) {
		shm_err("[x][x] ipcfhal dev alloc failed\n");
		return -ENOMEM;
	}

	platform_set_drvdata(pdev, ipcfhal_dev);
	ret = get_ipcfhal_dev_resource(pdev, dev->of_node, ipcfhal_dev);
	if (ret < 0) {
		shm_err("[x][x] ipcfhal get resource failed\n");
		return ret;
	}

	ret = init_ipcfhal_chrdev(ipcfhal_dev);
	if (ret < 0) {
		shm_err("[x][x] ipcfhal init_ipcfhal_chrdev failed\n");
		(void)free_ipcfhal_dev_resource(ipcfhal_dev);
		return ret;
	}

	shm_info("[x][x] ipcfhal probe success\n");

	return ret;
}

/**
 * @NO{S17E09C06U}
 * @ASIL{B}
 * @brief IPC driver remove function
 *
 * @param[in] pdev: ipc platform device
 *
 * @retval "=0": success
 * @retval "<0": failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_ipcfhal_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ipcfhal_res_t *ipcfhal_dev = (struct ipcfhal_res_t *)platform_get_drvdata(pdev);

#if defined(IPC_LINUX_KERNEL)
	device_destroy(ipcfhal_dev->chr_class, ipcfhal_dev->dev_num);
	class_destroy(ipcfhal_dev->chr_class);
	cdev_del(&ipcfhal_dev->hal_cdev);
	unregister_chrdev_region(ipcfhal_dev->dev_num, 1);
#endif

	return free_ipcfhal_dev_resource(ipcfhal_dev);
}

#if defined(IPC_LINUX_KERNEL)
static const struct of_device_id hb_ipcfhal_of_match[] = {
	{ .compatible = "hobot,hobot-ipcfhal", },
	{/* end */}
};
MODULE_DEVICE_TABLE(of, hb_ipcfhal_of_match);

static struct platform_driver hb_ipcfhal_driver = {
	.driver = {
		.name	= "hobot-ipcfhal",
		.of_match_table = hb_ipcfhal_of_match,
	},
	.probe = hb_ipcfhal_probe,
	.remove = hb_ipcfhal_remove,
};

static int __init hal_ipc_shm_drv_init(void)
{
	pr_info("hb_ipcfhal_init...\n");
	return platform_driver_register(&hb_ipcfhal_driver);
}

static void __exit hal_ipc_shm_drv_exit(void)
{
	pr_info("hb_ipcfhal_exit\n");
	platform_driver_unregister(&hb_ipcfhal_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_init(hal_ipc_shm_drv_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(hal_ipc_shm_drv_exit);

MODULE_VERSION("1.0.0");
MODULE_DESCRIPTION("User mode Dummy IPCF Hal device interface");
MODULE_LICENSE("GPL v2");
#endif
