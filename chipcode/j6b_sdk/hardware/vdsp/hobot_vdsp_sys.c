/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_vdsp_sys.c
 *
 * @NO{S05E05C01}
 * @ASIL{B}
 */

#include "hobot_vdsp.h"
#include "hobot_rpmsg.h"

#define SHELL_PREFIX "$"
#define SHELL_STR(cmd) (SHELL_PREFIX cmd)
#define VDSP_SYS_RPMSG_RECV_TIMEOUT_DEFAULT (3000)  // unit:ms
#define TRACE_VER ("1.0.0")
#ifdef __QNX__
#ifdef PAGE_SIZE
#undef PAGE_SIZE
#endif
#define PAGE_SIZE (VDSP_SYSFS_BUF_SIZE)
#endif

static struct hobot_vdsp_dev_data *dev_to_hobot_vdsp_dev_data(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);
	return pdata;
}

static int32_t vdsp_send_msg_byrpmsg(struct hobot_vdsp_dev_data *pdata, char *rpmsgmsg, size_t msgsize)
{
	int ret = 0;
	struct rpmsg_handle *localphandle = NULL;
	osal_mutex_t *rpmsg_handle_lock = NULL;

	if (NULL == rpmsgmsg) {
		dev_err(pdata->dev, "invalid rpmsg msg to send\n");
		return -EFAULT;
	}

	rpmsg_handle_lock = (osal_mutex_t *)hb_get_rpmsg_handle_lock(pdata->dsp_id);
	if (IS_ERR_OR_NULL(rpmsg_handle_lock)){
		dev_err(pdata->dev, "get rpmsg handle lock failed\n");
		return -EINVAL;
	}

	mutex_lock(rpmsg_handle_lock);
	localphandle = hb_get_rpmsg_handle(pdata->dsp_id);
	if (NULL == localphandle) {
		dev_warn(pdata->dev, "rpmsg_send msg:'%s', handler is NULL(vdsp not running)\n", rpmsgmsg);
		mutex_unlock(rpmsg_handle_lock);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = hb_rpmsg_send(localphandle, rpmsgmsg, msgsize);
	mutex_unlock(rpmsg_handle_lock);
	if (ret < 0) {
		dev_err(pdata->dev, "rpmsg_send msg:'%s' error with ret:%d\n", rpmsgmsg, ret);
		return -EFAULT;
	}
	dev_dbg(pdata->dev, "rpmsg_send msg:'%s' success\n", rpmsgmsg);

	return ret;
}

static int32_t vdsp_send_wait_reply_msg_byrpmsg_timeout(
	struct hobot_vdsp_dev_data *pdata, char *send_msg, size_t send_msg_size, char *recv_msg, size_t recv_msg_size, int32_t timeout_ms)
{
	int32_t ret = 0;
	osal_mutex_t *rpmsg_handle_lock = NULL;
	struct rpmsg_handle *handle = NULL;

	rpmsg_handle_lock = (osal_mutex_t *)hb_get_rpmsg_handle_lock(pdata->dsp_id);
	if (IS_ERR_OR_NULL(rpmsg_handle_lock)){
		dev_err(pdata->dev, "get rpmsg handle lock failed\n");
		return -EINVAL;
	}

	mutex_lock(rpmsg_handle_lock);
	handle = hb_get_rpmsg_handle(pdata->dsp_id);
	if (NULL == handle) {
		mutex_unlock(rpmsg_handle_lock);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = hb_rpmsg_send(handle, send_msg, send_msg_size);
	if (ret < 0) {
		mutex_unlock(rpmsg_handle_lock);
		dev_err(pdata->dev, "rpmsg send failed\n");
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = hb_rpmsg_recv_timeout(handle, recv_msg, recv_msg_size, timeout_ms);
	mutex_unlock(rpmsg_handle_lock);
	if (ret < 0) {
		dev_info(pdata->dev, "rpmsg recv timeout(%dms) with ret:%d\n", timeout_ms, ret);
		return -EFAULT;
	}

	return ret;
}

static int32_t vdsp_send_wait_reply_msg_byrpmsg(
	struct hobot_vdsp_dev_data *pdata, char *send_msg, size_t send_msg_size, char *recv_msg, size_t recv_msg_size)
{
	return vdsp_send_wait_reply_msg_byrpmsg_timeout(
		pdata, send_msg, send_msg_size, recv_msg, recv_msg_size, VDSP_SYS_RPMSG_RECV_TIMEOUT_DEFAULT);
}

int32_t vdsp_get_status_from_core(struct hobot_vdsp_dev_data *pdata, uint32_t *status)
{
	int32_t ret = 0;
	char send_msg[RPMSG_SIZE] = SHELL_STR("status_get");
	char recv_msg[RPMSG_SIZE] = {};

	if (NULL == pdata || NULL == status) {
		pr_warn("vdsp get status with invalid param(pdata:%pK, status:%pK)\n", pdata, status);
		return -EFAULT;
	}

	ret = vdsp_send_wait_reply_msg_byrpmsg_timeout(
		pdata, send_msg, sizeof(send_msg), recv_msg, sizeof(recv_msg), pdata->rpmsg_recv_timeout);
	*status = ret < 0 ? DSP_STATUS_OFFLINE : DSP_STATUS_RUNNING;

	return 0;
}

static ssize_t vdsp_ctrl_loglevel_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)snprintf(buf, VDSP_PATH_BUF_SIZE, "%d\n", pdata->vdsp_state.loglevel);
}

static ssize_t vdsp_ctrl_loglevel_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	uint32_t value = 0;
	char msg[RPMSG_SIZE] = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	if (sscanf(buf, "%d", &value) != 1) {
		dev_err(dev, "loglevel param('%s') is invalid\n", buf);
		return -EINVAL;
	}

	if ((value > DBG_TYPE_LEVEL)) {
		dev_err(pdata->dev, "loglevel value invalid(%d>%d)\n", value, DBG_TYPE_LEVEL);
		return -EINVAL;
	}

	snprintf(msg, RPMSG_SIZE, "%s%d", DSP_LOGLEVEL, value);

	ret = vdsp_send_msg_byrpmsg(pdata, msg, sizeof(msg));
	if (ret < 0) {
		return -EFAULT;
	}
	dev_dbg(pdata->dev, "set loglevel to %d\n", value);
	pdata->vdsp_state.loglevel = value;

	return (ssize_t)count;
}

