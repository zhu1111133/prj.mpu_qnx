//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2022-2024, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

/**
 * @file mailbox_stl.c
 *
 * @NO{S17E09C07U}
 * @ASIL{B}
 */

#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <errno.h>
#include <sys/time.h>
#include <semaphore.h>

#include "mailbox_stl.h"
#include "logging.h"

/*function switch*/
#define MBOX_LOCKSTEP_EN		/**< enable lockstep fusa*/
// #define MBOX_STL_DEBUG			/**< enable debug, for debug only*/

/* convenience wrappers for printing errors and debug messages */
#define mbox_err_fmt(fmt)		"mbox-stl error: %s() [%d]: "fmt
#define mbox_dbg_fmt(fmt)		"mbox-stl debug: %s() [%d]: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_stl_err(fmt, ...)		pr_err(mbox_err_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define mbox_stl_dbg(fmt, ...)		pr_debug(mbox_dbg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

/*bit operation*/
#undef BIT
#ifndef BIT
#define BIT(nr)				((uint32_t)1 << (nr))
#define BIT3(nr)			((uint32_t)3 << (nr))
#endif

/*module info*/
#define MBOX_FAULT_NUM			(1)/**< fault number in a mailbox module, including lockstep only*/

/*fusa register value*/
#define PASSWORD_INIT_VALUE		(0x95F2D303u)/**< fusa password init value*/
#define PASSWORD_DEINIT_VALUE		(PASSWORD_INIT_VALUE)/**< fusa password deinit value*/

/*Report to FCHM*/
#define REPORT_FCHM_ENABLE		(0)/**< enable error report to fchm*/
#define REPORT_FCHM_DISABLE		(1)/**< disable error report to fchm*/

/*errcode*/
#define MBOX_STL_ERR			(-1)/**< failure*/
#define MBOX_STL_OK			(0)/**< success*/

/*stl maigic number*/
#define SELFCHECK_TIMEOUT		(1)/**< selfcheck timeout, sec*/

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
/*module info*/
#define MBOX_MODULE_NUM			(2)/**< the number of mailbox module*/
#define MBOX_FCHM_ID			(FchmId_Media_Top)/**< mailbox fchm id*/
#define MODULE_MBOX0			(ModuleId_Mailbox3)/**< mailbox0 module id*/
#define MODULE_MBOX1			(ModuleId_Mailbox4)/**< mailbox1 module id*/

/*lockstep fusa register offset*/
#define LSP_PASSWORD_OFFSET		(0x300)/**< lockstep password register address offset*/
#define LSP_FUSA_CTRL1_OFFSET		(0x308)/**< lockstep fault injection contral address offset*/
#define LSP_MASK1_OFFSET		(0x314)/**< lockstep MissionIntMask1 address offset*/
#define LSP_STATUS_SET1_OFFSET		(0x324)/**< lockstep MissionIntStatusSet1 address offset*/
#define LSP_STATUS1_OFFSET		(0x334)/**< lockstep MissionIntStatus1 address offset*/

/*mailbox fusa error code*/
#ifndef EERCODE_MBOX
#define ERRCODE_MBOX0_LOCKSTEP		(38u)/**< mailbox module 0 lockstep error code*/
#define ERRCODE_MBOX1_LOCKSTEP		(40u)/**< mailbox module 1 lockstep error code*/
#endif /*EERCODE_MBOX*/

#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
/*module info*/
#define MBOX_MODULE_NUM			(2)/**< the number of mailbox module*/
#define MBOX_FCHM_ID			(FchmId_Gicd)/**< mailbox fchm id*/
#define MODULE_MBOX0			(ModuleId_Mailbox3)/**< mailbox0 module id*/
#define MODULE_MBOX1			(ModuleId_Mailbox4)/**< mailbox1 module id*/

/*lockstep fusa register offset*/
#define LSP_PASSWORD_OFFSET		(0x8300)/**< lockstep password register address offset*/
#define LSP_FUSA_CTRL1_OFFSET		(0x830C)/**< lockstep fault injection contral address offset*/
#define LSP_MASK1_OFFSET		(0x8340)/**< lockstep MissionIntMask1 address offset*/
#define LSP_STATUS_SET1_OFFSET		(0x8344)/**< lockstep MissionIntStatusSet1 address offset*/
#define LSP_STATUS1_OFFSET		(0x8348)/**< lockstep MissionIntStatus1 address offset*/

