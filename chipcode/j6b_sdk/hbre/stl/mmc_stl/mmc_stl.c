//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
 *

 */
/**
 * @file mmc-stl.c
 *
 * @NO{S03E01C03}
 * @ASIL{B}
 */

#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <errno.h>
#include <log.h>
#include <sys/time.h>
#ifdef __linux__
#include <sys/shm.h>
#endif

#include "logging.h"
#include "mmc_stl.h"

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define MMC_STL_INFO(fmt, ...)                             \
	do {                                                   \
		pr_info(L_INFO "" pr_fmt(fmt), ##__VA_ARGS__);     \
	} while (0);

struct mmc_uio_info {
	const char node_uio_dev[128];
	const char node_uio_size[128];
	void *access_addr;
	int access_size;
};

static struct mmc_uio_info mmc0_info = {
//	.node_uio_dev = "/dev/hbuio/uio_mmc0/dev_uio",
//	.node_uio_size = "/dev/hbuio/uio_mmc0/class/maps/map0/size",
	.node_uio_dev = "/dev/uio0",
	.node_uio_size = "/sys/class/uio/uio0/maps/map0/size",
};

/* bit ops */
#define BIT(nr)			((unsigned int)1 << (nr))
#define GENMASK(h, l) \
    (((~0UL) << (l)) & (~0UL >> ((sizeof(unsigned long) * 8) - 1 - (h))))

#define MODULE_SDHC0 ModuleId_Emmc0
/** MMC STL INFO **/
#define ASF00_INT_STATUS                0x100
#define ASF01_INT_RAW_STATUS            0x104
#define ASF02_INT_MASK                  0x108
#define ASF03_INT_TEST                  0x10c
#define ASF04_FATAL_NONFATAL_SELECT     0x110

#define ASF_SRAM_CORR_ERR           BIT(0)
#define ASF_SRAM_UNCORR_ERR         BIT(1)
#define ASF_DAP_ERR                 BIT(2)
#define ASF_CSR_ERR                 BIT(3)
#define ASF_TRANS_TO_ERR            BIT(4)
#define ASF_PROTOCOL_ERR            BIT(5)
#define ASF_INTEGRITY_ERR           BIT(6)
#define ASF_ALL_ERR	(ASF_SRAM_CORR_ERR \
					| ASF_SRAM_UNCORR_ERR \
					| ASF_DAP_ERR \
					| ASF_CSR_ERR \
					| ASF_TRANS_TO_ERR \
					| ASF_PROTOCOL_ERR \
					| ASF_INTEGRITY_ERR)

/* ASF transaction monitor */
#define ASF_TRANS_MONITOR_CTRL            0x130
#define   MONITOR_ENABLE                  BIT(31)
#define   MONITOR_TIMER                   GENMASK(15, 0)

#define ASF_TRANS_MONITOR_MASK            0x134
#define ASF_TRANS_MONITOR_STATUS          0x138
#define   TIMEOUT_PHY_REG_REQUEST                  BIT(0)
#define   TIMEOUT_TUNE_REQUEST                     BIT(1)
#define   TIMEOUT_SOFT_RESET_REQUEST               BIT(2)
#define   TIMEOUT_CMD_INHIBIT_DAT                  BIT(3)
#define   TIMEOUT_CMD_INHIBIT_CMD                  BIT(4)
#define   TIMEOUT_AXI_MASTER_AR_REQUEST            BIT(5)
#define   TIMEOUT_AXI_MASTER_B_REQUEST             BIT(6)
#define   TIMEOUT_AXI_MASTER_W_REQUEST             BIT(7)
#define   TIMEOUT_AXI_MASTER_AW_REQUEST            BIT(8)
#define   TIMEOUT_APB_SLAVE_REQUEST                BIT(9)
#define   TIMEOUT_AXI_SLAVE_R_REQUEST              BIT(10)
#define   TIMEOUT_AXI_SLAVE_AR_REQUEST             BIT(11)
#define   TIMEOUT_AXI_SLAVE_B_REQUEST              BIT(12)
#define   TIMEOUT_AXI_SLAVE_W_REQUEST              BIT(13)
#define   TIMEOUT_AXI_SLAVE_AW_REQUEST             BIT(14)
#define TRANSACTION_ALL_ERR	(TIMEOUT_PHY_REG_REQUEST \
					| TIMEOUT_TUNE_REQUEST \
					| TIMEOUT_SOFT_RESET_REQUEST \
					| TIMEOUT_CMD_INHIBIT_DAT \
					| TIMEOUT_CMD_INHIBIT_CMD \
					| TIMEOUT_AXI_MASTER_AR_REQUEST \
					| TIMEOUT_AXI_MASTER_B_REQUEST \
					| TIMEOUT_AXI_MASTER_W_REQUEST \
					| TIMEOUT_AXI_MASTER_AW_REQUEST \
					| TIMEOUT_APB_SLAVE_REQUEST \
					| TIMEOUT_AXI_SLAVE_R_REQUEST \
					| TIMEOUT_AXI_SLAVE_AR_REQUEST \
					| TIMEOUT_AXI_SLAVE_B_REQUEST \
					| TIMEOUT_AXI_SLAVE_W_REQUEST \
					| TIMEOUT_AXI_SLAVE_AW_REQUEST)

