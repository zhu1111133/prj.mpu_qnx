//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file vdsp_stl.c
 *
 * @NO{S05E06C02I}
 * @ASIL{B}
 */
#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/mman.h>
#include <errno.h>
#include <log.h>
#include <sys/time.h>
#include <sys/ioctl.h>

#include "logging.h"
#include "vdsp_stl.h"
#include "diag_lib.h"

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

#if defined LOG_TAG
#undef LOG_TAG
#endif
#define LOG_TAG "VDSP_STL"

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_STL_INFO(fmt, ...)					\
	do {							\
		pr_info(fmt, ##__VA_ARGS__);	\
	} while (0);

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define VDSP_STL_ERR(fmt, ...)					\
	do {							\
		pr_err(fmt, ##__VA_ARGS__);	\
	} while (0);

#define MODULE_VDSP0				(ModuleId_Vdsp0)
#define MODULE_VDSP1				(ModuleId_Vdsp1)

#define VDSP0_IDX				(0)
#define VDSP1_IDX				(1)

struct vdsp_uio_info {
	int32_t dsp_id;				/* dsp id */
	uint16_t module_id;			/**< module id*/
	const char *dev_node;			/**< the vdsp device node.*/
	int32_t vdsp_fd;			/**< the open vdsp fd.*/
};

static struct vdsp_uio_info vdsp0_info = {
	.dsp_id = VDSP0_IDX,
	.module_id = (uint16_t)MODULE_VDSP0,
	.dev_node = "/dev/vdsp0",
	.vdsp_fd = -1,
};

static struct vdsp_uio_info vdsp1_info = {
	.dsp_id = VDSP1_IDX,
	.module_id = (uint16_t)MODULE_VDSP1,
	.dev_node = "/dev/vdsp1",
	.vdsp_fd = -1,
};

/*  FUSA Register OFFSET */
#define VDSP_PASSWORD_OFFSET			(0x3000U)
#define VDSP_FUSACTRL_OFFSET			(0x3004U)
/* MissionIntMask */
#define VDSP_MISSION_INT_MASK1_OFFSET		(0x3014U)
/* MissionIntStatusSet */
#define VDSP_MISSION_INT_SET1_OFFSET		(0x3024U)
/* MissionIntStatus */
#define VDSP_MISSION_INT_STATUS1_OFFSET		(0x3034U)

#define VDSP_PFAULTINFO_L_OFFSET		(0x10U)
#define VDSP_PFAULTINFO_H_OFFSET		(0x14U)

/*  FUSA PASSWORD */
#define UNLOCK_PASSWORD				(0x95F2D303u)
#define LOCK_PASSWORD				(0x0u)

#define BIT(nr)					((unsigned int)1 << (nr))

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_CORRECTED_ECC_ERR_BIT		(1)
#define VDSP_UNCORRECTABLE_ECC_ERR_BIT		(2)
#define VDSP_PFATALERROR_ERR_BIT		(3)
#define VDSP0_CORRECTED_MEMORY_ECC_ERR		BIT(VDSP_CORRECTED_ECC_ERR_BIT)
#define VDSP0_CORRECTED_ECC_ERR			(VDSP0_CORRECTED_MEMORY_ECC_ERR) //for compatible j6e/p
#define VDSP0_UNCORRECTABLE_ECC_ERROR		BIT(VDSP_UNCORRECTABLE_ECC_ERR_BIT)
#define VDSP0_PFATALERROR_ERR			BIT(VDSP_PFATALERROR_ERR_BIT)
#define VDSP0_DOUBLE_EXCEPTION_ERR		(0)
#define VDSP0_REFILL_ECC_ERROR			(0)
#define VDSP0_CLEAN_DROP_ECC_ERROR		(0)
#define VDSP0_INT_PORT_ERROR			(0)
#else
#define VDSP_CORRECTED_ECC_ERR_BIT		(0)
#define VDSP_DOUBLE_EXCEPTION_ERR_BIT		(1)
#define VDSP_UNCORRECTABLE_ECC_ERR_BIT		(2)
#define VDSP_REFILL_ECC_ERR_BIT			(3)
#define VDSP_CLEAN_DROP_ECC_ERR_BIT		(4)
#define VDSP_INT_PORT_ERR_BIT			(5)
#define VDSP0_CORRECTED_ECC_ERR			BIT(VDSP_CORRECTED_ECC_ERR_BIT)
#define VDSP0_DOUBLE_EXCEPTION_ERR		BIT(VDSP_DOUBLE_EXCEPTION_ERR_BIT)
#define VDSP0_UNCORRECTABLE_ECC_ERROR		BIT(VDSP_UNCORRECTABLE_ECC_ERR_BIT)
#define VDSP0_REFILL_ECC_ERROR			BIT(VDSP_REFILL_ECC_ERR_BIT)
#define VDSP0_CLEAN_DROP_ECC_ERROR		BIT(VDSP_CLEAN_DROP_ECC_ERR_BIT)
#define VDSP0_INT_PORT_ERROR			BIT(VDSP_INT_PORT_ERR_BIT)
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define VDSP0_PFATALERROR_ERR			(0)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define VDSP_PFATALERROR_ERR_BIT		(11)
#define VDSP0_PFATALERROR_ERR			BIT(VDSP_PFATALERROR_ERR_BIT)
#endif

#define VDSP0_ALL_ERR				(VDSP0_CORRECTED_ECC_ERR \
						  | VDSP0_DOUBLE_EXCEPTION_ERR \
						  | VDSP0_UNCORRECTABLE_ECC_ERROR \
						  | VDSP0_REFILL_ECC_ERROR \
						  | VDSP0_CLEAN_DROP_ECC_ERROR \
						  | VDSP0_PFATALERROR_ERR \
						  | VDSP0_INT_PORT_ERROR)

/* vdsp fusa event */
#define VDSP_EVENT_COUNT			(sizeof(vdsp0_event)/sizeof(vdsp0_event[0]))

/* l2 fchm err code, increasing order */
enum {
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	ERR_CODE_WWDT_RESETREQ_ERR       = 18,
	ERR_CODE_PFATALERROR_ERR         = 19,
	ERR_CODE_CORRECTED_ECC_ERR       = 20,
	ERR_CODE_DOUBLE_EXCEPTION_ERR    = 21,
	ERR_CODE_UNCORRECTABLE_ECC_ERROR = 22,
	ERR_CODE_REFILL_ECC_ERROR        = 23,
	ERR_CODE_CLEAN_DROP_ECC_ERROR    = 24,
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	ERR_CODE_WWDT_RESETREQ_ERR       = 14,
	ERR_CODE_PFATALERROR_ERR         = 15,
	ERR_CODE_CORRECTED_ECC_ERR       = 16,
	ERR_CODE_DOUBLE_EXCEPTION_ERR    = 17,
	ERR_CODE_UNCORRECTABLE_ECC_ERROR = 18,
	ERR_CODE_REFILL_ECC_ERROR        = 19,
	ERR_CODE_CLEAN_DROP_ECC_ERROR    = 20,
	ERR_CODE_INT_PORT_ERROR          = 28,
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	ERR_CODE_CORRECTED_ECC_ERR       = 9,
	ERR_CODE_UNCORRECTABLE_ECC_ERROR = 10,
	ERR_CODE_PFATALERROR_ERR         = 11,
	ERR_CODE_WWDT_RESETREQ_ERR       = 28,
#else
#error "undefined CONFIG_ARCH_HOBOT_SOC_SIGI*"
#endif
	ERR_CODE_MAX,
};

struct vdsp_fusa_event {
	uint32_t event_raw;
	uint16_t err_code;
	uint16_t event_id;
	const char *event_name;
};
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
//coverity[misra_c_2012_rule_9_5_violation:SUPPRESS], ## violation reason SYSSW_V_9.5_01
static struct vdsp_fusa_event vdsp0_event[] = {
	/**
	 * NOTE:
	 *   ERR_CODE_WWDT_RESETREQ_ERR no support selfcheck(triggered by vdsp soft crash)
	 *   ERR_CODE_PFATALERROR_ERR J6P and J6B support selfcheck and inject(emit by vdsp core)
	 *   The array subscripts represent the fault bit
	 */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	[VDSP_CORRECTED_ECC_ERR_BIT] = {VDSP0_CORRECTED_ECC_ERR, ERR_CODE_CORRECTED_ECC_ERR, EventId_IntMisinfoErr, "vdsp corrected ecc event"},
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE || defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	[VDSP_DOUBLE_EXCEPTION_ERR_BIT] = {VDSP0_DOUBLE_EXCEPTION_ERR, ERR_CODE_DOUBLE_EXCEPTION_ERR, EventId_IntMisinfoErr, "vdsp double exception event"},
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	[VDSP_UNCORRECTABLE_ECC_ERR_BIT] = {VDSP0_UNCORRECTABLE_ECC_ERROR, ERR_CODE_UNCORRECTABLE_ECC_ERROR, EventId_IntMisinfoErr, "vdsp Uncorrectable ECC event"},
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE || defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	[VDSP_REFILL_ECC_ERR_BIT] = {VDSP0_REFILL_ECC_ERROR, ERR_CODE_REFILL_ECC_ERROR, EventId_IntMisinfoErr, "vdsp refill ecc event"},
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	[VDSP_CLEAN_DROP_ECC_ERR_BIT] = {VDSP0_CLEAN_DROP_ECC_ERROR, ERR_CODE_CLEAN_DROP_ECC_ERROR, EventId_IntMisinfoErr, "vdsp clean drop ecc event"},
#endif
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	[VDSP_INT_PORT_ERR_BIT] = {VDSP0_INT_PORT_ERROR, ERR_CODE_INT_PORT_ERROR, EventId_IntMisinfoErr, "vdsp int port event"},
#endif
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	[VDSP_PFATALERROR_ERR_BIT] = {VDSP0_PFATALERROR_ERR, ERR_CODE_PFATALERROR_ERR, EventId_IntMisinfoErr, "vdsp pfatal event"},
#endif
};

/* vdsp dev */
struct vdsp_info_ctl {
	int32_t dsp_id;				/* dsp id */
	int32_t timeout;			/* boot timeout */
	uint32_t status;			/* vdsp run status */
	char *pathname;				/* vdsp firmware path & name */
	int32_t pathnamelen;			/* vdsp firmware path & name length */
};

struct vdsp_stl_info_ctl {
	int32_t dsp_id;				/* dsp id */
	uint32_t reset_cnt;			/* vdsp reset count */
	uint32_t reset_reason;			/* vdsp reset reason */
};

#define VDSP_IOCTL_MAGIC			(68U)
#define VDSP_IOCTL_STL_RESET_VDSP		_IOWR(VDSP_IOCTL_MAGIC, 12U, struct vdsp_stl_info_ctl)

static int32_t vdsp_uio_stl_parse_err(
	struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info, int32_t report, int32_t is_selfcheck);

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl config the error mask.
 *
 * @param[in] uio_info: the vdsp uio info
 * @param[in] mask: the error source
 * @param[in] flag: 0 --- open the error check;1 --- mask the error check
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_uio_stl_config_err_mask(struct vdsp_uio_info *uio_info, uint32_t mask, int32_t flag)
{
	uint32_t tmp, mask_t;
	mask_t = mask & VDSP0_ALL_ERR;
	tmp = (uint32_t)hb_regmap_read(uio_info->module_id, VDSP_MISSION_INT_MASK1_OFFSET);
	if (flag == 0) {
		tmp &= (0xffffffff & ~mask_t);	//unmask
	} else {
		tmp |= mask_t;	//mask
	}

	hb_regmap_write(uio_info->module_id, VDSP_MISSION_INT_MASK1_OFFSET, tmp);
}


/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl trigger a fault injection
 *
 * @param[in] uio_info: the vdsp uio info
 * @param[in] mask: the error source
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_trigger_err(struct vdsp_uio_info *uio_info, uint16_t err_code)
{
	uint32_t i = 0;
	uint32_t mask;

	for (i = 0; i < VDSP_EVENT_COUNT; i++) {
		if (err_code == vdsp0_event[i].err_code)
			break;
	}
	/* no event found */
	if (i >= VDSP_EVENT_COUNT) {
		VDSP_STL_ERR("unsupport inject err_code:%d\n", err_code);
		return -1;
	}

	VDSP_STL_INFO("try to inject event:%s\n", vdsp0_event[i].event_name);
	mask = vdsp0_event[i].event_raw;
	vdsp_uio_stl_config_err_mask(uio_info, mask, 0);
	hb_regmap_write(uio_info->module_id, VDSP_MISSION_INT_SET1_OFFSET, mask);

	return 0;
}


/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl clear err
 *
 * @param[in] uio_info: the vdsp uio info
 * @param[in] index: the error bit index
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_clear_err(struct vdsp_uio_info *uio_info, uint32_t evtidx)
{
	uint32_t err_mask;

	err_mask = (uint32_t)hb_regmap_read(uio_info->module_id, VDSP_MISSION_INT_STATUS1_OFFSET);
	//clear the err
	hb_regmap_write(uio_info->module_id, VDSP_MISSION_INT_STATUS1_OFFSET, BIT(evtidx));
	//check clear result
	err_mask = (uint32_t)hb_regmap_read(uio_info->module_id, VDSP_MISSION_INT_STATUS1_OFFSET);
	if (err_mask & BIT(evtidx))
		return -1;	//clear failed
	else
		return 0;	// clear success
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl send diag msg
 *
 * @param[in] stl_info: the user stl info
 * @param[in] event_id: the event id
 * @param[in] event_level: the event level
 * @param[in] event_status: the event status
 * @param[in] report: report flag
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_send_msg(struct user_stl_func *stl_info,
	uint16_t event_id, uint8_t event_level, uint8_t event_status, int32_t report)
{
	struct fchm_err fchm_info;

	if (0 == report)
		return 0;

	fchm_info.fchm_id = stl_info->fchm_info.fchm_id;
	fchm_info.fchm_err_code = stl_info->fchm_info.fchm_err_code;
	fchm_info.fchm_fault_sequence = stl_info->fchm_info.fchm_fault_sequence;
	(void)hb_send_hardware_event(stl_info->module_id, event_id, event_level, event_status, &fchm_info);

	return 0;
}

static int32_t vdsp_uio_stl_clear_err_policy(uint32_t i, struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info, int32_t report)
{
	int32_t ret = -1;
	int32_t try_cnt = 3;

	for (; try_cnt > 0; --try_cnt) {
		ret = vdsp_uio_stl_clear_err(uio_info, i);
		if (ret == 0) {
			return 0;
		}
		VDSP_STL_INFO("ModuleId[%d]: %s, clear event eta try_cnt:%d\n", stl_info->module_id, vdsp0_event[i].event_name, try_cnt);
	}

	VDSP_STL_ERR("ModuleId[%d]: %s, clear event failed\n", stl_info->module_id, vdsp0_event[i].event_name);

	return ret;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl reset firmware
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the vdsp uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_reset_vdsp(struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info)
{
	int32_t ret = 0;
	struct vdsp_stl_info_ctl info_data;

	info_data.dsp_id = uio_info->dsp_id;
	info_data.reset_cnt = 0;
	info_data.reset_reason = stl_info->fchm_info.fchm_err_code;

	ret = ioctl(uio_info->vdsp_fd, VDSP_IOCTL_STL_RESET_VDSP, &info_data);
	if (ret < 0) {
		VDSP_STL_ERR("vdsp%d VDSP_IOCTL_STL_RESET_VDSP Failed.\n", uio_info->dsp_id);
	}
	VDSP_STL_INFO("vdsp%d reset count(%d), reason(fusa code:%d)\n",
		uio_info->dsp_id, info_data.reset_cnt, stl_info->fchm_info.fchm_err_code);

	return ret;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl check and clear the wwdt error
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the vdsp uio info
 * @param[in] report: report the error to diagnose
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_parse_wwdt_err(struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info, int32_t report)
{
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)vdsp_uio_stl_send_msg(stl_info, EventId_WdtRstErr, NCF_LEVEL, EventStaFail, report);

	(void)vdsp_uio_stl_reset_vdsp(stl_info, uio_info);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)vdsp_uio_stl_send_msg(stl_info, EventId_WdtRstErr, NCF_LEVEL, EventStaSuccess, report);

	return ret;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl check and clear the pfatal error
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the vdsp uio info
 * @param[in] report: report the error to diagnose
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_parse_pfatal_err(struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info, int32_t report)
{
	int32_t ret = 0;

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	hb_regmap_write(uio_info->module_id, VDSP_PASSWORD_OFFSET, UNLOCK_PASSWORD);
	ret = vdsp_uio_stl_parse_err(stl_info, uio_info, 1, 0);
	hb_regmap_write(uio_info->module_id, VDSP_PASSWORD_OFFSET, LOCK_PASSWORD);
#else
	uint32_t pfaultinfol;
	uint32_t pfaultinfoh;

	pfaultinfol = (uint32_t)hb_regmap_read(uio_info->module_id, VDSP_PFAULTINFO_L_OFFSET);
	pfaultinfoh = (uint32_t)hb_regmap_read(uio_info->module_id, VDSP_PFAULTINFO_H_OFFSET);
	VDSP_STL_INFO("pfaultinfo-0x%x%x.\n", pfaultinfoh, pfaultinfol);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)vdsp_uio_stl_send_msg(stl_info, EventId_Vdsp0SoftErr, NCF_LEVEL, EventStaFail, report);

	(void)vdsp_uio_stl_reset_vdsp(stl_info, uio_info);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)vdsp_uio_stl_send_msg(stl_info, EventId_Vdsp0SoftErr, NCF_LEVEL, EventStaSuccess, report);
#endif

	return ret;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl get event id by err_code
 *
 * @param[in] uio_info: the vdsp uio info
 * @param[in] mask: status bit mask
 *
 * @retval ">= 0": valid error code
 * @retval "< 0": invalid error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_get_event_id_by_err_code(uint16_t err_code)
{
	uint32_t i = 0;
	for (; i < sizeof(vdsp0_event)/sizeof(vdsp0_event[0]); i++) {
		if (err_code == vdsp0_event[i].err_code) {
			return (int32_t)i;
		}
	}

	return -1;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl check intr status bit
 *
 * @param[in] stl_info: the vdsp stl info
 * @param[in] uio_info: the vdsp uio info
 * @param[in] p_event_id: event id
 *
 * @retval "= 0": check fail
 * @retval "!= 0": check pass
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t vdsp_uio_stl_check_intr_status_bit(
	struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info, uint32_t *p_event_id)
{
	uint32_t status;
	int32_t event_id = vdsp_get_event_id_by_err_code(stl_info->fchm_info.fchm_err_code);

	if (event_id < 0) {
		VDSP_STL_ERR("invalid err_code:%d\n", stl_info->fchm_info.fchm_err_code);
		return 0;
	}

	status = (uint32_t)hb_regmap_read(uio_info->module_id, VDSP_MISSION_INT_STATUS1_OFFSET);
	if (0U == (status & VDSP0_ALL_ERR)) {
		VDSP_STL_ERR("no err source found\n");
		return 0;
	} else {
		*p_event_id = (uint32_t)event_id;
		VDSP_STL_INFO("status=0x%x, event_name:\"%s\"\n", status, vdsp0_event[event_id].event_name);
	}

	return (status & vdsp0_event[event_id].event_raw);
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl check and clear the ecc error
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the vdsp uio info
 * @param[in] report: report the error to diagnose
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_parse_ecc_err(struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info, int32_t report)
{
	int32_t ret = 0;
	uint32_t event_id;
	uint8_t event_level = (uint8_t)NCF_LEVEL;

	if (0u != vdsp_uio_stl_check_intr_status_bit(stl_info, uio_info, &event_id)) {
		ret = vdsp_uio_stl_clear_err_policy(event_id, stl_info, uio_info, report);
		if (0 != ret) {
			(void)vdsp_uio_stl_send_msg(stl_info, vdsp0_event[event_id].event_id, event_level, (uint8_t)EventStaFail, report);
		} else {
			VDSP_STL_INFO("module_id:%d (%d, %d), clean success\n",
				uio_info->module_id, stl_info->fchm_info.fchm_id, stl_info->fchm_info.fchm_err_code);
			(void)hb_set_fchm_error_switch(stl_info->fchm_info.fchm_id, stl_info->fchm_info.fchm_err_code, TURN_ON_DETECTION);
		}
	} else {
		VDSP_STL_ERR("parse err_code:%d fail\n", stl_info->fchm_info.fchm_err_code);
		ret = -1;
	}

	return ret;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp stl check and clear the error source
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the vdsp uio info
 * @param[in] report: report the error to diagnose
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_parse_err(struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info, int32_t report,
				      int32_t is_selfcheck)
{
	int32_t ret = 0;
	uint32_t event_id;
	uint8_t event_level = (uint8_t)NCF_LEVEL;

	if (0u != vdsp_uio_stl_check_intr_status_bit(stl_info, uio_info, &event_id)) {
		(void)vdsp_uio_stl_send_msg(stl_info, vdsp0_event[event_id].event_id, event_level, (uint8_t)EventStaFail, report);
		if (0 == is_selfcheck) {
			(void)vdsp_uio_stl_reset_vdsp(stl_info, uio_info);
		} else {
			VDSP_STL_INFO("vdsp%d stl skip reset due to selfcheck\n", uio_info->dsp_id);
		}
		ret = vdsp_uio_stl_clear_err_policy(event_id, stl_info, uio_info, report);
		if (0 == ret) {
			(void)vdsp_uio_stl_send_msg(
				stl_info, vdsp0_event[event_id].event_id, event_level, (uint8_t)EventStaSuccess, report);
		}
	} else {
		VDSP_STL_ERR("parse err_code:%d fail\n", stl_info->fchm_info.fchm_err_code);
		ret = -1;
	}

	return ret;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp uio stl init
 *
 * @param[in] uio_info: the vdsp uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_stl_init(struct vdsp_uio_info *uio_info)
{
	/* 1. unmask all err report */
	vdsp_uio_stl_config_err_mask(uio_info, VDSP0_ALL_ERR, 0);

	/* 2. open vdsp dev */
	uio_info->vdsp_fd = open(uio_info->dev_node, O_RDWR);
	if (uio_info->vdsp_fd < 0) {
		VDSP_STL_ERR("vdsp open %s Failed.\n", uio_info->dev_node);
		return -1;
	}

	VDSP_STL_INFO("vdsp uio stl driver init succeed\n");

	return 0;
}


/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp uio stl deinit
 *
 * @param[in] uio_info: the vdsp uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int vdsp_uio_stl_deinit(struct vdsp_uio_info *uio_info)
{
	int32_t ret = 0;

	/* 1. mask all err report */
	vdsp_uio_stl_config_err_mask(uio_info, VDSP0_ALL_ERR, 1);

	/* 2. close vdsp dev */
	ret = close(uio_info->vdsp_fd);
	if (ret < 0) {
		VDSP_STL_ERR("vdsp close %s Failed.\n", uio_info->dev_node);
		return -1;
	}

	VDSP_STL_INFO("vdsp uio stl driver deinit succeed\n");

	return 0;
}


/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp uio init
 *
 * @param[in] uio_info: the vdsp uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_init(struct vdsp_uio_info *uio_info)
{
	int ret = 0;

	hb_stl_uio_unlock((uint16_t)MODULE_VDSP0);

	ret = vdsp_uio_stl_init(uio_info);
	if (ret != 0){
		hb_stl_uio_lock((uint16_t)MODULE_VDSP0);
		return -EIO;
	}

	hb_stl_uio_lock((uint16_t)MODULE_VDSP0);

	return 0;
}

/**
 * @NO{S05E06C02U}
 * @ASIL{B}
 * @brief vdsp uio deinit
 *
 * @param[in] uio_info: the vdsp uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_uio_deinit(struct vdsp_uio_info *uio_info)
{

	if(vdsp_uio_stl_deinit(uio_info))
		return -1;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vdsp_stl_init(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct vdsp_uio_info *uio_info;

	switch(stl_info->module_id){
	case (uint16_t)MODULE_VDSP0:
		uio_info = &vdsp0_info;
		break;
	case (uint16_t)MODULE_VDSP1:
		uio_info = &vdsp1_info;
		break;
	default:
		VDSP_STL_ERR("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	VDSP_STL_INFO("%s [init].\n", __func__);
	ret = vdsp_uio_init(uio_info);

	return ret;
}

static struct vdsp_uio_info *vdsp_get_uio_info_by_id(uint16_t module_id)
{
	struct vdsp_uio_info *uio_info = NULL;

	switch(module_id){
	case (uint16_t)MODULE_VDSP0:
		uio_info = &vdsp0_info;
		break;
	case (uint16_t)MODULE_VDSP1:
		uio_info = &vdsp1_info;
		break;
	default:
		VDSP_STL_ERR("unknown module id [%d]\n", module_id);
		break;
	}

	return uio_info;
}

static uint16_t vdsp_get_fchm_id_by_stl_info(struct user_stl_func *stl_info)
{
	uint16_t fchm_id = 0u; // FchmId_Invalid

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
	switch(stl_info->module_id) {
	case (uint16_t)MODULE_VDSP0:
		fchm_id = (uint16_t)FchmId_Vdsp0;
		break;
	case (uint16_t)MODULE_VDSP1:
		fchm_id = (uint16_t)FchmId_Vdsp1;
		break;
	default:
		VDSP_STL_ERR("unsupport get fchm_id by module_id(%d)\n", stl_info->module_id);
		break;
	}
#else
	fchm_id = (uint16_t)FchmId_Vdsp;
#endif

	return fchm_id;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vdsp_stl_handle(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct vdsp_uio_info *uio_info;
	uint16_t err_code;
	/** clear and check err **/

	if (stl_info->fchm_info.fchm_id != vdsp_get_fchm_id_by_stl_info(stl_info)) {
		VDSP_STL_ERR("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}

	uio_info = vdsp_get_uio_info_by_id(stl_info->module_id);
	if (NULL == uio_info) {
		return -1;
	}

	err_code = stl_info->fchm_info.fchm_err_code;
	VDSP_STL_INFO("[handle]try to parse & clear & report fusa code:%d\n", err_code);

	if ((uint32_t)ERR_CODE_WWDT_RESETREQ_ERR == err_code) {
		ret = vdsp_uio_stl_parse_wwdt_err(stl_info, uio_info, 1);
	} else if ((uint32_t)ERR_CODE_PFATALERROR_ERR == err_code) {
		ret = vdsp_uio_stl_parse_pfatal_err(stl_info, uio_info, 1);
	} else if ((uint32_t)ERR_CODE_CORRECTED_ECC_ERR == err_code
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP || defined CONFIG_ARCH_HOBOT_SOC_SIGIE
		|| (uint32_t)ERR_CODE_REFILL_ECC_ERROR == err_code || (uint32_t)ERR_CODE_CLEAN_DROP_ECC_ERROR == err_code
#endif
		) {
		hb_regmap_write(uio_info->module_id, VDSP_PASSWORD_OFFSET, UNLOCK_PASSWORD);
		ret = vdsp_uio_stl_parse_ecc_err(stl_info, uio_info, 1);
		hb_regmap_write(uio_info->module_id, VDSP_PASSWORD_OFFSET, LOCK_PASSWORD);
	} else if ((vdsp0_event[0].err_code <= err_code) && (err_code < (uint32_t)ERR_CODE_MAX)) {
		hb_regmap_write(uio_info->module_id, VDSP_PASSWORD_OFFSET, UNLOCK_PASSWORD);
		ret = vdsp_uio_stl_parse_err(stl_info, uio_info, 1, 0);
		hb_regmap_write(uio_info->module_id, VDSP_PASSWORD_OFFSET, LOCK_PASSWORD);
	} else {
		VDSP_STL_ERR("invalid err_code:%d\n", err_code);
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vdsp_stl_deinit(struct user_stl_func *stl_info)
{
	/* close fd, disable fusa */
	int32_t ret = -1;
	struct vdsp_uio_info *uio_info;

	switch(stl_info->module_id){
	case (uint16_t)MODULE_VDSP0:
		uio_info = &vdsp0_info;
		break;
	case (uint16_t)MODULE_VDSP1:
		uio_info = &vdsp1_info;
		break;
	default:
		VDSP_STL_ERR("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	VDSP_STL_INFO("%s [deinit].\n", __func__);
	ret = vdsp_uio_deinit(uio_info);

	return ret;
}

static int run_system_cmd(const char *cmd)
{
	int ret = system(cmd);
	VDSP_STL_INFO("vdsp stl run system_cmd: \"%s\" -> %d\n", cmd, ret);
	return ret;
}

static int32_t vdsp_stl_inject_wwdt(struct user_stl_func *stl_info, struct vdsp_uio_info *uio_info)
{
	int32_t ret = 0;

	int32_t dsp_id = uio_info->dsp_id;
	int32_t rproc_id = uio_info->dsp_id + 1;
	const struct {
		bool check_rc;
		char *fmt;
		int ext_param1;
	} cmds[] = {
		/* depend on vdsp testcase */
		{false,"echo stop > /sys/class/remoteproc/remoteproc%d/state", rproc_id, },
		{true, "echo -n /app/testcase/S05_VDSP/testsuite > /sys/module/firmware_class/parameters/path", },
		{true, "echo vdsp0 > /sys/class/remoteproc/remoteproc%d/firmware", rproc_id, },
		{true, "echo start > /sys/class/remoteproc/remoteproc%d/state", rproc_id, },
		{true, "echo 1 > /sys/devices/virtual/misc/vdsp%d/vdsp_ctrl/wwdt_inject", dsp_id, },
		{true, "sleep 3", },
		{true, "echo stop > /sys/class/remoteproc/remoteproc%d/state", rproc_id, },
	};

	for (uint32_t i = 0; i < sizeof(cmds)/sizeof(cmds[0]); i++) {
		int rc = 0;
		char cmd[256] = {0};
		(void)snprintf(cmd, sizeof(cmd), cmds[i].fmt, cmds[i].ext_param1);
		rc = run_system_cmd(cmd);
		if (cmds[i].check_rc && (rc != 0)) {
			ret = rc;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vdsp_stl_inject(struct user_stl_func *stl_info)
{
	/* trigger event */
	struct vdsp_uio_info *uio_info;
	int32_t ret = 0;

	switch(stl_info->module_id){
	case (uint16_t)MODULE_VDSP0:
		uio_info = &vdsp0_info;
		break;
	case (uint16_t)MODULE_VDSP1:
		uio_info = &vdsp1_info;
		break;
	default:
		VDSP_STL_ERR("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	if (stl_info->fchm_info.fchm_id != vdsp_get_fchm_id_by_stl_info(stl_info)) {
		VDSP_STL_ERR("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}

	VDSP_STL_INFO("[inject]try to inject fusa code:%d\n", stl_info->fchm_info.fchm_err_code);

	// special fchm_err_code handling
	if ((uint32_t)ERR_CODE_WWDT_RESETREQ_ERR == stl_info->fchm_info.fchm_err_code) {
		return vdsp_stl_inject_wwdt(stl_info, uio_info);
	}

	hb_regmap_write(stl_info->module_id, VDSP_PASSWORD_OFFSET, UNLOCK_PASSWORD);
	ret = vdsp_uio_stl_trigger_err(uio_info, stl_info->fchm_info.fchm_err_code);
	// lock control by handling logic
	//hb_regmap_write(stl_info->module_id, VDSP_PASSWORD_OFFSET, LOCK_PASSWORD);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vdsp_stl_selfcheck(struct user_stl_func *stl_info)
{
	uint32_t i = 0;
	struct vdsp_uio_info *uio_info;

	switch(stl_info->module_id){
	case (uint16_t)MODULE_VDSP0:
		uio_info = &vdsp0_info;
		break;
	case (uint16_t)MODULE_VDSP1:
		uio_info = &vdsp1_info;
		break;
	default:
		VDSP_STL_ERR("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	hb_regmap_write(stl_info->module_id, VDSP_PASSWORD_OFFSET, UNLOCK_PASSWORD);
	for (i = 0; i < VDSP_EVENT_COUNT; i++) {
		if (0u == vdsp0_event[i].event_raw) {
			continue;
		}
		VDSP_STL_INFO("[self check]try to inject event:%s\n", vdsp0_event[i].event_name);
		vdsp_uio_stl_trigger_err(uio_info, vdsp0_event[i].err_code);
		usleep(100000);
	}
	hb_regmap_write(stl_info->module_id, VDSP_PASSWORD_OFFSET, LOCK_PASSWORD);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vdsp_stl_clear(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct vdsp_uio_info *uio_info;
	/** clear and check err **/

	switch(stl_info->module_id){
	case (uint16_t)MODULE_VDSP0:
		uio_info = &vdsp0_info;
		break;
	case (uint16_t)MODULE_VDSP1:
		uio_info = &vdsp1_info;
		break;
	default:
		VDSP_STL_ERR("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	if (stl_info->fchm_info.fchm_id != vdsp_get_fchm_id_by_stl_info(stl_info)) {
		VDSP_STL_ERR("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}

	VDSP_STL_INFO("[clear]try to parse & clear event\n");

	ret = vdsp_uio_stl_parse_err(stl_info, uio_info, 0, 1);

	return ret;
}
