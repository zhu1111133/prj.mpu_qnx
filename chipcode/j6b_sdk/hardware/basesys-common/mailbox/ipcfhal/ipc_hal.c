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

#ifdef __QNX__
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
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#else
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
#endif

#include "ipc_hal.h"

#ifdef __QNX__
#define OS_DEV_NAME_LEN	32
#define TASK_COMM_LEN 16

#define IS_ERR(x) (!x)
#define access_ok(x,y) 1
#define kstrtouint_from_user kstrtoint_from_user

#define KERN_SOH	"\001"
#define KERN_EMERG	KERN_SOH "0"	/* system is unusable */
#define KERN_ALERT	KERN_SOH "1"	/* action must be taken immediately */
#define KERN_CRIT	KERN_SOH "2"	/* critical conditions */
#define KERN_ERR	KERN_SOH "3"	/* error conditions */
#define KERN_WARNING	KERN_SOH "4"	/* warning conditions */
#define KERN_NOTICE	KERN_SOH "5"	/* normal but significant condition */
#define KERN_INFO	KERN_SOH "6"	/* informational */
#define KERN_DEBUG	KERN_SOH "7"	/* debug-level messages */
#endif

#ifdef __QNX__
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
#endif

struct ioc_chan_cfg_en {
	uint32_t instance; /**< insance id */
	uint32_t channel_id; /**< channel id */
	uint32_t fifo_size; /**< fifo size */
	uint32_t fifo_type;  /**< fifo type */
};

struct ioc_chan_cfg_dis {
	uint32_t instance; /**< insance id */
	uint32_t channel_id; /**< channel id */
};

struct ipc_shm_channel_t {
	/* task info */
	pid_t channel_pid;
	char task_comm[TASK_COMM_LEN];

	/* dev info */
	uint32_t users;
	uint32_t channel_id;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	osal_atomic_t state;
	osal_mutex_t channel_lock;  /* channel protect lock */

	/* tx */
	osal_mutex_t txbuf_lock;	/* tx buf protect lock */

	/* rx */
	uint32_t rxfifo_type;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	osal_fifo_t rxfifo_data;
	osal_fifo_t rxfifo_len;
	osal_sem_t sem_read;  /* callback ok completion */
	osal_spinlock_t rxfifo_lock;	 /* rx fifo callback lock */

	/* statistic info */
	struct ipc_statistic_t datalink_tx;
	struct ipc_statistic_t datalink_rx;
	struct ipc_recv_ts_t datalink_ts;
	int32_t datalink_ts_enable;
};

struct ipc_shm_data_t {
	uint32_t users;
	uint32_t instance;  /* instance */
	uint32_t num_chans;
	struct ipc_shm_channel_t *channel; // channel

	/* for debug */
	struct dentry *debugfs;
	int32_t rdump;
	int32_t wdump;
	int32_t tsdump;
	uint32_t dumplen;
	int32_t datalink_ts_pre_enable;
};

struct ipcfhal_res_t {
	struct device *dev;
#ifdef __QNX__
	os_dev_t osdev;
#endif
	int32_t num_ins;
	struct ipc_shm_data_t *ipcfhal_ins;
	struct class *chr_class;
	struct device *chr_dev;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	dev_t dev_num;
#ifdef __linux__
	struct cdev hal_cdev;
#endif
	struct radix_tree_root ipcfhal_tree;
	osal_mutex_t ioctl_lock;
};

struct ipcf_ver_check_info {
	uint32_t major;
	uint32_t minor;
};

struct ipcfhal_file_chan_t {
	uint32_t instance;
	uint32_t channel_id;
	struct ipc_shm_data_t *ipcfhal_ins;
	struct ipcfhal_res_t *ipcfhal_dev;
};

struct ipcfhal_write_data_t {
	uint32_t instance;
	uint32_t channel_id;
	uint64_t buffer;
	uint32_t len;
#ifdef __QNX__
	char data[0];
#endif
};

struct ipcfhal_read_data_t {
	uint32_t instance;
	uint32_t channel_id;
	uint64_t buffer;
	uint32_t len;
	int32_t timeout;
	uint32_t pkg_num;
#ifdef __QNX__
	char data[0];
#else
	uint64_t valid_size;
#endif
};

struct request_chan_info_t {
	int32_t instance;/**< instance id*/
	int32_t channel_id;/**< channel id */
	int32_t dsp_id;/**< dsp id */
};

#ifdef __linux__
static uint32_t bufsiz = 4096;
module_param(bufsiz, uint, S_IRUGO);
#endif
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

#define IPCF_VDSP_INS_NUM (DSP0_INS_MAX - DSP0_INS_MIN + 1u)
#define IPCF_VDSP_CHAN_NUM_PER_INS (8u)
#define IPCF_VDSP_CHAN_FIFO_SIZE (DATA_FIFO_SIZE)
#define IPCF_VDSP_CHAN_FIFO_TYPE (0)
#define IPCF_VDSP_CLOSE_MSG_TIMEOUT (100)  /**< recv close reply timeout, unit: ms */
#define IPCF_VDSP_CONN_INFO_MAX (64u)      /**< connection info max number */
#define IPCF_VDSP_FIFO_LEN_ITEM_SIZE (sizeof(uint64_t))

struct ipcf_vdsp_msg_conn_info {
	uint32_t dsp_id;                   /**< dsp id */
	uint32_t cid;                      /**< connection id */
	enum {
		E_VDSP_MSG_CONN_INVALID = 0,
		E_VDSP_MSG_CONN_CONNECTED = 1,
	}conn_state;                       /**< connection state */
	osal_mutex_t conn_info_lock;       /**< connection info lock */

	osal_sem_t msg_read_sem;           /**< msg receive waiting sem, wakeup once data coming */
	osal_fifo_t msg_rx_len_fifo;       /**< msg receive len fifo */
	osal_fifo_t msg_rx_data_fifo;      /**< msg receive data fifo */
};

struct ipcf_vdsp_msg_ctx {
	uint32_t dsp_id;                   /**< dsp id */
	uint32_t instance_min;             /**< min of ipcf instance */
	uint32_t instance_max;             /**< max of ipcf instance */

	osal_mutex_t msg_ctx_lock;         /**< msg context lock */

	uint32_t msg_mode_flag;            /**< ipcf msg mode flag */
	osal_atomic_t writable_chan_idx;   /**< to get writable channel index */
	struct {                           /**< channel info array */
		uint32_t state;                /**< channel state */
		struct ipcfhal_file_chan_t *chan;  /**< ipcfhal file chan struct */
	} chans_info[IPCF_VDSP_INS_NUM * IPCF_VDSP_CHAN_NUM_PER_INS];

	struct ipcf_vdsp_msg_conn_info conn_infos[IPCF_VDSP_CONN_INFO_MAX]; /**< connection info array */
};

static struct ipcf_vdsp_msg_ctx g_ipcf_vdsp_msg_ctx[VDSP_NUM] = {
	{
		.dsp_id = 0u,
		.instance_min = DSP0_INS_MIN,
		.instance_max = DSP0_INS_MAX,
	},
	{
		.dsp_id = 1u,
		.instance_min = DSP1_INS_MIN,
		.instance_max = DSP1_INS_MAX,
	},
};

static int32_t ipcf_vdsp_msg_readable_notify(
	struct ipc_shm_data_t *ipcfhal_ins, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size);

static void data_callback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size);
static int32_t hal_channel_manage_free(struct ipc_shm_data_t *ipcfhal_ins,
					uint32_t channel_id);
static int32_t get_vdsp_id_by_inst(int32_t instance);

static struct ipcf_vdsp_msg_ctx* get_ipcf_vdsp_msg_ctx(uint32_t dsp_id)
{
	if (dsp_id < (uint32_t)VDSP_NUM) {
		return &g_ipcf_vdsp_msg_ctx[dsp_id];
	} else {
		shm_dbg("ipcf cannot get vdsp msg_ctx struct with invalid dsp_id:%d, \n", dsp_id);
		return NULL;
	}
}

static int32_t ipcf_msg_try_handle(struct ipc_shm_data_t *ipcfhal_ins,
	int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
	int32_t ret = -EINVAL;
	struct ipcf_vdsp_msg_ctx *msg_ctx;
	int32_t dsp_id = get_vdsp_id_by_inst(instance);

	if (dsp_id < 0) {
		return -EINVAL;
	}

	msg_ctx = get_ipcf_vdsp_msg_ctx((uint32_t)dsp_id);

	osal_mutex_lock(&msg_ctx->msg_ctx_lock);
	if (0u != msg_ctx->msg_mode_flag) {
		(void)ipcf_vdsp_msg_readable_notify(ipcfhal_ins, instance, chan_id, buf, size);
		ret = 0;
	}
	osal_mutex_unlock(&msg_ctx->msg_ctx_lock);

	return ret;
}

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
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, OSAL_KMALLOC_KERNEL);
	if (buf == NULL) {
		shm_err("[%u][x]Failed to alloc dump buf.\n", ipcfhal_ins->instance);
		return -ENOMEM;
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
		shm_err("[%d][x]Failed to parse rdump.\n", ipcfhal_ins->instance);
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
#ifdef __linux__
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
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, OSAL_KMALLOC_KERNEL);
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
		shm_err("[%u][x]Failed to parse wdump.\n", ipcfhal_ins->instance);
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
#ifdef __linux__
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
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, OSAL_KMALLOC_KERNEL);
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
	ret = kstrtouint_from_user(buf, len, 10, &ipcfhal_ins->dumplen);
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
#ifdef __linux__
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
	buf = (char *)osal_kzalloc(DEV_DUMP_BUFSIZE, OSAL_KMALLOC_KERNEL);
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
		shm_err("[%u][x]Failed to parse tsdump.\n", ipcfhal_ins->instance);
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
#ifdef __linux__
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
	buf = (char *)osal_kzalloc(DEV_README_BUFSIZE, OSAL_KMALLOC_KERNEL);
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
#ifdef __linux__
	.llseek 	= default_llseek,