/* mmc fusa event */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define MMC_FCHM_ID 18
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define MMC_FCHM_ID 9
#else
#define MMC_FCHM_ID 6
#endif

#define MMC_EVENT_COUNT 7
#define MMC_TRANSACTION_ERR_COUNT 15

/* l2 fchm err code */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	#define ERR_CODE_ASF_TRANS_TO_ERR          20
	#define ERR_CODE_ASF_SRAM_UNCORR_ERR       21
	#define ERR_CODE_ASF_SRAM_CORR_ERR         22
	#define ERR_CODE_ASF_PROTOCOL_ERR          23
	#define ERR_CODE_ASF_INTEGRITY_ERR         24
	#define ERR_CODE_ASF_DAP_ERR               25
	#define ERR_CODE_ASF_CSR_ERR               26
	#define ERR_CODE_ASF_NON_FATAL_ERR         27
	#define ERR_CODE_ASF_FATAL_ERR             28
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	#define ERR_CODE_ASF_NON_FATAL_ERR         25
	#define ERR_CODE_ASF_FATAL_ERR             26
#else
	#define ERR_CODE_ASF_TRANS_TO_ERR          3
	#define ERR_CODE_ASF_SRAM_UNCORR_ERR       4
	#define ERR_CODE_ASF_SRAM_CORR_ERR         5
	#define ERR_CODE_ASF_PROTOCOL_ERR          6
	#define ERR_CODE_ASF_INTEGRITY_ERR         7
	#define ERR_CODE_ASF_DAP_ERR               8
	#define ERR_CODE_ASF_CSR_ERR               9
	#define ERR_CODE_ASF_NON_FATAL_ERR         10
	#define ERR_CODE_ASF_FATAL_ERR             11
#endif

/* fchm source id */
#define SOURCEID_SRAM_CORR_ERR           0
#define SOURCEID_TRANS_TO_ERR            1
#define SOURCEID_PROTOCOL_ERR            2
#define SOURCEID_SRAM_UNCORR_ERR         3
#define SOURCEID_DAP_ERR                 4
#define SOURCEID_CSR_ERR                 5
#define SOURCEID_INTEGRITY_ERR           6

#define SOURCEID_NONFATAL_START          0
#define SOURCEID_NONFATAL_END            2
#define SOURCEID_FATAL_START             3
#define SOURCEID_FATAL_END               6

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct fusa_event {
	uint32_t event_raw;
	uint16_t err_code;
	uint16_t source_id;
	uint16_t event_id;
	const char event_name[64];
};

