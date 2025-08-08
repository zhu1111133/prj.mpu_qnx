/*
 * pinctrl-hobot.c<uboot> --- Description
 *
 * Copyright (C) 2020, xudijian, all rights reserved.
 *
 * THE SOFTWARE.
 */

#include <asm/system.h>
#include <common.h>
#include <dm.h>
#include <dm/device_compat.h>
#include <dm/pinctrl.h>
#include <errno.h>
#include <linux/bug.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/kernel.h>
#include <linux/sizes.h>

#include "pinctrl-hobot.h"

#if CONFIG_IS_ENABLED(PINCONF)

static struct hobot_pincfg_type pintype_cfg[][PINCFG_MAX] = {
	[PINCONF_TYPE0] = {
		[PINCFG_SL] = PINCFG(true, BIT(7)),
		[PINCFG_ST] = PINCFG(true, BIT(6)),
		[PINCFG_PU] = PINCFG(true, BIT(5)),
		[PINCFG_PD] = PINCFG(true, BIT(4)),
		[PINCFG_IE] = PINCFG(true, BIT(3)),
		[PINCFG_DS] = PINCFG(true, GENMASK(2, 0)),
	},
	[PINCONF_TYPE1] = {
		[PINCFG_SL] = PINCFG(false, BIT(0)),
		[PINCFG_ST] = PINCFG(true, BIT(7)),
		[PINCFG_PU] = PINCFG(true, BIT(6)),
		[PINCFG_PD] = PINCFG(true, BIT(5)),
		[PINCFG_IE] = PINCFG(true, BIT(4)),
		[PINCFG_DS] = PINCFG(true, GENMASK(3, 0)),
	},
	[PINCONF_TYPE2] = {
		[PINCFG_SL] = PINCFG(true, BIT(8)),
		[PINCFG_ST] = PINCFG(true, BIT(7)),
		[PINCFG_PU] = PINCFG(true, BIT(6)),
		[PINCFG_PD] = PINCFG(true, BIT(5)),
		[PINCFG_IE] = PINCFG(true, BIT(4)),
		[PINCFG_DS] = PINCFG(true, GENMASK(2, 0)),
	},
	[PINCONF_TYPE3] = {
		[PINCFG_SL] = PINCFG(false, BIT(8)),
		[PINCFG_ST] = PINCFG(false, BIT(7)),
		[PINCFG_PU] = PINCFG(true, BIT(6)),
		[PINCFG_PD] = PINCFG(true, BIT(5)),
		[PINCFG_IE] = PINCFG(true, BIT(4)),
		[PINCFG_DS] = PINCFG(false, GENMASK(3, 0)),
	},
	[PINCONF_TYPE4] = {
		[PINCFG_SL] = PINCFG(false, BIT(0)),
		[PINCFG_ST] = PINCFG(false, BIT(0)),
		[PINCFG_PU] = PINCFG(true, BIT(6)),
		[PINCFG_PD] = PINCFG(true, BIT(5)),
		[PINCFG_IE] = PINCFG(true, BIT(4)),
		[PINCFG_DS] = PINCFG(false, GENMASK(3, 0)),
	},
};

static const struct pinconf_param conf_params[] = {
	{ "bias-bus-hold", PIN_CONFIG_BIAS_BUS_HOLD, 0 },
	{ "bias-disable", PIN_CONFIG_BIAS_DISABLE, 0 },
	{ "bias-high-impedance", PIN_CONFIG_BIAS_HIGH_IMPEDANCE, 0 },
	{ "bias-pull-up", PIN_CONFIG_BIAS_PULL_UP, 1 },
	{ "bias-pull-pin-default", PIN_CONFIG_BIAS_PULL_PIN_DEFAULT, 1 },
	{ "bias-pull-down", PIN_CONFIG_BIAS_PULL_DOWN, 1 },
	{ "drive-open-drain", PIN_CONFIG_DRIVE_OPEN_DRAIN, 0 },
	{ "drive-open-source", PIN_CONFIG_DRIVE_OPEN_SOURCE, 0 },
	{ "drive-push-pull", PIN_CONFIG_DRIVE_PUSH_PULL, 0 },
	{ "drive-strength", PIN_CONFIG_DRIVE_STRENGTH, 0 },
	{ "input-debounce", PIN_CONFIG_INPUT_DEBOUNCE, 0 },
	{ "input-disable", PIN_CONFIG_INPUT_ENABLE, 0 },
	{ "input-enable", PIN_CONFIG_INPUT_ENABLE, 1 },
	{ "input-schmitt", PIN_CONFIG_INPUT_SCHMITT, 0 },
	{ "input-schmitt-disable", PIN_CONFIG_INPUT_SCHMITT_ENABLE, 0 },
	{ "input-schmitt-enable", PIN_CONFIG_INPUT_SCHMITT_ENABLE, 1 },
	{ "low-power-disable", PIN_CONFIG_LOW_POWER_MODE, 0 },
	{ "low-power-enable", PIN_CONFIG_LOW_POWER_MODE, 1 },
	{ "output-disable", PIN_CONFIG_OUTPUT_ENABLE, 0 },
	{ "output-enable", PIN_CONFIG_OUTPUT_ENABLE, 1 },
	{ "output-high", PIN_CONFIG_OUTPUT, 1 },
	{ "output-low", PIN_CONFIG_OUTPUT, 0 },
	{ "power-source", PIN_CONFIG_POWER_SOURCE, 0 },
	{ "sleep-hardware-state", PIN_CONFIG_SLEEP_HARDWARE_STATE, 0 },
	{ "slew-rate", PIN_CONFIG_SLEW_RATE, 0 },
};
#endif