static ssize_t vdsp_ctrl_wwdt_inject_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	uint32_t value = 0;
	char msg[RPMSG_SIZE] = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	if (sscanf(buf, "%d", &value) != 1) {
		dev_err(dev, "wwdt_inject param('%s') is invalid\n", buf);
		return -EINVAL;
	}

	if ((value != 1u)) {
		dev_err(pdata->dev, "wwdt_inject value invalid(%d!=1)\n", value);
		return -EINVAL;
	}

	snprintf(msg, RPMSG_SIZE, "%s", SHELL_STR("wwdt_inject"));

	ret = vdsp_send_msg_byrpmsg(pdata, msg, sizeof(msg));
	if (ret < 0) {
		return -EFAULT;
	}
	dev_dbg(pdata->dev, "wwdt_inject success\n");

	return (ssize_t)count;
}


static ssize_t vdsp_ctrl_correctecc_inject_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	uint32_t value = 0;
	char msg[RPMSG_SIZE] = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	if (sscanf(buf, "%d", &value) != 1) {
		dev_err(dev, "ctrl_correctecc_inject param('%s') is invalid\n", buf);
		return -EINVAL;
	}

	if ((value != 1u)) {
		dev_err(pdata->dev, "ctrl_correctecc_inject invalid value(%d!=1)\n", value);
		return -EINVAL;
	}

	snprintf(msg, RPMSG_SIZE, "%s", DSP_CORRECTECC_INJECT);

	ret = vdsp_send_msg_byrpmsg(pdata, msg, sizeof(msg));
	if (ret < 0) {
		return -EFAULT;
	}
	dev_dbg(pdata->dev, "ctrl_correctecc_inject success\n");

	return (ssize_t)count;
}