static struct fusa_event mmc_event[MMC_EVENT_COUNT] = {
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	{ASF_SRAM_CORR_ERR, ERR_CODE_ASF_NON_FATAL_ERR, SOURCEID_SRAM_CORR_ERR, EventId_Ecc1BitErr, "SRAM Correctable ERR"},
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	{ASF_TRANS_TO_ERR, ERR_CODE_ASF_NON_FATAL_ERR, SOURCEID_TRANS_TO_ERR, EventId_TimeoutErr, "Transaction timeout ERR"},
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	{ASF_PROTOCOL_ERR, ERR_CODE_ASF_NON_FATAL_ERR, SOURCEID_PROTOCOL_ERR, EventId_ProtocolErr, "SD/eMMC Protocol Check ERR"},
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	{ASF_SRAM_UNCORR_ERR, ERR_CODE_ASF_FATAL_ERR, SOURCEID_SRAM_UNCORR_ERR, EventId_Ecc2BitErr, "SRAM Uncorrectable ERR"},
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	{ASF_DAP_ERR, ERR_CODE_ASF_FATAL_ERR, SOURCEID_DAP_ERR, EventId_ParityErr, "Data and address path ERR"},
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	{ASF_CSR_ERR, ERR_CODE_ASF_FATAL_ERR, SOURCEID_CSR_ERR, EventId_ParityErr, "Config Status Register ERR"},
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	{ASF_INTEGRITY_ERR, ERR_CODE_ASF_FATAL_ERR,SOURCEID_INTEGRITY_ERR, EventId_LockstepErr, "IP Integrity Check ERR"},
};

struct transaction_timeout_event {
	const char event_name[64];
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_9_2_violation:SUPPRESS], ## violation reason SYSSW_V_9.2_01
static struct transaction_timeout_event timeout_event[MMC_TRANSACTION_ERR_COUNT] = {
	{"PHY Register Request Timeout"},
	{"Tune Request Timeout"},
	{"Software Reset Request Timeout"},
	{"Command Inhibit DAT Timeout"},
	{"Command Inhibit CMD Timeout"},
	{"AXI Master AR Channel Request Timeout"},
	{"AXI Master B Channel Request Timeout"},
	{"AXI Master W Channel Request Timeout"},
	{"AXI Master AW Channel Request Timeout"},
	{"APB Slave Request Timeout"},
	{"AXI Slave R Channel Request Timeout"},
	{"AXI Slave AR Channel Request Timeout"},
	{"AXI Slave B Channel Request Timeout"},
	{"AXI Slave W Channel Request Timeout"},
	{"AXI Slave AW Channel Request Timeout"},
};

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc stl read a register
 *
 * @param[in] uio_info: the mmc uio info
 * @param[in] reg: the register would be read
 *
 * @return the register value
 *
 * @callgraph
 * @callergraph
 * @design
 */
static unsigned int mmc_uio_read_reg(struct mmc_uio_info *uio_info, unsigned int reg)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return (*(volatile unsigned int *)(uio_info->access_addr + reg));
}

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc stl write a register
 *
 * @param[in] uio_info: the mmc uio info
 * @param[in] reg: the register would be written
 * @param[in] val: the value would be written to register
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void mmc_uio_write_reg(struct mmc_uio_info *uio_info, unsigned int reg, unsigned int val)
{
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	*(volatile unsigned int *)(uio_info->access_addr + reg) = val;
}

static void mmc_uio_stl_transaction_err_mask(struct mmc_uio_info *uio_info, unsigned int mask, int flag)
{
	uint32_t tmp, mask_t;
	mask_t = mask & TRANSACTION_ALL_ERR;
	tmp = mmc_uio_read_reg(uio_info, ASF_TRANS_MONITOR_MASK);
	if (flag == 0) {
		tmp &= (0xffffffff & ~mask_t);	//open the relevant sources
	} else {
		tmp |= mask_t;	//mask the relevant sources
	}

	mmc_uio_write_reg(uio_info, ASF_TRANS_MONITOR_MASK, tmp);
}

