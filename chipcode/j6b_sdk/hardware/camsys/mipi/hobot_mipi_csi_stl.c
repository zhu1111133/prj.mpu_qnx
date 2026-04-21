/**
 * @file hobot_mipi_csi_stl.c
 *
 * @NO{S10E03C03}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#define osdev_pre	"[STL]"

#ifdef __linux__
#include <linux/module.h>
#endif

#include "hobot_mipi_csi_stl.h"
#include "hobot_mipi_host_ops.h"
#include "hobot_mipi_phy_ops.h"

#if 0 /* not used */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stli_diagsend_ignore(struct mipi_csi_stl_priv *stl, int32_t event_index,
			uint16_t errcode, const uint8_t *payload)
{
	uint32_t payshow = 0U;

	if (event_index >= (int32_t)stl->event_cnt) {
		mstl_err(stl, "event index %d overflow %u\n",
			event_index, stl->event_cnt);
		return 1;
	}

	if (mipi_csi_stli_isignore(stl)) {
		if (payload != NULL) {
			(void)memcpy((void *)&payshow, (const void *)payload, sizeof(payshow));
		}
		mstl_info(stl, "event %d:0x%x code=%u ignored\n",
			event_index, (payload != NULL) ? payshow : 0U,
			errcode);
		if (stl->ignore_cnt != NULL) {
			stl->ignore_cnt[event_index]++;
		}
		return 1;
	}

	return 0;
}
#endif

/**
 * @NO{S10E03C03U}
 * @ASIL{B}
 * @brief mipi stl call diag report to send diag message
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] event_index: diag event id
 * @param[in] state: diag state to report
 * @param[in] errcode: diag error code
 * @param[in] payload: diag payload buffer
 * @param[in] len: diag payload length
 * @param[in] prio: diag prio level
 * @param[in] error_cnt: error counter has happened
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_csi_stli_diagsend_do(struct mipi_csi_stl_priv *stl, int32_t event_index,
			uint8_t state, uint16_t errcode, const uint8_t *payload, uint32_t len,
			uint8_t prio, uint32_t error_cnt)
{
	uint32_t paylen = len, payshow = 0U;
	const struct mipi_csi_stl_event_desp *desp;
	uint8_t event_level;
	uint8_t payload_store[MAX_PAYLOAD_SIZE] = { 0 };
	struct fchm_info finfo = {};

	desp = &stl->event_desp[event_index];
	if (prio == 0U) {
		event_level = ((desp->prio_up == 0U) || (error_cnt < desp->up_judge)) ?
			desp->prio : (desp->prio + desp->prio_up);
	} else {
		event_level = prio;
	}
#ifdef __QNX__
	 uint32_t event_id = (errcode == 0U) ? desp->id : stl->event_id;
#endif
	finfo.fchm_err_code = (errcode == 0U) ? FCHM_ERR_CODE_STL_NONE : errcode;
	finfo.fchm_id = stl->fchm_id;
	finfo.fchm_fault_sequence = stl->fchm_fault_sequence;
	if ((paylen > 0U) && (payload != NULL)) {
		if (paylen > (uint32_t)MAX_PAYLOAD_SIZE) {
			(void)memcpy((void *)&payshow, (const void *)payload, sizeof(payshow));
			mstl_info(stl, "event %d payload %u:0x%x overflow\n",
					desp->id, paylen, payshow);
			paylen = (uint32_t)MAX_PAYLOAD_SIZE;
		}
		(void)memcpy((void *)&payload_store, (const void *)payload, paylen);
#if defined __linux__
		mstl_dbg(stl, "send %s: state=%u code=%u prio=%u payload=%u\n",
			desp->name, state, finfo.fchm_err_code, event_level, paylen);
#elif defined __QNX__
		mstl_dbg(stl, " event_id %d send %s: state=%u code=%u prio=%u payload=%u\n",
			event_id, desp->name, state, finfo.fchm_err_code, event_level, paylen);
#endif
#if defined __linux__
		if (finfo.fchm_err_code != FCHM_ERR_CODE_STL_NONE)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)diag_send_event_hardware_payload(stl->module_id, stl->event_id,
					event_level, state, &finfo, payload_store);
#elif defined __QNX__
		if (finfo.fchm_err_code != FCHM_ERR_CODE_STL_NONE)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)diag_send_event_hardware_payload(stl->module_id, event_id,
					event_level, state, &finfo, payload_store);
		else
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)diag_send_event_software_payload(stl->module_id, event_id,
					(uint8_t)event_level, (uint8_t)state, payload_store);
#endif
	} else {
		mstl_dbg(stl, "send %s: state=%u code=%u prio=%u\n",
			desp->name, state, finfo.fchm_err_code, event_level);
#if defined __linux__
		if (finfo.fchm_err_code != FCHM_ERR_CODE_STL_NONE)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)diag_send_event_hardware(stl->module_id, stl->event_id,
					event_level, state, &finfo);
#elif defined __QNX__
		if (finfo.fchm_err_code != FCHM_ERR_CODE_STL_NONE)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)diag_send_event_hardware(stl->module_id, event_id,
					event_level, state, &finfo);
		else
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			(void)diag_send_event_software(stl->module_id, event_id,
					(uint8_t)event_level, (uint8_t)state);
#endif
	}
	osal_set_bit((uint32_t)event_index, &stl->event); /* qacfix: conversion */
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
	mstl_outpile(stl, event_index, e.event_prio);
#endif
}

