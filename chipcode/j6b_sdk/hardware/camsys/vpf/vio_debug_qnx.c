/**
 * @file: vio_debug_dev_qnx.c
 * @
 * @NO{S09E05C03}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "hobot_vpf_manager.h"
#include "vio_debug_dev.h"
#include "vio_debug_api.h"
#include "camsys.h"

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Print the statistic infomation of one pipeline chain;
 * @param[in] flow_id: pipe id;
 * @param[in] *buf: store statistic string;
 * @param[in] size: max string size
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
static ssize_t vio_print_delay_log(u32 flow_id, char *buf, size_t size)/*PRQA S 2775*/
{
	u32 i, j;
	size_t offset = 0;
	s32 len;
	char ip_name[7];
	struct vio_chain *vchain;
	struct module_stat *mstat;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	vchain = &vpf_dev->vcore.vchain[flow_id];
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
		"------------------------------- pipe %d vio info -------------------------------\n", flow_id);
	offset += (size_t)len;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
		"frameid  module FS              FE              QB              DQ\n");
	offset += (size_t)len;
	for (i = 0; i < MODULE_NUM; i++) {
		for (j = 0; j < MAX_DELAY_FRAMES; j++) {
			mstat = &vchain->mstat[i][j];
			(void)snprintf(ip_name, sizeof(ip_name), "%-6.6s", vio_get_ip_name(i));
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], size - offset,
				"%08d %s %08llu.%06llu %08llu.%06llu %08llu.%06llu %08llu.%06llu\n",
				mstat->sinfo[STAT_FS].frameid,
				ip_name,
				mstat->sinfo[STAT_FS].tv_sec % 100000000ULL,
				mstat->sinfo[STAT_FS].tv_usec,
				mstat->sinfo[STAT_FE].tv_sec % 100000000ULL,
				mstat->sinfo[STAT_FE].tv_usec,
				mstat->sinfo[STAT_QB].tv_sec % 100000000ULL,
				mstat->sinfo[STAT_QB].tv_usec,
				mstat->sinfo[STAT_DQ].tv_sec % 100000000ULL,
				mstat->sinfo[STAT_DQ].tv_usec);
			offset += (size_t)len;
		}
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], size - offset, "\n");
		offset += (size_t)len;
	}
	return (ssize_t)offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Set the pipeline id which used to show debug information;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @param[in] len: information string length;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vpf_fps_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	vpf_dev->flowid_mask = (u32)simple_strtoul(buf, NULL, 0);
	if (vpf_dev->flowid_mask == 0u)
		vpf_dev->flowid_mask = VIO_STREAM_MASK;
	return (ssize_t)len;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show the fps of every ip for each pipeline;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vpf_fps_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	ssize_t offset;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	offset = vio_fps_snapshot(buf, (size_t)VIO_DEBUG_PAGE_SIZE_64K, vpf_dev->flowid_mask);

	return offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(fps, 0660, vpf_fps_show, vpf_fps_store);/*PRQA S 4501,0636*/

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show the fps of every ip for each pipeline;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vpf_fps_stats_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	ssize_t offset = 0;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	offset = vio_fps_stats(buf, (size_t)VIO_DEBUG_PAGE_SIZE_64K, vpf_dev->flowid_mask);

	return offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(fps_stats, 0440, vpf_fps_stats_show, NULL);/*PRQA S 4501,0636*/

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show the timestamp of every ip in pipeline;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_delay_show(struct device *dev,
				struct device_attribute *attr, char* buf)
{
	ssize_t offset;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;

	offset = vio_print_delay_log(vpf_dev->stat_flow_id, buf, (size_t)VIO_DEBUG_PAGE_SIZE_64K);

	return offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Set the pipeline id which used to show debug information;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @param[in] len: information string length;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_delay_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	vpf_dev->stat_flow_id = (u32)simple_strtoul(buf, NULL, 0);
	if (vpf_dev->stat_flow_id >= VIO_MAX_STREAM)
		vpf_dev->stat_flow_id = VIO_MAX_STREAM - 1u;

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(vio_delay, 0660, vio_delay_show, vio_delay_store);/*PRQA S 4501,0636*/

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show drop frame id;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
static ssize_t vio_drop_info_show(struct device *dev,
				struct device_attribute *attr, char* buf)
{
	u32 i, j, index;
	s32 len;
	size_t offset = 0;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_core *vcore;
	struct vio_chain *vchain;
	struct vio_drop_mgr *drop_mgr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	vcore = &vpf_dev->vcore;
	for (i = 0; i < VIO_MAX_STREAM; i++) {
		vchain = &vcore->vchain[i];
		if (!osal_test_bit((u32)VIO_CHAIN_OPEN, &vchain->state))
			continue;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset,
					"pipe%2d: ", i);
		offset += (size_t)len;

