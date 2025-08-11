/*************************************************************
  ****                    COPYRIGHT NOTICE
  ****            Copyright      2020 Horizon Robotics, Inc.
  ****                    All rights reserved.
  *************************************************************/

#if defined __linux__
#include <linux/of.h>
#include <linux/module.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#elif defined __QNX__
#include "hobot_diag.h"
#endif
#include "hobot_lpwm_stl.h"
#include "hobot_lpwm_hw_reg.h"

#define LPWM_FCHM_INFO_NUM 100
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct lpwm_fusa g_fusa[LPWM_INUM];
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason 8_9_violation
uint32_t core_id = CORE_BEGIN_BIT;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason 8_9_violation
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t apb_id = APB_BEGIN_BIT;

static struct work_struct clear_work;
static struct work_struct handle_work;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason 8_9_violation
static struct workqueue_struct *clear_workqueue;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason 8_9_violation
static struct workqueue_struct *handle_workqueue;
//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
static osal_fifo_t lpwm_kfifo;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *lpwm_kfifo_buffer = NULL;

/**
 * @NO{S10E05C02}
 * @ASIL{B}
 * @brief Fusa error callback handler function
 * @param[in] *data: The pointer of lpwm fusa data
 * @param[in] *cb_info: The diag callback info
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t lpwm_fusa_handler_cb(void *data, struct diag_cb_info *cb_info)
{
	uint32_t wlen = 0;
	struct fchm_info finfo;
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS],	## violation reason 8_5_violation
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],	## violation reason 8_6_violation
	lpwm_stl_debug(NULL, "enter handle cb\n");

	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
	finfo.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
    finfo.fchm_id = cb_info->fchm_err.fchm_id;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
    finfo.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],	## violation reason 5_7_violation
    wlen = osal_fifo_in(&lpwm_kfifo, &finfo, sizeof(struct fchm_info));
    if (wlen < sizeof(struct fchm_info)) {
        lpwm_stl_err(NULL, "kfifo_in failed, written:%d, size:%ld\n", wlen, sizeof(struct fchm_info));
    }
    queue_work(handle_workqueue, &handle_work);
    return 1;//return 0 need clear now,but work queue have delay,so return not 0 need
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static void handle_work_handler(struct work_struct *work)
{
    struct fchm_info finfo;
    int32_t ret = LPWM_RET_OK;
	uint32_t i_id;
	uint32_t val;

		/* Unlock password */
	ret = regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x95F2D303);

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
    while (0 == osal_fifo_is_empty(&lpwm_kfifo)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],	## violation reason 5_7_violation
        ret = osal_fifo_out(&lpwm_kfifo, &finfo, sizeof(struct fchm_info));
        lpwm_stl_info(NULL, "kfifo_out, fchm_id: %d: fchm_err_code: %d\n", finfo.fchm_id, finfo.fchm_err_code);

        if (finfo.fchm_err_code > LPWM_ERR_DCLS_APB_2 || finfo.fchm_err_code < LPWM_ERR_DCLS_CORE_0) {
			lpwm_stl_err(NULL, "Find an unexpected error");
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
			ret = diag_send_event_hardware((uint16_t)ModuleId_Lpwm0, EventId_CheckErr, (uint8_t)CF_LEVEL, EventStaFail, &finfo);
			if (ret)
				lpwm_stl_err(NULL, "Send event fail\n");
			return;
		}

		if (finfo.fchm_err_code > LPWM_ERR_DCLS_CORE_MAX) {
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS],	## violation reason 10_6_violation
			i_id = finfo.fchm_err_code - LPWM_ERR_DCLS_APB_0;
			ret = regmap_read(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, &val);

			if ((val & BIT(APB_BEGIN_BIT + i_id))) {
				lpwm_stl_info(NULL, "Find apb fusa code, val = %#x\n", val);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
				ret = diag_send_event_hardware((uint32_t)ModuleId_Lpwm0 + i_id, EventId_LockstepErr, (uint8_t)CF_LEVEL, EventStaFail, &finfo);
				if (ret)
					lpwm_stl_err(NULL, "Send event fail\n");

				ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset,
										//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
										BIT(APB_BEGIN_BIT + i_id), BIT(APB_BEGIN_BIT + i_id));
				ret = regmap_read(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, &val);
				if ((val & BIT(APB_BEGIN_BIT + i_id)) == 0u){
					lpwm_stl_info(NULL, "clear success lpwm%d: fchm_err_code:%d\n",
								i_id, finfo.fchm_err_code);
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
					(void)diag_send_event_hardware((uint32_t)ModuleId_Lpwm0 + i_id, EventId_LockstepErr, (uint8_t)CF_LEVEL, EventStaSuccess, &finfo);
				} else {
					lpwm_stl_err(NULL, "clear apb err fail\n");
					return;
				}
			} else {
				lpwm_stl_err(NULL, "Find an interrupt false alarm\n");
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
				ret = diag_send_event_hardware((uint32_t)ModuleId_Lpwm0 + i_id, EventId_IrqErr, (uint8_t)CF_LEVEL, EventStaFail, &finfo);
				if (ret)
					lpwm_stl_err(NULL, "Send event fail\n");
				return;
			}
		} else {
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS],	## violation reason 10_6_violation
			i_id = finfo.fchm_err_code - LPWM_ERR_DCLS_CORE_0;
			ret = regmap_read(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, &val);

			if ((val & BIT(CORE_BEGIN_BIT + i_id))) {
				lpwm_stl_info(NULL, "Find core fusa code  val = %#x\n", val);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
				ret = diag_send_event_hardware((uint32_t)ModuleId_Lpwm0 + i_id, EventId_LockstepErr, (uint8_t)CF_LEVEL, EventStaFail, &finfo);
				if (ret)
					lpwm_stl_err(NULL, "Send event fail\n");

				ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset,
										//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
										BIT(CORE_BEGIN_BIT + i_id), BIT(CORE_BEGIN_BIT + i_id));
				ret = regmap_read(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, &val);
				if ((val & BIT(CORE_BEGIN_BIT + i_id)) == 0u){
					lpwm_stl_info(NULL, "clear success lpwm%d: fchm_err_code:%d\n",
								i_id, finfo.fchm_err_code);
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
					(void)diag_send_event_hardware((uint32_t)ModuleId_Lpwm0 + i_id, EventId_LockstepErr, (uint8_t)CF_LEVEL, EventStaSuccess, &finfo);
				} else {
					lpwm_stl_err(NULL, "clear core err fail\n");
					return;
				}
			} else {
				lpwm_stl_err(NULL, "Find an interrupt false alarm\n");
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
				ret = diag_send_event_hardware((uint32_t)ModuleId_Lpwm0 + i_id, EventId_IrqErr, (uint8_t)CF_LEVEL, EventStaFail, &finfo);
				if (ret)
					lpwm_stl_err(NULL, "Send event fail\n");
				return;
			}
		}
	}
	/* Unlock password */
	//regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0);
}