/**
 * @NO{S10E03C03U}
 * @ASIL{B}
 * @brief mipi stl send diag report
 *
 * @param[in] stl: mipi stl struct pointer
 * @param[in] event_index: diag event id
 * @param[in] state: diag state to report
 * @param[in] errcode: diag error code
 * @param[in] payload: diag payload buffer
 * @param[in] len: diag payload length
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mipi_csi_stli_diagsend(struct mipi_csi_stl_priv *stl, int32_t event_index,
			uint8_t state, uint16_t errcode, const uint8_t *payload, uint32_t len)
{
	uint32_t error_cnt = 0U;
	const struct mipi_csi_stl_error_desp *derr;
	uint8_t prio = 0U;

	if (stl == NULL) {
		return;
	}
#if 0 /* not used */
	if (mipi_csi_stli_diagsend_ignore(stl, event_index, errcode, payload) != 0) {
		return;
	}
#endif
	derr = mipi_csi_stli_error_desp(stl, errcode);
	if (derr != NULL) {
		prio = derr->prio;
	}

	if (stl->error_cnt != NULL) {
		stl->error_cnt[event_index]++;
		error_cnt = stl->error_cnt[event_index];
		if (derr != NULL) {
			stl->error_cnt[stl->event_cnt + derr->index]++;
			error_cnt = stl->error_cnt[stl->event_cnt + derr->index];
#ifdef CONFIG_MIPI_CSI_STL_DERR_PRIO_UP
			if ((error_cnt >= MIPI_CSI_PRIO_UP_JUDGE_NUM) &&
				(derr->prio < (uint8_t)CF_LEVEL)) { /* qacfix: conversion */
				prio++;
			}
#endif
		}
	}
	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_REG, &stl->flags) == false) {
		mstl_err(stl, "module %u send %d: not reged error\n",
			stl->module_id, event_index);
		return;
	}
	if (osal_test_bit((uint32_t)event_index, &stl->enable) != false) {
		mipi_csi_stli_diagsend_do(stl, event_index, state, errcode, payload, len, prio, error_cnt);
	}
	return;
}

/**
 * @NO{S10E03C03U}
 * @ASIL{B}
 * @brief mipi stl device register to diag
 *
 * @param[in] stl: mipi stl struct pointer
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_csi_stli_register(struct mipi_csi_stl_priv *stl)
{
	int32_t ret;
	uint32_t i;
	struct diag_fusa_register info = {};

	if (stl == NULL) {
		return -1;
	}
	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_REG, &stl->flags) != false) {
		mstl_info(stl, "reged\n");
		return 0;
	}
	if ((stl->event_cnt == 0U) || (stl->event_desp == NULL)) {
		mstl_err(stl, "reg param %u:%pK error\n", stl->event_cnt, stl->event_desp);
		return -1;
	}

	if (stl->event_cnt > (uint16_t)EventId_Max) {
		mstl_info(stl, "event %u overflow\n", stl->event_cnt);
		stl->event_cnt = (uint16_t)EventId_Max;
	}

	info.module_id = stl->module_id;
	info.fusa_handler_cb = stl->callback->fusa_handler_cb;
	info.inject_cb = stl->callback->inject_cb;
	info.selfcheck_cb = stl->callback->selfcheck_cb;
	info.clear_cb = stl->callback->clear_cb;
	info.periodic_check_cb = stl->callback->periodic_check_cb;
	info.data = (void *)stl;
	for (i = 0; i < stl->event_cnt; i++) {
		/* enable alleventas default */
		osal_set_bit(i, &stl->enable); /* qacfix: conversion */
	}
	ret = diag_fusa_func_register(&info);
	if (ret != 0) {
		mstl_err(stl, "module %u reg error %d\n", stl->module_id, ret);
	} else {
		osal_set_bit((uint32_t)CSI_STL_FLAGS_REG, &stl->flags);
		mstl_info(stl, "module %u reg done\n", stl->module_id);
	}

	return ret;
}

const struct mipi_csi_stl_error_desp *mipi_csi_stli_error_desp(const struct mipi_csi_stl_priv *stl, uint16_t code)
{
	const struct mipi_csi_stl_error_desp *desp, *get = NULL;

	if ((stl == NULL) || (stl->error_desp == NULL)) {
		return NULL;
	}

	desp = stl->error_desp;
	while (desp->name != NULL) {
		if (desp->code == code) {
			get = desp;
			break;
		}
		desp++;
	}

	return get;
}

/* stl call functions */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_csi_stl_remove_call(struct mipi_csi_stl_priv *stl)
{
	if (stl != NULL) {
		if ((osal_test_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags) != false) &&
			(stl->ops != NULL) && (stl->ops->stl_deinit != NULL)) {
			stl->ops->stl_deinit(stl);
		}
		if (osal_test_bit((uint32_t)CSI_STL_FLAGS_REG, &stl->flags) != false) {
			(void)diag_fusa_func_unregister(stl->module_id);
			mstl_info(stl, "module %u unreg done\n", stl->module_id);
		}
		mstl_info(stl, "remove done\n");
		(void)memset((void *)stl, 0, sizeof(*stl));
	}
	return;
}