#endif
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t dev_get_recvtimestamp(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct ipc_shm_data_t *ipcfhal_ins = (struct ipc_shm_data_t *)s->private;

	seq_printf(s, "datalink_ts pre status: %s\n", (ipcfhal_ins->datalink_ts_pre_enable > 0) ? "enabled" : "disabled");
	seq_printf(s, "%s\n", "DataLink:");
	seq_printf(s, "\t\t\t%20s %20s %20s %20s %20s\n", "read_before_ts/ns", "callback_ts/ns", "read_after_ts/ns", "read_wait_time/ns", "max_ts_diff/ns");
	for (uint32_t ch = 0; ch < ipcfhal_ins->num_chans; ch++) {
		seq_printf(s, "\tINS%uCH%u RX:\t%20llu %20llu %20llu %20llu %20llu\n",
				ipcfhal_ins->instance, ch,
				ipcfhal_ins->channel[ch].datalink_ts.max_rd_before_ts,
				ipcfhal_ins->channel[ch].datalink_ts.max_cb_ts,
				ipcfhal_ins->channel[ch].datalink_ts.max_rd_after_ts,
				ipcfhal_ins->channel[ch].datalink_ts.max_ts_wait,
				ipcfhal_ins->channel[ch].datalink_ts.max_ts_diff
		);
	}

	return 0;
}