/**
 * @NO{S10E05C02I}
 * @ASIL{B}
 * @brief Fusa error injection function
 * @param[in] *data: The pointer of lpwm fusa data
 * @param[in] *cb_info: The diag callback info
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t lpwm_fusa_inject_cb(void *data, struct diag_cb_info *cb_info)
{
	uint32_t i_id;
	int32_t ret = LPWM_RET_OK;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct lpwm_fusa *fusa = (struct lpwm_fusa *)data;
	struct fchm_info *fchm_err = &cb_info->fchm_err;
	uint16_t fchm_err_code = fchm_err->fchm_err_code;

	lpwm_stl_info(NULL, "fchm id: %d, fchm code: %d\n",
					fchm_err->fchm_id, fchm_err->fchm_err_code);
	/* Unlock password */
	ret = regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x95F2D303);

	/*clear all mask*/
	regmap_write(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_MASK].sfr_offset, 0);
	regmap_write(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, 0);

	if (fchm_err_code > LPWM_ERR_DCLS_CORE_MAX) {
		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS],	## violation reason 10_6_violation
		i_id = fchm_err_code - LPWM_ERR_DCLS_APB_0;
		if (i_id != (uint32_t)fusa->dev_idx) {
			lpwm_stl_err(NULL, "i_id not match, fusa->dev_idx = %d , i_id = %d\n", fusa->dev_idx, i_id);
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason 15_1_violation
			goto err_lock;
		}
		ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS_SET].sfr_offset,
									//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
									BIT(APB_BEGIN_BIT + i_id), BIT(APB_BEGIN_BIT + i_id));
		lpwm_stl_info(NULL, "lpwm%d apb inject done\n", i_id);
	} else {
		//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS],	## violation reason 10_6_violation
		i_id = fchm_err_code - LPWM_ERR_DCLS_CORE_0;
		if (i_id != (uint32_t)fusa->dev_idx) {
			lpwm_stl_err(NULL, "i_id not match, fusa->dev_idx = %d , i_id = %d\n", fusa->dev_idx, i_id);
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],	## violation reason 15_1_violation
			goto err_lock;
		}
		ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS_SET].sfr_offset,
									//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
									BIT(CORE_BEGIN_BIT + i_id), BIT(CORE_BEGIN_BIT + i_id));
		lpwm_stl_info(NULL, "lpwm%d core inject done\n", i_id);
	}