static int32_t mmc_uio_stl_transcation_monitor_init(struct mmc_uio_info *uio_info)
{
	uint32_t timeout = 0xfff;
	uint32_t mask = TIMEOUT_AXI_MASTER_AW_REQUEST | TIMEOUT_CMD_INHIBIT_DAT;

	/* mask master AW channel due to the noc timeout monitor */
	(void)mmc_uio_stl_transaction_err_mask(uio_info, TRANSACTION_ALL_ERR & (~mask), 0);
	/* config the monitor timer timeout vaule, just set it to max, and enable it */
	mmc_uio_write_reg(uio_info, ASF_TRANS_MONITOR_CTRL, timeout | MONITOR_ENABLE);

	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int32_t mmc_uio_transaction_monitor_clear_err(struct mmc_uio_info *uio_info, uint32_t index)
{
	uint32_t err_mask;

	err_mask = mmc_uio_read_reg(uio_info, ASF_TRANS_MONITOR_STATUS);
	//clear the err
	mmc_uio_write_reg(uio_info, ASF_TRANS_MONITOR_STATUS, err_mask | BIT(index));
	//check clear result
	err_mask = mmc_uio_read_reg(uio_info, ASF_TRANS_MONITOR_STATUS);
	if (err_mask & BIT(index))
		return -1;	//clear failed
	else
		return 0;	// clear success
}

static int32_t mmc_uio_stl_parse_transaction_err(struct mmc_uio_info *uio_info)
{
	uint32_t i,err_status;
	int32_t ret = 0;

	err_status = mmc_uio_read_reg(uio_info, ASF_TRANS_MONITOR_STATUS);
	err_status &= TRANSACTION_ALL_ERR;
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!err_status)
		return 0;
	for (i = 0u; i < (unsigned int)MMC_TRANSACTION_ERR_COUNT; i++) {
		if (err_status & BIT(i)) {
			MMC_STL_INFO("transaction timeout status=%d, fetch %s\n", err_status, timeout_event[i].event_name);
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			ret = ret | mmc_uio_transaction_monitor_clear_err(uio_info, i);
			/* mask err when clear failed */
			if (ret != 0)
				mmc_uio_stl_transaction_err_mask(uio_info, BIT(i), 1);
		}
	}

	return 0;
}

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc stl config the error mask.
 *
 * @param[in] uio_info: the mmc uio info
 * @param[in] mask: the error source
 * @param[in] flag: 0 --- open the error check;1 --- mask the error check
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void mmc_uio_stl_config_err_mask(struct mmc_uio_info *uio_info, unsigned int mask, int flag)
{
/*
 * ASFRS02 --asf_int_mask
 * after startup, all bit would be masked (set)
 * open them all by clearing them
 */
	unsigned int tmp, mask_t;
	mask_t = mask & ASF_ALL_ERR;
	tmp = mmc_uio_read_reg(uio_info, ASF02_INT_MASK);
	if (flag == 0) {
		tmp &= (0xffffffff & ~mask_t);	//open the relevant sources
	} else {
		tmp |= mask_t;	//mask the relevant sources
	}

	mmc_uio_write_reg(uio_info, ASF02_INT_MASK, tmp);
}

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc stl config the error level
 *
 * @param[in] uio_info: the mmc uio info
 * @param[in] mask: the error source
 * @param[in] flag: 0 --- set the error as non-fatal;1 --- set the error as fatal
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void mmc_uio_stl_config_err_level(struct mmc_uio_info *uio_info, unsigned int mask, int flag)
{
/*
 * ASFRS04 --asf_fatal_nonfatal_select
 * @mask : relevant asf_int bits
 * @flag : 1--- set as fatal err; 0--- set as non-fatal err
 */
	unsigned int tmp, mask_t;
	mask_t = mask & ASF_ALL_ERR;
	tmp = mmc_uio_read_reg(uio_info, ASF04_FATAL_NONFATAL_SELECT);
	if (flag == 0) {
		tmp &= (0xffffffff & ~mask_t); //set the mask bits as non-fatal
	} else {
		tmp |= mask_t;	//   set the mask bits as fatal err
	}

	mmc_uio_write_reg(uio_info, ASF04_FATAL_NONFATAL_SELECT, tmp);
}

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc stl trigger a fault injection
 *
 * @param[in] uio_info: the mmc uio info
 * @param[in] mask: the error source
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mmc_uio_stl_trigger_err(struct mmc_uio_info *uio_info, uint32_t source_id)
{
	int32_t i = 0;
	uint32_t mask;

	for (i = 0; i < MMC_EVENT_COUNT; i++) {
		if (source_id == mmc_event[i].source_id)
			break;
	}
	/* no event found */
	if (i >= MMC_EVENT_COUNT)
		return -1;

	MMC_STL_INFO("try to inject err:%s\n", mmc_event[i].event_name);
	mask = mmc_event[i].event_raw;
	mmc_uio_stl_config_err_mask(uio_info, mask, 0);
	mmc_uio_write_reg(uio_info, ASF03_INT_TEST, mask);

	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static int32_t mmc_uio_stl_clear_err(struct mmc_uio_info *uio_info, uint32_t event_raw)
{
	uint32_t err_mask;

	//clear the err
	mmc_uio_write_reg(uio_info, ASF01_INT_RAW_STATUS, event_raw);
	//in sdemmc case maybe need clear twice
	mmc_uio_write_reg(uio_info, ASF01_INT_RAW_STATUS, event_raw);
	//check clear result
	err_mask = mmc_uio_read_reg(uio_info, ASF01_INT_RAW_STATUS);
	if (err_mask & event_raw)
		return -1;	//clear failed
	else
		return 0;	// clear success
}

static void mmc_uio_stl_clear_all_err(struct mmc_uio_info *uio_info)
{
	/* clear all transaction monitor err */
	mmc_uio_write_reg(uio_info, ASF_TRANS_MONITOR_STATUS, TRANSACTION_ALL_ERR);
	mmc_uio_stl_clear_err(uio_info, ASF_ALL_ERR);

}

static int32_t mmc_uio_stl_send_msg(struct user_stl_func *stl_info, uint16_t event_id, int event_status, int32_t report)
{
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct fchm_err fchm_info;

//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!report)
		return 0;

	fchm_info.fchm_id = stl_info->fchm_info.fchm_id;
	fchm_info.fchm_err_code = stl_info->fchm_info.fchm_err_code;
	fchm_info.fchm_fault_sequence = stl_info->fchm_info.fchm_fault_sequence;
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	(void)hb_send_hardware_event(stl_info->module_id, event_id, NCF_LEVEL, event_status, &fchm_info);

	return 0;
}

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc stl check and clear the error source
 *
 * @param[in] uio_info: the mmc uio info
 * @param[in] report: report the error to diagnose
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t mmc_uio_stl_parse_err(struct user_stl_func *stl_info, struct mmc_uio_info *uio_info, int report)
{
	int32_t ret = 0;
	int32_t i;
	uint32_t status;

	MMC_STL_INFO("get err,try to parse it...\n");

	status = mmc_uio_read_reg(uio_info, ASF01_INT_RAW_STATUS);
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((status & ASF_ALL_ERR) == 0) {
		MMC_STL_INFO("no err source found\n");
		return -1;
	}
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->fchm_info.fchm_err_code == ERR_CODE_ASF_NON_FATAL_ERR) {
		for (i = SOURCEID_NONFATAL_START; i <= SOURCEID_NONFATAL_END; i++) {
			if (status & mmc_event[i].event_raw)
				break;
			if (i == SOURCEID_NONFATAL_END) {
				MMC_STL_INFO("no non fatal err source found\n");
				return -1;
			}
		}
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	} else if (stl_info->fchm_info.fchm_err_code == ERR_CODE_ASF_FATAL_ERR) {
		for (i = SOURCEID_FATAL_START; i <= SOURCEID_FATAL_END; i++) {
			if(status & mmc_event[i].event_raw)
				break;
			if (i == SOURCEID_FATAL_END) {
				MMC_STL_INFO("no fatal err source found\n");
				return -1;
			}
		}
	} else {
		MMC_STL_INFO("not a invalid err code\n");
		return -1;
	}

	if (i >= MMC_EVENT_COUNT) {
		MMC_STL_INFO("not a MMC fault event\n");
		return -1;
	}
	/* first parse transaction err */
	mmc_uio_stl_parse_transaction_err(uio_info);
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	MMC_STL_INFO("asf status=%d, fetch %s\n", status, mmc_event[i].event_name);
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	(void)mmc_uio_stl_send_msg(stl_info, mmc_event[i].event_id, EventStaFail, report);
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = mmc_uio_stl_clear_err(uio_info, mmc_event[i].event_raw);
	if (ret == 0)
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		mmc_uio_stl_send_msg(stl_info, mmc_event[i].event_id, EventStaSuccess, report);

	return ret;
}

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc uio stl init
 *
 * @param[in] uio_info: the mmc uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int mmc_uio_stl_init(struct mmc_uio_info *uio_info)
{
	/* first clear all asf err */
	(void)mmc_uio_stl_clear_all_err(uio_info);
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	/* in mmc that the fatal/non-fatal case is connected to other err source which can be configured.
	 * however, due to j6x that all err source could report err interrupt,so we mask other raw err.
	 * otherwise, it may cause two or more err report in one case */
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_TRANS_TO_ERR, TURN_OFF_DETECTION);
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_SRAM_UNCORR_ERR, TURN_OFF_DETECTION);
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_SRAM_CORR_ERR, TURN_OFF_DETECTION);
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_PROTOCOL_ERR, TURN_OFF_DETECTION);
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_INTEGRITY_ERR, TURN_OFF_DETECTION);
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_DAP_ERR, TURN_OFF_DETECTION);
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_CSR_ERR, TURN_OFF_DETECTION);
#endif

	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_NON_FATAL_ERR, TURN_ON_DETECTION);
	(void)hb_set_fchm_error_switch(MMC_FCHM_ID, ERR_CODE_ASF_FATAL_ERR, TURN_ON_DETECTION);

	(void)mmc_uio_stl_transcation_monitor_init(uio_info);

	mmc_uio_stl_config_err_level(uio_info, ASF_SRAM_CORR_ERR | ASF_PROTOCOL_ERR | ASF_TRANS_TO_ERR, 0);
	mmc_uio_stl_config_err_mask(uio_info, ASF_ALL_ERR, 0);
	MMC_STL_INFO("mmc uio stl driver init succeed\n");

	return 0;
}

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc uio stl deinit
 *
 * @param[in] uio_info: the mmc uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int mmc_uio_stl_deinit(struct mmc_uio_info *uio_info)
{
	/* 1. mask all err report */
	mmc_uio_stl_config_err_mask(uio_info, ASF_ALL_ERR, 1);
	MMC_STL_INFO("mmc uio stl driver deinit succeed\n");

	return 0;
}