static ssize_t dev_set_recvtimestamp(struct file *filp, const char __user *buf,
				 size_t len, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct seq_file *s = (struct seq_file *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct ipc_shm_data_t *ipcfhal_ins = (struct ipc_shm_data_t *)s->private;

	if (kstrtoint_from_user(buf, len, 10, &ipcfhal_ins->datalink_ts_pre_enable) != 0) {
		shm_err("[%u][x]Failed to parse datalink_ts_pre_enable.\n", ipcfhal_ins->instance);
		return -EINVAL;
	}

	return (ssize_t)len;
}

static int32_t dev_debug_recvtimestamp_open(struct inode *inodep, struct file *filp)
{
	return single_open(filp, dev_get_recvtimestamp, inodep->i_private);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations dev_recvtimestamp_ops = {
	.owner		= THIS_MODULE,
	.open		= dev_debug_recvtimestamp_open,
	.read		= seq_read,
	.write		= dev_set_recvtimestamp,
	.release	= single_release,
	.llseek 	= seq_lseek,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t dev_debugfs_init(struct ipc_shm_data_t *ipcfhal_ins)
{
	struct dentry *dentry_pointer;
	char name[64] = {0};

	(void)snprintf(name, sizeof(name), "ipcdrv-ins-%d", ipcfhal_ins->instance);
	ipcfhal_ins->debugfs = debugfs_create_dir(name, NULL);
	if (IS_ERR_OR_NULL((const void *)ipcfhal_ins->debugfs)) {
		shm_err("[%u][x]Create dir[%s] failed, maybe no enable debugfs\n", ipcfhal_ins->instance, name);
		return 0;
	}

	ipcfhal_ins->rdump = rdump;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("rdump", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_rdump_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[rdump] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return 0;
	}

	ipcfhal_ins->wdump = wdump;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("wdump", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_wdump_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[wdump] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return 0;
	}

	ipcfhal_ins->dumplen = dumplen;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("dumplen", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_dumplen_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[dumplen] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return 0;
	}

	ipcfhal_ins->tsdump = tsdump;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("tsdump", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_tsdump_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[tsdump] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return 0;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("statistic", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_statistic_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[statistic] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return 0;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dentry_pointer = debugfs_create_file("recvtimestamp", S_IFREG | S_IRUGO,
			ipcfhal_ins->debugfs, ipcfhal_ins, &dev_recvtimestamp_ops);
	if (IS_ERR_OR_NULL((const void *)dentry_pointer)) {
		shm_err("[%u][x]Create file[recvtimestamp] failed\n", ipcfhal_ins->instance);
		debugfs_remove_recursive(ipcfhal_ins->debugfs);
		ipcfhal_ins->debugfs = NULL;
		return 0;
	}

	return 0;
}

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
		shm_info("[%u][%u] %09lld.%09lld\n", ins, ch, ts.tv_sec, ts.tv_nsec);
	else
		shm_info("[%u][%u] %s: %09lld.%09lld\n", ins, ch, str, ts.tv_sec, ts.tv_nsec);
}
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_channel_manage_init(struct ipc_shm_data_t *ipcfhal_ins,
					 uint32_t channel_id, uint32_t fifo_size,
					 uint32_t fifo_type)
{
#ifdef __linux__
	struct task_struct *task = current;
#endif
	struct ipc_shm_channel_t *channel = &ipcfhal_ins->channel[channel_id];
	uint64_t spinlock_flags = 0;

	osal_mutex_lock(&ipcfhal_ins->channel[channel_id].channel_lock);
	if (osal_atomic_read(&channel->state) != 0) {
		shm_log_ratelimited(KERN_NOTICE, "[%u][%u] %s(%d) channel has been used.\n",
				ipcfhal_ins->instance, channel_id,
				current->comm, task_pid_nr(current));
		osal_mutex_unlock(&channel->channel_lock);
		return -EINVAL;
	}

	osal_atomic_set(&channel->state, 0); /* disable channel */
	channel->channel_id = channel_id;
#ifdef __QNX__
	(void)snprintf(channel->task_comm, sizeof(channel->task_comm), "channel-%d", channel_id);
	channel->channel_pid = 0;
#else
	snprintf(channel->task_comm, TASK_COMM_LEN, task->comm);
	channel->channel_pid = task->pid;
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
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		osal_fifo_free(&channel->rxfifo_data);
		osal_mutex_unlock(&channel->channel_lock);
		return -ENOMEM;
	}

	/*for debug*/
	channel->datalink_ts_enable = ipcfhal_ins->datalink_ts_pre_enable;
	if (channel->datalink_ts_enable <= 0) {
		memset(&channel->datalink_ts, 0, sizeof(struct ipc_recv_ts_t));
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hal_channel_manage_free(struct ipc_shm_data_t *ipcfhal_ins,
					uint32_t channel_id)
{
	uint64_t spinlock_flags = 0;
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

#ifdef __linux__
	/*free read res*/
	osal_sema_up(&channel->sem_read);//wake up sem_read, init to 0
#endif
	osal_sema_destroy(&channel->sem_read);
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

#ifdef __linux__
	rcu_read_lock();
#endif
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ipcfhal_ins = radix_tree_lookup(&ipcfhal_dev->ipcfhal_tree, instance);
#ifdef __linux__
	rcu_read_unlock();
#endif
	if (ipcfhal_ins == NULL) {
		shm_err("[x][x] %s(%d) lookup failed\n",
			current->comm, task_pid_nr(current));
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
		shm_err("[x][x] %s(%d) buf is null or size[%llu] is 0\n",
			current->comm, task_pid_nr(current), size);
		return -EINVAL;
	}

	return 0;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t put_data_tofifo(struct ipc_shm_data_t *ipcfhal_ins, int32_t instance, int32_t chan_id,
			       uint8_t *buf, uint64_t size)
{
	struct ipc_shm_channel_t *channel = &ipcfhal_ins->channel[chan_id];
	uint64_t spinlock_flags = 0;
	bool save_sta = false;
	uint32_t avail = 0;

	if (0 == ipcf_msg_try_handle(ipcfhal_ins, instance, chan_id, buf, size)) {
		return 0;
	}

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
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (size > avail || osal_fifo_avail(&channel->rxfifo_len) < sizeof(size)) {
		channel->datalink_rx.err_cb++;
	} else {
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
		/* for debug */
		if (channel->datalink_ts_enable > 0) {
			channel->datalink_ts.cur_cb_ts = osal_time_get_ns();
		}

		osal_sema_up(&channel->sem_read);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		shm_dbg("[%d][%d] success fifo in len %llu\n", instance, chan_id, size);
	} else {
		shm_log_ratelimited(KERN_NOTICE, "[%d][%d] failed fifo in len %llu avail %u cnt %u.\n",
					instance, chan_id, size, avail, channel->datalink_rx.err_cb);
	}
	osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void data_callback(uint8_t *userdata, int32_t instance, int32_t chan_id,
			  uint8_t *buf, uint64_t size)
{
	int32_t retval = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint64_t dump_len = 0;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;

	ipcfhal_ins = (struct ipc_shm_data_t *)userdata;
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
		shm_dbg("[%d][%d] %s(%d) put_data_tofifo failed\n",
			instance, chan_id, current->comm, task_pid_nr(current));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_release_buf;
	}

	/* for debug */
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

static int32_t get_ipcfhal_write_data_from_user_buf(
	struct ipcfhal_write_data_t *data, const char __user * buf, size_t count)
{
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

	/* copy data info from user space write() */
	if ((0 == access_ok(buf, sizeof(struct ipcfhal_write_data_t))) ||
	    (count != sizeof(struct ipcfhal_write_data_t))) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		shm_err("[x][x] %s(%d) buf[0x%llx] is invalid or count[%lu] != size[%lu]\n",
			cur_comm, cur_pid, (uint64_t)buf, count, sizeof(struct ipcfhal_write_data_t));
		return -EINVAL;
	}

#ifdef __linux__
	if (copy_from_user(data, (const uint8_t __user *)buf, count)) {
		shm_err("[x][x] %s(%d) copy_from_user failed, data fail\n",
			cur_comm, cur_pid);
		return -EPERM;
	}
#endif

	return 0;
}

static int32_t get_ipcfhal_write_data_from_buf(
	struct ipcfhal_write_data_t *data, const char __user * buf, size_t count)
{
	int32_t ret = 0;

	if (0 == access_ok(buf, sizeof(struct ipcfhal_read_data_t))) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		*data = *((struct ipcfhal_write_data_t *)buf);
	} else {
		ret = get_ipcfhal_write_data_from_user_buf(data, buf, count);
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t check_write_param(struct ipcfhal_write_data_t *data, struct ipcfhal_file_chan_t *hal_file_chan,
				 const char __user * buf, size_t count)
{
	int32_t ret;
	uint32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

	ret = get_ipcfhal_write_data_from_buf(data, buf, count);
	if (ret != 0) {
		shm_err("%s(%d) get struct ipcfhal_read_data_t failed with ret:%d\n", cur_comm, cur_pid, ret);
		return ret;
	}

	ins = data->instance;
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

static int32_t copy_data_to_txbuf(
	struct ipcfhal_write_data_t *data, uint8_t *tx_buf, uint32_t len)
{
	uint32_t ins, ch;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);
	bool is_user_buf = true;

	ins = data->instance;
	ch = data->channel_id;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (0 == access_ok((const void *)data->buffer, len)) {
		is_user_buf = false;
	}

	if (is_user_buf) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if (copy_from_user(tx_buf, (const uint8_t __user *)data->buffer, len)) {
			shm_err("[%u][%u] %s(%d) copy_from_user failed, buffer fail.\n",
					ins, ch, cur_comm, cur_pid);
			return -EPERM;
		}
	} else {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		memcpy(tx_buf, (uint8_t*)data->buffer, len);
	}

	return 0;
}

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

	ins = data->instance;
	ch = data->channel_id;
	len = data->len;
#ifdef __QNX__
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

	retval = copy_data_to_txbuf(data, tx_buf, len);
	if (retval < 0) {
		return retval;
	}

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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t _hal_ipc_shm_write(struct ipcfhal_file_chan_t *hal_file_chan, const char __user * buf,
				size_t count, loff_t *ppos)
{
	int32_t retval = 0;
#ifdef __linux__
	struct ipcfhal_write_data_t data = {0,0,0,0};
#endif
	struct ipcfhal_write_data_t *pdata = NULL;
	uint32_t ins, ch, len;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	struct ipc_shm_channel_t *channel = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

#ifdef __QNX__
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	pdata = (struct ipcfhal_write_data_t *)buf;
#else
	pdata = &data;
#endif
	retval = check_write_param(pdata, hal_file_chan, buf, count);
	if (retval < 0) {
		shm_err("[x][x] %s(%d) check_write_param failed\n",
			cur_comm, cur_pid);
		return retval;
	}

	ins = pdata->instance;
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

#if defined __linux__
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static ssize_t hal_ipc_shm_write(struct file *filp, const char __user * buf,
				size_t count, loff_t *ppos)
{
	struct ipcfhal_file_chan_t *hal_file_chan;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)filp->private_data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = _hal_ipc_shm_write(hal_file_chan, buf, count, ppos);
	return (ret < 0) ? (ssize_t)ret : (ssize_t)count;
}
#endif

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t check_read_param(struct ipcfhal_read_data_t *data, struct ipcfhal_file_chan_t *hal_file_chan,
				char __user *buf, size_t count)
{
	uint32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);

	/* copy data info from user space write() */
	if ((0 == access_ok(buf, sizeof(struct ipcfhal_read_data_t))) ||
	    (count != sizeof(struct ipcfhal_read_data_t))) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		shm_err("[x][x] %s(%d) buf[0x%llx] is invalid or count[%lu] != size[%lu]\n",
			cur_comm, cur_pid, (uint64_t)buf, count, sizeof(struct ipcfhal_read_data_t));
		return -EINVAL;
	}
#ifdef __linux__
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (copy_from_user(data, (const uint8_t __user *)buf, count)) {
		shm_err("[x][x] [%s %d] copy_from_user failed, data fail\n",
			cur_comm, cur_pid);
		return -EPERM;
	}
#endif

	ins = data->instance;
	ch = data->channel_id;
#ifdef __QNX__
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

	ins = data->instance;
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
	if (!osal_fifo_out(&channel->rxfifo_len, &frame_len, sizeof(frame_len))) {
		shm_err("[%u][%u] %s(%d) get rx fifo len failed.\n",
			ins, ch, cur_comm, cur_pid);
		return -EFAULT;
	}

	if (len < frame_len) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		osal_fifo_skip_n(&channel->rxfifo_data, (uint32_t)frame_len);

		shm_log_ratelimited(KERN_ERR, "[%u][%u] %s(%d) rx fifo data len too long, throw it,\n\
				data.len[%u] < frame_len[%llu].\n",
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static ssize_t _hal_ipc_shm_read(struct ipcfhal_file_chan_t *hal_file_chan, char __user *buf,
				size_t count, loff_t *ppos)
{
	int32_t retval = 0;
#ifdef __linux__
	struct ipcfhal_read_data_t data = {0,0,0,0,0,0};
#endif
	struct ipcfhal_read_data_t *pdata = NULL;
	uint32_t ins, ch;
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	struct ipc_shm_channel_t *channel = NULL;
	const char *cur_comm = current->comm;
	int32_t cur_pid = task_pid_nr(current);
	uint64_t ts_diff = 0llu;
	struct ipc_recv_ts_t *datalink_ts = NULL;

#ifdef __QNX__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pdata = (struct ipcfhal_read_data_t *)buf;
#else
	pdata = &data;
#endif
	retval = check_read_param(pdata, hal_file_chan, buf, count);
	if (retval < 0) {
		shm_err("[x][x] %s(%d) check_read_param failed\n",
			cur_comm, cur_pid);
		return retval;
	}

	ins = pdata->instance;
	ch = pdata->channel_id;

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

	//for debug
	datalink_ts = &channel->datalink_ts;
	if (channel->datalink_ts_enable > 0) {
		datalink_ts->cur_rd_before_ts = osal_time_get_ns();
	}

	if (unlikely(pdata->timeout == 0)) {
#ifdef __QNX__
		if (sem_trywait((sem_t *)&channel->sem_read)) {
			return -EAGAIN;
		}
#else
		if (down_trylock(&channel->sem_read)) {
			return -EAGAIN;
		}
#endif
	} else if (unlikely(pdata->timeout < 0)) {
		if (osal_sema_down_interruptible(&channel->sem_read)) {
			return -ERESTART;
		}
	} else {
		pdata->timeout = pdata->timeout > IPCF_TIMEOUT_MAX ? IPCF_TIMEOUT_MAX : pdata->timeout;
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

	//for debug
	if (channel->datalink_ts_enable > 0) {
		datalink_ts->cur_rd_after_ts = osal_time_get_ns();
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
#ifdef __linux__
	if (retval >= 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (copy_to_user((void __user *)pdata->valid_size, &retval, sizeof(retval))) {
			shm_err("[%u][%u] %s(%d) copy_to_user valid_size failed\n",
				ins, ch, cur_comm, cur_pid);
			retval = -EFAULT;
		} else {
			retval = (int32_t)count;
		}
	}
#endif
	osal_mutex_unlock(&channel->channel_lock);
	if (ipcfhal_ins->tsdump == (int32_t)ch) {
		dev_print_timestamp("rx rd end", ins, ch);
	}

	//for debug
	if (channel->datalink_ts_enable > 0) {
		ts_diff = datalink_ts->cur_rd_after_ts - datalink_ts->cur_cb_ts;
		if (ts_diff > datalink_ts->max_ts_diff) {
			datalink_ts->max_ts_diff = ts_diff;
			datalink_ts->max_ts_wait = datalink_ts->cur_rd_after_ts - datalink_ts->cur_rd_before_ts;
			datalink_ts->max_rd_before_ts = datalink_ts->cur_rd_before_ts;
			datalink_ts->max_cb_ts = datalink_ts->cur_cb_ts;
			datalink_ts->max_rd_after_ts = datalink_ts->cur_rd_after_ts;
		}
	}

	shm_dbg("[%u][%u] %s(%d) channel thread priority:\n"
		"static_prio[%d] normal_prio[%d] rt_priority[%d].\n",
		ins, ch, cur_comm, cur_pid,
		current->static_prio, current->normal_prio, current->rt_priority);

	return retval;
}

#if defined __linux__
static ssize_t hal_ipc_shm_read(struct file *filp, char __user *buf,
				size_t count, loff_t *ppos)
{
	struct ipcfhal_file_chan_t *hal_file_chan;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)filp->private_data;

	return _hal_ipc_shm_read(hal_file_chan, buf, count, ppos);
}
#endif

static int32_t ioctl_check_version(struct ipcf_ver_check_info __user* pver)
{
	int32_t ret = 0;
	struct ipcf_ver_check_info ver = {
		.major = IPCF__VER_MAJOR,
		.minor = IPCF__VER_MINOR,
	};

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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ioctl_enable_channel(unsigned long arg, struct ipcfhal_file_chan_t *hal_file_chan)
{
	int32_t	retval = 0;
	struct ipc_shm_data_t * ipcfhal_ins = NULL;
	struct ioc_chan_cfg_en chn_cfg;
	bool is_user_buf = true;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (0 == access_ok((const void *)arg, sizeof(chn_cfg))) {
		is_user_buf = false;
	}

	if (is_user_buf) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
		if (copy_from_user(&chn_cfg, (void __user *)arg, sizeof(chn_cfg))) {
			shm_err("[%u][x] %s(%d) ioctl enable ipcf message invalid\n",
				hal_file_chan->instance, current->comm, task_pid_nr(current));
			return -EFAULT;
		}
	} else {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
		memcpy(&chn_cfg, (void *)arg, sizeof(chn_cfg));
	}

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
		shm_warn("[%u][x] %s(%d) enable ins[%d] ch[%d] manage can't init, ret %d.\n",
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ioctl_disable_channel(unsigned long arg, struct ipcfhal_file_chan_t *hal_file_chan)
{
	int32_t	retval = 0;
	struct ipc_shm_data_t * ipcfhal_ins = NULL;
	struct ioc_chan_cfg_dis chn_cfg;
	bool is_user_buf = true;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (0 == access_ok((const void *)arg, sizeof(chn_cfg))) {
		is_user_buf = false;
	}

	if (is_user_buf) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
		if (copy_from_user(&chn_cfg, (void __user *)arg, sizeof(chn_cfg))) {
			shm_err("[%u][x] %s(%d) ioctl disable ipcf message invalid\n",
				hal_file_chan->instance, current->comm, task_pid_nr(current));
			return -EFAULT;
		}
	} else {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
		memcpy(&chn_cfg, (void *)arg, sizeof(chn_cfg));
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t get_unused_chan_id_or_num(struct ipcfhal_file_chan_t *hal_file_chan,
	uint32_t ins, uint32_t *pch, uint32_t *pnum)
{
	struct ipc_shm_data_t *ipcfhal_ins = NULL;
	struct ipc_shm_channel_t *channel = NULL;
	uint64_t spinlock_flags = 0llu;
	uint32_t unused_chan_num = 0u;

	ipcfhal_ins = get_ipcfhal_ins_byins(hal_file_chan->ipcfhal_dev, ins, 0u);
	if (ipcfhal_ins == NULL) {
		shm_err("[x][x] %s(%d) get_ipcfhal_ins_byins(%u) failed\n",
			current->comm, task_pid_nr(current), ins);
		return -EFAULT;
	}

	if ((pch != NULL && pnum != NULL) || (pch == NULL && pnum == NULL)) {
		shm_err("[x][x] %s(%d) invalid pch and pnum\n",
			current->comm, task_pid_nr(current));
		return -EINVAL;
	}

	for (uint32_t ch = 0; ch < ipcfhal_ins->num_chans; ch++) {
		channel = &ipcfhal_ins->channel[ch];
		osal_spin_lock_irqsave(&channel->rxfifo_lock, &spinlock_flags);
		if (osal_atomic_read(&channel->state) == 0) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			shm_dbg("[x][x] %s(%d) ins[%u] ch[%u] is unused\n",
				current->comm, task_pid_nr(current), ins, ch);
			if (pnum != NULL) {
				unused_chan_num++;
			} else {
				osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
				*pch = ch;
				return 0;
			}
		}
		osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
	}

	if (pnum != NULL) {
		*pnum = unused_chan_num;
	}

	return unused_chan_num > 0u ? 0 : -EBUSY;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t get_instance_blance_chan(struct ipcfhal_file_chan_t *hal_file_chan, struct request_chan_info_t *pinfo)
{
	int32_t ch = -EINVAL, ret = 0;
	struct {
		uint32_t ins;
		uint32_t unused_chan_num;
	} most_ins = {0u, 0u}, cur_ins = {0u, 0u};

	if (pinfo->dsp_id == VDSP0_IDX) {
		for (uint32_t ins = DSP0_INS_MIN; ins <= DSP0_INS_MAX; ins++) {
			cur_ins.ins = ins;
			ret = get_unused_chan_id_or_num(hal_file_chan, ins, NULL, &cur_ins.unused_chan_num);
			if (ret < 0 && ret != -EBUSY) {
				shm_err("[x][x] %s(%d) vdsp idx [%d] ins [%d] no enabled\n",
					current->comm, task_pid_nr(current), pinfo->dsp_id, ins);
				return -EINVAL;
			}
			most_ins = most_ins.unused_chan_num < cur_ins.unused_chan_num ? cur_ins : most_ins;
		}
	} else if (pinfo->dsp_id == VDSP1_IDX) {
		for (uint32_t ins = DSP1_INS_MIN; ins <= DSP1_INS_MAX; ins++) {
			cur_ins.ins = ins;
			ret = get_unused_chan_id_or_num(hal_file_chan, ins, NULL, &cur_ins.unused_chan_num);
			if (ret < 0 && ret != -EBUSY) {
				shm_err("[x][x] %s(%d) vdsp idx [%d] ins [%d] no enabled\n",
					current->comm, task_pid_nr(current), pinfo->dsp_id, ins);
				return -EINVAL;
			}
			most_ins = most_ins.unused_chan_num < cur_ins.unused_chan_num ? cur_ins : most_ins;
		}
	} else {
		shm_err("[x][x] %s(%d) vdsp idx [%d] is invalid\n",
			current->comm, task_pid_nr(current), pinfo->dsp_id);
		return -EINVAL;
	}

	shm_dbg("[x][x] %s(%d) vdsp idx [%d] most unused chan info: ins %u unused_chan_num %u\n",
			current->comm, task_pid_nr(current), pinfo->dsp_id, most_ins.ins, most_ins.unused_chan_num);
	if (most_ins.unused_chan_num == 0u) {
		shm_warn("[x][x] %s(%d) vdsp idx [%d] no unused channels were found\n",
			current->comm, task_pid_nr(current), pinfo->dsp_id);
		return -EBUSY;
	}

	ret = get_unused_chan_id_or_num(hal_file_chan, most_ins.ins, (uint32_t *)&ch, NULL);
	if (ret < 0) {
		shm_warn("[x][x] %s(%d) vdsp idx [%d] all channel is busy, ret = %d\n",
			current->comm, task_pid_nr(current), pinfo->dsp_id, ch);
		return ret;
	}

	pinfo->instance =  (int32_t)most_ins.ins;
	pinfo->channel_id = ch;
	shm_dbg("[x][x] %s(%d) vdsp idx [%d] get unused channel: ins %u ch %d\n",
			current->comm, task_pid_nr(current), pinfo->dsp_id, most_ins.ins, ch);

	return 0;
}

static int32_t ioctl_request_chan_tovdsp(unsigned long arg, struct ipcfhal_file_chan_t *hal_file_chan)
{
	int32_t retval = 0;
	struct request_chan_info_t info;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	if (copy_from_user(&info, (void __user *)arg, sizeof(info))) {
		shm_err("[x][x] copy_from_user failed\n");
		return -EFAULT;
	}

	retval = get_instance_blance_chan(hal_file_chan, &info);
	if (retval < 0) {
		shm_warn("[x][x] no unused channels were found\n");
		return retval;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	if (copy_to_user((void __user *)arg, &info, sizeof(info))) {
		shm_err("[x][x] copy_to_user failed\n");
		return -EFAULT;
	}

	return 0;
}

static uint32_t get_inst_min_by_vdsp_id(uint32_t dsp_id)
{
	uint32_t inst_min = DSP0_INS_MIN;
	for (uint32_t num = 0; num < (uint32_t)ARRAY_SIZE(g_ipcf_vdsp_msg_ctx); num++) {
		if (dsp_id == g_ipcf_vdsp_msg_ctx[num].dsp_id) {
			inst_min = g_ipcf_vdsp_msg_ctx[num].instance_min;
			break;
		}
	}

	return inst_min;
}

static int32_t get_vdsp_id_by_inst(int32_t instance)
{
	int32_t dsp_id = -1;

	for (uint32_t num = 0; num < (uint32_t)ARRAY_SIZE(g_ipcf_vdsp_msg_ctx); num++) {
		if ((g_ipcf_vdsp_msg_ctx[num].instance_min <= (uint32_t)instance)
			&& ((uint32_t)instance <= g_ipcf_vdsp_msg_ctx[num].instance_max)) {
			dsp_id = (int32_t)num;
			break;
		}
	}

	if (dsp_id == -1) {
		shm_dbg("get dsp_id with invalid instance:%d\n", instance);
	}

	return dsp_id;
}

static int32_t ipcf_vdsp_msg_ctx_init(void)
{
	struct ipcf_vdsp_msg_conn_info *conn_info;

	for (uint32_t idx = 0; idx < (uint32_t)ARRAY_SIZE(g_ipcf_vdsp_msg_ctx); idx++) {
		struct ipcf_vdsp_msg_ctx *msg_ctx = get_ipcf_vdsp_msg_ctx(idx);

		osal_atomic_set(&msg_ctx->writable_chan_idx, 0);
		osal_mutex_init(&msg_ctx->msg_ctx_lock);

		memset(&msg_ctx->chans_info, 0, sizeof(msg_ctx->chans_info));

		for (uint32_t conn_info_idx = 0; conn_info_idx < IPCF_VDSP_CONN_INFO_MAX; conn_info_idx++) {
			conn_info = &msg_ctx->conn_infos[conn_info_idx];
			conn_info->conn_state = E_VDSP_MSG_CONN_INVALID;
			osal_mutex_init(&conn_info->conn_info_lock);
			osal_sema_init(&conn_info->msg_read_sem, 0);
		}
	}

	return 0;
}

static int32_t ipcf_vdsp_msg_ctx_deinit(void)
{
	return 0;
}

static uint32_t ipcf_vdsp_msg_get_msg_size(struct vdsp_msg_hdr *msg)
{
	return (uint32_t)(sizeof(*msg) + msg->payload_size);
}

static int32_t ipcf_vdsp_msg_conn_get_count(uint32_t dsp_id)
{
	int32_t ret = 0;
	struct ipcf_vdsp_msg_conn_info *conn_info;

	struct ipcf_vdsp_msg_ctx* msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);

	if (msg_ctx == NULL) {
		return -EINVAL;
	}
	osal_mutex_lock(&msg_ctx->msg_ctx_lock);
	for (uint32_t conn_info_idx = 0; conn_info_idx < IPCF_VDSP_CONN_INFO_MAX; conn_info_idx++) {
		conn_info = &msg_ctx->conn_infos[conn_info_idx];
		if (E_VDSP_MSG_CONN_CONNECTED == conn_info->conn_state) {
			ret++;
		}
	}
	osal_mutex_unlock(&msg_ctx->msg_ctx_lock);

	return ret;
}

static int32_t ipcf_vdsp_msg_conn_fifo_in(
	struct ipcf_vdsp_msg_conn_info *conn_info, uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	uint32_t data_avail = 0;
	uint32_t dsp_id = conn_info->dsp_id;
	osal_fifo_t *msg_rx_len_fifo = &conn_info->msg_rx_len_fifo;
	osal_fifo_t *msg_rx_data_fifo = &conn_info->msg_rx_data_fifo;

	data_avail = osal_fifo_avail(msg_rx_data_fifo);
	if (size > data_avail) {
		shm_log_ratelimited(KERN_ERR, "dsp_id:%d cid:%d data fifo overflow\n", dsp_id, conn_info->cid);
		ret = -EINVAL;
	} else {
		shm_dbg("dsp_id:%d cid:%d fifo in size:%lld, before fifo(len:%d,data:%d),\n",
			dsp_id, conn_info->cid, size, osal_fifo_len(msg_rx_len_fifo), osal_fifo_len(msg_rx_data_fifo));
		osal_fifo_in(msg_rx_data_fifo, buf, (uint32_t)size);
		osal_fifo_in(msg_rx_len_fifo, &size, (uint32_t)sizeof(size));
	}

	return ret;
}

static void ipcf_vdsp_msg_recv_data_tofifo(
	struct ipc_shm_data_t *ipcfhal_ins, int32_t chan_id,
	struct ipcf_vdsp_msg_conn_info *conn_info, uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	uint64_t spinlock_flags = 0;
	struct ipc_shm_channel_t *channel = &ipcfhal_ins->channel[chan_id];

	osal_spin_lock_irqsave(&channel->rxfifo_lock, &spinlock_flags);
	ret = ipcf_vdsp_msg_conn_fifo_in(conn_info, (uint8_t *)buf, size);
	if (0 != ret) {
		channel->datalink_rx.err_cb++;
	} else {
		channel->datalink_rx.packages++;
		channel->datalink_rx.datalen += size;
	}
	osal_spin_unlock_irqrestore(&channel->rxfifo_lock, &spinlock_flags);
}

static struct ipcf_vdsp_msg_conn_info *ipcf_vdsp_msg_conn_info_get_by_id(
	uint32_t dsp_id, uint32_t cid)
{
	struct ipcf_vdsp_msg_conn_info *conn_info = NULL;
	struct ipcf_vdsp_msg_ctx* msg_ctx;

	if (cid >= IPCF_VDSP_CONN_INFO_MAX) {
		shm_info("dsp_id:%d create cid:%d is not invalid(>=%d)\n", dsp_id, cid, IPCF_VDSP_CONN_INFO_MAX);
		return NULL;
	} else {
		msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);
		if (msg_ctx == NULL) {
			return NULL;
		}
		conn_info = &msg_ctx->conn_infos[cid];
	}

	return conn_info;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t ipcf_vdsp_msg_conn_create(struct ipcf_vdsp_ctrl *ctrl)
{
	int32_t ret = 0;
	uint32_t dsp_id = ctrl->dsp_id;
	uint32_t cid = ctrl->cid;
	struct ipcf_vdsp_msg_conn_info *conn_info = NULL;
	struct ipcf_vdsp_msg_ctx* msg_ctx;
	uint64_t datafifo_size = DATA_FIFO_SIZE;
	uint64_t lenfifo_size = IPCF_VDSP_FIFO_LEN_ITEM_SIZE * LEN_FIFO_SIZE;

	shm_info("dsp_id:%d cid:%d pid:%d conn create begin, cnt:%d\n",
		dsp_id, cid, ctrl->pid, ipcf_vdsp_msg_conn_get_count(dsp_id));

	msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);
	if (msg_ctx == NULL) {
		return -EINVAL;
	}

	conn_info = ipcf_vdsp_msg_conn_info_get_by_id(dsp_id, cid);
	if (NULL != conn_info) {
		osal_mutex_lock(&conn_info->conn_info_lock);
		if (conn_info->conn_state != E_VDSP_MSG_CONN_CONNECTED) {
			conn_info->conn_state = E_VDSP_MSG_CONN_CONNECTED;
			conn_info->dsp_id = dsp_id;
			conn_info->cid = cid;
			ret = osal_fifo_alloc(&conn_info->msg_rx_len_fifo, (uint32_t)lenfifo_size, OSAL_KMALLOC_KERNEL);
			if (ret != 0) {
				shm_err("dsp_id:%d cid:%d msg_rx_len_fifo alloc failed\n", dsp_id, cid);
				osal_mutex_unlock(&conn_info->conn_info_lock);
				return ret;
			}
			ret = osal_fifo_alloc(&conn_info->msg_rx_data_fifo, (uint32_t)datafifo_size, OSAL_KMALLOC_KERNEL);
			if (ret != 0) {
				shm_err("dsp_id:%d cid:%d msg_rx_data_fifo alloc failed\n", dsp_id, cid);
				osal_fifo_free(&conn_info->msg_rx_len_fifo);
				osal_mutex_unlock(&conn_info->conn_info_lock);
				return ret;
			}
		} else {
			shm_err("dsp_id:%d cid:%d conn already created\n", dsp_id, cid);
			ret = -EFAULT;
		}
		osal_mutex_unlock(&conn_info->conn_info_lock);
	} else {
		shm_warn("dsp_id:%d cid:%d is not exist\n", dsp_id, cid);
		ret = -EFAULT;
	}

	shm_info("dsp_id:%d cid:%d pid:%d conn create end, cnt:%d\n",
		dsp_id, cid, ctrl->pid, ipcf_vdsp_msg_conn_get_count(ctrl->dsp_id));

	return ret;
}

static int32_t ipcf_vdsp_msg_get_chans_info_offset(
	uint32_t dsp_id, uint32_t instance, uint32_t channel_id)
{
	int32_t offset = -1;
	for (uint32_t idx = 0; idx < (uint32_t)ARRAY_SIZE(g_ipcf_vdsp_msg_ctx); idx++) {
		if (g_ipcf_vdsp_msg_ctx[idx].dsp_id != dsp_id) {
			continue;
		}
		if ((g_ipcf_vdsp_msg_ctx[idx].instance_min <= (uint32_t)instance) && ((uint32_t)instance <= g_ipcf_vdsp_msg_ctx[idx].instance_max
			&& channel_id < IPCF_VDSP_CHAN_NUM_PER_INS)) {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			offset = (int32_t)((instance - g_ipcf_vdsp_msg_ctx[idx].instance_min) * IPCF_VDSP_CHAN_NUM_PER_INS);
			offset += (int32_t)channel_id;
			break;
		}
	}

	if (offset == -1) {
		shm_err("vdsp msg get chans_info failed with (%d/%d/%d)\n", dsp_id, instance, channel_id);
	}

	return offset;
}

static void ipcf_vdsp_msg_set_file_chans(
	uint32_t dsp_id, uint32_t instance, uint32_t channel_id, struct ipcfhal_file_chan_t *hal_file_chan)
{
	int32_t offset = ipcf_vdsp_msg_get_chans_info_offset(dsp_id, instance, channel_id);
	struct ipcf_vdsp_msg_ctx* msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);
	if (offset >= 0 && msg_ctx != NULL) {
		msg_ctx->chans_info[offset].chan = hal_file_chan;
	}
}

static struct ipcfhal_file_chan_t *
ipcf_vdsp_msg_get_file_chans(uint32_t dsp_id, uint32_t instance, uint32_t channel_id)
{
	struct ipcfhal_file_chan_t *file_chan = NULL;
	int32_t offset;
	struct ipcf_vdsp_msg_ctx* msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);

	offset = ipcf_vdsp_msg_get_chans_info_offset(dsp_id, instance, channel_id);
	if (offset >= 0 && msg_ctx != NULL) {
		file_chan = msg_ctx->chans_info[offset].chan;
	}

	return file_chan;
}

static int32_t ipcf_vdsp_msg_hdr_dup(struct vdsp_msg_hdr *msg_cache, struct vdsp_msg_hdr *msg)
{
	if (0 == access_ok((const void *)msg, sizeof(*msg))) {
		memcpy(msg_cache, msg, sizeof(*msg));
	} else if (copy_from_user(msg_cache, msg, sizeof(*msg_cache))) {
		shm_err("vdsp%d %s copy_from_user failed\n", msg_cache->dsp_id, __func__);
		return -EFAULT;
	} else {
		//
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t ipcf_vdsp_msg_recv(struct vdsp_msg_hdr *msg, int32_t is_user_buf)
{
	int32_t ret = -EFAULT;
	int32_t rc;
	uint32_t cid;
	uint32_t dsp_id;
	uint32_t copied = 0;
	struct vdsp_msg_hdr msg_cache;
	struct ipcf_vdsp_msg_conn_info *conn_info;
	uint64_t size = 0, size_msg = 0, len = 0;

	rc = ipcf_vdsp_msg_hdr_dup(&msg_cache, msg);
	if (rc < 0) {
		return rc;
	}

	cid = msg_cache.cid;
	dsp_id = msg_cache.dsp_id;

	conn_info = ipcf_vdsp_msg_conn_info_get_by_id(dsp_id, cid);
	if (NULL != conn_info) {
		if (osal_sema_down_timeout(&conn_info->msg_read_sem, (uint32_t)msg_cache.timeout)) {
			shm_err("vdsp%d cid:%d get chan timeout:%d\n", dsp_id, cid, msg_cache.timeout);
			ret = -ETIMEDOUT;
		} else {
			osal_mutex_lock(&conn_info->conn_info_lock);
			if (conn_info->conn_state == E_VDSP_MSG_CONN_CONNECTED) {
				size_msg = ipcf_vdsp_msg_get_msg_size(&msg_cache);
				len = osal_fifo_out(&conn_info->msg_rx_len_fifo, &size, (uint32_t)sizeof(size));
				if (size <= size_msg) {
					ret = (int32_t)size;
					if (is_user_buf) {
						rc = osal_fifo_copy_to_user(&conn_info->msg_rx_data_fifo, (char __user *)msg, (uint32_t)size, &copied);
						if (rc) {
							shm_err("vdsp%d cid:%d fifo copy failed, copied:%d\n", dsp_id, cid, copied);
							ret = -EFAULT;
						}
					} else {
						osal_fifo_out(&conn_info->msg_rx_data_fifo, (char __user *)msg, (uint32_t)size);
					}
				} else {
					osal_fifo_skip_n(&conn_info->msg_rx_data_fifo, (uint32_t)size);
					shm_warn("vdsp%d cid:%d size(%lld)>size_msg(%lld) len:%lld\n", dsp_id, cid, size, size_msg, len);
					ret = -EOVERFLOW;
				}
			} else {
				shm_err("vdsp%d cid:%d recv conn_state:%d\n", dsp_id, cid, conn_info->conn_state);
				ret = -EINVAL;
			}
			osal_mutex_unlock(&conn_info->conn_info_lock);
		}
	} else {
		shm_err("vdsp%d cid:%d recv can not find conn_info\n", dsp_id, cid);
	}

	return ret;
}

static long ipcf_vdsp_msg_write_data(
	struct ipcfhal_file_chan_t *hal_file_chan, const uint8_t *buf, uint32_t nbytes)
{
	int32_t ret = 0;

#if defined __QNX__
	struct ipcfhal_write_data_t *write_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	write_data = osal_kzalloc(sizeof(*write_data) + nbytes, OSAL_KMALLOC_KERNEL);
	if (NULL == write_data) {
		return -EFAULT;
	}
	write_data->instance = hal_file_chan->instance;
	write_data->channel_id = hal_file_chan->channel_id;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	write_data->buffer = (uint64_t)buf;
	write_data->len = nbytes;
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
	memcpy(write_data->data, buf, nbytes);
	ret = (int32_t)_hal_ipc_shm_write(hal_file_chan, write_data, sizeof(*write_data), NULL);
	osal_kfree(write_data);
#else
	struct ipcfhal_write_data_t write_data;
	write_data.instance = hal_file_chan->instance;
	write_data.channel_id = hal_file_chan->channel_id;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	write_data.buffer = (uint64_t)buf;
	write_data.len = nbytes;
	ret = (int32_t)_hal_ipc_shm_write(hal_file_chan, (const char *)&write_data, sizeof(write_data), NULL);
#endif

return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t ipcf_vdsp_msg_invalid_conn_data(
	struct ipcf_vdsp_ctrl *ctrl, struct ipcf_vdsp_msg_conn_info *conn_info)
{
	int32_t ret = 0;
	uint32_t dsp_id = ctrl->dsp_id;
	uint32_t crs_cnt = 1, ccs_cnt = 0, crr_cnt = 0, ccr_cnt = 0;
	uint32_t cid = conn_info->cid;
	struct ipcf_vdsp_msg_ctx *msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);

	struct vdsp_close_msg {
		struct vdsp_msg_hdr msg_hdr;
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		uint32_t pid;
	};

	if (msg_ctx == NULL) {
		shm_warn("dsp_id %u get msg_ctx is NULL\n", dsp_id);
		return -EINVAL;
	}

	// 1. boardcast close confirm msg to all instance/chan
	for (uint32_t idx = 0; idx < (uint32_t)ARRAY_SIZE(msg_ctx->chans_info); idx++) {
		struct vdsp_close_msg close_msg = {
			.msg_hdr = { .cid = cid, .close_confirm = 1, },
			.pid = ctrl->pid,
		};

		struct ipcfhal_file_chan_t *chan = msg_ctx->chans_info[idx].chan;
		if (NULL == chan) {
			shm_warn("dsp:%d cid:%d chan[%d] not init\n", dsp_id, cid, idx);
			continue;
		}
		close_msg.msg_hdr.seq = idx;
		ret = (int32_t)ipcf_vdsp_msg_write_data(chan, (const uint8_t *)&close_msg, (uint32_t)sizeof(close_msg));
		if (ret < 0) {
			shm_err("dsp:%d cid:%d send close confirm msg to chan(%d) fail with ret:%d\n", dsp_id, cid, idx, ret);
		} else {
			ccs_cnt++;
		}
	}
	shm_info("dsp:%d cid:%d send conn close confirm msg cnt:%d\n", dsp_id, cid, ccs_cnt);

	// 2. wait vdsp fw close confirm response
	for (uint32_t recv_cnt = 0; recv_cnt < ccs_cnt;) {
		struct vdsp_msg_hdr msg_hdr = {
			.dsp_id = ctrl->dsp_id,
			.cid = conn_info->cid,
			.timeout = IPCF_VDSP_CLOSE_MSG_TIMEOUT,
		};
		ret = ipcf_vdsp_msg_recv(&msg_hdr, 0);
		if (-EOVERFLOW == ret) {
			continue;
		}
		if (ret < 0) {
			shm_err("dsp:%d cid:%d recv close confirm reply fail with ret:%d, recv_cnt:%d\n", dsp_id, cid, ret, recv_cnt);
			break;
		}
		shm_dbg("dsp:%d cid:%d flag:%d seq:%d size:%d\n",
			dsp_id, msg_hdr.cid, msg_hdr.flags, msg_hdr.seq, msg_hdr.payload_size);

		if (msg_hdr.close_confirm) {
			recv_cnt++;
			ccr_cnt++;
		}
		if (msg_hdr.recv_abort) {
			shm_warn("dsp:%d cid:%d recv abort msg\n", dsp_id, cid);
		}
	}
	if (ccr_cnt != ccs_cnt) {
		shm_err("dsp:%d cid:%d wait close confirm result: confirm:%d/%d\n", dsp_id, cid, ccr_cnt, ccs_cnt);
	}

	// 3. send close request msg
	for (uint32_t idx = 0; idx < crs_cnt; idx++) {
		struct vdsp_close_msg close_msg = {
			.msg_hdr = { .cid = cid, .close_request = 1, },
			.pid = ctrl->pid,
		};

		struct ipcfhal_file_chan_t *chan = msg_ctx->chans_info[idx].chan;
		if (NULL == chan) {
			shm_warn("dsp:%d cid:%d chan[%d] not init\n", dsp_id, cid, idx);
			continue;
		}
		close_msg.msg_hdr.seq = idx;
		ret = (int32_t)ipcf_vdsp_msg_write_data(chan, (const uint8_t *)&close_msg, (uint32_t)sizeof(close_msg));
		if (ret < 0) {
			shm_err("dsp:%d cid:%d send close request msg to chan(%d) fail with ret:%d\n", dsp_id, cid, idx, ret);
		}
	}
	shm_info("dsp:%d cid:%d send conn close request msg cnt:%d\n", dsp_id, cid, crs_cnt);

	// 4. wait vdsp fw close request response
	for (uint32_t recv_cnt = 0; recv_cnt < crs_cnt;) {
		struct vdsp_msg_hdr msg_hdr = {
			.dsp_id = ctrl->dsp_id,
			.cid = conn_info->cid,
			.timeout = IPCF_VDSP_CLOSE_MSG_TIMEOUT,
		};
		ret = ipcf_vdsp_msg_recv(&msg_hdr, 0);
		if (-EOVERFLOW == ret) {
			continue;
		}
		if (ret < 0) {
			shm_err("dsp:%d cid:%d recv close request reply fail with ret:%d, recv_cnt:%d\n", dsp_id, cid, ret, recv_cnt);
			break;
		}
		shm_dbg("dsp:%d cid:%d flag:%d seq:%d size:%d\n",
			dsp_id, msg_hdr.cid, msg_hdr.flags, msg_hdr.seq, msg_hdr.payload_size);

		if (msg_hdr.close_request) {
			recv_cnt++;
			crr_cnt++;
		}
		if (msg_hdr.recv_abort) {
			shm_warn("dsp:%d cid:%d abort msg be received\n", dsp_id, cid);
		}
	}
	if (crr_cnt != crs_cnt) {
		shm_err("dsp:%d cid:%d wait close request result:%d/%d\n", dsp_id, cid, crr_cnt, crs_cnt);
	}

	shm_info("dsp:%d cid:%d wait vdsp fw close msg response done\n", dsp_id, cid);

	return ret;
}

static void ipcf_vdsp_msg_conn_drop_all(struct ipcf_vdsp_msg_conn_info *conn_info)
{
	uint32_t need_drop_cnt;
	uint32_t drop_sem_timeout = 10;
	uint32_t dsp_id = conn_info->dsp_id;

	need_drop_cnt = (uint32_t)(osal_fifo_len(&conn_info->msg_rx_len_fifo) / IPCF_VDSP_FIFO_LEN_ITEM_SIZE);
	for (uint32_t i = 0; i < need_drop_cnt; i++) {
		if (osal_sema_down_timeout(&conn_info->msg_read_sem, drop_sem_timeout)) {
			shm_err("dsp_id:%d drop sem timeout(%d)\n", dsp_id, drop_sem_timeout);
			break;
		} else {
			shm_dbg("dsp_id:%d drop sem\n", dsp_id);
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t ipcf_vdsp_msg_conn_destroy(struct ipcf_vdsp_ctrl *ctrl)
{
	int32_t ret = 0;
	uint32_t dsp_id = ctrl->dsp_id;
	uint32_t cid = ctrl->cid;
	struct ipcf_vdsp_msg_conn_info *conn_info = NULL;
	struct ipcf_vdsp_msg_ctx* msg_ctx;

	shm_info("dsp_id:%d cid:%d pid:%d conn destroy begin, cnt:%d\n",
		dsp_id, cid, ctrl->pid, ipcf_vdsp_msg_conn_get_count(dsp_id));

	msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);
	if (NULL == msg_ctx) {
		return -EINVAL;
	}

	conn_info = ipcf_vdsp_msg_conn_info_get_by_id(dsp_id, cid);
	if (NULL != conn_info) {
		osal_mutex_lock(&conn_info->conn_info_lock);
		if (conn_info->conn_state == E_VDSP_MSG_CONN_CONNECTED) {
			if (ctrl->cleanup) {
				osal_mutex_unlock(&conn_info->conn_info_lock);
				ipcf_vdsp_msg_invalid_conn_data(ctrl, conn_info);
				osal_mutex_lock(&conn_info->conn_info_lock);
			}
			ipcf_vdsp_msg_conn_drop_all(conn_info);
			osal_fifo_free(&conn_info->msg_rx_len_fifo);
			osal_fifo_free(&conn_info->msg_rx_data_fifo);
			conn_info->conn_state = E_VDSP_MSG_CONN_INVALID;
		} else {
			shm_err("dsp_id:%d cid:%d conn already destroy\n", dsp_id, cid);
			ret = -EFAULT;
		}
		osal_mutex_unlock(&conn_info->conn_info_lock);
	} else {
		shm_warn("dsp_id:%d cid:%d is not exist\n", dsp_id, cid);
		ret = -EFAULT;
	}

	shm_info("dsp_id:%d cid:%d pid:%d conn destroy end, cnt:%d\n",
		dsp_id, cid, ctrl->pid, ipcf_vdsp_msg_conn_get_count(dsp_id));

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t ipcf_vdsp_msg_readable_notify(
	struct ipc_shm_data_t *ipcfhal_ins, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	uint32_t dsp_id;
	struct ipcf_vdsp_msg_ctx* msg_ctx;

	// dsp_id checked by caller
	dsp_id = (uint32_t)get_vdsp_id_by_inst(instance);
	msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);
	if (msg_ctx == NULL) {
		shm_err("dsp_id %u get msg_ctx is NULL\n", dsp_id);
		return -EINVAL;
	}
	if (0u == msg_ctx->msg_mode_flag) {
		shm_err("vdsp%d msg mode disable will drop recv data\n", dsp_id);
		return 0;
	}

	struct ipcf_vdsp_msg_conn_info *conn_info;
	struct vdsp_msg_hdr *msg_hdr = (struct vdsp_msg_hdr *)buf;
	uint32_t cid = msg_hdr->cid;

	shm_dbg("vdsp%d cid:%d flag:%d seq:%d inst:%d chan:%d payload_size:%d\n",
		dsp_id, cid, msg_hdr->flags, msg_hdr->seq, instance, chan_id, msg_hdr->payload_size);
	conn_info = ipcf_vdsp_msg_conn_info_get_by_id(dsp_id, cid);
	if (NULL != conn_info) {
		osal_mutex_lock(&conn_info->conn_info_lock);
		if (conn_info->conn_state == E_VDSP_MSG_CONN_CONNECTED) {
			ipcf_vdsp_msg_recv_data_tofifo(ipcfhal_ins, chan_id, conn_info, buf, size);
			osal_sema_up(&conn_info->msg_read_sem);
		} else {
			shm_err("vdsp%d cid:%d read notfiy failed due to conn_state:%d\n", dsp_id, cid, conn_info->conn_state);
		}
		osal_mutex_unlock(&conn_info->conn_info_lock);
	} else {
		shm_err("vdsp%d cid:%d can not find conn_info\n", dsp_id, cid);
		ret = -EFAULT;
	}

	return ret;
}

static int32_t ipcf_vdsp_msg_chan_enable(
	uint32_t dsp_id, uint32_t instance, uint32_t channel_id, struct ipcfhal_file_chan_t *file_chan)
{
	int32_t rc = 0;
	int32_t ret = 0;
	struct ipcfhal_file_chan_t *hal_file_chan;

	struct ioc_chan_cfg_en chn_cfg = {
		.instance = instance,
		.channel_id = channel_id,
		.fifo_size = IPCF_VDSP_CHAN_FIFO_SIZE,
		.fifo_type = IPCF_VDSP_CHAN_FIFO_TYPE,
	};

	shm_dbg("vdsp%d chan:%d/%d\n", dsp_id, instance, channel_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hal_file_chan = (struct ipcfhal_file_chan_t *)osal_kzalloc(sizeof(*hal_file_chan), OSAL_KMALLOC_KERNEL);
	if (NULL == hal_file_chan) {
		shm_err("vdsp%d fail to alloc ipcfhal_file_chan_t\n", dsp_id);
		ret = -EFAULT;
	} else {
		hal_file_chan->instance = instance;
		hal_file_chan->channel_id = channel_id;
		hal_file_chan->ipcfhal_dev = file_chan->ipcfhal_dev;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		rc = ioctl_enable_channel((unsigned long)&chn_cfg, hal_file_chan);
		if (rc < 0) {
			shm_err("vdsp%d fail to enable chan(%d/%d)\n", dsp_id, instance, channel_id);
			osal_kfree(hal_file_chan);
			ret = -EFAULT;
		} else {
			ipcf_vdsp_msg_set_file_chans(dsp_id, instance, channel_id, hal_file_chan);
		}
	}

	return ret;
}

static int32_t ipcf_vdsp_msg_chan_disable(
	uint32_t dsp_id, uint32_t instance, uint32_t channel_id)
{
	int32_t rc = 0;
	int32_t ret = 0;
	struct ipcfhal_file_chan_t *hal_file_chan;
	struct ioc_chan_cfg_dis chn_cfg = {
		.instance = instance,
		.channel_id = channel_id,
	};

	hal_file_chan = ipcf_vdsp_msg_get_file_chans(dsp_id, instance, channel_id);
	if (NULL != hal_file_chan) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		rc = ioctl_disable_channel((unsigned long)&chn_cfg, hal_file_chan);
		if (rc < 0) {
			shm_err("vdsp%d fail to disable chan(%d/%d)\n", dsp_id, instance, channel_id);
			ret = -EFAULT;
		} else {
			ipcf_vdsp_msg_set_file_chans(dsp_id, instance, channel_id, NULL);
			osal_kfree(hal_file_chan);
		}
	} else {
		shm_err("vdsp%d can not get file chans with chan(%d/%d)\n",
			dsp_id, instance, channel_id);
		ret = -EFAULT;
	}

	return ret;
}

static void ipcf_vdsp_msg_drop_all(uint32_t dsp_id)
{
	struct ipcf_vdsp_msg_ctx* msg_ctx;
	struct ipcf_vdsp_msg_conn_info *conn_info;

	msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);

	for (uint32_t idx = 0; idx < IPCF_VDSP_CONN_INFO_MAX; idx++) {
		//coverity[cert_exp34_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_exp34_01
		conn_info = &msg_ctx->conn_infos[idx];
		if (conn_info->conn_state != E_VDSP_MSG_CONN_CONNECTED) {
			continue;
		}
		shm_warn("vdsp%d drop connection cid(%d)\n", dsp_id, conn_info->cid);
		ipcf_vdsp_msg_conn_drop_all(conn_info);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t ipcf_vdsp_msg_state_switch(
	struct ipcf_vdsp_ctrl *ctrl, struct ipcfhal_file_chan_t *file_chan)
{
	int32_t rc = 0, ret = 0;
	uint32_t instance, channel_id;
	uint32_t inst_min;
	uint32_t dsp_id = ctrl->dsp_id;
	uint32_t enable_flag = ctrl->enable_flag;
	struct ipcfhal_file_chan_t *tmp_chan;
	struct ipcf_vdsp_msg_ctx* msg_ctx;
	bool error_occur = false;

	inst_min = get_inst_min_by_vdsp_id(dsp_id);
	msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);
	if (msg_ctx == NULL) {
		shm_err("dsp_id %u get msg_ctx is NULL\n", dsp_id);
		return -EINVAL;
	}

	if (enable_flag == msg_ctx->msg_mode_flag) {
		shm_warn("vdsp%d ipcf msg mode already switch to %d\n", dsp_id, enable_flag);
		return -EFAULT;
	}

	shm_dbg("vdsp%d ipcf msg mode switch to %d begin\n", dsp_id, enable_flag);

	osal_mutex_lock(&msg_ctx->msg_ctx_lock);

	for (instance = inst_min; instance < inst_min + IPCF_VDSP_INS_NUM; instance++) {
		for (channel_id = 0; channel_id < IPCF_VDSP_CHAN_NUM_PER_INS; channel_id++) {
			if (0u != enable_flag) {
				rc = ipcf_vdsp_msg_chan_enable(dsp_id, instance, channel_id, file_chan);
			} else {
				rc = ipcf_vdsp_msg_chan_disable(dsp_id, instance, channel_id);
			}
			if (0 != rc) {
				shm_err("vdsp%d %s chan(%d/%d) failed\n",
					dsp_id, (0u != enable_flag) ? "enable" : "disable", instance, channel_id);
				error_occur = true;
				break;
			}
		}
		if (error_occur) {
			break;
		}
	}

	if (error_occur) {
		// do rollback
		for (uint32_t tmp_instance = inst_min; tmp_instance < instance; tmp_instance++) {
			for (channel_id = 0; channel_id < IPCF_VDSP_CHAN_NUM_PER_INS; channel_id++) {
				tmp_chan = ipcf_vdsp_msg_get_file_chans(dsp_id, tmp_instance, channel_id);
				if (0u != enable_flag) {
					rc = ipcf_vdsp_msg_chan_disable(dsp_id, tmp_instance, channel_id);
				} else {
					rc = ipcf_vdsp_msg_chan_enable(dsp_id, tmp_instance, channel_id, file_chan);
				}
				shm_err("vdsp%d %s rollback chan(%d/%d) failed, rc:%d\n",
					dsp_id, (0u != enable_flag) ? "enable" : "disable", tmp_instance, channel_id, rc);
			}
		}
		for (uint32_t tmp_channel_id = 0; tmp_channel_id < channel_id; tmp_channel_id++) {
			tmp_chan = ipcf_vdsp_msg_get_file_chans(dsp_id, instance, tmp_channel_id);
			if (0u != enable_flag) {
				rc = ipcf_vdsp_msg_chan_disable(dsp_id, instance, tmp_channel_id);
			} else {
				rc = ipcf_vdsp_msg_chan_enable(dsp_id, instance, tmp_channel_id, file_chan);
			}
			shm_err("vdsp%d %s rollback chan(%d/%d) failed, rc:%d\n",
				dsp_id, (0u != enable_flag) ? "enable" : "disable", instance, tmp_channel_id, rc);
		}
	} else {
		msg_ctx->msg_mode_flag = (uint32_t)enable_flag;
	}

	ipcf_vdsp_msg_drop_all(dsp_id);

	osal_mutex_unlock(&msg_ctx->msg_ctx_lock);

	ret = error_occur ? -EFAULT : 0;

	shm_info("vdsp%d ipcf msg mode switch to %d end, ret:%d\n", dsp_id, enable_flag, ret);

	return ret;
}

static struct ipcfhal_file_chan_t *ipcf_vdsp_msg_get_writable_chan(uint32_t dsp_id)
{
	struct ipcfhal_file_chan_t *file_chan;
	struct ipcf_vdsp_msg_ctx *msg_ctx = get_ipcf_vdsp_msg_ctx(dsp_id);

	// get next writable pair<instance, chan>
	uint32_t writable_pair = (uint32_t)osal_atomic_inc_return(&msg_ctx->writable_chan_idx)
		% (IPCF_VDSP_INS_NUM * IPCF_VDSP_CHAN_NUM_PER_INS);
	uint32_t instance = writable_pair & 1u;
	uint32_t channel_id = writable_pair >> 1u;

	instance += (uint32_t)get_inst_min_by_vdsp_id(dsp_id);
	file_chan = ipcf_vdsp_msg_get_file_chans(dsp_id, instance, channel_id);
	if (NULL == file_chan) {
		shm_err("vdsp%d chan(%d/%d) not init\n", dsp_id, instance, channel_id);
	}

	return file_chan;
}

static void ipcf_vdsp_msg_put_writable_chan(struct ipcfhal_file_chan_t *chan)
{
	;
}

static int32_t ipcf_vdsp_msg_send(struct vdsp_msg_hdr *msg)
{
	int32_t ret = 0;
	struct ipcfhal_file_chan_t *chan;
	struct vdsp_msg_hdr msg_cache;

	if (copy_from_user(&msg_cache, msg, sizeof(msg_cache))) {
		shm_err("%s copy_from_user failed\n", __func__);
		return -EFAULT;
	}

	chan = ipcf_vdsp_msg_get_writable_chan(msg_cache.dsp_id);
	if (NULL == chan) {
		return -EINVAL;
	}

	ret = (int32_t)ipcf_vdsp_msg_write_data(chan, (const uint8_t *)msg, ipcf_vdsp_msg_get_msg_size(&msg_cache));
	shm_dbg("dsp_id:%d cid:%d flag:%d seq:%d inst:%d chan:%d ret:%d\n",
		msg_cache.dsp_id, msg_cache.cid, msg_cache.flags, msg_cache.seq, chan->instance, chan->channel_id, ret);
	ipcf_vdsp_msg_put_writable_chan(chan);

	return ret;
}

static int32_t ipcf_vdsp_msg_abort(struct ipcf_vdsp_ctrl *ctrl)
{
	int32_t ret = 0;
	struct ipcf_vdsp_msg_conn_info *conn_info;

	conn_info = ipcf_vdsp_msg_conn_info_get_by_id(ctrl->dsp_id, ctrl->cid);
	if (NULL != conn_info) {
		struct vdsp_msg_hdr msg_hdr = {
			.recv_abort = 1,
		};

		osal_mutex_lock(&conn_info->conn_info_lock);
		if (conn_info->conn_state == E_VDSP_MSG_CONN_CONNECTED) {
			ipcf_vdsp_msg_conn_fifo_in(conn_info, (uint8_t *)&msg_hdr, sizeof(msg_hdr));
			osal_sema_up(&conn_info->msg_read_sem);
		} else {
			shm_err("vdsp%d cid:%d abort failed due to conn_state:%d\n", ctrl->dsp_id, ctrl->cid, conn_info->conn_state);
		}
		osal_mutex_unlock(&conn_info->conn_info_lock);
	} else {
		ret = -EINVAL;
	}

	return ret;
}

static bool ipcf_vdsp_msg_hdr_is_abort(struct vdsp_msg_hdr *msg)
{
	struct vdsp_msg_hdr msg_cache;

	if (copy_from_user(&msg_cache, msg, sizeof(msg_cache))) {
		shm_err("%s copy_from_user failed\n", __func__);
		return false;
	}

	if (0u != msg_cache.recv_abort) {
		return true;
	}

	return false;
}

#ifdef __QNX__
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long _hal_ipc_shm_ioctl(struct ipcfhal_file_chan_t *hal_file_chan, uint32_t cmd, unsigned long arg)
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long hal_ipc_shm_ioctl(struct file *filp, uint32_t cmd, unsigned long arg)
#endif
{
	int32_t	retval = 0;
#ifdef __linux__
	struct ipcfhal_file_chan_t *hal_file_chan = NULL;
#endif

#ifdef __linux__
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
#endif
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
		retval = ioctl_enable_channel(arg, hal_file_chan);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case IPCF_IO_MASK_CHANNEL_DISABLE: {
		osal_mutex_lock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		retval = ioctl_disable_channel(arg, hal_file_chan);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case IPCF_IO_CHECK_VERSION: {
		osal_mutex_lock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ioctl_check_version((struct ipcf_ver_check_info __user *)arg);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case IPCF_IO_MASK_CHANNEL_REQUEST: {
		osal_mutex_lock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ioctl_request_chan_tovdsp(arg, hal_file_chan);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		break;
	}
#ifdef __QNX__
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

#endif

	case IPCF_VDSP_MSG_CTRL:
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ipcf_vdsp_msg_state_switch((struct ipcf_vdsp_ctrl *)arg, hal_file_chan);
		break;
	case IPCF_VDSP_MSG_CONN_CREATE:
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ipcf_vdsp_msg_conn_create((struct ipcf_vdsp_ctrl *)arg);
		break;
	case IPCF_VDSP_MSG_CONN_DESTROY:
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ipcf_vdsp_msg_conn_destroy((struct ipcf_vdsp_ctrl *)arg);
		break;
	case IPCF_VDSP_MSG_RECV_ABORT: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ipcf_vdsp_msg_abort((struct ipcf_vdsp_ctrl*)arg);
		break;
	}
	case IPCF_VDSP_MSG_SEND: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		retval = ipcf_vdsp_msg_send((struct vdsp_msg_hdr*)arg);
		break;
	}
	case IPCF_VDSP_MSG_RECV: {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		struct vdsp_msg_hdr *msg= (struct vdsp_msg_hdr*)arg;
		retval = ipcf_vdsp_msg_recv(msg, 1);
		if (ipcf_vdsp_msg_hdr_is_abort(msg)) {
			retval = -EIO;
		}
		break;
	}
	default:
		shm_err("[%u][x] %s(%d) invalide ioctl %u\n",
			hal_file_chan->instance, current->comm, task_pid_nr(current), cmd);
		retval = -EINVAL;
		break;
	}

	return (long)retval;
}

#ifdef __QNX__
static int hal_ipc_shm_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
	shm_err("IPCF on QNX donot support read or write, please use ioctl.\n");
	return EIO;
}

static int hal_ipc_shm_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
	shm_err("IPCF on QNX donot support read or write, please use ioctl.\n");
	return EIO;
}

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

	if (msg->i.nbytes > ctp->msg_max_size) {
		shm_err("cdev: iofunc data(size=%d) is larger than msg buffer(size=%ld)\n",
			msg->i.nbytes, ctp->msg_max_size);
		return ENOMEM;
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

	iofunc_attr_lock(&dev->attr_base);
	ret = iofunc_open(ctp, msg, &dev->attr_base, NULL, NULL);
	if (ret != 0) {
		iofunc_attr_unlock (&dev->attr_base);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ocb);
		shm_err("iofunc_open error, ret %d \n", ret);
		return ret;
	}
	ret = iofunc_ocb_attach(ctp, msg, ocb, handle, NULL);
	iofunc_attr_unlock(&dev->attr_base);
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
		iofunc_attr_lock(&dev->attr_base);
		iofunc_ocb_detach(ctp, ocb);
		iofunc_attr_unlock (&dev->attr_base);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(ocb);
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hal_ipc_shm_release(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
	int32_t	retval = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct ipcfhal_file_chan_t * hal_file_chan = (struct ipcfhal_file_chan_t *)ocb->reserved;
	struct os_dev *dev = NULL;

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

	dev = &hal_file_chan->ipcfhal_dev->osdev;
	iofunc_attr_lock(&dev->attr_base);
	iofunc_ocb_detach(ctp, ocb);
	iofunc_attr_unlock (&dev->attr_base);
	osal_kfree(ocb->reserved);
	ocb->reserved = NULL;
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

	if (hal_file_chan == NULL || hal_file_chan->ipcfhal_dev == NULL) {
		shm_err("[x][x] ipcfhal file no opend, please open it\n");
		return -EFAULT;
	}

	osal_mutex_lock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
	ins = hal_file_chan->instance;
	ch = hal_file_chan->channel_id;
	if (ins >= (uint32_t)IPCF_INS_NUM_MAX ||
	    ch >= (uint32_t)IPCF_CHAN_NUM_MAX ||
	    hal_file_chan->ipcfhal_ins == NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		shm_warn("[x][x] ins[%u] ch[%u] ipcfhal_ins[0x%llx] invalid\n",
			ins, ch, (long long unsigned int)hal_file_chan->ipcfhal_ins);
		osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
		return EOK;
	}
	channel = &hal_file_chan->ipcfhal_ins->channel[ch];
	osal_mutex_unlock(&hal_file_chan->ipcfhal_dev->ioctl_lock);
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
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t init_ipcfhal_chrdev(struct ipcfhal_res_t *ipcfhal_dev)
{
	struct os_dev *dev = &ipcfhal_dev->osdev;
	char dev_path[OS_DEV_NAME_LEN + 8];
	thread_pool_attr_t pool_attr;
	thread_pool_t *tpp;
	static pthread_attr_t pthread_default_attr;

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

	(void)snprintf(dev_path, sizeof(dev_path), "/dev/%s", IPCF_CHRDEV_NAME);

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
	pool_attr.attr = &pthread_default_attr;
	init_default_attr(pool_attr.attr);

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
#else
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
							OSAL_KMALLOC_KERNEL);
	if (hal_file_chan == NULL) {
		shm_err("[x][x] ipcfhal file kzalloc hal_file_chan failed\n");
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
#endif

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
			(int64_t)sizeof(*ipcfhal_ins) * (int64_t)num_ins, OSAL_KMALLOC_KERNEL);
	if (ipcfhal_ins == NULL) {
		shm_err("[x][x] ipcfhal_ins alloc failed\n");
		return -ENOMEM;
	}

	ipcfhal_dev->dev = dev;
	ipcfhal_dev->num_ins = num_ins;
	ipcfhal_dev->ipcfhal_ins = ipcfhal_ins;
#ifdef __linux__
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

#ifdef __QNX__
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
		chans = (struct ipc_channel_info *)osal_kzalloc(sizeof(*chans) * num_chans, OSAL_KMALLOC_KERNEL);
		if (chans == NULL) {
			shm_err("[%u][x] chans alloc failed\n", instance);
			continue;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		usr_ch = (struct ipc_shm_channel_t *)osal_kzalloc(sizeof(*usr_ch) * num_chans, OSAL_KMALLOC_KERNEL);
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

		shm_info("[%u][x] insert success\n", instance);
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

static int32_t free_ipcfhal_dev_resource(struct ipcfhal_res_t *ipcfhal_dev)
{
	struct ipc_shm_data_t *ipcfhal_ins;

	for (int32_t i = 0; i < ipcfhal_dev->num_ins; i++) {
		ipcfhal_ins = &ipcfhal_dev->ipcfhal_ins[i];
		(void)hb_ipc_close_instance((int32_t)ipcfhal_ins->instance);
		hal_ipc_shm_channel_free(ipcfhal_ins);
		radix_tree_delete(&ipcfhal_dev->ipcfhal_tree, ipcfhal_ins->instance);
		dev_debugfs_remove(ipcfhal_ins);
		osal_kfree(ipcfhal_ins->channel);
	}

	osal_mutex_destroy(&ipcfhal_dev->ioctl_lock);
	osal_kfree(ipcfhal_dev->ipcfhal_ins);
	osal_kfree(ipcfhal_dev);

	return 0;
}

#ifdef __QNX__
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hb_ipcfhal_probe(struct platform_device *pdev)
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static int32_t hb_ipcfhal_probe(struct platform_device *pdev)
#endif
{
	struct device *dev = &pdev->dev;
	struct ipcfhal_res_t *ipcfhal_dev;
	int32_t ret = 0;

	shm_info("[x][x] ipcfhal probe...\n");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	ipcfhal_dev = (struct ipcfhal_res_t *)osal_kzalloc(sizeof(*ipcfhal_dev), OSAL_KMALLOC_KERNEL);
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

	(void)ipcf_vdsp_msg_ctx_init();
	/* There will be an infinite loop in thread_pool_start on QNX, so it will not return from init_ipcfhal_chrdev.
	 * Please do not add code after init_ipcfhal_chrdev on QNX.
	 */
	ret = init_ipcfhal_chrdev(ipcfhal_dev);
	if (ret < 0) {
		shm_err("[x][x] ipcfhal init_ipcfhal_chrdev failed\n");
		ipcf_vdsp_msg_ctx_deinit();
		(void)free_ipcfhal_dev_resource(ipcfhal_dev);
		return ret;
	}

	shm_info("[x][x] ipcfhal probe success\n");

	return ret;
}

static int32_t hb_ipcfhal_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ipcfhal_res_t *ipcfhal_dev = (struct ipcfhal_res_t *)platform_get_drvdata(pdev);

#ifdef __linux__
	device_destroy(ipcfhal_dev->chr_class, ipcfhal_dev->dev_num);
	class_destroy(ipcfhal_dev->chr_class);
	cdev_del(&ipcfhal_dev->hal_cdev);
	unregister_chrdev_region(ipcfhal_dev->dev_num, 1);
#endif
	ipcf_vdsp_msg_ctx_deinit();

	return free_ipcfhal_dev_resource(ipcfhal_dev);
}

#ifdef __linux__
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

MODULE_VERSION("1.1.0");
MODULE_DESCRIPTION("User mode Dummy IPCF Hal device interface");
MODULE_LICENSE("GPL v2");
#endif