err_lock:
	/* Lock password */
	//ret = regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x0);
	return ret;
}

/**
 * @NO{S10E05C02I}
 * @ASIL{B}
 * @brief Fusa selfcheck function
 * @param[in] *data: The pointer of lpwm fusa data
 * @param[in] *cb_info: The diag callback info
 * @retval 0: Success
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t lpwm_fusa_selfcheck_cb(void *data, struct diag_cb_info* cb_info)
{
	int32_t ret = LPWM_RET_OK;
	lpwm_stl_info(NULL, "begin to selfcheck\n");

	/* Unlock password */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	ret = regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x95F2D303);

	/*open irq mask*/
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, BIT(core_id), BIT(core_id));

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_MASK].sfr_offset, BIT(core_id), 0);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, BIT(apb_id), BIT(apb_id));

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_MASK].sfr_offset, BIT(apb_id), 0);

	/* Fault inject */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS_SET].sfr_offset, BIT(core_id), BIT(core_id));

	osal_msleep(5);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS_SET].sfr_offset, BIT(apb_id), BIT(apb_id));

	osal_msleep(5);

	/* Lock password */
	//regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x0);

	core_id++;
	apb_id++;
	if(core_id == CORE_BEGIN_BIT + LPWM_INUM)
		core_id = CORE_BEGIN_BIT;
	if(apb_id == APB_BEGIN_BIT + LPWM_INUM)
		apb_id = APB_BEGIN_BIT;
	return ret;
}