//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_init_do(struct mipi_csi_stl_priv *stl)
{
	int32_t ret = 0;

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags) == false) {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS] ## violation reason SYSSW_V_11.8_01
		(void)memset((void *)&stl->event, 0, sizeof(stl->event));
		if (stl->error_cnt != NULL) {
			(void)memset((void *)stl->error_cnt, 0, sizeof(uint32_t) * stl->event_cnt);
		}
		if (stl->ignore_cnt != NULL) {
			(void)memset((void *)stl->ignore_cnt, 0, sizeof(uint32_t) * stl->event_cnt);
		}
		stl->ignore_ns = 0UL;
		if ((stl->ops != NULL) && (stl->ops->stl_init != NULL)) {
			mstl_dbg(stl, "op init ...\n");
			ret = stl->ops->stl_init(stl);
		}
		if (ret == 0) {
			osal_set_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags);
		}
	}
	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_start_do(struct mipi_csi_stl_priv *stl)
{
	int32_t ret = 0;

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_START, &stl->flags) == false) {
		if ((stl->ops != NULL) && (stl->ops->stl_start != NULL)) {
			mstl_dbg(stl, "op start ...\n");
			ret = stl->ops->stl_start(stl);
		}
		if (ret == 0) {
			osal_set_bit((uint32_t)CSI_STL_FLAGS_START, &stl->flags);
		}
	}
	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_stop_do(struct mipi_csi_stl_priv *stl)
{
	int32_t ret = 0;

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_START, &stl->flags) != false) {
		if ((stl->ops != NULL) && (stl->ops->stl_stop != NULL)) {
			mstl_dbg(stl, "op stop ...\n");
			ret = stl->ops->stl_stop(stl);
		}
		if (ret == 0) {
			osal_clear_bit((uint32_t)CSI_STL_FLAGS_START, &stl->flags);
		}
	}
	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_deinit_do(struct mipi_csi_stl_priv *stl)
{
	int32_t ret = 0;

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags) != false) {
		if ((stl->ops != NULL) && (stl->ops->stl_deinit != NULL)) {
			ret = stl->ops->stl_deinit(stl);
			mstl_dbg(stl, "op deinit ...\n");
		}
		if (ret == 0) {
			osal_clear_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags);
		}
	}
	return ret;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_ioc_call(struct mipi_csi_stl_priv *stl, uint32_t ioc)
{
	int32_t ret = 0;
	uint32_t ioc_n = ioc;
	const char * mipi_csi_stl_ioc_nams[] = CSI_STL_IOC_NAMES;
	int32_t (*stl_ioc_f[])(struct mipi_csi_stl_priv *stl) = {
		mipi_csi_stl_init_do,
		mipi_csi_stl_start_do,
		mipi_csi_stl_stop_do,
		mipi_csi_stl_deinit_do,
	};

	if (stl != NULL) {
		if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) == false) {
			mstl_err(stl, "op init error: not setuped\n");
			return -1;
		}
		if (ioc_n >= (uint32_t)CSI_STL_IOC_INVALID) {
			ioc_n = (uint32_t)CSI_STL_IOC_INVALID;
			mstl_err(stl, "ioc %u error: not support\n", ioc);
			ret = -1;
		} else {
			ret = stl_ioc_f[ioc_n](stl);
		}
	}
	mstl_dbg(stl, "ioc op %s %s\n", mipi_csi_stl_ioc_nams[ioc_n], (ret != 0) ? "error" : "done");
	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_phychk_call(struct mipi_csi_stl_priv *stl, uint32_t lane, uint32_t lane_clk)
{
	int32_t ret = -1;

	if (stl != NULL) {
		if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) != false) {
			ret = 0;
			if ((stl->ops != NULL) && (stl->ops->stl_phychk != NULL)) {
				mstl_dbg(stl, "op phychk l%u:%u ...\n", lane, lane_clk);
				ret = stl->ops->stl_phychk(stl, lane, lane_clk);
			}
		}
	}
	mstl_dbg(stl, "op phychk %s\n", (ret != 0) ? "error" : "done");
	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_ioctl_call(struct mipi_csi_stl_priv *stl, void __user *data)
{
	int32_t ret = -1;

	if (stl != NULL) {
		if (osal_test_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags) != false) {
			ret = 0;
			if ((stl->ops != NULL) && (stl->ops->stl_ioctl != NULL)) {
				mstl_dbg(stl, "op ioctl ...\n");
				ret = stl->ops->stl_ioctl(stl, data);
			}
		}
	}
	mstl_info(stl, "op ioctl %s\n", (ret != 0) ? "error" : "done");
	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_interrupt_call(struct mipi_csi_stl_priv *stl, uint32_t icnt, uint32_t fatal)
{
	int32_t ret = -1;

	if (stl != NULL) {
		if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) != false) {
			ret = 0;
			if ((stl->ops != NULL) && (stl->ops->stl_interrupt != NULL)) {
				mstl_dbg(stl, "op interrupt %u:0x%x ...\n", icnt, fatal);
				ret = stl->ops->stl_interrupt(stl, icnt, fatal);
			}
		}
	}
	mstl_dbg(stl, "op interrupt %s\n", (ret != 0) ? "error" : "done");
	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_rcompare_call(struct mipi_csi_stl_priv *stl, uint32_t reg, uint32_t value)
{
	int32_t ret = -1;

	if (stl != NULL) {
		if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) != false) {
			ret = 0;
			if ((stl->ops != NULL) && (stl->ops->stl_rcompare != NULL)) {
				mstl_dbg(stl, "op rcompare 0x%x:0x%x ...\n", reg, value);
				ret = stl->ops->stl_rcompare(stl, reg, value);
			}
		}
	}
	mstl_dbg(stl, "op rcompare %s\n", (ret != 0) ? "error" : "done");
	return ret;
}

