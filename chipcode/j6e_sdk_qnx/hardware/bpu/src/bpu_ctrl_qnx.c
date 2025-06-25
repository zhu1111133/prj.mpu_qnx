/**
 * @file bpu_ctrl_linux.c
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#define pr_fmt(fmt) "bpu: " fmt

#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
#include <linux/devfreq_cooling.h>
#endif

#include "bpu.h"
#include "bpu_core.h"
#include "bpu_ctrl.h"


#define DIAG_ID      214


/**
 * @brief enable bpu clock
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] clock: bpu clock
 * @param[in] clk_index: bpu clock index
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_clk_on(struct bpu_core *core, struct clk *clock, int32_t clk_index)
{
	int32_t ret;

	if (clock == NULL) {
		return 0;
	}

	if (__clk_is_enabled(clock)) {
		return 0;
	}

	ret = clk_prepare_enable(clock);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core[%d] clk[%d] enable failed\n",
					core->index, clk_index);
	}

	return ret;
}

/**
 * @brief enable bpu clock
 *
 * @param[in] clock: bpu clock
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_clk_off(struct clk *clock)
{
	if (clock == NULL) {
		return;
	}

	if (!__clk_is_enabled(clock)) {
		return;
	}

	clk_disable_unprepare(clock);
}

/**
 * @NO{S04E02C01I}
 * @brief enable the clock which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_clk_on(struct bpu_core *core)
{

	int32_t i;
	int32_t ret = 0;
	struct clk *clock;
	struct bpu_clocks *bpu_clks;

	if (core == NULL) {
		bpu_pr_err("To Clock on Invalid BPU Core\n");
		return -1;
	}

	bpu_clks = core->osdev.clks;

	for (i = 0; i < 6; i++) {
		clock = bpu_clks->clks[i];
		ret = bpu_clk_on(core, clock, i);
		if (ret != 0) {
			return ret;
		}
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_clk_on);

/**
 * @NO{S04E02C01I}
 * @brief disable the clock which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_clk_off(const struct bpu_core *core)
{

	int32_t i;
	struct clk *clock;

	if (core == NULL) {
		bpu_pr_err("To Clock on Invalid BPU Core\n");
		return -1;
	}

	for (i = 0; i < 6; i++) {
		clock = core->osdev.clks->clks[i];
		bpu_clk_off(clock);
	}

	return 0;
}
EXPORT_SYMBOL(bpu_core_clk_off);
/**
 * @brief get the bpu core working rate
 *
 * @param[in] core: bpu core struct pointer
 *
 * @return now bpu core working clock rate
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t bpu_core_get_clk(const struct bpu_core *core)
{

	long unsigned int rate = 0;
	FILE *fp;
	if (core == NULL) {
		bpu_pr_err("BPU:Invalid core get clk!\n");
		return 0;
	}

#if SOC_J6 && defined(CONFIG_PM_DEVFREQ)
	ret = core->osdev.dvfs->perf_ops->freq_get(core->osdev.dvfs->ph,
			core->osdev.dvfs->domain_id, &rate, false);
	if (ret != 0) {
		return 0;
	}
#else
//	rate = clk_get_rate(core->osdev.clks->clks[0]); //mclk
	fp = fopen("/sys/kernel/debug/scmi/perf_bpu0", "r");
	if (fp == NULL) {
		bpu_pr_err("Open BPU Get Unknown error4\n");
		return 0;
	}

	if (fscanf(fp, "%ld", &rate) != 1) {
		fclose(fp);
		bpu_pr_err("Open BPU Get Unknown error5\n");
		return 0;
	}

	fclose(fp);
	osal_pr_debug("bpu rate = %ld\n", rate);
#endif

	return (uint64_t)rate;
}


/**
 * @NO{S04E02C01I}
 * @brief enable the power which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_power_on(struct bpu_core *core)
{
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("To power on Invalid BPU Core\n");
		return ret;
	}
#if CONFIG_PM_READY
	if (core->osdev.regu != NULL) {
		ret = regulator_enable(core->osdev.regu);
		if (ret != 0) {
			bpu_dev_err(core,
					"bpu core[%d] enable error\n", core->index);
		}
	}
#endif
	ret = bpu_core_pm_ctrl(core, 0, 1);
	if (ret < 0) {
		bpu_dev_err(core,
				"bpu core[%d] pm enable error\n", core->index);
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_power_on);

/**
 * @NO{S04E02C01I}
 * @brief disable the power which bpu core need
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_power_off(struct bpu_core *core)
{
	int32_t ret = 0;

	if (core == NULL) {
		return ret;
	}

	ret = bpu_core_pm_ctrl(core, 0, 0);
	if (ret < 0) {
		bpu_dev_err(core,
				"bpu core[%d] pm disable error\n", core->index);
	}
#if CONFIG_PM_READY
	if (core->osdev.regu != NULL) {
		ret = regulator_disable(core->osdev.regu);
		if (ret != 0) {
			bpu_dev_err(core,
					"bpu core[%d] regulator disable failed\n",
					core->index);
		}
	}
#endif
	return ret;
}
EXPORT_SYMBOL(bpu_core_power_off);

/**
 * @brief hardware bpu core reset
 *
 * @param[in] core: bpu core struct pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_ctrl_reset(struct bpu_core *core)
{
	int32_t ret;

	if (core->osdev.rst != NULL) {
		ret = reset_control_assert(core->osdev.rst);
		if (ret < 0) {
			bpu_dev_err(core, "bpu core reset assert failed\n");
			return ret;
		}
		osal_udelay(1);
		ret = reset_control_deassert(core->osdev.rst);
		if (ret < 0) {
			bpu_dev_err(core, "bpu core reset deassert failed\n");
			return ret;
		}
	}

	return 0;
}

/**
 * @brief set the bpu core clock rate
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] rate: the rate value
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_set_clkrate(struct bpu_core *core, uint64_t rate)
{

	int32_t ret = 0;

#if SOC_J6 && defined(CONFIG_PM_DEVFREQ)
	ret = core->osdev.dvfs->perf_ops->freq_set(core->osdev.dvfs->ph,
			core->osdev.dvfs->domain_id, rate, false);
	if (ret != 0) {
		dev_err(core->osdev.dev, "Clock set rate(%lld) failed(%d)\n", rate, ret);
		return ret;
	}
#else
	uint64_t last_rate;
	struct clk *set_clk;

	if(core->osdev.clks == NULL){
		return -EINVAL;
	}

	set_clk = core->osdev.clks->clks[0];

	if (set_clk == NULL) {
		return 0;
	}

	last_rate = clk_get_rate(set_clk);

	if (last_rate == rate) {
		return 0;
	}

	ret = clk_set_rate(set_clk, rate);
	if (ret != 0) {
		bpu_dev_err(core, "Cannot set frequency %llu (%d)\n",
				rate, ret);
		return ret;
	}

	/* check if rate set success, when not, user need recover volt */
	if (clk_get_rate(set_clk) != rate) {
		bpu_dev_err(core,
				"Get wrong frequency, Request %llu, Current %llu\n",
				rate, clk_get_rate(set_clk));
		return -EINVAL;
	}
