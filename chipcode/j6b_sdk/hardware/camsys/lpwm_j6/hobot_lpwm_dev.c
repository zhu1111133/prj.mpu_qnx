/****************************************************************
 ****                    COPYRIGHT NOTICE                    ****
 ****            Copyright      2023 Horizon Robotics, Inc.  ****
 ****                    All rights reserved.                ****
 ****************************************************************/


#if defined __linux__
#include <linux/clk.h>
#include <linux/err.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/reset.h>
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/pinctrl/consumer.h>
#include <linux/ioctl.h>
#include <linux/device.h>
#include <linux/string.h>
#include <linux/mutex.h>
#include <linux/hrtimer.h>
#include <linux/of.h>
#elif defined __QNX__
#include "pinctrl-client.h"
#endif

#include "hobot_dev_vin_node.h"
#include "hobot_lpwm_hw_reg.h"
#include "hobot_lpwm_ops.h"
#include "hobot_lpwm_dev.h"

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
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason 11_5_02 SYSSW_V_11.5_02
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

/* probe functions */
/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Reset of peripheral
 * @param[in] *pdev: The pointer of platform_device
 * @retval <0: Error
 * @retval 0: Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
#if 0
static int32_t lpwm_reset_peri(const struct platform_device *pdev)
{
	struct device_node *node = pdev->dev.of_node;
	struct reset_control *lpwm_reset_control = NULL;
	int32_t ret = LPWM_RET_OK;

	lpwm_reset_control = of_reset_control_array_get_exclusive(node);
//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(lpwm_reset_control)) {
		vio_err(NULL, "Get reset control fail\n");
		return PTR_ERR(lpwm_reset_control);
	}

	ret = reset_control_assert(lpwm_reset_control);
	if (ret != 0) {
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_put;
	}
	osal_msleep(1);
	ret = reset_control_deassert(lpwm_reset_control);
	if (ret != 0) {
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_put;
	}
err_put:
	reset_control_put(lpwm_reset_control);
	return ret;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Preinit of lpwm
 * @param[in] *pdev: The pointer of platform_device
 * @param[in] *lpwm: The pointer of lpwm instance
 * @retval <0: Error
 * @retval 0: Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t lpwm_preinit(struct platform_device *pdev, struct hobot_lpwm_ins *lpwm)
{
	int32_t ret = LPWM_RET_OK;

	ret = lpwm_reset_peri(pdev);
	if (ret != LPWM_RET_OK) {
		vio_err("%s Reset failed\n", __func__);
		return ret;
	}

	lpwm->lpwm_clk = devm_clk_get(&pdev->dev, "lpwm_clk");
//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(lpwm->clk)) {
		vio_err("%s Clock not found\n", __func__);
		return PTR_ERR(lpwm->clk);
	}

	ret = clk_prepare_enable(lpwm->lpwm_clk);
	if (ret != 0) {
		vio_err("%s Enable lpwm clock fail\n", __func__);
		return ret;
	}

	return ret;
}
#endif

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Get pinstrl of lpwm
 * @param[in] *dev: The pointer of device
 * @param[in] *lpwm: The pointer of lpwm instance
 * @retval -ENODEV: Failed to get a pinctrl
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
	int32_t ret = LPWM_RET_OK;
#if defined __linux__
	lpwm->lpwm_pinctrl = devm_pinctrl_get(dev);
//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(lpwm->lpwm_pinctrl)) {
		vio_err("%s Get pinctrl fail\n", __func__);
		return -EINVAL;
	}

	lpwm->pins_default = pinctrl_lookup_state(lpwm->lpwm_pinctrl, "default");
//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR(lpwm->pins_default)) {
		vio_err("%s Get pinctrl state fail\n", __func__);
		return -EINVAL;
	}

	ret = pinctrl_select_state(lpwm->lpwm_pinctrl, lpwm->pins_default);
	if (ret != 0) {
		vio_err("%s Set pinctrl state fail\n", __func__);
		return ret;
	}
#elif defined __QNX__
	ret = devm_pinctrl_set(dev->of_node->index, "default");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (ret) {
		vio_err("lpwm pinctrl set error\n");
		return -EINVAL;
	}
#endif
	return ret;
}