static ssize_t vdsp_ctrl_arithmetic_inject_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	uint32_t value = 0;
	char msg[RPMSG_SIZE] = {0};
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	if (sscanf(buf, "%d", &value) != 1) {
		dev_err(dev, "ctrl_arithmetic_inject param('%s') is invalid\n", buf);
		return -EINVAL;
	}

	if ((value != 1u)) {
		dev_err(pdata->dev, "ctrl_arithmetic_inject invalid value(%d!=1)\n", value);
		return -EINVAL;
	}

	snprintf(msg, RPMSG_SIZE, "%s", DSP_ARITHMETIC_INJECT);

	ret = vdsp_send_msg_byrpmsg(pdata, msg, sizeof(msg));
	if (ret < 0) {
		return -EFAULT;
	}
	dev_dbg(pdata->dev, "ctrl_arithmetic_inject success\n");

	return (ssize_t)count;
}


static ssize_t vdsp_ctrl_wwdt_enable_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)snprintf(buf, VDSP_PATH_BUF_SIZE, "%d\n", pdata->vdsp_state.is_wwdt_enable);
}

static ssize_t vdsp_ctrl_wwdt_enable_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	uint32_t value = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	if (sscanf(buf, "%d", &value) != 1) {
		dev_err(dev, "wwdt_enable param('%s') is invalid\n", buf);
		return -EINVAL;
	}

	if (WWDT_ENABLE == value) {
		dev_err(pdata->dev, "vdsp-wwdt cannot reinit in RI-2023.11\n");
		return -EINVAL;
	}

	if ((WWDT_DISABLE != value)) {
		dev_err(pdata->dev, "vdsp-wwdt only support disable during running\n");
		return -EINVAL;
	}

	ret = hobot_remoteproc_wwdt_enable(pdata->dsp_id, value);
	if (ret < 0) {
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	pdata->vdsp_state.is_wwdt_enable = value;
	dev_dbg(pdata->dev, "wwdt_enable config %d success\n", value);

	return (ssize_t)count;
}

static ssize_t vdsp_ctrl_thread_loading_on_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)snprintf(buf, VDSP_PATH_BUF_SIZE, "%d\n", pdata->vdsp_state.is_trace_on);
}

static ssize_t vdsp_thread_loading_on_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	char value[RPMSG_SIZE];
	char msg[RPMSG_SIZE] = {0};
	uint32_t ison = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	if (sscanf(buf, "%s", (char *)&value) != 1) {
		dev_err(dev, "thread_loading param('%s') is invalid\n", buf);
		return -EINVAL;
	}
	if((strcmp(value, "on") != 0) && (strcmp(value, "off") != 0)) {
		dev_err(dev, "thread_loading only support:on/off not '%s'\n", value);
		return -EINVAL;
	}

	if(strcmp(value, "on") == 0) {
		strncpy(msg, DSP_THREAD_ON, strlen(DSP_THREAD_ON)+1U);
		ison = 1;
	} else {
		strncpy(msg, DSP_THREAD_OFF, strlen(DSP_THREAD_OFF)+1U);
	}

	ret = vdsp_send_msg_byrpmsg(pdata, msg, sizeof(msg));
	if (ret < 0) {
		return -EFAULT;
	}
	dev_dbg(pdata->dev, "thread_loading config '%s' success\n", msg);
	pdata->vdsp_state.is_trace_on = ison;

	return (ssize_t)count;
}

// heart beat
static ssize_t vdsp_ctrl_heartbeat_enable_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int32_t rc;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);

	char send_msg[RPMSG_SIZE] = SHELL_STR("heartbeat_enable_get");
	char recv_msg[RPMSG_SIZE] = {};

	rc = vdsp_send_wait_reply_msg_byrpmsg(pdata, send_msg, sizeof(send_msg), recv_msg, sizeof(recv_msg));
	if (rc < 0) {
		return -EFAULT;
	}
	return (ssize_t)snprintf(buf, PAGE_SIZE, "%s\n", recv_msg);
}

