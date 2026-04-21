/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file hb_wdt_stl.c
 *
 * @NO{S17E05C01}
 * @ASIL{B}
 */
#ifdef __linux__
#include <linux/platform_device.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#else
#include <regmap.h>
#endif

#include "hb_wdt_stl.h"
#include "hb_wdt_stl_info.h"

#ifdef CONFIG_HOBOT_STL_WATCHDOG
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Check whether the watchdog timeout error status is right.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 * @param[in] status_offset: Address offset of fusa error status
 * @param[in] bit_offset: Bit offset of watchdog timeout error
 * @param[in] wdt_index: Watchdog index
 *
 * @retval "true": The watchdog timeout error status is right.
 * @retval "false": The watchdog timeout error status is wrong.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static bool hb_wdt_stl_check_timeout_err_status(struct hb_wdt *hb_wdt_ptr,
						uint32_t       status_offset,
						uint32_t       bit_offset,
						uint32_t       wdt_index)
{
	bool	 ret = false;
	int32_t	 regmap_ret;
	uint32_t value;
	uint32_t status_mask;
	status_mask = (uint32_t)(BIT(wdt_index + bit_offset));
	regmap_ret = regmap_read(hb_wdt_ptr->map, status_offset, &value);
	if (regmap_ret) {
		dev_warn(hb_wdt_ptr->dev, "regmap read from 0x%x failed, ret %d\n",
			 status_offset, ret);
		ret = false;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	if (value & status_mask)
		ret = true;
exit:
	return ret;
}
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Clear watchdog timeout error status
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 * @param[in] password_offset: Address offset of fusa password
 * @param[in] status_offset: Address offset of fusa error status
 * @param[in] bit_offset: Bit offset of watchdog timeout error
 * @param[in] wdt_index: Watchdog index
 *
 * @retval "= 0": Clear watchdog timeout error status successfully.
 * @retval "< 0": Fail to clear watchdog timeout error status.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hb_wdt_stl_clear_timeout_err_status(struct hb_wdt *hb_wdt_ptr,
						   uint32_t password_offset,
						   uint32_t status_offset,
						   uint32_t bit_offset,
						   uint32_t wdt_index)
{
	int32_t	 ret = 0;
	uint32_t value;
	uint32_t status_mask;
	ret = regmap_write(hb_wdt_ptr->map, password_offset, FUSA_PASSWD);
	if (ret) {
		dev_warn(hb_wdt_ptr->dev, "regmap write from 0x%x failed, ret %d\n",
			 password_offset, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	status_mask = (uint32_t)(BIT(wdt_index + bit_offset));
	ret = regmap_write_bits(hb_wdt_ptr->map, status_offset, status_mask,
				status_mask);
	if (ret) {
		dev_warn(
			hb_wdt_ptr->dev,
			"regmap update 0x%x failed, mask: 0x%x, value: 0x%x, ret %d\n",
			status_offset, status_mask, status_mask, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	ret = regmap_read(hb_wdt_ptr->map, status_offset, &value);
	if (ret) {
		dev_warn(hb_wdt_ptr->dev, "regmap read from 0x%x failed, ret %d\n",
			 status_offset, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	if (value & status_mask)
		ret = -1;
exit:
	return ret;
}
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Check whether the error code belongs to watchdog timeout error.
 *
 * @param[in] fchm_err_code: Fchm error code
 *
 * @retval "true": The error code belongs to watchdog timeout error.
 * @retval "false": The error code does not belong to watchdog timeout error.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool hb_wdt_stl_check_timeout_err(uint16_t fchm_err_code)
{
	bool ret = false;
	if ((fchm_err_code >= WDT_MP2_TIMEOUT_ERR_ERRCODE_START &&
	     fchm_err_code <= WDT_MP2_TIMEOUT_ERR_ERRCODE_END) ||
	    (fchm_err_code >= WDT_MP4_TIMEOUT_ERR_ERRCODE_START &&
	     fchm_err_code <= WDT_MP4_TIMEOUT_ERR_ERRCODE_END))
		ret = true;
	return ret;
}
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Check whether the error status is right.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 *
 * @retval "true": The error status is right.
 * @retval "false": The error status is wrong.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
bool hb_wdt_stl_check_err_status(struct hb_wdt *hb_wdt_ptr)
{
	uint32_t wdt_index;
	uint32_t status_offset;
	uint32_t bit_offset;
	bool	 ret = false;
	wdt_index = (uint32_t)(hb_wdt_ptr->id) % (uint32_t)(CPU_MP4_WDT_NUM);
	status_offset = SYSRST_STATUS_OFFSET;
	bit_offset = SYSREG_BIT_OFFSET;
	ret = hb_wdt_stl_check_timeout_err_status(hb_wdt_ptr, status_offset,
						  bit_offset, wdt_index);
	return ret;
}
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Clear the error status.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 *
 * @retval "= 0": Clear watchdog timeout error status successfully.
 * @retval "< 0": Fail to clear watchdog timeout error status.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_wdt_stl_clear_err_status(struct hb_wdt *hb_wdt_ptr)
{
	uint32_t wdt_index;
	int32_t	 ret = 0;
	uint32_t password_offset;
	uint32_t status_offset;
	uint32_t bit_offset;
	wdt_index = (uint32_t)(hb_wdt_ptr->id) % (uint32_t)(CPU_MP4_WDT_NUM);
	password_offset = PASSWD_OFFSET;
	status_offset = SYSRST_STATUS_OFFSET;
	bit_offset = SYSREG_BIT_OFFSET;
	ret = hb_wdt_stl_clear_timeout_err_status(
		hb_wdt_ptr, password_offset, status_offset, bit_offset, wdt_index);
	return ret;
}

#endif
#ifdef CONFIG_HOBOT_FCHM_FUSA
/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Switch the watchdog timeout error mask.
 *
 * @param[in] hb_wdt_ptr: Pointer to hobot watchdog device
 * @param[in] flag: Flag to operate the watchdog timeout error mask
 *
 * @retval "= 0": Clear watchdog timeout error status successfully.
 * @retval "< 0": Fail to clear watchdog timeout error status.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hb_wdt_stl_switch_timeout_fchm_err_mask(struct hb_wdt *hb_wdt_ptr, int8_t flag)
{
	int32_t	 ret;
	uint32_t value;
	uint32_t password_offset;
	uint32_t sysrst_mask_offset;
	uint32_t sysrst_bit_mask;
	password_offset = PASSWD_OFFSET;
	sysrst_mask_offset = SYSRST_MASK_OFFSET;
	if ((uint32_t)hb_wdt_ptr->id < (uint32_t)CPU_MP4_WDT_NUM) {
		sysrst_bit_mask = CPU_MP4_WWDT_SYSRST_BIT_MASK;
	} else {
		sysrst_bit_mask = CPU_MP2_WWDT_SYSRST_BIT_MASK;
	}
	ret = regmap_write(hb_wdt_ptr->map, password_offset, FUSA_PASSWD);
	if (ret) {
		dev_warn(hb_wdt_ptr->dev, "regmap write from 0x%x failed, ret %d\n",
			 password_offset, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto exit;
	}
	if (flag == (int8_t)SYSRST_INT_ON) {
		value = 0;
	} else {
		value = sysrst_bit_mask;
	}
	ret = regmap_write_bits(hb_wdt_ptr->map, sysrst_mask_offset,
				sysrst_bit_mask, value);
	if (ret) {
		dev_warn(
			hb_wdt_ptr->dev,
			"regmap update 0x%x failed, mask: 0x%x, value: 0x%x, ret %d\n",
			sysrst_mask_offset, sysrst_bit_mask, value, ret);
	}
exit:
	return;
}

/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Switch the watchdog timeout error mask.
 *
 * @param[in] err_type: Watchdog fchm error type
 * @param[in] wdt_index: Watchdog index
 * @param[in] flag: Flag to operate the fchm code detect switch
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hb_wdt_stl_code_detect_switch(uint32_t err_type, uint16_t wdt_index,
				   int8_t flag)
{
	uint16_t fchm_err_code = 0;
	uint16_t fchm_id = 0;
	if ((uint16_t)wdt_index < (uint16_t)CPU_MP4_WDT_NUM) {
		fchm_id = (uint16_t)FchmId_Cpu_Mp4;
		if (err_type == WDT_INT_ERR) {
			fchm_err_code = wdt_index + CPU_MP4_INT_ERRCODE_OFFSET;
		} else if (err_type == WDT_TIMEOUT_ERR) {
			fchm_err_code =
				wdt_index + CPU_MP4_TIMEOUT_ERRCODE_OFFSET;
		} else {
			/* do nothing */
		}
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	} else {
		fchm_id = (uint16_t)FchmId_Cpu_Mp2;
		wdt_index %= (uint16_t)(CPU_MP4_WDT_NUM);
		if (err_type == WDT_INT_ERR) {
			fchm_err_code = wdt_index + CPU_MP2_INT_ERRCODE_OFFSET;
		} else if (err_type == WDT_TIMEOUT_ERR) {
			fchm_err_code =
				wdt_index + CPU_MP2_TIMEOUT_ERRCODE_OFFSET;
		} else {
			/* do nothing */
		}
#endif
	}
	(void)fchm_code_detect_switch(fchm_id, fchm_err_code, flag);
}

/**
 * @NO{S17E05C02U}
 * @ASIL{B}
 * @brief Switch the watchdog timeout error answer core.
 *
 * @param[in] wdt_index: Watchdog index
 * @param[in] answer_core: Watchdog timeout error answer core
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void	hb_wdt_stl_set_answer_core(uint16_t wdt_index, int8_t answer_core)
{
	uint16_t fchm_err_code = 0;
	uint16_t fchm_id = 0;
	if ((uint16_t)wdt_index < (uint16_t)CPU_MP4_WDT_NUM) {
		fchm_id = (uint16_t)FchmId_Cpu_Mp4;
		fchm_err_code =
			wdt_index + CPU_MP4_TIMEOUT_ERRCODE_OFFSET;
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	} else {
		fchm_id = (uint16_t)FchmId_Cpu_Mp2;
		wdt_index %= (uint16_t)(CPU_MP4_WDT_NUM);
		fchm_err_code =
			wdt_index + CPU_MP2_TIMEOUT_ERRCODE_OFFSET;
#endif
	}
	(void)fchm_code_set_answer_core(fchm_id, fchm_err_code, answer_core);
}
#endif
