/**
 * Hobot pin controller
 *
 *      Copyright (C) 2020 Hobot
 * *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation.
 */

// #include <linux/module.h>
#include <of_fdt.h>
// #include <linux/err.h>
// #include <linux/platform_device.h>
#include <pinconf-generic.h>
#include <pinmux.h>
#include <pinconf.h>
#include <pinctrl.h>
// #include <linux/spinlock.h>
// #include <linux/io.h>
// #include <linux/bitops.h>
#include "pinctrl-hobot.h"
#include "pinctrl-osdep.h"

#ifdef BIT
#undef BIT
#endif
#define BIT(nr)			((1U) << (nr))


static struct hobot_pincfg_type pintype_cfg[5][PINCFG_MAX] = {
	[PINCONF_TYPE0] = {
		[PINCFG_SL] = PINCFG((uint32_t)true, BIT(7U)),
		[PINCFG_ST] = PINCFG((uint32_t)true, BIT(6U)),
		[PINCFG_PU] = PINCFG((uint32_t)true, BIT(5U)),
		[PINCFG_PD] = PINCFG((uint32_t)true, BIT(4U)),
		[PINCFG_IE] = PINCFG((uint32_t)true, BIT(3U)),
		[PINCFG_DS] = PINCFG((uint32_t)true, (uint32_t)GENMASK(2U, 0U)),
	},
	[PINCONF_TYPE1] = {
		[PINCFG_SL] = PINCFG((uint32_t)false, BIT(0U)),
		[PINCFG_ST] = PINCFG((uint32_t)true,  BIT(7U)),
		[PINCFG_PU] = PINCFG((uint32_t)true,  BIT(6U)),
		[PINCFG_PD] = PINCFG((uint32_t)true,  BIT(5U)),
		[PINCFG_IE] = PINCFG((uint32_t)true,  BIT(4U)),
		[PINCFG_DS] = PINCFG((uint32_t)true,  (uint32_t)GENMASK(3U, 0U)),
	},
	[PINCONF_TYPE2] = {
		[PINCFG_SL] = PINCFG((uint32_t)true, BIT(8U)),
		[PINCFG_ST] = PINCFG((uint32_t)true, BIT(7U)),
		[PINCFG_PU] = PINCFG((uint32_t)true, BIT(6U)),
		[PINCFG_PD] = PINCFG((uint32_t)true, BIT(5U)),
		[PINCFG_IE] = PINCFG((uint32_t)true, BIT(4U)),
		[PINCFG_DS] = PINCFG((uint32_t)true, (uint32_t)GENMASK(2U, 0U)),
	},
	[PINCONF_TYPE3] = {
		[PINCFG_SL] = PINCFG((uint32_t)false, BIT(8U)),
		[PINCFG_ST] = PINCFG((uint32_t)false, BIT(7U)),
		[PINCFG_PU] = PINCFG((uint32_t)true,  BIT(6U)),
		[PINCFG_PD] = PINCFG((uint32_t)true,  BIT(5U)),
		[PINCFG_IE] = PINCFG((uint32_t)true,  BIT(4U)),
		[PINCFG_DS] = PINCFG((uint32_t)false, (uint32_t)GENMASK(3U, 0U)),
	},
	[PINCONF_TYPE4] = {
		[PINCFG_SL] = PINCFG((uint32_t)false, BIT(0U)),
		[PINCFG_ST] = PINCFG((uint32_t)false, BIT(0U)),
		[PINCFG_PU] = PINCFG((uint32_t)true,  BIT(6U)),
		[PINCFG_PD] = PINCFG((uint32_t)true,  BIT(5U)),
		[PINCFG_IE] = PINCFG((uint32_t)true,  BIT(4U)),
		[PINCFG_DS] = PINCFG((uint32_t)false, (uint32_t)GENMASK(3U, 0U)),
	},
};

static void inline hobot_pinctrl_write(uint32_t value, void __iomem *addr)
{
	writel(value, addr);
}

static uint32_t inline hobot_pinctrl_read(const void __iomem *addr)
{
	uint32_t val;
	val = readl(addr);
	return val;
}

static int32_t hobot_get_groups_count(struct pinctrl_dev *pctldev)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);

	return (int32_t)pctrl->soc->ngroups;
}

