/****************************************************************
 ****                    COPYRIGHT NOTICE                    ****
 ****            Copyright      2023 Horizon Robotics, Inc.  ****
 ****                    All rights reserved.                ****
 ****************************************************************/


#include "hobot_dev_vin_node.h"
#include "hobot_lpwm_hw_reg.h"
#include "hobot_lpwm_dev.h"
#include "hobot_lpwm_ops.h"
// #include "hobot_lpwm_ops_qnx.h"
#include "qnx_cdev.h"
#include <drvr/hwinfo.h>
#include <hw/sysinfo.h>
#include <sys/neutrino.h>
#include "pinctrl-client.h"

/**
 * @file hobot_lpwm_dev_qnx.c
 *
 * @NO{S10E05C01}
 * @ASIL{B}
 */

#define SYSFS_PATH  "/sys/devices/platform/soc/lpwm"
#define PATH_NAME_LEN 32
#define SOFT_TIMER_PIT_1S ((uint64_t)1000)
/* LPWM global device struct */
static struct hobot_lpwm_ins *glpwm_chip[LPWM_INUM];

struct hobot_lpwm_ins *lpwm_ins_ptr(uint32_t i_id)
{
	return glpwm_chip[i_id];
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief function that hrtimer will call
 * @param[in] *hrt: The pointer of hrtimer
 * @retval HRTIMER_RESTART: hrtimer will restart itself
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static osal_timer_fn_ret_t swtig_timer_func(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_02
	osal_timer_t *hrt = (osal_timer_t *)data;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	struct hobot_lpwm_ins *lpwm =
		container_of(hrt, struct hobot_lpwm_ins, swtrigger_timer);

	lpwm_sw_trigger(lpwm->base);
	vio_info("[lpwm%d]%s SW triggered\n", lpwm->dev_idx, __func__);

	osal_timer_restart(hrt, 1000000);  //  1s

	return OSAL_TIMER_RESTART;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Lpwm interrupt handler function
 * @param[in] irq: irq
 * @param[in] *data: The pointer of lpwm instance
 * @retval IRQ_HANDLED: Handled
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */

static irqreturn_t lpwm_irq_handler(int32_t irq, void *data)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm = (struct hobot_lpwm_ins *)data;

	vio_info("[lpwm%d]%s Irq handled\n", lpwm->dev_idx, __func__);
	return IRQ_HANDLED;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct vin_common_ops vin_lpwm_ops = {
	.open = lpwm_open,
	.close = lpwm_close,
	.video_set_attr = lpwm_init,
	.video_get_attr = lpwm_get_attr,
	.video_set_attr_ex = lpwm_change_attr,
	.video_start = lpwm_start,
	.video_stop = lpwm_stop,
	.video_reset = lpwm_reset,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
static const struct file_operations lpwm_cdev_ops = {
	.owner          = THIS_MODULE,
	.open           = lpwm_chip_open,
	.release        = lpwm_chip_release,
	.unlocked_ioctl = lpwm_chip_ioctl,
	.compat_ioctl   = lpwm_chip_ioctl,
};

static uint64_t get_timestamp_null(uint32_t lpwm_chn)
{
	vio_info("%s Irq handled\n", __func__);
	return 0;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Get pinstrl of lpwm
 * @param[in] *dev: The pointer of device
 * @param[in] *lpwm: The pointer of lpwm instance
 * @retval -EINVAL: Failed to get a pinctrl
 * @retval 0: Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t lpwm_get_pinctrl(struct device *dev, struct hobot_lpwm_ins *lpwm)
{

	int ret;
	ret = devm_pinctrl_set(dev->of_node->index, "default");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (ret) {
		vio_err("lpwm pinctrl set error\n");
		return -EINVAL;
	}
	return LPWM_RET_OK;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct pwm_ops pwm_lite_ops = {
	.request = hobot_lpwm_request,
	.free	 = hobot_lpwm_free,
	.apply	 = hobot_lpwm_apply,
	.owner	 = THIS_MODULE,
};


/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Platform init of of lpwm.
 * @param[in] *pdev: The pointer of platform_device
 * @param[in] *lpwm: The pointer of lpwm instance
 * @retval <0: Failed
 * @retval 0: Success
 * @data_read None
 * @data_updated glpwm_chip: Global struct of lpwm init
 * @compatibility HW: J6
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t lpwm_platform_init(struct platform_device *pdev, struct hobot_lpwm_ins *lpwm)
{
	int32_t ret = LPWM_RET_OK;
	struct resource *lpwm_res = NULL;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct device_node *node = NULL;

	lpwm_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (lpwm_res == NULL) {
		vio_err("%s Platform get resource failed\n", __func__);
		return -ENODEV;
	}

	lpwm->base = devm_ioremap_resource(&pdev->dev, lpwm_res);
	if (IS_ERR(lpwm->base)) {
		vio_err("%s Ioremap resource failed\n", __func__);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		return PTR_ERR(lpwm->base);
	}

	node = pdev->dev.of_node;
	lpwm->dev_idx = of_alias_get_id(node, "lpwm");
	if (lpwm->dev_idx < 0) {
		vio_err("[lpwm%d]%s Unable to get alias id\n", lpwm->dev_idx, __func__);
		return lpwm->dev_idx;
	}
	snprintf(lpwm->name, sizeof(lpwm->name), "%s%d", LPWM_NAME, lpwm->dev_idx % 10);

	// qnx not implement pinctrl now
	ret = lpwm_get_pinctrl(&pdev->dev, lpwm);
	if (ret != LPWM_RET_OK)
		return ret;

	lpwm->irq = irq_of_parse_and_map(node, 0);
	if (lpwm->irq == 0u) {
		vio_err("[lpwm%d]%s Irq map failed\n", lpwm->dev_idx, __func__);
		return -EINVAL;
	}

	ret = devm_request_irq(&pdev->dev, lpwm->irq, lpwm_irq_handler, IRQF_SHARED,
			       lpwm->name, (void *)lpwm);
	if (ret != 0) {
		vio_err("[lpwm%d]%s Unable to request irq\n", lpwm->dev_idx, __func__);
		return ret;
	}

	ret = of_property_read_u32_array(node, "channel", lpwm->valid_chn, 4);
	if (ret < 0) {
		vio_err("[lpwm%d]%s Unable to get valid channel\n", lpwm->dev_idx, __func__);
		return ret;
	}

	osal_timer_init(&lpwm->swtrigger_timer, swtig_timer_func, (void*)&lpwm->swtrigger_timer);

	osal_mutex_init(&lpwm->con_lock);
	lpwm->utype = INIT_STATE;
	// qnx not support pwm chip now
	lpwm->chip.dev = &pdev->dev;
	lpwm->chip.ops = &pwm_lite_ops;
	lpwm->chip.npwm = LPWM_CNUM;
	lpwm->chip.base = -1;

	return ret;
}
static int lpwm_chip_cdev_create(struct hobot_lpwm_ins *lpwm)
{
	int ret = LPWM_RET_OK;
	struct lpwm_chip_cdev *lpwm_cdev = NULL;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	lpwm_cdev = (struct lpwm_chip_cdev *)
		osal_kmalloc(sizeof(struct lpwm_chip_cdev), 0);
	if (NULL == lpwm_cdev) {
		vio_err("[lpwm%d]%s Kmalloc for lpwm_cdev fail\n", lpwm->dev_idx, __func__);
		return -ENOMEM;
	}
	memset(lpwm_cdev, 0, sizeof(struct lpwm_chip_cdev));

	lpwm_cdev->lpwm = lpwm;
	//lpwm_cdev->dev = lpwm->osctx.chip.dev;
	snprintf(lpwm_cdev->name, sizeof(lpwm_cdev->name),
		 "%s%d", LPWM_NAME, lpwm->dev_idx);

	ret = qnx_drv_register_ops_unlocked(&lpwm_cdev->chip_cdev, lpwm_cdev->name, 0, &lpwm_cdev_ops);
	if (ret < 0) {
		vio_err("register drv ops failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason 15_1_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_02
		goto err_unregister;
	}
	lpwm->lpwm_cdev = lpwm_cdev;

	return ret;
err_unregister:
	qnx_drv_unregister(&lpwm_cdev->chip_cdev);
	osal_kfree(lpwm_cdev);
	lpwm_cdev = NULL;
	return ret;
}

static ssize_t lpwm_interrupt_show(struct device *dev,
				   struct device_attribute *attr , char *buf)
{
	int32_t len;
	uint32_t val;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm = (struct hobot_lpwm_ins *)dev_get_drvdata(dev);

	lpwm_interrupt_read(lpwm->base, &val);

	if(val == 0u) {
		len = snprintf(buf, LPWM_ATTR_MAX_SIZE, "LPWM-%d: Interrupt disable.\n",
			       lpwm->dev_idx);
	} else {
		len = snprintf(buf, LPWM_ATTR_MAX_SIZE, "LPWM-%d: Interrupt enable.\n",
			       lpwm->dev_idx);
	}
	return (ssize_t)len;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static ssize_t lpwm_interrupt_store(struct device *dev, struct device_attribute *attr,
				    const char *buf, size_t count)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm = (struct hobot_lpwm_ins *)dev_get_drvdata(dev);
	uint32_t token;

	(void)sscanf(buf, "%u", &token);
	lpwm_interrupt_config(lpwm->base, token);
	if (token == 0u) {
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		vio_dbg("[lpwm%d]%s Interrupt disabled.\n", lpwm->dev_idx, __func__);
	} else {
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		vio_dbg("[lpwm%d]%s Interrupt enabled.\n", lpwm->dev_idx, __func__);
	}

	return (ssize_t)count;
}
//static DEVICE_ATTR_RW(lpwm_interrupt);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason 20_7_01
static DEVICE_ATTR(lpwm_interrupt, 0660, lpwm_interrupt_show, lpwm_interrupt_store);

static ssize_t lpwm_config_info_show(struct device *dev,
				     struct device_attribute *attr , char *buf)
{
	int32_t len;
	uint32_t i;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm = (struct hobot_lpwm_ins *)dev_get_drvdata(dev);
	lpwm_chn_attr_t *config = (lpwm_chn_attr_t *)&lpwm->lpwm_attr;
	char utype[3][12] = {"NONE", "CAMSYS", "BACKLIGHT"};

	len = snprintf(buf, LPWM_ATTR_MAX_SIZE,
		       "core\tsource\toffset\tperiod\tduty_time\tthreshold\tadjust_step\toccupied\n");
	for (i = 0; i < LPWM_CNUM; i++) {
		len += snprintf(&buf[len], LPWM_ATTR_MAX_SIZE,
				"%u\t%d\t%u\t%u\t%u\t%u\t%u\t%s\n",
				i, config[i].trigger_source, config[i].offset,
				config[i].period, config[i].duty_time,
				config[i].threshold, config[i].adjust_step,
				utype[lpwm->utype]);
	}

	return (ssize_t)len;
}
//static DEVICE_ATTR_RO(lpwm_config_info);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason 20_7_01
static DEVICE_ATTR(lpwm_config_info, 0660, lpwm_config_info_show, NULL);

static ssize_t trigger_source_show(struct device *dev,
				   struct device_attribute *attr , char *buf)
{
	int32_t len;

	len = snprintf(buf, LPWM_ATTR_MAX_SIZE, "0 -- AON RTC PPS  1 -- SGT 0\n");
	len += snprintf(&buf[len], LPWM_ATTR_MAX_SIZE, "2 -- SGT 1        3 -- SGT 2\n");
	len += snprintf(&buf[len], LPWM_ATTR_MAX_SIZE, "4 -- SGT 3        5 -- PAD 0\n");
	len += snprintf(&buf[len], LPWM_ATTR_MAX_SIZE, "6 -- PAD 1        7 -- PAD 2\n");
	len += snprintf(&buf[len], LPWM_ATTR_MAX_SIZE, "8 -- PAD 3        9 -- PCIE ETH\n");
	len += snprintf(&buf[len], LPWM_ATTR_MAX_SIZE, "10-- MCU ETH\n");

	return (ssize_t)len;
}

static ssize_t trigger_source_store(struct device *dev,
				    struct device_attribute *attr,
				    const char *buf, size_t count)
{
	int32_t ret = 0;
	uint32_t i, token;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_lpwm_ins *lpwm = (struct hobot_lpwm_ins *)dev_get_drvdata(dev);

	ret = sscanf(buf, "%u", &token);
	if (1 != ret){
		vio_err("%s get token failed\n", __func__);
		return -EINVAL;
	}
	if (token >= (uint32_t)LPWM_TRIG_SOURCE_MAX) {
		vio_err("%s Trigger source should be:\n" \
		"0 -- AON RTC PPS; 1 -- SGT 0\n" \
		"2 -- SGT 1;       3 -- SGT 2\n" \
		"4 -- SGT 3;       5 -- PAD 0\n" \
		"6 -- PAD 1;       7 -- PAD 2\n" \
		"8 -- PAD 3;       9 -- PCIE ETH\n" \
		"10-- MCU ETH\n", __func__);
		return -EINVAL;
	}

	lpwm_trigger_source_config(lpwm->base, token);
	osal_mutex_lock(&lpwm->con_lock);
	for (i = 0; i < LPWM_CNUM; i++) {
		lpwm->lpwm_attr[i].trigger_source = token;
	}
	osal_mutex_unlock(&lpwm->con_lock);

	return (ssize_t)count;
}
//static DEVICE_ATTR_RW(trigger_source);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason 20_7_01
static DEVICE_ATTR(trigger_source, 0660, trigger_source_show, trigger_source_store);
static struct attribute *debug_attributes[] = {
	&dev_attr_lpwm_interrupt.attr,
	&dev_attr_lpwm_config_info.attr,
	&dev_attr_trigger_source.attr,
	NULL,
};
static struct attribute_group lpwm_attr_group = {
	.attrs	= debug_attributes,
};
static int32_t lpwm_sysfs_create(struct platform_device *pdev, struct hobot_lpwm_ins *lpwm)
{
	int ret;
	struct kobject *kobj;
	kobj = &pdev->dev.kobj;
	kobj->dev = &pdev->dev;
	ret = snprintf(kobj->sfs.path, sizeof(kobj->sfs.path), "%s%d", SYSFS_PATH,lpwm->dev_idx);
	if (ret < 0)
		return -ENOMEM;
	ret = sysfs_create_group(&pdev->dev.kobj, &lpwm_attr_group);
	if (ret < 0)
		return -ENOMEM;
	return LPWM_RET_OK;
}

static int32_t lpwm_sysfs_remove(struct platform_device *pdev)
{
	sysfs_remove_group(&pdev->dev.kobj, &lpwm_attr_group);
	return LPWM_RET_OK;
}
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
struct cim_interface_ops cim_ops = {
	.cim_get_lpwm_timestamps = get_timestamp_null,
};

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Probe function
 * @param[in] *pdev: The pointer of platform_device
 * @retval <0: Failed
 * @retval 0: Success
 * @data_read None
 * @data_updated glpwm_chip: Global struct init
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_lpwm_probe(struct platform_device *pdev)
{
	struct hobot_lpwm_ins *lpwm;
	int32_t ret = LPWM_RET_OK;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	lpwm = (struct hobot_lpwm_ins *)osal_calloc(1, sizeof(struct hobot_lpwm_ins));
	if (IS_ERR(lpwm)) {
		vio_err("%s devm kzalloc failed\n", __func__);
		return -ENOMEM;
	}
	ret = lpwm_platform_init(pdev, lpwm);
	if (ret != LPWM_RET_OK) {
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return ret;
	}
	// qnx not support pwmchip framwork
	ret = pwmchip_add(&lpwm->chip);
	if (ret < 0) {
		vio_err("[lpwm%d]%s Add to Linux pwm chip failed\n", lpwm->dev_idx, __func__);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_irq;
	}

	ret = lpwm_sysfs_create(pdev, lpwm);
	if (ret < 0) {
		vio_err("[lpwm%d]%s Sysfs create failed\n", lpwm->dev_idx, __func__);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_pwm;
	}
	platform_set_drvdata(pdev, lpwm);
	ret = lpwm_chip_cdev_create(lpwm);
	if (ret != LPWM_RET_OK) {
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return ret;
	}
	glpwm_chip[lpwm->dev_idx] = lpwm;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_02
	lpwm->cim_cops = vio_get_callback_ops(&cim_ops, VIN_MODULE, COPS_9);
	vin_register_device_node(VIN_LPWM, &vin_lpwm_ops);

	vio_info("[lpwm%d]%s Probe success\n", lpwm->dev_idx, __func__);
	return ret;
err_free_pwm:
	pwmchip_remove(&lpwm->chip);
err_free_irq:
	osal_free((void *)lpwm);
	lpwm = NULL;
	return ret;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief hobot lpwm driver init function
 * @retval <0: Failed
 * @retval 0: Success
 * @data_read None
 * @data_updated glpwm_chip: Global struct init
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],	## violation reason 8_4_02
int hobot_lpwm_init(void)
{
	struct platform_device *pdev;

	pdev = qnx_drv_register_device(NULL, "hobot,hobot-lpwm", hobot_lpwm_probe);
	if (pdev == NULL) {
		vio_err("%s failed\n", __func__);
		return -ENODEV;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void hobot_lpwm_exit(void)
{
	uint32_t i;
	struct hobot_lpwm_ins *lpwm;
	for (i = 0; i < LPWM_INUM; i++)
	{
		if (glpwm_chip[i] == NULL)
			continue;
		lpwm = glpwm_chip[i];
		vio_info("[lpwm%d]%s Remove\n", lpwm->dev_idx, __func__);
		glpwm_chip[lpwm->dev_idx] = NULL;
		pwmchip_remove(&lpwm->chip);
		osal_free((void *)lpwm);
		lpwm = NULL;
	}
}
