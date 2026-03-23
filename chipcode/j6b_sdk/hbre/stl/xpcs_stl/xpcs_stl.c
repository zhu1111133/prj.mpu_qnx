//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2022-2024, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

/**
 * @file xpcs_stl.c
 *
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @Requirement ID {SSR-S13E02C05-00033}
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

#include "logging.h"
#include "xpcs_stl.h"

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define XPCS_STL_INFO(fmt, ...)                             \
	do {                                                   \
		pr_info(L_INFO "" pr_fmt(fmt), ##__VA_ARGS__);     \
	} while (0);


#define MODULE_XPCS0						(ModuleId_Xpcs0)
#define MODULE_XPCS1						(ModuleId_Xpcs1)
#define MODULE_XPCS2						(ModuleId_Xpcs2)
#define MODULE_XPCS3						(ModuleId_Xpcs3)
#define MODULE_XPCS4						(ModuleId_Xpcs4)
#define MODULE_XPCS5						(ModuleId_Xpcs5)
#define MODULE_XPCS6						(ModuleId_Xpcs6)
#define MODULE_XPCS7						(ModuleId_Xpcs7)

#define XPCS_FCHM_ID 						(FchmId_Hsi)

#define BIT(nr)							((unsigned int)1 << (nr))

/* XPCS fusa is enable by default */

/* J6E l2 fchm err code */
#define ERR_CODE_XPCS0_UNCORRECTED_ERR		(111U) /* HSI XPCS2 */
#define ERR_CODE_XPCS1_UNCORRECTED_ERR		(112U) /* HSI XPCS3 */

#define MAX_REG_BIT 16U

