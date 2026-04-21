/**
 * @file: hobot_iommu_stl.c
 * @
 * @NO{S17E10C02}
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E10C02-00005}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 - 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#define pr_fmt(fmt) "[litemmu-stl]: " fmt

#ifndef __QNX__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/of_device.h>
#include <linux/delay.h>
#include <osal_atomic.h>

#include "hobot_iommu_stl.h"

#ifdef pr_fmt
#undef pr_fmt
#define pr_fmt(fmt) "Litemmu STL: " fmt
#endif

#else
#include "hobot_diag.h"
#include "hobot_iommu_stl.h"
#include "osal.h"
#endif

#define HB_IOMMU_MAX_ERR_NUM			(0x2U)
#define HOBOT_IOMMU_STL_PWD_EN			(0x95F2D303U)
#define HOBOT_IOMMU_STL_PWD_DEFAULT		(0x0BADBEEFU)
#define HOBOT_IOMMU_STL_PWD_OFFSET		(0x40CU)
#define HOBOT_IOMMU_STL_FUSA_CTRL_OFFSET		(0x410U)
#define HOBOT_IOMMU_IRQ_MASK_OFFSET		(0x414U)
#define HOBOT_IOMMU_SET_MASK_OFFSET		(0x418U)
#define HOBOT_IOMMU_STATUS_MASK_OFFSET	(0x41CU)

#define HOBOT_IOMMU_LSW_MASK_BIT		(0x4U)
#define HOBOT_IOMMU_LSR_MASK_BIT		(0x2U)
#define HOBOT_IOMMU_LS_MASK_BIT			HOBOT_IOMMU_LSW_MASK_BIT | HOBOT_IOMMU_LSR_MASK_BIT
#define HOBOT_IOMMU_PARITY_MASK_BIT		(0x1U)

#define HOBOT_IOMMU_FUSA_MASK			HOBOT_IOMMU_LS_MASK_BIT | HOBOT_IOMMU_PARITY_MASK_BIT

#define HOBOT_IOMMU_PARITY_EN_BIT		(0x1U)

#define HOBOT_LITEMMU_VDSP_CORE_HWID	(0x0U)
#define HOBOT_LITEMMU_VDSP_IDMA_HWID	(0x1U)
#define HOBOT_LITEMMU_CAM_HWID			(0x2U)

#define HOBOT_LITEMMU_TIMEOUT			(200)
#define HOBOT_LITEMMU_SELFCHECK_TIMEOUT	(10)

#define LITEMMU_REG_CHECK_TIME			(3u)

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hobot_iommu_stl_map g_vdsp_idma_litemmu_stl_map [] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"parity error", HOBOT_IOMMU_PARITY_MASK_BIT, 10, 27, EventId_ParityErr, true},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"lock step read error", HOBOT_IOMMU_LSR_MASK_BIT, 10, 26, EventId_LockstepErr, true},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"lock step write error", HOBOT_IOMMU_LSW_MASK_BIT, 10, 26, EventId_LockstepErr, false},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hobot_iommu_stl_map g_vdsp_core_litemmu_stl_map [] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"parity error", HOBOT_IOMMU_PARITY_MASK_BIT, 10, 25, EventId_ParityErr, true},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"lock step read error", HOBOT_IOMMU_LSR_MASK_BIT, 10, 24, EventId_LockstepErr, true},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"lock step write error", HOBOT_IOMMU_LSW_MASK_BIT, 10, 24, EventId_LockstepErr, false},
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hobot_iommu_stl_map g_cam_litemmu_stl_map [] = {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"parity error", HOBOT_IOMMU_PARITY_MASK_BIT, 7, 158, EventId_ParityErr, true},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"lock step read error", HOBOT_IOMMU_LSR_MASK_BIT, 7, 157, EventId_LockstepErr, true},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	{"lock step write error", HOBOT_IOMMU_LSW_MASK_BIT, 7, 157, EventId_LockstepErr, false},
};

static void hobot_litemmu_readlcheck(struct hobot_iommu *iommu, void __iomem* reg_addr, uint32_t data)
{
	uint32_t i = 0;
	uint32_t readback_val = 0;
	int32_t ret = 0;

	for (i = 0; i < LITEMMU_REG_CHECK_TIME; i++) {
		readback_val = readl(reg_addr);

		if (readback_val == data) {
			/* update reg value record */
			break;
		}
	}

	if (LITEMMU_REG_CHECK_TIME == i) {
		osal_pr_err("Litemmu write-readback ckecking failed:[0x%pK] wish[0x%x] but[0x%x].\n",
				reg_addr, data, readback_val);
		ret = diag_send_event_software((uint16_t)iommu->module_id, (uint16_t)EventId_RBackErr, (uint8_t)CF_LEVEL, (uint8_t)EventStaFail);
		if (ret != 0) {
			osal_pr_err("Litemmu diag send event software failed\n");
		}
	}
}