static ssize_t vdsp_ctrl_heartbeat_enable_store(
	struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t rc;
	uint32_t value = 0;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);
	char send_msg[RPMSG_SIZE] = {};
	char recv_msg[RPMSG_SIZE] = {};

	if (sscanf(buf, "%d", &value) != 1) {
		dev_err(dev, "heartbeat_enable_store param('%s') is invalid\n", buf);
		return -EINVAL;
	}

	snprintf(send_msg, sizeof(send_msg), SHELL_STR("heartbeat_enable_set %s"), buf);
	if (HEARTBEAT_ENABLE == value) {
		rc = vdsp_send_wait_reply_msg_byrpmsg(pdata, send_msg, sizeof(send_msg), recv_msg, sizeof(recv_msg));
	} else if (HEARTBEAT_DISABLE == value) {
		rc = vdsp_send_msg_byrpmsg(pdata, send_msg, sizeof(send_msg));
	} else {
		dev_err(dev, "heartbeat_enable_store param('%s') is invalid\n", buf);
		return -EINVAL;
	}

	if (rc < 0) {
		dev_err(dev, "heartbeat_enable_store %s failed, ret:%d\n",
			((HEARTBEAT_ENABLE == value) ? "enable" : "disable"), rc);
		return -EFAULT;
	}

	return (ssize_t)count;
}

static ssize_t vdsp_ctrl_heartbeat_interval_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int32_t rc;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);

	char send_msg[RPMSG_SIZE] = SHELL_STR("heartbeat_interval_get");
	char recv_msg[RPMSG_SIZE] = {};

	rc = vdsp_send_wait_reply_msg_byrpmsg(pdata, send_msg, sizeof(send_msg), recv_msg, sizeof(recv_msg));
	if (rc < 0) {
		return -EFAULT;
	}
	return (ssize_t)snprintf(buf, PAGE_SIZE, "%s\n", recv_msg);
}

static ssize_t vdsp_ctrl_heartbeat_interval_store(
	struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);

	char send_msg[RPMSG_SIZE] = {};

	snprintf(send_msg, sizeof(send_msg), SHELL_STR("heartbeat_interval_set %s"), buf);

	ret = vdsp_send_msg_byrpmsg(pdata, send_msg, sizeof(send_msg));
	if (ret < 0) {
		return -EFAULT;
	}
	return (ssize_t)count;
}

static ssize_t vdsp_ctrl_heartbeat_inject_store(
	struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);

	char send_msg[RPMSG_SIZE] = {};

	snprintf(send_msg, sizeof(send_msg), SHELL_STR("heartbeat_inject %s"), buf);

	ret = vdsp_send_msg_byrpmsg(pdata, send_msg, sizeof(send_msg));
	if (ret < 0) {
		return -EFAULT;
	}
	return (ssize_t)count;
}

// loading
static ssize_t vdsp_ctrl_thread_loading_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	int32_t ret = 0;
	char send_msg[RPMSG_SIZE] = SHELL_STR("loading");
	char recv_msg[RPMSG_SIZE] = {};
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);

	if (NULL == hb_get_rpmsg_handle(pdata->dsp_id)) {
		return (ssize_t)snprintf(buf, VDSP_PATH_BUF_SIZE, "%d\n", 0);
	}

	ret = vdsp_send_wait_reply_msg_byrpmsg(pdata, send_msg, sizeof(send_msg), recv_msg, sizeof(recv_msg));
	if (ret < 0) {
		dev_warn(pdata->dev, "loading show failed ret:%d\n", ret);
		return -EFAULT;
	}

	return (ssize_t)snprintf(buf, VDSP_PATH_BUF_SIZE, "%s\n", recv_msg);
}

static ssize_t vdsp_ctrl_uart_switch_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)snprintf(buf, VDSP_PATH_BUF_SIZE, "%d\n", pdata->vdsp_state.uart_switch);
}

static ssize_t vdsp_uart_switch_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	char value[RPMSG_SIZE];
	char msg[RPMSG_SIZE] = {0};
	uint32_t uart = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	if (sscanf(buf, "%s", (char *)&value) != 1) {
		dev_err(dev, "uart_switch param('%s') is invalid\n", buf);
		return -EINVAL;
	}
	if((strcmp(value, UART_COM1_NUM) != 0) && (strcmp(value, UART_COM2_NUM) != 0) && (strcmp(value, UART_COM3_NUM) != 0)) {
		dev_err(dev, "uart_switch unsupport port('%s')\n", value);
		return -EINVAL;
	}

	snprintf(msg, RPMSG_SIZE, "%s%s", DSP_UART_SWITCH, value);

	ret = vdsp_send_msg_byrpmsg(pdata, msg, sizeof(msg));
	if (ret < 0) {
		return -EFAULT;
	}
	dev_dbg(pdata->dev, "uart_switch(%s) success\n", value);

	if(strcmp(value, UART_COM1_NUM) == 0) {
		uart = 1;
	} else if(strcmp(value, UART_COM2_NUM) == 0) {
		uart = 2;
	} else {
		uart = 3;
	}
	pdata->vdsp_state.uart_switch = uart;

	return (ssize_t)count;
}