#ifdef __linux__
/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc uio init
 *
 * @param[in] uio_info: the mmc uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t mmc_uio_init(struct mmc_uio_info *uio_info)
{
	int ret = 0;
	int uio_fd, size_fd;
	char uio_size_buf[32];
	int uio_size = 0;
	void *access_addr = NULL;
	int count_r = 0;

//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	hb_stl_uio_unlock(ModuleId_Emmc0);
	uio_fd = open(uio_info->node_uio_dev, O_RDWR);
	size_fd = open(uio_info->node_uio_size, O_RDONLY);

	if (uio_fd < 0 || size_fd < 0) {
		MMC_STL_INFO("UIO fd open failed, uio_fd:%d, size_fd:%d\n", uio_fd, size_fd);
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	count_r = read(size_fd, uio_size_buf, sizeof(uio_size_buf));
	(void) count_r;
//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	uio_size = (int)strtol(uio_size_buf, NULL, 0);

//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	access_addr = mmap(0, uio_size, PROT_READ | PROT_WRITE, MAP_SHARED, uio_fd, 0);
//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (access_addr == MAP_FAILED) {
		MMC_STL_INFO("UIO mmap failed\n");
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	uio_info->access_addr = access_addr;
	uio_info->access_size = uio_size;
	MMC_STL_INFO("MMC UIO mmap device (lenth %#x) can be access over logical address %p\n", uio_size, access_addr);

	ret = mmc_uio_stl_init(uio_info);
	if (ret != 0)
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;

	close(uio_fd);
	close(size_fd);
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	hb_stl_uio_lock(ModuleId_Emmc0);
	return 0;
err_exit:
//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	if (access_addr != MAP_FAILED) {
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		ret = munmap(access_addr, uio_size);
		if (ret)
			MMC_STL_INFO("UIO resource unmap failed\n");
		access_addr = NULL;
	}
	if (uio_fd >= 0)
		close(uio_fd);
	if (size_fd >= 0)
		close(size_fd);

//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	hb_stl_uio_lock(ModuleId_Emmc0);
	return -EIO;
}
#else
static int32_t mmc_uio_init(struct mmc_uio_info *uio_info)
{
	int ret = 0;
	ret = mmc_uio_stl_init(uio_info);
    return ret;
}
#endif /* End of QNX */