static void hb_iommu_fusa_reg_set(struct hobot_iommu *iommu, uint32_t offset, uint32_t input_value)
{
	uint32_t value;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	value = readl(iommu->reg + offset);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	writel(HOBOT_IOMMU_STL_PWD_EN, iommu->reg + HOBOT_IOMMU_STL_PWD_OFFSET);
	writel((value | input_value), iommu->reg + offset);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	writel(HOBOT_IOMMU_STL_PWD_DEFAULT, iommu->reg + HOBOT_IOMMU_STL_PWD_OFFSET);
}

static void hb_iommu_fusa_reg_clear(struct hobot_iommu *iommu, uint32_t offset, uint32_t input_value)
{
	uint32_t value;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	value = readl(iommu->reg + offset);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	writel(HOBOT_IOMMU_STL_PWD_EN, iommu->reg + HOBOT_IOMMU_STL_PWD_OFFSET);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	writel(value & (~input_value), iommu->reg + offset);
	hobot_litemmu_readlcheck(iommu, iommu->reg + offset, value & (~input_value));
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	writel(HOBOT_IOMMU_STL_PWD_DEFAULT, iommu->reg + HOBOT_IOMMU_STL_PWD_OFFSET);
}

static void hb_iommu_fusa_reg_get(struct hobot_iommu *iommu, uint32_t offset, uint32_t *output_value)
{
	uint32_t value;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	value = readl(iommu->reg + offset);
	*output_value = value;
}

static void hobot_iommu_stl_clear_irq(struct hobot_iommu *iommu)
{
	hb_iommu_fusa_reg_clear(iommu, HOBOT_IOMMU_STATUS_MASK_OFFSET, HOBOT_IOMMU_FUSA_MASK);
}

static void hobot_iommu_stl_enable_irq(struct hobot_iommu *iommu, uint32_t enable)
{
	if (enable == 0U) {
		hb_iommu_fusa_reg_set(iommu, HOBOT_IOMMU_IRQ_MASK_OFFSET, HOBOT_IOMMU_FUSA_MASK);
	} else {
		hb_iommu_fusa_reg_clear(iommu, HOBOT_IOMMU_IRQ_MASK_OFFSET, HOBOT_IOMMU_FUSA_MASK);
	}
}

static void hobot_iommu_stl_enable_fusa_ctrl(struct hobot_iommu *iommu, uint32_t enable)
{
	if (enable == 1U) {
		hb_iommu_fusa_reg_set(iommu, HOBOT_IOMMU_STL_FUSA_CTRL_OFFSET, HOBOT_IOMMU_PARITY_EN_BIT);
	} else {
		hb_iommu_fusa_reg_clear(iommu, HOBOT_IOMMU_STL_FUSA_CTRL_OFFSET, HOBOT_IOMMU_PARITY_EN_BIT);
	}
}

static struct hobot_iommu_stl_map *hobot_iommu_inject_map_get(uint32_t hw_id, uint32_t *size)
{
	struct hobot_iommu_stl_map *stl_map = NULL;

