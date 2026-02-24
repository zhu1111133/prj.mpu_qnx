/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifdef __linux__
#include <linux/component.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/ioport.h>
#include <linux/stddef.h>
#include <linux/suspend.h>
#include <linux/types.h>
#include <linux/of.h>
#include <linux/module.h>
#include <linux/sysfs.h>
#include <drm/drm_print.h>
#endif
#include "osal.h"

#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_tx_dphy_ops.h"
#include "hb_mipi_tx_dphy_debug.h"
#include "hobot_camsys_ops.h"

#define MIPI_DPHY_NAME		"mipi_tx_wrap_dphy"
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct hobot_mipi_tx_wrap_phy_s g_dphy;


static ssize_t fixed_lane_rate_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d", dphy->debug.param.tx_fixed_lane_rate);

	return len;
}

static ssize_t fixed_lane_rate_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &dphy->debug.param.tx_fixed_lane_rate);
	if (0 != ret) {
		dev_err(dev, "Invalid store.\n");
		return ret;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
static DEVICE_ATTR(fixed_lane_rate, 0660, fixed_lane_rate_show, fixed_lane_rate_store);

static ssize_t tx_shadow_control_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d", dphy->debug.param.tx_shadow_control);

	return len;
}

static ssize_t tx_shadow_control_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &dphy->debug.param.tx_shadow_control);
	if (0 != ret) {
		dev_err(dev, "Invalid store.\n");
		return ret;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
static DEVICE_ATTR(tx_shadow_control_show, 0660, tx_shadow_control_show, tx_shadow_control_store);

static ssize_t dsi_tx_shadow_control_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d", dphy->debug.param.dsi_tx_shadow_control);

	return len;
}

static ssize_t dsi_tx_shadow_control_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &dphy->debug.param.dsi_tx_shadow_control);
	if (0 != ret) {
		dev_err(dev, "Invalid store.\n");
		return ret;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
static DEVICE_ATTR(dsi_tx_shadow_control, 0660, dsi_tx_shadow_control_show, dsi_tx_shadow_control_store);

static ssize_t clkprepare_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d", dphy->debug.param.clkprepare);

	return len;
}

static ssize_t clkprepare_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &dphy->debug.param.clkprepare);
	if (0 != ret) {
		dev_err(dev, "Invalid store.\n");
		return ret;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
static DEVICE_ATTR(clkprepare, 0660, clkprepare_show, clkprepare_store);

static ssize_t clkzero_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d", dphy->debug.param.clkzero);

	return len;
}

static ssize_t clkzero_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &dphy->debug.param.clkzero);
	if (0 != ret) {
		dev_err(dev, "Invalid store.\n");
		return ret;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
static DEVICE_ATTR(clkzero, 0660, clkzero_show, clkzero_store);

static ssize_t dataprepare_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d", dphy->debug.param.dataprepare);

	return len;
}

static ssize_t dataprepare_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &dphy->debug.param.dataprepare);
	if (0 != ret) {
		dev_err(dev, "Invalid store.\n");
		return ret;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
static DEVICE_ATTR(dataprepare, 0660, dataprepare_show, dataprepare_store);

static ssize_t datazero_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t len = 0;

	len = snprintf(buf, PAGE_SIZE, "%d", dphy->debug.param.datazero);

	return len;
}

static ssize_t datazero_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *dphy = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = kstrtouint(buf, 10, &dphy->debug.param.datazero);
	if (0 != ret) {
		dev_err(dev, "Invalid store.\n");
		return ret;
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
static DEVICE_ATTR(datazero, 0660, datazero_show, datazero_store);

static struct attribute *debug_attributes[] = {
	&dev_attr_fixed_lane_rate.attr,
	&dev_attr_tx_shadow_control_show.attr,
	&dev_attr_dsi_tx_shadow_control.attr,
	&dev_attr_clkprepare.attr,
	&dev_attr_clkzero.attr,
	&dev_attr_dataprepare.attr,
	&dev_attr_datazero.attr,
	NULL,
};

static struct attribute_group debug_attr_group = {
	.attrs	= debug_attributes,
};

static s32 mipi_tx_dphy_sysfs_create(struct device *dev)
{
    s32 ret;

	ret = sysfs_create_group(&dev->kobj, &debug_attr_group);
	if (ret < 0)
		MIPI_ERR("create debugfs failed (%d)\n", ret);

    return ret;
}

static void mipi_tx_dphy_sysfs_destroy(struct device *dev)
{
    sysfs_remove_group(&dev->kobj, &debug_attr_group);
}

#ifdef __linux__
static int32_t hobot_mipi_tx_dphy_bind(struct device *dev, struct device *master,
				      void *data)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	dev_dbg(dev, "hobot mipi tx dphy bind.\n");

	return 0;
}