static ssize_t vdsp_ctrl_dump_clk_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	// struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)0;
}

static ssize_t vdsp_ctrl_dump_mpu_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	// struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)0;
}

static ssize_t vdsp_ctrl_dump_dtcm_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	// struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)0;
}

static ssize_t vdsp_ctrl_dump_wwdt_sta_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	// struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)0;
}

static ssize_t vdsp_ctrl_dump_rpmsg_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	// struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)0;
}

static ssize_t vdsp_ctrl_dump_all_rsc_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	// struct hobot_vdsp_dev_data *pdata = (struct hobot_vdsp_dev_data *)dev_get_drvdata(dev);

	return (ssize_t)0;
}

static ssize_t vdsp_state_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	uint32_t status = 0;
	(void)vdsp_get_status_from_core(dev_to_hobot_vdsp_dev_data(dev), &status);
	return (ssize_t)snprintf(buf, PAGE_SIZE, "%d\n", status);
}

static ssize_t vdsp_rpmsg_recv_timeout_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	return (ssize_t)snprintf(buf, PAGE_SIZE, "%d\n",
		dev_to_hobot_vdsp_dev_data(dev)->rpmsg_recv_timeout);
}

static ssize_t vdsp_rpmsg_recv_timeout_store(
	struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	(void)sscanf(buf, "%d", &dev_to_hobot_vdsp_dev_data(dev)->rpmsg_recv_timeout);
	return (ssize_t)count;
}

static ssize_t vdsp_unmap_delay_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	return (ssize_t)snprintf(buf, PAGE_SIZE, "%d\n",
		dev_to_hobot_vdsp_dev_data(dev)->unmap_delay);
}

static ssize_t vdsp_unmap_delay_store(
	struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	(void)sscanf(buf, "%d", &dev_to_hobot_vdsp_dev_data(dev)->unmap_delay);
	return (ssize_t)count;
}

int32_t vdsp_get_fw_msg_mode_from_core(struct hobot_vdsp_dev_data *pdata, uint32_t *msg_mode)
{
	int32_t ret = 0;
	int32_t rc;
	char send_msg[RPMSG_SIZE] = SHELL_STR("msg_mode_get");
	char recv_msg[RPMSG_SIZE] = {};

	if (NULL == pdata || NULL == msg_mode) {
		pr_warn("vdsp get msg_mode with invalid param(pdata:%pK, msg_mode:%pK)\n", pdata, msg_mode);
		return -EINVAL;
	}

	rc = vdsp_send_wait_reply_msg_byrpmsg_timeout(
		pdata, send_msg, sizeof(send_msg), recv_msg, sizeof(recv_msg), pdata->rpmsg_recv_timeout);

	if (rc < 0) {
		ret = -EFAULT;
	} else {
		(void)sscanf(recv_msg, "%d", msg_mode);
	}

	return ret;
}

static ssize_t vdsp_fw_msg_mode_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int32_t msg_mode = 0;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);

	(void)vdsp_get_fw_msg_mode_from_core(pdata, &msg_mode);

	return (ssize_t)snprintf(buf, PAGE_SIZE, "%d\n", msg_mode);
}

static ssize_t vdsp_msg_ctx_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	int32_t size = 0;
	struct hobot_vdsp_msg_ctx *msg_ctx = &dev_to_hobot_vdsp_dev_data(dev)->msg_ctx;
	int32_t send_cnt_cur = osal_atomic_read(&msg_ctx->send_cnt_cur);
	int32_t recv_cnt_cur = osal_atomic_read(&msg_ctx->recv_cnt_cur);
	int32_t send_cnt_total = osal_atomic_read(&msg_ctx->send_cnt_total);
	int32_t recv_cnt_total = osal_atomic_read(&msg_ctx->recv_cnt_total);

	size = snprintf(buf, PAGE_SIZE,
		"msg_mode:%d\ncid_bitmap:0x%llx\n"
		"curr cnt: send(%d) recv(%d)\n"
		"prev cnt: send(%d) recv(%d)\n"
		, msg_ctx->ipcf_ctrl_msg_mode
		, msg_ctx->cid_bitmap
		, send_cnt_cur
		, recv_cnt_cur
		, send_cnt_total
		, recv_cnt_total
	);

	return (ssize_t)size;
}