#endif

	return 0;
}

/**
 * @NO{S04E02C01I}
 * @brief to contrl reset control
 *
 * @param[in] rstc: linux reset control pointer
 * @param[in] val: reset value
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t bpu_reset_ctrl(struct reset_control *rstc, uint16_t val)
{

	if (val > 0u) {
		return reset_control_assert(rstc);
	}

	return reset_control_deassert(rstc);

}
EXPORT_SYMBOL(bpu_reset_ctrl);

/**
 * @NO{S04E02C01I}
 * @brief to control power related of the bpu core
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] init: if init flow
 * @param[in] ops: pm ops, >0: on; =0: off
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_pm_ctrl(const struct bpu_core *core, uint16_t init, uint16_t ops)
{
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("To pm ctrl invalid BPU Core!\n");
		return -EINVAL;
	}

	if (ops > 0u) {
		if (init > 0u) {
			pm_runtime_use_autosuspend(core->osdev.dev);
			pm_runtime_set_autosuspend_delay(core->osdev.dev, 0);
			pm_runtime_set_active(core->osdev.dev);
			pm_runtime_enable(core->osdev.dev);
		}

		ret = pm_runtime_get_sync(core->osdev.dev);
		if (ret < 0) {
			pm_runtime_put_noidle(core->osdev.dev);
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_02
			bpu_dev_err((struct bpu_core *)core, "pm runtime get sync failed\n");
			return ret;
		}

	} else {
		ret = pm_runtime_put_sync(core->osdev.dev);
		if (init > 0u) {
			pm_runtime_disable(core->osdev.dev);
		}
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
	osal_udelay(100);

	return 0;
}
EXPORT_SYMBOL(bpu_core_pm_ctrl);



#if defined(CONFIG_PM_DEVFREQ) && defined(CONFIG_DEVFREQ_THERMAL)
#ifndef SOC_J6
/**
 * @brief set bpu core power voltage
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] volt: target power voltage
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_raw_set_volt(struct bpu_core *core, int32_t volt)
{
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("Set invalid bpu core voltage!\n");
		return -ENODEV;
	}

	if (volt <= 0) {
		bpu_dev_err(core, "Set invalid value bpu core voltage!\n");
		return -EINVAL;
	}

	if (core->osdev.regu != NULL) {
		ret = regulator_set_voltage(core->osdev.regu, volt, INT_MAX);
		if (ret != 0) {
			bpu_dev_err(core, "Cannot set voltage %u uV\n", volt);
		}
	}

	return ret;
}

#endif


/**
 * @brief linux dvfs set freq callback
 *
 * @param[in] dev: linux device pointer
 * @param[in] freq: to set clock freq
 * @param[in] flags: dvfs flags
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_set_freq(struct device *dev, unsigned long *freq, u32 flags)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);
	struct dev_pm_opp *opp;
	uint64_t rate, target_rate;
	uint64_t target_volt;
	int32_t err;

	opp = devfreq_recommended_opp(dev, freq, flags);
	if (IS_ERR(opp)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
		err = (int32_t)PTR_ERR(opp);
		return err;
	}
	rate = dev_pm_opp_get_freq(opp);
	target_volt = dev_pm_opp_get_voltage(opp);

	target_rate = (uint64_t)clk_round_rate(core->osdev.clks->clks[0], rate);
	if (target_rate <= 0u) {
		target_rate = rate;
	}

	err = bpu_core_bind_set_rate_volt(core, target_rate, target_volt);
	if (err != 0) {
		bpu_dev_err(core, "Cannot set freq\n");
	}
	dev_pm_opp_put(opp);

	return err;
}

/**
 * @brief linux dvfs get freq callback
 *
 * @param[in] dev: linux device pointer
 * @param[out] freq: to store clock freq
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int bpu_core_get_freq(struct device *dev, unsigned long *freq)
{
	struct bpu_core *core = (struct bpu_core *)dev_get_drvdata(dev);

	if (core != NULL) {
		if (core->osdev.dvfs != NULL) {
			core->osdev.dvfs->rate = bpu_core_get_clk(core);
			*freq = core->osdev.dvfs->rate;
		}
	}

	return 0;
}


#ifdef SOC_J6
/**
 * @brief init bpu core scmi device
 *
 * @param[in] dev: scmi device
 * @param[in] data: bpu core dvfs struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_dvfs_init_sdev(struct device *dev, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	struct bpu_core_dvfs *dvfs = (struct bpu_core_dvfs *)data;
	struct scmi_device *ch_sdev =
		container_of(dev, struct scmi_device, dev);
	const struct scmi_handle *handle;
	struct device *dvfs_dev = dvfs->dev;
	int32_t domain_id;

	if (ch_sdev->protocol_id != (uint8_t)SCMI_PROTOCOL_PERF) {
		return 0;
	}

	dvfs->sdev = ch_sdev;
	handle = dvfs->sdev->handle;
	if (handle == NULL) {
		dev_err(dvfs_dev, "failed to get scmi devfreq handle\n");
		return -ENODEV;
	}
	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
	dvfs->perf_ops = handle->devm_protocol_get(
			dvfs->sdev, SCMI_PROTOCOL_PERF, &dvfs->ph);
	if (IS_ERR(dvfs->perf_ops)) {
		dev_err(dvfs_dev, "failed to get scmi devfreq ops\n");
		return (int32_t)PTR_ERR(dvfs->perf_ops);
	}

	domain_id = dvfs->perf_ops->device_domain_id(dvfs_dev);
	dvfs->domain_id = domain_id;
	if (domain_id < 0) {
		dev_err(dvfs_dev, "Cannot get domain id with %d\n", domain_id);
		return domain_id;
	}

	return 0;
}

/**
 * @brief init bpu core scmi device for each child
 *
 * @param[in] dvfs: bpu core dvfs struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_dvfs_init_scmidev(struct bpu_core_dvfs *dvfs)
{
	struct device_node *scmi_node;
	struct platform_device *scmi_pdev;

	scmi_node = of_find_node_by_name(NULL, "scmi");
	if (scmi_node == NULL) {
		pr_err("No scmi description\n");
		return -ENODEV;
	}

	scmi_pdev = of_find_device_by_node(scmi_node);
	if (scmi_pdev == NULL) {
		pr_err("failed to find %s pdev\n", scmi_node->name);
		return -ENODEV;
	}

	device_for_each_child(&scmi_pdev->dev, (void *)dvfs, bpu_core_dvfs_init_sdev);

	return 0;
}

/**
 * @brief init bpu core dvfs operating performance points
 *
 * @param[in] dev: scmi device
 * @param[in] dvfs: bpu core dvfs struct pointer
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t bpu_core_dvfs_opp_init(struct device *dev,
		struct bpu_core_dvfs *dvfs)
{
	int32_t ret;
	int32_t nr_opp;

	nr_opp = dev_pm_opp_get_opp_count(dev);
	if (nr_opp > 0) {
		return 0;
	}

	ret = dvfs->perf_ops->device_opps_add(dvfs->ph, dev);
	if (ret) {
		dev_err(dev,
				"failed to add opps to the device with %d\n",
				ret);
		return ret;
	}

	nr_opp = dev_pm_opp_get_opp_count(dev);
	if (nr_opp <= 0) {
		dev_err(dev, "%s: No OPPs for this device: %d\n",
				__func__, nr_opp);
		return -ENODEV;
	}

	return 0;
}
#endif

/**
 * @NO{S04E02C01I}
 * @brief for register bpu core frequency to linux dvfs framework
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] name: governor name
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t bpu_core_dvfs_register(struct bpu_core *core, const char *name)
{
	int32_t ret;
	struct dev_pm_opp *opp;
	const char *gov_name;
	uint32_t tmp_state;
	struct device *dev;
	struct bpu_core_dvfs *dvfs;
	struct devfreq_dev_profile *dvfs_profile;
	struct devfreq *freq;

	if (core == NULL) {
		bpu_pr_err("NO BPU Core!!\n");
		return -EINVAL;
	}

	dvfs = (struct bpu_core_dvfs *)devm_kzalloc(core->osdev.dev,
			sizeof(struct bpu_core_dvfs), GFP_KERNEL);
	if (dvfs == NULL) {
		core->osdev.dvfs = NULL;
		bpu_dev_err(core, "Can't alloc BPU dvfs.\n");
		return -ENOMEM;
	}
	dev = core->osdev.dev;
	dvfs->dev = dev;
	core->osdev.dvfs = dvfs;

#ifdef SOC_J6
	ret = bpu_core_dvfs_init_scmidev(dvfs);
	if (ret != 0) {
		bpu_dev_err(core, "bpu core scmi dmcfreq init failed: %d\n", ret);
		return ret;
	}

	ret = bpu_core_dvfs_opp_init(dev, dvfs);
	if (ret != 0) {
		dev_err(dev, "scmi dmcfreq opp init failed!\n");
		return ret;
	}
#else
	if (dev_pm_opp_of_add_table(dev) != 0) {
		devm_kfree(dev, (void *)dvfs);
		core->osdev.dvfs = NULL;
		bpu_dev_err(core, "Invalid operating-points in devicetree.\n");
		return -EINVAL;
	}
#endif

	dvfs_profile = &dvfs->profile;
	dvfs_profile->polling_ms = 0;
	dvfs_profile->target = bpu_core_set_freq;
	dvfs_profile->get_cur_freq = bpu_core_get_freq;
#ifdef SOC_J6
	dvfs_profile->initial_freq = bpu_core_get_clk(core);
#else
	if (core->osdev.clks->clks[0] != NULL) {
		dvfs_profile->initial_freq = bpu_core_get_clk(core);
	} else {
		devm_kfree(dev, (void *)dvfs);
		core->osdev.dvfs = NULL;
		bpu_dev_err(core, "No adjustable clock for dvfs.\n");
		return -EINVAL;
	}
#endif

	dvfs->rate = dvfs_profile->initial_freq;
	if (core->osdev.regu != NULL) {
		dvfs->volt = (uint32_t)regulator_get_voltage(core->osdev.regu);
	} else {
		dev_info(dev, "No adjustable regulator for dvfs, use fake value.\n");
		opp = devfreq_recommended_opp(dev, &dvfs_profile->initial_freq,
				DEVFREQ_FLAG_LEAST_UPPER_BOUND);
		if (IS_ERR(opp)) {
			devm_kfree(dev, (void *)dvfs);
			core->osdev.dvfs = NULL;
			bpu_dev_err(core, "Can't find opp\n");
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS] ## violation reason SYSSW_V_11.2_01
			return (int32_t)PTR_ERR(opp);
		}
		dvfs->volt = dev_pm_opp_get_voltage(opp);
		dev_pm_opp_put(opp);
	}

	if (of_property_read_string(dev->of_node, "governor", &gov_name) != 0) {
		if (name != NULL) {
			gov_name = name;
		} else {
			gov_name = "performance";
		}
	}

	freq = devm_devfreq_add_device(dev, dvfs_profile, gov_name, NULL);
	if (IS_ERR(freq)) {
		dvfs->freq = NULL;
		bpu_dev_err(core, "Can't add dvfs to BPU core.\n");
		return (int32_t)PTR_ERR(freq);
	}
	dvfs->freq = freq;

	if (freq->max_state > 0u) {
		tmp_state = freq->max_state - 1u;
	} else {
		tmp_state = 0;
	}

	freq->scaling_min_freq = freq->freq_table[0];
	freq->scaling_max_freq = freq->freq_table[tmp_state];
	dvfs->level_num = freq->max_state;

	ret = devm_devfreq_register_opp_notifier(dev, freq);

	dvfs->cooling = of_devfreq_cooling_register(dev->of_node, freq);
	if (IS_ERR(dvfs->cooling)) {
		dvfs->cooling = NULL;
	}

	core->power_level = 1;

	return ret;
}
EXPORT_SYMBOL(bpu_core_dvfs_register);

/**
 * @brief unregister bpu core dvfs cooling from linux dvfs framework
 *
 * @param[in] dvfs: bpu core dvfs struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void bpu_core_dvfs_cooling_unregister(struct bpu_core_dvfs *dvfs)
{
	struct thermal_cooling_device *cooling;

	cooling = dvfs->cooling;
	if (cooling != NULL) {
		devfreq_cooling_unregister(cooling);
		dvfs->cooling = NULL;
	}
}

/**
 * @NO{S04E02C01I}
 * @brief Unregister the bpu core frequency from linux dvfs, which registed
 * 			before
 *
 * @param[in] core: bpu core struct pointer
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void bpu_core_dvfs_unregister(struct bpu_core *core)
{
	struct device *dev;
	struct bpu_core_dvfs *dvfs;
	struct devfreq *freq;
	int32_t i;

	if (core == NULL) {
		return;
	}
	dev = core->osdev.dev;
	dvfs = core->osdev.dvfs;

	if (dvfs == NULL) {
		return;
	}

	bpu_core_dvfs_cooling_unregister(dvfs);

	freq = dvfs->freq;
	if (freq != NULL) {
		for (i = 0; i < freq->max_state; i++) {
			(void)dev_pm_opp_enable(dev, freq->freq_table[i]);
		}
		devm_devfreq_unregister_opp_notifier(dev, freq);
		devm_devfreq_remove_device(dev, freq);
		dvfs->freq = NULL;
	}
	dev_pm_opp_of_remove_table(dev);

	devm_kfree(dev, (void *)dvfs);
	core->osdev.dvfs = NULL;
}
EXPORT_SYMBOL(bpu_core_dvfs_unregister);

/**
 * @NO{S04E02C01I}
 * @brief set bpu core work frequency level,  bpu core bpu core work frequency
 * 			level is 0/-n, if level > 0, choose the set dvfs governor.
 *
 * @param[in] core: bpu core struct pointer
 * @param[in] level: clock freq level
 *
 * @retval >=0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t bpu_core_set_freq_level(struct bpu_core *core, int32_t level)
{
	uint64_t wanted = 0u;
	int32_t tmp_state, tmp_level, freq_level;
	int32_t ret = 0;
	uint32_t i;
	struct device *dev;
	struct bpu_core_dvfs *dvfs;
	struct devfreq *freq;

	if (core == NULL) {
		bpu_pr_err("BPU:Invalid core set freq level!\n");
		return -EINVAL;
	}
	dev = core->osdev.dev;

	dvfs = core->osdev.dvfs;
	if (dvfs == NULL) {
		bpu_dev_err(core, "No Adjustable clock to support set freq level!\n");
		return -EINVAL;
	}
	freq = dvfs->freq;

	/* enable all freqs to change level */
	for (i = 0; i < freq->max_state; i++) {
		ret = dev_pm_opp_enable(dev, freq->freq_table[i]);
	}
	tmp_level = level;
	if (level > 0) {
		/* if level > 0, make the governor to default gover*/
		if (dvfs->cooling == NULL) {
			dvfs->cooling = of_devfreq_cooling_register(dev->of_node, freq);
			if (IS_ERR(dvfs->cooling)) {
				ret = -EINVAL;
				dvfs->cooling = NULL;
			}
		}
		core->power_level = 1;
	} else {
		/* if level <= 0, user freq set*/
		if (dvfs->cooling != NULL) {
			devfreq_cooling_unregister(dvfs->cooling);
			dvfs->cooling = NULL;
		}

		freq_level = (int32_t)dvfs->level_num;
		if ((level <= (-1 * freq_level)) && (level != 0)) {
			bpu_dev_err(core,
					"Set BPU core%d freq level(%d) lower then lowest(%d)\n",
					core->index, level, (-1 * freq_level) + 1);
			tmp_level = (-1 * freq_level) + 1;
		}

		if (((int32_t)freq->max_state + tmp_level) > 0) {
			tmp_state = ((int32_t)freq->max_state + tmp_level) - 1;
		} else {
			tmp_state = 0;
		}
		for (i = 0; i < freq->max_state; i++) {
			if (i == (uint32_t)tmp_state) {
				wanted = freq->freq_table[tmp_state];

				ret = dev_pm_opp_enable(dev, wanted);
				if (ret != 0) {
					bpu_dev_err(core, "Set BPU core pm opp enable failed\n");
				}
				continue;
			}
			ret = dev_pm_opp_disable(dev, freq->freq_table[i]);
			if (ret != 0) {
				bpu_dev_err(core, "Set BPU core pm opp disable failed\n");
			}
		}

		mutex_lock(&freq->lock);
		if (wanted < dvfs->rate) {
			ret = bpu_core_set_freq(dev, (unsigned long *)&wanted, 0);
		} else {
			ret = bpu_core_set_freq(dev,
					(unsigned long *)&wanted,
					DEVFREQ_FLAG_LEAST_UPPER_BOUND);
		}
		if (ret != 0) {
			mutex_unlock(&freq->lock);
			bpu_dev_err(core,
					"Set BPU core%d set freq level(%d) failed\n",
					core->index, tmp_level);
			return ret;
		}
		mutex_unlock(&freq->lock);
		core->power_level = tmp_level;
	}

	return ret;
}
EXPORT_SYMBOL(bpu_core_set_freq_level);
#endif