static int32_t mipi_csi_stl_info_error(const struct mipi_csi_stl_priv *stl, char *buf)
{
	char *s = buf;
	int32_t l = 0;
	const struct mipi_csi_stl_error_desp *desp = stl->error_desp;

	if (desp != NULL) {
		l += sprintf(&s[l], "%-15s:\n", "fchm error");
		while (desp->name != NULL) {
			l += sprintf(&s[l], " b%-3d =%-3u %s : [%u%c] %c %-3u %s\n", desp->bit, desp->code,
					(desp->is_ce != 0U) ? " ce" : "nce", desp->prio,
					(desp->prio < (uint8_t)CF_LEVEL) ? MIPI_CSI_STL_PRIO_INC_FLAG : MIPI_CSI_STL_SHOW_NONE,
					((stl->error_cnt != NULL) && (stl->error_cnt[stl->event_cnt + desp->index] != 0U)) ?
					MIPI_CSI_STL_EVENTERR_FLAG : MIPI_CSI_STL_SHOW_NONE,
					(stl->error_cnt != NULL) ? stl->error_cnt[stl->event_cnt + desp->index] : 0U,
					desp->name);
			desp++;
		}
	}

	return l;
}

static int32_t mipi_csi_stl_info_errcnt(const struct mipi_csi_stl_priv *stl, char *buf)
{
	char *s = buf;
	uint16_t i;
	int32_t l = 0;

	l += sprintf(&s[l], "%-15s: %u\n", "event_cnt(STL)", stl->event_cnt);
	for (i = 0; i < stl->event_cnt; i++) {
		l += sprintf(&s[l], "%-15s: [%u%c]%-2u %c %c %-3u i%-3u %s\n",
				"event(STL)", stl->event_desp[i].prio,
				(stl->event_desp[i].prio_up != 0U) ? MIPI_CSI_STL_PRIO_INC_FLAG : MIPI_CSI_STL_SHOW_NONE,
				stl->event_desp[i].id,
				(osal_test_bit(i, &stl->enable) != false) ? MIPI_CSI_STL_EVENTEN_FLAG : MIPI_CSI_STL_EVENTDIS_FLAG,
				(osal_test_bit(i, &stl->event) != false) ? MIPI_CSI_STL_EVENTERR_FLAG : MIPI_CSI_STL_EVENTOK_FLAG,
				(stl->error_cnt != NULL) ? stl->error_cnt[i] : 0U,
				(stl->ignore_cnt != NULL) ? stl->ignore_cnt[i] : 0U,
				stl->event_desp[i].name);
	}

	return l;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_info_call(struct mipi_csi_stl_priv *stl, char *buf)
{
	char *s = buf;
	int32_t l = 0;

	if ((stl == NULL) || (s == NULL)) {
		return -1;
	}

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) != false) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		l = sprintf(&s[l], "%-15s: port%d\n", "stl", stl->port);
		//coverity[cert_err33_c_violation:SUPPRESS]
		l += sprintf(&s[l], "%-15s: setuped%s%s%s\n", "flags",
			(osal_test_bit((uint32_t)CSI_STL_FLAGS_REG, &stl->flags) != false) ? " reged": "",
			(osal_test_bit((uint32_t)CSI_STL_FLAGS_INIT, &stl->flags) != false) ? " inited": "",
			(osal_test_bit((uint32_t)CSI_STL_FLAGS_START, &stl->flags) != false) ? " started": "");
		if (stl->dbg_level != NULL)
			l += sprintf(&s[l], "%-15s: %u\n", "dbg_level", *stl->dbg_level);
		if (stl->fun_mask != NULL)
			l += sprintf(&s[l], "%-15s: 0x%x\n", "fun_mask", *stl->fun_mask);
#ifdef CONFIG_MIPI_CSI_STL_PILE_ENABLE
		if (stl->fun_pile != NULL)
			l += sprintf(&s[l], "%-15s: 0x%x\n", "fun_pile", *stl->fun_pile);
#else
		l += sprintf(&s[l], "%-15s: disabled\n", "fun_pile");