/*mailbox fusa error code*/
#ifndef EERCODE_MBOX
#define ERRCODE_MBOX0_LOCKSTEP		(15u)/**< mailbox module 0 lockstep error code*/
#define ERRCODE_MBOX1_LOCKSTEP		(16u)/**< mailbox module 1 lockstep error code*/
#endif /*EERCODE_MBOX*/

#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
/*module info*/
#define MBOX_MODULE_NUM			(2)/**< the number of mailbox module*/
#define MBOX_FCHM_ID			(FchmId_Noc)/**< mailbox fchm id*/
#define MODULE_MBOX0			(ModuleId_Mailbox3)/**< mailbox0 module id*/
#define MODULE_MBOX1			(ModuleId_Mailbox4)/**< mailbox1 module id*/

/*lockstep fusa register offset*/
#define LSP_PASSWORD_OFFSET		(0x300)/**< lockstep password register address offset*/
#define LSP_FUSA_CTRL1_OFFSET		(0x304)/**< lockstep fault injection contral address offset*/
#define LSP_MASK1_OFFSET		(0x314)/**< lockstep MissionIntMask1 address offset*/
#define LSP_STATUS_SET1_OFFSET		(0x334)/**< lockstep MissionIntStatusSet1 address offset*/
#define LSP_STATUS1_OFFSET		(0x354)/**< lockstep MissionIntStatus1 address offset*/

/*mailbox fusa error code*/
#ifndef EERCODE_MBOX
#define ERRCODE_MBOX0_LOCKSTEP		(6u)/**< mailbox module 0 lockstep error code*/
#define ERRCODE_MBOX1_LOCKSTEP		(5u)/**< mailbox module 1 lockstep error code*/
#endif /*EERCODE_MBOX*/
#endif

/**
 * @enum mbox_fusa_bit_e
 * Define the descriptor of mailbox fusa register bit.
 * @NO{S17E09C07}
 */
enum mbox_fusa_bit_e
{
	REG_BIT_0 = 0, /**< register bit 0*/
	REG_BIT_1,     /**< register bit 1*/
	REG_BIT_2,     /**< register bit 2*/
	REG_BIT_3,     /**< register bit 3*/
	REG_BIT_4,     /**< register bit 4*/
	REG_BIT_5,     /**< register bit 5*/
	REG_BIT_6,     /**< register bit 6*/
	REG_BIT_7,     /**< register bit 7*/
	REG_BIT_8,     /**< register bit 8*/
	REG_BIT_9,     /**< register bit 9*/
	REG_BIT_10,    /**< register bit 10*/
	REG_BIT_11,    /**< register bit 11*/
	REG_BIT_12,    /**< register bit 12*/
	REG_BIT_13,    /**< register bit 13*/
	REG_BIT_14,    /**< register bit 14*/
	REG_BIT_15,    /**< register bit 15*/
	REG_BIT_16,    /**< register bit 16*/
	REG_BIT_17,    /**< register bit 17*/
	REG_BIT_18,    /**< register bit 18*/
	REG_BIT_19,    /**< register bit 19*/
	REG_BIT_20,    /**< register bit 20*/
	REG_BIT_21,    /**< register bit 21*/
	REG_BIT_22,    /**< register bit 22*/
	REG_BIT_23,    /**< register bit 23*/
	REG_BIT_24,    /**< register bit 24*/
	REG_BIT_25,    /**< register bit 25*/
	REG_BIT_26,    /**< register bit 26*/
	REG_BIT_27,    /**< register bit 27*/
	REG_BIT_28,    /**< register bit 28*/
	REG_BIT_29,    /**< register bit 29*/
	REG_BIT_30,    /**< register bit 30*/
	REG_BIT_31,    /**< register bit 31*/
};

/**
 * @struct mbox_uio_info
 * @brief Define the descriptor of mailbox uio device.
 * @NO{S17E09C07}
 */
