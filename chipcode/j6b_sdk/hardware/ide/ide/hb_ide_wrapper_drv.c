/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/of_device.h>
#include <linux/dev_printk.h>
#include <linux/platform_device.h>
#include <linux/reset.h>
#include <linux/clk.h>
#endif

#include <osal.h>
#include "hb_ide_wrapper_drv.h"

#define IDE_DEVICE_NAME "ide wrapper"
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ide_wrapper_dev *ide_wrapper = NULL;

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_idi_frame_id_set(uint32_t id, uint32_t vc, uint32_t set)
{
	int32_t ret;

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}

	if (vc >= (uint32_t)VC_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid virtual channel %d\n", vc);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_idi_frame_id_set(id, vc, set);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to set idi frame id mode\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_idi_frame_id_set);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_idi_frame_id_en(uint32_t id, uint32_t vc, uint32_t en)
{
	int32_t ret;

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}

	if (vc >= (uint32_t)VC_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid virtual channel %d\n", vc);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_idi_frame_id_en(id, vc, en);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to set idi frame id en\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_idi_frame_id_en);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_idi_frame_id_init(uint32_t id, uint32_t vc, uint16_t init_cnt)
{
	int32_t ret;

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}

	if (vc >= (uint32_t)VC_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid virtual channel %d\n", vc);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_idi_frame_id_init(id, vc, init_cnt);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to set idi frame id init cnt\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_idi_frame_id_init);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_idi_vc_mask(uint32_t id, uint32_t vc, bool mask)
{
	int32_t ret;

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}

	if (vc >= (uint32_t)VC_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid virtual channel %d\n", vc);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_idi_vc_mask(id, vc, mask);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to set idi vc mask\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_idi_vc_mask);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_dpi_colormode_set(uint32_t id, bool colorm)
{
	int32_t ret = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_dsi_dpicolorm(id, colorm);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to set dsi dpi color\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);
#endif
	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_dpi_colormode_set);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_dpi_shutdown(uint32_t id, bool shutdn)
{
	int32_t ret = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_dsi_dpishutdn(id, shutdn);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to set dpi shutdown\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);
#endif
	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_dpi_shutdown);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_dpi_update_cfg(uint32_t id, bool update)
{
	int32_t ret = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_dsi_dpiupdatecfg(id, update);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to update dpi cfg\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);
#endif
	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_dpi_update_cfg);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_dsi_tear_request(uint32_t id, bool active)
{
	int32_t ret = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_dsi_hw_tear_request(id, active);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to Activate Tearing Effect\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);
#endif
	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_dsi_tear_request);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_dsi_edpite_get(uint32_t id, uint32_t *te_indication)
{
	int32_t ret = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}
	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_mipi_tx_dsi_edpite(id, te_indication);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to get Tearing Effect Indication\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);
#endif
	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_dsi_edpite_get);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_path_cfg(uint32_t id, enum ide_tx_intf_e intf, int8_t data_type, uint32_t src_yuv)
{
	int32_t ret = 0;

	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
		dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
		return -EINVAL;
	}

	if ((uint32_t)intf >= (uint32_t)TX_NONE) {
		dev_err(ide_wrapper->dev, "Invalid tx interface %d\n", intf);
		return -EINVAL;
	}

	osal_spin_lock(&ide_wrapper->slock);
	ret = ide_dpi2ipi_wrapper_cfg(id, intf, data_type, src_yuv);
	if (0 != ret) {
		dev_err(ide_wrapper->dev, "Fail to set tx wrapper path and data type\n");
	}
	osal_spin_unlock(&ide_wrapper->slock);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_path_cfg);

#else
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_ide_wrapper_idi_path_cfg(uint32_t id, uint32_t width, uint32_t height, uint8_t vc_idx)
{
	int32_t ret = 0;
	if (id >= (uint32_t)TX_WRAP_ID_MAX) {
			dev_err(ide_wrapper->dev, "Invalid tx wrapper id %d\n", id);
			return -EINVAL;
		}

		osal_spin_lock(&ide_wrapper->slock);
		ret = ide_dpi2idi_cfg(id, width, height, vc_idx);
		if (0 != ret) {
			dev_err(ide_wrapper->dev, "Fail to set tx wrapper path\n");
		}
		osal_spin_unlock(&ide_wrapper->slock);

		return ret;
	}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrapper_idi_path_cfg);
#endif

 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hb_ide_wrapper_path_default_set(void)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hb_ide_wrapper_path_cfg(0, TX_IPI, RGB2YUV_OUT_DT_RGB888, 0);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	(void)hb_ide_wrapper_path_cfg(1, TX_IPI, RGB2YUV_OUT_DT_RGB888, 0);
#endif
}