#endif
		l += sprintf(&s[l], "%-15s: %llu(%s)\n", "ignore", stl->ignore_ns,
			(mipi_csi_stli_isignore(stl)) ? "yes" : "no");
		l += sprintf(&s[l], "%-15s: %llu(%s)\n", "invalid", stl->invalid_ns,
			(mipi_csi_stli_isinvalid(stl)) ? "yes" : "no");
		l += sprintf(&s[l], "%-15s: %pK\n", "priv", stl->priv);
		l += sprintf(&s[l], "%-15s: %u\n", "module_id", stl->module_id);
		l += mipi_csi_stl_info_error(stl, &s[l]);
		l += mipi_csi_stl_info_errcnt(stl, &s[l]);
	}
	mstl_dbg(stl, "op info %d\n", l);
	return l;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_inshow_call(struct mipi_csi_stl_priv *stl, char *buf, uint32_t count)
{
	char *s = buf;
	uint16_t i;
	int32_t l = 0;
	struct mipi_csi_stl_ierr *ieap;
	const struct mipi_csi_stl_ireg *ireg;
	const struct mipi_csi_stl_error_desp *desp;

	if ((stl == NULL) || (s == NULL)) {
		return -1;
	}

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) != false) {
		l += snprintf(&s[l], count - (size_t)l, "%-15s: %u with %u events\n", "stl module", stl->module_id, stl->event_cnt);
		for (i = 0; i < stl->event_cnt; i++) {
			l += snprintf(&s[l], count - (size_t)l, "%14u : [%u%c] %c %c %-3u i%-3u %s\n",
				stl->event_desp[i].id, stl->event_desp[i].prio,
				(stl->event_desp[i].prio_up != 0U) ? MIPI_CSI_STL_PRIO_INC_FLAG : MIPI_CSI_STL_SHOW_NONE,
				(osal_test_bit(i, &stl->enable) != false) ? MIPI_CSI_STL_EVENTEN_FLAG : MIPI_CSI_STL_EVENTDIS_FLAG,
				(osal_test_bit(i, &stl->event) != false) ? MIPI_CSI_STL_EVENTERR_FLAG : MIPI_CSI_STL_EVENTOK_FLAG,
				(stl->error_cnt != NULL) ? stl->error_cnt[i] : 0U,
				(stl->ignore_cnt != NULL) ? stl->ignore_cnt[i] : 0U,
				stl->event_desp[i].name);
		}
		l += snprintf(&s[l], count - (size_t)l, "%-15s: %d(%s)\n", "masked",
				(osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) ? 1 : 0,
				(osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) ? "yes" : "no");
		l += snprintf(&s[l], count - (size_t)l, "%-15s: %llu(%s)\n", "ignore", stl->ignore_ns,
			(mipi_csi_stli_isignore(stl)) ? "yes" : "no");
		ieap = stl->ieap;
		if (ieap != NULL) {
			l += snprintf(&s[l], count - (size_t)l, "%-15s: %u\n", "stl inject", ieap->num);
			l += snprintf(&s[l], count - (size_t)l, "%14s : %s\n", "@", "masked");
			l += snprintf(&s[l], count - (size_t)l, "%14s : %s\n", "-", "fault");
			l += snprintf(&s[l], count - (size_t)l, "%14s : %s\n", "=", "faults");
			l += snprintf(&s[l], count - (size_t)l, "%14s : %s\n", "+", "ignore");
			l += snprintf(&s[l], count - (size_t)l, "%14s : %s\n", "%", "invalid");
			l += snprintf(&s[l], count - (size_t)l, "%14u : %s\n", 0u, "auto");
			for (i = 0; i < ieap->num; i++) {
				ireg = &ieap->iregs[i];
				l += snprintf(&s[l], count - (size_t)l, "%14u : %s\n",
						ireg->icnt_n,
						(stl->iname != NULL) ? stl->iname[ireg->icnt_n] : "");
			}
		}
		desp = stl->error_desp;
		if (desp != NULL) {
			while (desp->name != NULL) {
				l += snprintf(&s[l], count - (size_t)l, "%14u : %s\n", desp->code, desp->name);
				desp++;
			}
		}
	} else {
		l += snprintf(&s[l], count - (size_t)l, "%-15s: %s\n", "stl", "not setup");
	}
	mstl_dbg(stl, "op inshow %d\n", l);
	return l;
}

/* diag reinject dynamic: change error oc ce as nce for test */
static int32_t mipi_csi_stli_diag_dynamic_inject(struct mipi_csi_stl_priv *stl,
				const struct mipi_csi_stl_error_desp *desp, int32_t step)
{
	int32_t ret = 0;

	if (desp == NULL) {
#if 0 /* not used */
		int32_t r;
		/* scan all ce */
		desp = stl->error_desp;
		while (desp->name != NULL) {
			if (desp->is_ce != 0U) {
				if (end == 0) {
					/* start all ce */
					ret = diag_stl_dynamic_inject_config_start(desp->code);
					if (ret < 0) {
						mstl_err(stl, "dynamic inject start %u errors %d\n", desp->code, ret);
						/* backup them */
						while (desp != stl->error_desp) {
							desp--;
							if (desp->is_ce != 0U)
								(void)diag_stl_dynamic_inject_config_end(desp->code);
						}
						return ret;
					}
				} else {
					/* end all ce */
					r = diag_stl_dynamic_inject_config_end(desp->code);
					if (r < 0) {
						mstl_err(stl, "dynamic inject end %u errors %d\n", desp->code, ret);
						ret = -1;
						/* continue */
					}
				}
			}
			desp++;
		}
#endif
		return ret;
	}
#if 0 /* not used */
	if (desp->is_ce != 0U) {
		/* only change if ce */
		if (step == 0) {
			ret = diag_stl_dynamic_inject_config_start(desp->code);
			if (ret < 0) {
				mstl_err(stl, "dynamic inject start %u error %d\n", desp->code, ret);
			}
		} else {
			ret = diag_stl_dynamic_inject_config_end(desp->code);
			if (ret < 0) {
				mstl_err(stl, "dynamic inject end %u error %d\n", desp->code, ret);
			}
		}
	}
#endif
	return ret;
}

/* inject hook */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mipi_csi_stl_inhook_call(struct mipi_csi_stl_priv *stl, int32_t step, int32_t icnt, uint32_t vmask)
{
	const char *sname = (step == 0) ? "start" : "finish";
	const struct mipi_csi_stl_error_desp *desp;
	uint32_t imask;
	uint16_t first_code;

	if ((stl == NULL) || (stl->error_desp == NULL)) {
		return;
	}
	desp = stl->error_desp;
	first_code = desp->code;

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) {
		if (icnt == 0) {
			imask = desp->imask;
			while (desp->name != NULL) {
				if ((imask & desp->imask) != 0U) {
					mstl_info(stl, "%s fault inject for %d\n", sname, desp->code);
					(void)mipi_csi_stli_diag_dynamic_inject(stl, desp, step);
				}
				desp++;
			}
		} else {
			imask = (icnt >= MIPI_CSI_ICNT_MAX) ? (uint32_t)icnt : (uint32_t)(0x1UL << (uint32_t)icnt); /* qacfix: conversion */
			while (desp->name != NULL) {
				if (((imask & desp->imask) != 0U) &&
					((desp->vmask == NULL) || (icnt >= MIPI_CSI_ICNT_MAX) ||
					 (((desp->vmask[icnt] & vmask) != 0U) && (first_code != desp->code)))) {
					mstl_info(stl, "%s fault inject for %d\n", sname, desp->code);
					(void)mipi_csi_stli_diag_dynamic_inject(stl, desp, step);
				}
				desp++;
			}
		}
	} else {
		mstl_info(stl, "%s fault inject for %d\n", sname, first_code);
		while (desp->name != NULL) {
			(void)mipi_csi_stli_diag_dynamic_inject(stl, desp, step);
			desp++;
		}
	}
}

