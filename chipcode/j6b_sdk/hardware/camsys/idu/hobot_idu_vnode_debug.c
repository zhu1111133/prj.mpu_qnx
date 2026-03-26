/*
 * hobot-drivers/camsys/idu/hobot_idu_vnode_debug.c
 *
 * Copyright (C) 2020 horizon
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
#include <osal.h>
#include "hobot_idu_vnode_debug.h"
#include "vio_mem.h"
#define MAX_DUMP_FRAME 30U
//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
struct hobot_idu_debug_priv *g_debug_priv[IDU_DEV_NUM] = { NULL };
#ifdef __linux__
static int32_t dump_file_pre_check(struct hobot_idu_dev *idu, struct dc_hw *hw, u64 val)
{
	if (!osal_test_bit((uint32_t)VIO_NODE_START, &idu->vnode.state)) {
		IDU_VNODE_ERR("IDU is stop, can't dump\n");
		return -EINVAL;
	}

	if (hw->capture.base.enable == 0U) {
		IDU_VNODE_ERR("IDU%d capture is disabled\n", idu->port);
		return -EINVAL;
	}

	if (val > MAX_DUMP_FRAME) {
		IDU_VNODE_ERR("Dump frame cnt out of range (%lld > 30)\n", val);
		return -EINVAL;
	}

	return 0;
}

static int32_t dump_file_func(struct hobot_idu_dev *idu, struct dc_hw *hw, uint32_t index)
{
	struct ion_client *i_client = NULL;
	struct ion_handle *i_handle = NULL;
	struct frame_info cap_frame;
	void *vaddr;
	uint32_t frame_cnt;
	char file_name[60];
	struct file *dumpfile;
	uint32_t buf_size;
	int32_t ret;

	ret = vio_subdev_dqbuf(idu->vnode.och_subdev[OCHN_WRITEBACK], &cap_frame);
	if (ret == 0) {
#ifndef CONFIG_PCIE_HOBOT_EP_DEV_AI
		i_client = vio_get_ion_client(0);
		if (i_client == NULL) {
			vio_subdev_qbuf(idu->vnode.och_subdev[OCHN_WRITEBACK], &cap_frame);
			IDU_VNODE_ERR("Failed to get ion client\n");

			return -EFAULT;
		}
#endif
		i_handle = ion_import_dma_buf_with_shareid(i_client, cap_frame.ion_id[0][0]);
		if (IS_ERR_OR_NULL(i_handle)) {
			vio_subdev_qbuf(idu->vnode.och_subdev[OCHN_WRITEBACK], &cap_frame);
			IDU_VNODE_ERR("Failed to import dma buf\n");

			return -EFAULT;
		}

		vaddr = ion_map_kernel(i_client, i_handle);
		if (IS_ERR_OR_NULL(vaddr)) {
			ion_free(i_client, i_handle);
			vio_subdev_qbuf(idu->vnode.och_subdev[OCHN_WRITEBACK], &cap_frame);
			IDU_VNODE_ERR("Failed to map kernel\n");

			return -EFAULT;
		}

		frame_cnt = (uint32_t)osal_atomic_read(&idu->subnode.vsync.count);
		(void)snprintf(file_name, sizeof(file_name), "/userdata/idu%d_dump_%dx%d_nv12_i%d_f%d.yuv",
			idu->port, hw->capture.base.width, hw->capture.base.height, index, frame_cnt);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		dumpfile = filp_open(file_name, O_WRONLY | O_CREAT, 0644);
		if (IS_ERR_OR_NULL(dumpfile)) {
			ion_unmap_kernel(i_client, i_handle);
			ion_free(i_client, i_handle);
			vio_subdev_qbuf(idu->vnode.och_subdev[OCHN_WRITEBACK], &cap_frame);
			IDU_VNODE_ERR("Failed to open: %s\n", file_name);

			return -EFAULT;
		}

		buf_size = hw->capture.base.width * hw->capture.base.height * 3U / 2U;
		ret = (int32_t)kernel_write(dumpfile, vaddr, buf_size, &dumpfile->f_pos);
		if (ret < 0)
			IDU_VNODE_ERR("Failed to write: %s (ret = %d)\n", file_name, ret);

		ion_unmap_kernel(i_client, i_handle);
		ion_free(i_client, i_handle);
		filp_close(dumpfile, NULL);
		vio_subdev_qbuf(idu->vnode.och_subdev[OCHN_WRITEBACK], &cap_frame);
	} else {
		IDU_VNODE_WARN("No complete capture buffer\n");
	}

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t store_dump_file(void *data, u64 val)
{

	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_debug_priv *debug = (struct hobot_idu_debug_priv *)data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct hobot_idu_dev *idu = container_of(debug, struct hobot_idu_dev, debug);
	uint32_t i;
	struct dc_hw *hw;

	if (idu->hw == NULL) {
		IDU_VNODE_ERR("IDU%d hw is unregister\n", idu->port);
		return -EINVAL;
	}
	hw = idu->hw;

	ret = dump_file_pre_check(idu, hw, val);
	if (ret) {
		return ret;
	}

	for (i = 0; i < (uint32_t)val; i++) {
		idu->subnode.cap_end = 0;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret = osal_wait_event_interruptible_timeout(idu->subnode.cap_done, idu->subnode.cap_end == 1U, IDU_VNODE_WAIT_FE_TIME);
		if (ret <= 0) {
			IDU_VNODE_WARN("Can't dump file (%s)\n", ret ==0 ? "capture timeout" : "single interrupt");
			return ret;
		}

		ret = dump_file_func(idu, hw, i);
		if (ret) {
			return ret;
		}
	}

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
DEFINE_SIMPLE_ATTRIBUTE(dump_file, NULL, store_dump_file, "%llu\n");
#endif
static int store_config_log_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_debug_priv *debug = (struct hobot_idu_debug_priv *)data;

	debug->config_log = (uint32_t)val;

	return 0;
}
static int show_config_log_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_debug_priv *debug = (struct hobot_idu_debug_priv *)data;

	*val = debug->config_log;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
DEFINE_SIMPLE_ATTRIBUTE(config_log_enable, show_config_log_enable, store_config_log_enable, "%llu\n");

struct dentry *hobot_idu_vnode_create_debugfs(struct hobot_idu_debug_priv *debug_priv, uint8_t id)
{
	struct dentry *debugfs = NULL;
	char	devname[16] = {0, };

	(void)snprintf(devname, sizeof(devname), "%s%d", "idu_vnode", id);
	debugfs = debugfs_create_dir(devname, NULL);
	if (debugfs == NULL) {
		IDU_VNODE_ERR("[P%d]%s create debugfs fail\n", id, devname);
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("config_log_enable", (umode_t)0644, debugfs, debug_priv, &config_log_enable);
#ifdef __linux__
	debugfs_create_file("dump_file", (umode_t)0644, debugfs, debug_priv, &dump_file);
#endif
	g_debug_priv[id] = debug_priv;
	g_debug_priv[id]->id = id;

	return debugfs;
}