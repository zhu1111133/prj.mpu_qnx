/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2025 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hobot_rpmsg_char.c
 *
 * @NO{S17E09C02U}
 * @ASIL{B}
 */

#if defined(__QNX__)
#include <rpmsg/virtio.h>
#include <linux_compat.h>
#include "qnx_cdev.h"
#else
#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/rpmsg.h>
#include <linux/virtio.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_irq.h>
#include <linux/platform_device.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/list.h>
#include <linux/rwsem.h>
#include <linux/errno.h>
#include <linux/time.h>
#include <linux/kfifo.h>
#endif

#include <osal.h>
#include "hobot_rpmsg.h"

#if defined(__QNX__)
#ifndef KERN_NOTICE
#define KERN_NOTICE ""
#endif
#define KBUILD_MODNAME "rpmsg_char"
#define printk_ratelimited printf
#define fl_owner_t int32_t
#define down_write osal_sema_down_interruptible
#define up_write osal_sema_up
#define down_read osal_sema_down_interruptible
#define up_read osal_sema_up
#define init_rwsem(x) osal_sema_init(x, 1)
#define wake_up_interruptible osal_wake_up

// ref: hardware/basesys-qnx/helper/qnx_cdev.c:4
struct driver_context {
	struct qnx_cdev *cdev;
	iofunc_ocb_t ocb;
	struct file cfile;
	int32_t open_ret;
};
#endif