//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static void mipi_csi_stl_inject_parse(const char *buf, int32_t count, char *buffer, uint32_t buflen,
		int32_t *masked, int32_t *fault, int32_t *fault_once, int32_t *ignore, int32_t *invalid)
{
	int32_t i = 0, done = 0;
	const char *b = buf;

	while (((uint32_t)i < (buflen - 1U)) && (i < count) && (*b != '\0') && (done == 0)) { /* qacfix: conversion */
		switch (*b) {
			case MIPI_CSI_STL_INJFLAG_MASK:
				*masked = 1;
				break;
			case MIPI_CSI_STL_INJFLAG_FAULT:
				*fault = 1;
				*fault_once = 1;
				break;
			case MIPI_CSI_STL_INJFLAG_FAULTS:
				*fault = 1;
				break;
			case MIPI_CSI_STL_INJFLAG_INVALID:
				*invalid = 1;
				break;
			case MIPI_CSI_STL_INJFLAG_IGNORE:
				*ignore = 1;
				break;
			case MIPI_CSI_STL_INJFLAG_BREAKR:
			case MIPI_CSI_STL_INJFLAG_BREAKN:
				done = 1;
				break;
			default:
				buffer[i] = *b;
				i++;
				break;
		}
		b++;
	}
	buffer[i] = '\0';
}

static int32_t mipi_csi_stl_inject_preinap(const struct mipi_csi_stl_priv *stl, const char *s, int32_t sret, int32_t val, int32_t *inap)
{
	int32_t i, ret = 0;
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	const struct mipi_csi_stl_ireg *ireg;

	if (ieap != NULL) {
		if (sret == 0) {
			for (i = 0; i < (int32_t)ieap->num; i++) {
				ireg = &ieap->iregs[i];
				if (ireg->icnt_n == (uint32_t)val) { /* qacfix: conversion */
					*inap = i;
					break;
				}
			}
		} else if (stl->iname != NULL) {
			for (i = 0; i < (int32_t)ieap->num; i++) {
				ireg = &ieap->iregs[i];
				if (strcmp(stl->iname[ireg->icnt_n], s) == 0) {
					*inap = i;
					break;
				}
			}
		} else {
			ret = -EINVAL;
		}
	}

	return ret;
}
static void mipi_csi_stl_inject_preselloop(const struct mipi_csi_stl_priv *stl, const struct mipi_csi_stl_error_desp *desp,
		uint32_t *loop, const uint32_t **pvmask, int32_t fault, int32_t fault_once)
{
	int32_t i;
	struct mipi_csi_stl_ierr *ieap = stl->ieap;
	const struct mipi_csi_stl_ireg *ireg;

	if (ieap != NULL) {
		*loop = 0U;
		for (i = 0; i < (int32_t)ieap->num; i++) {
			ireg = &ieap->iregs[i];
			if ((desp->imask & (0x1UL << ireg->icnt_n)) != 0U) {
				(*loop) |= (uint32_t)(0x1UL << (uint32_t)i); /* qacfix: conversion */
				if ((fault != 0) && (fault_once != 0))
					break;
			}
		}
		*pvmask = desp->vmask;
	}
}

//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static void mipi_csi_stl_inject_presel(const struct mipi_csi_stl_priv *stl, int32_t val,
		int32_t *inap, uint32_t *loop, int32_t *masked, const uint32_t **pvmask, int32_t fault, int32_t fault_once, int32_t *fault_ignore_ce)
{
	const struct mipi_csi_stl_error_desp *desp = stl->error_desp;

	desp++;
	while (desp->name != NULL) {
		if (desp->code == (uint16_t)val) {
			/* imask to inap loop mask */
			mipi_csi_stl_inject_preselloop(stl, desp, loop, pvmask, fault, fault_once);
			*inap = val;
			*masked = 1;
			if ((fault != 0) && (desp->is_ce != 0U))
				*fault_ignore_ce = 1;
			break;
		}
		desp++;
	}
}

