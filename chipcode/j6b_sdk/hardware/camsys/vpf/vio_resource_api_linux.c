/**
 * @file: vio_resource_api_linux.c
 * @
 * @NO{S090E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vio_node_api.h"
#include "hobot_vpf_manager.h"

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Power up and enable clock;
 * @param[in] *vresource: point to struct vio_hw_resource instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_hw_resource_get_os(struct vio_hw_resource *vresource)
{
	s32 ret = 0;

	dev_info(vresource->dev, "%s start\n", __func__);
	ret = pm_runtime_get_sync(vresource->dev);
	if (ret < 0) {
		dev_err(vresource->dev, "pm_runtime_get_sync failed\n");
		return ret;
	}

	ret = clk_bulk_prepare_enable(vresource->nclocks, vresource->clocks);
	if (ret < 0) {
		dev_err(vresource->dev, "clk_bulk_prepare_enable failed\n");
		pm_runtime_put_sync(vresource->dev);
		return ret;
	}

	dev_info(vresource->dev, "%s done\n", __func__);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Power up and enable clock;
 * @param[in] *vresource: point to struct vio_hw_resource instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_hw_resource_put_os(struct vio_hw_resource *vresource)
{
	s32 ret = 0;

	dev_info(vresource->dev, "%s start\n", __func__);
	clk_bulk_disable_unprepare(vresource->nclocks, vresource->clocks);

	ret = pm_runtime_put_sync(vresource->dev);
	if (ret < 0) {
		dev_err(vresource->dev, "pm_runtime_get_sync failed\n");
		return ret;
	}

	dev_info(vresource->dev, "%s done\n", __func__);

    return ret;
}

/*
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Do reset operation;
 * @param[in] module_id: module id;
 * @param[in] hw_id: hardware id;
 * @param[in] *name: reset name;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_reset_control_os(u32 module_id, u32 hw_id, const char *name)
{
	s32 i, ret;
	struct vio_hw_resource *vresource;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_reset *vreset;

	vpf_dev = vpf_get_drvdata();
	vresource = vpf_dev->vresource[module_id][hw_id];
	if (vresource == NULL) {
		vio_err("%s: module_id %d, hw_id %d not register\n",
			__func__, module_id, hw_id);
		return -EFAULT;
	}

	for (i = 0; i < vresource->nresets; i++) {
		vreset = &vresource->vreset[i];
		if (strcmp(name, vreset->name) == 0)
			break;
	}

	if (i == vresource->nresets) {
		dev_warn(vresource->dev, "%s: rstc %s not support\n",
			__func__, name);
		return -EINVAL;
	}

	ret = reset_control_reset(vreset->rstc);
	if (ret < 0) {
		dev_err(vresource->dev, "%s: reset_control_reset %s is fail(%d)\n",
			__func__, name, ret);
		return ret;
	}

	dev_info(vresource->dev, "%s: %s reset done\n", __func__, name);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get clock frequence;
 * @param[in] module_id: module id;
 * @param[in] hw_id: hardware id;
 * @param[in] *name: clock name;
 * @retval frequence value
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
u64 vio_hw_get_clk_gate_os(u32 module_id, u32 hw_id, const char *name)
{
	s32 i;
	u64 frequency = 0;
	struct vio_hw_resource *vresource;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	vresource = vpf_dev->vresource[module_id][hw_id];
	if (vresource == NULL) {
		vio_err("%s: module_id %d, hw_id %d not register\n",
			__func__, module_id, hw_id);
		return frequency;
	}

	for (i = 0; i < vresource->nclocks; i++) {
		if (strcmp(name, vresource->clocks[i].id) == 0)
			break;
	}

	if (i == vresource->nresets) {
		dev_err(vresource->dev, "%s: clk %s not support\n",
			__func__, name);
		return frequency;
	}

	frequency = clk_get_rate(vresource->clocks[i].clk);

	return frequency;
}