static void hobot_mipi_tx_dphy_unbind(struct device *dev, struct device *master,
				      void *data)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	dev_dbg(dev, "hobot mipi tx dphy unbind.\n");
}


static const struct component_ops hobot_mipi_tx_dphy_ops = {
	.bind = hobot_mipi_tx_dphy_bind,
	.unbind = hobot_mipi_tx_dphy_unbind,
};
#endif
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hobot_mipi_tx_dphy_reg_init(struct platform_device *pdev, struct hobot_mipi_tx_wrap_phy_s *dphy)
{
	struct resource *res;
#if defined (__linux__)
	struct device *dev = &pdev->dev;
#endif
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);

	if (NULL != res) {
#if defined (__linux__)
		dphy->regs = devm_ioremap(dev, res->start, resource_size(res));
#else
		dphy->regs = devm_ioremap_resource(&pdev->dev, res);
#endif
		if ( IS_ERR_OR_NULL(dphy->regs)) {
			dphy->regs = NULL;
		}
	}
}


int32_t hobot_mipi_tx_dphy_register(int32_t type, struct hobot_mipi_tx_dphy_state *state)
{
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl_state = NULL;
	int32_t port;

	if (NULL == state) {
		return  -EINVAL;
	}

	port = state->ctrl_port;
	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		dev_err(state->ctrl_dev, "type%d out of range.\n", type);
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		dev_err(state->ctrl_dev, "port%d out of range.\n", port);
		return  -ERANGE;
	}
	tx_phy = &g_dphy;
	ctrl_state = &tx_phy->ctrl_state[port][type];
	if (0u != ctrl_state->reged) {
		dev_err(state->ctrl_dev, "DPHY already register.\n");
		return  -EFAULT;
	}
	memset((void *)(ctrl_state), 0, sizeof(struct hobot_mipi_tx_dphy_state));
	memcpy(ctrl_state, state, sizeof(struct hobot_mipi_tx_dphy_state));

	ctrl_state->reged = 1U;

	return  0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_register);

int32_t hobot_mipi_tx_dphy_unregister(int32_t type, int32_t port)
{
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl_state = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}
	tx_phy = &g_dphy;
	ctrl_state = &tx_phy->ctrl_state[port][type];
	memset((void *)(ctrl_state), 0, sizeof(struct hobot_mipi_tx_dphy_state));

	return  0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_unregister);