/**
 * @NO{S10E05C02I}
 * @ASIL{B}
 * @brief Fusa error clear function
 * @param[in] *data: The pointer of lpwm fusa data
 * @param[in] *cb_info: The diag callback info
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t lpwm_fusa_clear_cb(void *data, struct diag_cb_info *cb_info)
{
	uint32_t wlen = 0;
	struct fchm_info finfo;
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS],	## violation reason 8_5_violation
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS],	## violation reason 8_6_violation
	lpwm_stl_debug(NULL, "enter clear cb\n");

	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
	finfo.fchm_err_code = cb_info->fchm_err.fchm_err_code;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
    finfo.fchm_id = cb_info->fchm_err.fchm_id;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
    finfo.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],	## violation reason 5_7_violat4ion
    wlen = osal_fifo_in(&lpwm_kfifo, &finfo, sizeof(struct fchm_info));
    if (wlen < sizeof(struct fchm_info)) {
        lpwm_stl_err(NULL, "kfifo_in failed, written:%d, size:%ld\n", wlen, sizeof(struct fchm_info));
    }
	queue_work(clear_workqueue, &clear_work);
    return 1;//return 0 need clear now,but work queue have delay,so return not 0 need
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static void clear_work_handler(struct work_struct *work)
{
    struct fchm_info finfo;
    int32_t ret = LPWM_RET_OK;
	uint32_t i_id;
	uint32_t val;

	/* Unlock password */
	regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0x95F2D303);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
    while (0 == osal_fifo_is_empty(&lpwm_kfifo)) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],	## violation reason 5_7_violation
		ret = osal_fifo_out(&lpwm_kfifo, &finfo, sizeof(struct fchm_info));
		if(ret)
			lpwm_stl_info(NULL, "kfifo_out, fchm_id: %d: fchm_err_code: %d\n", finfo.fchm_id, finfo.fchm_err_code);

        if (finfo.fchm_err_code > LPWM_ERR_DCLS_CORE_MAX) {
			//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS],	## violation reason 10_7_violation
			i_id = (uint32_t)APB_BEGIN_BIT + (finfo.fchm_err_code - LPWM_ERR_DCLS_APB_0);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
			ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, BIT(i_id), BIT(i_id));

			ret = regmap_read(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, &val);
			if ((val & BIT(APB_BEGIN_BIT + i_id)) == 0u){
				lpwm_stl_info(NULL, "clear success lpwm%d: fchm_err_code:%d\n",
								finfo.fchm_err_code - LPWM_ERR_DCLS_APB_0, finfo.fchm_err_code);
			} else {
				lpwm_stl_err(NULL, "clear apb err fail\n");
				break;
			}

        } else {
			//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS],	## violation reason 10_7_violation
			i_id = (uint32_t)CORE_BEGIN_BIT + (finfo.fchm_err_code - LPWM_ERR_DCLS_CORE_0);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
			ret = regmap_write_bits(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, BIT(i_id), BIT(i_id));

			ret = regmap_read(g_fusa[0].map, cam_sub_sys_regs[MISSIONINT_STATUS].sfr_offset, &val);
			if ((val & BIT(CORE_BEGIN_BIT + i_id)) == 0u){
				lpwm_stl_info(NULL, "clear success lpwm%d: fchm_err_code:%d\n",
								finfo.fchm_err_code - LPWM_ERR_DCLS_CORE_0, finfo.fchm_err_code);
			} else {
				lpwm_stl_err(NULL, "clear core err fail\n");
				break;
			}
        }
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		fchm_code_detect_switch(finfo.fchm_id, finfo.fchm_err_code, FCHM_INT_ON);
    }

	/* Unlock password */
	//regmap_write(g_fusa[0].map, cam_sub_sys_regs[PASSWORD].sfr_offset, 0);
}