static int32_t lpwm_set_ratio(struct device *dev, struct hobot_lpwm_ins *lpwm)
{
	int32_t ret = LPWM_RET_OK;
	uint64_t clk_freq = 0u;
	uint32_t ratio;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct device_node *node = NULL;
	node = dev->of_node;
	lpwm->lpwm_clk = devm_clk_get(dev, "lpwm_clk");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(lpwm->lpwm_clk)) {
		ret = of_property_read_u32(node, "clock-frequency", (uint32_t *)&clk_freq);
		if (ret != 0) {
			vio_info("Skip! lpwm %d use default ratio\n", lpwm->dev_idx);
			ret = LPWM_RET_OK;
		}
	} else {
		clk_freq = clk_get_rate(lpwm->lpwm_clk);
	}
	if (clk_freq) {
		ratio = (uint32_t)clk_freq / LPWM_MHZ_DIV;
		lpwm_div_ratio_config(lpwm->base, ratio);
	}
	return ret;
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
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	lpwm_interrupt_state_clear(lpwm->base);
#endif
	return IRQ_HANDLED;
}


//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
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
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		return PTR_ERR(lpwm->base);
	}

	node = pdev->dev.of_node;
	lpwm->dev_idx = of_alias_get_id(node, "lpwm");
	if (lpwm->dev_idx < 0) {
		vio_err("[lpwm%d]%s Unable to get alias id\n", lpwm->dev_idx, __func__);
		return lpwm->dev_idx;
	}
	(void)snprintf(lpwm->name, sizeof(lpwm->name), "%s%d", LPWM_NAME, lpwm->dev_idx);

	ret = lpwm_get_pinctrl(&pdev->dev, lpwm);
	if (ret != LPWM_RET_OK)
		return ret;

	ret = lpwm_set_ratio(&pdev->dev, lpwm);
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
	lpwm->chip.dev = &pdev->dev;
	lpwm->chip.ops = &pwm_lite_ops;
	lpwm->chip.npwm = LPWM_CNUM;
	lpwm->chip.base = -1;

	return ret;
}

/* sysfs node attr functions*/
static ssize_t lpwm_interrupt_show(struct device *dev,
				   struct device_attribute *attr , char *buf)
{
	int32_t len;
	uint32_t val;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm = (struct hobot_lpwm_ins *)dev_get_drvdata(dev);

	lpwm_interrupt_read(lpwm->base, &val);