int32_t hobot_mipi_tx_dphy_configure(int32_t type, int32_t port, int16_t mipiclk, int16_t lane, int16_t settle)
{
	uint64_t flags;
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;
	struct hobot_mipi_tx_dphy_cfg cfg = {0};

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;
	ops = tx_phy->ops;
	if (NULL == ops || NULL == ops->init) {
#ifdef __linux__
		dev_err(tx_phy->dev, "hw ops is NULL.\n");
#else
		MIPI_ERR("hw ops is NULL.\n");
#endif
		return  -EFAULT;
	}

	ctrl = &tx_phy->ctrl_state[port][type];
	cfg.lanemode = (uint16_t)lane;
	cfg.mipiclk = (uint16_t)mipiclk;
	cfg.settle = (uint16_t)settle;
	osal_spin_lock_irqsave(&tx_phy->lock, &flags);
	ret = ops->init(ctrl, &cfg, tx_phy->regs);
	osal_spin_unlock_irqrestore(&tx_phy->lock, &flags);
	if (0 != ret) {
		dev_err(tx_phy->dev, "init failed[%d].\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_configure);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_tx_dphy_reset(int32_t type, int32_t port)
{
	uint64_t flags;
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;
	ops = tx_phy->ops;
	if (NULL == ops || NULL == ops->reset) {
		dev_err(tx_phy->dev, "hw ops is NULL.\n");
		return  -EFAULT;
	}

	ctrl = &tx_phy->ctrl_state[port][type];
	osal_spin_lock_irqsave(&tx_phy->lock, &flags);
	ret = ops->reset(ctrl);
	osal_spin_unlock_irqrestore(&tx_phy->lock, &flags);
	if (0 != ret) {
		dev_err(tx_phy->dev, "reset failed[%d].\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_reset);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hobot_mipi_tx_dphy_set_freqrange(int32_t type, int32_t port, int32_t region, int32_t value)
{
	uint64_t flags;
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;
	ops = tx_phy->ops;
	if (NULL == ops || NULL == ops->set_freqrange) {
		dev_err(tx_phy->dev, "hw ops is NULL.\n");
		return  -EFAULT;
	}

	ctrl = &tx_phy->ctrl_state[port][type];
	osal_spin_lock_irqsave(&tx_phy->lock, &flags);
	ret = ops->set_freqrange(ctrl, tx_phy->regs, region, value);
	osal_spin_unlock_irqrestore(&tx_phy->lock, &flags);
	if (0 != ret) {
		dev_err(tx_phy->dev, "set_freqrange failed[%d].\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_set_freqrange);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hobot_mipi_tx_dphy_get_freqrange(int32_t type, int32_t port, int32_t region)
{
	uint64_t flags;
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;
	ops = tx_phy->ops;
	if (NULL == ops || NULL == ops->get_freqrange) {
		dev_err(tx_phy->dev, "hw ops is NULL.\n");
		return  -EFAULT;
	}

	ctrl = &tx_phy->ctrl_state[port][type];

	osal_spin_lock_irqsave(&tx_phy->lock, &flags);
	ret = ops->get_freqrange(ctrl, tx_phy->regs, region);
	osal_spin_unlock_irqrestore(&tx_phy->lock, &flags);
	if (ret < 0) {
		dev_err(tx_phy->dev, "get_freqrange failed[%d].\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_get_freqrange);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hobot_mipi_tx_dphy_set_lanemode(int32_t type, int32_t port, int32_t value)
{
	uint64_t flags;
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;
	ops = tx_phy->ops;
	if (NULL == ops || NULL == ops->set_lanemode) {
		dev_err(tx_phy->dev, "hw ops is NULL.\n");
		return  -EFAULT;
	}

	ctrl = &tx_phy->ctrl_state[port][type];

	osal_spin_lock_irqsave(&tx_phy->lock, &flags);
	ret = ops->set_lanemode(type, port, value);
	osal_spin_unlock_irqrestore(&tx_phy->lock, &flags);
	if (ret < 0) {
		dev_err(tx_phy->dev, "set_lanemode failed[%d].\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_set_lanemode);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hobot_mipi_tx_dphy_get_lanemode(int32_t type, int32_t port)
{
	uint64_t flags;
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;
	ops = tx_phy->ops;
	if (NULL == ops || NULL == ops->get_lanemode) {
		dev_err(tx_phy->dev, "hw ops is NULL.\n");
		return  -EFAULT;
	}

	ctrl = &tx_phy->ctrl_state[port][type];

	osal_spin_lock_irqsave(&tx_phy->lock, &flags);
	ret = ops->get_lanemode(type, port);
	osal_spin_unlock_irqrestore(&tx_phy->lock, &flags);
	if (ret < 0) {
		dev_err(tx_phy->dev, "get_lanemode failed[%d].\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_get_lanemode);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_tx_dphy_wait_srcal(int32_t type, int32_t port)
{
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;
	ops = tx_phy->ops;
	if (NULL == ops || NULL == ops->wait_srcal) {
		dev_err(tx_phy->dev, "hw ops is NULL.\n");
		return  -EFAULT;
	}

	ctrl = &tx_phy->ctrl_state[port][type];

	ret = ops->wait_srcal(ctrl);
	if (0 != ret) {
		dev_err(tx_phy->dev, "wait slewrate calibration failed[%d].\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_wait_srcal);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hobot_mipi_tx_dphy_pll_fusa_ctrl(int32_t port, uint32_t enable)
{
	camsys_get_cmm_txpll_mission2_stats(1U);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	camsys_set_cmm_txpll_mission2_mask(port, enable);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hobot_mipi_tx_dphy_pll_fusa_ctrl);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
uint8_t hobot_mipi_tx_dphy_testdata_read(int32_t type, int32_t port, uint16_t testcode)
{
	int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return  -ERANGE;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return  -ERANGE;
	}

	tx_phy = &g_dphy;

	ret = mipi_tx_dphy_testdata_read(tx_phy->regs, testcode);

	return ret;
}

void hobot_mipi_tx_dphy_testdata(int32_t type, int32_t port, uint16_t testcode, uint8_t testdata)
{
		int32_t ret = 0;
	struct hobot_mipi_tx_wrap_phy_s *tx_phy = NULL;
	struct hobot_mipi_tx_dphy_state *ctrl = NULL;
	struct hobot_mipi_tx_dphy_hw_ops *ops = NULL;

	if (!TYPE_IS_OK(type, MIPI_CTRL_MAX_NUM)) {
		return ;
	}
	if (!PORT_IS_OK(port, MIPI_TX_DPHY_MAX_NUM)) {
		return ;
	}

	tx_phy = &g_dphy;

	mipi_tx_dphy_testdata(tx_phy->regs, testcode, testdata);
}
#endif
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_tx_dphy_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct device *dev = &pdev->dev;
	struct hobot_mipi_tx_wrap_phy_s *tx_dphy;

	tx_dphy = &g_dphy;
	tx_dphy->dev = dev;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&tx_dphy->lock);
	tx_dphy->ops = &mipi_tx_dphy_hw_ops;
	hobot_mipi_tx_dphy_reg_init(pdev, tx_dphy);
	if (NULL == tx_dphy->regs) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		dev_dbg(dev, "Get iomem failed.\n");
		return  -ENOMEM;
	}
	platform_set_drvdata(pdev, (void*)(tx_dphy));

	tx_dphy->debugfs = mipi_tx_dphy_create_debugfs(&tx_dphy->debug);
	if (NULL == tx_dphy->debugfs) {
		dev_err(dev, "tx_dphy create debugfs failed(%d)", ret);
		ret = -EFAULT;
		return ret;
	}

#ifdef __linux__
	component_add(dev, &hobot_mipi_tx_dphy_ops);
#endif

	ret = mipi_tx_dphy_sysfs_create(dev);
	if (ret != 0) {
		dev_err(dev, "tx_dphy create sysfs failed(%d)", ret);
		ret = -EFAULT;
		return ret;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	dev_dbg(dev, "MIPI TX DPHY probe.\n");

	return ret;
}
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_mipi_tx_dphy_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_mipi_tx_wrap_phy_s *tx_dphy = dev_get_drvdata(dev);

#ifdef __linux__
	component_del(dev, &hobot_mipi_tx_dphy_ops);
#endif

	mipi_tx_dphy_sysfs_destroy(dev);
	debugfs_remove(tx_dphy->debugfs);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	dev_dbg(dev, "MIPI TX DPHY remove.\n");

	return 0;
}
#ifdef __linux__
static const struct of_device_id hobot_mipi_dphy_match[] = {
	{.compatible = "hobot,tx-wrap-dphy"},
	{},
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hobot_mipi_dphy_match);

struct platform_driver hobot_mipi_tx_dphy_driver = {
	.probe 		= hobot_mipi_tx_dphy_probe,
	.remove 	= hobot_mipi_tx_dphy_remove,
	.driver		= {
		.of_match_table = hobot_mipi_dphy_match,
		.name		= MIPI_DPHY_NAME,
	},
};

// static int32_t __init hobot_mipi_dphy_module_init(void)
// {
// 	int32_t ret;

// 	ret = platform_driver_register(&hobot_mipi_tx_dphy_driver);

// 	return ret;
// }

// static void __exit hobot_mipi_dphy_module_exit(void)
// {
// 	platform_driver_unregister(&hobot_mipi_tx_dphy_driver);
// }

// module_init(hobot_mipi_dphy_module_init)
// module_exit(hobot_mipi_dphy_module_exit)

MODULE_DESCRIPTION("Hobot DPHY Driver");
MODULE_AUTHOR("Ye Yuxin <yuxin.ye@horizon.cc>");
MODULE_LICENSE("GPL");
#endif
