/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include "osal.h"
#ifdef __linux__
#include <linux/debugfs.h>
#endif
#include "hb_mipi_csi_device_debug.h"
#include "hb_mipi_csi_device_ops.h"
#include "hb_mipi_common.h"

#ifdef  MIPI_PRINT_INFO
#undef MIPI_PRINT_INFO
#endif
#define MIPI_PRINT_INFO "MIPI CSI TX DEBUG"

/************************************************
* Global variable
************************************************/
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct mipi_csi_dev_debug_pri_t *g_csi_debug[MAX_MIPI_TX] = {NULL};
#else
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct mipi_csi_dev_debug_pri_t *g_csi_debug[MAX_MIPI_TX] = {NULL, NULL};
#endif

/************************************************
* Functions
************************************************/

static int32_t store_curr_irq(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->irq_type = val;

	return 0;
}
static int32_t show_curr_irq(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	*val = debug->irq_list[debug->irq_type];

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(curr_irq, show_curr_irq, store_curr_irq, "%llu\n");

static int store_trace_log_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;

	debug->trace_log = (uint32_t)val;

	return 0;
}
static int show_trace_log_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;

	*val = debug->trace_log;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(trace_log_enable, show_trace_log_enable, store_trace_log_enable, "%llu\n");

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_dev_debug_config_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)s->private;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_priv_s *csi_priv = container_of(debug, struct mipi_csi_dev_priv_s, debug);

	seq_printf(s, "  MIPI DEV %d config:\n", csi_priv->port );
	seq_printf(s, "\t enable: %d\n", csi_priv->cfg.enable);
	seq_printf(s, "\t mipiclk: %d\n", csi_priv->cfg.mipiclk);
	seq_printf(s, "\t lane: %d\n", csi_priv->cfg.lanes);
	seq_printf(s, "\t datatype: %d\n", csi_priv->cfg.datatype);
	seq_printf(s, "\t width: %d\n", csi_priv->cfg.width);
	seq_printf(s, "\t height: %d\n", csi_priv->cfg.height);
	seq_printf(s, "\t linelenth: %d\n", csi_priv->cfg.linelenth);
	seq_printf(s, "\t framelenth: %d\n", csi_priv->cfg.framelenth);
	seq_printf(s, "\t ipi_lines: %d\n", csi_priv->cfg.ipi_lines);
	seq_printf(s, "\t settle: %d\n", csi_priv->cfg.settle);
	seq_printf(s, "\t lpclk_mode: %d\n", csi_priv->cfg.lpclk_mode);
	seq_printf(s, "\t vpg: %d\n", csi_priv->cfg.vpg);
	seq_printf(s, "\t vpg_mode: %d\n", csi_priv->cfg.vpg_mode);
	seq_printf(s, "\t vpg_hsyncpkt_en: %d\n", csi_priv->cfg.vpg_hsyncpkt_en);

	if (csi_priv->cfg.vpg != 0U) {
		seq_printf(s, "\t vpg timing:\n");
		seq_printf(s, "\t\t hbp :%d\n", g_csi_debug[csi_priv->port]->vpg_cfg.hbp);
		seq_printf(s, "\t\t hfp :%d\n", g_csi_debug[csi_priv->port]->vpg_cfg.hfp);
		seq_printf(s, "\t\t hs :%d\n", g_csi_debug[csi_priv->port]->vpg_cfg.hs);
		seq_printf(s, "\t\t vbp :%d\n", g_csi_debug[csi_priv->port]->vpg_cfg.vbp);
		seq_printf(s, "\t\t vfp :%d\n", g_csi_debug[csi_priv->port]->vpg_cfg.vfp);
		seq_printf(s, "\t\t vs :%d\n", g_csi_debug[csi_priv->port]->vpg_cfg.vs);
	}

	return 0;
}