static const char *hobot_get_pin_name(struct udevice *pctldev, unsigned pin)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(pctldev);

	return pctrl->soc->pins[pin].name;
}

static int hobot_get_pins_count(struct udevice *pctldev)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(pctldev);

	return pctrl->soc->npins;
}

static int hobot_get_groups_count(struct udevice *pctldev)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(pctldev);

	return pctrl->soc->ngroups;
}

static const char *hobot_get_group_name(struct udevice *pctldev, unsigned group)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(pctldev);

	return pctrl->soc->groups[group].name;
}

static int hobot_get_functions_count(struct udevice *pctldev)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(pctldev);
	return pctrl->soc->nfunctions;
}

static const char *hobot_get_function_name(struct udevice *pctldev,
					   unsigned function)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(pctldev);

	return pctrl->soc->functions[function].name;
}

static int hobot_pinmux_group_set(struct udevice *pctldev, unsigned int group,
				  unsigned int function)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(pctldev);
	const struct hobot_pingroup *g;
	unsigned int val;
	int i;

	g = &pctrl->soc->groups[group];

	for (i = 0; i < PIN_MUX_NUM; i++) {
		if (g->funcs[i] == function)
			break;
	}

	if (WARN_ON(i == PIN_MUX_NUM))
		return -EINVAL;

	val = readl(pctrl->mux_regs + g->pmux_offset);
	val &= ~(PIN_MUX_MASK);
	val |= (i & PIN_MUX_MASK);
	writel(val, pctrl->mux_regs + g->pmux_offset);

	return 0;
}

static int hobot_get_pin_muxing(struct udevice *dev, unsigned int selector,
				char *buf, int size)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(dev);
	const struct hobot_pingroup *g;
	unsigned int mux_val, cfg_val, pwr_val;
	void *mux_reg, *cfg_reg, *pwr_reg;
	g = &pctrl->soc->groups[selector];
	mux_reg = pctrl->mux_regs + g->pmux_offset;
	cfg_reg = pctrl->conf_regs + g->pconf_offset;
	pwr_reg = pctrl->mux_regs + g->pwr_reg_offset;
	mux_val = readl(mux_reg);
	cfg_val = readl(cfg_reg);
	pwr_val = (readl(pwr_reg) >> g->pwr_bit_offset) & 0x1;
	snprintf(buf, size,
		 "type:%d, pwr:%d, mux(%8p: %x), cfg(%8p: %x), pwr(%8p: %x),",
		 g->pconf_type, g->pwr_fun, mux_reg, mux_val, cfg_reg, cfg_val,
		 pwr_reg, pwr_val);
	return 0;
}

static inline enum pin_config_param
pinconf_to_config_param(unsigned long config)
{
	return (enum pin_config_param)(config & 0xffUL);
}

static inline u32 pinconf_to_config_argument(unsigned long config)
{
	return (u32)((config >> 8) & 0xffffffUL);
}

#if CONFIG_IS_ENABLED(PINCONF)

static inline void hobot_pincfg_clearmask(struct hobot_pinctrl *p,
					  uint32_t type, uint32_t pincfg,
					  void *reg)
{
	struct hobot_pincfg_type *cfg = &pintype_cfg[type][pincfg];
	int32_t value;

	if (cfg->en == true) {
		value = readl(reg);
		value &= ~cfg->mask;
		writel(value, reg);

	} else {
		dev_dbg(p->dev, "%s: cfg %du not support, reg 0x%px\n",
			__FUNCTION__, pincfg, reg);
	}
}

static inline void hobot_pincfg_setmask(struct hobot_pinctrl *p, uint32_t type,
					uint32_t pincfg, void *reg,
					uint32_t arg)
{
	struct hobot_pincfg_type *cfg = &pintype_cfg[type][pincfg];
	uint32_t value;

	if (cfg->en == true) {
		value = readl(reg);
		value &= ~cfg->mask;
		writel(value | (arg << (ffs(cfg->mask) - 1)), reg);
	} else {
		dev_dbg(p->dev, "%s: cfg %du not support, reg 0x%px\n",
			__FUNCTION__, pincfg, reg);
	}
}

/*code review E1: write register no necessary return*/
static void hobot_pinconf_set_low_power(struct hobot_pinctrl *pctrl,
					const struct hobot_pingroup *group,
					uint32_t arg)
{
	uint32_t pwr_val;
	void *pwr_reg;

	pwr_reg = pctrl->mux_regs + group->pwr_reg_offset;

	if (group->pwr_fun) {
		pwr_val = readl(pwr_reg);
		pwr_val &= ~((uint32_t)0x1u << group->pwr_bit_offset);
		pwr_val |= (arg << group->pwr_bit_offset);
		writel(pwr_val, pwr_reg);
	} else {
		dev_dbg(pctrl->dev, "%s: power is not support\n", __FUNCTION__);
	}
}