static const char *hobot_get_group_name(struct pinctrl_dev *pctldev,
					uint32_t group)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);

	return pctrl->soc->groups[group].name;
}

static int32_t hobot_get_group_pins(struct pinctrl_dev *pctldev, uint32_t group,
				    const uint32_t **pins, uint32_t *num_pins)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);

	*pins = pctrl->soc->groups[group].pins;
	*num_pins = pctrl->soc->groups[group].npins;
	return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct pinctrl_ops hobot_pinctrl_ops = {
	.get_groups_count = hobot_get_groups_count,
	.get_group_name = hobot_get_group_name,
	.get_group_pins = hobot_get_group_pins,
	.dt_node_to_map = pinconf_generic_dt_node_to_map_group,
	.dt_free_map = pinconf_generic_dt_free_map,
};

static int32_t hobot_get_functions_count(struct pinctrl_dev *pctldev)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);
	return (int32_t)pctrl->soc->nfunctions;
}

static const char *hobot_get_function_name(struct pinctrl_dev *pctldev,
					   uint32_t function)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);

	return pctrl->soc->functions[function].name;
}

//coverity[misra_c_2012_rule_18_5_violation:SUPPRESS], ## violation reason SYSSW_V_18.5_01
static int hobot_get_function_groups(struct pinctrl_dev *pctldev,
					 unsigned int function,
					 const char *const **groups,
					 unsigned int * num_groups)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);

	*groups = pctrl->soc->functions[function].groups;
	*num_groups = pctrl->soc->functions[function].ngroups;
	return 0;
}

static int32_t hobot_pinmux_set_mux(struct pinctrl_dev *pctldev,
				    uint32_t function, uint32_t group)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);
	const struct hobot_pingroup *g;
	uint32_t val;
	unsigned long flags;
	uint32_t i;

	g = &pctrl->soc->groups[group];

	for (i = 0u; i < PIN_MUX_NUM; i++) {
		if (g->funcs[i] == function) {
			break;
		}
	}

	if (i == PIN_MUX_NUM) {
		dev_err(pctrl->dev, "%s: can't find the function!\n",
			__FUNCTION__);
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&pctrl->lock, &flags);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val = hobot_pinctrl_read(pctrl->mux_reg + g->pmux_offset);
	val &= ~(PIN_MUX_MASK);
	val |= (i & PIN_MUX_MASK);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	hobot_pinctrl_write(val, pctrl->mux_reg + g->pmux_offset);

	osal_spin_unlock_irqrestore(&pctrl->lock, &flags);

	return 0;
}

static int32_t hobot_gpio_request_enable(struct pinctrl_dev *pctldev,
					 struct pinctrl_gpio_range *gpio_range,
					 uint32_t offset)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);
	const struct hobot_pingroup *g;
	uint32_t val;
	unsigned long flags;

	g = &pctrl->soc->groups[offset];
	if (g == NULL) {
		dev_err(pctrl->dev, "request gpio mux by pinctrl failed\n");
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&pctrl->lock, &flags);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val = hobot_pinctrl_read(pctrl->mux_reg + g->pmux_offset);
	val &= ~(PIN_MUX_MASK);
	val |= (GPIO_OF_FUNC & PIN_MUX_MASK);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	hobot_pinctrl_write(val, pctrl->mux_reg + g->pmux_offset);

	osal_spin_unlock_irqrestore(&pctrl->lock, &flags);

	return 0;
}