struct xpcs_uio_info {
	const char node_uio_dev[128];
	const char node_uio_size[128];
	void *access_addr;
	int32_t access_size;
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
/* uio need check */
static struct xpcs_uio_info xpcs0_info = {
	// .node_uio_dev = "/dev/hbuio/uio_xpcs1/dev_uio",
	// .node_uio_size = "/dev/hbuio/uio_xpcs1/class/maps/map0/size",
	.node_uio_dev = "/dev/uio10",
	.node_uio_size = "/sys/class/uio/uio10/maps/map0/size",
};

static struct xpcs_uio_info xpcs1_info = {
	//.node_uio_dev = "/dev/hbuio/uio_xpcs0/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_xpcs0/class/maps/map0/size",
	.node_uio_dev = "/dev/uio11",
	.node_uio_size = "/sys/class/uio/uio11/maps/map0/size",
};
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
/* uio need check */
static struct xpcs_uio_info xpcs0_info = {
	.node_uio_dev = "/dev/uio8",
	.node_uio_size = "/sys/class/uio/uio8/maps/map0/size",
};

static struct xpcs_uio_info xpcs1_info = {
	.node_uio_dev = "/dev/uio9",
	.node_uio_size = "/sys/class/uio/uio9/maps/map0/size",
};

static struct xpcs_uio_info xpcs2_info = {
	.node_uio_dev = "/dev/uio10",
	.node_uio_size = "/sys/class/uio/uio10/maps/map0/size",
};

static struct xpcs_uio_info xpcs3_info = {
	.node_uio_dev = "/dev/uio11",
	.node_uio_size = "/sys/class/uio/uio11/maps/map0/size",
};

static struct xpcs_uio_info xpcs4_info = {
	.node_uio_dev = "/dev/uio12",
	.node_uio_size = "/sys/class/uio/uio12/maps/map0/size",
};

static struct xpcs_uio_info xpcs5_info = {
	.node_uio_dev = "/dev/uio13",
	.node_uio_size = "/sys/class/uio/uio13/maps/map0/size",
};
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *xpcs_all_errors[MAX_REG_BIT] = {
	"TXFPS: TX FSM Parity Error", /* 0 */
	"RXFPS: RX FSM Parity Error",
	"CSRFPS: CSR FSM Parity Error",
	"EEEFPS: EEE FSM Parity Error",
	"CKOFPS: CKO Ailve FSM Parity Error",
	"TXFTS: TX FSM Time-out Error",
	"RXFTS: RX FSM Time-out Error", /* 6 */
	"CSRFTS: CSR FSM Time-out Error", /* 7 */
	"EEEFTS: EEE FSM Time-out Error",
	"CKOFTS: CKO Ailve FSM Time-out Error",
	"APB3IFTS: APB3/MCI Interface Time-out Error",
	"PHYIFTS: PHY Interface Time-out Error",
	"DPPS: Datapath Parity Error",
	"Unknown Error", /* 13 */
	"Unknown Error", /* 14 */
	"PSEQS: Error in power-up sequence FSM", /* 15 */
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *xpcs_csr_errors[MAX_REG_BIT] = {
	"CSRINT: Control & Status register Error", /* 0 */
	"Unknown Error",
	"Unknown Error",
	"Unknown Error",
	"Unknown Error",
	"Unknown Error",
	"Unknown Error", /* 6 */
	"Unknown Error", /* 7 */
	"Unknown Error",
	"Unknown Error",
	"Unknown Error",
	"Unknown Error",
	"Unknown Error",
	"Unknown Error", /* 13 */
	"Unknown Error", /* 14 */
	"Unknown Error", /* 15 */
};


/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl send diag msg
 *
 * @param[in] stl_info: the user stl info
 * @param[in] event_id: the event id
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
static int32_t xpcs_uio_stl_send_msg(struct user_stl_func *stl_info, uint16_t event_id, int32_t event_status, int32_t report, uint8_t payload_id)
{
	struct fchm_err fchm_info;
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	payload[MAX_PAYLOAD_SIZE - 1] = payload_id;
	if (0 == report) {
		return 0;
	}

	fchm_info.fchm_id = stl_info->fchm_info.fchm_id;
	fchm_info.fchm_err_code = stl_info->fchm_info.fchm_err_code;
	fchm_info.fchm_fault_sequence = stl_info->fchm_info.fchm_fault_sequence;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)hb_send_hardware_event_payload(stl_info->module_id, event_id, NCF_LEVEL, event_status, &fchm_info, payload);

	return 0;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl read a register
 *
 * @param[in] uio_info: the eth uio info
 * @param[in] reg: the register would be written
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
static unsigned int xpcs_uio_read_reg(struct xpcs_uio_info *uio_info, unsigned int reg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return (*(volatile unsigned int *)(uio_info->access_addr + reg));
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl write a register
 *
 * @param[in] uio_info: the eth uio info
 * @param[in] reg: the register would be written
 * @param[in] val: the value would be written to register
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
static void xpcs_uio_write_reg(struct xpcs_uio_info *uio_info, unsigned int reg, unsigned int val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	*(volatile unsigned int *)(uio_info->access_addr + reg) = val;
}

/* XPCS inject is one shot */
/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl printf err mesg and send diag
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the xpcs uio info
 * @param[in] event_id: the event id
 * @param[in] state_value: error status reg value
 * @param[in] errors_str: pointer of err strings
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
static void xpcs_safety_log_error(struct user_stl_func *stl_info, struct xpcs_uio_info *uio_info, uint32_t event_id,
		uint32_t state_reg, uint32_t state_value, uint32_t state_mask, const char *const* errors_str)
{
	uint8_t i = 0;

	for (i = 0; i < MAX_REG_BIT; i++) {
		if (state_value & BIT(i)) {
			XPCS_STL_INFO(" XPCS-ModuleId[%d]: %s\n", stl_info->module_id, errors_str[i]);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			(void)xpcs_uio_stl_send_msg(stl_info, event_id, EventStaFail, 1, i);
			/* clear err, write 0 to bit */
			state_value &= ~state_mask;
			xpcs_uio_write_reg(uio_info, state_reg, state_value);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			(void)xpcs_uio_stl_send_msg(stl_info, event_id, EventStaSuccess, 1, i);
		}
	}
	return;

}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs uio stl init
 *
 * @param[in] uio_info: the xpcs uio info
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
static int32_t xpcs_uio_stl_init(struct xpcs_uio_info *uio_info)
{
	/* xpcs stl default open, can not disable */
	XPCS_STL_INFO("xpcs uio stl driver init succeed\n");
	return 0;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs uio stl deinit
 *
 * @param[in] uio_info: the xpcs uio info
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
static int32_t xpcs_uio_stl_deinit(struct xpcs_uio_info *uio_info)
{
	/* xpcs stl default open, can not disable */
	XPCS_STL_INFO("xpcs uio stl driver deinit succeed\n");
	return 0;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs uio stl deinit
 *
 * @param[in] uio_info: the xpcs uio info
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t xpcs_uio_init(struct xpcs_uio_info *uio_info, uint16_t module_id)
{
	int ret = 0;
#ifndef __QNX__
	int uio_fd, size_fd;
	char uio_size_buf[MAX_BIT];
	int uio_size = 0;
	int counters = 0;
	void *access_addr = NULL;

	hb_stl_uio_unlock(module_id);
	uio_fd = open(uio_info->node_uio_dev, O_RDWR);
	size_fd = open(uio_info->node_uio_size, O_RDONLY);

	if (uio_fd < 0 || size_fd < 0) {
		XPCS_STL_INFO("UIO fd open failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_open;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	counters = read(size_fd, uio_size_buf, sizeof(uio_size_buf));
	if(counters < 0) {
		XPCS_STL_INFO("UIO read failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	uio_size = (int)strtol(uio_size_buf, NULL, 0);
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	access_addr = mmap(NULL, uio_size, PROT_READ | PROT_WRITE, MAP_SHARED, uio_fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (access_addr == MAP_FAILED) {
		XPCS_STL_INFO("UIO mmap failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	uio_info->access_addr = access_addr;
	uio_info->access_size = uio_size;
	//XPCS_STL_INFO("XPCS UIO mmap device (lenth %#x) can be access over logical address %p\n", uio_size, access_addr);
#else
	(void)module_id;
#endif
	ret = xpcs_uio_stl_init(uio_info);
#ifndef __QNX__
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	close(uio_fd);
	close(size_fd);
	hb_stl_uio_lock(module_id);

	return 0;

err_exit:
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (access_addr != MAP_FAILED) {
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		ret = munmap(access_addr, uio_size);
		if (ret) {
			XPCS_STL_INFO("UIO resource unmap failed\n");
		}
		access_addr = NULL;
	}
err_open:
	if (uio_fd >= 0)
		close(uio_fd);
	if (size_fd >= 0)
		close(size_fd);

	hb_stl_uio_lock(module_id);
	return -EIO;
#else
	return ret;
#endif
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs uio stl deinit
 *
 * @param[in] uio_info: the xpcs uio info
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
static int32_t xpcs_uio_deinit(struct xpcs_uio_info *uio_info)
{

	if(xpcs_uio_stl_deinit(uio_info)) {
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	munmap(uio_info->access_addr, uio_info->access_size);
	uio_info->access_addr = NULL;

	return 0;
}

/* for inject */
/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl inject all err
 *
 * @param[in] stl_info: the user stl info
 * @param[in] source_id: error source id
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
static void xpcs_err_all_control_update(struct xpcs_uio_info *uio_info, uint16_t source_id)
{
	uint32_t value;
	uint32_t bit = 0;

	/* get bit by source_id */
	switch (source_id) {
	case HOBOT_XPCS_PARITY_ERR_FSM_TX:
		bit = TXFPEI;
		break;
	case HOBOT_XPCS_TIMEOUT_ERR_FSM_TX:
		bit = TXFTEI;
		break;
	case HOBOT_XPCS_TIMEOUT_ERR_INTERFACE_PHY:
		bit = PHYIFTEI;
		break;
	case HOBOT_XPCS_PARITY_ERR_DPP:
		bit = DPPEI;
		break;
	case HOBOT_XPCS_ERR_CSR:
		bit = CSREI;
		break;
	default:
		XPCS_STL_INFO("unknown source_id 0x%x\n", source_id);
		return;
	}

	value = xpcs_uio_read_reg(uio_info, XPCS_SFTY_ERR_INJ);
	value |= bit;
	xpcs_uio_write_reg(uio_info, XPCS_SFTY_ERR_INJ, value);
}


/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl trigger a fault injection
 *
 * @param[in] uio_info: the xpcs uio info
 * @param[in] source_id: the error source id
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
static int32_t xpcs_uio_stl_trigger_err(struct xpcs_uio_info *uio_info, uint16_t source_id)
{
	XPCS_STL_INFO("xpcs_uio_stl_trigger_err source_id 0x%x\n", source_id);
	if(source_id <= HOBOT_XPCS_ERR_CSR) {
		xpcs_err_all_control_update(uio_info, source_id);
	} else {
		XPCS_STL_INFO("unknown source_id 0x%x\n", source_id);
		return -1;
	}
	return 0;
}

/* for handle */
/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl handle all err
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the xpcs uio info
 * @param[in] errors_str: pointer of errors strings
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
static void xpcs_handle_all_err(struct user_stl_func *stl_info, struct xpcs_uio_info *uio_info, const char *const* errors_str)
{
	uint32_t err_state, value, fsm_timeout_mask, parity_mask;
	/* get err status */
	err_state = xpcs_uio_read_reg(uio_info, XPCS_SFTY_UE_INTR0);
	/* parity err */
	parity_mask = TXFP_INT | RXFP_INT | CSRFP_INT | EEEFP_INT | DPP_INT;
	value = err_state & parity_mask;
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xpcs_safety_log_error(stl_info, uio_info, EventId_ParityErr, XPCS_SFTY_UE_INTR0, value, parity_mask, errors_str);
	}
	/* fsm timeout err */
	fsm_timeout_mask = TXFT_INT | RXFT_INT | CSRFT_INT | EEEFT_INT | APB3_IFT_INT | PHY_IFT_INT;
	value = err_state & fsm_timeout_mask;
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xpcs_safety_log_error(stl_info, uio_info, EventId_TimeoutErr, XPCS_SFTY_UE_INTR0, value, fsm_timeout_mask, errors_str);
	}
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl handle csr err
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the xpcs uio info
 * @param[in] errors_str: pointer of errors strings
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
static void xpcs_handle_csr_err(struct user_stl_func *stl_info, struct xpcs_uio_info *uio_info, const char *const* errors_str)
{
	uint32_t err_csr, value;
	/* get err status */
	err_csr = xpcs_uio_read_reg(uio_info, XPCS_SFTY_UE_INTR1);
	/* csr err */
	value = err_csr & CSR_INT;
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xpcs_safety_log_error(stl_info, uio_info, EventId_GetInfoErr, XPCS_SFTY_UE_INTR1, value, CSR_INT, errors_str);
	}
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief xpcs stl check and clear the error source
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the xpcs uio info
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
static uint32_t xpcs_uio_stl_parse_err(struct user_stl_func *stl_info, struct xpcs_uio_info *uio_info, int32_t report)
{
	uint32_t err_all, err_csr;
	XPCS_STL_INFO("get xpcs err,try to parse it...\n");
	/* read registers */
	err_all = xpcs_uio_read_reg(uio_info, XPCS_SFTY_UE_INTR0);
	err_csr = xpcs_uio_read_reg(uio_info, XPCS_SFTY_UE_INTR1);

	if(0U != err_all) {
		xpcs_handle_all_err(stl_info, uio_info, xpcs_all_errors);
	}
	if(0U != err_csr) {
		xpcs_handle_csr_err(stl_info, uio_info, xpcs_csr_errors);
	}
	return 0;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief xpcs stl init
 *
 * @param[in] stl_info: the xpcs stl func info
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t xpcs_stl_init(struct user_stl_func *stl_info)
{
	XPCS_STL_INFO("xpcs_stl_init\n");
	int32_t ret = -1;
	struct xpcs_uio_info *uio_info;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	if (stl_info->module_id == (uint16_t)MODULE_XPCS0) {
		uio_info = &xpcs0_info;
#ifdef __QNX__
		uio_info->access_addr = stl_info->access_addr;
		uio_info->access_size = stl_info->access_size;
#endif
	} else if (stl_info->module_id == (uint16_t)MODULE_XPCS1) {
		uio_info = &xpcs1_info;
#ifdef __QNX__
		uio_info->access_addr = stl_info->access_addr;
		uio_info->access_size = stl_info->access_size;
#endif
	} else {
		XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
	switch (stl_info->module_id) {
		case (uint16_t)MODULE_XPCS0:
			uio_info = &xpcs0_info;
			break;
		case (uint16_t)MODULE_XPCS1:
			uio_info = &xpcs1_info;
			break;
		case (uint16_t)MODULE_XPCS2:
			uio_info = &xpcs2_info;
			break;
		case (uint16_t)MODULE_XPCS3:
			uio_info = &xpcs3_info;
			break;
		case (uint16_t)MODULE_XPCS4:
			uio_info = &xpcs4_info;
			break;
		case (uint16_t)MODULE_XPCS5:
			uio_info = &xpcs5_info;
			break;
		default:
			XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
			return -1;
	}
#endif

	ret = xpcs_uio_init(uio_info, stl_info->module_id);
	return ret;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief xpcs stl deinit
 *
 * @param[in] stl_info: the xpcs stl func info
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t xpcs_stl_deinit(struct user_stl_func *stl_info)
{
	/* close fd, disable fusa */
	int32_t ret = -1;
	struct xpcs_uio_info *uio_info;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	if (stl_info->module_id == (uint16_t)MODULE_XPCS0) {
		uio_info = &xpcs0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XPCS1) {
		uio_info = &xpcs1_info;
	} else {
		XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
	switch (stl_info->module_id) {
		case (uint16_t)MODULE_XPCS0:
			uio_info = &xpcs0_info;
			break;
		case (uint16_t)MODULE_XPCS1:
			uio_info = &xpcs1_info;
			break;
		case (uint16_t)MODULE_XPCS2:
			uio_info = &xpcs2_info;
			break;
		case (uint16_t)MODULE_XPCS3:
			uio_info = &xpcs3_info;
			break;
		case (uint16_t)MODULE_XPCS4:
			uio_info = &xpcs4_info;
			break;
		case (uint16_t)MODULE_XPCS5:
			uio_info = &xpcs5_info;
			break;
		default:
			XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
			return -1;
	}
#endif

	ret = xpcs_uio_deinit(uio_info);
	XPCS_STL_INFO("xpcs_stl_deinit\n");
	return ret;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief xpcs stl handler
 *
 * @param[in] stl_info: the xpcs stl func info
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t xpcs_stl_handle(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct xpcs_uio_info *uio_info;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	if (stl_info->module_id == (uint16_t)MODULE_XPCS0) {
		uio_info = &xpcs0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XPCS1) {
		uio_info = &xpcs1_info;
	} else {
		XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
	switch (stl_info->module_id) {
		case (uint16_t)MODULE_XPCS0:
			uio_info = &xpcs0_info;
			break;
		case (uint16_t)MODULE_XPCS1:
			uio_info = &xpcs1_info;
			break;
		case (uint16_t)MODULE_XPCS2:
			uio_info = &xpcs2_info;
			break;
		case (uint16_t)MODULE_XPCS3:
			uio_info = &xpcs3_info;
			break;
		case (uint16_t)MODULE_XPCS4:
			uio_info = &xpcs4_info;
			break;
		case (uint16_t)MODULE_XPCS5:
			uio_info = &xpcs5_info;
			break;
		default:
			XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
			return -1;
	}
#endif

	if (stl_info->fchm_info.fchm_id != (uint16_t)XPCS_FCHM_ID) {
		XPCS_STL_INFO("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = xpcs_uio_stl_parse_err(stl_info, uio_info, 1);

	return ret;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief xpcs stl inject callback
 *
 * @param[in] stl_info: the xpcs stl func info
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t xpcs_stl_inject(struct user_stl_func *stl_info)
{
	/* trigger event */
	struct xpcs_uio_info *uio_info;
	uint16_t source_id = 0;
	uint16_t err_code = 0;
	uint16_t err_code_xpcs = 0;
	int32_t ret = 0;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	if (stl_info->module_id == (uint16_t)MODULE_XPCS0) {
		uio_info = &xpcs0_info;
		err_code_xpcs = XPCS0_ERRCODE;
	} else if (stl_info->module_id == (uint16_t)MODULE_XPCS1) {
		uio_info = &xpcs1_info;
		err_code_xpcs = XPCS1_ERRCODE;
	} else {
		XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
	switch (stl_info->module_id) {
		case (uint16_t)MODULE_XPCS0:
			uio_info = &xpcs0_info;
			err_code_xpcs = XPCS0_ERRCODE;
			break;
		case (uint16_t)MODULE_XPCS1:
			uio_info = &xpcs1_info;
			err_code_xpcs = XPCS1_ERRCODE;
			break;
		case (uint16_t)MODULE_XPCS2:
			uio_info = &xpcs2_info;
			err_code_xpcs = XPCS2_ERRCODE;
			break;
		case (uint16_t)MODULE_XPCS3:
			uio_info = &xpcs3_info;
			err_code_xpcs = XPCS3_ERRCODE;
			break;
		case (uint16_t)MODULE_XPCS4:
			uio_info = &xpcs4_info;
			err_code_xpcs = XPCS4_ERRCODE;
			break;
		case (uint16_t)MODULE_XPCS5:
			uio_info = &xpcs5_info;
			err_code_xpcs = XPCS5_ERRCODE;
			break;
		default:
			XPCS_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
			return -1;
	}
#endif

	if ((uint16_t)XPCS_FCHM_ID != stl_info->fchm_info.fchm_id) {
		XPCS_STL_INFO("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	/* distinguish source id */
	source_id = stl_info->source_id;
	err_code = stl_info->fchm_info.fchm_err_code;
	/* Check whether the error codes, source_id match */
	if(err_code == err_code_xpcs) {
		XPCS_STL_INFO("[inject] try to inject err_code:0x%x err_source 0x%x\n", stl_info->fchm_info.fchm_err_code, source_id);
		ret = xpcs_uio_stl_trigger_err(uio_info, source_id);
		return ret;
	}
	XPCS_STL_INFO("[inject] fchm_err_code and source_id do not match, please checkout!\n");
	return -1;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief xpcs stl selfcheck callback
 *
 * @param[in] stl_info: the xpcs stl func info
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t xpcs_stl_selfcheck(struct user_stl_func *stl_info)
{
	XPCS_STL_INFO("[selfcheck] XPCS not support selfcheck test\n");
	return 0;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief xpcs stl clear callback
 *
 * @param[in] stl_info: the xpcs stl func info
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t xpcs_stl_clear(struct user_stl_func *stl_info)
{
	XPCS_STL_INFO("[clear] XPCS not support selfcheck test\n");
	return 0;
}
