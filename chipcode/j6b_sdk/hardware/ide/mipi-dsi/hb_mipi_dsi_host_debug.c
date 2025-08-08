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
#include <linux/platform_device.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/poll.h>
#include <linux/eventpoll.h>
#include <linux/interrupt.h>
#include <linux/mm.h>
#include <linux/dma-mapping.h>
#include <linux/of_address.h>
#include <linux/of_dma.h>
#include <linux/of_platform.h>
#include <linux/of_irq.h>
#include <linux/wait.h>
#include <linux/kthread.h>
#include <linux/debugfs.h>
#endif

#include "osal.h"
#include "hb_mipi_dsi_host_debug.h"
#include "hb_mipi_dsi_host.h"
#include "hb_mipi_common.h"

/************************************************
* Driver Struct
************************************************/

/************************************************
* Global variable
************************************************/
static struct mipi_dsi_host_debug_pri_t *g_debug[MAX_MIPI_TX] = {NULL, NULL};
/************************************************
* Functions
************************************************/
static int32_t show_irq_status(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_host_debug_pri_t *debug = (struct mipi_dsi_host_debug_pri_t *)data;
	uint16_t            cnt = 0;
	uint16_t            id = (uint16_t)debug->id;
	uint16_t            total = (uint16_t)debug->irq_cnt;

	MIPI_INFO("[P%d]irq dump:\n", id);
	for (cnt = 0; cnt < debug->irq_cnt; cnt++) {
		if (cnt >= DSI_DEBUG_NUM)
			break;
		MIPI_INFO("[P%d]%d %s: 0x%x\n", id, debug->fchm[cnt], debug->irq_name[cnt], debug->irq_status[cnt]);
	}
	*val = total;

	return 0;
}

static int32_t store_curr_irq(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_host_debug_pri_t *debug = (struct mipi_dsi_host_debug_pri_t *)data;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	debug->irq_type = val;

	return 0;
}

static int32_t show_curr_irq(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_host_debug_pri_t *debug = (struct mipi_dsi_host_debug_pri_t *)data;

	*val = debug->irq_list[debug->irq_type];

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(irq_status, show_irq_status, NULL, "%llu\n");
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
DEFINE_SIMPLE_ATTRIBUTE(curr_irq, show_curr_irq, store_curr_irq, "%llu\n");

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_dsi_debug_config_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct mipi_dsi_host_debug_pri_t *debug = (struct mipi_dsi_host_debug_pri_t *)s->private;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	struct mipi_dsi_host_priv_s *dsi_priv = container_of(debug, struct mipi_dsi_host_priv_s, debug);

	seq_printf(s, "  MIPI DSI %d config:\n", dsi_priv->port);
	seq_printf(s, "\t enable: %d\n", dsi_priv->cfg.enable);
	seq_printf(s, "\t mipiclk: %d\n", dsi_priv->cfg.mipiclk);
	seq_printf(s, "\t lane: %d\n", dsi_priv->cfg.lanes);
	seq_printf(s, "\t color_coding: %d\n", dsi_priv->cfg.color_coding);
	seq_printf(s, "\t width: %d\n", dsi_priv->cfg.width);
	seq_printf(s, "\t height: %d\n", dsi_priv->cfg.height);
	seq_printf(s, "\t hline: %d\n", dsi_priv->cfg.hline);
	seq_printf(s, "\t hbp: %d\n", dsi_priv->cfg.hbp);
	seq_printf(s, "\t hsa: %d\n", dsi_priv->cfg.hsa);
	seq_printf(s, "\t vfp: %d\n", dsi_priv->cfg.vfp);
	seq_printf(s, "\t vbp: %d\n", dsi_priv->cfg.vbp);
	seq_printf(s, "\t vsa: %d\n", dsi_priv->cfg.vsa);
	seq_printf(s, "\t lp_cmd_en: %d\n", dsi_priv->cfg.lp_cmd_en);
	seq_printf(s, "\t video_mode: %d\n", dsi_priv->cfg.video_mode);
	seq_printf(s, "\t vpg: %d\n", dsi_priv->cfg.vpg);

	return 0;
}

static int mipi_dsi_debug_config_open(struct inode *ind, struct file *fp)
{
	return single_open(fp, mipi_dsi_debug_config_show, ind->i_private);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct file_operations mipi_dsi_debug_config_fops = {
	.open = mipi_dsi_debug_config_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

struct dentry *mipi_dsi_host_create_debugfs(struct mipi_dsi_host_debug_pri_t *debug, uint8_t id)
{
	struct dentry *debugfs = NULL;
	char           hostname[MIPI_DSI_HOST_NAME_LENGTH] = {0, };

	snprintf(hostname, sizeof(hostname), "%s%d", "mipi_dsi_host", id);
	debugfs = debugfs_create_dir(hostname, NULL);
	if (NULL == debugfs) {
		MIPI_ERR("[P%d]create debugfs err\n", id);
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("irq_status", 0644, debugfs, debug, &irq_status);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("curr_irq", 0644, debugfs, debug, &curr_irq);
	debugfs_create_file("config", 0644, debugfs, debug, &mipi_dsi_debug_config_fops);
	g_debug[id] = debug;
	debug->id = id;

	return debugfs;
}

void mipi_dsi_host_save_irq(uint8_t id, uint16_t fchm, char *name, uint32_t status, enum mipi_dsi_host_irq_type_e type)
{
	struct mipi_dsi_host_debug_pri_t *debug = g_debug[id];
	uint8_t cnt = 0;

	if (NULL == debug)
		return;
	cnt = (uint8_t)(debug->irq_cnt % DSI_DEBUG_NUM);
	debug->fchm[cnt] = fchm;
	debug->irq_status[cnt] = status;
	debug->irq_list[type] = status;
	strncpy(debug->irq_name[cnt], name, sizeof(debug->irq_name[cnt]));
	debug->irq_cnt++;
}

void mipi_dsi_host_save_curr_irq(uint8_t id, enum mipi_dsi_host_irq_type_e type, uint32_t irq)
{
	struct mipi_dsi_host_debug_pri_t *debug = g_debug[id];

	debug->irq_list[type] = irq;
}