static int32_t ide_wrapper_reset_get(struct ide_wrapper_dev *ide)
{
	struct device *dev = ide->dev;
	struct reset_control *rst = NULL;

	rst = devm_reset_control_get(dev, "ide_dpi0");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL(rst)) {
		dev_err(dev, "failed to get ide_dpi0\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(rst);
	}
	ide->dpi0_rst = rst;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	rst = devm_reset_control_get(dev, "ide_dpi1");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL(rst)) {
		dev_err(dev, "failed to get ide_dpi1\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(rst);
	}
	ide->dpi1_rst = rst;
#endif
	rst = devm_reset_control_get(dev, "ide_idi0");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL(rst)) {
		dev_err(dev, "failed to get idi0_rst\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(rst);
	}
	ide->idi0_rst = rst;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	rst = devm_reset_control_get(dev, "ide_idi1");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL(rst)) {
		dev_err(dev, "failed to get idi1_rst\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(rst);
	}
	rst = ide->idi1_rst;
#endif
	return 0;
}

 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ide_wrapper_reset_init(struct ide_wrapper_dev *ide)
{
	int32_t ret = 0;
	struct device *dev = ide->dev;

	ret = ide_wrapper_reset_get(ide);
	if (ret != 0) {
		return ret;
	}

	ret = reset_control_reset(ide->dpi0_rst);
	if (ret != 0) {
		dev_err(dev, "failed to reset dpi0\n");
		return ret;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	ret = reset_control_reset(ide->dpi1_rst);
	if (ret != 0) {
		dev_err(dev, "failed to reset dpi1\n");
		return ret;
	}
#endif
	ret = reset_control_reset(ide->idi0_rst);
	if (ret != 0) {
		dev_err(dev, "failed to reset idi0\n");
		return ret;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	ret = reset_control_reset(ide->idi1_rst);
	if (ret != 0) {
		dev_err(dev, "failed to reset idi1\n");
		return ret;
	}
#endif
	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hb_ide_wrppaer_reset_dpi(uint32_t id)
{
	int32_t ret = 0;

	osal_raw_spin_lock(&ide_wrapper->reset_lock);
	if (id == (uint32_t)TX_WRAP0) {
		ret = reset_control_reset(ide_wrapper->dpi0_rst);
		if (ret != 0) {
			osal_raw_spin_unlock(&ide_wrapper->reset_lock);
			dev_err(ide_wrapper->dev, "failed to reset dpi0\n");
			return ret;
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else if (id == (uint32_t)TX_WRAP1) {
		ret = reset_control_reset(ide_wrapper->dpi1_rst);
		if (ret != 0) {
			osal_raw_spin_unlock(&ide_wrapper->reset_lock);
			dev_err(ide_wrapper->dev, "failed to reset dpi1\n");
			return ret;
		}
#endif
	} else {
#ifdef __linux__
		dev_err(ide_wrapper->dev, "invalid id %d\n", id);
#endif
		ret = -EINVAL;
	}
	osal_raw_spin_unlock(&ide_wrapper->reset_lock);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_ide_wrppaer_reset_dpi);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hb_ide_wrppaer_reset_idi(uint32_t id)
{
	int32_t ret = 0;

	osal_raw_spin_lock(&ide_wrapper->reset_lock);
	if (id == (uint32_t)TX_WRAP0) {
		ret = reset_control_reset(ide_wrapper->idi0_rst);
		if (ret != 0) {
			osal_raw_spin_unlock(&ide_wrapper->reset_lock);
			dev_err(ide_wrapper->dev, "failed to reset idi0\n");
			return ret;
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else if (id == (uint32_t)TX_WRAP1) {
		ret = reset_control_reset(ide_wrapper->idi1_rst);
		if (ret != 0) {
			osal_raw_spin_unlock(&ide_wrapper->reset_lock);
			dev_err(ide_wrapper->dev, "failed to reset idi1\n");
			return ret;
		}
#endif
	} else {
#ifdef __linux__
		dev_err(ide_wrapper->dev, "invalid id %d\n", id);
#endif
		ret = -EINVAL;
	}
	osal_raw_spin_unlock(&ide_wrapper->reset_lock);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hb_ide_wrppaer_reset_idi);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
void hb_ide_wrapper_reset_lock(void)
{
	osal_raw_spin_lock(&ide_wrapper->reset_lock);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hb_ide_wrapper_reset_lock);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
void hb_ide_wrapper_reset_unlock(void)
{
	osal_raw_spin_unlock(&ide_wrapper->reset_lock);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(hb_ide_wrapper_reset_unlock);

static int32_t ide_wrapper_probe(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct resource *res = NULL;
	struct device *dev = &pdev->dev;

#ifdef __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ide_wrapper = devm_kzalloc(dev, sizeof(struct ide_wrapper_dev), GFP_KERNEL);
#else
	ide_wrapper = osal_kzalloc(sizeof(struct ide_wrapper_dev), 0);
#endif
	if (NULL == ide_wrapper) {
		dev_err(dev, "Fail to alloc struct ide_wrapper_dev\n");
		return -EFAULT;
	}

	ide_wrapper->dev = dev;
	ide_wrapper->pdev = pdev;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&ide_wrapper->slock);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_raw_spin_init(&ide_wrapper->reset_lock);

#ifdef __linux__
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ide_wrapper->iomem = devm_ioremap_resource(dev, res);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(ide_wrapper->iomem)) {
		dev_err(dev, "Fail to ioremap ide wrapper register\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(ide_wrapper->iomem);
	}
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	ret = ide_wrapper_reset_init(ide_wrapper);
	if (ret != 0) {
		return ret;
	}

	ide_wrapper->tx0_apb = devm_clk_get_optional(dev, "mipi_tx0_apb");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(ide_wrapper->tx0_apb)) {
		dev_err(dev, "failed to get tx0_apb\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(ide_wrapper->tx0_apb);
	}
	ide_wrapper->tx1_apb = devm_clk_get_optional(dev, "mipi_tx1_apb");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(ide_wrapper->tx1_apb)) {
		dev_err(dev, "failed to get tx1_apb\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		return PTR_ERR(ide_wrapper->tx1_apb);
	}

	ret = clk_prepare_enable(ide_wrapper->tx0_apb);
	if (ret < 0) {
		dev_err(dev, "Failed to prepare/enable tx0_apb.\n");
		return ret;
	}

	ret = clk_prepare_enable(ide_wrapper->tx1_apb);
	if (ret < 0) {
		clk_disable_unprepare(ide_wrapper->tx0_apb);
		dev_err(dev, "Failed to prepare/enable tx1_apb.\n");
		return ret;
	}
#endif
#elif defined(HOBOT_MCU_CAMSYS)
	ide_wrapper->iomem = camsys_get_dev(DEV_ID_IDE)->base_reg;
#endif
	ide_set_ioreg_addr(ide_wrapper->iomem);
	hb_ide_wrapper_path_default_set();

#if IS_ENABLED(CONFIG_HOBOT_IDE_STL)
	ide_fusa_enable();
#endif

	return ret;
}
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ide_wrapper_remove(struct platform_device *pdev)
{

#if IS_ENABLED(CONFIG_HOBOT_IDE_STL)
	ide_fusa_disable();
#endif

#ifdef __linux__
	clk_disable_unprepare(ide_wrapper->tx0_apb);
	clk_disable_unprepare(ide_wrapper->tx1_apb);
#endif

#ifdef __linux__
	devm_kfree(&pdev->dev, ide_wrapper);
#else
	osal_free(ide_wrapper);
#endif
	ide_wrapper = NULL;
	osal_pr_info("ide wrapper drv exit\n");

	return 0;
}

#ifdef __linux__
static const struct of_device_id ide_of_match[] = {
	{.compatible = "hobot,ide"},
	{},
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, ide_of_match);

#ifdef CONFIG_PM_SLEEP
static int32_t hb_ide_wrapper_suspend(struct device *dev)
{
	dev_info(dev, "ide_wrapper system suspend\n");

	return 0;
}

static int32_t hb_ide_wrapper_resume(struct device *dev)
{
	dev_info(dev, "ide_wrapper system resume\n");

	return 0;
}

static int32_t hb_ide_wrapper_runtime_suspend(struct device *dev)
{
	dev_info(dev, "ide_wrapper runtime suspend\n");

	return 0;
}

static int32_t hb_ide_wrapper_runtime_resume(struct device *dev)
{
	dev_info(dev, "ide_wrapper runtime resume\n");

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
_DEFINE_DEV_PM_OPS(
	hb_ide_wrapper_pm,
	hb_ide_wrapper_suspend, hb_ide_wrapper_resume,
	hb_ide_wrapper_runtime_suspend, hb_ide_wrapper_runtime_resume,
	NULL);
#endif

static struct platform_driver ide_wrapper_driver = {
	.probe = ide_wrapper_probe,
	.remove = ide_wrapper_remove,
	.driver = {
		.name = IDE_DEVICE_NAME,
		.of_match_table = of_match_ptr(ide_of_match),
#ifdef CONFIG_PM_SLEEP
		.pm = &hb_ide_wrapper_pm,
#endif
	},
};

static int32_t __init ide_wrapper_init(void)
{
	int32_t ret;

	ret = platform_driver_register(&ide_wrapper_driver);
	if (ret) {
		ide_err("ide wrppaer driver register error\n");
	}

	return ret;
}

static void __exit ide_wrapper_exit(void)
{
	platform_driver_unregister(&ide_wrapper_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_init(ide_wrapper_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
module_exit(ide_wrapper_exit);

MODULE_LICENSE("GPL v2");
#endif