/* convenience wrappers for printing errors and debug messages */
#define rpmsg_fmt(fmt) "hb_rpmsg: %s() [%d]: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define rpmsg_err(fmt, ...) osal_pr_err(rpmsg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define rpmsg_info(fmt, ...) osal_pr_info(rpmsg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define rpmsg_warn(fmt, ...) osal_pr_warn(rpmsg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define rpmsg_dbg(fmt, ...) osal_pr_debug(rpmsg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
#define rpmsg_log_ratelimited(level, fmt, ...) \
			printk_ratelimited(level rpmsg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

#define PROC_NODE_PERM (0777) /* PRQA S 0336 */

/* ioctl*/
#define RPMSG_CHRDEV_IOC_MAGIC		'h'
#if defined(__QNX__)
#define RPMSG_IO_SET_TIMEOUT		_IOWR(RPMSG_CHRDEV_IOC_MAGIC, 0, int32_t)
#else
#define RPMSG_IO_SET_TIMEOUT		_IO(RPMSG_CHRDEV_IOC_MAGIC, 0)
#endif
#define RPMSG_IO_SET_CRC_CHECK		_IO(RPMSG_CHRDEV_IOC_MAGIC, 1)
#define RPMSG_IO_NR_VER_CHECK		_IOWR(RPMSG_CHRDEV_IOC_MAGIC, 2, struct rpmsg_ver_check_info)
#define RPMSG_VER_MAJOR			(1)
#define RPMSG_VER_MINOR			(2)

#define INVALID_ARG			(1)
#define INVALID_SERVER			(2)
#define OUT_OF_RES			(3)
#define KER_USR_TRANS			(4)
#define SEND_BUF_OVERSIZE		(5)
#define NO_MEM				(6)
#define TIMEOUT				(7)
#define SIGNAL_STOP			(8)
#define RECV_BUF_OVERFLOW		(9)
#define NOT_START_SERVER		(10)
#define CRC_ERROR			(11)
#define RPMSG_ERR_NR			(12)

#define DEVICE_NAME_LEN_MAX		(64)
#define DEVICE_NAME_PREFIX		"/dev/"
#define OPEN_FILE_PERM			(0644) /* PRQA S 0336 */
#define INVALID_ERROR_CODE		"invalid error code"
#define UNCLASSED_ERROR_CODE		"unclassed error code"
#define CRC_VAL_SIZE			(2)
#define CRC_AND_VAL			(0xff)
#define CRC_SHIFT_VAL			(8)
#define DATA_OFFSET			((CRC_VAL_SIZE))
#define SERVER_MASK			(0x52504d47u)
#define DEFAULT_BUFFER_SIZE		(240)
#define MS_PER_INTERVAL			(5)
#define DEFAULT_FIFO_SIZE		(((uint32_t)(DEFAULT_BUFFER_SIZE) + 4u)* 64u)

struct rpmsg_ver_check_info {
	uint32_t major;
	uint32_t minor;
};

struct error_message {
	int32_t error_code;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	const char *error_message;
};

#if defined(__linux__)
/**
 * @struct rpmsg_info_s
 * Define the descriptor of rpmsg send and recv info.
 * @NO{S17E09C02}
 */
struct rpmsg_info_s {
	uint64_t buf;/** data buffer*/
	int32_t len;/** data length*/
	int32_t timeout;/** timeout in block transfer mode in milliseconds*/
	uint32_t use_def_timeout;/** !0: use default timeout, 0: use new timeout*/
	uint64_t valid_size;/**< recv valid data size*/
};
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct error_message message[RPMSG_ERR_NR] = {
	{0, NULL},
	{INVALID_ARG, "invalid arguments"},
	{INVALID_SERVER, "server not support"},
	{OUT_OF_RES, "local resource allocate fail"},
	{KER_USR_TRANS, "kernel & userspace data transfer error"},
	{SEND_BUF_OVERSIZE, "send message is too big"},
	{NO_MEM, "no comminication buffer available"},
	{TIMEOUT, "transfer block timeout"},
	{SIGNAL_STOP, "operation stopped by signal"},
	{RECV_BUF_OVERFLOW, "receive buffer in not enough"},
	{NOT_START_SERVER, "server not start"},
	{CRC_ERROR, "crc check error"},
};

struct debug_statistics {
	int32_t send_frame_count;
	int32_t send_nonblock_fail_count;
	int32_t send_block_timeout_count;
	int32_t recv_frame_count;
	int32_t recv_nonblock_fail_count;
	int32_t recv_block_timeout_count;
	int32_t callback_fail_count;
	int32_t callback_succ_count;
	int32_t crc_error_count;
};

struct config_fifo_size {
	uint32_t user_cfg_size;/**< user config the fifo size, default: 0*/
	uint32_t cur_cfg_size;/**< curruent using the fifo size, default: DEFAULT_FIFO_SIZE*/
};

struct rpmsg_char_port {
	struct rpmsg_device *rpdev;
	char server_name[RPMSG_NAME_SIZE];
	struct proc_dir_entry *server_entry;
	struct debug_statistics statistics;
	struct proc_dir_entry *statistics_entry;
	dev_t devno;
#if defined(__QNX__)
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct qnx_cdev cdev;
#else
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct cdev cdev;
#endif
	int32_t sleep_ms;
	osal_list_head_t list;
#if defined(__QNX__)
	osal_sem_t valid_rwsem;
#else
	struct rw_semaphore valid_rwsem;
#endif
	int32_t valid;
	osal_mutex_t write_mutex;
	char *write_buffer;
	osal_waitqueue_t readqueue;
	int32_t crc_check;
	osal_atomic_t users;
	osal_mutex_t fifo_mutex;
	osal_fifo_t rxfifo;
	struct proc_dir_entry *fifo_size_entry;
	struct config_fifo_size fifo_size;
};

struct global_data {
	struct platform_device *pdev;
	struct rpmsg_device_id *id_table;
	uint32_t nr_server;
	struct proc_dir_entry *top_entry;
	struct class *rpmsg_chrdev_class;
	dev_t devno_from;
	int32_t rpmsg_chrdev_major;
	osal_list_head_t chrdev_list;
	osal_mutex_t chrdev_list_mutex;
};

#if defined(__QNX__)
#define RPMSG_PORT_MAX 8
static int rpmsg_port_id = 0;
static struct rpmsg_char_port *g_port[RPMSG_PORT_MAX] = {0};

static struct rpmsg_char_port *rpmsg_port_by_name(char *name)
{
	int i = 0;

	for (i = 0; i < RPMSG_PORT_MAX; i++) {
		if (!g_port[i] || !g_port[i]->cdev.name)
			continue;

		if (strcmp(g_port[i]->cdev.name, name) == 0) {
			return g_port[i];
		}
	}

	return NULL;
}
#endif

static struct global_data gd;

/*rpmsg debug parameter*/
static int g_enable_timestamp = -1;
#if defined(__linux__)
module_param(g_enable_timestamp, int, 0644);
MODULE_PARM_DESC(g_enable_timestamp, "enable timestamp log for rpmsg server");
#endif

static int32_t proc_statistics_show(struct seq_file *m, void *v) /* PRQA S 3206 */
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(m->private);

	seq_printf(m, "valid = %d\n", port->valid);
	seq_printf(m, "send_frame_count = %d\n", port->statistics.send_frame_count);
	seq_printf(m, "send_nonblock_fail_count = %d\n", port->statistics.send_nonblock_fail_count);
	seq_printf(m, "send_block_timeout_count = %d\n",  port->statistics.send_block_timeout_count);
	seq_printf(m, "recv_frame_count = %d\n", port->statistics.recv_frame_count);
	seq_printf(m, "recv_nonblock_fail_count = %d\n", port->statistics.recv_nonblock_fail_count);
	seq_printf(m, "recv_block_timeout_count = %d\n", port->statistics.recv_block_timeout_count);
	seq_printf(m, "callback_fail_count = %d\n", port->statistics.callback_fail_count);
	seq_printf(m, "callback_succ_count = %d\n", port->statistics.callback_succ_count);
	seq_printf(m, "crc_error_count = %d\n", port->statistics.crc_error_count);

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t proc_statistics_write(struct file *file, /* PRQA S 3673 */
	const char __user *buffer, size_t count, loff_t *ppos) /* PRQA S 3206 */
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		(((struct seq_file *)file->private_data)->private);

	(void)memset((void *)&port->statistics, 0, sizeof(port->statistics));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return count; /* PRQA S 4446 */
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t proc_statistics_open(struct inode *inode, struct file *file) /* PRQA S 3673 */
{
	// return single_open(file, proc_statistics_show, PDE_DATA(inode));
	return single_open(file, proc_statistics_show, pde_data(inode));
}
#if 0
static const struct file_operations statistics_ops = {
	.owner = THIS_MODULE,
	.open = proc_statistics_open,
	.read = seq_read,
	.write = proc_statistics_write,
	.llseek = seq_lseek,
	.release = single_release,
};
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops statistics_ops = {
//	.owner = THIS_MODULE,
	.proc_open = proc_statistics_open,
	.proc_read = seq_read,
	.proc_write = proc_statistics_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

#endif

static int32_t proc_fifo_size_show(struct seq_file *m, void *v) /* PRQA S 3206 */
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(m->private);

	seq_printf(m, "user config fifo size is %u\n", port->fifo_size.user_cfg_size);
	seq_printf(m, "current using fifo size is %u\n", port->fifo_size.cur_cfg_size);

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t proc_fifo_size_write(struct file *file, /* PRQA S 3673 */
	const char __user *buffer, size_t count, loff_t *ppos) /* PRQA S 3206 */
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		(((struct seq_file *)file->private_data)->private);

#if defined(__QNX__)
	port->fifo_size.user_cfg_size = atoi(buffer);
#else
	if (kstrtouint_from_user(buffer, count, 10, &port->fifo_size.user_cfg_size) != 0) {
		rpmsg_err("Failed to parse fifo size\n");
		return -EINVAL;
	}
#endif

	if (port->fifo_size.user_cfg_size == 0u) {
		rpmsg_dbg("user config fifo size (0), fifo size will use default size (%u)\n", DEFAULT_FIFO_SIZE);
	}

	return (ssize_t)count;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t proc_fifo_size_open(struct inode *inode, struct file *file) /* PRQA S 3673 */
{
	return single_open(file, proc_fifo_size_show, pde_data(inode));
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops fifo_size_ops = {
//	.owner = THIS_MODULE,
	.proc_open = proc_fifo_size_open,
	.proc_read = seq_read,
	.proc_write = proc_fifo_size_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int32_t proc_top_dir_init(const struct platform_device *pdev, struct global_data *pgd)
{
	pgd->top_entry = proc_mkdir("rpmsg_server", NULL);
	if (pgd->top_entry == NULL) {
		dev_err(&pdev->dev, "create top_entry error\n");

		return -EINVAL;
	}

	return 0;
}

static void proc_top_dir_deinit(void)
{
	remove_proc_entry("rpmsg_server", NULL);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_0
static int32_t rpmsg_char_probe(struct rpmsg_device *rpdev)
{
	struct rpmsg_char_port *port = NULL;
	int32_t ret = 0;

	// only registered server can trigger rpmsg_char_probe
	// so we can find corresponding server certainly
	osal_mutex_lock(&gd.chrdev_list_mutex);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	osal_list_for_each_entry(port, &gd.chrdev_list, list) { /* PRQA S 1020, 1021, 0497, 0306, 3432 */
		if (strcmp(port->server_name, rpdev->id.name) == 0)
			break;
	}
	osal_mutex_unlock(&gd.chrdev_list_mutex);
	dev_info(&rpdev->dev, "%s server probe\n", port->server_name);

	down_write(&port->valid_rwsem);

	if (port->valid != 0) {
		dev_info(&rpdev->dev, "%s server already valid\n", port->server_name);
		up_write(&port->valid_rwsem);

		return 0;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	port->write_buffer = (char *)osal_kmalloc(DEFAULT_BUFFER_SIZE, OSAL_KMALLOC_KERNEL);
	if (port->write_buffer == NULL) {
		dev_err(&rpdev->dev, "allocate write_buffer error\n");
		ret = -1;
		up_write(&port->valid_rwsem);

		return ret;
	}
	port->rpdev = rpdev;
	port->valid = 1;
	// enable annouce create
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	rpdev->announce = true;
	dev_set_drvdata(&rpdev->dev, (void *)port);

	up_write(&port->valid_rwsem);

	return 0;
}

static void rpmsg_char_remove(struct rpmsg_device *rpdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)dev_get_drvdata(&rpdev->dev);

	down_write(&port->valid_rwsem);
	// invalidate endpoint / rpmsg_device
	port->valid = 0;
	port->rpdev = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	rpdev->announce = false;
	osal_kfree((void *)port->write_buffer);
	port->write_buffer = NULL;
	up_write(&port->valid_rwsem);

	// wakeup any blocked readers
	wake_up_interruptible(&port->readqueue); /* PRQA S 3469 */
}

static int32_t rpmsg_char_cb(struct rpmsg_device *rpdev, void *data, /* PRQA S 3673 */
int32_t len, void *priv, uint32_t src) /* PRQA S 3206 */
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)dev_get_drvdata(&rpdev->dev);
	osal_time_t callback_start_time, callback_end_time;
	uint32_t avail = 0u;
	bool save_sta = false;

	if (0 <= g_enable_timestamp) {
		osal_time_get_real(&callback_start_time);
	}
	osal_mutex_lock(&port->fifo_mutex);
	rpmsg_dbg("[%s] current users is %d\n", port->server_name, osal_atomic_read(&port->users));
	if (osal_atomic_read(&port->users) <= 0) {
		rpmsg_info("[%s] current users is %d\n", port->server_name, osal_atomic_read(&port->users));
		osal_mutex_unlock(&port->fifo_mutex);
		return 0;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	avail = osal_fifo_avail(&port->rxfifo);
	if (len + sizeof(len) > (int32_t)avail) {
		++port->statistics.callback_fail_count;
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		osal_fifo_in(&port->rxfifo, (uint8_t *)&len, sizeof(len));
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		osal_fifo_in(&port->rxfifo, (uint8_t *)data, len);
		save_sta = true;
		++port->statistics.callback_succ_count;
	}
	osal_mutex_unlock(&port->fifo_mutex);
	if (save_sta) {
		// wake up any blocked readers
		wake_up_interruptible(&port->readqueue); /* PRQA S 3469 */
		rpmsg_dbg("success fifo in len %d\n", len);
	} else {
		rpmsg_log_ratelimited(KERN_NOTICE, "[%s] users[%d] failed fifo in len %d avail %u cnt %d.\n",
			port->server_name, osal_atomic_read(&port->users),
			len, avail, port->statistics.callback_fail_count);
		return -ENOBUFS;
	}

	if (0 <= g_enable_timestamp) {
		osal_time_get_real(&callback_end_time);
		rpmsg_info("[%s][rpmsg callback] [sta][%09lld.%09lld] [end][%09lld.%09lld]\n",
			port->server_name,
			callback_start_time.tv_sec, callback_start_time.tv_nsec,
			callback_end_time.tv_sec, callback_end_time.tv_nsec);
	}

	return 0;
}

static struct rpmsg_driver rpmsg_char_driver = {
	.drv.name = KBUILD_MODNAME,
#if defined(__linux__)
	.drv.owner = THIS_MODULE,
#endif
	.probe = rpmsg_char_probe,
	.callback = rpmsg_char_cb,
	.remove = rpmsg_char_remove,
};

static const struct of_device_id hobot_rpmsg_char_dt_ids[] = {
	{.compatible = "hobot,rpmsg-char",},
	{/* sentinel */}
};

static int32_t dts_init(const struct platform_device *pdev, struct global_data *pgd)
{
	uint32_t nr_server = 0u;
	const char *str = NULL;
	int32_t ret = 0;
	uint32_t i = 0u;
	uint32_t table_size = 0u;

	ret = of_property_read_u32(pdev->dev.of_node, "nr-server",
	&nr_server);
	if (ret != 0) {
		dev_err(&pdev->dev, "get nr-server error\n");

		return ret;
	}
	pgd->nr_server = nr_server;
	dev_info(&pdev->dev, "nr_server = %d\n", pgd->nr_server);
	table_size = (nr_server + 1u) * (uint32_t)sizeof(struct rpmsg_device_id);
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	pgd->id_table = (struct rpmsg_device_id *)osal_kmalloc(
		(size_t)table_size, OSAL_KMALLOC_KERNEL);
	if (pgd->id_table == NULL) {
		dev_err(&pdev->dev, "kmalloc id_table error\n");

		return -EINVAL;
	}
	(void)memset((void *)pgd->id_table, 0, ((uint64_t)nr_server + 1U) * sizeof(struct rpmsg_device_id)); /* PRQA S 1891, 1840 */

	for (i = 0; i < nr_server; ++i) {
		ret = of_property_read_string_index(pdev->dev.of_node,
		"server-list-string", (int32_t)i, &str);
		if (ret < 0) {
			dev_err(&pdev->dev, "get server-list-string[%d] error\n", i);
			osal_kfree((void *)pgd->id_table);
			pgd->id_table = NULL;

			return ret;
		}

		if (strlen(str) >= (uint32_t)RPMSG_NAME_SIZE) { /* PRQA S 1842 */
			dev_err(&pdev->dev, "server-list-string[%d] too long\n", i);
			osal_kfree((void *)pgd->id_table);
			pgd->id_table = NULL;

			return -EINVAL;
		}
		dev_info(&pdev->dev, "server-list-string[%d] = %s\n", i, str);

		(void)strncpy(pgd->id_table[i].name, str, RPMSG_NAME_SIZE - 1);
		pgd->id_table[i].name[RPMSG_NAME_SIZE - 1] = '\0';
	}
	rpmsg_char_driver.id_table = pgd->id_table;

	return 0;
}

static void dts_deinit(struct global_data *pgd)
{
	osal_kfree((void *)pgd->id_table);
	pgd->id_table = NULL;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t rpmsg_chrdev_open(struct inode *inode, struct file *file) /* PRQA S 3673 */
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct rpmsg_char_port *port = container_of(inode->i_cdev, /* PRQA S 0662, 1021, 0497, 0306 */
	struct rpmsg_char_port, cdev); /* PRQA S 3430 */
	int32_t ret = 0;
	uint32_t size = 0u;

	file->private_data = (void *)port;
	down_read(&port->valid_rwsem);
	if (port->valid == 0) {
		rpmsg_warn("[%s] no ready device\n", port->server_name);
		up_read(&port->valid_rwsem);
		return -ENODEV;
	}

	osal_mutex_lock(&port->fifo_mutex);
	rpmsg_dbg("[%s] current users is %d\n", port->server_name, osal_atomic_read(&port->users));
	if (osal_atomic_inc_return(&port->users) == 1) {
		if (port->fifo_size.user_cfg_size > 0u) {
			size = port->fifo_size.user_cfg_size;
		} else {
			size = DEFAULT_FIFO_SIZE;
		}
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		if (osal_fifo_alloc(&port->rxfifo, size, OSAL_KMALLOC_KERNEL) < 0) {
			rpmsg_err("rx_fifo alloc failed, ret = %d\n", ret);
			osal_atomic_dec(&port->users);
			osal_mutex_unlock(&port->fifo_mutex);
			up_read(&port->valid_rwsem);
			return -ENOMEM;
		};
		port->fifo_size.cur_cfg_size = size;
		port->crc_check = 0;
	}
	osal_mutex_unlock(&port->fifo_mutex);
	up_read(&port->valid_rwsem);

	return 0;
}
#if defined __QNX__
int32_t rpmsg_chrdev_flush(struct file *file, fl_owner_t id);
#endif
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int32_t rpmsg_chrdev_release(struct inode *inode, struct file *file) /* PRQA S 3206, 3673 */
{
#if defined __QNX__
	// need flush callback for QNX
	rpmsg_chrdev_flush(file, 0);
#endif
	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int32_t rpmsg_chrdev_flush(struct file *file, fl_owner_t id)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);

	osal_mutex_lock(&port->fifo_mutex);
	rpmsg_dbg("[%s] current users is %d\n", port->server_name, osal_atomic_read(&port->users));
	//Avoid the scenario where the user count changes to a negative number
	if (osal_atomic_read(&port->users) > 0) {
		if (osal_atomic_dec_return(&port->users) == 0) {
			//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
			osal_fifo_free(&port->rxfifo);
		}
	} else {
		rpmsg_warn("rpmsg user count [%d] is unexpected\n", osal_atomic_read(&port->users));
	}
	osal_mutex_unlock(&port->fifo_mutex);
	down_read(&port->valid_rwsem);

	if (port->valid == 0) {
		rpmsg_dbg("no ready device\n");
		up_read(&port->valid_rwsem);

		return -ENODEV;
	}

	up_read(&port->valid_rwsem);
#if defined __QNX__
	if (file->private_flags == 1) {
		// wake up to push reader return
		osal_wake_up(&port->readqueue);
		file->private_flags = 0;
		rpmsg_dbg("[%s] wakeup by file peer_pid[%d]\n", port->server_name, file->peer_pid);
	}
#endif

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint16_t const crc16_table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, /* PRQA S 2850 */
	0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440, /* PRQA S 2850 */
	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, /* PRQA S 2850 */
	0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, /* PRQA S 2850 */
	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, /* PRQA S 2850 */
	0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, /* PRQA S 2850 */
	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, /* PRQA S 2850 */
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, /* PRQA S 2850 */
	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240, /* PRQA S 2850 */
	0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, /* PRQA S 2850 */
	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, /* PRQA S 2850 */
	0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, /* PRQA S 2850 */
	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, /* PRQA S 2850 */
	0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40, /* PRQA S 2850 */
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, /* PRQA S 2850 */
	0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041, /* PRQA S 2850 */
	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, /* PRQA S 2850 */
	0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441, /* PRQA S 2850 */
	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, /* PRQA S 2850 */
	0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, /* PRQA S 2850 */
	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, /* PRQA S 2850 */
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, /* PRQA S 2850 */
	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640, /* PRQA S 2850 */
	0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, /* PRQA S 2850 */
	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, /* PRQA S 2850 */
	0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, /* PRQA S 2850 */
	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, /* PRQA S 2850 */
	0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, /* PRQA S 2850 */
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, /* PRQA S 2850 */
	0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41, /* PRQA S 2850 */
	0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, /* PRQA S 2850 */
	0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040  /* PRQA S 2850 */
};

static uint16_t crc16(const uint8_t *data, int32_t length)
{
	uint16_t result = 0;
	uint16_t tableno = 0;
	int32_t i = 0;

	for (i = 0; i < length; i++) {
		tableno = ((result & (uint16_t)CRC_AND_VAL) ^ (data[i] & (uint16_t)CRC_AND_VAL)); /* PRQA S 1861, 4542, 4434, 4543, 4532, 1851 */
		result = ((result >> (uint16_t)CRC_SHIFT_VAL) & (uint16_t)CRC_AND_VAL) ^ (uint16_t)crc16_table[tableno]; /* PRQA S 1861, 4542, 4434 */
	}

	return result;
}

static int32_t read_fifo_crc(struct rpmsg_char_port *port, int32_t actual_len,
				char __user *us_buf, char *knl_buf, bool us_flag)
{
	int32_t ret = 0;
	uint16_t crc_val_expect = 0;
	uint16_t crc_val_cal = 0;
	uint8_t data_buf[DEFAULT_BUFFER_SIZE];
	char *port_name = port->server_name;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	osal_fifo_t *rxfifo = &port->rxfifo;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = osal_fifo_out(rxfifo, (uint8_t *)&crc_val_expect, CRC_VAL_SIZE);
	if (ret != CRC_VAL_SIZE) {
		rpmsg_err("[%s]crc_val_expect kfifo_out failed, ret = %d\n", port_name, ret);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = osal_fifo_out(rxfifo, data_buf, actual_len);
	if (ret != actual_len) {
		rpmsg_err("[%s]data_buf kfifo_out failed, ret = %d\n", port_name, ret);
		return -EFAULT;
	}
	crc_val_cal = crc16(data_buf, actual_len);
	if (crc_val_cal != crc_val_expect) {
		rpmsg_err("[%s]crc error[%d_%d]\n", port_name, crc_val_cal, crc_val_expect);
		++port->statistics.crc_error_count;
		return -EBADMSG;
	}

	if (us_flag == true) {
		ret = (int32_t)copy_to_user((void __user *)us_buf, (const void *)data_buf, (unsigned long)actual_len);
		if (ret != 0) {
			rpmsg_err("[%s]copy_to_user error, ret = %d\n", port_name, ret);
			return -EFAULT;
		}
	} else {
		(void)memcpy((void *)knl_buf, (const void *)data_buf, (size_t)actual_len);
	}

	return actual_len;
}

static int32_t read_fifo_nocrc(struct rpmsg_char_port *port, int32_t actual_len,
				char __user *us_buf, char *knl_buf, bool us_flag)
{
	int32_t ret = 0;
	char *port_name = port->server_name;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	osal_fifo_t *rxfifo = &port->rxfifo;
	int32_t copied = 0;

	if (us_flag == true) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		ret = osal_fifo_copy_to_user(rxfifo, us_buf, actual_len, &copied);
		if (ret < 0 || copied != actual_len) {
			rpmsg_err("[%s]kfifo_to_user error, ret = %d, copied[%d] vs actual_len[%d]\n",
				port_name, ret, copied, actual_len);
			return -EFAULT;
		}
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = osal_fifo_out(rxfifo, knl_buf, actual_len);
		if (ret != actual_len) {
			rpmsg_err("[%s]knl buf kfifo_out failed, ret[%d] != actual_len[%d]\n",
				port_name, ret, actual_len);
			return -EFAULT;
		}
	}

	return actual_len;
}

static int32_t read_recv_buffer(struct rpmsg_char_port *port, size_t size, char __user *us_buf, char *knl_buf, bool us_flag)
{
	int32_t ret = 0;
	int32_t actual_len = 0;
	char *port_name = port->server_name;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	osal_fifo_t *rxfifo = &port->rxfifo;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = osal_fifo_out_peek(rxfifo, (uint8_t *)&actual_len, sizeof(actual_len));
	if (ret != (int32_t)sizeof(actual_len)) {
		rpmsg_err("[%s]rxfifo data fault, ret = %d\n", port_name, ret);
		return -ERESTART;
	}
	rpmsg_dbg("[%s]actual_len %d, size %d\n", port_name, actual_len, (int32_t)size);
	if (port->crc_check != 0)
		actual_len = actual_len - CRC_VAL_SIZE;

	if (actual_len > (int32_t)size) {
		rpmsg_err("[%s]message is too big[%d > %ld]\n", port_name, actual_len, size);
		return -EMSGSIZE;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_fifo_skip_n(rxfifo, sizeof(actual_len));

	if (port->crc_check != 0) {
		return read_fifo_crc(port, actual_len, us_buf, knl_buf, us_flag);
	} else {
		return read_fifo_nocrc(port, actual_len, us_buf, knl_buf, us_flag);
	}
}

#if defined(__QNX__)
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static ssize_t rpmsg_read_buffer(struct file *file, size_t size,
				char __user *us_buf, char *knl_buf, bool us_flag)
#else
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static ssize_t rpmsg_read_buffer(struct file *file, size_t size,
				char __user *us_buf, char *knl_buf, bool us_flag, int32_t timeout)
#endif
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);
	int32_t ret = 0;
	osal_time_t read_start_time, read_mid_time, read_end_time;
	char *port_name = port->server_name;
#if defined(__QNX__)
	osal_sem_t *valid_rwsem = &port->valid_rwsem;
#else
	struct rw_semaphore *valid_rwsem = &port->valid_rwsem;
#endif
	osal_mutex_t *fifo_mutex = &port->fifo_mutex;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	osal_fifo_t *rxfifo = &port->rxfifo;

	if (0 <= g_enable_timestamp) {
		osal_time_get_real(&read_start_time);
	}

	down_read(valid_rwsem);
	if (port->valid == 0) {
		rpmsg_err("no ready device\n");
		up_read(valid_rwsem);
		return -ENODEV;
	}

	osal_mutex_lock(fifo_mutex);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (osal_fifo_is_empty(rxfifo)) {
		if ((file->f_flags & (uint32_t)O_NONBLOCK) != 0U) { /* PRQA S 1841, 4542, 1843 */
			++port->statistics.recv_nonblock_fail_count;
			rpmsg_dbg("[%s]recv queue no mem\n", port_name);
			osal_mutex_unlock(fifo_mutex);
			up_read(valid_rwsem);
			return -ENOMEM;
		}
		osal_mutex_unlock(fifo_mutex);
		up_read(valid_rwsem);
#if defined(__QNX__)
		if (port->sleep_ms != 0) {
#else
		if (timeout != 0) {
#endif
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			ret = osal_wait_event_interruptible_timeout(port->readqueue, /* PRQA S ALL */
				((!osal_fifo_is_empty(rxfifo)) || (port->valid == 0)),
#if defined(__QNX__)
				port->sleep_ms); /* PRQA S 3432 */
#else
				timeout); /* PRQA S 3432 */
#endif
			if (ret == -ERESTARTSYS && port->valid == 0) {
				ret = 0;
			}
			down_read(valid_rwsem);
			osal_mutex_lock(fifo_mutex);
			if (ret == 0) {
				++port->statistics.recv_block_timeout_count;
				rpmsg_dbg("[%s]recv timeout valid:%d\n", port_name, port->valid);
				osal_mutex_unlock(fifo_mutex);
				up_read(valid_rwsem);
				return -ETIMEDOUT;
			}
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			ret = osal_wait_event_interruptible(port->readqueue, /* PRQA S ALL */
				((!osal_fifo_is_empty(rxfifo)) || (port->valid == 0)));
			if (ret == -ERESTARTSYS && port->valid == 0) {
				ret = 0;
			}
			down_read(valid_rwsem);
			osal_mutex_lock(fifo_mutex);
		}

		if (ret < 0) {
			// interrupted by signal
			rpmsg_warn("[%s]read interrupted by signal valid:%d\n", port_name, port->valid);
			osal_mutex_unlock(fifo_mutex);
			up_read(valid_rwsem);
			return -ERESTART;
		}
	}

	if (port->valid == 0) {
		rpmsg_warn("[%s]recv no ready device\n", port_name);
		osal_mutex_unlock(fifo_mutex);
		up_read(valid_rwsem);
		return -ENODEV;
	}

	if (0 <= g_enable_timestamp) {
		osal_time_get_real(&read_mid_time);
	}

	ret = read_recv_buffer(port, size, us_buf, knl_buf, us_flag);
	if (ret < 0) {
		rpmsg_err("[%s]read_recv_buffer failed, ret = %d\n", port_name, ret);
		osal_mutex_unlock(fifo_mutex);
		up_read(valid_rwsem);
		return ret;
	}

	osal_mutex_unlock(fifo_mutex);
	up_read(valid_rwsem);
	++port->statistics.recv_frame_count;
	if (0 <= g_enable_timestamp) {
		osal_time_get_real(&read_end_time);
		rpmsg_info("[%s][rpmsg read] [sta][%09lld.%09lld] [mid][%09lld.%09lld] [end][%09lld.%09lld]\n",
			port_name,
			read_start_time.tv_sec, read_start_time.tv_nsec,
			read_mid_time.tv_sec, read_mid_time.tv_nsec,
			read_end_time.tv_sec, read_end_time.tv_nsec);
	}

	return (ssize_t)ret;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_chrdev_read(struct file *file, char __user *buf, /* PRQA S 3673 */
				 size_t size, loff_t *ppos) /* PRQA S 3206 */
{
#if defined(__QNX__)
	ssize_t ret = 0;
	struct driver_context *drv_ctx = container_of(file, struct driver_context, cfile);
	struct qnx_cdev *cdev = drv_ctx->cdev;

	iofunc_attr_unlock(&cdev->iofunc_attr);
	ret = rpmsg_read_buffer(file, size, buf, NULL, true);
	iofunc_attr_lock(&cdev->iofunc_attr);

	return ret;
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);
	char *port_name = port->server_name;
	struct rpmsg_info_s param_info;
	int32_t to;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (copy_from_user(&param_info, (const uint8_t __user *)buf, size)) {
		rpmsg_err("[%s]copy_from_user failed\n", port_name);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	if (param_info.use_def_timeout == 0u) {
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
		to = param_info.timeout;
	} else {
		to = port->sleep_ms;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	ret = rpmsg_read_buffer(file, param_info.len, (char __user *)param_info.buf, NULL, true, to);
	if (ret >= 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (copy_to_user((void __user *)param_info.valid_size, &ret, sizeof(ret))) {
			rpmsg_err("[%s]copy_from_user valid_size failed\n", port_name);
			ret = -EFAULT;
		} else {
			ret = (int32_t)size;
		}
	}

	return ret;
#endif
}
#if defined(__QNX__)
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_chrdev_read_from_kernel(struct file *file, /* PRQA S 3673 */
					     char *buf, size_t size, loff_t *ppos) /* PRQA S 3206 */
#else
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_chrdev_read_from_kernel(struct file *file, /* PRQA S 3673 */
					     char *buf, size_t size,
					     int32_t timeout, uint32_t use_def_timeout) /* PRQA S 3206 */
#endif
{
#if defined(__QNX__)
	return rpmsg_read_buffer(file, size, NULL, buf, false);
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);
	int32_t to;

	if (use_def_timeout == 0u) {
		to = timeout;
	} else {
		to = port->sleep_ms;
	}

	return rpmsg_read_buffer(file, size, NULL, buf, false, to);
#endif
}

static int32_t check_param_for_write(struct rpmsg_char_port *port, size_t count)
{
	char *port_name = port->server_name;

	if (port->valid == 0) {
		rpmsg_err("[%s]send no ready device\n", port_name);
		return -ENODEV;
	}

	if (port->crc_check != 0) {
		if (((int32_t)count + CRC_VAL_SIZE) > DEFAULT_BUFFER_SIZE) {
			rpmsg_err("[%s]send size too length, count[%d] + crcsize[%d] out of range (%d, %d]\n",
				port_name, (int32_t)count, CRC_VAL_SIZE, CRC_VAL_SIZE, DEFAULT_BUFFER_SIZE);
			return -EMSGSIZE;
		}
	} else {
		if ((int32_t)count > DEFAULT_BUFFER_SIZE) {
			rpmsg_err("[%s]send size too length, count[%d] out of range (%d, %d]\n",
				port_name, (int32_t)count, 0, DEFAULT_BUFFER_SIZE);
			return -EMSGSIZE;
		}
	}

	return 0;
}

static int32_t get_crc_and_write_buf(struct rpmsg_char_port *port, size_t count,
					const char __user *us_buf, const char *knl_buf, bool us_flag)
{
	int32_t crc_check = port->crc_check;
	char *write_buffer = port->write_buffer;
	char *port_name = port->server_name;
	uint16_t crc_val = 0;
	int32_t ret = 0;

	if (crc_check != 0)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		write_buffer += DATA_OFFSET;
	if (us_flag == true) {
		ret = (int32_t)copy_from_user((void *)write_buffer, (const void __user *)us_buf, count);
		if (ret != 0) {
			rpmsg_err("[%s]copy_from_user error\n", port_name);
			return -EFAULT;
		}
	} else {
		(void)memcpy((void *)write_buffer, (const void *)knl_buf, count);
	}

	if (crc_check != 0) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		crc_val = crc16(write_buffer, (int32_t)count); /* PRQA S 0488 */
		(void)memcpy((void *)port->write_buffer, (const void *)&crc_val, CRC_VAL_SIZE);
	}

	return 0;
}

static inline int32_t trysend_noblock(struct rpmsg_char_port *port, size_t count)
{
	char *port_name = port->server_name;
	int32_t ret = 0;

	if (port->crc_check != 0)
		count += (size_t)CRC_VAL_SIZE;
	ret = rpmsg_trysend(port->rpdev->ept, (void *)port->write_buffer, (int32_t)count);
	if (ret < 0) {
		++port->statistics.send_nonblock_fail_count;
		if (ret == -EMSGSIZE) {
			rpmsg_err("[%s]send size too length\n", port_name);
			return ret;
		}
		rpmsg_err("[%s]send no mem\n", port_name);
		return -ENOMEM;
	}

	return ret;
}

#if defined(__QNX__)
static int32_t trysend_block(struct rpmsg_char_port *port, size_t count)
#else
static int32_t trysend_block(struct rpmsg_char_port *port, size_t count, int32_t timeout)
#endif
{
	char *port_name = port->server_name;
	int32_t sleep_count = 0;
	int32_t remaining_time = 0;
	int32_t ret = 0;

	for (;;) {
		if (port->crc_check != 0)
			count += (size_t)CRC_VAL_SIZE;
		ret = rpmsg_trysend(port->rpdev->ept, (void *)port->write_buffer, (int32_t)count);
		if (ret >= 0)
			return ret;
		if (ret == -EMSGSIZE) {
			rpmsg_err("[%s]send size too length, ret = %d\n", port_name, ret);
			return -EMSGSIZE;
		}
		up_read(&port->valid_rwsem);
#if defined(__QNX__)
		remaining_time = 0;
		osal_msleep(MS_PER_INTERVAL);
#else
		remaining_time = (int32_t)msleep_interruptible(MS_PER_INTERVAL);
#endif
		down_read(&port->valid_rwsem);
		if (port->valid == 0) {
			rpmsg_err("[%s]send no ready device\n", port_name);
			return -ENODEV;
		}

		if (remaining_time != 0) {
			// interrupted by signal
			rpmsg_err("[%s]write interrupted by signal\n", port_name);
			return -ERESTART;
		}

		sleep_count += MS_PER_INTERVAL;
#if defined(__QNX__)
		if ((port->sleep_ms != 0) && (sleep_count >= port->sleep_ms)) {
#else
		if ((timeout != 0) && (sleep_count >= timeout)) {
#endif
			++port->statistics.send_block_timeout_count;
			rpmsg_err("[%s]send timeout\n", port_name);
			return -ETIMEDOUT;
		}
	}
}

#if defined(__QNX__)
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_write_buffer(struct file *file, size_t count,
				const char __user *us_buf, const char *knl_buf, bool us_flag)
#else
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_write_buffer(struct file *file, size_t count,
				const char __user *us_buf, const char *knl_buf, bool us_flag, int32_t timeout)
#endif
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);
	int32_t ret = 0;
	char *port_name = port->server_name;
	osal_mutex_t *write_mutex = &port->write_mutex;
#if defined(__QNX__)
	osal_sem_t *valid_rwsem = &port->valid_rwsem;
#else
	struct rw_semaphore *valid_rwsem = &port->valid_rwsem;
#endif
	osal_time_t write_start_time, write_end_time;

	if (0 <= g_enable_timestamp) {
		osal_time_get_real(&write_start_time);
	}
#if defined(__QNX__)
	if (pthread_mutex_lock(&port->write_mutex) != 0) {
#else
	if (mutex_lock_interruptible(&port->write_mutex) != 0) {
#endif
		// interrupted by signal
		rpmsg_warn("[%s]mutex_lock_interruptible interrupted by signal\n", port_name);
		return -ERESTART;
	}
	down_read(valid_rwsem);
	ret = check_param_for_write(port, count);
	if (ret < 0) {
		rpmsg_err("[%s]check_param_for_write failed, ret = %d\n", port_name, ret);
		up_read(valid_rwsem);
		osal_mutex_unlock(write_mutex);
		return ret;
	}

	ret = get_crc_and_write_buf(port, count, us_buf, knl_buf, us_flag);
	if (ret < 0) {
		rpmsg_err("[%s]get_crc_and_write_buf failed, ret = %d\n", port_name, ret);
		up_read(valid_rwsem);
		osal_mutex_unlock(write_mutex);
		return ret;
	}

	if (file->f_flags & (uint32_t)O_NONBLOCK) {
		ret = trysend_noblock(port, count);
	} else {
#if defined(__QNX__)
		ret = trysend_block(port, count);
#else
		ret = trysend_block(port, count, timeout);
#endif
	}
	if (ret < 0) {
		rpmsg_err("[%s]trysend_noblock/block failed, ret = %d\n", port_name, ret);
		up_read(valid_rwsem);
		osal_mutex_unlock(write_mutex);
		return ret;
	}

	++port->statistics.send_frame_count;
	ret = (int32_t)count;
	up_read(valid_rwsem);
	osal_mutex_unlock(write_mutex);
	if (0 <= g_enable_timestamp) {
		osal_time_get_real(&write_end_time);
		rpmsg_info("[%s][rpmsg write] [sta][%09lld.%09lld] [end][%09lld.%09lld]\n",
			port_name,
			write_start_time.tv_sec, write_start_time.tv_nsec,
			write_end_time.tv_sec, write_end_time.tv_nsec);
	}

	return (ssize_t)ret;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_chrdev_write(struct file *file, const char __user *buf, /* PRQA S 3673 */
size_t count, loff_t *ppos) /* PRQA S 3206 */
{
#if defined(__QNX__)
	return rpmsg_write_buffer(file, count, buf, NULL, true);
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);
	char *port_name = port->server_name;
	struct rpmsg_info_s param_info;
	int32_t to;
	int32_t ret = 0;

	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	if (copy_from_user(&param_info, (const uint8_t __user *)buf, count)) {
		rpmsg_err("[%s]copy_from_user failed\n", port_name);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	if (param_info.use_def_timeout == 0u) {
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
		to = param_info.timeout;
	} else {
		to = port->sleep_ms;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	ret = rpmsg_write_buffer(file, param_info.len, (const char __user *)param_info.buf, NULL, true, to);
	return (ret < 0) ? (ssize_t)ret : (ssize_t)count;
#endif
}
#if defined(__QNX__)
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_chrdev_write_from_kernel(struct file *file, /* PRQA S 3673 */
const char *buf, size_t count, loff_t *ppos) /* PRQA S 3206 */
#else
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static ssize_t rpmsg_chrdev_write_from_kernel(struct file *file, /* PRQA S 3673 */
					      const char *buf, size_t count,
					      int32_t timeout, uint32_t use_def_timeout) /* PRQA S 3206 */
#endif
{
#if defined(__QNX__)
	return rpmsg_write_buffer(file, count, NULL, buf, false);
#else
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);
	int32_t to;

	if (use_def_timeout == 0u) {
		to = timeout;
	} else {
		to = port->sleep_ms;
	}

	return rpmsg_write_buffer(file, count, NULL, buf, false, to);
#endif
}

static int32_t ioctl_check_version(struct rpmsg_ver_check_info __user* pver)
{
	int32_t ret = 0;
	struct rpmsg_ver_check_info ver = {
		.major = RPMSG_VER_MAJOR,
		.minor = RPMSG_VER_MINOR,
	};

#if defined(__linux__)
	if (0 == access_ok(pver, sizeof(struct rpmsg_ver_check_info))) {
		rpmsg_err("pver is invalid\n");

		return -EINVAL;
	}
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = copy_to_user(pver, &ver, sizeof(struct rpmsg_ver_check_info));
	if (ret < 0) {
		rpmsg_err("copy_to_user failed, error: %d\n", ret);

		return -EFAULT;
	}

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static long rpmsg_chrdev_ioctl(struct file *file, unsigned int cmd, /* PRQA S 3673 */
			       unsigned long arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);
	int32_t ret = 0;

	down_read(&port->valid_rwsem);

	if (port->valid == 0) {
		rpmsg_err("ioctl no ready device\n");
		up_read(&port->valid_rwsem);

		return -ENODEV;
	}

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case RPMSG_IO_SET_TIMEOUT: /* PRQA S 0499, 1841, 4542, 4513, 4543 */
#if defined(__QNX__)
		port->sleep_ms = *((int32_t*)arg);
#else
		port->sleep_ms = (int32_t)arg;
#endif
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case RPMSG_IO_SET_CRC_CHECK: /* PRQA S 0499, 1841, 4542, 4513, 4543 */
		port->crc_check = 1;
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case RPMSG_IO_NR_VER_CHECK:
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		ret = ioctl_check_version((struct rpmsg_ver_check_info __user*)arg);
#if defined(__QNX__)
		if (ret == 0) {
			file->private_flags = 1;
		}
#endif
		break;
	default:
		dev_err(&(port->rpdev->dev), "invalid ioctl cmd\n");
		ret = -EINVAL;
		break;
	}

	up_read(&port->valid_rwsem);

	return ret;
}
#if defined(__QNX__)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t rpmsg_chrdev_unblock(struct inode *inode, struct file *file)
{
	struct rpmsg_char_port *port = (struct rpmsg_char_port *)(file->private_data);

	rpmsg_info("[%s] rpmsg unblock wakeup readqueue\n", port->server_name);
	osal_wake_up(&port->readqueue);
	rpmsg_info("[%s] rpmsg unblock exit\n", port->server_name);

	return 0;
}
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations rpmsg_chrdev_fops = {
	.owner = THIS_MODULE,
	.open = rpmsg_chrdev_open,
#if defined(__linux__)
	.flush = rpmsg_chrdev_flush,
#endif
	.release = rpmsg_chrdev_release,
	.read = rpmsg_chrdev_read,
	.write = rpmsg_chrdev_write,
	.unlocked_ioctl = rpmsg_chrdev_ioctl,
	.compat_ioctl = rpmsg_chrdev_ioctl,
#if defined(__QNX__)
	.unblock = rpmsg_chrdev_unblock,
#endif
};
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t create_chrport(struct global_data *pgd, int32_t index)
{
	struct rpmsg_char_port *port = NULL;
	dev_t devno = 0;
	int32_t ret = 0;
	struct device *cdevice = NULL;
	struct device *dev = &(pgd->pdev->dev);
	char *server_name = NULL;

	// allocate memory
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	port = (struct rpmsg_char_port *)osal_kzalloc(sizeof(*port), OSAL_KMALLOC_KERNEL);
	if (port == NULL) {
		dev_err(dev, "malloc %d rpmsg_char_port error\n", index);

		return -EINVAL;
	}
	server_name = port->server_name;
#if defined(__QNX__)
	(void)strncpy(server_name, pgd->id_table[index].name, RPMSG_NAME_SIZE);
#else
	(void)strncpy(server_name, pgd->id_table[index].name, RPMSG_NAME_SIZE - 1);
#endif
	server_name[RPMSG_NAME_SIZE - 1] = '\0';

	// create character device
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	devno = MKDEV((uint32_t)pgd->rpmsg_chrdev_major, (uint32_t)index); /* PRQA S 4543, 4533, 3469, 4434, 4532 */
#if defined(__QNX__)
	ret = qnx_drv_register_ops(&port->cdev, server_name, devno, &rpmsg_chrdev_fops);
#else
	cdev_init(&port->cdev, &rpmsg_chrdev_fops);
	port->cdev.owner = THIS_MODULE;
	ret = cdev_add(&port->cdev, devno, 1);
#endif
	if (ret < 0) {
		dev_err(dev, "cdev_add[%d] error\n", index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_cdev;
	}
	port->devno = devno;

#if defined(__QNX__)
	port->server_entry = proc_mkdir(server_name, NULL);
#else
	// create device node
	cdevice = device_create(pgd->rpmsg_chrdev_class, NULL, devno,
	NULL, server_name);
	if (IS_ERR((void *)cdevice)) {
		dev_err(dev, "device_create[/dev/%s] error\n", server_name);
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_cdevice;
	}

	// create /proc node
	port->server_entry = proc_mkdir(server_name, pgd->top_entry);
#endif
	if (port->server_entry == NULL) {
		dev_err(dev, "create server_entry error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_server_entry;
	}

	port->statistics_entry = proc_create_data("statistics", PROC_NODE_PERM,
		port->server_entry, &statistics_ops, (void *)port);
	if (port->statistics_entry == NULL) {
		dev_err(dev, "create statistics_entry error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_statistics;
	}

	/*creat fifo_size file*/
	port->fifo_size_entry = proc_create_data("fifo_size", PROC_NODE_PERM,
		port->server_entry, &fifo_size_ops, (void *)port);
	if (port->fifo_size_entry == NULL) {
		dev_err(dev, "create fifo_size_entry error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_fifo_size;
	}

	port->fifo_size.user_cfg_size = 0u;
	port->fifo_size.cur_cfg_size = DEFAULT_FIFO_SIZE;
	init_rwsem(&port->valid_rwsem);
	osal_mutex_init(&port->write_mutex);
	port->valid = 0;
	osal_atomic_set(&port->users, 0);
	port->sleep_ms = 0;
	osal_mutex_init(&port->fifo_mutex);
	osal_waitqueue_init(&port->readqueue);
	osal_list_head_init(&port->list);
	port->crc_check = 0;

	osal_mutex_lock(&pgd->chrdev_list_mutex);
	osal_list_add_tail(&port->list, &pgd->chrdev_list);
	osal_mutex_unlock(&pgd->chrdev_list_mutex);
#if defined(__QNX__)
	g_port[rpmsg_port_id++] = port;
#endif

	return 0;
#if defined(__QNX__)
err_fifo_size:
err_statistics:
err_server_entry:
//err_cdevice:
#else
err_fifo_size:
	remove_proc_entry("statistics", port->server_entry);
err_statistics:
	remove_proc_entry(server_name, pgd->top_entry);
err_server_entry:
	device_destroy(pgd->rpmsg_chrdev_class, devno);
err_cdevice:
	cdev_del(&port->cdev);
#endif
err_cdev:
	osal_kfree((void *)port);
	return ret;
}

static void destroy_chrport(struct rpmsg_char_port *port,
const struct global_data *pgd)
{
#if defined(__QNX__)
	int i = 0;

	for (i = 0; i < RPMSG_PORT_MAX; i++) {
		if (g_port[i] == port) {
			g_port[i] = NULL;
			break;
		}
	}
#else
	remove_proc_entry("fifo_size", port->server_entry);
	remove_proc_entry("statistics", port->server_entry);
	remove_proc_entry(port->server_name, pgd->top_entry);
	device_destroy(pgd->rpmsg_chrdev_class, port->devno);
	cdev_del(&port->cdev);
#endif
	osal_kfree((void *)port);
}

static int32_t rpmsg_char_init(struct global_data *pgd)
{
	int32_t ret = 0;
	uint32_t i = 0;
	struct rpmsg_char_port *port = NULL;
	struct rpmsg_char_port *n = NULL;
	dev_t devno = 0;
	struct device *dev = &(pgd->pdev->dev);
	osal_mutex_t *chrdev_list_mutex = &pgd->chrdev_list_mutex;

#if defined(__linux__)
	ret = alloc_chrdev_region(&devno, 0, pgd->nr_server, "rpmsg_chrdev");
	if (ret < 0) {
		dev_err(dev, "alloc_chrdev_region error\n");

		return ret;
	}
	pgd->devno_from = devno;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pgd->rpmsg_chrdev_major = MAJOR(devno); /* PRQA S 3469, 4446 */

	pgd->rpmsg_chrdev_class = class_create(THIS_MODULE, "rpmsg_chrdev"); /* PRQA S 3469, 1021 */
	if (IS_ERR((void *)pgd->rpmsg_chrdev_class)) {
		dev_err(dev, "class_create error\n");
		unregister_chrdev_region(devno, pgd->nr_server);

		return -EINVAL;
	}
#endif

	osal_list_head_init(&pgd->chrdev_list);
	osal_mutex_init(chrdev_list_mutex);

	for (i = 0; i < pgd->nr_server; ++i) {
		ret = create_chrport(pgd, (int32_t)i);
		if (ret < 0) {
			dev_err(dev, "create_chrport[%d] error\n", i);
			break;
		}
	}

	if (i < pgd->nr_server) {
		osal_mutex_lock(chrdev_list_mutex);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		osal_list_for_each_entry_safe(port, n, &pgd->chrdev_list, list) { /* PRQA S 1021, 0497, 3432, 1020, 3432, 0306, 3418 */
			osal_list_del(&port->list);
			destroy_chrport(port, pgd);
		}
		osal_mutex_unlock(chrdev_list_mutex);
		osal_mutex_destroy(chrdev_list_mutex);
#if defined(__linux__)
		unregister_chrdev_region(devno, pgd->nr_server);
#endif
		dev_err(dev, "server[%d] error\n", i);

		return -EINVAL;
	}

	return 0;
}

static void rpmsg_char_deinit(struct global_data *pgd)
{
	struct rpmsg_char_port *port = NULL;
	struct rpmsg_char_port *n = NULL;

	osal_mutex_lock(&pgd->chrdev_list_mutex);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(port, n, &pgd->chrdev_list, list) { /* PRQA S 1021, 0497, 3432, 1020, 3432, 0306, 3418 */
		osal_list_del(&port->list);
		destroy_chrport(port, pgd);
	}
	osal_mutex_unlock(&pgd->chrdev_list_mutex);
	osal_mutex_destroy(&pgd->chrdev_list_mutex);
#if defined(__linux__)
	class_destroy(pgd->rpmsg_chrdev_class);
	unregister_chrdev_region(pgd->devno_from, pgd->nr_server);
#endif
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_rpmsg_char_probe(struct platform_device *pdev)
{
	int32_t ret = 0;

	ret = dts_init(pdev, &gd);
	if (ret < 0) {
		dev_err(&pdev->dev, "dts_init error\n");

		return ret;
	}

	ret = proc_top_dir_init(pdev, &gd);
	if (ret < 0) {
		dev_err(&pdev->dev, "proc_top_dir_init error\n");
		dts_deinit(&gd);

		return ret;
	}

	ret = rpmsg_char_init(&gd);
	if (ret < 0) {
		dev_err(&pdev->dev, "rpmsg_char_init error\n");
		proc_top_dir_deinit();
		dts_deinit(&gd);

		return ret;
	}

	ret = register_rpmsg_driver(&rpmsg_char_driver); /* PRQA S 3469 */
	if (ret < 0) {
		dev_err(&pdev->dev, "register_rpmsg_driver error\n");
		rpmsg_char_deinit(&gd);
		proc_top_dir_deinit();
		dts_deinit(&gd);

		return ret;
	}

	gd.pdev = pdev;

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct platform_driver hobot_rpmsg_char_driver = {
	.driver = {
		.owner = THIS_MODULE,
		.name = "hobot-rpmsg-char",
		.of_match_table = hobot_rpmsg_char_dt_ids,
	},
	.probe = hobot_rpmsg_char_probe,
};

#if defined(__QNX__)
int32_t hobot_rpmsg_char_probe_wrap(struct platform_device *pdev)
{
	pdev->dev.driver = &hobot_rpmsg_char_driver.driver;
	return hobot_rpmsg_char_probe(pdev);
}
#else
static int32_t __init hobot_rpmsg_char_init(void)
{
	int32_t ret = 0;

	ret = platform_driver_register(&hobot_rpmsg_char_driver); /* PRQA S 3469 */
	if (ret != 0)
		(void)rpmsg_err("[hobot_rpmsg_char]platform_driver_register error\n"); /* PRQA S 1035, 1036 */

	return ret;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_rpmsg_connect_server(const char *server_name, int32_t flags, int32_t timeout,
				struct rpmsg_handle **handle)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t block = flags & RPMSG_F_BLOCK; /* PRQA S 3673, 4532, 4543, 4542 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t crc_check = flags & RPMSG_F_CRC_CHECK; /* PRQA S 3673, 4532, 4543, 4542 */
	uint32_t open_flags = 0;
	struct rpmsg_handle *phandle_local = NULL;
	char device_name[DEVICE_NAME_LEN_MAX] = {0};
	struct file *fp = NULL;
	int32_t errnum = 0;
	struct rpmsg_char_port *port = NULL;

	// parameter check
	if ((server_name == NULL) || (handle == NULL)) {
		(void)rpmsg_err("[hobot_rpmsg_char]invalid pointer\n"); /* PRQA S 1035, 1036 */
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if ((int32_t)strlen(server_name) >= RPMSG_NAME_SIZE) {
		(void)rpmsg_err("[hobot_rpmsg_char]server_name is too long\n"); /* PRQA S 1035, 1036 */
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if ((block != 0) && (timeout < 0)) {
		(void)rpmsg_err("[hobot_rpmsg_char]block with negative timeout\n"); /* PRQA S 1035, 1036 */
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	// malloc rpmsg handle
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	phandle_local = (struct rpmsg_handle *)osal_kzalloc(sizeof(struct rpmsg_handle), OSAL_KMALLOC_KERNEL);
	if (phandle_local == NULL) {
		(void)rpmsg_err("[hobot_rpmsg_char]malloc rpmsg handle fail\n"); /* PRQA S 1035, 1036 */
		ret = RPMSG_ERR_OUT_OF_RES;

		return ret;
	}
	(void)strncpy(phandle_local->server_name, server_name, RPMSG_NAME_SIZE - 1);
	phandle_local->server_name[RPMSG_NAME_SIZE - 1] = '\0';

	// open device
	(void)strncpy(device_name, DEVICE_NAME_PREFIX, strlen(DEVICE_NAME_PREFIX) + 1u);
	device_name[DEVICE_NAME_LEN_MAX - 1] = '\0';
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)strncat(device_name, phandle_local->server_name,
	(int64_t)DEVICE_NAME_LEN_MAX - (int64_t)strlen(device_name) - (int64_t)1); /* PRQA S 4434 */
	device_name[DEVICE_NAME_LEN_MAX - 1] = '\0';
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	open_flags = O_RDWR;
	if (block == 0)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		open_flags |= (uint32_t)O_NONBLOCK; /* PRQA S 4532, 4542 */
#if defined(__QNX__)
	fp = osal_kmalloc(sizeof(*fp), OSAL_KMALLOC_KERNEL);
	if (!fp) {
		osal_pr_err("malloc file error!\n");
		osal_kfree((void *)phandle_local);
		return -ENOMEM;
	}
	memset(fp, 0, sizeof(*fp));

	port = rpmsg_port_by_name((char *)(device_name + strlen(DEVICE_NAME_PREFIX)));
	if (!port) {
		osal_pr_err("rpmsg_port_by_name error: %s\n", device_name);
		osal_kfree((void *)fp);
		osal_kfree((void *)phandle_local);
		return -EINVAL;
	}

	rpmsg_chrdev_open(&port->cdev.inode, fp);
	fp->private_data = port;
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	fp = filp_open(device_name, open_flags, OPEN_FILE_PERM);
	if (IS_ERR((void *)fp)) {
		errnum = (int32_t)PTR_ERR((void *)fp);
		switch (errnum) {
		case -ENODEV:
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case -ENOENT:
		ret = RPMSG_ERR_INVALID_SERVER;
			break;
		default:
			ret = -RPMSG_ERR_NR;
			break;
		}
		osal_kfree((void *)phandle_local);

		return ret;
	}
#endif

	// set timeout
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	port = (struct rpmsg_char_port *)(fp->private_data);
	if ((block != 0) && (timeout >= 0))
		port->sleep_ms = timeout;
	phandle_local->fp = fp;

	// set crc check
	if (crc_check != 0)
		port->crc_check = 1;

	phandle_local->magic = SERVER_MASK;
	*handle = phandle_local;
#if defined(__QNX__)
	fp->private_flags = 1;
#endif

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
EXPORT_SYMBOL(hb_rpmsg_connect_server); /* PRQA S 3449, 0305, 3451, 1020 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_rpmsg_disconnect_server(struct rpmsg_handle *handle)
{
	int32_t ret = 0;
	struct rpmsg_char_port *port = NULL;

	// parameter check
	if (handle == NULL) {
		(void)rpmsg_err("[hobot_rpmsg_char]invalid pointer\n"); /* PRQA S 1035, 1036 */
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

	if (handle->fp == NULL) {
		(void)rpmsg_err("[hobot_rpmsg_char]handle->fp is NULL, maybe no connect\n");
		return RPMSG_ERR_INVALID_SERVER;
	}

	if (handle->magic != SERVER_MASK) {
		(void)rpmsg_err("[hobot_rpmsg_char]handle->magic[%x] != SERVER_MASK[%x], maybe no connect\n",
				handle->magic, SERVER_MASK);
		return RPMSG_ERR_INVALID_SERVER;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	port = (struct rpmsg_char_port *)(handle->fp->private_data);
	if (port == NULL) {
		(void)rpmsg_err("[hobot_rpmsg_char]invalid port\n"); /* PRQA S 1035, 1036 */
		ret = RPMSG_ERR_INVALID_ARG;

		return ret;
	}

#if defined(__QNX__)
	if (handle->fp) {
		// need flush callback for QNX
		rpmsg_chrdev_flush(handle->fp, 0);
		osal_kfree(handle->fp);
	}
#else
	// close device
	ret = filp_close(handle->fp, NULL);
	if (ret < 0) {
		switch(ret) {
		case -ENODEV:
			(void)rpmsg_err("[hobot_rpmsg_char]%s server not start\n", handle->server_name);
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case -ENOENT:
			(void)rpmsg_err("[hobot_rpmsg_char]%s server not support\n", handle->server_name); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		default:
			(void)rpmsg_err("[hobot_rpmsg_char]unclassed error[%d]\n", ret); /* PRQA S 1035, 1036 */
			ret = -RPMSG_ERR_NR;
			break;
		}
	}
#endif
	handle->fp = NULL;
	handle->magic = 0u;
	osal_kfree((void *)handle);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_rpmsg_disconnect_server); /* PRQA S 3449, 0305, 3451, 1020 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hb_rpmsg_send(const struct rpmsg_handle *handle, const char *buf, int32_t len)
{
	int32_t ret = 0;
#if defined(__QNX__)
	loff_t offset = 0;
#endif

	// parameter check
	if ((handle == NULL) || (handle->fp == NULL) || (handle->magic != SERVER_MASK) ||
		(buf == NULL) || (len <= 0)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(void)rpmsg_err("[hobot_rpmsg_char]invalid param:"
				"handle[0x%llx] handle->fp[0x%llx] handle->magic[0x%x] buf[0x%llx] len[%d]\n",
				(uint64_t)handle,
				(handle == NULL) ? 0llu : (uint64_t)(handle->fp),
				(handle == NULL) ? 0u : handle->magic,
				(uint64_t)buf,
				len);
		return RPMSG_ERR_INVALID_ARG;
	}

	// send frame
#if defined(__QNX__)
	ret = (int32_t)rpmsg_chrdev_write_from_kernel(handle->fp, buf, (size_t)len, &offset);
#else
	ret = (int32_t)rpmsg_chrdev_write_from_kernel(handle->fp, buf, (size_t)len, 0, 1u);
#endif
	if (ret < 0) {
		switch (ret) {
		case -EMSGSIZE:
			(void)rpmsg_err("[hobot_rpmsg_char]message is too big\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_SEND_BUF_OVERSIZE;
			break;
		case -EFAULT:
			(void)rpmsg_err("[hobot_rpmsg_char]transfer data error\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_KER_USR_TRANS;
			break;
		case -ENOMEM:
			(void)rpmsg_err("[hobot_rpmsg_char]no tx buffer\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_NO_MEM;
			break;
		case -ETIMEDOUT:
			(void)rpmsg_err("[hobot_rpmsg_char]send timeout\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_TIMEOUT;
			break;
		case -ERESTART:
			(void)rpmsg_info("[hobot_rpmsg_char]stop by signal\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_SIGNAL_STOP;
			break;
		case -ENODEV:
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case -ENOENT:
			(void)rpmsg_err("[hobot_rpmsg_char]%s server not support\n", handle->server_name); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		default:
			(void)rpmsg_err("[hobot_rpmsg_char]unclassed error[%d]\n", ret); /* PRQA S 1035, 1036 */
			ret = -RPMSG_ERR_NR;
			break;
		}
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_rpmsg_send); /* PRQA S 3449, 0305, 3451, 1020 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hb_rpmsg_send_timeout(const struct rpmsg_handle *handle, const char *buf, int32_t len, int32_t timeout)
{
	int32_t ret = 0;
#if defined(__QNX__)
	loff_t offset = 0;
	struct rpmsg_char_port *port;
#endif

	// parameter check
	if ((handle == NULL) || (handle->fp == NULL) || (handle->magic != SERVER_MASK) ||
		(buf == NULL) || (len <= 0) || (timeout < 0)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(void)rpmsg_err("[hobot_rpmsg_char]invalid param:"
				"handle[0x%llx] handle->fp[0x%llx] handle->magic[0x%x] buf[0x%llx] len[%d] timeout[%d]\n",
				(uint64_t)handle,
				(handle == NULL) ? 0llu : (uint64_t)(handle->fp),
				(handle == NULL) ? 0u : handle->magic,
				(uint64_t)buf,
				len,
				timeout);
		return RPMSG_ERR_INVALID_ARG;
	}

#if defined(__QNX__)
	//set timeout
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	port = (struct rpmsg_char_port *)(handle->fp->private_data);
	port->sleep_ms = timeout;

	// send frame
	ret = (int32_t)rpmsg_chrdev_write_from_kernel(handle->fp, buf, (size_t)len, &offset);
#else
	// send frame
	ret = (int32_t)rpmsg_chrdev_write_from_kernel(handle->fp, buf, (size_t)len, timeout, 0u);
#endif
	if (ret < 0) {
		switch (ret) {
		case -EMSGSIZE:
			(void)rpmsg_err("[hobot_rpmsg_char]message is too big\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_SEND_BUF_OVERSIZE;
			break;
		case -EFAULT:
			(void)rpmsg_err("[hobot_rpmsg_char]transfer data error\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_KER_USR_TRANS;
			break;
		case -ENOMEM:
			(void)rpmsg_err("[hobot_rpmsg_char]no tx buffer\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_NO_MEM;
			break;
		case -ETIMEDOUT:
			(void)rpmsg_err("[hobot_rpmsg_char]send timeout\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_TIMEOUT;
			break;
		case -ERESTART:
			(void)rpmsg_info("[hobot_rpmsg_char]stop by signal\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_SIGNAL_STOP;
			break;
		case -ENODEV:
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case -ENOENT:
			(void)rpmsg_err("[hobot_rpmsg_char]%s server not support\n", handle->server_name); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		default:
			(void)rpmsg_err("[hobot_rpmsg_char]unclassed error[%d]\n", ret); /* PRQA S 1035, 1036 */
			ret = -RPMSG_ERR_NR;
			break;
		}
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_rpmsg_send_timeout); /* PRQA S 3449, 0305, 3451, 1020 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int32_t hb_rpmsg_recv_timeout(const struct rpmsg_handle *handle, char *buf, int32_t len, int32_t timeout)
{
	int32_t ret = 0;
#if defined(__QNX__)
	loff_t offset = 0;
	struct rpmsg_char_port *port;
#endif

	// parameter check
	if ((handle == NULL) || (handle->fp == NULL) || (handle->magic != SERVER_MASK) ||
		(buf == NULL) || (len <= 0) || (timeout < 0)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(void)rpmsg_err("[hobot_rpmsg_char]invalid param:"
				"handle[0x%llx] handle->fp[0x%llx] handle->magic[0x%x] buf[0x%llx] len[%d] timeout[%d]\n",
				(uint64_t)handle,
				(handle == NULL) ? 0llu : (uint64_t)(handle->fp),
				(handle == NULL) ? 0u : handle->magic,
				(uint64_t)buf,
				len,
				timeout);
		return RPMSG_ERR_INVALID_ARG;
	}

#if defined(__QNX__)
	//set timeout
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	port = (struct rpmsg_char_port *)(handle->fp->private_data);
	port->sleep_ms = timeout;

	// receive frame
	ret = (int32_t)rpmsg_chrdev_read_from_kernel(handle->fp, buf, (size_t)len, &offset);
#else
	// receive frame
	ret = (int32_t)rpmsg_chrdev_read_from_kernel(handle->fp, buf, (size_t)len, timeout, 0u);
#endif
	if (ret < 0) {
		switch (ret) {
		case -ENOMEM:
			(void)rpmsg_err("[hobot_rpmsg_char]no message\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_NO_MEM;
			break;
		case -ETIMEDOUT:
			rpmsg_dbg("[hobot_rpmsg_char]recv timeout\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_TIMEOUT;
			break;
		case -ERESTART:
			(void)rpmsg_info("[hobot_rpmsg_char]stop by signal\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_SIGNAL_STOP;
			break;
		case -EMSGSIZE:
			(void)rpmsg_err("[hobot_rpmsg_char]message is too big\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_RECV_BUF_OVERFLOW;
			break;
		case -EFAULT:
			(void)rpmsg_err("[hobot_rpmsg_char]transfer data error\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_KER_USR_TRANS;
			break;
		case -ENODEV:
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case -ENOENT:
			(void)rpmsg_err("[hobot_rpmsg_char]%s server not support\n", handle->server_name); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		case -EBADMSG:
			(void)rpmsg_err("[hobot_rpmsg_char]crc check error\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_CRC_CHECK;
			break;
		default:
			(void)rpmsg_err("[hobot_rpmsg_char]unclassed error[%d]\n", ret); /* PRQA S 1035, 1036 */
			ret = -RPMSG_ERR_NR;
			break;
		}
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_rpmsg_recv_timeout); /* PRQA S 3449, 0305, 3451, 1020 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hb_rpmsg_recv(const struct rpmsg_handle *handle, char *buf, int32_t len)
{
	int32_t ret = 0;
#if defined(__QNX__)
	loff_t offset = 0;
#endif

	// parameter check
	if ((handle == NULL) || (handle->fp == NULL) || (handle->magic != SERVER_MASK) ||
		(buf == NULL) || (len <= 0)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(void)rpmsg_err("[hobot_rpmsg_char]invalid param:"
				"handle[0x%llx] handle->fp[0x%llx] handle->magic[0x%x] buf[0x%llx] len[%d]\n",
				(uint64_t)handle,
				(handle == NULL) ? 0llu : (uint64_t)(handle->fp),
				(handle == NULL) ? 0u : handle->magic,
				(uint64_t)buf,
				len);
		return RPMSG_ERR_INVALID_ARG;
	}

	// receive frame
#if defined(__QNX__)
	ret = (int32_t)rpmsg_chrdev_read_from_kernel(handle->fp, buf, (size_t)len, &offset);
#else
	ret = (int32_t)rpmsg_chrdev_read_from_kernel(handle->fp, buf, (size_t)len, 0, 1u);
#endif
	if (ret < 0) {
		switch (ret) {
		case -ENOMEM:
			(void)rpmsg_err("[hobot_rpmsg_char]no message\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_NO_MEM;
			break;
		case -ETIMEDOUT:
			(void)rpmsg_err("[hobot_rpmsg_char]recv timeout\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_TIMEOUT;
			break;
		case -ERESTART:
			(void)rpmsg_info("[hobot_rpmsg_char]stop by signal\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_SIGNAL_STOP;
			break;
		case -EMSGSIZE:
			(void)rpmsg_err("[hobot_rpmsg_char]message is too big\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_RECV_BUF_OVERFLOW;
			break;
		case -EFAULT:
			(void)rpmsg_err("[hobot_rpmsg_char]transfer data error\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_KER_USR_TRANS;
			break;
		case -ENODEV:
			ret = RPMSG_ERR_NOT_START_SERVER;
			break;
		case -ENOENT:
			(void)rpmsg_err("[hobot_rpmsg_char]%s server not support\n", handle->server_name); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_INVALID_SERVER;
			break;
		case -EBADMSG:
			(void)rpmsg_err("[hobot_rpmsg_char]crc check error\n"); /* PRQA S 1035, 1036 */
			ret = RPMSG_ERR_CRC_CHECK;
			break;
		default:
			(void)rpmsg_err("[hobot_rpmsg_char]unclassed error[%d]\n", ret); /* PRQA S 1035, 1036 */
			ret = -RPMSG_ERR_NR;
			break;
		}
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_rpmsg_recv); /* PRQA S 3449, 0305, 3451, 1020 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
const char *hb_rpmsg_error_message(int32_t error_code)
{
	int32_t error_code_val = -error_code;

	if ((error_code_val < 1) || (error_code_val > RPMSG_ERR_NR)) {
		rpmsg_err("[hobot_rpmsg_char] error_code_val [%d] out of range [%d, %d]\n", error_code, -RPMSG_ERR_NR, -1);
		return INVALID_ERROR_CODE;
	}

	if (error_code_val == RPMSG_ERR_NR) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
		rpmsg_dbg("[hobot_rpmsg_char] error_code_val [%d] equel to RPMSG_ERR_NR[%d]\n", error_code, -RPMSG_ERR_NR);
		return UNCLASSED_ERROR_CODE;
	}

	return message[error_code_val].error_message; /* PRQA S 0757 */
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_rpmsg_error_message); /* PRQA S 3449, 0305, 3451, 1020 */
#if defined(__linux__)
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
subsys_initcall(hobot_rpmsg_char_init); /* PRQA S 0605 */

MODULE_DESCRIPTION("Hobot virtio remote processor messaging character device driver"); /* PRQA S 0633, 3213 */
MODULE_LICENSE("GPL v2"); /* PRQA S 0633, 3213 */
MODULE_VERSION("1.2.0");
MODULE_AUTHOR("Horizon Robotics, Inc"); /* PRQA S 0633, 3213 */
#endif