static void hobot_gpio_disable_free(struct pinctrl_dev *pctldev,
				    struct pinctrl_gpio_range *gpio_range,
				    uint32_t offset)
{
	/** do nothing */
	return;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct pinmux_ops hobot_pinmux_ops = {
	.get_functions_count = hobot_get_functions_count,
	.get_function_name = hobot_get_function_name,
	.get_function_groups = hobot_get_function_groups,
	.set_mux = hobot_pinmux_set_mux,
	.gpio_request_enable = hobot_gpio_request_enable,
	.gpio_disable_free = hobot_gpio_disable_free,
};

static inline int32_t hobot_pincfg_getval(struct hobot_pinctrl *p,
					  uint32_t type, uint32_t pincfg,
					  uint32_t value)
{
	struct hobot_pincfg_type *cfg = &pintype_cfg[type][pincfg];

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (cfg->en == false) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		dev_dbg(p->dev, "%s: cfg %du not support\n", __FUNCTION__,
			pincfg);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return (int32_t)(((value & cfg->mask) >> (uint32_t)(ffs(cfg->mask) -1)));
}

static inline void hobot_pincfg_clearmask(struct hobot_pinctrl *p,
					  uint32_t type, uint32_t pincfg,
					  void *reg)
{
	struct hobot_pincfg_type *cfg = &pintype_cfg[type][pincfg];
	uint32_t value;
	unsigned long flags;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (cfg->en == true) {
		osal_spin_lock_irqsave(&p->lock, &flags);
		value = hobot_pinctrl_read(reg);
		value &= ~cfg->mask;
		hobot_pinctrl_write(value, reg);
		osal_spin_unlock_irqrestore(&p->lock, &flags);

	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		dev_dbg(p->dev, "%s: cfg %du not support, reg 0x%pK\n",
			__FUNCTION__, pincfg, reg);
	}
}

static inline void hobot_pincfg_setmask(struct hobot_pinctrl *p, uint32_t type,
					uint32_t pincfg, void *reg,
					uint32_t arg)
{
	struct hobot_pincfg_type *cfg = &pintype_cfg[type][pincfg];
	uint32_t value;
	unsigned long flags;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (cfg->en == true) {
		osal_spin_lock_irqsave(&p->lock, &flags);
		value = hobot_pinctrl_read(reg);
		value &= ~cfg->mask;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		hobot_pinctrl_write(value | (arg << ((uint32_t)ffs(cfg->mask) - 1U)), reg);
		osal_spin_unlock_irqrestore(&p->lock, &flags);
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		dev_dbg(p->dev, "%s: cfg %du not support, reg 0x%pK\n",
			__FUNCTION__, pincfg, reg);
	}
}

static int32_t hobot_pinconf_get_low_power(const struct hobot_pingroup *group,
					   const struct hobot_pinctrl *pctrl)
{
	uint32_t val;
	if (0U == group->pwr_fun)
		return -ENOTSUPP;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	val = hobot_pinctrl_read(pctrl->mux_reg + group->pwr_reg_offset);
	val = (val & ((uint32_t)0x1u << group->pwr_bit_offset)) >>
	      group->pwr_bit_offset;
	if (val != 0U)
		return 1;

	return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t hobot_config_group_get(struct pinctrl_dev *pctldev,
				      uint32_t group, unsigned long *config)
{
	const struct hobot_pingroup *g;
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);
	enum pin_config_param param = pinconf_to_config_param(*config);
	uint32_t arg;
	uint32_t val;
	int32_t ret;
	void *reg;

	g = &pctrl->soc->groups[group];

	if (g->pconf_type >= (uint32_t)PINCONF_TYPE_MAX) {
		dev_err(pctrl->dev, "%s: pin type %d not support\n",
			__FUNCTION__, g->pconf_type);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = pctrl->conf_reg + g->pconf_offset;

	if (IS_ERR_OR_NULL(reg)) {
		dev_err(pctrl->dev, "%s: invalid reg %x", __FUNCTION__,
			g->pconf_idx);
		return (int32_t)PTR_ERR(reg);
	}

	val = hobot_pinctrl_read(reg);
	switch (param) {
	case PIN_CONFIG_BIAS_DISABLE:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = ((0 == hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_PD,
					   val)) &&
		      (0 == hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_PU,
					   val)));
		break;
	case PIN_CONFIG_BIAS_PULL_DOWN:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = ((0 == hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_PD,
					   val)) &&
		      (0 != hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_PU, val)));
		break;
	case PIN_CONFIG_BIAS_PULL_UP:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = ((0 !=hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_PD,
					  val)) &&
		      (0 == hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_PU,
					   val)));
		break;
	case PIN_CONFIG_DRIVE_STRENGTH:
		ret = hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_DS, val);
		break;
	case PIN_CONFIG_INPUT_ENABLE:
		ret = hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_IE, val);
		break;
	case PIN_CONFIG_INPUT_SCHMITT_ENABLE:
		ret = hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_ST, val);
		break;
	case PIN_CONFIG_SLEW_RATE:
		ret = hobot_pincfg_getval(pctrl, g->pconf_type, PINCFG_SL, val);
		break;
	case PIN_CONFIG_MODE_LOW_POWER:
		ret = hobot_pinconf_get_low_power(g, pctrl);
		break;
	default:
		return -ENOTSUPP;
	}
	if (param != PIN_CONFIG_DRIVE_STRENGTH && 0 == ret) {
		ret = -EINVAL;
	}
	if (ret < 0)
		return ret;

	arg = (uint32_t)ret;
	*config = pinconf_to_config_packed(param, arg);

	return 0;
}