/**
 * @NO{S10E05C02I}
 * @ASIL{B}
 * @brief lpwm fusa callback register function
 * @param[in] *fusa: The pointer of lpwm fusa data
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t lpwm_fusa_func_register(struct lpwm_fusa *fusa)
{
	struct diag_fusa_register register_info = {0};
	uint16_t module_id;
	int32_t ret = LPWM_RET_OK;
	uint32_t i;

	register_info.fusa_handler_cb = lpwm_fusa_handler_cb;
	register_info.inject_cb = lpwm_fusa_inject_cb;
	register_info.selfcheck_cb = lpwm_fusa_selfcheck_cb;
	register_info.clear_cb = lpwm_fusa_clear_cb;
#if defined __linux__
	register_info.periodic_check_cb = NULL;
#elif defined __QNX__
	register_info.periodic_check_cb = lpwm_fusa_periodic_check_cb;
#endif

	for (i = 0u; i < LPWM_INUM; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		module_id = i + (uint16_t)ModuleId_Lpwm0;
		register_info.module_id = module_id;
		fusa[i].dev_idx = (int32_t)i;
		fusa[i].module_id = module_id;
		fusa[i].map = g_fusa[i].map;
		register_info.data = (void*)&fusa[i];
		ret = diag_fusa_func_register(&register_info);
		if (ret) {
			lpwm_stl_err(NULL, "diag info register failed\n");
			return -EINVAL;
		}
	}

	return ret;
}

/**
 * @NO{S10E05C02I}
 * @ASIL{B}
 * @brief lpwm fusa callback unregister function
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t lpwm_fusa_func_unregister(void)
{
	int32_t ret = LPWM_RET_OK;
	uint16_t module_id;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
	lpwm_for_each_module_id(module_id) {
		ret = diag_fusa_func_unregister(module_id);
		if (ret) {
			lpwm_stl_err(NULL, "diag info unregister failed\n");
			return -EINVAL;
		}
	}

	return ret;
}

#ifdef __linux__
static struct class lpwm_stl_class = {
	.name = "lpwm-stl",
	.owner = THIS_MODULE,
};
#endif

static ssize_t lpwm_fusa_show(struct device *dev, struct device_attribute *attr,
			      char *buf)
{
	int32_t len = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct lpwm_fusa *fusa = (struct lpwm_fusa *)dev_get_drvdata(dev);

	len = snprintf(buf, LPWM_STL_SNPRINTF_MAX, "core_err_cnt: %d, apb_err_cnt: %d\n",
		       fusa->core_err_cnt, fusa->apb_err_cnt);

	return len;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],	## violation reason 8_9_01
static DEVICE_ATTR_RO(lpwm_fusa);

static int32_t lpwm_stl_report_single(uint16_t module_id, enum lpwm_stl_status status)
{
	int32_t ret = LPWM_RET_OK;

	switch (status) {
	case STL_PROBE_START:
	{
		ret = diag_report_probe_sta(module_id, MODULE_STATE_BEGIN);
		break;
	}
	case STL_PROBE_END:
	{
		ret = diag_report_probe_sta(module_id, MODULE_STATE_END);
		break;
	}
	case STL_REMOVE_START:
	{
		ret = diag_report_remove_sta(module_id, MODULE_STATE_BEGIN);
		break;
	}
	case STL_REMOVE_END:
	{
		ret = diag_report_remove_sta(module_id, MODULE_STATE_END);
		break;
	}
	default:
	{
		ret = -1;
		break;
	}
	}

	if (ret != 0)
		lpwm_stl_err(NULL, "Report status fail\n");

	return ret;
}

/**
 * @NO{S10E05C02I}
 * @ASIL{B}
 * @brief Report lpwm stl status to diag
 * @param[in] status: probe/remove status
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t lpwm_stl_report_status(enum lpwm_stl_status status)
{
	uint16_t module_id;
	int32_t ret = LPWM_RET_OK;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
	lpwm_for_each_module_id(module_id) {
		ret = lpwm_stl_report_single(module_id, status);
		if (ret != LPWM_RET_OK)
			return -EINVAL;
	}

	return ret;
}

/**
 * @NO{S10E05C02}
 * @ASIL{B}
 * @brief lpwm stl driver probe function
 * @param[in] *pdev: The pointer of platform_device
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS],	## violation reason 8_4_violation
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason 8_7_violation
int32_t lpwm_stl_probe(struct platform_device *pdev)
{
	uint32_t i;
	int32_t ret = LPWM_RET_OK;
	uint16_t module_id;
	struct lpwm_fusa *fusa = g_fusa;

	/* report probe start status */
	lpwm_stl_report_status(STL_PROBE_START);

	/*
	 * Set location of stl
	 */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
	lpwm_for_each_module_id(module_id) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
		diag_set_stl_location(module_id, KERNEL_SPACE_STL);
	}

	for (i = 0u; i < LPWM_INUM; i++) {
		g_fusa[i].map = syscon_ipc_node_to_regmap(pdev->dev.of_node, 0);
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS],	## violation reason 11_2_violation
		if (IS_ERR(g_fusa[i].map)){
			lpwm_stl_err(NULL, "syscon_ipc_node_to_regmap failed\n");
			//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS],	## violation reason 11_2_violation
			return (int32_t)PTR_ERR(g_fusa[i].map);
		}
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
    clear_workqueue = create_workqueue("clear_workqueue");
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],	## violation reason 10_1_violation
    handle_workqueue = create_workqueue("handle_workqueue");
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
    INIT_WORK(&clear_work, clear_work_handler);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
    INIT_WORK(&handle_work, handle_work_handler);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS],	## violation reason 4_12_violation
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
	lpwm_kfifo_buffer = osal_kmalloc(LPWM_FCHM_INFO_NUM * sizeof(struct fchm_info),
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
        OSAL_KMALLOC_KERNEL);
    if (lpwm_kfifo_buffer == NULL) {
        lpwm_stl_err(NULL, "lpwm_kfifo_buffer allocate fail\n");
        return -1;
    }
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],	## violation reason 5_7_violation
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS],	## violation reason 10_4_violation
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason 2_2_violation
    osal_fifo_init(&lpwm_kfifo, lpwm_kfifo_buffer, LPWM_FCHM_INFO_NUM *
        sizeof(struct fchm_info));