struct mbox_uio_info {
	uint16_t module_id;/**< module id*/
	uint32_t ctrl1_bit;/**< fusa ctrl1 bit*/
	uint32_t mask1_bit;/**< fusa mask1 bit*/
	uint32_t set1_bit;/**< fusa set1 bit*/
	uint32_t status1_bit;/**< fusa set1 bit*/
	uint16_t err_code;/**< fusa error code*/
	sem_t selfcheck_sem;/**< selfcheck semaphore*/
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static struct mbox_uio_info mbox0_info = {
	.module_id = (uint16_t)MODULE_MBOX0,
	.ctrl1_bit = (uint32_t)REG_BIT_6,
	.mask1_bit = (uint32_t)REG_BIT_8,
	.set1_bit = (uint32_t)REG_BIT_8,
	.status1_bit = (uint32_t)REG_BIT_8,
};

static struct mbox_uio_info mbox1_info = {
	.module_id = (uint16_t)MODULE_MBOX1,
	.ctrl1_bit = (uint32_t)REG_BIT_8,
	.mask1_bit = (uint32_t)REG_BIT_9,
	.set1_bit = (uint32_t)REG_BIT_9,
	.status1_bit = (uint32_t)REG_BIT_9,
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
static struct mbox_uio_info mbox0_info = {
	.module_id = (uint16_t)MODULE_MBOX0,
	.ctrl1_bit = (uint32_t)REG_BIT_0,
	.mask1_bit = (uint32_t)REG_BIT_0,
	.set1_bit = (uint32_t)REG_BIT_0,
	.status1_bit = (uint32_t)REG_BIT_0,
};

static struct mbox_uio_info mbox1_info = {
	.module_id = (uint16_t)MODULE_MBOX1,
	.ctrl1_bit = (uint32_t)REG_BIT_2,
	.mask1_bit = (uint32_t)REG_BIT_1,
	.set1_bit = (uint32_t)REG_BIT_1,
	.status1_bit = (uint32_t)REG_BIT_1,
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct mbox_uio_info mbox0_info = {
	.module_id = (uint16_t)MODULE_MBOX0,
	.ctrl1_bit = (uint32_t)REG_BIT_2,
	.mask1_bit = (uint32_t)REG_BIT_0,
	.set1_bit = (uint32_t)REG_BIT_0,
	.status1_bit = (uint32_t)REG_BIT_0,
};

static struct mbox_uio_info mbox1_info = {
	.module_id = (uint16_t)MODULE_MBOX1,
	.ctrl1_bit = (uint32_t)REG_BIT_4,
	.mask1_bit = (uint32_t)REG_BIT_1,
	.set1_bit = (uint32_t)REG_BIT_1,
	.status1_bit = (uint32_t)REG_BIT_1,
};
#endif
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_init(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0u;

	mbox_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/* clear module status register, write 1 to clear*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = (uint32_t)ret | BIT(uio_info->status1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	/* enable module mask register, write 0 to enable*/
	ret = hb_regmap_read(uio_info->module_id, LSP_MASK1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = (uint32_t)ret & (~BIT(uio_info->mask1_bit));
	ret = hb_regmap_write(uio_info->module_id, LSP_MASK1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	mbox_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return ret;
}

static int32_t lockstep_uio_deinit(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0u;

	mbox_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	ret = hb_regmap_read(uio_info->module_id, LSP_MASK1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = (uint32_t)ret | BIT(uio_info->mask1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_MASK1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	mbox_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_selfcheck(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0u;

	mbox_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		mbox_stl_err("lockstep status error, please clear status\n");
		return MBOX_STL_ERR;
	}

	/*trigger lockstep error by set register*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS_SET1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = (uint32_t)ret | BIT(uio_info->set1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS_SET1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	mbox_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_clear(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0u;

	mbox_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	if (((uint32_t)ret & BIT(uio_info->status1_bit)) == 0u) {
		mbox_stl_err("no error source found\n");
		return MBOX_STL_ERR;
	}

	/* clear module status register, write 1 to clear*/
	val = (uint32_t)ret | BIT(uio_info->status1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		mbox_stl_err("clear error failed\n");
		return MBOX_STL_ERR;
	}

	mbox_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_inject(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0u;

	mbox_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		mbox_stl_err("lockstep status error, please clear status\n");
		return MBOX_STL_ERR;
	}

	/*trigger lockstep error by ctrl register*/
	ret = hb_regmap_read(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = ((uint32_t)ret & (~BIT3(uio_info->ctrl1_bit))) | BIT(uio_info->ctrl1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	mbox_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
#ifdef MBOX_STL_DEBUG
static int32_t lockstep_uio_handle(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0u;

	mbox_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	if (((uint32_t)ret & BIT(uio_info->status1_bit)) == 0u) {
		mbox_stl_err("no error source found\n");
		return MBOX_STL_ERR;
	}

	/* clear module ctrl register, write 0 to clear*/
	ret = hb_regmap_read(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	val = (uint32_t)ret & (~BIT3(uio_info->ctrl1_bit));
	ret = hb_regmap_write(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	/* clear module status register, write 1 to clear*/
	val = (uint32_t)ret | BIT(uio_info->status1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS1_OFFSET, val);
	if (ret < 0) {
		mbox_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return MBOX_STL_ERR;
	}

	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		mbox_stl_err("clear error failed\n");
		return MBOX_STL_ERR;
	}

	mbox_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
#endif /*MBOX_STL_DEBUG*/
static int32_t mbox_uio_init(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;

#ifdef MBOX_LOCKSTEP_EN
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
	ret = lockstep_uio_init(uio_info);
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		mbox_stl_err("lockstep_uio_init failed: %d\n", ret);
		return ret;
	}
#endif /*MBOX_LOCKSTEP_EN*/

	return ret;
}

static int32_t mbox_uio_deinit(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;

#ifdef MBOX_LOCKSTEP_EN
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
	ret = lockstep_uio_deinit(uio_info);
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		mbox_stl_err("lockstep_uio_deinit failed: %d\n", ret);
		return ret;
	}
#endif /*MBOX_LOCKSTEP_EN*/

	return ret;
}

static int32_t mbox_uio_selfcheck(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;
	struct timespec timeout;

#ifdef MBOX_LOCKSTEP_EN
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
	ret = lockstep_uio_selfcheck(uio_info);
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		mbox_stl_err("lockstep_uio_selfcheck failed: %d\n", ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &timeout);
	timeout.tv_sec += (time_t)SELFCHECK_TIMEOUT;
	ret = sem_timedwait(&uio_info->selfcheck_sem, &timeout);
	if (ret != 0) {
		mbox_stl_err("lockstep_uio_selfcheck wait sem failed: %d\n", ret);
		return MBOX_STL_ERR;
	}
#endif /*MBOX_LOCKSTEP_EN*/

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t mbox_uio_clear(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;

	mbox_stl_dbg("run [%s][mod_id %d][err_code %d]\n",
			__func__, uio_info->module_id, uio_info->err_code);
	if (uio_info->err_code == ERRCODE_MBOX0_LOCKSTEP ||
	    uio_info->err_code == ERRCODE_MBOX1_LOCKSTEP) {
#ifdef MBOX_LOCKSTEP_EN
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
		ret = lockstep_uio_clear(uio_info);
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			mbox_stl_err("lockstep_uio_clear failed: %d\n", ret);
			return ret;
		}
#endif /*MBOX_LOCKSTEP_EN*/
	} else {
		mbox_stl_err("[mod_id %d][err_code %d] is invalid\n",
				uio_info->module_id, uio_info->err_code);
		return MBOX_STL_ERR;

	}

	sem_post(&uio_info->selfcheck_sem);
	mbox_stl_dbg("run [%s][mod_id %d][err_code %d] success\n",
			__func__, uio_info->module_id, uio_info->err_code);

	return ret;
}

static int32_t mbox_uio_inject(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;

#ifdef MBOX_LOCKSTEP_EN
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
	ret = lockstep_uio_inject(uio_info);
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		mbox_stl_err("lockstep_uio_inject failed: %d\n", ret);
		return ret;
	}
#endif /*MBOX_LOCKSTEP_EN*/

	return ret;
}
#ifdef MBOX_STL_DEBUG
static int32_t mbox_uio_handle(struct mbox_uio_info *uio_info)
{
	int32_t ret = 0;

	mbox_stl_dbg("run [%s][mod_id %d][err_code %d]\n",
			__func__, uio_info->module_id, uio_info->err_code);
	if (uio_info->err_code == ERRCODE_MBOX0_LOCKSTEP ||
	    uio_info->err_code == ERRCODE_MBOX1_LOCKSTEP) {
#ifdef MBOX_LOCKSTEP_EN
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
		ret = lockstep_uio_handle(uio_info);
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			mbox_stl_err("lockstep_uio_init failed: %d\n", ret);
			return ret;
		}
#endif /*MBOX_LOCKSTEP_EN*/
	} else {
		mbox_stl_err("[mod_id %d][err_code %d] is invalid\n",
				uio_info->module_id, uio_info->err_code);
		return MBOX_STL_ERR;

	}

	mbox_stl_dbg("run [%s][mod_id %d][err_code %d] success\n",
			__func__, uio_info->module_id, uio_info->err_code);

	return ret;
}
#endif /*MBOX_STL_DEBUG*/
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mailbox_stl_init(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct mbox_uio_info *uio_info;

	mbox_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	switch(stl_info->module_id){
	case (uint16_t)MODULE_MBOX0:
		uio_info = &mbox0_info;
		break;
	case (uint16_t)MODULE_MBOX1:
		uio_info = &mbox1_info;
		break;
	default:
		mbox_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return MBOX_STL_ERR;
	}

	sem_init(&uio_info->selfcheck_sem, 0, 0);
	ret = mbox_uio_init(uio_info);
	if (ret == 0) {
		mbox_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		sem_destroy(&uio_info->selfcheck_sem);
		mbox_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mailbox_stl_deinit(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct mbox_uio_info *uio_info;

	mbox_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	switch(stl_info->module_id){
	case (uint16_t)MODULE_MBOX0:
		uio_info = &mbox0_info;
		break;
	case (uint16_t)MODULE_MBOX1:
		uio_info = &mbox1_info;
		break;
	default:
		mbox_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return MBOX_STL_ERR;
	}

	sem_destroy(&uio_info->selfcheck_sem);
	ret = mbox_uio_deinit(uio_info);
	if (ret == 0) {
		mbox_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		mbox_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mailbox_stl_selfcheck(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct mbox_uio_info *uio_info;

	mbox_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	switch(stl_info->module_id){
	case (uint16_t)MODULE_MBOX0:
		uio_info = &mbox0_info;
		break;
	case (uint16_t)MODULE_MBOX1:
		uio_info = &mbox1_info;
		break;
	default:
		mbox_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return MBOX_STL_ERR;
	}

	ret = mbox_uio_selfcheck(uio_info);
	if (ret == 0) {
		mbox_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		mbox_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mailbox_stl_clear(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct mbox_uio_info *uio_info;

	mbox_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	if (stl_info->fchm_info.fchm_id != (uint16_t)MBOX_FCHM_ID) {
		mbox_stl_err("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return MBOX_STL_ERR;
	}

	switch(stl_info->module_id){
	case (uint16_t)MODULE_MBOX0:
		uio_info = &mbox0_info;
		break;
	case (uint16_t)MODULE_MBOX1:
		uio_info = &mbox1_info;
		break;
	default:
		mbox_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return MBOX_STL_ERR;
	}

	uio_info->err_code = stl_info->fchm_info.fchm_err_code;
	ret = mbox_uio_clear(uio_info);
	if (ret == 0) {
		mbox_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		mbox_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mailbox_stl_inject(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct mbox_uio_info *uio_info;

	mbox_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	if (stl_info->fchm_info.fchm_id != (uint16_t)MBOX_FCHM_ID) {
		mbox_stl_err("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return MBOX_STL_ERR;
	}

	switch(stl_info->module_id){
	case (uint16_t)MODULE_MBOX0:
		uio_info = &mbox0_info;
		break;
	case (uint16_t)MODULE_MBOX1:
		uio_info = &mbox1_info;
		break;
	default:
		mbox_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return MBOX_STL_ERR;
	}

	ret = mbox_uio_inject(uio_info);
	if (ret == 0) {
		mbox_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		mbox_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mailbox_stl_handle(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct mbox_uio_info *uio_info;

#ifdef MBOX_STL_DEBUG
	mbox_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	if (stl_info->fchm_info.fchm_id != MBOX_FCHM_ID) {
		mbox_stl_err("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return MBOX_STL_ERR;
	}

	switch(stl_info->module_id){
	case (uint16_t)MODULE_MBOX0:
		uio_info = &mbox0_info;
		break;
	case (uint16_t)MODULE_MBOX1:
		uio_info = &mbox1_info;
		break;
	default:
		mbox_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return MBOX_STL_ERR;
	}

	uio_info->err_code = stl_info->fchm_info.fchm_err_code;
	ret = mbox_uio_handle(uio_info);
	if (ret == 0) {
		mbox_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		mbox_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}
#endif /*MBOX_STL_DEBUG*/
	(void)uio_info;

	return ret;
}