static int32_t hobot_pinconf_set_param(struct hobot_pinctrl *pctrl,
				       const struct hobot_pingroup *g,
				       uint32_t param, void *reg, uint32_t arg)
{
	int32_t ret = 0;
	switch (param) {
	case (uint32_t)PIN_CONFIG_BIAS_DISABLE:
		hobot_pincfg_clearmask(pctrl, g->pconf_type, PINCFG_PD, reg);
		hobot_pincfg_clearmask(pctrl, g->pconf_type, PINCFG_PU, reg);
		break;
	case (uint32_t)PIN_CONFIG_BIAS_PULL_DOWN:
		hobot_pincfg_setmask(pctrl, g->pconf_type, PINCFG_PD, reg, arg);
		hobot_pincfg_clearmask(pctrl, g->pconf_type, PINCFG_PU, reg);
		break;
	case (uint32_t)PIN_CONFIG_BIAS_PULL_UP:
		hobot_pincfg_clearmask(pctrl, g->pconf_type, PINCFG_PD, reg);
		hobot_pincfg_setmask(pctrl, g->pconf_type, PINCFG_PU, reg, arg);
		break;
	case (uint32_t)PIN_CONFIG_DRIVE_STRENGTH:
		hobot_pincfg_setmask(pctrl, g->pconf_type, PINCFG_DS, reg, arg);
		break;
	case (uint32_t)PIN_CONFIG_INPUT_ENABLE:
		hobot_pincfg_setmask(pctrl, g->pconf_type, PINCFG_IE, reg, arg);
		break;
	case (uint32_t)PIN_CONFIG_INPUT_SCHMITT_ENABLE:
		hobot_pincfg_setmask(pctrl, g->pconf_type, PINCFG_ST, reg, arg);
		break;
	case (uint32_t)PIN_CONFIG_SLEW_RATE:
		hobot_pincfg_setmask(pctrl, g->pconf_type, PINCFG_SL, reg, arg);
		break;
	case (uint32_t)PIN_CONFIG_LOW_POWER_MODE:
		hobot_pinconf_set_low_power(pctrl, g, arg);
		break;
	default:
		ret = -ENOTSUPP;
		dev_err(pctrl->dev, "%s: unsupport config parameter 0x%x\n",
			__FUNCTION__, param);
		break;
	}

	return ret;
}

static int hobot_pinconf_group_set(struct udevice *dev, unsigned group_selector,
				   unsigned param, unsigned arg)
{
	const struct hobot_pingroup *g;
	struct hobot_pinctrl *pctrl = dev_get_priv(dev);
	void *reg;
	g = &pctrl->soc->groups[group_selector];
	reg = pctrl->conf_regs + g->pconf_offset;

	if (g->pconf_type >= PINCONF_TYPE_MAX) {
		dev_err(pctrl->dev, "%s: pin type %d not support\n",
			__FUNCTION__, g->pconf_type);
		return -EINVAL;
	}

	hobot_pinconf_set_param(pctrl, g, param, reg, arg);
	return 0;
}
#endif

const struct pinctrl_ops hobot_pinctrl_ops = {
	.get_pins_count = hobot_get_pins_count,
	.get_pin_name = hobot_get_pin_name,
	.get_groups_count = hobot_get_groups_count,
	.get_group_name = hobot_get_group_name,
	.get_functions_count = hobot_get_functions_count,
	.get_function_name = hobot_get_function_name,
	.pinmux_group_set = hobot_pinmux_group_set,
	.get_pin_muxing = hobot_get_pin_muxing,
#if CONFIG_IS_ENABLED(PINCONF)
	.pinconf_params = conf_params,
	.pinconf_num_params = ARRAY_SIZE(conf_params),
	.pinconf_group_set = hobot_pinconf_group_set,
#endif
	.set_state = pinctrl_generic_set_state,
};

int hobot_pinctrl_init(struct udevice *dev,
		       const struct hobot_pinctrl_soc_data *data, uint32_t num)
{
	struct hobot_pinctrl *pctrl = dev_get_priv(dev);
	const char *name;

	name = dev_read_string(dev, "pctldev-name");
	if (!name) {
		dev_err(dev, "No name find in dts\n");
		return -EINVAL;
	}

	while (num && data) {
		if (!strcmp(name, data->name))
			break;
		data++;
		num--;
	}

	if (num == 0) {
		dev_err(dev, "No name match\n");
		return -EINVAL;
	}
	pctrl->soc = data;
	pctrl->dev = dev;

	pctrl->mux_regs = devfdt_remap_addr_index(dev, 0);
	if (IS_ERR(pctrl->mux_regs))
		return PTR_ERR(pctrl->mux_regs);

	pctrl->conf_regs = devfdt_remap_addr_index(dev, 1);
	if (IS_ERR(pctrl->conf_regs))
		return PTR_ERR(pctrl->conf_regs);
	return 0;
}