static int mipi_dev_debug_config_open(struct inode *ind, struct file *fp)
{
	return single_open(fp, mipi_dev_debug_config_show, ind->i_private);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct file_operations mipi_dev_debug_config_fops = {
	.open = mipi_dev_debug_config_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static int32_t store_vpg_hbp(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	debug->vpg_cfg.hbp = (uint32_t)val;

	return 0;
}
static int32_t show_vpg_hbp(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	*val = debug->vpg_cfg.hbp;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(vpg_hbp, show_vpg_hbp, store_vpg_hbp, "%llu\n");

static int32_t store_vpg_hs(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	debug->vpg_cfg.hs = (uint32_t)val;

	return 0;
}
static int32_t show_vpg_hs(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	*val = debug->vpg_cfg.hs;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(vpg_hs, show_vpg_hs, store_vpg_hs, "%llu\n");

static int32_t store_vpg_hfp(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	debug->vpg_cfg.hfp = (uint32_t)val;

	return 0;
}
static int32_t show_vpg_hfp(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	*val = debug->vpg_cfg.hfp;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(vpg_hfp, show_vpg_hfp, store_vpg_hfp, "%llu\n");

static int32_t store_vpg_vfp(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	debug->vpg_cfg.vfp = (uint32_t)val;

	return 0;
}
static int32_t show_vpg_vfp(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	*val = debug->vpg_cfg.vfp;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(vpg_vfp, show_vpg_vfp, store_vpg_vfp, "%llu\n");

static int32_t store_vpg_vbp(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	debug->vpg_cfg.vbp = (uint32_t)val;

	return 0;
}
static int32_t show_vpg_vbp(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	*val = debug->vpg_cfg.vbp;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(vpg_vbp, show_vpg_vbp, store_vpg_vbp, "%llu\n");

static int32_t store_vpg_vs(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	debug->vpg_cfg.vs = (uint32_t)val;

	return 0;
}
static int32_t show_vpg_vs(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)data;
	*val = debug->vpg_cfg.vs;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(vpg_vs, show_vpg_vs, store_vpg_vs, "%llu\n");

static int32_t show_ipi_fifo_status(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)s->private;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_priv_s *csi_priv = container_of(debug, struct mipi_csi_dev_priv_s, debug);
	uint32_t ipi_fifo = 0, is_full = 0;

	ipi_fifo = mipi_csi_dev_get_ipi_fifo_status(csi_priv->port, csi_priv->regs);
	if (((ipi_fifo & (MIPI_CSI_TX_HD_FIFO_FULL| MIPI_CSI_TX_PL_FIFO_FULL)) != 0U)) {
		is_full = 1;
	}
	seq_printf(s, "%s\n", (is_full == 1u) ? "full" : "normal");

	return 0;
}

static int show_ipi_fifo_open(struct inode *ind, struct file *fp)
{
	return single_open(fp, show_ipi_fifo_status, ind->i_private);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct file_operations ipi_fifo_status_fops = {
	.open = show_ipi_fifo_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static int32_t show_idi_fifo_status(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = (struct mipi_csi_dev_debug_pri_t *)s->private;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_priv_s *csi_priv = container_of(debug, struct mipi_csi_dev_priv_s, debug);
	uint32_t ipi_fifo = 0, is_full = 0;

	ipi_fifo = mipi_csi_dev_get_idi_fifo_status(csi_priv->port, csi_priv->regs);
	if (((ipi_fifo & (MIPI_CSI_TX_HD_FIFO_FULL| MIPI_CSI_TX_PL_FIFO_FULL)) != 0U)) {
		is_full = 1;
	}
	seq_printf(s, "%s\n", (is_full == 1u) ? "full" : "normal");

	return 0;
}

static int show_idi_fifo_open(struct inode *ind, struct file *fp)
{
	return single_open(fp, show_idi_fifo_status, ind->i_private);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct file_operations idi_fifo_status_fops = {
	.open = show_idi_fifo_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

struct dentry *mipi_csi_dev_create_debugfs(struct mipi_csi_dev_debug_pri_t *debug, uint8_t id)
{
	struct dentry *debugfs = NULL;
	char           devname[16] = {0, };

	snprintf(devname, sizeof(devname), "%s%d", "mipi_csi_dev", id);
	debugfs = debugfs_create_dir(devname, NULL);
	if (NULL == debugfs) {
		MIPI_ERR("[P%d]create debugfs err\n", id);
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("curr_irq", 0644, debugfs, debug, &curr_irq);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("trace_log", 0644, debugfs, debug, &trace_log_enable);
	debugfs_create_file("config", 0644, debugfs, debug, &mipi_dev_debug_config_fops);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("vpg_hbp", 0644, debugfs, debug, &vpg_hbp);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("vpg_hs", 0644, debugfs, debug, &vpg_hs);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("vpg_hfp", 0644, debugfs, debug, &vpg_hfp);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("vpg_vbp", 0644, debugfs, debug, &vpg_vbp);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("vpg_vfp", 0644, debugfs, debug, &vpg_vfp);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("vpg_vs", 0644, debugfs, debug, &vpg_vs);

	debugfs_create_file("ipi_fifo", 0644, debugfs, debug, &ipi_fifo_status_fops);
	debugfs_create_file("idi_fifo", 0644, debugfs, debug, &idi_fifo_status_fops);

	g_csi_debug[id] = debug;
	debug->id = id;

	return debugfs;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void mipi_csi_dev_save_curr_irq(uint8_t id, enum mipi_csi_dev_irq_type_e type, uint32_t irq)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_csi_dev_debug_pri_t *debug = g_csi_debug[id];
	debug->irq_list[type] = irq;
}