// trace switch
void vdsp_send_trace_shm(struct hobot_vdsp_dev_data *pdata)
{
	int32_t ret = 0;;
	char send_msg[TRACE_CMD_SZIE] = {0};
	char recv_msg[TRACE_CMD_SZIE] = {};
	trace_cxt_t *trace_cxt = &pdata->vdsp_trace_cxt;
	frame_manager_t *mngr = trace_cxt->mngr;

	if (0u == trace_cxt->trace_enable) {
		return;
	}

	snprintf(send_msg, sizeof(send_msg), SHELL_STR("trace_enable_set %u %u"),
		(uint32_t)trace_cxt->ion_dma.dma_addr, TRACE_SHM_SIZE);
	ret = vdsp_send_wait_reply_msg_byrpmsg(pdata, send_msg, sizeof(send_msg), recv_msg, sizeof(recv_msg));
	if (ret < 0) {
		dev_err(pdata->dev, "trace send shm failed\n");
		return;
	}
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	ret  = strcmp((const char *)mngr->version, TRACE_VER);//trace version check
	if (ret != 0) {
		dev_err(pdata->dev, "trace versin nomatch, dsp fw[%s] != dsp drv[%s]\n", mngr->version, TRACE_VER);
		trace_cxt->is_ver_match = false;
	} else {
		trace_cxt->is_ver_match = true;
	}

}

static ssize_t vdsp_ctrl_trace_switch_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);
	uint32_t trace_enable = pdata->vdsp_trace_cxt.trace_enable;

	return (ssize_t)snprintf(buf, PAGE_SIZE, "dsp%d trace status: %s\n",
		pdata->dsp_id, trace_enable == 0u ? "disabled" : "enabled");
}

static int32_t ion_malloc_shm(struct device *dev)
{
	int32_t iommu_prot = IOMMU_READ | IOMMU_WRITE;
	void *va = NULL;
	int32_t ret = 0;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);
	trace_cxt_t *trace_cxt = &pdata->vdsp_trace_cxt;

	trace_cxt->ion_hd = ion_alloc(pdata->vdsp_ion_client, TRACE_SHM_SIZE, 0, 0, ION_FLAG_INITIALIZED);
	if (IS_ERR_OR_NULL(trace_cxt->ion_hd)) {
		dev_err(dev, "ion_alloc failed\n");
		return (int32_t)PTR_ERR(trace_cxt->ion_hd);
	}
	ret = ion_iommu_map_ion_handle(pdata->dev, &trace_cxt->ion_dma,
		pdata->vdsp_ion_client, trace_cxt->ion_hd, iommu_prot);
	if (ret != 0) {
		ion_free(pdata->vdsp_ion_client, trace_cxt->ion_hd);
		dev_err(dev, "ion_iommu_map_ion_handle failed\n");
		return ret;
	}
	va = ion_map_kernel(pdata->vdsp_ion_client, trace_cxt->ion_hd);
	if (IS_ERR_OR_NULL(va)) {
		ion_iommu_unmap_ion_handle(pdata->dev, &trace_cxt->ion_dma);
		ion_free(pdata->vdsp_ion_client, trace_cxt->ion_hd);
		dev_err(dev, "ion_map_kernel failed\n");
		return (int32_t)PTR_ERR(va);
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	trace_cxt->mngr = (frame_manager_t *)va;
	trace_cxt->elem = ((frame_elem_t *)&trace_cxt->mngr[1]);

	return 0;
}

static int32_t ion_free_shm(struct device *dev)
{
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);
	trace_cxt_t *trace_cxt = &pdata->vdsp_trace_cxt;

	ion_unmap_kernel(pdata->vdsp_ion_client, trace_cxt->ion_hd);
	ion_iommu_unmap_ion_handle(pdata->dev, &trace_cxt->ion_dma);
	ion_free(pdata->vdsp_ion_client, trace_cxt->ion_hd);
	trace_cxt->elem = NULL;
	trace_cxt->mngr = NULL;
	trace_cxt->ion_hd = NULL;

	return 0;
}