//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static int32_t mipi_csi_stl_inject_predo(const struct mipi_csi_stl_priv *stl, const char *s, int32_t sret, int32_t val,
		int32_t *inap, uint32_t *loop, int32_t *masked, const uint32_t **pvmask, int32_t fault, int32_t fault_once, int32_t *fault_ignore_ce)
{
	int32_t ret;
	const struct mipi_csi_stl_error_desp *desp;

	/* n/name for inap inject */
	ret = mipi_csi_stl_inject_preinap(stl, s, sret, val, inap);
	if (ret < 0) {
		return ret;
	}
	if ((*inap < 0) && (sret == 0) && (stl->error_desp != NULL)) {
		/* n for code inject */
		desp = stl->error_desp;
		if (desp->code == (uint16_t)val) {
			*inap = MIPI_CSI_INJECT_AUTO;
			*masked = 0;
		} else {
			mipi_csi_stl_inject_presel(stl, val, inap, loop, masked, pvmask, fault, fault_once, fault_ignore_ce);
		}
	}
	if (*inap < 0) {
		/* 0/auto for auto inject */
		if ((strcmp(s, "auto") == 0) || ((ret == 0) && (val == 0))) {
			*inap = MIPI_CSI_INJECT_AUTO;
			*masked = 1;
		}
	}

	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
static int32_t mipi_csi_stl_inject_do(struct mipi_csi_stl_priv *stl, char *s, int32_t maskex, int32_t masked,
		uint32_t loop, int32_t sinap, const uint32_t *pvmask, int32_t fault, int32_t fault_once, int32_t fault_ignore_ce)
{
	int32_t inap = sinap;
	uint32_t vmask = MIPI_CSI_VMASK_ALLBITS;
	int32_t ret = 0;

	if ((stl->ops != NULL) && (stl->ops->stl_inject != NULL)) {
		/* do inject: loop if code */
		mstl_dbg(stl, "op inject %s %s %d%s%s ...\n",
				s, (loop != 0U) ? "code" : "inap", inap,
				(fault != 0) ? ((fault_once != 0) ? " fault" : " faults") : "",
				(masked != 0) ? " masked" : "");
		if (masked != 0)
			osal_set_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
		else
			osal_clear_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
		if (loop != 0U) {
			for (inap = 0; inap < MIPI_CSI_ICNT_MAX; inap++) {
				if ((ret == 0) && ((loop & ((uint32_t)0x1 << (uint32_t)inap)) != 0U)) { /* qacfix: conversion */
					if ((pvmask != NULL) && (stl->ieap != NULL)) {
						vmask = pvmask[stl->ieap->iregs[inap].icnt_n];
					} else {
						vmask = MIPI_CSI_VMASK_ALLBITS;
					}
					ret = stl->ops->stl_inject(stl, inap, vmask, s, fault);
				}
			}
		} else {
			ret = stl->ops->stl_inject(stl, inap, vmask, s, fault);
		}
		if (maskex != 0)
			osal_set_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
		else
			osal_clear_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
		if ((ret < 0) && (fault_ignore_ce != 0)) {
			mstl_info(stl, "ignore ce fault inject error as done\n");
			ret = 0;
		}
	} else {
		ret = -EFAULT;
	}

	return ret;
}

static int32_t mipi_csi_stl_inject_set_ignore(struct mipi_csi_stl_priv *stl, int32_t is_s, int32_t val, char *s)
{
	int32_t ret;

	if (is_s == 0) {
		ret = mipi_csi_stl_ignore(stl, (uint32_t)val);
	} else if ((strcmp(s, "enable") == 0) ||
			((stl->ignore_ns == 0UL) && (*s == '\0'))) {
		ret = mipi_csi_stl_ignore(stl, MIPI_CSI_IGNORE_ALWAYS);
	} else if ((strcmp(s, "disable") == 0) ||
			((stl->ignore_ns != 0UL) && (*s == '\0'))) {
		ret = mipi_csi_stl_ignore(stl, MIPI_CSI_IGNORE_DISABLE);
	} else {
		ret = -EINVAL;
	}

	return ret;
}

static int32_t mipi_csi_stl_inject_set_invalid(struct mipi_csi_stl_priv *stl, int32_t is_s, int32_t val, char *s)
{
	int32_t ret;

	if (is_s == 0) {
		ret = mipi_csi_stl_invalid(stl, (uint32_t)val);
	} else if ((strcmp(s, "enable") == 0) ||
			((stl->invalid_ns == 0UL) && (*s == '\0'))) {
		ret = mipi_csi_stl_invalid(stl, MIPI_CSI_INVALID_ALWAYS);
	} else if ((strcmp(s, "disable") == 0) ||
			((stl->invalid_ns != 0UL) && (*s == '\0'))) {
		ret = mipi_csi_stl_invalid(stl, MIPI_CSI_INVALID_DISABLE);
	} else {
		ret = -EINVAL;
	}

	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mipi_csi_stl_inject_call(struct mipi_csi_stl_priv *stl, const char *buf, int32_t count)
{
	int32_t inap = MIPI_CSI_INJECT_NOMATCH, ret;
	int32_t val, maskex, masked = 0, fault = 0, ignore = 0, invalid = 0;
	int32_t fault_once = 0, fault_ignore_ce = 0;
	uint32_t loop = 0U;
	char buffer[MIPI_CSI_INJECT_BUFF_LEN];
	char *s = buffer;
	const uint32_t *pvmask = NULL;

	if ((stl == NULL) || (buf == NULL)) {
		return -1;
	}
	mipi_csi_stl_inject_parse(buf, count, buffer, (uint32_t)sizeof(buffer), &masked, &fault, &fault_once, &ignore, &invalid);

	if (osal_test_bit((uint32_t)CSI_STL_FLAGS_SETUP, &stl->flags) != false) {
		maskex = (osal_test_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags) != false) ? 1 : 0;
		ret = kstrtoint(s, 0, &val);
		if (ret < 0)
			return -1;
		if (ignore != 0) {
			/* +... for ignore set */
			ret = mipi_csi_stl_inject_set_ignore(stl, ret, val, s);
		} else if (invalid != 0) {
			/* +... for ignore set */
			ret = mipi_csi_stl_inject_set_invalid(stl, ret, val, s);
		} else if (((strcmp(s, "enable") == 0) || ((*s == '\0') && (maskex == 0))) && (masked != 0)) {
			/* @... for int mask set */
			osal_set_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
			ret = 0;
		} else if (((strcmp(s, "disable") == 0) || ((*s == '\0') && (maskex == 1))) && (masked != 0)) {
			/* @... for int mask set */
			osal_clear_bit((uint32_t)CSI_STL_FLAGS_INTMASK, &stl->flags);
			ret = 0;
		} else {
			ret = mipi_csi_stl_inject_predo(stl, s, ret, val, &inap, &loop, &masked, &pvmask, fault, fault_once, &fault_ignore_ce);
			if (ret == 0) {
				ret = mipi_csi_stl_inject_do(stl, s, maskex, masked, loop, inap, pvmask, fault, fault_once, fault_ignore_ce);
			}
		}
	} else {
		ret = -EACCES;
	}
	mstl_dbg(stl, "op inject %d\n", ret);
	return ret;
}

static int32_t mipi_csi_stl_ignore_call(struct mipi_csi_stl_priv *stl, uint32_t us)
{
	if (stl == NULL) {
		return -1;
	}

	if (us == MIPI_CSI_IGNORE_DISABLE) {
		stl->ignore_ns = 0UL;
	} else if (us == MIPI_CSI_IGNORE_ALWAYS) {
		stl->ignore_ns = MIPI_CSI_NS_INVALID;
	} else {
		stl->ignore_ns = osal_time_get_ns() + (us * MIPI_CSI_NS_PER_USEC);
	}
	return 0;
}

static int32_t mipi_csi_stl_invalid_call(struct mipi_csi_stl_priv *stl, uint32_t us)
{
	if (stl == NULL) {
		return -1;
	}

	if (us == MIPI_CSI_INVALID_DISABLE) {
		stl->invalid_ns = 0UL;
	} else if (us == MIPI_CSI_INVALID_ALWAYS) {
		stl->invalid_ns = MIPI_CSI_NS_INVALID;
	} else {
		stl->invalid_ns = osal_time_get_ns() + (us * MIPI_CSI_NS_PER_USEC);
	}
	return 0;
}

/**
 * @var mipi_csi_stl_calls
 * the functions of csi stl driver for csi driver call.
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct mipi_csi_stl_call mipi_csi_stl_calls = {
	.stl_remove = mipi_csi_stl_remove_call,
	.stl_ioc = mipi_csi_stl_ioc_call,
	.stl_phychk = mipi_csi_stl_phychk_call,
	.stl_ioctl = mipi_csi_stl_ioctl_call,
	.stl_interrupt = mipi_csi_stl_interrupt_call,
	.stl_rcompare = mipi_csi_stl_rcompare_call,
	.stl_info = mipi_csi_stl_info_call,
	.stl_inshow = mipi_csi_stl_inshow_call,
	.stl_inhook = mipi_csi_stl_inhook_call,
	.stl_inject = mipi_csi_stl_inject_call,
	.stl_ignore = mipi_csi_stl_ignore_call,
	.stl_invalid = mipi_csi_stl_invalid_call,
};

/* module params of host num */
#ifdef CONFIG_HOBOT_MIPI_CSI_HOST_STL
static uint32_t host = CONFIG_HOBOT_MIPI_HOST_MAX_NUM;
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
osal_module_param(host, uint, 0444); /* PRQA S 0605,0636,4501 */ /* module_param macro */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
osal_module_param_define(mipi_csi_stl, MODULE_PARAM(host));
#endif

/**
 * @NO{S10E03C03U}
 * @ASIL{B}
 * @brief mipi stl driver remove for exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void hobot_mipi_stl_module_remove(void)
{
#ifdef CONFIG_HOBOT_MIPI_CSI_HOST_STL
	if (host > (uint32_t)0) {
		int32_t ret;
		uint32_t port, num = 0;
		for (port = 0; port < host; port++) {
			ret = hobot_mipi_host_stl_setup_do(port, NULL, NULL);
			if (ret == 0)
				num++;
		}
		mstl_info(NULL, "mipi stl remove %d host done\n", num);
	}
	osal_module_param_init(mipi_csi_stl); /* PRQA S 0605,0636,4501 */ /* module_param macro */
#endif
}