		drop_mgr = &vchain->drop_mgr;
		index = drop_mgr->head_index;
		for (j = 0; j < DROP_INFO_NUM; j++) {
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset,
						"[F%08d] ", drop_mgr->drop_frameid[j]);
			offset += (size_t)len;
		}
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "\n");
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset,
					"      : ");
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset,
					"head_index %d ", index);
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset,
					"last_drop_frameid %d ", drop_mgr->last_drop_frameid);
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "\n");
		offset += (size_t)len;
	}

	return (ssize_t)offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that inject drop frame id;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @param[in] len: information string length;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_drop_info_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	u32 flow_id;

	flow_id = (u32)simple_strtoul(buf, NULL, 0);
	vio_set_drop_info(flow_id, 0xffffffff);

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(drop_info, 0660, vio_drop_info_show, vio_drop_info_store);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show the fps of every ip for each pipeline;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vpf_drop_stats_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	ssize_t offset = 0;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;

	offset = vio_drop_stats(buf, (size_t)VIO_DEBUG_PAGE_SIZE_64K, vpf_dev->flowid_mask);

	return offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(drop_stats, 0440, vpf_drop_stats_show, NULL);/*PRQA S 4501,0636*/

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show the fps of every ip for each pipeline;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_fmgr_stats_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	ssize_t offset = 0;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;

	offset = vio_fmgr_stats(buf, (size_t)VIO_DEBUG_PAGE_SIZE_64K, 0, vpf_dev->flowid_mask);

	return offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(fmgr_stats, 0440, vio_fmgr_stats_show, NULL);/*PRQA S 4501,0636*/

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show the fps of every ip for each pipeline;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vpf_delay_stats_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	ssize_t offset = 0;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	offset = vio_delay_stats(buf, (size_t)VIO_DEBUG_PAGE_SIZE_64K, vpf_dev->flowid_mask);

	return offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(delay_stats, 0440, vpf_delay_stats_show, NULL);/*PRQA S 4501,0636*/

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show vio chain path infomation;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @retval "= 0": failure
 * @retval "> 0": success
 * @param[out] *buf: store information string;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_path_stat_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	u32 i;
	size_t offset = 0;
	s32 len;
	struct vio_chain *vchain;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	for (i = 0; i < VIO_MAX_STREAM; i++) {
		vchain = &vpf_dev->vcore.vchain[i];
		if (vchain->path_info_size > 0u) {
			if (!osal_test_bit((u32)VIO_CHAIN_OPEN, &vchain->state))
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "(inactive)");
			else
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "(active)");
			offset += (size_t)len;

			(void)memcpy(&buf[offset], vchain->vpath, vchain->path_info_size);
			offset += vchain->path_info_size;
		}
	}

	return (ssize_t)offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(path_stat, 0440, vio_path_stat_show, NULL);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that enable/disable ip hardware resource;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @param[in] len: information string length;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_resource_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	s32 ret;
	char tmp_buf[32];
	char *token, *buf_ptr;
	u32 module_id = 0, hw_id = 0, enable = 0;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;

	(void)memcpy(tmp_buf, buf, 32);
	buf_ptr = tmp_buf;
	token = strsep(&buf_ptr, ",");
	if (token != NULL) {
		ret = kstrtouint(token, 10, &module_id);
		if (ret < 0)
			return ret;
	}

	token = strsep(&buf_ptr, ",");
	if (token != NULL) {
		ret = kstrtouint(token, 10, &hw_id);
		if (ret < 0)
			return ret;
	}

	token = strsep(&buf_ptr, ",");
	if (token != NULL) {
		ret = kstrtouint(token, 10, &enable);
		if (ret < 0)
			return ret;
	}
	if (module_id < MODULE_NUM && hw_id < MAX_HW_ID) {
		if (enable != 0u)
			vio_hw_resource_get(vpf_dev->vresource[module_id][hw_id]);
		else
			vio_hw_resource_put(vpf_dev->vresource[module_id][hw_id]);
	}

	return (ssize_t)len;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show ip hardware resource;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_resource_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	u32 i, j, k;
	size_t offset = 0;
	s32 len;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_hw_resource *vresource;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset,
		"=============== clock name info ==================\n");
	offset += (size_t)len;
	for (i = 0; i < MODULE_NUM; i++) {
		for (j = 0; j < MAX_HW_ID; j++) {
			vresource = vpf_dev->vresource[i][j];
			if (vresource == NULL)
				continue;

			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "M[%d, %d] %s%d: ",
				i, j, vio_get_ip_name(i), j);
			offset += (size_t)len;
			for (k = 0; k < (u32)vresource->nclocks; k++) {
#if 0 
				len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "%s ", vresource->clocks[k].id);
				offset += (size_t)len;
#endif
			}
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "\n");
			offset += (size_t)len;
		}
	}

	return (ssize_t)offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(vio_resource, 0660, vio_resource_show, vio_resource_store);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that do software reset of IP;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @param[in] len: information string length;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_reset_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	s32 ret;
	char tmp_buf[32];
	char *token, *buf_ptr;
	u32 module_id = 0, hw_id = 0;

	(void)memcpy(tmp_buf, buf, 32);
	buf_ptr = tmp_buf;
	token = strsep(&buf_ptr, ",");
	if (token != NULL) {
		ret = kstrtouint(token, 10, &module_id);
		if (ret < 0)
			return ret;
	}

	token = strsep(&buf_ptr, ",");
	if (token != NULL) {
		ret = kstrtouint(token, 10, &hw_id);
		if (ret < 0)
			return ret;
	}

	token = strsep(&buf_ptr, "\n");
	if (token == NULL)
		return ret;

	vio_reset_control(module_id, hw_id, token);

	return (ssize_t)len;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that show IP reset resource of IP;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_reset_show(struct device *dev, struct device_attribute *attr, char* buf)
{
	u32 i, j, k;
	size_t offset = 0;
	s32 len;
	struct vpf_device *vdevice;
	struct hobot_vpf_dev *vpf_dev;
	struct vio_hw_resource *vresource;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vdevice = (struct vpf_device *)dev_get_drvdata(dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	vpf_dev = (struct hobot_vpf_dev *)vdevice->ip_dev;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset,
		"=============== reset name info ==================\n");
	offset += (size_t)len;
	for (i = 0; i < MODULE_NUM; i++) {
		for (j = 0; j < MAX_HW_ID; j++) {
			vresource = vpf_dev->vresource[i][j];
			if (vresource == NULL)
				continue;

			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "M[%d, %d] %s%d: ",
				i, j, vio_get_ip_name(i), j);
			offset += (size_t)len;
			for (k = 0; k < (u32)vresource->nresets; k++) {
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "%s ", vresource->vreset[k].name);
				offset += (size_t)len;
			}
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], (size_t)VIO_DEBUG_PAGE_SIZE_64K - offset, "\n");
			offset += (size_t)len;
		}
	}

	return (ssize_t)offset;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(vio_reset, 0660, vio_reset_show, vio_reset_store);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Debug interface that call vio recovery interface;
 * @param[in] *dev: point to struct device instance;
 * @param[in] *attr: point to struct device_attribute instance;
 * @param[in] buf: store information string;
 * @param[in] len: information string length;
 * @retval "> 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t vio_recovery_store(struct device *dev,
					struct device_attribute *attr,
					const char *buf, size_t len)
{
	s32 ret;
	char tmp_buf[32];
	char *token, *buf_ptr;
	u32 flow_id = 0, api_id = 0;
	struct vio_node *vnode = NULL;

	(void)memcpy(tmp_buf, buf, 32);
	buf_ptr = tmp_buf;
	token = strsep(&buf_ptr, ",");
	if (token != NULL) {
		ret = kstrtouint(token, 10, &flow_id);
		if (ret < 0)
			return ret;
	}

	token = strsep(&buf_ptr, "\n");
	if (token != NULL) {
		ret = kstrtouint(token, 10, &api_id);
		if (ret < 0)
			return ret;
	}

	if (api_id == 0u) {
		vnode = vio_get_vnode(flow_id, VIN_MODULE);
		vio_notify_recovery(vnode, VIO_OVERFLOW);
		vnode = vio_get_vnode(flow_id, ISP_MODULE);
		vio_notify_recovery(vnode, VIO_OVERFLOW);
	} else {
		vnode = vio_get_vnode(flow_id, YNR_MODULE);
		vio_recovery_done(vnode);
		vnode = vio_get_vnode(flow_id, PYM_MODULE);
		vio_recovery_done(vnode);
	}

	return (ssize_t)len;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static DEVICE_ATTR(vio_recovery, 0220, NULL, vio_recovery_store);

/**
 * Purpose: debug sys attributes
 * Value: NA
 * Range: hobot_vpf_manager.c
 * Attention: NA
 */
static struct attribute *debug_attributes[] = {
	&dev_attr_fps.attr,
	&dev_attr_drop_info.attr,
	&dev_attr_fps_stats.attr,
	&dev_attr_drop_stats.attr,
	&dev_attr_delay_stats.attr,
	&dev_attr_fmgr_stats.attr,
	&dev_attr_vio_delay.attr,
	&dev_attr_path_stat.attr,
	&dev_attr_vio_resource.attr,
	&dev_attr_vio_reset.attr,
	&dev_attr_vio_recovery.attr,
	NULL,
};

/**
 * Purpose: debug sys group attributes
 * Value: NA
 * Range: vio_debug_linux.c
 * Attention: NA
 */
static struct attribute_group debug_attr_group = {
	.attrs	= debug_attributes,
};

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Create sys node;
 * @param[in] *dev: point to struct device instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_debug_create(struct device *dev)
{
    s32 ret;

	ret = sysfs_create_group(&dev->kobj, &debug_attr_group);
	if (ret < 0)
		vio_err("%s: create debugfs failed (%d)\n", __func__, ret);

    return ret;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Destroy sys node;
 * @param[in] *dev: point to struct device instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void vio_debug_destroy(struct device *dev)
{
    sysfs_remove_group(&dev->kobj, &debug_attr_group);
}
#if 0
/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief The function show frame manager information;
 * @param[in] *s: point to struct seq_file instance;
 * @param[in] *unused: unused pointer;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_fmgr_stats_show(struct seq_file *s, void *unused)
{
	char buf[TMP_BUF];
	s32 len = 0;
	u32 i;

	for (i = 0; i < VIO_MAX_STREAM; i++) {
		len = vio_fmgr_stats(buf, TMP_BUF, i, (u64)1u << i);
		if (len != 0) {
			seq_printf(s, "%s", buf);
			(void)memset(buf, 0, TMP_BUF);
		}
	}

	return 0;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Open function of sys node;
 * @param[in] *devinode: point to struct inode instance;
 * @param[in] *file: point to struct file instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_fmgr_stats_open(struct inode *devinode, struct file *devfile)
{
	return single_open(devfile, vpf_fmgr_stats_show, devinode->i_private);
}

/**
 * Purpose: fmgr_stats node file operations
 * Value: NA
 * Range: vio_debug_linux.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct file_operations fmgr_stats_fops = {
	.open = vpf_fmgr_stats_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief The function show vio chain path information;
 * @param[in] *s: point to struct seq_file instance;
 * @param[in] *unused: unused pointer;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_vio_stats_show(struct seq_file *s, void *unused)
{
	u32 i;
	struct vio_chain *vchain;
	struct hobot_vpf_dev *vpf_dev;

	vpf_dev = vpf_get_drvdata();
	for (i = 0; i < VIO_MAX_STREAM; i++) {
		vchain = &vpf_dev->vcore.vchain[i];
		if (vchain->debug_info_size != 0u)
			seq_printf(s, "%s", vchain->debug_buf);
	}

	return 0;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Open function of sys node;
 * @param[in] *devinode: point to struct inode instance;
 * @param[in] *file: point to struct file instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_vio_stats_open(struct inode *devinode, struct file *devfile)
{
	return single_open(devfile, vpf_vio_stats_show, devinode->i_private);
}

/**
 * Purpose: vio_stats node file operations
 * Value: NA
 * Range: vio_debug_linux.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const struct file_operations vio_stats_fops = {
	.open = vpf_vio_stats_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Create sys node;
 * @param[in] *vpf_dev: point to struct hobot_vpf_dev instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vpf_create_debug_file(struct hobot_vpf_dev *vpf_dev)
{
	s32 ret = 0;

	vpf_dev->osdev.debug_root = debugfs_create_dir("vps", NULL);
	if (vpf_dev->osdev.debug_root == NULL) {
		vio_err("%s: failed to create debugfs root directory.\n", __func__);
		return -EINVAL;
	}

	vpf_dev->osdev.debug_file_fmgr_stats = debugfs_create_file("fmgr_stats", 0664,
						vpf_dev->osdev.debug_root,
						(void *)vpf_dev, &fmgr_stats_fops);
	if (IS_ERR(vpf_dev->osdev.debug_file_fmgr_stats)) {
		debugfs_remove_recursive(vpf_dev->osdev.debug_root);
		return (s32)PTR_ERR(vpf_dev->osdev.debug_file_fmgr_stats);
	}

	vpf_dev->osdev.debug_file_vio_stats = debugfs_create_file("vio_stats", 0664,
						vpf_dev->osdev.debug_root,
						(void *)vpf_dev, &vio_stats_fops);
	if (IS_ERR(vpf_dev->osdev.debug_file_vio_stats)) {
		debugfs_remove_recursive(vpf_dev->osdev.debug_file_fmgr_stats);
		debugfs_remove_recursive(vpf_dev->osdev.debug_root);
		return (s32)PTR_ERR(vpf_dev->osdev.debug_file_vio_stats);
	}
	return ret;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Destroy sys node;
 * @param[in] *vpf_dev: point to struct hobot_vpf_dev instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void vpf_destroy_debug_file(struct hobot_vpf_dev *vpf_dev)
{
	debugfs_remove_recursive(vpf_dev->osdev.debug_file_vio_stats);
	debugfs_remove_recursive(vpf_dev->osdev.debug_file_fmgr_stats);
	debugfs_remove_recursive(vpf_dev->osdev.debug_root);
}
#endif