	if(val == 0u) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(buf, LPWM_ATTR_MAX_SIZE, "LPWM-%d: Interrupt disable.\n",
			       lpwm->dev_idx);
	} else {
		//coverity[cert_err33_c_violation:SUPPRESS]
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
DEVICE_ATTR_RW(lpwm_interrupt);

static ssize_t lpwm_config_info_show(struct device *dev,
				     struct device_attribute *attr , char *buf)
{
	int32_t len;
	uint32_t i;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm = (struct hobot_lpwm_ins *)dev_get_drvdata(dev);
	lpwm_chn_attr_t *config = (lpwm_chn_attr_t *)&lpwm->lpwm_attr;
	char utype[3][12] = {"NONE", "CAMSYS", "BACKLIGHT"};

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(buf, LPWM_ATTR_MAX_SIZE,
		       "core\tsource\toffset\tperiod\tduty_time\tthreshold\tadjust_step\toccupied\n");
	for (i = 0; i < LPWM_CNUM; i++) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len += snprintf(&buf[len], LPWM_ATTR_MAX_SIZE,
				"%u\t%d\t%u\t%u\t%u\t%u\t%u\t%s\n",
				i, config[i].trigger_source, config[i].offset,
				config[i].period, config[i].duty_time,
				config[i].threshold, config[i].adjust_step,
				utype[lpwm->utype]);
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
DEVICE_ATTR_RO(lpwm_config_info);

static ssize_t trigger_source_show(struct device *dev,
				   struct device_attribute *attr , char *buf)
{
	int32_t len;

	//coverity[cert_err33_c_violation:SUPPRESS]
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
DEVICE_ATTR_RW(trigger_source);

#ifdef __linux__
static int32_t lpwm_sysfs_create(struct platform_device *pdev)
{
	if (sysfs_create_file(&pdev->dev.kobj, &dev_attr_lpwm_interrupt.attr))
		return -ENOMEM;
	if (sysfs_create_file(&pdev->dev.kobj, &dev_attr_lpwm_config_info.attr))
		return -ENOMEM;
	if (sysfs_create_file(&pdev->dev.kobj, &dev_attr_trigger_source.attr))
		return -ENOMEM;
	return LPWM_RET_OK;
}

static int32_t lpwm_sysfs_remove(struct platform_device *pdev)
{
	sysfs_remove_file(&pdev->dev.kobj, &dev_attr_lpwm_interrupt.attr);
	sysfs_remove_file(&pdev->dev.kobj, &dev_attr_trigger_source.attr);
	sysfs_remove_file(&pdev->dev.kobj, &dev_attr_lpwm_config_info.attr);

	return LPWM_RET_OK;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
const struct file_operations lpwm_cdev_ops = {
	.owner          = THIS_MODULE,
	.open           = lpwm_chip_open,
	.release        = lpwm_chip_release,
	.unlocked_ioctl = lpwm_chip_ioctl,
	.compat_ioctl   = lpwm_chip_ioctl,
};

#ifdef __linux__
static struct class hobot_lpwm_class = {
	.name = "hobot-lpwm",
	.owner = THIS_MODULE,
};

static int lpwm_chip_cdev_create(struct hobot_lpwm_ins *lpwm)
{
	int ret = LPWM_RET_OK;
	struct device *devf = NULL;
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
	lpwm_cdev->dev = lpwm->chip.dev;
	(void)snprintf(lpwm_cdev->name, sizeof(lpwm_cdev->name),
		 "%s%d", LPWM_NAME, lpwm->dev_idx);

	ret = alloc_chrdev_region(&lpwm_cdev->devt, 0, 1, lpwm_cdev->name);
	if (ret < 0) {
		vio_err("[lpwm%d]%s Alloc chrdev region fail, ret-%d\n", lpwm->dev_idx, __func__, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		goto err_free;
	} else {
		lpwm_cdev->major = MAJOR(lpwm_cdev->devt);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason SYSSW_V_10.4_01
		lpwm_cdev->minor = MINOR(lpwm_cdev->devt);
	}

	cdev_init(&lpwm_cdev->chip_cdev, &lpwm_cdev_ops);
	lpwm_cdev->chip_cdev.owner = THIS_MODULE;

	ret = cdev_add(&lpwm_cdev->chip_cdev, lpwm_cdev->devt, 1);
	if (ret) {
		vio_err("[lpwm%d]%s Add cdev fail, ret-%d\n", lpwm->dev_idx, __func__, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason SYSSW_V_15.1_01
		goto err_unregister;
	}

	devf = device_create(&hobot_lpwm_class, NULL,
			     lpwm_cdev->devt, NULL, lpwm_cdev->name);
	if (IS_ERR(devf)) {
		vio_err("[lpwm%d]%s Device create fail\n", lpwm->dev_idx, __func__);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason SYSSW_V_10.3_01
		ret = PTR_ERR(devf);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_del;
	}
	lpwm->lpwm_cdev = lpwm_cdev;

	return ret;
err_del:
	cdev_del(&lpwm_cdev->chip_cdev);
err_unregister:
	unregister_chrdev_region(lpwm_cdev->devt, 1);
err_free:
	osal_kfree(lpwm_cdev);
	lpwm_cdev = NULL;
	return ret;
}
#endif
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

static uint64_t get_timestamp_null(uint32_t lpwm_chn)
{
	vio_info("%s Irq handled\n", __func__);
	return 0;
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hobot_lpwm_probe(struct platform_device *pdev)
{
	int32_t ret = LPWM_RET_OK;
	struct hobot_lpwm_ins *lpwm;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
#if defined __linux__
	lpwm = (struct hobot_lpwm_ins *)devm_kzalloc(&pdev->dev,
						     sizeof(struct hobot_lpwm_ins),
							 //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
						     GFP_KERNEL);
#elif defined __QNX__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	lpwm = (struct hobot_lpwm_ins *)osal_calloc(1, sizeof(struct hobot_lpwm_ins));
#endif
	if (lpwm == NULL) {
		vio_err("%s devm kzalloc failed\n", __func__);
		return -ENOMEM;
	}

#if 0
	ret = lpwm_preinit(pdev, lpwm);
	if (ret != LPWM_RET_OK) {
		return ret;
	}
#endif

	ret = lpwm_platform_init(pdev, lpwm);
	if (ret != LPWM_RET_OK) {
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_disable_clk;
	}

	ret = pwmchip_add(&lpwm->chip);
	if (ret < 0) {
		vio_err("[lpwm%d]%s Add to Linux pwm chip failed\n", lpwm->dev_idx, __func__);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_irq;
	}

#if defined __linux__
	ret = lpwm_sysfs_create(pdev);
#elif defined __QNX__
	ret = lpwm_sysfs_create(pdev, lpwm);
#endif
	if (ret < 0) {
		vio_err("[lpwm%d]%s Sysfs create failed\n", lpwm->dev_idx, __func__);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_pwm_chip;
	}

	platform_set_drvdata(pdev, lpwm);

	ret = lpwm_chip_cdev_create(lpwm);
	if (ret != LPWM_RET_OK) {
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_pwm_chip;
	}

	glpwm_chip[lpwm->dev_idx] = lpwm;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	lpwm->cim_cops = vio_get_callback_ops(&cim_ops, VIN_MODULE, COPS_9);
	vin_register_device_node(VIN_LPWM, &vin_lpwm_ops);

	vio_info("[lpwm%d]%s Probe success\n", lpwm->dev_idx, __func__);

	return ret;

err_free_pwm_chip:
	pwmchip_remove(&lpwm->chip);
err_free_irq:
	devm_free_irq(&pdev->dev, lpwm->irq, lpwm);
err_disable_clk:
	clk_disable_unprepare(lpwm->lpwm_clk);
	osal_kfree((void *)lpwm);
	lpwm = NULL;
	return ret;
}
#ifdef __linux__
/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Remove lpwm char dev
 * @param[in] *pdev: The pointer of lpwm device
 * @retval <0: Failed
 * @retval 0: Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static void lpwm_chip_cdev_remove(struct hobot_lpwm_ins *lpwm)
{
	struct lpwm_chip_cdev *lpwm_cdev = lpwm->lpwm_cdev;

	device_destroy(&hobot_lpwm_class, lpwm_cdev->devt);
	cdev_del(&lpwm_cdev->chip_cdev);
	unregister_chrdev_region(lpwm_cdev->devt, 1);

	osal_kfree(lpwm_cdev);
	lpwm_cdev = NULL;
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Lpwm remove from kernel
 * @param[in] *pdev: The pointer of lpwm device
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static void lpwm_kernel_remove(struct platform_device *pdev)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm =
		(struct hobot_lpwm_ins *)platform_get_drvdata(pdev);

	if (osal_timer_active(&lpwm->swtrigger_timer))
		osal_timer_stop(&lpwm->swtrigger_timer);

	lpwm_sysfs_remove(pdev);
	devm_free_irq(&pdev->dev, lpwm->irq, (void *)lpwm);
	pwmchip_remove(&lpwm->chip);
	lpwm_chip_cdev_remove(lpwm);

	// clk_disable_unprepare(lpwm->lpwm_clk);
}

/**
 * @NO{S10E05C01}
 * @ASIL{B}
 * @brief Remove function
 * @param[in] *pdev: The pointer of platform_device
 * @retval <0: Failed
 * @retval 0: Success
 * @data_read None
 * @data_updated glpwm_chip: Global struct pointer set to null
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_lpwm_remove(struct platform_device *pdev)
{
	int32_t ret = LPWM_RET_OK;
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_lpwm_ins *lpwm =
		(struct hobot_lpwm_ins *)platform_get_drvdata(pdev);

	lpwm_kernel_remove(pdev);
	glpwm_chip[lpwm->dev_idx] = NULL;

	vio_info("[lpwm%d]%s Remove success\n", lpwm->dev_idx, __func__);

	devm_kfree(&pdev->dev, (void *)lpwm);
	lpwm = NULL;
	return ret;
}

static const struct of_device_id hobot_lpwm_dt_ids[] = {
	{ .compatible = "hobot,hobot-lpwm", },
	{/***NULL****/ }
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hobot_lpwm_dt_ids);

static struct platform_driver hobot_lpwm_driver = {
	.driver = {
		.name = "hobot-lpwm",
		.of_match_table = hobot_lpwm_dt_ids,
	},
	.probe  = hobot_lpwm_probe,
	.remove = hobot_lpwm_remove,
};

static int32_t __init hobot_lpwm_init(void)
{
	int32_t ret;

	ret = class_register(&hobot_lpwm_class);
	if (ret < 0) {
		vio_err("%s class init failed\n", __func__);
		return ret;
	}
	return platform_driver_register(&hobot_lpwm_driver);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
late_initcall(hobot_lpwm_init);

static void __exit hobot_lpwm_exit(void)
{
	platform_driver_unregister(&hobot_lpwm_driver);
	class_unregister(&hobot_lpwm_class);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_exit(hobot_lpwm_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Li Ming <ming01.li@horizon.cc>");
MODULE_DESCRIPTION("HOBOT LPWM Driver");
#endif