/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi stl driver init and setup stl function
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_mipi_stl_module_init(void)
{
	int32_t ret = 0;

#ifdef CONFIG_HOBOT_MIPI_CSI_HOST_STL
	if (host >(uint32_t) 0) {
		uint32_t port, num = 0;
		for (port = 0; port < host; port++) {
			ret = hobot_mipi_host_stl_setup_do(port, mipi_host_stl_setup, &mipi_csi_stl_calls);
			if (ret == 0) {
				num++;
			} else if ((ret < 0) && (ret != -EINVAL)) {
				mstl_err(NULL, "hobot_mipi_host_stl_setup_do host%d error %d\n", port, ret);
				hobot_mipi_stl_module_remove();
				return ret;
			} else {
				/*do nothing*/
			}
		}
		mstl_info(NULL, "mipi stl setup %d host done\n", num);
		ret = 0;
	}
#endif
	return ret;
}

/**
 * @NO{S10E03C03I}
 * @ASIL{B}
 * @brief mipi stl driver exit and remove
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void __exit hobot_mipi_stl_module_exit(void)
{
	hobot_mipi_stl_module_remove();
}
#ifdef __linux__

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
late_initcall_sync(hobot_mipi_stl_module_init); /* PRQA S 0605 */ /* late_initcall_sync macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_exit(hobot_mipi_stl_module_exit); /* PRQA S 0605 */ /* module_exit macro */
MODULE_LICENSE("GPL"); /* PRQA S ALL */ /* linux macro */
MODULE_AUTHOR("Lan Mingang <mingang.lan@horizon.ai>"); /* PRQA S ALL */ /* linux macro */
MODULE_DESCRIPTION("HOBOT MIPI STL Driver"); /* PRQA S ALL */ /* linux macro */
#endif