#ifdef __QNX__
	ret = lpwm_fusa_reg_init();
	if (ret) {
		lpwm_stl_err(NULL, "lpwm set fusa reg fail\n");
		osal_free(lpwm_kfifo_buffer);
		lpwm_kfifo_buffer = NULL;
		return -EINVAL;
	}
#endif
	/*
	 * register to diag will call selfcheck func and clear func
	 * will be called in err irq
	 */
	ret = lpwm_fusa_func_register(fusa);
	if (ret){
		osal_kfree(lpwm_kfifo_buffer);
		lpwm_kfifo_buffer = NULL;
		return -EINVAL;
	}

	platform_set_drvdata(pdev, fusa);

	if (sysfs_create_file(&pdev->dev.kobj, &dev_attr_lpwm_fusa.attr)) {
		osal_kfree(lpwm_kfifo_buffer);
		lpwm_kfifo_buffer = NULL;
		return -ENOMEM;
	}
#ifdef __QNX__
	osal_msleep(1000);
#endif
	/* report probe end status */
	lpwm_stl_report_status(STL_PROBE_END);

	lpwm_stl_info(NULL, "Probe done\n");

	return LPWM_RET_OK;
}
#ifdef __linux__
/**
 * @NO{S10E05C02}
 * @ASIL{B}
 * @brief lpwm stl driver remove function
 * @param[in] *pdev: The pointer of platform_device
 * @retval 0: Success
 * @retval <0: Fail
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t lpwm_stl_remove(struct platform_device *pdev)
{
	int32_t ret;

	/* report remove start status */
	lpwm_stl_report_status(STL_REMOVE_START);

	ret = lpwm_fusa_func_unregister();
	if (ret != LPWM_RET_OK)
		return -EINVAL;

	sysfs_remove_file(&pdev->dev.kobj, &dev_attr_lpwm_fusa.attr);

	/* report remove start status */
	lpwm_stl_report_status(STL_REMOVE_END);

	osal_kfree(lpwm_kfifo_buffer);
	lpwm_kfifo_buffer = NULL;

	lpwm_stl_info(NULL, "Remove done\n");
	return LPWM_RET_OK;
}

static const struct of_device_id lpwm_stl_dt_ids[] = {
	{ .compatible = "hobot,lpwm-stl", },
	{/***NULL****/ }
};
MODULE_DEVICE_TABLE(of, lpwm_stl_dt_ids);

static struct platform_driver lpwm_stl_driver = {
	.driver = {
		.name = "lpwm-stl",
		.of_match_table = lpwm_stl_dt_ids,
	},
	.probe  = lpwm_stl_probe,
	.remove = lpwm_stl_remove,
};

static int32_t __init lpwm_stl_init(void)
{
	int32_t ret;

	ret = class_register(&lpwm_stl_class);
	if (ret < 0) {
		lpwm_stl_err(NULL, "class init failed\n");
		return ret;
	}
	return platform_driver_register(&lpwm_stl_driver);
}
late_initcall(lpwm_stl_init);

static void __exit lpwm_stl_exit(void)
{
	platform_driver_unregister(&lpwm_stl_driver);
	class_unregister(&lpwm_stl_class);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(lpwm_stl_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Li Ming <ming01.li@horizon.cc>");
MODULE_DESCRIPTION("HOBOT LPWM STL Driver");
#endif
