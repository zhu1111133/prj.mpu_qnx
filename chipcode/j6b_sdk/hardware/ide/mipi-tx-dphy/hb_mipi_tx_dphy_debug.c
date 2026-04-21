/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/ioctl.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/debugfs.h>
#endif
#include "osal.h"

#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_tx_dphy_debug.h"
#include "hb_mipi_common.h"

/************************************************
* Driver Struct
************************************************/

/************************************************
* Global variable
************************************************/
struct mipi_dphy_debug_pri_s *g_dphy_debug= NULL;

/************************************************
* Functions
************************************************/


static int store_trace_log_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	debug->trace_log = (uint32_t)val;

	return 0;
}
static int show_trace_log_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->trace_log;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(trace_log_enable, show_trace_log_enable, store_trace_log_enable, "%llu\n");

static int store_tx_fixed_lane_rate_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->param.tx_fixed_lane_rate = val;

	return 0;
}
static int show_tx_fixed_lane_rate_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->param.tx_fixed_lane_rate;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(tx_fixed_lane_rate_enable, show_tx_fixed_lane_rate_enable, store_tx_fixed_lane_rate_enable, "%llu\n");

static int store_tx_shadow_control_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->param.tx_shadow_control = val;

	return 0;
}
static int show_tx_shadow_control_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->param.tx_shadow_control;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(tx_shadow_control_enable, show_tx_shadow_control_enable, store_tx_shadow_control_enable, "%llu\n");

static int store_dsi_tx_shadow_control_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->param.dsi_tx_shadow_control = val;

	return 0;
}
static int show_dsi_tx_shadow_control_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->param.dsi_tx_shadow_control;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(dsi_tx_shadow_control_enable, show_dsi_tx_shadow_control_enable, store_dsi_tx_shadow_control_enable, "%llu\n");

static int store_clkprepare_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->param.clkprepare = val;

	return 0;
}
static int show_clkprepare_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->param.clkprepare;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(clkprepare_enable, show_clkprepare_enable, store_clkprepare_enable, "%llu\n");

static int store_clkzero_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->param.clkzero = val;

	return 0;
}
static int show_clkzero_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->param.clkzero;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(clkzero_enable, show_clkzero_enable, store_clkzero_enable, "%llu\n");

static int store_dataprepare_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->param.dataprepare = val;

	return 0;
}
static int show_dataprepare_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->param.dataprepare;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
DEFINE_SIMPLE_ATTRIBUTE(dataprepare_enable, show_dataprepare_enable, store_dataprepare_enable, "%llu\n");

static int store_datazero_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->param.datazero = val;

	return 0;
}
static int show_datazero_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)data;

	*val = debug->param.datazero;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
DEFINE_SIMPLE_ATTRIBUTE(datazero_enable, show_datazero_enable, store_datazero_enable, "%llu\n");
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_dphy_debug_config_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dphy_debug_pri_s *debug = (struct mipi_dphy_debug_pri_s *)s->private;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct hobot_mipi_tx_wrap_phy_s *dphy = container_of(debug, struct hobot_mipi_tx_wrap_phy_s, debug);

	seq_printf(s, "  MIPI DPHY %d config:\n", dphy->port );
	seq_printf(s, "    MIPI CSI State config:\n");
	seq_printf(s, "\t enable: %d\n", dphy->ctrl_state[0][0].enabled);
	seq_printf(s, "\t mipiclk: %d\n",dphy->ctrl_state[0][0].mipiclk);
	seq_printf(s, "\t settle: %d\n", dphy->ctrl_state[0][0].settle);
	seq_printf(s, "\t lane: %d\n", dphy->ctrl_state[0][0].lanemode);

	seq_printf(s, "    MIPI DSI State config:\n");
	seq_printf(s, "\t enable: %d\n", dphy->ctrl_state[0][1].enabled);
	seq_printf(s, "\t mipiclk: %d\n",dphy->ctrl_state[0][1].mipiclk);
	seq_printf(s, "\t settle: %d\n", dphy->ctrl_state[0][1].settle);
	seq_printf(s, "\t lane: %d\n", dphy->ctrl_state[0][1].lanemode);

	return 0;
}

static int mipi_dphy_debug_config_open(struct inode *_inode, struct file *fl)
{
	return single_open(fl, mipi_dphy_debug_config_show, _inode->i_private);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct file_operations mipi_dphy_debug_config_fops = {
	.open = mipi_dphy_debug_config_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

struct dentry *mipi_tx_dphy_create_debugfs(struct mipi_dphy_debug_pri_s *debug)
{
	struct dentry *debugfs = NULL;
	char           devname[16] = {0, };

	snprintf(devname, sizeof(devname), "%s", "mipi_tx_dphy");
	debugfs = debugfs_create_dir(devname, NULL);
	if (NULL == debugfs) {
		osal_pr_err("creat debugfs err");
		return NULL;
	}
	if (NULL == debug) {
		osal_pr_err("dphy debug is NULL\n");
		return NULL;
	}
	memset((void *)(debug), 0, sizeof(struct mipi_dphy_debug_pri_s));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("trace_log", 0644, debugfs, debug, &trace_log_enable);
	debugfs_create_file("config", 0644, debugfs, debug, &mipi_dphy_debug_config_fops);
	debugfs_create_file("tx_fixed_lane_rate", 0644, debugfs, debug, &tx_fixed_lane_rate_enable);
	debugfs_create_file("tx_shadow_control", 0644, debugfs, debug, &tx_shadow_control_enable);
	debugfs_create_file("dsi_tx_shadow_control", 0644, debugfs, debug, &dsi_tx_shadow_control_enable);
	debugfs_create_file("dataprepare", 0644, debugfs, debug, &dataprepare_enable);
	debugfs_create_file("datazero", 0644, debugfs, debug, &datazero_enable);
	debugfs_create_file("clkprepare", 0644, debugfs, debug, &clkprepare_enable);
	debugfs_create_file("clkzero", 0644, debugfs, debug, &clkzero_enable);

	g_dphy_debug = debug;

	return debugfs;
}

