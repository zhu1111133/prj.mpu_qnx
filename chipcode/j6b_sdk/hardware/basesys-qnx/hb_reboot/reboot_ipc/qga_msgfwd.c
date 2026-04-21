/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: qga_msgfwd.c
 * @NO{S15E05C01}
 * @ASIL{B}
 */
#define KBUILD_MODNAME "qga"
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#ifdef __KERNEL__
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/kthread.h>
#include <linux/socket.h>
#include <linux/net.h>
#include <linux/kfifo.h>
#include <net/inet_sock.h>
#include <net/net_namespace.h>
#include <net/sock.h>
#include <linux/platform_device.h>
#include <linux/of_platform.h>
#else
#include <osal.h>
#include <cJSON.h>
#include <spawn.h>
#endif

#include "hb_ipc_interface.h"

#define QGA_MSGFWD_THREAD_NAME "qga_msgfwd"
#define QGA_DEFAULT_SOCKPATH "/var/lib/qga"
#define QGA_MSGFWD_BUF_SIZE (16U)
#define QGA_MSG_ARR_SIZE (16U)
#define QGA_MSG_MAX_SIZE (128U)

#define READ_OFPROP_U16(_dev, _name, _dst)                                 \
		ret = of_property_read_u16((_dev)->of_node, _name, _dst);    \
		if (ret != 0) {                                              \
			dev_err(dev, "%s: failed to get " _name " %d\n", \
				__func__, ret);                         \
			return ret;                                     \
		}

#define READ_OFPROP_U32(_dev, _name, _dst)                                 \
		ret = of_property_read_u32((_dev)->of_node, _name, _dst);    \
		if (ret != 0) {                                              \
			dev_err(dev, "%s: failed to get " _name " %d\n", \
				__func__, ret);                         \
			return ret;                                     \
		}

#define READ_OFPROP_U64(_dev, _name, _dst)                                 \
		ret = of_property_read_u64((_dev)->of_node, _name, _dst);    \
		if (ret != 0) {                                              \
			dev_err(dev, "%s: failed to get " _name " %d\n", \
				__func__, ret);                         \
			return ret;                                     \
		}

#ifdef __KERNEL__
static char qga_sockpath[14] = QGA_DEFAULT_SOCKPATH;
module_param_string(qga_sockpath, qga_sockpath, (uint32_t)sizeof(qga_sockpath), 0444);
#endif

static bool qga_switch = false;

struct qga_msgfwd_msgfifo {
	size_t len;
	char msg[QGA_MSG_MAX_SIZE];
};


struct qga_msgfwd_info {
	int8_t is_connected;
	uint32_t switch_ctl;
	uint32_t instance;
	struct ipc_instance_cfg *ipc_cfg;
#ifdef __KERNEL__
	struct task_struct *thread;
#else
	osal_thread_t thread;
#endif
	struct device *dev;
	osal_fifo_t msg_fifo;
	// DECLARE_KFIFO(msg_fifo, typeof(struct qga_msgfwd_msgfifo), QGA_MSGFWD_BUF_SIZE);
	osal_spinlock_t lock;
};

static void data_chan_rx_cb(uint8_t *userdata, int32_t instance,
			    int32_t chan_id, uint8_t *buf, uint64_t size);