static ssize_t vdsp_ctrl_trace_switch_store(
	struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t ret = 0;
	uint32_t dsp_status = 0u;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);
	trace_cxt_t *trace_cxt = &pdata->vdsp_trace_cxt;

	ret = hobot_remoteproc_get_vdsp_status(pdata->dsp_id, &dsp_status);
	if (ret < 0) {
		dev_err(dev, "trace get dsp%d status failed\n", pdata->dsp_id);
		return ret;
	}

	if ((uint32_t)RPROC_RUNNING == dsp_status) {
		dev_warn(dev, "dsp%d is running, don't operate trace status\n", pdata->dsp_id);
		return -EACCES;
	}

	if (strcmp(buf, "1") == 0 || strcmp(buf, "1\n") == 0) {
		if (trace_cxt->trace_enable == 1u) {
			dev_warn(dev, "trace has been enabled, don't again\n");
			return -EINVAL;
		}

		ret = ion_malloc_shm(dev);
		if (ret < 0) {
			dev_err(dev, "ion_malloc_shm failed\n");
			return ret;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		trace_cxt->elem_num = (TRACE_SHM_SIZE - sizeof(frame_manager_t)) / sizeof(frame_elem_t);
		trace_cxt->trace_enable = 1u;
		dev_info(dev, "enable trace ok\n");
	} else if (strcmp(buf, "0") == 0 || strcmp(buf, "0\n") == 0) {
		if (trace_cxt->trace_enable == 0u) {
			dev_warn(dev, "trace has been disabled, don't again\n");
			return -EINVAL;
		}
		trace_cxt->trace_enable = 0u;
		trace_cxt->is_ver_match = false;
		ion_free_shm(dev);
		dev_info(dev, "disable trace ok\n");
	} else {
		dev_err(dev, "invalid cmd: %s\n", buf);
		return -EINVAL;
	}

	return (ssize_t)count;
}

// trace
static ssize_t vdsp_ctrl_trace_show(
	struct device *dev, struct device_attribute *attr, char *buf)
{
	uint32_t total_len = 0u;
	uint32_t w_idx = 0u, r_idx = 0u;
	struct hobot_vdsp_dev_data *pdata = dev_to_hobot_vdsp_dev_data(dev);
	trace_cxt_t *trace_cxt = &pdata->vdsp_trace_cxt;
	frame_manager_t *mngr = trace_cxt->mngr;
	frame_elem_t *elem  = NULL;

	if (0u == trace_cxt->trace_enable) {
		dev_err(dev, "dsp trace has been disabled, please enable it\n");
		return -EPERM;
	}

	if (false == trace_cxt->is_ver_match) {
		dev_err(dev, "trace versin nomatch, dsp fw[%s] != dsp drv[%s]\n", mngr->version, TRACE_VER);
		return -ENOEXEC;
	}

	w_idx = mngr->w_index;
	r_idx = mngr->r_index;
	while (r_idx != w_idx && total_len < PAGE_SIZE - TRACE_ELEM_SIZE) {//Avoid buffer overflow
		elem = &trace_cxt->elem[r_idx];
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		total_len += snprintf(&buf[total_len], TRACE_ELEM_SIZE, "%c %llu %u %u %llu %u %llu %llu %u %s\n",
			elem->frame_name, elem->timestamp, elem->core_id, elem->type, elem->u_id, elem->p_id, elem->model_id, elem->graph_id,
			elem->prio, elem->custom);
		mngr->r_index = (r_idx + 1u) % trace_cxt->elem_num;
		r_idx = mngr->r_index;
		if (mngr->r_num != elem->frame_id) {//frame id check
			dev_warn(dev, "the frame id jumped from %llu to %llu", mngr->r_num, elem->frame_id);
			mngr->r_num = elem->frame_id;
		}
		mngr->r_num++;
	}

	return (ssize_t)total_len;
}