	switch (hw_id) {
		case HOBOT_LITEMMU_VDSP_IDMA_HWID:
			stl_map = g_vdsp_idma_litemmu_stl_map;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*size = (uint32_t) sizeof(g_vdsp_idma_litemmu_stl_map) / sizeof(g_vdsp_idma_litemmu_stl_map[0]);
			break;
		case HOBOT_LITEMMU_VDSP_CORE_HWID:
			stl_map = g_vdsp_core_litemmu_stl_map;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*size = (uint32_t) sizeof(g_vdsp_core_litemmu_stl_map) / sizeof(g_vdsp_core_litemmu_stl_map[0]);
			break;
		case HOBOT_LITEMMU_CAM_HWID:
			stl_map = g_cam_litemmu_stl_map;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*size = (uint32_t) sizeof(g_cam_litemmu_stl_map) / sizeof(g_cam_litemmu_stl_map[0]);
			break;
		default:
			osal_pr_err("%s wrong hw_id %d\n", __func__, hw_id);
			stl_map = g_vdsp_idma_litemmu_stl_map;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			*size = (uint32_t) sizeof(g_vdsp_idma_litemmu_stl_map) / sizeof(g_vdsp_idma_litemmu_stl_map[0]);
			break;
	}

	return stl_map;
}

static u16 hobot_iommu_hw_err_check(struct hobot_iommu *iommu, u16 err_code, u8 *payload)
{
	u16 event_id;
	u32 i;
	u32 size;
	u32 status, tmp_status = 0;
	u32 match_flag = 0;
	struct hobot_iommu_stl_map *inject_map;

	inject_map = hobot_iommu_inject_map_get(iommu->hw_id, &size);
	for (i = 0; i < size; i++) {
		if (inject_map[i].err_code == err_code) {
			match_flag = 1;
			hb_iommu_fusa_reg_get(iommu, HOBOT_IOMMU_STATUS_MASK_OFFSET, &status);
			status &= inject_map[i].mask_bit;
			hb_iommu_fusa_reg_set(iommu, HOBOT_IOMMU_STATUS_MASK_OFFSET, status);
			if (status != 0u)
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				event_id = inject_map[i].event_id;
			tmp_status |= status;
		}
	}

	if (match_flag == 0u) {
		event_id = (u16)EventId_IrqErr;
	} else {
		if (tmp_status == 0u) {
			event_id = (u16)EventId_IntMisinfoErr;
		}
	}

	(void)memcpy(payload, (u8 *)&tmp_status, sizeof(tmp_status));
	osal_pr_debug("%s: tmp_status = 0x%x\n", __func__, tmp_status);

	return event_id;
}