/**
 * @NO{S15E05C01}
 * @ASIL{B}
 * @brief: Forward msg to qga socket
 *
 * @param[in] *buf: Pointer of target msg
 * @param[in] size: Size of target
 * @retval 0: Success
 * @retval negative : Failed with errno
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t qga_msgfwd(struct qga_msgfwd_info *qm_info, void *buf,
			  size_t size)
{
	unsigned long flags;
	struct qga_msgfwd_msgfifo msgfifo;

	if (buf == NULL || size == 0U) {
		return -EINVAL;
	}
	if (size > QGA_MSG_MAX_SIZE){
		dev_warn(qm_info->dev,"command size is longer than msg max size");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS]
	memcpy(msgfifo.msg, buf, size);
	msgfifo.len = size;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (size < QGA_MSG_MAX_SIZE)
		msgfifo.msg[size] = '\0';
	else
		msgfifo.msg[QGA_MSG_MAX_SIZE-1U] = '\0';

	dev_dbg(qm_info->dev, "qga msg: %ld %s\n", msgfifo.len, (char *)msgfifo.msg);

	osal_spin_lock_irqsave(&qm_info->lock, &flags);
	if (osal_fifo_avail(&qm_info->msg_fifo) > 0U) {
		osal_fifo_in(&qm_info->msg_fifo, &msgfifo, (uint32_t)sizeof(msgfifo));
	}else{
		osal_pr_err("msg fifo is full, dropping msg\n");
	}
	osal_spin_unlock_irqrestore(&qm_info->lock, &flags);


	return 0;
}

/**
 * @NO{S15E05C01}
 * @ASIL{B}
 * @brief: Callback function of ipc msg rec
 *
 * @param[in] *userdata: User data of this callback channel
 * @param[in] instance: Ipc Instance id
 * @param[in] chan_id: Ipc channel id
 * @param[in] *buf: Message buf of this callback
 * @param[in] size: Message size
 * @retval 0: Success
 * @retval negative : Failed with errno
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void data_chan_rx_cb(uint8_t *userdata, int32_t instance,
			    int32_t chan_id, uint8_t *buf, uint64_t size)
{
	int32_t ret;
	struct qga_msgfwd_info *qm_info = (struct qga_msgfwd_info *)userdata;

	ret = qga_msgfwd(qm_info, buf, size);
	if (ret < 0) {
		dev_info(qm_info->dev,"send msg to qga invalid:%d\n", ret);
	}
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	if (ret != 0) {
		dev_info(qm_info->dev,"release buf invalid:%d\n", ret);
	}

	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t qga_msgfwd_ipc_chan_init(struct device *dev, struct ipc_instance_info *custom_cfg)
{
	int32_t ret;
	struct ipc_channel_info *chans;
	struct ipc_pool_info *pools;

	custom_cfg->num_chans = 1;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	custom_cfg->chans = osal_kzalloc(sizeof(struct ipc_channel_info), OSAL_KMALLOC_ATOMIC);
	if (custom_cfg->chans == NULL) {
		dev_info(dev,"%s kzalloc ipc_cfg chans failed\n", __func__);
		return -ENOMEM;
	}
	chans = custom_cfg->chans;
	chans->recv_callback = data_chan_rx_cb;
	chans->num_pools = 1;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	chans->pools =
		osal_kzalloc(sizeof(struct ipc_pool_info), OSAL_KMALLOC_KERNEL);
	if (chans->pools == NULL) {
		dev_info(dev,"%s kzalloc ipc_cfg chans pools failed\n", __func__);
		return -ENOMEM;
	}
	pools = chans->pools;
	READ_OFPROP_U16(dev, "num_bufs",
			&pools->num_bufs);
	READ_OFPROP_U32(dev, "buf_size",
			&pools->buf_size);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t qga_msgfwd_ipc_customcfg_data_init(struct device *dev, struct ipc_instance_info *custom_cfg)
{
	int32_t ret;

	READ_OFPROP_U64(dev, "data_local_addr",
			&custom_cfg->data_local_addr);
	READ_OFPROP_U64(dev, "data_remote_addr",
			&custom_cfg->data_remote_addr);
	READ_OFPROP_U32(dev, "data_size", &custom_cfg->data_size);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t qga_msgfwd_ipc_customcfg_ctrl_init(struct device *dev, struct ipc_instance_info *custom_cfg)
{
	int32_t ret;

	READ_OFPROP_U64(dev, "ctrl_local_addr",
			&custom_cfg->ctrl_local_addr);
	READ_OFPROP_U64(dev, "ctrl_remote_addr",
			&custom_cfg->ctrl_remote_addr);
	READ_OFPROP_U32(dev, "ctrl_size", &custom_cfg->ctrl_size);

	return 0;
}

static int32_t qga_msgfwd_ipc_customcfg_init(struct device *dev, struct ipc_instance_cfg *ipc_cfg)
{
	int32_t ret;
	struct ipc_instance_info *custom_cfg = &ipc_cfg->custom_cfg;

	ret = qga_msgfwd_ipc_customcfg_data_init(dev, custom_cfg);
	if (ret != 0)
		return ret;

	ret = qga_msgfwd_ipc_customcfg_ctrl_init(dev, custom_cfg);
	if (ret != 0)
		return ret;

	return qga_msgfwd_ipc_chan_init(dev, custom_cfg);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01s
static int32_t qga_msgfwd_ipc_inscfg_init(struct device *dev, struct ipc_instance_cfg *ipc_cfg)
{
	int32_t ret;

	READ_OFPROP_U32(dev, "mbox_chan_idx", (uint32_t *)&ipc_cfg->mbox_chan_idx);
	READ_OFPROP_U32(dev, "timeout", (uint32_t *)&ipc_cfg->timeout);
	READ_OFPROP_U32(dev, "trans_flags", (uint32_t *)&ipc_cfg->trans_flags);

	return qga_msgfwd_ipc_customcfg_init(dev, ipc_cfg);
}

/**
 * @NO{S15E05C01}
 * @ASIL{B}
 * @brief: Init ipc cfg info from device node
 *
 * @param[in] *dev: Pointer of device
 * @retval 0: Success
 * @retval negative : Failed with errno
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t qga_msgfwd_ipccfg_init(struct device *dev)
{
	int32_t ret;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct qga_msgfwd_info *qm_info =
		(struct qga_msgfwd_info *)dev_get_drvdata(dev);
	struct ipc_instance_cfg *ipc_cfg;

	READ_OFPROP_U32(dev, "instance", &qm_info->instance);

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ipc_cfg = osal_kzalloc(sizeof(struct ipc_instance_cfg), OSAL_KMALLOC_KERNEL);
	if (ipc_cfg == NULL) {
		dev_info(dev,"%s kzalloc ipc_cfg failed\n", __func__);
		return -ENOMEM;
	}

	qm_info->ipc_cfg = ipc_cfg;
	ret = qga_msgfwd_ipc_inscfg_init(dev, ipc_cfg);
	if (ret != 0)
		return ret;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	ipc_cfg->custom_cfg.chans->userdata = (void *)qm_info;

	return 0;
}

/**
 * @NO{S15E05C01}
 * @ASIL{B}
 * @brief: Init ipc channel
 *
 * @retval 0: Success
 * @retval negative : Failed with errno
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t qga_msgfwd_chn_init(struct device *dev)
{
	int32_t ret;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct qga_msgfwd_info *qm_info =
		(struct qga_msgfwd_info *)dev_get_drvdata(dev);

	ret = qga_msgfwd_ipccfg_init(dev);
	if (ret != 0) {
		dev_info(dev,"failed to init ipc config\n");
		return ret;
	}

	ret = hb_ipc_open_instance((int32_t)qm_info->instance, qm_info->ipc_cfg);
	if (ret < 0) {
		dev_info(dev,"ipc open instance failed:%d\n", ret);
		return ret;
	}

	return ret;
}

#ifdef __KERNEL__
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t qga_msgfwd_socket_monitor(void *data)
{
	int32_t ret;
	unsigned long flags;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct qga_msgfwd_info *qm_info = (struct qga_msgfwd_info *)data;
	struct msghdr msg = { .msg_flags = MSG_DONTWAIT };
	struct kvec vec;
	struct qga_msgfwd_msgfifo msgfifo;

	while (!kthread_should_stop()) {
		if(kthread_should_park()){
			kthread_parkme();
		}
		if (qm_info->is_connected == 0) {
			ret = qm_info->sockptr->ops->connect(qm_info->sockptr, &qm_info->addr,
				sizeof(qm_info->addr), 0);
			if (ret < 0) {
				dev_dbg(qm_info->dev,"connect invalid:%d and retry\n", ret);
				osal_msleep(1000);

				continue;
			}
			qm_info->is_connected = 1;
		}

		osal_spin_lock_irqsave(&qm_info->lock, &flags);
		if (osal_fifo_is_empty(&qm_info->msg_fifo)) {
			osal_spin_unlock_irqrestore(&qm_info->lock, &flags);
			osal_msleep(1000);
			continue;
		}

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
		ret = (int32_t)osal_fifo_out(&qm_info->msg_fifo, &msgfifo, sizeof(msgfifo));

		if (ret <= 0) {
			osal_spin_unlock_irqrestore(&qm_info->lock, &flags);
			dev_info(qm_info->dev,"osal_fifo_out invalid:%d\n", ret);
			osal_msleep(1000);
			continue;
		}

		osal_spin_unlock_irqrestore(&qm_info->lock, &flags);

		vec.iov_base = msgfifo.msg;
		vec.iov_len = msgfifo.len;
		dev_dbg(qm_info->dev,"%ld %s\n", msgfifo.len, (char *)msgfifo.msg);

		ret = kernel_sendmsg(qm_info->sockptr, &msg, &vec, 1, vec.iov_len);
		osal_spin_lock_irqsave(&qm_info->lock, &flags);
		if (ret < 0) {
			dev_info(qm_info->dev,"socket send msg invalid:%d\n", ret);
			qm_info->is_connected = 0;
			osal_fifo_in(&qm_info->msg_fifo, &msgfifo, sizeof(msgfifo));
			osal_spin_unlock_irqrestore(&qm_info->lock, &flags);
		} else {
			osal_fifo_reset(&qm_info->msg_fifo);
			osal_spin_unlock_irqrestore(&qm_info->lock, &flags);
		}
		osal_msleep(1000);
	}

	return 0;
}

/**
 * @NO{S15E05C01}
 * @ASIL{B}
 * @brief: Creat qga socket and monitor thread
 *
 * @param[in] *dev: Pointer of qga msgfwd device
 * @retval 0: Success
 * @retval negative : Failed with errno
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t qga_msgfwd_socket_init(struct qga_msgfwd_info *qm_info)
{
	int32_t ret;
	struct sockaddr *addr = &qm_info->addr;
	char *sa_data = addr->sa_data;

	addr->sa_family = AF_UNIX;

	if (strlen(qga_sockpath) > 0U)
		strncpy(sa_data, qga_sockpath, strlen(qga_sockpath));
	else
		strncpy(sa_data, QGA_DEFAULT_SOCKPATH,
			strlen(QGA_DEFAULT_SOCKPATH));

	ret = sock_create_kern(&init_net, AF_UNIX, (int32_t)SOCK_STREAM, 0,
			       &qm_info->sockptr);
	if (ret != 0) {
		dev_info(qm_info->dev,"sock_create_kern failed with %d\n", ret);

		return ret;
	}

	qm_info->thread = kthread_run(qga_msgfwd_socket_monitor, (void *)qm_info, "qga_msgfwd_socket_monitor");
	if (IS_ERR(qm_info->thread)) {
		dev_info(qm_info->dev,"Invalid to create monitor thread\n");
		sock_release(qm_info->sockptr);

		ret = PTR_ERR(qm_info->thread);
	}

	return ret;
}

#else

// qga_msg:{'execute': 'guest-shutdown', 'arguments': {'mode': 'reboot'}}
// qga_msg:{'execute': 'guest-shutdown', 'arguments': {'mode': 'powerdown'}}
enum exec_type {
	EXEC_TYPE_GUEST_SHUTDOWN = 0,
	EXEC_TYPE_GUEST_SUSPEND,
};

enum guest_shutdown_mode {
	GUEST_SHUT_MODE_REBOOT = 0,
	GUEST_SHUT_MODE_PWROFF,
};

struct qga_info {
	uint32_t execute;
	uint32_t mode;
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t qga_msg_parse(struct qga_msgfwd_msgfifo *msgfifo, struct qga_info *qgainfo)
{
	cJSON *root = NULL;
	cJSON *arguments = NULL;
	char *execute_str = NULL;
	char *mode_str = NULL;
	char *str_tmp = NULL;

	if (msgfifo == NULL || qgainfo == NULL) {
		osal_pr_err("msgfifo or qgainfo is NULL\n");
		return -EINVAL;
	}

	/* Change to json string */
	str_tmp = strchr(msgfifo->msg, (int)'\'');
	while (str_tmp != NULL) {
		*str_tmp = '\"';
		str_tmp = strchr(msgfifo->msg, (int)'\'');
	}

	// osal_pr_debug("json_str:%s\n", msgfifo->msg);

	root = cJSON_Parse(msgfifo->msg);
	if (root == NULL) {
		osal_pr_err("cJSON_Parse ERROR: str:%s\n", msgfifo->msg);
		return -EINVAL;
	}

	execute_str = cJSON_GetStringValue(cJSON_GetObjectItem(root, "execute"));
	if (execute_str != NULL) {
		if (strcmp(execute_str, "guest-shutdown") == 0) {
			// osal_pr_debug("exec: guest-shutdown\n");
			qgainfo->execute = (uint32_t)EXEC_TYPE_GUEST_SHUTDOWN;
		} else if (strcmp(execute_str, "guest-suspend-ram") == 0) {
			// osal_pr_debug("exec: guest-suspend-ram\n");
			qgainfo->execute = (uint32_t)EXEC_TYPE_GUEST_SUSPEND;
		} else {
			osal_pr_err("%s: execute type error: %s\n", __func__, execute_str);
			return -EFAULT;
		}
	}

	if (qgainfo->execute == (uint32_t)EXEC_TYPE_GUEST_SHUTDOWN) {
		arguments = cJSON_GetObjectItem(root, "arguments");
		if (arguments != NULL) {
			mode_str = cJSON_GetStringValue(cJSON_GetObjectItem(arguments, "mode"));
			if (strcmp(mode_str, "reboot") == 0) {
				// osal_pr_debug("mode: reboot\n");
				qgainfo->mode = (uint32_t)GUEST_SHUT_MODE_REBOOT;
			} else if (strcmp(mode_str, "powerdown") == 0) {
				// osal_pr_debug("mode: powerdown\n");
				qgainfo->mode = (uint32_t)GUEST_SHUT_MODE_PWROFF;
			} else {
				osal_pr_err("%s: mode error: %s\n", __func__, mode_str);
				return -EFAULT;
			}
		}
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t qga_info_exec(struct qga_info *qgainfo)
{
	int ret = 0;
	int32_t err;
	char *reboot_cmd = "/usr/sbin/reboot";
	char *poweroff_cmd = "/usr/sbin/shutdown";
	char *suspend_cmd = "powman_send_edge -e suspend";

	if (qgainfo == NULL) {
		osal_pr_err("qgainfo is NULL\n");
		return -EINVAL;
	}

	if (qgainfo->execute == (uint32_t)EXEC_TYPE_GUEST_SHUTDOWN) {
		if (qgainfo->mode == (uint32_t)GUEST_SHUT_MODE_REBOOT) {
			osal_pr_info("main system reboot\n");
			printf("reboot_ipc: main system reboot\n");
			ret = posix_spawn(NULL, reboot_cmd, NULL, NULL, NULL, NULL);
			if (ret != 0) {
				err = errno;
				osal_pr_err("%s failed with return code: %d, errno: %d %s\n", reboot_cmd, ret, err, strerror(err));
			}
		} else if (qgainfo->mode == (uint32_t)GUEST_SHUT_MODE_PWROFF) {
			osal_pr_info("main system poweroff\n");
			printf("reboot_ipc: main system poweroff\n");
			ret = posix_spawn(NULL, poweroff_cmd, NULL, NULL, NULL, NULL);
			if (ret != 0) {
				err = errno;
				osal_pr_err("%s failed with return code: %d, errno: %d %s\n", poweroff_cmd, ret, err, strerror(err));
			}
		} else {
			osal_pr_err("reboot mode error:%d\n", qgainfo->mode);
			return -EINVAL;
		}
	} else if (qgainfo->execute == (uint32_t)EXEC_TYPE_GUEST_SUSPEND) {
		osal_pr_info("main system suspend\n");
		printf("reboot_ipc: main system suspend\n");
		//coverity[cert_env33_c_violation:SUPPRESS]
		ret = system(suspend_cmd);
		if (ret != 0) {
			osal_pr_err("suspend command failed with return code: %d\n", ret);
		}
	} else {
		osal_pr_err("wrong type of execute cmd:%d:\n", qgainfo->execute);
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t qga_msg_handler(void *data)
{
	int32_t ret;
	unsigned long flags;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct qga_msgfwd_info *qm_info = (struct qga_msgfwd_info *)data;
	struct qga_msgfwd_msgfifo msgfifo;
	struct qga_info qgainfo = {0};

	while (!osal_thread_should_stop(&qm_info->thread)) {
		osal_spin_lock_irqsave(&qm_info->lock, &flags);
		if (osal_fifo_is_empty(&qm_info->msg_fifo)||
			(qm_info->switch_ctl != 0U && qga_switch == false)) {
			osal_spin_unlock_irqrestore(&qm_info->lock, &flags);
			osal_msleep(1000);
			continue;
		}

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
		ret = (int32_t)osal_fifo_out(&qm_info->msg_fifo, &msgfifo, sizeof(msgfifo));
		if (ret <= 0) {
			osal_spin_unlock_irqrestore(&qm_info->lock, &flags);
			dev_info(qm_info->dev,"osal_fifo_out invalid:%d\n", ret);
			osal_msleep(1000);
			continue;
		}

		osal_spin_unlock_irqrestore(&qm_info->lock, &flags);

		dev_dbg(qm_info->dev,"%ld %s\n", msgfifo.len, (char *)msgfifo.msg);

		ret = qga_msg_parse(&msgfifo, &qgainfo);
		if (ret == 0) {
			ret = qga_info_exec(&qgainfo);
			if (ret) {
				osal_pr_err("qga_info_exec error: ret:%d\n", ret);
			}
		} else {
			osal_pr_err("qga_msg_parse error: ret:%d\n", ret);
		}

		osal_spin_lock_irqsave(&qm_info->lock, &flags);
		if (ret < 0) {
			dev_info(qm_info->dev,"qga msg exec error:%d\n", ret);
			qm_info->is_connected = 0;
			// osal_fifo_in(&qm_info->msg_fifo, &msgfifo, sizeof(msgfifo));
		} else {
			osal_fifo_reset(&qm_info->msg_fifo);
		}
		osal_spin_unlock_irqrestore(&qm_info->lock, &flags);

		osal_msleep(1000);
	}

	return 0;
}

static int32_t qga_msg_handle_init(struct qga_msgfwd_info *qm_info)
{
	int32_t ret = 0;
	osal_thread_attr_t attr = {0};

		//coverity[cert_err33_c_violation:SUPPRESS]
        snprintf(attr.name, sizeof(attr.name), "qga_msg");

	ret = osal_thread_init(&qm_info->thread, &attr, qga_msg_handler, (void*)qm_info);
	if (ret) {
		osal_pr_err("Invalid to create monitor thread\n");
		return ret;
	}

	ret = osal_thread_start(&qm_info->thread);
	if (ret < 0) {
		osal_pr_err("qga_msg_handler thread start failed\n");
		return ret;
	}

	return ret;
}
#endif
static int qga_switch_show(struct seq_file *m, void *v)
{
	seq_printf(m, "qga_switch:%d\n", qga_switch);

	return 0;
}

static int qga_switch_open(struct inode *qga_switch_inode, struct file *qga_switch_file)
{
	return single_open(qga_switch_file, qga_switch_show, NULL);
}

static ssize_t qga_switch_write(struct file *filp, const char __user *buf, size_t count, loff_t *f_ops)
{
	qga_switch = true;

	return (ssize_t)count;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
static const struct proc_ops qga_switch_fops = {
    .proc_open = qga_switch_open,
    .proc_read = seq_read,
    .proc_write = qga_switch_write,
    .proc_lseek = seq_lseek,
    .proc_release = single_release,
};

static int32_t qga_switch_init(struct qga_msgfwd_info *qm_info)
{
	int32_t ret;
	static struct proc_dir_entry *proc_qga_dir = NULL;
	struct proc_dir_entry *proc_qga_switch = NULL;

	ret = of_property_read_u32(qm_info->dev->of_node, "switch_ctl", &qm_info->switch_ctl);
	if (ret != 0 || qm_info->switch_ctl == 0U) {
		return 0;
	}

	proc_qga_dir = proc_mkdir("qga", NULL);
	if(NULL == proc_qga_dir) {
		dev_err(qm_info->dev, "create qga proc dir failed !\n");
		return -EINVAL;
	}
	proc_qga_switch = proc_create("qga_switch", (umode_t)00666, \
                                            proc_qga_dir, \
                                            &qga_switch_fops);
	if(NULL == proc_qga_switch) {
		dev_err(qm_info->dev, "create qga_switch proc file failed !\n");
		return -EINVAL;
	}

	return 0;
}
/**
 * @NO{S15E05C01}
 * @ASIL{B}
 * @brief: Init function of this module
 *
 * @param[in] *pdev: Pointer of this device
 *
 * @retval 0: Success
 * @retval negative : Failed with errno
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t qga_msgfwd_probe(struct platform_device *pdev)
{
	int32_t ret;
	struct device *dev = &pdev->dev;
	struct qga_msgfwd_info *qm_info;

	/* coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01 */
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	qm_info = osal_kzalloc((uint32_t)sizeof(struct qga_msgfwd_info), (uint32_t)OSAL_KMALLOC_KERNEL);
	if (qm_info == NULL) {
		dev_info(dev,"%s kzalloc failed\n", __func__);
		return -ENOMEM;
	}
	qm_info->dev = dev;

	dev_set_drvdata(dev, qm_info);
	osal_spin_init(&qm_info->lock);
	ret = osal_fifo_alloc(&qm_info->msg_fifo,
		(uint32_t)sizeof(struct qga_msgfwd_msgfifo) * QGA_MSGFWD_BUF_SIZE, (uint32_t)OSAL_KMALLOC_KERNEL);
	if (ret != 0) {
		dev_err(dev,"osal_fifo_alloc failed with %d\n", ret);
		return ret;
	}

	ret = qga_msgfwd_chn_init(qm_info->dev);
	if (ret < 0) {
		dev_info(qm_info->dev,"ipc channel init failed\n");
		return ret;
	}
	ret = qga_switch_init(qm_info);
	if (ret < 0) {
		dev_info(qm_info->dev,"qga switch init failed\n");
		return ret;
	}
#ifdef __KERNEL__
	ret = qga_msgfwd_socket_init(qm_info);
	if (ret < 0) {
		dev_info(qm_info->dev,"qga msg forwad socket init failed\n");
	}
#else
	ret = qga_msg_handle_init(qm_info);
	if (ret < 0) {
		dev_info(qm_info->dev,"qga msg forwad socket init failed\n");
	}
#endif

	return ret;
}

#ifdef __KERNEL__
static int32_t qga_msgfwd_remove_ipc(struct qga_msgfwd_info *qm_info)
{
	int32_t ret = 0;

	ret = hb_ipc_close_instance((int32_t)qm_info->instance);
	if (ret != 0) {
		dev_info(qm_info->dev,"ipc close instance failed:%d\n", ret);
	}

	return ret;
}
/**
 * @NO{S15E05C01}
 * @ASIL{B}
 * @brief: Exit function of this module
 *
 * @param[in] *pdev: Platform device of this module
 *
 * @retval 0: Success
 * @retval negative : Failed with errno
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t qga_msgfwd_remove(struct platform_device *pdev)
{
	int32_t ret;
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	struct qga_msgfwd_info *qm_info =
		(struct qga_msgfwd_info *)dev_get_drvdata(&pdev->dev);

	ret = qga_msgfwd_remove_ipc(qm_info);
	if (ret)
		return ret;

	if (qm_info->thread != NULL) {
		kthread_stop(qm_info->thread);
	}
	if (qm_info->sockptr != NULL) {
		sock_release(qm_info->sockptr);
		qm_info->sockptr = NULL;
	}

	return 0;
}

static int32_t qga_msgfwd_suspend(struct device *dev){
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	unsigned long flags;
	struct qga_msgfwd_info *qm_info =
		(struct qga_msgfwd_info *)dev_get_drvdata(dev);

	kthread_park(qm_info->thread);

	osal_spin_lock_irqsave(&qm_info->lock, flags);
	osal_fifo_reset(&qm_info->msg_fifo);
	osal_spin_unlock_irqrestore(&qm_info->lock, flags);

	return 0;
}
static int32_t qga_msgfwd_resume(struct device *dev){
	struct qga_msgfwd_info *qm_info =
		(struct qga_msgfwd_info *)dev_get_drvdata(dev);

	kthread_unpark(qm_info->thread);

	return 0;
}
static const struct dev_pm_ops qga_msgfwd_pm_ops = {
	.suspend = qga_msgfwd_suspend,
	.resume = qga_msgfwd_resume,
};
static const struct of_device_id qga_msgfwd_dt_ids[] = {
	{
		.compatible = "hobot,qga-msgfwd",
	},
	{},
};

MODULE_DEVICE_TABLE(of, qga_msgfwd_dt_ids);

static struct platform_driver qga_msgfwd_driver = {
	.probe	= qga_msgfwd_probe,
	.remove = qga_msgfwd_remove,
	.driver = {
		.name  = "qga-msgfwd",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(qga_msgfwd_dt_ids),
		.pm = &qga_msgfwd_pm_ops,
	},
};
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_platform_driver(qga_msgfwd_driver);

MODULE_AUTHOR("XIN ZHU <xin01.zhu@horizon.cc>");
MODULE_DESCRIPTION("Horizon QGA Message Forwarding Driver");
MODULE_LICENSE("GPL");
#else
/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
int32_t reboot_ipc_qga_probe(struct platform_device *pdev)
{
	return qga_msgfwd_probe(pdev);
}
#endif