/* sysfs for sensor devices' param */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(correctecc_inject, (S_IWUSR | S_IRUGO), NULL, vdsp_ctrl_correctecc_inject_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(arithmetic_inject, (S_IWUSR | S_IRUGO), NULL, vdsp_ctrl_arithmetic_inject_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(vdsp_loglevel, (S_IWUSR | S_IRUGO), vdsp_ctrl_loglevel_show, vdsp_ctrl_loglevel_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(wwdt_enable, (S_IWUSR | S_IRUGO), vdsp_ctrl_wwdt_enable_show, vdsp_ctrl_wwdt_enable_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(wwdt_inject, (S_IWUSR | S_IRUGO), NULL, vdsp_ctrl_wwdt_inject_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dspthread, (S_IWUSR | S_IRUGO), vdsp_ctrl_thread_loading_on_show, vdsp_thread_loading_on_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(loading, (S_IWUSR | S_IRUGO), vdsp_ctrl_thread_loading_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(uart_switch, (S_IWUSR | S_IRUGO), vdsp_ctrl_uart_switch_show, vdsp_uart_switch_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dump_clk, (S_IWUSR | S_IRUGO), vdsp_ctrl_dump_clk_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dump_mpu, (S_IWUSR | S_IRUGO), vdsp_ctrl_dump_mpu_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dump_dtcm, (S_IWUSR | S_IRUGO), vdsp_ctrl_dump_dtcm_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dump_wwdt_sta, (S_IWUSR | S_IRUGO), vdsp_ctrl_dump_wwdt_sta_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dump_rpmsg, (S_IWUSR | S_IRUGO), vdsp_ctrl_dump_rpmsg_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(dump_all_rsc, (S_IWUSR | S_IRUGO), vdsp_ctrl_dump_all_rsc_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(heartbeat_enable, S_IRUGO | S_IWUSR, vdsp_ctrl_heartbeat_enable_show, vdsp_ctrl_heartbeat_enable_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(heartbeat_interval, S_IRUGO | S_IWUSR, vdsp_ctrl_heartbeat_interval_show, vdsp_ctrl_heartbeat_interval_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(heartbeat_inject, S_IRUGO | S_IWUSR, NULL, vdsp_ctrl_heartbeat_inject_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(state, S_IRUGO | S_IWUSR, vdsp_state_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(rpmsg_recv_timeout, S_IRUGO | S_IWUSR, vdsp_rpmsg_recv_timeout_show, vdsp_rpmsg_recv_timeout_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(unmap_delay, S_IRUGO | S_IWUSR, vdsp_unmap_delay_show, vdsp_unmap_delay_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(trace_switch, (S_IWUSR | S_IRUGO), vdsp_ctrl_trace_switch_show, vdsp_ctrl_trace_switch_store);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(trace, (S_IWUSR | S_IRUGO), vdsp_ctrl_trace_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(fw_msg_mode, (S_IWUSR | S_IRUGO), vdsp_fw_msg_mode_show, NULL);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(msg_ctx, (S_IWUSR | S_IRUGO), vdsp_msg_ctx_show, NULL);

static struct attribute *vdsp_ctrl_attr[] = {
	&dev_attr_correctecc_inject.attr,
	&dev_attr_arithmetic_inject.attr,
	&dev_attr_vdsp_loglevel.attr,
	&dev_attr_wwdt_enable.attr,
	&dev_attr_wwdt_inject.attr,
	&dev_attr_dspthread.attr,
	&dev_attr_loading.attr,
	&dev_attr_uart_switch.attr,
	&dev_attr_dump_clk.attr,
	&dev_attr_dump_mpu.attr,
	&dev_attr_dump_dtcm.attr,
	&dev_attr_dump_wwdt_sta.attr,
	&dev_attr_dump_rpmsg.attr,
	&dev_attr_dump_all_rsc.attr,
	&dev_attr_heartbeat_enable.attr,
	&dev_attr_heartbeat_interval.attr,
	&dev_attr_heartbeat_inject.attr,
	&dev_attr_state.attr,
	&dev_attr_rpmsg_recv_timeout.attr,
	&dev_attr_unmap_delay.attr,
	&dev_attr_trace_switch.attr,
	&dev_attr_trace.attr,
	&dev_attr_fw_msg_mode.attr,
	&dev_attr_msg_ctx.attr,
	NULL,
};

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
const struct attribute_group vdsp_ctrl_attr_group = {
	.name = __stringify(vdsp_ctrl),
	.attrs = vdsp_ctrl_attr,
};

MODULE_DESCRIPTION("Hobot VDSP Acore Drivers");
MODULE_LICENSE("GPL");