/**
 * @NO{S03E01C03}
 * @ASIL{B}
 * @brief mmc uio deinit
 *
 * @param[in] uio_info: the mmc uio info
 *
 * @retval "= 0": success
 * @retval "< 0": Failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mmc_uio_deinit(struct mmc_uio_info *uio_info)
{

	if(mmc_uio_stl_deinit(uio_info))
		return -1;

//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	munmap(uio_info->access_addr, uio_info->access_size);
	uio_info->access_addr = NULL;

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mmc_stl_init(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct mmc_uio_info *uio_info;

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->module_id == MODULE_SDHC0) {
		uio_info = &mmc0_info;
#ifdef __QNX__
		uio_info->access_addr = stl_info->access_addr;
		uio_info->access_size = stl_info->access_size;
#endif
	} else {
		MMC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
	ret = mmc_uio_init(uio_info);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mmc_stl_handle(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct mmc_uio_info *uio_info;
	/** clear and check err **/

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->module_id == MODULE_SDHC0)
		uio_info = &mmc0_info;
	else {
		MMC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->fchm_info.fchm_id != MMC_FCHM_ID) {
		MMC_STL_INFO("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	ret = mmc_uio_stl_parse_err(stl_info, uio_info, 1);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mmc_stl_deinit(struct user_stl_func *stl_info)
{
	/* close fd, disable fusa */
	int32_t ret = -1;
	struct mmc_uio_info *uio_info;

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->module_id == MODULE_SDHC0)
		uio_info = &mmc0_info;
	else {
		MMC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
	ret = mmc_uio_deinit(uio_info);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mmc_stl_inject(struct user_stl_func *stl_info)
{
	/* trigger event */
	struct mmc_uio_info *uio_info;
	int32_t ret = 0;

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->module_id == MODULE_SDHC0)
		uio_info = &mmc0_info;
	else {
		MMC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->fchm_info.fchm_id != MMC_FCHM_ID) {
		MMC_STL_INFO("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	ret = mmc_uio_stl_trigger_err(uio_info, stl_info->source_id);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mmc_stl_selfcheck(struct user_stl_func *stl_info)
{
	int32_t i = 0;
	uint32_t mask;
	struct mmc_uio_info *uio_info;

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->module_id == MODULE_SDHC0)
		uio_info = &mmc0_info;
	else {
		MMC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
	for (i = 0; i < MMC_EVENT_COUNT; i++) {
		MMC_STL_INFO("[self check]try to inject err:%s\n", mmc_event[i].event_name);
		mask = mmc_event[i].event_raw;
		mmc_uio_stl_config_err_mask(uio_info, mask, 0);
		mmc_uio_write_reg(uio_info, ASF03_INT_TEST, mask);
		usleep(100000);
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t mmc_stl_clear(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct mmc_uio_info *uio_info;
	/** clear and check err **/

//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->module_id == MODULE_SDHC0)
		uio_info = &mmc0_info;
	else {
		MMC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (stl_info->fchm_info.fchm_id != MMC_FCHM_ID) {
		MMC_STL_INFO("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	ret = mmc_uio_stl_parse_err(stl_info, uio_info, 0);

	return ret;
}