/*code review E1: write register no necessary return*/
static void hobot_pinconf_set_low_power(const struct hobot_pingroup *group,
					struct hobot_pinctrl *pctrl,
					uint32_t arg)
{
	uint32_t pwr_val;
	void *pwr_reg;
	unsigned long flags;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	pwr_reg = pctrl->mux_reg + group->pwr_reg_offset;

	if (group->pwr_fun) {
		osal_spin_lock_irqsave(&pctrl->lock, &flags);
		pwr_val = hobot_pinctrl_read(pwr_reg);
		pwr_val &= ~((uint32_t)0x1u << group->pwr_bit_offset);
		pwr_val |= (arg << group->pwr_bit_offset);
		hobot_pinctrl_write(pwr_val, pwr_reg);
		osal_spin_unlock_irqrestore(&pctrl->lock, &flags);
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		dev_dbg(pctrl->dev, "%s: power is not support\n", __FUNCTION__);
	}
}

static int32_t hobot_pinconf_set_param(const struct hobot_pingroup *g,
				       struct hobot_pinctrl *pctrl,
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
	case (uint32_t)PIN_CONFIG_MODE_LOW_POWER:
		hobot_pinconf_set_low_power(g, pctrl, arg);
		break;
	default:
		ret = -ENOTSUPP;
		dev_err(pctrl->dev, "%s: unsupport config parameter 0x%x\n",
			__FUNCTION__, param);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(pctrl->dev, "%s: ret 0x%x\n", __FUNCTION__, ret);
	return ret;
}

static int32_t hobot_config_group_set(struct pinctrl_dev *pctldev,
				      uint32_t group, unsigned long *configs,
				      uint32_t num_configs)
{
	const struct hobot_pingroup *g;
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);
	uint32_t param;
	uint32_t arg;
	void *reg;
	int32_t ret = 0;
	uint32_t i;

	g = &pctrl->soc->groups[group];

	if (g->pconf_type >= (uint32_t)PINCONF_TYPE_MAX) {
		dev_err(pctrl->dev, "%s: pin type %d not support\n",
			__FUNCTION__, g->pconf_type);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	reg = pctrl->conf_reg + g->pconf_offset;

	if (IS_ERR_OR_NULL(reg)) {
		dev_err(pctrl->dev, "%s: invalid reg %x", __FUNCTION__,
			g->pconf_idx);
		return (int32_t)PTR_ERR(reg);
	}

	for (i = 0u; i < num_configs; i++) {
		param = (uint32_t)pinconf_to_config_param(configs[i]);
		arg = pinconf_to_config_argument(configs[i]);
		ret = hobot_pinconf_set_param(g, pctrl, param, reg, arg);
	}

	return ret;
}

