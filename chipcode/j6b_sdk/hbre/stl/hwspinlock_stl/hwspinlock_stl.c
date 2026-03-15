//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2022-2024, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

/**
 * @file hwspinlock_stl.c
 *
 * @NO{S17E09C05U}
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

#include "hwspinlock_stl.h"
#include "logging.h"

/*function switch*/
#define HWLOCK_LOCKSTEP_EN		/**< enable lockstep fusa*/
#define HWLOCK_PARITY_EN		/**< enable parity fusa*/
// #define HWLOCK_STL_DEBUG		/**< enable debug, for debug only*/

/* convenience wrappers for printing errors and debug messages */
#define hwlock_err_fmt(fmt)		"hwlock-stl error: %s() [%d]: "fmt
#define hwlock_dbg_fmt(fmt)		"hwlock-stl debug: %s() [%d]: "fmt
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_stl_err(fmt, ...)	pr_err(hwlock_err_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_stl_dbg(fmt, ...)	pr_debug(hwlock_dbg_fmt(fmt), __func__, __LINE__, ##__VA_ARGS__)

/*bit operation*/
#undef BIT
#ifndef BIT
#define BIT(nr)				((uint32_t)1 << (nr))
#define BIT3(nr)			((uint32_t)3 << (nr))
#endif

/*module info*/
#define HWLOCK_FAULT_NUM		(2)/**< the fault number in a hwspinlock module, including lockstep and parity*/

/*parity fusa register offset*/
#define PT_GETKEY0_OFFSET		(0X0)/**< hwspinlock getkey0 register address offset, apply in parity fault injection*/
#define PT_KEY_RESET_OFFSET		(0XFC)/**< hwspinlock reset key register address offset*/
#define PT_FUSA_PSWD_OFFSET		(0x800)/**< parity password register address offset*/
#define PT_FUSA_CTRL_OFFSET		(0x804)/**< parity fault injection control register address offset*/
#define PT_MASK0_OFFSET			(0x810)/**< parity MissionIntMask0 address offset*/
#define PT_STATUS_SET0_OFFSET		(0x820)/**< parity MissionIntStatusSet0 address offset*/
#define PT_STATUS0_OFFSET		(0x830)/**< parity MissionIntStatus0 address offset*/

/*fusa register value*/
#define PASSWORD_INIT_VALUE		(0x95F2D303u)/**< fusa password init value*/
#define PASSWORD_DEINIT_VALUE		(PASSWORD_INIT_VALUE)/**< fusa password deinit value*/

/*Report to FCHM*/
#define REPORT_FCHM_ENABLE		(0)/**< enable error report to fchm*/
#define REPORT_FCHM_DISABLE		(1)/**< disable error report to fchm*/

/*errcode*/
#define HWLOCK_STL_ERR			(-1)/**< failure*/
#define HWLOCK_STL_OK			(0)/**< success*/

/*stl maigic number*/
#define PARITY_EVEN			(1u)/**< parity even*/
#define PARITY_GET_KEY_OFFSET		(3)/**< parity getkey offset value*/
#define DEV_NAME_LEN			(64)/**< name length*/
#define SELFCHECK_TIMEOUT		(1)/**< selfcheck timeout, sec*/

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
/*module info*/
#define HWLOCK_MODULE_NUM		(2)/**< the number of hwspinlock module*/
#define HWLOCK_FCHM_ID			(FchmId_Media_Top)/**< hwspinlock fchm id*/
#define MODULE_HWLOCK0			(ModuleId_Hwspinlock1)/**< hwspinlock0 module id*/
#define MODULE_HWLOCK1			(ModuleId_Hwspinlock2)/**< hwspinlock1 module id*/

/*lockstep fusa register offset*/
#define LSP_PASSWORD_OFFSET		(0x300)/**< lockstep password register address offset*/
#define LSP_FUSA_CTRL1_OFFSET		(0x308)/**< lockstep fault injection contral address offset*/
#define LSP_MASK1_OFFSET		(0x314)/**< lockstep MissionIntMask1 address offset*/
#define LSP_STATUS_SET1_OFFSET		(0x324)/**< lockstep MissionIntStatusSet1 address offset*/
#define LSP_STATUS1_OFFSET		(0x334)/**< lockstep MissionIntStatus1 address offset*/

/*hwspinlock fusa error code*/
#ifndef EERCODE_HWLOCK
#define ERRCODE_HWLOCK0_LOCKSTEP	(48u)/**< hwspinlock module 0 lockstep error code*/
#define ERRCODE_HWLOCK1_LOCKSTEP	(49u)/**< hwspinlock module 1 lockstep error code*/
#define ERRCODE_HWLOCK0_PARITY		(50u)/**< hwspinlock module 0 parity error code*/
#define ERRCODE_HWLOCK1_PARITY		(51u)/**< hwspinlock module 1 parity error code*/
#endif /*EERCODE_HWLOCK*/
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
/*module info*/
#define HWLOCK_MODULE_NUM		(2)/**< the number of hwspinlock module*/
#define HWLOCK_FCHM_ID			(FchmId_Gicd)/**< hwspinlock fchm id*/
#define MODULE_HWLOCK0			(ModuleId_Hwspinlock1)/**< hwspinlock0 module id*/
#define MODULE_HWLOCK1			(ModuleId_Hwspinlock2)/**< hwspinlock1 module id*/

/*lockstep fusa register offset*/
#define LSP_PASSWORD_OFFSET		(0x8300)/**< lockstep password register address offset*/
#define LSP_FUSA_CTRL1_OFFSET		(0x830C)/**< lockstep fault injection contral address offset*/
#define LSP_MASK1_OFFSET		(0x8340)/**< lockstep MissionIntMask1 address offset*/
#define LSP_STATUS_SET1_OFFSET		(0x8344)/**< lockstep MissionIntStatusSet1 address offset*/
#define LSP_STATUS1_OFFSET		(0x8348)/**< lockstep MissionIntStatus1 address offset*/

/*hwspinlock fusa error code*/
#ifndef EERCODE_HWLOCK
#define ERRCODE_HWLOCK0_LOCKSTEP	(24u)/**< hwspinlock module 0 lockstep error code*/
#define ERRCODE_HWLOCK1_LOCKSTEP	(25u)/**< hwspinlock module 1 lockstep error code*/
#define ERRCODE_HWLOCK0_PARITY		(39u)/**< hwspinlock module 0 parity error code*/
#define ERRCODE_HWLOCK1_PARITY		(40u)/**< hwspinlock module 1 parity error code*/
#endif /*EERCODE_HWLOCK*/
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
/*module info*/
#define HWLOCK_MODULE_NUM		(1)/**< the number of hwspinlock module*/
#define HWLOCK_FCHM_ID			(FchmId_Noc)/**< hwspinlock fchm id*/
#define MODULE_HWLOCK0			(ModuleId_Hwspinlock1)/**< hwspinlock0 module id*/

/*lockstep fusa register offset*/
#define LSP_PASSWORD_OFFSET		(0x300)/**< lockstep password register address offset*/
#define LSP_FUSA_CTRL1_OFFSET		(0x304)/**< lockstep fault injection contral address offset*/
#define LSP_MASK1_OFFSET		(0x314)/**< lockstep MissionIntMask1 address offset*/
#define LSP_STATUS_SET1_OFFSET		(0x334)/**< lockstep MissionIntStatusSet1 address offset*/
#define LSP_STATUS1_OFFSET		(0x354)/**< lockstep MissionIntStatus1 address offset*/

/*hwspinlock fusa error code*/
#ifndef EERCODE_HWLOCK
#define ERRCODE_HWLOCK0_LOCKSTEP	(4u)/**< hwspinlock module 0 lockstep error code*/
#define ERRCODE_HWLOCK0_PARITY		(7u)/**< hwspinlock module 0 parity error code*/
#endif /*EERCODE_HWLOCK*/
#endif

/**
 * @enum hwlock_fusa_bit_e
 * Define the descriptor of hwspinlock fusa register bit.
 * @NO{S17E09C05}
 */
enum hwlock_fusa_bit_e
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
 * @struct hwlock_uio_info
 * @brief Define the descriptor of hwspinlock uio device.
 * @NO{S17E09C05}
 */
struct hwlock_uio_info {
	const char node_uio_dev[DEV_NAME_LEN];/**< uio device pathname*/
	const char node_uio_size[DEV_NAME_LEN];/**< uio size pathname*/
	void *access_addr;/**< access start address in user space*/
	int32_t access_size;/**< address access address size in user space*/
	uint16_t module_id;/**< module id*/
	uint32_t ctrl1_bit;/**< fusa ctrl1 bit*/
	uint32_t mask1_bit;/**< fusa mask1 bit*/
	uint32_t set1_bit;/**< fusa set1 bit*/
	uint32_t status1_bit;/**< fusa set1 bit*/
	uint16_t err_code;/**< fusa error code*/
	sem_t selfcheck_sem;/**< selfcheck semaphore*/
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static struct hwlock_uio_info hwlock0_info = {
	//.node_uio_dev = "/dev/hbuio/uio_hwspinlock0/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_hwspinlock0/class/maps/map0/size",
	.node_uio_dev = "/dev/uio2",
	.node_uio_size = "/sys/class/uio/uio2/maps/map0/size",
	.module_id = (uint16_t)MODULE_HWLOCK0,
	.ctrl1_bit = (uint32_t)REG_BIT_10,
	.mask1_bit = (uint32_t)REG_BIT_10,
	.set1_bit = (uint32_t)REG_BIT_10,
	.status1_bit = (uint32_t)REG_BIT_10,

};

static struct hwlock_uio_info hwlock1_info = {
	//.node_uio_dev = "/dev/hbuio/uio_hwspinlock1/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_hwspinlock1/class/maps/map0/size",
	.node_uio_dev = "/dev/uio3",
	.node_uio_size = "/sys/class/uio/uio3/maps/map0/size",
	.module_id = (uint16_t)MODULE_HWLOCK1,
	.ctrl1_bit = (uint32_t)REG_BIT_12,
	.mask1_bit = (uint32_t)REG_BIT_11,
	.set1_bit = (uint32_t)REG_BIT_11,
	.status1_bit = (uint32_t)REG_BIT_11,
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP
static struct hwlock_uio_info hwlock0_info = {
	//.node_uio_dev = "/dev/hbuio/uio_hwspinlock0/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_hwspinlock0/class/maps/map0/size",
	.node_uio_dev = "/dev/uio4",
	.node_uio_size = "/sys/class/uio/uio4/maps/map0/size",
	.module_id = (uint16_t)MODULE_HWLOCK0,
	.ctrl1_bit = (uint32_t)REG_BIT_18,
	.mask1_bit = (uint32_t)REG_BIT_9,
	.set1_bit = (uint32_t)REG_BIT_9,
	.status1_bit = (uint32_t)REG_BIT_9,

};

static struct hwlock_uio_info hwlock1_info = {
	//.node_uio_dev = "/dev/hbuio/uio_hwspinlock1/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_hwspinlock1/class/maps/map0/size",
	.node_uio_dev = "/dev/uio5",
	.node_uio_size = "/sys/class/uio/uio5/maps/map0/size",
	.module_id = (uint16_t)MODULE_HWLOCK1,
	.ctrl1_bit = (uint32_t)REG_BIT_20,
	.mask1_bit = (uint32_t)REG_BIT_10,
	.set1_bit = (uint32_t)REG_BIT_10,
	.status1_bit = (uint32_t)REG_BIT_10,
};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct hwlock_uio_info hwlock0_info = {
	//.node_uio_dev = "/dev/hbuio/uio_hwspinlock0/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_hwspinlock0/class/maps/map0/size",
	.node_uio_dev = "/dev/uio2",
	.node_uio_size = "/sys/class/uio/uio2/maps/map0/size",
	.module_id = (uint16_t)MODULE_HWLOCK0,
	.ctrl1_bit = (uint32_t)REG_BIT_6,
	.mask1_bit = (uint32_t)REG_BIT_2,
	.set1_bit = (uint32_t)REG_BIT_2,
	.status1_bit = (uint32_t)REG_BIT_2,

};
#endif

static uint32_t hwlock_uio_read_reg(struct hwlock_uio_info *uio_info, uint32_t reg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return *((volatile uint32_t *)((uint8_t *)uio_info->access_addr + reg));
}

static void hwlock_uio_write_reg(struct hwlock_uio_info *uio_info, uint32_t reg, uint32_t val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	*(volatile uint32_t *)((uint8_t *)uio_info->access_addr + reg) = val;
}

static uint32_t even_parity(uint32_t num)
{
	uint32_t parity = 0;

	while (num) {
		parity ^= (num & PARITY_EVEN);
		num >>= PARITY_EVEN;
	}

	return parity;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_init(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0u;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/* clear module status register, write 1 to clear*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = (uint32_t)ret | BIT(uio_info->status1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	/* enable module mask register, write 0 to enable*/
	ret = hb_regmap_read(uio_info->module_id, LSP_MASK1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = (uint32_t)ret & (~BIT(uio_info->mask1_bit));
	ret = hb_regmap_write(uio_info->module_id, LSP_MASK1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return ret;
}

static int32_t lockstep_uio_deinit(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	ret = hb_regmap_read(uio_info->module_id, LSP_MASK1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = (uint32_t)ret | BIT(uio_info->mask1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_MASK1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_selfcheck(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		hwlock_stl_err("lockstep status error, please clear status\n");
		return HWLOCK_STL_ERR;
	}

	/*trigger lockstep error by set register*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS_SET1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = (uint32_t)ret | BIT(uio_info->set1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS_SET1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_clear(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	if (((uint32_t)ret & BIT(uio_info->status1_bit)) == 0u) {
		hwlock_stl_err("no error source found\n");
		return HWLOCK_STL_ERR;
	}

	/* clear module status register, write 1 to clear*/
	val = (uint32_t)ret | BIT(uio_info->status1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		hwlock_stl_err("clear error failed\n");
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t lockstep_uio_inject(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		hwlock_stl_err("lockstep status error, please clear status\n");
		return HWLOCK_STL_ERR;
	}

	/*trigger lockstep error by ctrl register*/
	ret = hb_regmap_read(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = ((uint32_t)ret & (~BIT3(uio_info->ctrl1_bit))) | BIT(uio_info->ctrl1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
#ifdef HWLOCK_STL_DEBUG
static int32_t lockstep_uio_handle(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;
	uint32_t val = 0;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);

	/*check lockstep status*/
	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	if (((uint32_t)ret & BIT(uio_info->status1_bit)) == 0u) {
		hwlock_stl_err("no error source found\n");
		return HWLOCK_STL_ERR;
	}

	/* clear module ctrl register, write 0 to clear*/
	ret = hb_regmap_read(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_read failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	val = (uint32_t)ret & (~BIT3(uio_info->ctrl1_bit));
	ret = hb_regmap_write(uio_info->module_id, LSP_FUSA_CTRL1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	/* clear module status register, write 1 to clear*/
	val = (uint32_t)ret | BIT(uio_info->status1_bit);
	ret = hb_regmap_write(uio_info->module_id, LSP_STATUS1_OFFSET, val);
	if (ret < 0) {
		hwlock_stl_err("hb_regmap_write failed, ret = %d\n", ret);
		return HWLOCK_STL_ERR;
	}

	ret = hb_regmap_read(uio_info->module_id, LSP_STATUS1_OFFSET);
	val = (uint32_t)ret & BIT(uio_info->status1_bit);
	if (val != 0u) {
		hwlock_stl_err("clear error failed\n");
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
#endif /*HWLOCK_STL_DEBUG*/
#ifdef __QNX__
static int32_t parity_uio_init(struct hwlock_uio_info *uio_info, struct user_stl_func *stl_info)
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t parity_uio_init(struct hwlock_uio_info *uio_info)
#endif
{
#ifdef __QNX__
	uio_info->access_addr = stl_info->access_addr;
	uio_info->access_size = stl_info->access_size;
#else
	int32_t ret;
	int32_t uio_fd, size_fd;
	char uio_size_buf[DEV_NAME_LEN];
	int32_t uio_size;
	void *access_addr;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	hb_stl_uio_unlock(uio_info->module_id);
	uio_fd = open(uio_info->node_uio_dev, O_RDWR);
	if (uio_fd < 0) {
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_22.10_01
		hwlock_stl_err("uio_fd open failed, fd = %d, errno = %d\n", uio_fd, errno);
		hb_stl_uio_lock(uio_info->module_id);
		return HWLOCK_STL_ERR;
	}
	size_fd = open(uio_info->node_uio_size, O_RDONLY);
	if (size_fd < 0) {
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_22.10_01
		hwlock_stl_err("size_fd open failed, fd = %d, errno = %d\n", size_fd, errno);
		close(uio_fd);
		hb_stl_uio_lock(uio_info->module_id);
		return HWLOCK_STL_ERR;
	}
	ret = (int32_t)read(size_fd, uio_size_buf, sizeof(uio_size_buf));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_22.10_01
		hwlock_stl_err("uio_size_buf read failed, errno = %d, ret = %d\n", errno, ret);
		close(uio_fd);
		close(size_fd);
		hb_stl_uio_lock(uio_info->module_id);
		return HWLOCK_STL_ERR;
	}
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	uio_size = (int32_t)strtol(uio_size_buf, NULL, 0);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	access_addr = mmap(NULL, (size_t)uio_size, (uint32_t)PROT_READ | (uint32_t)PROT_WRITE, MAP_SHARED, uio_fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (access_addr == MAP_FAILED) {
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_22.10_01
		hwlock_stl_err("UIO mmap failed, errno = %d\n", errno);
		close(uio_fd);
		close(size_fd);
		hb_stl_uio_lock(uio_info->module_id);
		return HWLOCK_STL_ERR;
	}
	uio_info->access_addr = access_addr;
	uio_info->access_size = uio_size;
	hwlock_stl_dbg("HWLOCK UIO mmap device (lenth %#x) can be access over logical address %p\n", uio_size, access_addr);
#endif

	/*enable password*/
	hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_INIT_VALUE);

	/*enable decode*/
	hwlock_uio_write_reg(uio_info, PT_FUSA_CTRL_OFFSET, BIT(REG_BIT_0));

	/*clear module status register, write 1 to clear*/
	hwlock_uio_write_reg(uio_info, PT_STATUS0_OFFSET, BIT(REG_BIT_0));

	/*enable mask*/
	hwlock_uio_write_reg(uio_info, PT_MASK0_OFFSET, REPORT_FCHM_ENABLE);
#ifdef __linux__
	close(uio_fd);
	close(size_fd);
#endif
	hb_stl_uio_lock(uio_info->module_id);
	hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_DEINIT_VALUE);

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}

static int32_t parity_uio_deinit(struct hwlock_uio_info *uio_info)
{
	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_INIT_VALUE);
	hwlock_uio_write_reg(uio_info, PT_MASK0_OFFSET, REPORT_FCHM_DISABLE);
	hwlock_uio_write_reg(uio_info, PT_FUSA_CTRL_OFFSET, 0);
	hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_DEINIT_VALUE);
#ifdef __linux__
	munmap(uio_info->access_addr, (size_t)uio_info->access_size);
#endif
	uio_info->access_addr = NULL;
	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}

static int32_t parity_uio_selfcheck(struct hwlock_uio_info *uio_info)
{
	uint32_t status = 0u;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	status = hwlock_uio_read_reg(uio_info, PT_STATUS0_OFFSET);
	status &= BIT(REG_BIT_0);
	if (status != 0u) {
		hwlock_stl_err("parity status error, please clear status\n");
		return HWLOCK_STL_ERR;
	}

	/*trigger parity error*/
	hwlock_uio_write_reg(uio_info, PT_STATUS_SET0_OFFSET, BIT(REG_BIT_0));

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}

static int32_t parity_uio_clear(struct hwlock_uio_info *uio_info)
{
	uint32_t status = 0u;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	status = hwlock_uio_read_reg(uio_info, PT_STATUS0_OFFSET);
	status &= BIT(REG_BIT_0);
	if (status == 0u) {
		hwlock_stl_err("no error source found\n");
		return HWLOCK_STL_ERR;
	}

	/* clear module status register, write 1 to clear*/
	hwlock_uio_write_reg(uio_info, PT_STATUS0_OFFSET, BIT(REG_BIT_0));

	status = hwlock_uio_read_reg(uio_info, PT_STATUS0_OFFSET);
	status &= BIT(REG_BIT_0);
	if (status != 0u) {
		hwlock_stl_err("clear error failed\n");
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}

static int32_t parity_uio_inject(struct hwlock_uio_info *uio_info)
{
	uint32_t fusa_ctrl_value;
	uint32_t inject_value;
	uint32_t status = 0u;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	status = hwlock_uio_read_reg(uio_info, PT_STATUS0_OFFSET);
	status &= BIT(REG_BIT_0);
	if (status != 0u) {
		hwlock_stl_err("parity status error, please clear status\n");
		return HWLOCK_STL_ERR;
	}

	/* reset module key register, write 0 to reset*/
	hwlock_uio_write_reg(uio_info, PT_KEY_RESET_OFFSET, 0);
	inject_value = even_parity(PARITY_GET_KEY_OFFSET);
	/* inject insatnce fusa ctrl register */
	fusa_ctrl_value = BIT(REG_BIT_0) | BIT(REG_BIT_1) | (inject_value << REG_BIT_8);
	hwlock_uio_write_reg(uio_info, PT_FUSA_CTRL_OFFSET, fusa_ctrl_value);
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	(void)hwlock_uio_read_reg(uio_info, PT_GETKEY0_OFFSET);

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
#ifdef HWLOCK_STL_DEBUG
static int32_t parity_uio_handle(struct hwlock_uio_info *uio_info)
{
	uint32_t status = 0u;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, uio_info->module_id);
	status = hwlock_uio_read_reg(uio_info, PT_STATUS0_OFFSET);
	status &= BIT(REG_BIT_0);
	if (status == 0u) {
		hwlock_stl_err("no error source found\n");
		return HWLOCK_STL_ERR;
	}

	/* disable module fusa register, write 0 to disable*/
	hwlock_uio_write_reg(uio_info, PT_FUSA_CTRL_OFFSET, 0);

	/* clear module status register, write 1 to clear*/
	hwlock_uio_write_reg(uio_info, PT_STATUS0_OFFSET, BIT(REG_BIT_0));

	/* reset module key register, write 0 to reset*/
	hwlock_uio_write_reg(uio_info, PT_KEY_RESET_OFFSET, 0);

	/*enable module fusa register, write 1 to enable*/
	hwlock_uio_write_reg(uio_info, PT_FUSA_CTRL_OFFSET, BIT(REG_BIT_0));

	status = hwlock_uio_read_reg(uio_info, PT_STATUS0_OFFSET);
	status &= BIT(REG_BIT_0);
	if (status != 0u) {
		hwlock_stl_err("clear error failed\n");
		return HWLOCK_STL_ERR;
	}

	hwlock_stl_dbg("run [%s][%d] success\n", __func__, uio_info->module_id);

	return 0;
}
#endif /*HWLOCK_STL_DEBUG*/
#ifdef __QNX__
static int32_t hwlock_uio_init(struct hwlock_uio_info *uio_info, struct user_stl_func *stl_info)
#else
static int32_t hwlock_uio_init(struct hwlock_uio_info *uio_info)
#endif
{
	int32_t ret = 0;

#ifdef HWLOCK_LOCKSTEP_EN
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
	ret = lockstep_uio_init(uio_info);
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		hwlock_stl_err("lockstep_uio_init failed: %d\n", ret);
		return ret;
	}
#endif /*HWLOCK_LOCKSTEP_EN*/

#ifdef HWLOCK_PARITY_EN
#ifdef __QNX__
	ret = parity_uio_init(uio_info, stl_info);
#else
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	ret = parity_uio_init(uio_info);
#endif
	if (ret < 0) {
		hwlock_stl_err("lockstep_uio_init failed: %d\n", ret);
		return ret;
	}
#endif /*HWLOCK_PARITY_EN*/

	return ret;
}

static int32_t hwlock_uio_deinit(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;

#ifdef HWLOCK_LOCKSTEP_EN
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
	ret = lockstep_uio_deinit(uio_info);
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		hwlock_stl_err("lockstep_uio_deinit failed: %d\n", ret);
		return ret;
	}
#endif /*HWLOCK_LOCKSTEP_EN*/

#ifdef HWLOCK_PARITY_EN
	ret = parity_uio_deinit(uio_info);
	if (ret < 0) {
		hwlock_stl_err("parity_uio_deinit failed: %d\n", ret);
		return ret;
	}
#endif /*HWLOCK_PARITY_EN*/

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t hwlock_uio_selfcheck(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;
	struct timespec timeout;

#ifdef HWLOCK_LOCKSTEP_EN
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
	ret = lockstep_uio_selfcheck(uio_info);
	(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		hwlock_stl_err("lockstep_uio_selfcheck failed: %d\n", ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &timeout);
	timeout.tv_sec += (time_t)SELFCHECK_TIMEOUT;
	ret = sem_timedwait(&uio_info->selfcheck_sem, &timeout);
	if (ret != 0) {
		hwlock_stl_err("lockstep_uio_selfcheck wait sem failed: %d\n", ret);
		return HWLOCK_STL_ERR;
	}
#endif /*HWLOCK_LOCKSTEP_EN*/

#ifdef HWLOCK_PARITY_EN
	hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_INIT_VALUE);
	ret = parity_uio_selfcheck(uio_info);
	hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_DEINIT_VALUE);
	if (ret < 0) {
		hwlock_stl_err("parity_uio_selfcheck failed: %d\n", ret);
		return ret;
	}

	clock_gettime(CLOCK_REALTIME, &timeout);
	timeout.tv_sec += (time_t)SELFCHECK_TIMEOUT;
	ret = sem_timedwait(&uio_info->selfcheck_sem, &timeout);
	if (ret != 0) {
		hwlock_stl_err("parity_uio_selfcheck wait sem failed: %d\n", ret);
		return HWLOCK_STL_ERR;
	}
#endif /*HWLOCK_PARITY_EN*/

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hwlock_uio_clear(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;

	hwlock_stl_dbg("run [%s][mod_id %d][err_code %d]\n",
			__func__, uio_info->module_id, uio_info->err_code);
	if (uio_info->err_code == ERRCODE_HWLOCK0_LOCKSTEP
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	    || uio_info->err_code == ERRCODE_HWLOCK1_LOCKSTEP
#endif
	) {
#ifdef HWLOCK_LOCKSTEP_EN
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
		ret = lockstep_uio_clear(uio_info);
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			hwlock_stl_err("lockstep_uio_clear failed: %d\n", ret);
			return ret;
		}
#endif /*HWLOCK_LOCKSTEP_EN*/
	} else if (uio_info->err_code == ERRCODE_HWLOCK0_PARITY
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		   || uio_info->err_code == ERRCODE_HWLOCK1_PARITY
#endif
	) {
#ifdef HWLOCK_PARITY_EN
		hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_INIT_VALUE);
		ret = parity_uio_clear(uio_info);
		hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			hwlock_stl_err("parity_uio_clear failed: %d\n", ret);
			return ret;
		}
#endif /*HWLOCK_PARITY_EN*/
	} else {
		hwlock_stl_err("[mod_id %d][err_code %d] is invalid\n",
				uio_info->module_id, uio_info->err_code);
		return HWLOCK_STL_ERR;
	}

	sem_post(&uio_info->selfcheck_sem);
	hwlock_stl_dbg("run [%s][mod_id %d][err_code %d] success\n",
			__func__, uio_info->module_id, uio_info->err_code);

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t hwlock_uio_inject(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;

	if (uio_info->err_code == ERRCODE_HWLOCK0_LOCKSTEP
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	    || uio_info->err_code == ERRCODE_HWLOCK1_LOCKSTEP
#endif
	) {
#ifdef HWLOCK_LOCKSTEP_EN
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
		ret = lockstep_uio_inject(uio_info);
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			hwlock_stl_err("lockstep_uio_inject failed: %d\n", ret);
			return ret;
		}
#endif /*HWLOCK_LOCKSTEP_EN*/
	} else if (uio_info->err_code == ERRCODE_HWLOCK0_PARITY
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		   || uio_info->err_code == ERRCODE_HWLOCK1_PARITY
#endif
	) {
#ifdef HWLOCK_PARITY_EN
		hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_INIT_VALUE);
		ret = parity_uio_inject(uio_info);
		hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			hwlock_stl_err("parity_uio_inject failed: %d\n", ret);
			return ret;
		}
#endif /*HWLOCK_PARITY_EN*/
	} else {
		hwlock_stl_err("[mod_id %d][err_code %d] is invalid\n",
				uio_info->module_id, uio_info->err_code);
		return HWLOCK_STL_ERR;
	}

	return ret;
}
#ifdef HWLOCK_STL_DEBUG
static int32_t hwlock_uio_handle(struct hwlock_uio_info *uio_info)
{
	int32_t ret = 0;

	hwlock_stl_dbg("run [%s][mod_id %d][err_code %d]\n",
			__func__, uio_info->module_id, uio_info->err_code);
	if (uio_info->err_code == ERRCODE_HWLOCK0_LOCKSTEP
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	    || uio_info->err_code == ERRCODE_HWLOCK1_LOCKSTEP
#endif
	) {
#ifdef HWLOCK_LOCKSTEP_EN
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_INIT_VALUE);
		ret = lockstep_uio_handle(uio_info);
		(void)hb_regmap_write(uio_info->module_id, LSP_PASSWORD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			hwlock_stl_err("lockstep_uio_init failed: %d\n", ret);
			return ret;
		}
#endif /*HWLOCK_LOCKSTEP_EN*/
	} else if (uio_info->err_code == ERRCODE_HWLOCK0_PARITY
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		   || uio_info->err_code == ERRCODE_HWLOCK1_PARITY
#endif
	) {
#ifdef HWLOCK_PARITY_EN
		hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_INIT_VALUE);
		ret = parity_uio_handle(uio_info);
		hwlock_uio_write_reg(uio_info, PT_FUSA_PSWD_OFFSET, PASSWORD_DEINIT_VALUE);
		if (ret < 0) {
			hwlock_stl_err("lockstep_uio_init failed: %d\n", ret);
			return ret;
		}
#endif /*HWLOCK_PARITY_EN*/
	} else {
		hwlock_stl_err("[mod_id %d][err_code %d] is invalid\n",
				uio_info->module_id, uio_info->err_code);
		return HWLOCK_STL_ERR;

	}

	hwlock_stl_dbg("run [%s][mod_id %d][err_code %d] success\n",
			__func__, uio_info->module_id, uio_info->err_code);

	return ret;
}
#endif /*HWLOCK_STL_DEBUG*/
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hwspinlock_stl_init(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct hwlock_uio_info *uio_info;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	switch(stl_info->module_id){
	case (uint16_t)MODULE_HWLOCK0:
		uio_info = &hwlock0_info;
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case (uint16_t)MODULE_HWLOCK1:
		uio_info = &hwlock1_info;
		break;
#endif
	default:
		hwlock_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return HWLOCK_STL_ERR;
	}

	sem_init(&uio_info->selfcheck_sem, 0, 0);
#ifdef __QNX__
	ret = hwlock_uio_init(uio_info, stl_info);
#else
	ret = hwlock_uio_init(uio_info);
#endif
	if (ret == 0) {
		hwlock_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		sem_destroy(&uio_info->selfcheck_sem);
		hwlock_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hwspinlock_stl_deinit(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct hwlock_uio_info *uio_info;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	switch(stl_info->module_id){
	case (uint16_t)MODULE_HWLOCK0:
		uio_info = &hwlock0_info;
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case (uint16_t)MODULE_HWLOCK1:
		uio_info = &hwlock1_info;
		break;
#endif
	default:
		hwlock_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return HWLOCK_STL_ERR;
	}

	ret = hwlock_uio_deinit(uio_info);
	sem_destroy(&uio_info->selfcheck_sem);
	if (ret == 0) {
		hwlock_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		hwlock_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hwspinlock_stl_selfcheck(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct hwlock_uio_info *uio_info;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	switch(stl_info->module_id){
	case (uint16_t)MODULE_HWLOCK0:
		uio_info = &hwlock0_info;
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case (uint16_t)MODULE_HWLOCK1:
		uio_info = &hwlock1_info;
		break;
#endif
	default:
		hwlock_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return HWLOCK_STL_ERR;
	}

	ret = hwlock_uio_selfcheck(uio_info);
	if (ret == 0) {
		hwlock_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		hwlock_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hwspinlock_stl_clear(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct hwlock_uio_info *uio_info;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	if (stl_info->fchm_info.fchm_id != (uint16_t)HWLOCK_FCHM_ID) {
		hwlock_stl_err("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return HWLOCK_STL_ERR;
	}
	switch(stl_info->module_id){
	case (uint16_t)MODULE_HWLOCK0:
		uio_info = &hwlock0_info;
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case (uint16_t)MODULE_HWLOCK1:
		uio_info = &hwlock1_info;
		break;
#endif
	default:
		hwlock_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return HWLOCK_STL_ERR;
	}

	uio_info->err_code = stl_info->fchm_info.fchm_err_code;
	ret = hwlock_uio_clear(uio_info);
	if (ret == 0) {
		hwlock_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		hwlock_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hwspinlock_stl_inject(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct hwlock_uio_info *uio_info;

	hwlock_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	if (stl_info->fchm_info.fchm_id != (uint16_t)HWLOCK_FCHM_ID) {
		hwlock_stl_err("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return HWLOCK_STL_ERR;
	}
	switch(stl_info->module_id){
	case (uint16_t)MODULE_HWLOCK0:
		uio_info = &hwlock0_info;
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case (uint16_t)MODULE_HWLOCK1:
		uio_info = &hwlock1_info;
		break;
#endif
	default:
		hwlock_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return HWLOCK_STL_ERR;
	}

	uio_info->err_code = stl_info->fchm_info.fchm_err_code;
	ret = hwlock_uio_inject(uio_info);
	if (ret == 0) {
		hwlock_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		hwlock_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hwspinlock_stl_handle(struct user_stl_func *stl_info)
{
	int32_t ret = 0;
	struct hwlock_uio_info *uio_info;

#ifdef HWLOCK_STL_DEBUG
	hwlock_stl_dbg("run [%s][%d]\n", __func__, stl_info->module_id);
	switch(stl_info->module_id){
	case (uint16_t)MODULE_HWLOCK0:
		uio_info = &hwlock0_info;
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case (uint16_t)MODULE_HWLOCK1:
		uio_info = &hwlock1_info;
		break;
#endif
	default:
		hwlock_stl_err("unknown module_id [%d]\n", stl_info->module_id);
		return HWLOCK_STL_ERR;
	}

	uio_info->err_code = stl_info->fchm_info.fchm_err_code;
	ret = hwlock_uio_handle(uio_info);
	if (ret == 0) {
		hwlock_stl_dbg("run [%s][%d] success\n", __func__, stl_info->module_id);
	} else {
		hwlock_stl_err("run [%s][%d] failed\n", __func__, stl_info->module_id);
	}
#endif /*HWLOCK_STL_DEBUG*/
	(void)uio_info;

	return ret;
}