static s32 hobot_iommu_hw_injection(struct hobot_iommu *iommu, u16 err_code, u16 source_id)
{
	s32 ret = 0;
	u32 size;
	struct hobot_iommu_stl_map *inject_map;

	inject_map = hobot_iommu_inject_map_get(iommu->hw_id, &size);
	if (source_id >= size) {
		osal_pr_err("%s wrong, source_id %d\n", __func__, source_id);
		return -EFAULT;
	}
	if (inject_map[source_id].err_code != err_code) {
		osal_pr_err("%s wrong err_code %d, should be %d\n", __func__, err_code, inject_map[source_id].err_code);
		return -EFAULT;
	}
	hb_iommu_fusa_reg_set(iommu, HOBOT_IOMMU_SET_MASK_OFFSET, inject_map[source_id].mask_bit);

	return ret;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver handle event interface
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
static int32_t hb_iommu_stl_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret;
	u16 event_id;
	u8 payload[MAX_PAYLOAD_SIZE];
	struct fchm_info info;
	struct hobot_iommu *iommu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	iommu = (struct hobot_iommu *) dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	memset(payload, 0, MAX_PAYLOAD_SIZE);
	event_id = hobot_iommu_hw_err_check(iommu, info.fchm_err_code, payload);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = diag_send_event_hardware_payload(hobot_iommu_stl_get_module_id(iommu->hw_id),
		event_id, (u8)NCF_LEVEL, (u8)EventStaFail, &info, payload);
	if (ret < 0) {
		osal_pr_err("%s: send event fail\n", __func__);
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = diag_send_event_hardware(hobot_iommu_stl_get_module_id(iommu->hw_id),
		event_id, (u8)NCF_LEVEL, (u8)EventStaSuccess, &info);

	osal_pr_debug("%s: err_code %d\n", __func__, info.fchm_err_code);

	return ret;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver inject test interface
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
static int32_t hb_iommu_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u16 err_source_id;
	u16 fchm_err_code;
	struct hobot_iommu *iommu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	iommu = (struct hobot_iommu *) dev;
	fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	err_source_id = cb_info->err_source_id;

	iommu->hb_iommu_stl->stl_ops.stl_enable(iommu);

	ret = hobot_iommu_hw_injection(iommu, fchm_err_code, err_source_id);
#ifdef __linux__
	osal_msleep(2);
#else
	osal_msleep(100);
#endif

	iommu->hb_iommu_stl->stl_ops.stl_disable(iommu);
	osal_pr_debug("%s: litemmu %d err_code %d source_id %d done\n", __func__,
		iommu->hw_id, fchm_err_code, err_source_id);

	return ret;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver selfcheck interface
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hb_iommu_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
	u32 i;
	u32 size;
	struct hobot_iommu *iommu;
	struct hobot_iommu_stl_map *inject_map;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	iommu = (struct hobot_iommu *) dev;
	inject_map = hobot_iommu_inject_map_get(iommu->hw_id, &size);

	osal_pr_info("%s: litemmu%d start\n", __func__, iommu->hw_id);

	iommu->hb_iommu_stl->stl_ops.stl_enable(iommu);
	for (i = 0; i < size; i++) {
		if (!inject_map[i].selfcheck)
			continue;
		osal_complete_reinit(&iommu->hb_iommu_stl->selfcheck_comp);
		hb_iommu_fusa_reg_set(iommu, HOBOT_IOMMU_SET_MASK_OFFSET, inject_map[i].mask_bit);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_complete_wait_interruptible_timeout(&iommu->hb_iommu_stl->selfcheck_comp, (uint64_t)HOBOT_LITEMMU_TIMEOUT);
		if (ret == 0) {
			osal_pr_err("Selfcheck get inject(%d %d) timeout\n", inject_map[i].fchm_id, inject_map[i].err_code);
		} else if (ret < 0) {
			osal_pr_err("Selfcheck get inject(%d %d) interrupted\n", inject_map[i].fchm_id, inject_map[i].err_code);
		} else {
			osal_pr_debug("Selfcheck get inject(%d %d) done\n", inject_map[i].fchm_id, inject_map[i].err_code);
		}
	}

	iommu->hb_iommu_stl->stl_ops.stl_disable(iommu);
	osal_pr_info("%s: litemmu%d done\n", __func__, iommu->hw_id);

	return 0;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver clear selfcheck inject interface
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
static int32_t hb_iommu_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
	int32_t ret = 0;
	u16 event_id;
	u32 status;
	struct fchm_info info;
	struct hobot_iommu *iommu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	iommu = (struct hobot_iommu *) dev;
	info.fchm_id = cb_info->fchm_err.fchm_id;
	info.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
	info.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	event_id = hobot_iommu_hw_err_check(iommu, info.fchm_err_code, (u8 *)&status);
	if (event_id == (u16)EventId_IntMisinfoErr || event_id == (u16)EventId_IrqErr)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = diag_send_event_hardware(hobot_iommu_stl_get_module_id(iommu->hw_id),
			(u16)EventId_CheckErr, (u8)NCF_LEVEL, (u8)EventStaFail, &info);

	event_id = hobot_iommu_hw_err_check(iommu, info.fchm_err_code, (u8 *)&status);
	if (status != 0u) {
		osal_pr_err("%s: clear irq status(0x%x) failed", __func__, status);
		return -EFAULT;
	}

	osal_complete(&iommu->hb_iommu_stl->selfcheck_comp);
	return 0;
}

/**
 * @NO{S09E04C04I}
 * @ASIL{B}
 * @brief: stitch stl driver periodic check interface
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
static int32_t hb_iommu_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
	s32 ret = 0;
	u32 value;
	struct hobot_iommu *iommu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	iommu = (struct hobot_iommu *) dev;
	if (osal_atomic_read(&iommu->hb_iommu_stl->stl_enable) > 0) {
		hb_iommu_fusa_reg_get(iommu, HOBOT_IOMMU_STL_PWD_OFFSET, &value);
		if (value != HOBOT_IOMMU_STL_PWD_DEFAULT) {
			osal_pr_err("%s: check error\n", __func__);
			ret = -EFAULT;
		}
	}

	return ret;
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl fusa error enable function;
 * @param[in] *dev: point to struct hobot_iommu instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_iommu_stl_enable(void *dev)
{
	struct hobot_iommu *iommu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	iommu = (struct hobot_iommu *) dev;
	if (osal_atomic_inc_return(&iommu->hb_iommu_stl->stl_enable) == 1) {
		//clk and powe on
		hobot_iommu_set_clk_enable(iommu, 1);
		//clear status
		hobot_iommu_stl_clear_irq(iommu);
		//clear mask
		hobot_iommu_stl_enable_irq(iommu, 1);
		//enable fusa ctrl
		hobot_iommu_stl_enable_fusa_ctrl(iommu, 1);
	}
	osal_pr_info("[P%d] %s: done\n", iommu->hw_id, __func__);
}

/**
 * @NO{S09E02C04I}
 * @ASIL{B}
 * @brief PYM stl fusa error disable function;
 * @param[in] *dev: point to struct hobot_iommu instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_iommu_stl_disable(void *dev)
{
	struct hobot_iommu *iommu;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	iommu = (struct hobot_iommu *) dev;
	if (osal_atomic_dec_return(&iommu->hb_iommu_stl->stl_enable) == 0) {
		//disable fusa ctrl
		hobot_iommu_stl_enable_fusa_ctrl(iommu, 0);
		//set irq mask
		hobot_iommu_stl_enable_irq(iommu, 0);
		//clear status
		hobot_iommu_stl_clear_irq(iommu);
		//clock and power off
		hobot_iommu_set_clk_enable(iommu, 0);
	}
	osal_pr_info("[P%d] %s: done\n", iommu->hw_id, __func__);
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief Intialize stl callback ops;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_iommu_stl_ops_init(struct hobot_iommu_stl *hb_iommu_stl)
{
	osal_atomic_set(&hb_iommu_stl->stl_enable, 0);
	hb_iommu_stl->stl_ops.stl_enable = hobot_iommu_stl_enable;
	hb_iommu_stl->stl_ops.stl_disable = hobot_iommu_stl_disable;
	//hb_iommu_stl->stl_ops.stl_disable_with_index = hobot_iommu_stl_disable_type;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief Deintialize stl callback ops;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_iommu_stl_ops_deinit(struct hobot_iommu_stl *hb_iommu_stl)
{
	hb_iommu_stl->stl_ops.stl_enable = NULL;
	hb_iommu_stl->stl_ops.stl_disable = NULL;
	hb_iommu_stl->stl_ops.stl_disable_with_index = NULL;
}

/**
 * @NO{S09E02C04}
 * @ASIL{B}
 * @brief PYM stl driver register with diagnose driver;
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_iommu_stl_register(uint32_t hw_id)
{
	s32 ret = 0;
	struct diag_fusa_register diag_info;
	struct hobot_iommu *iommu;
	struct hobot_iommu_stl *hb_iommu_stl;
	int32_t moduel_id;

	iommu = hobot_iommu_get_drvdata(hw_id);
	if (iommu == NULL) {
		osal_pr_debug("[P%d] %s: iommu is NULL\n", hw_id, __func__);
		return 0;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	moduel_id = hobot_iommu_stl_get_module_id(hw_id);
	if (moduel_id < 0) {
		osal_pr_err("[P%d] %s: invalid hw_id\n", hw_id, __func__);
		return moduel_id;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hb_iommu_stl = (struct hobot_iommu_stl *) osal_kzalloc(sizeof(struct hobot_iommu_stl), OSAL_KMALLOC_ATOMIC);
	if (hb_iommu_stl == NULL) {
		osal_pr_err("hb_iommu_stl is NULL");
		return -ENOMEM;
	}
	hobot_iommu_stl_ops_init(hb_iommu_stl);
	iommu->hb_iommu_stl = hb_iommu_stl;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	diag_info.module_id = moduel_id;
	diag_info.fusa_handler_cb = hb_iommu_stl_handler_cb;
	diag_info.inject_cb = hb_iommu_stl_inject_cb;
	diag_info.selfcheck_cb = hb_iommu_stl_selfcheck_cb;
	diag_info.clear_cb = hb_iommu_stl_clear_cb;
	diag_info.periodic_check_cb = hb_iommu_stl_periodic_check_cb;
	diag_info.data = iommu;
	osal_complete_init(&hb_iommu_stl->selfcheck_comp);

	(void)diag_set_stl_location(diag_info.module_id, (s8)KERNEL_SPACE_STL);
	ret = diag_fusa_func_register(&diag_info);
	if (ret < 0) {
		osal_pr_err("%s: diag_fusa_func_register fail, ret(%d)\n", __func__, ret);
		osal_kfree((void *)hb_iommu_stl);
		iommu->hb_iommu_stl = NULL;
		return -EFAULT;
	}
	iommu->hb_iommu_stl->stl_ops.stl_enable(iommu);

	osal_pr_info("%s: litemmu%d done\n", __func__, hw_id);

	return ret;
}

static void hobot_iommu_stl_unregister(uint32_t hw_id)
{
	struct hobot_iommu *iommu;
	int32_t moduel_id;

	iommu = hobot_iommu_get_drvdata(hw_id);
	if (iommu != NULL) {
		iommu->hb_iommu_stl->stl_ops.stl_disable(iommu);
		hobot_iommu_stl_ops_deinit(iommu->hb_iommu_stl);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		moduel_id = hobot_iommu_stl_get_module_id(hw_id);
		if (moduel_id >= 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			diag_fusa_func_unregister(hobot_iommu_stl_get_module_id(hw_id));
		}
		osal_kfree((void *)iommu->hb_iommu_stl);
		iommu->hb_iommu_stl = NULL;
		osal_pr_info("%s: litemmu%d done\n", __func__, hw_id);
	}
}

/**
 * @NO{S17E10C02I}
 * @ASIL{B}
 * @brief: litemmu stl driver init interface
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_iommu_stl_init(void)
{
	s32 ret = 0;
	u32 i, j;

	for (i = 0u; i < LITEMMU_MAX_HW_ID; i++) {
		ret = hobot_iommu_stl_register(i);
		if (ret < 0) {
			for (j = 0u; j < i; j++)
				hobot_iommu_stl_unregister(j);
			osal_pr_err("[P%d] %s: failed(%d)\n", i, __func__, ret);
			break;
		}
	}

	return ret;
}

int32_t hobot_iommu_stl_init_with_id(uint32_t hw_id)
{
	s32 ret = 0;

	if (hw_id >= LITEMMU_MAX_HW_ID) {
		osal_pr_err("%s: invalid hw_id:%d\n", __func__, hw_id);

		return -EINVAL;
	}

	ret = hobot_iommu_stl_register(hw_id);
	if (ret < 0) {
		osal_pr_err("%s: stl init failed\n", __func__);
	}

	return ret;
}

/**
 * @NO{S17E10C02I}
 * @ASIL{B}
 * @brief: litemmu stl driver exit interface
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
void hobot_iommu_stl_exit(void)
{
	u32 i;

	for (i = 0; i < LITEMMU_MAX_HW_ID; i++)
		hobot_iommu_stl_unregister(i);

	osal_pr_info("%s: done\n", __func__);
}

int32_t hobot_iommu_stl_deinit_with_id(uint32_t hw_id)
{
	if (hw_id >= LITEMMU_MAX_HW_ID) {
		osal_pr_err("%s: invalid hw_id:%d\n", __func__, hw_id);

		return -EINVAL;
	}

	hobot_iommu_stl_unregister(hw_id);

	return 0;
}

/* late_initcall(hobot_iommu_stl_init);
module_exit(hobot_iommu_stl_exit);

MODULE_AUTHOR("Zhang Jiahui<shiyao.zhang@horizon.auto>");
MODULE_DESCRIPTION("J6 Litemmu STL driver");
MODULE_LICENSE("Proprietary"); */