static void hobot_pin_config_dbg_show(struct pinctrl_dev *pctldev, struct seq_file *s,
			       unsigned offset)
{
	struct hobot_pinctrl *pctrl =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_pinctrl *)pinctrl_dev_get_drvdata(pctldev);
	const struct hobot_pingroup *g;
	uint32_t value;
	uint32_t i;

	g = &pctrl->soc->groups[offset];
	seq_printf(s, "type %x, pwr %d, funs:(", g->pconf_type, g->pwr_fun);
	for (i = 0u; i < PIN_MUX_NUM; i++) {
		seq_printf(s, "%d,", g->funcs[i]);
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	value = hobot_pinctrl_read(pctrl->mux_reg + g->pmux_offset);
	seq_printf(s, "), mux(0x%x: 0x%x),",
		   (uint32_t)pctrl->mux_res->start + g->pmux_offset, value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	value = hobot_pinctrl_read(pctrl->conf_reg + g->pconf_offset);
	seq_printf(s, " cfg(0x%x: 0x%x),",
		   (uint32_t)pctrl->conf_res->start + g->pconf_offset, value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	value = (hobot_pinctrl_read(pctrl->mux_reg + g->pwr_reg_offset) >>
		 g->pwr_bit_offset) &
		0x1u;
	seq_printf(s, " pwr(0x%x: 0x%x)",
		   (uint32_t)pctrl->mux_res->start + g->pwr_reg_offset, value);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct pinconf_ops hobot_pinconf_ops = {
	.is_generic = (bool)true,
	.pin_config_group_get = hobot_config_group_get,
	.pin_config_group_set = hobot_config_group_set,
	.pin_config_dbg_show = hobot_pin_config_dbg_show,
};

static int32_t hobot_pinctrl_get_resource(struct platform_device *pdev,
					  struct hobot_pinctrl *pctrl)
{
	pctrl->mux_reg = devm_platform_get_and_ioremap_resource(
		pdev, REG_OF_PINMUX, &pctrl->mux_res);
	if (IS_ERR(pctrl->mux_reg))
		return (int32_t)PTR_ERR(pctrl->mux_reg);

	pctrl->conf_reg = devm_platform_get_and_ioremap_resource(
		pdev, REG_OF_PINCFG, &pctrl->conf_res);
	if (IS_ERR(pctrl->conf_reg))
		return (int32_t)PTR_ERR(pctrl->conf_reg);

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_pinctrl_init(struct platform_device *pdev,
			   struct hobot_pinctrl_soc_data *pdata, uint32_t num)
{
	struct hobot_pinctrl *pctrl;
	int32_t ret;
	const char *name;
	struct hobot_pinctrl_soc_data *soc_data = pdata;
	struct device_node *np;
	np = pdev->dev.of_node;

	ret = of_property_read_string(np, "pctldev-name", &name);
	if (0 != ret || 0UL == strlen(name)) {
		dev_err(&pdev->dev, "No name find in dts\n");
		return ret;
	}

	while (0U != num && NULL != soc_data) {
		if (0 == strcmp(name, soc_data->name))
			break;
		soc_data++;
		num--;
	}

	if (num == 0U) {
		dev_err(&pdev->dev, "No name match\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pctrl = (struct hobot_pinctrl *)osal_kzalloc(sizeof(*pctrl),
						     GFP_KERNEL);
	if (pctrl == NULL) {
		dev_err(&pdev->dev, "Can't allocate hobot_pinctrl\n");
		return -ENOMEM;
	}

	pctrl->dev = &pdev->dev;
	pctrl->pdev = pdev;
	pctrl->soc = soc_data;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&pctrl->lock);

	ret = hobot_pinctrl_get_resource(pdev, pctrl);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
		osal_free(pctrl);
		return ret;
	}

	pctrl->desc.owner = THIS_MODULE,
	pctrl->desc.pctlops = &hobot_pinctrl_ops,
	pctrl->desc.pmxops = &hobot_pinmux_ops,
	pctrl->desc.confops = &hobot_pinconf_ops,
	pctrl->desc.name = pctrl->soc->name;
	pctrl->desc.pins = pctrl->soc->pins;
	pctrl->desc.npins = pctrl->soc->npins;

	ret = devm_pinctrl_register_and_init(&pdev->dev, &pctrl->desc, pctrl,
					     &pctrl->pctrl);
	if (ret) {
		dev_err(&pdev->dev, "register failed\n");
		osal_free(pctrl);
		return ret;
	}

	ret = pinctrl_enable(pctrl->pctrl);
	if (ret) {
		dev_err(&pdev->dev, "enable failed\n");
		osal_free(pctrl);
		return ret;
	}

	platform_set_drvdata(pdev, pctrl);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	dev_set_drvdata(&pdev->dev, pctrl->pctrl);
	dev_info(&pdev->dev, "%s init done!\n", pctrl->soc->name);

	return 0;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL_GPL(hobot_pinctrl_init);

MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("guohao01.zhang");
MODULE_DESCRIPTION("Horizon J6X Pin Ctrl Driver");
