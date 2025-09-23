/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: huipeng.xu
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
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
#include <sys/shm.h>
#include "logging.h"
#include "gmac_stl.h"
#include "diag_lib.h"

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define GMAC_STL_INFO(fmt, ...)                             \
	do {                                                   \
		pr_info(L_INFO "" pr_fmt(fmt), ##__VA_ARGS__);     \
	} while (0);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define GMAC_STL_ERROR(fmt, ...)                             \
	do {                                                   \
		pr_info(L_ERROR "" pr_fmt(fmt), ##__VA_ARGS__);     \
	} while (0);

struct gmac_uio_info {
	const char node_uio_dev[128];
	const char node_uio_size[128];
	void *access_addr;
	int32_t access_size;
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static struct gmac_uio_info gmac0_info = {
	//.node_uio_dev = "/dev/hbuio/uio_gmac0/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_gmac0/class/maps/map0/size",
	.node_uio_dev = "/dev/uio4",
	.node_uio_size = "/sys/class/uio/uio4/maps/map0/size",
};

static struct gmac_uio_info gmac1_info = {
	//.node_uio_dev = "/dev/hbuio/uio_gmac1/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_gmac1/class/maps/map0/size",
	.node_uio_dev = "/dev/uio5",
	.node_uio_size = "/sys/class/uio/uio5/maps/map0/size",
};

#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)

static struct gmac_uio_info gmac0_info = {
	//.node_uio_dev = "/dev/hbuio/uio_gmac0/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_gmac0/class/maps/map0/size",
	.node_uio_dev = "/dev/uio1",
	.node_uio_size = "/sys/class/uio/uio1/maps/map0/size",
};

static struct gmac_uio_info gmac1_info = {
	//.node_uio_dev = "/dev/hbuio/uio_gmac1/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_gmac1/class/maps/map0/size",
	.node_uio_dev = "/dev/uio2",
	.node_uio_size = "/sys/class/uio/uio2/maps/map0/size",
};

static struct gmac_uio_info gmac2_info = {
	//.node_uio_dev = "/dev/hbuio/uio_gmac2/dev_uio",
	//.node_uio_size = "/dev/hbuio/uio_gmac2/class/maps/map0/size",
	.node_uio_dev = "/dev/uio3",
	.node_uio_size = "/sys/class/uio/uio3/maps/map0/size",
};
#endif

/* ModuleId_Gmac0 is mcu gmac */
#define MODULE_GMAC1						(ModuleId_Gmac1)
#define MODULE_GMAC2						(ModuleId_Gmac2)
#define MODULE_GMAC3						(ModuleId_Gmac3)
#define MODULE_GMAC4						(ModuleId_Gmac4)
#define MODULE_XGMAC0						(ModuleId_Xgmac0)
#define MODULE_XGMAC1						(ModuleId_Xgmac1)
#define MODULE_XGMAC2						(ModuleId_Xgmac2)
#define GMAC_FCHM_ID 						(FchmId_Hsi)

#define BIT(nr)								((unsigned int)1 << (nr))

/* l2 fchm err code */
#define ERR_CODE_GMAC0_CORRECTED_ERR		(95U)
#define ERR_CODE_GMAC0_UNCORRECTED_ERR		(96U)
#define ERR_CODE_GMAC1_CORRECTED_ERR		(97U)
#define ERR_CODE_GMAC1_UNCORRECTED_ERR		(98U)

/* reserved */
#define ERR_CODE_XPCS2_UNCORRECTED_ERR		(111U)
#define ERR_CODE_XPCS3_UNCORRECTED_ERR		(112U)

#define MAX_REG_BIT 32U
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *gmac_mac_errors[MAX_REG_BIT] = {
	"Unknown Error", /* 0 */
	"TPES: TSO Data Path Parity Check Error",
	"RDPES: Read Descriptor Parity Check Error",
	"MPES: MTL Data Path Parity Check Error",
	"MTSPES: MTL TX Status Data Path Parity Check Error",
	"ARPES: Application Receive Interface Data Path Parity Check Error",
	"Unknown Error", /* 6 */
	"Unknown Error", /* 7 */
	"TTES: TX FSM Timeout Error",
	"RTES: RX FSM Timeout Error",
	"CTES: CSR FSM Timeout Error",
	"ATES: APP FSM Timeout Error",
	"PTES: PTP FSM Timeout Error",
	"Unknown Error", /* 13 */
	"Unknown Error", /* 14 */
	"Unknown Error", /* 15 */
	"MSTTES: Master Read/Write Timeout Error",
	"Unknown Error", /* 17 */
	"Unknown Error", /* 18 */
	"Unknown Error", /* 19 */
	"Unknown Error", /* 20 */
	"Unknown Error", /* 21 */
	"Unknown Error", /* 22 */
	"Unknown Error", /* 23 */
	"FSMPES: FSM State Parity Error",
	"MTBUPES: MAC TBU data path Parity checker Error",
	"MTFCPES: MAC TFC data path Parity checker Error",
	"MRWCPES: MTL RWC data path Parity checker Error",
	"DCPES: Descriptor Cache data path Parity checker Error",
	"Unknown Error", /* 29 */
	"Unknown Error", /* 30 */
	"Unknown Error", /* 31 */
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *gmac_mtl_errors[MAX_REG_BIT] = {
	"TXCES: MTL TX Correctable Memory Error",
	"TXAMS: MTL TX Memory Address Mismatch Error",
	"TXUES: MTL TX Uncorrectable Memory Error",
	"Unknown Error", /* 3 */
	"RXCES: MTL RX Correctable Memory Error",
	"RXAMS: MTL RX Memory Address Mismatch Error",
	"RXUES: MTL RX Uncorrectable Memory Error",
	"Unknown Error", /* 7 */
	"ECES: MTL EST Correctable Memory Error",
	"EAMS: MTL EST Memory Address Mismatch Error",
	"EUES: MTL EST Uncorrectable Memory Error",
	"Unknown Error", /* 11 */
	"Unknown Error", /* 12 */
	"Unknown Error", /* 13 */
	"Unknown Error", /* 14 */
	"Unknown Error", /* 15 */
	"Unknown Error", /* 16 */
	"Unknown Error", /* 17 */
	"Unknown Error", /* 18 */
	"Unknown Error", /* 19 */
	"Unknown Error", /* 20 */
	"Unknown Error", /* 21 */
	"Unknown Error", /* 22 */
	"Unknown Error", /* 23 */
	"Unknown Error", /* 24 */
	"Unknown Error", /* 25 */
	"Unknown Error", /* 26 */
	"Unknown Error", /* 27 */
	"Unknown Error", /* 28 */
	"Unknown Error", /* 29 */
	"Unknown Error", /* 30 */
	"Unknown Error", /* 31 */
};

#define DAM_CORRECTABLE_ERR_INDEX	0
#define DAM_UNCORRECTABLE_ERR_INDEX	2
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *gmac_dma_errors[MAX_REG_BIT] = {
	"TCES: DMA TSO Memory Correctable Error",
	"TAMS: DMA TSO Memory Address Mismatch Error",
	"TUES: DMA TSO Memory Uncorrectable Error",
	"Unknown Error", /* 3 */
	"Unknown Error", /* 4 */
	"Unknown Error", /* 5 */
	"Unknown Error", /* 6 */
	"Unknown Error", /* 7 */
	"Unknown Error", /* 8 */
	"Unknown Error", /* 9 */
	"Unknown Error", /* 10 */
	"Unknown Error", /* 11 */
	"Unknown Error", /* 12 */
	"Unknown Error", /* 13 */
	"Unknown Error", /* 14 */
	"Unknown Error", /* 15 */
	"Unknown Error", /* 16 */
	"Unknown Error", /* 17 */
	"Unknown Error", /* 18 */
	"Unknown Error", /* 19 */
	"Unknown Error", /* 20 */
	"Unknown Error", /* 21 */
	"Unknown Error", /* 22 */
	"Unknown Error", /* 23 */
	"Unknown Error", /* 24 */
	"Unknown Error", /* 25 */
	"Unknown Error", /* 26 */
	"Unknown Error", /* 27 */
	"Unknown Error", /* 28 */
	"Unknown Error", /* 29 */
	"Unknown Error", /* 30 */
	"Unknown Error", /* 31 */
};

struct fusa_event {
	uint32_t event_raw; /* err bit */
	uint32_t err_source; /* ip inside err source */
	uint16_t err_code; /* l2 fchm  */
	uint16_t event_id;
	const char event_name[MAX_REG_BIT];
};

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl send diag msg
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
static int32_t gmac_uio_stl_send_msg(struct user_stl_func *stl_info, uint16_t event_id, uint8_t event_level, int32_t event_status, int32_t report, uint8_t payload_id)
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
	(void)hb_send_hardware_event_payload(stl_info->module_id, event_id, event_level, event_status, &fchm_info, payload);

	return 0;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl read a register
 *
 * @param[in] uio_info: the gmac uio info
 * @param[in] reg: the register would be read
 *
 * @return the register value
 *
 * @callgraph
 * @callergraph
 * @design
 */
static unsigned int eth_uio_read_reg(struct gmac_uio_info *uio_info, unsigned int reg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	return (*(volatile unsigned int *)(uio_info->access_addr + reg));
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl write a register
 *
 * @param[in] uio_info: the gmac uio info
 * @param[in] reg: the register would be written
 * @param[in] val: the value would be written to register
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void eth_uio_write_reg(struct gmac_uio_info *uio_info, unsigned int reg, unsigned int val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	*(volatile unsigned int *)(uio_info->access_addr + reg) = val;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl printf err mesg and send diag
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the gmac uio info
 * @param[in] event_id: the event id
 * @param[in] state_reg: err state register
 * @param[in] state_value: error status reg value
 * @param[in] inject_reg: error inject reg value
 * @param[in] inject_mask: error inject reg value mask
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void gmac_safety_log_error(struct user_stl_func *stl_info, struct gmac_uio_info *uio_info, uint32_t event_id,
		uint32_t state_reg, uint32_t state_value, uint32_t inject_reg, uint32_t inject_mask, const char *const* errors_str)
{
	uint32_t inject_value, value;
	uint8_t i = 0;

	for (i = 0U; i < MAX_REG_BIT; i++) {
		if (state_value & BIT(i)) {
			GMAC_STL_INFO(" GMAC-ModuleId[%d]: %s\n", stl_info->module_id, errors_str[i]);
			/* found err, send err */
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			(void)gmac_uio_stl_send_msg(stl_info, event_id, NCF_LEVEL, EventStaFail, 1, i);
			/* Check if the corresponding injection is enabled, if inject enable? disable it */
			inject_value = eth_uio_read_reg(uio_info, inject_reg);
			if(0U != (inject_value & inject_mask)) {
				GMAC_STL_INFO(" GMAC: err happened was inject, disable inject reg:0x%x, inject_value:0x%x \n", inject_reg, inject_value);
				inject_value &= ~inject_mask;/* clear mask bit */
				eth_uio_write_reg(uio_info, inject_reg, inject_value);
			}
			/* clear err */
			eth_uio_write_reg(uio_info, state_reg, state_value & BIT(i));
			/* check err status again, make sure clear err was succeed */
			value = eth_uio_read_reg(uio_info, state_reg);
			if(value & BIT(i)) {
				/* clear err failed, try clear again */
				eth_uio_write_reg(uio_info, state_reg, value & BIT(i));
				/* check thrid */
				value = eth_uio_read_reg(uio_info, state_reg);
				if(value & BIT(i)) {
					GMAC_STL_INFO(" GMAC-ModuleId[%d]: %s, clear err failed, update error to CF\n", stl_info->module_id, errors_str[i]);
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
					(void)gmac_uio_stl_send_msg(stl_info, event_id, CF_LEVEL, EventStaFail, 1, i);
					return;
				}
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			(void)gmac_uio_stl_send_msg(stl_info, event_id, NCF_LEVEL, EventStaSuccess, 1, i);
		}
	}
	return;
}


/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac safety config, enable/disable
 *
 * @param[in] uio_info: the gmac uio info
 * @param[in] enable: enable flag
 *
 * @return None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void gmac_safety_config(struct gmac_uio_info *uio_info, unsigned int enable)
{
	unsigned int clk_rate;
	unsigned int val_mtl_ecc, val_mtl_ecc_irq, val_dma_ecc_irq,
				val_mac_fsm, val_mtl_dpp, val_fsm_timer;

	GMAC_STL_INFO("at:%s, enable is 0x%x\n", __func__, enable);
	val_mtl_ecc = eth_uio_read_reg(uio_info, MTL_ECC_CONTROL);
	val_mtl_ecc_irq = eth_uio_read_reg(uio_info, MTL_ECC_INT_ENABLE);
	val_dma_ecc_irq = eth_uio_read_reg(uio_info, DMA_ECC_INT_ENABLE);
	val_mtl_dpp = eth_uio_read_reg(uio_info, MTL_DPP_CONTROL);
	val_mac_fsm = eth_uio_read_reg(uio_info, MAC_FSM_CONTROL);
	val_fsm_timer = eth_uio_read_reg(uio_info, MAC_FSM_ACT_TIMER);
	if (enable != 0U) {
		/* 1. Enable Safety Features */
		val_mtl_ecc |= TSOEE; /* TSO ECC */
		val_mtl_ecc |= MESTEE; /* MTL EST ECC */
		val_mtl_ecc |= MRXEE; /* MTL RX FIFO ECC */
		val_mtl_ecc |= MTXEE; /* MTL TX FIFO ECC */

		/* 2. Enable MTL Safety Interrupts */
		val_mtl_ecc_irq |= ECEIE; /* EST Memory Correctable Error */
		val_mtl_ecc_irq |= RXCEIE; /* RX Memory Correctable Error */
		val_mtl_ecc_irq |= TXCEIE; /* TX Memory Correctable Error */

		/* 3. Enable DMA Safety Interrupts */
		val_dma_ecc_irq |= TCEIE; /* TSO Memory Correctable Error */

		/* 4. Enable Parity and Timeout for FSM */
		val_mac_fsm |= PRTYEN; /* FSM Parity Feature */
		val_mac_fsm |= TMOUTEN; /* FSM Timeout Feature */

		//clk_rate = (uint32_t)clk_get_rate(priv->plat->eth_bus_clk);
		clk_rate = 300000000U; /* 300M */
		val_fsm_timer |= NTMRMD(NTMRMD_64MS); /* FSM timeout value */
		val_fsm_timer |= TMR(clk_rate/1000000U);/* number of CSR clocks per us*/ /*PRQA S 1891*/

		/* 5. Enable Data Parity Protection */
		val_mtl_dpp |= EDPP;
	} else {
		/* 1. Disable Safety Features */
		val_mtl_ecc &= ~TSOEE; /* TSO ECC */
		val_mtl_ecc &= ~MRXPEE; /* MTL RX Parser ECC */
		val_mtl_ecc &= ~MESTEE; /* MTL EST ECC */
		val_mtl_ecc &= ~MRXEE; /* MTL RX FIFO ECC */
		val_mtl_ecc &= ~MTXEE; /* MTL TX FIFO ECC */

		/* 2. Disable MTL Safety Interrupts */
		val_mtl_ecc_irq &= ~ECEIE; /* EST Memory Correctable Error */
		val_mtl_ecc_irq &= ~RXCEIE; /* RX Memory Correctable Error */
		val_mtl_ecc_irq &= ~TXCEIE; /* TX Memory Correctable Error */

		/* 3. Disable DMA Safety Interrupts */
		val_dma_ecc_irq &= ~TCEIE; /* TSO Memory Correctable Error */

		/* 4. Disable Data Parity Protection */
		val_mtl_dpp &= ~EDPP;
		val_mtl_dpp &= ~EPSI;

		/* 5. disable Parity and Timeout for FSM */
		val_mac_fsm &= ~PRTYEN; /* FSM Parity Feature */
		val_mac_fsm &= ~TMOUTEN; /* FSM Timeout Feature */

		val_fsm_timer |= NTMRMD(0U);
		val_fsm_timer |= TMR(0U);
	}
	eth_uio_write_reg(uio_info, MTL_ECC_CONTROL, val_mtl_ecc);
	eth_uio_write_reg(uio_info, MTL_ECC_INT_ENABLE, val_mtl_ecc_irq);
	eth_uio_write_reg(uio_info, DMA_ECC_INT_ENABLE, val_dma_ecc_irq);
	eth_uio_write_reg(uio_info, MTL_DPP_CONTROL, val_mtl_dpp);
	eth_uio_write_reg(uio_info, MAC_FSM_CONTROL, val_mac_fsm);
	eth_uio_write_reg(uio_info, MAC_FSM_ACT_TIMER, val_fsm_timer);
}





/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac uio stl init
 *
 * @param[in] uio_info: the gmac uio info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t gmac_uio_stl_init(struct gmac_uio_info *uio_info)
{
	gmac_safety_config(uio_info, GMAC_SAFETY_ENABLE);
	GMAC_STL_INFO("gmac uio stl driver init succeed, safety feature enable\n");

	return 0;
}


/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac uio stl deinit
 *
 * @param[in] uio_info: the gmac uio info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t gmac_uio_stl_deinit(struct gmac_uio_info *uio_info)
{
	gmac_safety_config(uio_info, GMAC_SAFETY_DISABLED);
	GMAC_STL_INFO("gmac uio stl driver deinit succeed, safety feature disable\n");

	return 0;
}





/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac uio stl deinit
 *
 * @param[in] uio_info: the gmac uio info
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
static int32_t gmac_uio_init(struct gmac_uio_info *uio_info, uint16_t module_id)
{
	int ret = 0;
	int uio_fd, size_fd;
	char uio_size_buf[MAX_REG_BIT];
	int uio_size = 0;
	int counters = 0;
	void *access_addr = NULL;

	hb_stl_uio_unlock(module_id);
	uio_fd = open(uio_info->node_uio_dev, O_RDWR);
	size_fd = open(uio_info->node_uio_size, O_RDONLY);

	if (uio_fd < 0 || size_fd < 0) {
		GMAC_STL_INFO("UIO fd open failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_open;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	counters = read(size_fd, uio_size_buf, sizeof(uio_size_buf));
	if(counters < 0) {
		GMAC_STL_INFO("UIO read failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	uio_size = (int)strtol(uio_size_buf, NULL, 0);
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	access_addr = mmap(NULL, uio_size, PROT_READ | PROT_WRITE, MAP_SHARED, uio_fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (access_addr == MAP_FAILED) {
		GMAC_STL_INFO("UIO mmap failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	uio_info->access_addr = access_addr;
	uio_info->access_size = uio_size;

	ret = gmac_uio_stl_init(uio_info);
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
		if (ret)
			GMAC_STL_INFO("UIO resource unmap failed\n");
		access_addr = NULL;
	}
err_open:
	if (uio_fd >= 0)
		close(uio_fd);
	if (size_fd >= 0)
		close(size_fd);

	hb_stl_uio_lock(module_id);
	return -EIO;
}



/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac uio stl deinit
 *
 * @param[in] uio_info: the gmac uio info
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
static int32_t gmac_uio_deinit(struct gmac_uio_info *uio_info)
{

	if(gmac_uio_stl_deinit(uio_info))
		return -1;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	munmap(uio_info->access_addr, uio_info->access_size);
	uio_info->access_addr = NULL;

	return 0;
}

/* for inject */
/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl inject tso err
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
static void gmac_ecc_tso_control_update(struct gmac_uio_info *uio_info, uint16_t source_id)
{
	uint32_t value;
	uint32_t bit = 0;
	switch (source_id) {
		case HOBOT_GMAC_ERR_ECC_TSO_1BIT:
			/* 1BIT bit[18] = 0 */
			bit &= ~EIEC;
			break;
		case HOBOT_GMAC_ERR_ECC_TSO_2BIT:
			/* 2BIT bit[18] = 1 */
			bit |= EIEC;
			break;
		default:
			GMAC_STL_INFO("unknown source_id 0x%x\n", source_id);
			return;
	}
	GMAC_STL_INFO("gmac_ecc_tso_control_update source_id 0x%x\n", source_id);
	eth_uio_write_reg(uio_info, MTL_DPP_ECC_EIC, BLEI);/* should write BLEI first */

	value = eth_uio_read_reg(uio_info, MTL_DBG_CTL);
	value |= bit | EIEE; /* EIEE is inject enable bit */

	eth_uio_write_reg(uio_info, MTL_DBG_CTL, value);

	return;
}


/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl inject fsm err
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
static void gmac_fsm_control_update(struct gmac_uio_info *uio_info, uint16_t source_id)
{
	uint32_t value;
	uint32_t bit = 0;

	switch (source_id) {
		case HOBOT_GMAC_PARITY_ERR_FSM_PTP:
			bit = PPEIN;
			break;
		case HOBOT_GMAC_PARITY_ERR_FSM_APP:
			bit = APEIN;
			break;
		case HOBOT_GMAC_PARITY_ERR_FSM_CSR:
			bit = CPEIN;
			break;
		case HOBOT_GMAC_PARITY_ERR_FSM_RX:
			bit = RPEIN;
			break;
		case HOBOT_GMAC_PARITY_ERR_FSM_TX:
			bit = TPEIN;
			break;
		case HOBOT_GMAC_TIMEOUT_ERR_FSM_PTP:
			bit = PTEIN;
			break;
		case HOBOT_GMAC_TIMEOUT_ERR_FSM_APP:
			bit = ATEIN;
			break;
		case HOBOT_GMAC_TIMEOUT_ERR_FSM_CSR:
			bit = CTEIN;
			break;
		case HOBOT_GMAC_TIMEOUT_ERR_FSM_RX:
			bit = RTEIN;
			break;
		case HOBOT_GMAC_TIMEOUT_ERR_FSM_TX:
			bit = TTEIN;
			break;
		default:
			GMAC_STL_INFO("unknown source_id 0x%x\n", source_id);
			return;
		}
	value = eth_uio_read_reg(uio_info, MAC_FSM_CONTROL);
	value |= bit;
	eth_uio_write_reg(uio_info, MAC_FSM_CONTROL, value);
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl inject dpp err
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
static void gmac_dpp_control_update(struct gmac_uio_info *uio_info, uint16_t source_id)
{
	uint32_t value;
	uint32_t bit = 0;

	/* get bit by err_where */
	switch (source_id) {
	case HOBOT_GMAC_ERR_DPP_RWC:
		bit = IPEMRWC;
		break;
	case HOBOT_GMAC_ERR_DPP_MTFC:
		bit = IPEMTFC;
		break;
	case HOBOT_GMAC_ERR_DPP_MTBU:
		bit = IPEMTBU;
		break;
	case HOBOT_GMAC_ERR_DPP_RX_INTERFACE:
		bit = IPERID;
		break;
	case HOBOT_GMAC_ERR_DPP_TX_FIFO_STATUS:
		bit = IPEMTS;
		break;
	case HOBOT_GMAC_ERR_DPP_TX_FIFO_DATA:
		bit = IPEMTF;
		break;
	case HOBOT_GMAC_ERR_DPP_DMA_DESC:
		bit = IPETRD;
		break;
	case HOBOT_GMAC_ERR_DPP_DMA_TSO:
		bit = IPETH;
		break;
	default:
		GMAC_STL_INFO("unknown source_id 0x%x\n", source_id);
		return;
	}
	eth_uio_write_reg(uio_info, MTL_DPP_ECC_EIC, BLEI);/* should write BLEI first */
	value = eth_uio_read_reg(uio_info, MTL_DPP_CONTROL);
	value |= bit;
	eth_uio_write_reg(uio_info, MTL_DPP_CONTROL, value);
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl trigger a fault injection
 *
 * @param[in] uio_info: the gmac uio info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t gmac_uio_stl_trigger_err(struct gmac_uio_info *uio_info, uint16_t source_id)
{
	GMAC_STL_INFO("gmac_uio_stl_trigger_err source_id 0x%x\n", source_id);
	if (source_id <= HOBOT_GMAC_ERR_ECC_TSO_1BIT) {
		gmac_ecc_tso_control_update(uio_info, source_id);
	} else if (source_id <= HOBOT_GMAC_ERR_DPP_MTFC) {
		gmac_dpp_control_update(uio_info, source_id);
	} else if (source_id <= HOBOT_GMAC_TIMEOUT_ERR_FSM_APP) {
		gmac_fsm_control_update(uio_info, source_id);
	} else {
		GMAC_STL_ERROR("unknown source_id 0x%x\n", source_id);
		return -1;
	}

	return 0;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl handle mac err
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the gmac uio info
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
static void gmac_handle_mac_err(struct user_stl_func *stl_info, struct gmac_uio_info *uio_info,
		const char *const* errors_str)
{
	uint32_t mac_state, value;

	mac_state = eth_uio_read_reg(uio_info, MAC_DPP_FSM_INT_STATUS);

	value =  mac_state & (TPES | RDPES | MPES | MTSPES | ARPES | FSMPES | MTBUPES | MTFCPES | MRWCPES | DCPES);
	/* parity err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_ParityErr, MAC_DPP_FSM_INT_STATUS, value, MTL_DPP_CONTROL, MTL_DPP_CONTROL_MASK, errors_str);
	}
	value =  mac_state & (TTES | RTES | CTES | ATES | PTES);
	/* dpp fsm timeout err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_TimeoutErr, MAC_DPP_FSM_INT_STATUS, value, MAC_FSM_CONTROL, MAC_FSM_CONTROL_MASK, errors_str);
	}

	value =  mac_state & (MSTTES);
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_BusHangErr, MAC_DPP_FSM_INT_STATUS, value, MAC_FSM_CONTROL, MAC_FSM_CONTROL_MASK, errors_str);
	}

	return;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl handle mtl err
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the gmac uio info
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
static void gmac_handle_mtl_err(struct user_stl_func *stl_info, struct gmac_uio_info *uio_info,
		const char *const* errors_str)
{
	uint32_t mtl_state, value;

	mtl_state = eth_uio_read_reg(uio_info, MTL_ECC_INT_STATUS);
	/* 1bit ecc err */
	value = mtl_state & ECES; /*est ecc correctable err*/
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_Ecc1BitErr, MTL_ECC_INT_STATUS, value, MTL_EST_GCL_CONTROL, MTL_EST_MASK, errors_str);
	}


	value = mtl_state & (RXCES | TXCES); /* mtl tx/rx memory ecc correctable err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_Ecc1BitErr, MTL_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
	}


	/* 2bit ecc err */
	value = mtl_state & EUES; /*est ecc uncorrectable err*/
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_Ecc2BitErr, MTL_ECC_INT_STATUS, value, MTL_EST_GCL_CONTROL, MTL_EST_MASK, errors_str);
	}


	value = mtl_state & (RXUES | TXUES); /* mtl tx/rx memory ecc uncorrectable err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_Ecc2BitErr, MTL_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
	}

	return;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl handle dma err
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the gmac uio info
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
static void gmac_handle_dma_err(struct user_stl_func *stl_info, struct gmac_uio_info *uio_info,
		const char *const* errors_str)
{
	uint32_t dma_state, value;
	/* clear irq status flags */
	dma_state = eth_uio_read_reg(uio_info, DMA_ECC_INT_STATUS);
	/* 1bit ecc err */
	value =  dma_state & TCES ;/* correctable err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_Ecc1BitErr, DMA_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
	}

	value =  dma_state & TUES ;/* uncorrectable err */
	if(0U != value) {
		/* dma ecc uc err only one bit */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		gmac_safety_log_error(stl_info, uio_info, EventId_Ecc2BitErr, DMA_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
	}
	return;
}

/**
 * @NO{S13E02C05U}
 * @ASIL{B}
 * @brief gmac stl check and clear the error source
 *
 * @param[in] stl_info: the user stl info
 * @param[in] uio_info: the gmac uio info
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
static uint32_t gmac_uio_stl_parse_err(struct user_stl_func *stl_info, struct gmac_uio_info *uio_info, int32_t report)
{
	bool err;
	uint32_t mtl, dma;

	GMAC_STL_INFO("get err,try to parse it...\n");
	/* get safety int status */
	mtl = eth_uio_read_reg(uio_info, MTL_SAFETY_INT_STATUS);
	dma = eth_uio_read_reg(uio_info, DMA_SAFETY_INT_STATUS);

	GMAC_STL_INFO("MTL_SAFETY_INT_STATUS=0x%x , DMA_SAFETY_INT_STATUS=0x%x\n", mtl, dma);
	err = ((mtl & MCSIS) != 0U) || ((dma & MCSIS) != 0U);

	if (err) {
		gmac_handle_mac_err(stl_info, uio_info, gmac_mac_errors);
	}

	err = ((mtl & (MEUIS | MECIS)) != 0U) || ((dma & (MSUIS | MSCIS)) != 0U);
	if (err) {
		gmac_handle_mtl_err(stl_info, uio_info, gmac_mtl_errors);
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	err = dma & (DEUIS | DECIS);
	if (err) {
		gmac_handle_dma_err(stl_info, uio_info, gmac_dma_errors);
	}

	return 0;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl init
 *
 * @param[in] stl_info: the gmac stl func info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t gmac_stl_init(struct user_stl_func *stl_info)
{
	GMAC_STL_INFO("gmac_stl_init\n");
	int32_t ret = -1;
	struct gmac_uio_info *uio_info;

	if (stl_info->module_id == (uint16_t)MODULE_GMAC1) {
		uio_info = &gmac0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC2) {
		uio_info = &gmac1_info;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC3) {
		uio_info = &gmac2_info;
#endif
	} else {
		GMAC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
	ret = gmac_uio_init(uio_info, stl_info->module_id);
	return ret;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl deinit
 *
 * @param[in] stl_info: the gmac stl func info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t gmac_stl_deinit(struct user_stl_func *stl_info)
{
	/* close fd, disable fusa */
	int32_t ret = -1;
	struct gmac_uio_info *uio_info;

	if (stl_info->module_id == (uint16_t)MODULE_GMAC1) {
		uio_info = &gmac0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC2) {
		uio_info = &gmac1_info;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC3) {
		uio_info = &gmac2_info;
#endif
	} else {
		GMAC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	ret = gmac_uio_deinit(uio_info);
	GMAC_STL_INFO("gmac_stl_deinit\n");
	return ret;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl handler
 *
 * @param[in] stl_info: the gmac stl func info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t gmac_stl_handle(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct gmac_uio_info *uio_info;
	struct fchm_err fchm_info;

	fchm_info.fchm_id = stl_info->fchm_info.fchm_id;
	fchm_info.fchm_err_code = stl_info->fchm_info.fchm_err_code;
	fchm_info.fchm_fault_sequence = stl_info->fchm_info.fchm_fault_sequence;
	/** clear and check err **/
	if (stl_info->module_id == (uint16_t)MODULE_GMAC1) {
		uio_info = &gmac0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC2) {
		uio_info = &gmac1_info;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC3) {
		uio_info = &gmac2_info;
#endif
	} else {
		GMAC_STL_ERROR("unknown module id [%d]\n", stl_info->module_id);
		/* report a irqerr */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)hb_send_hardware_event(stl_info->module_id, EventId_IrqErr, CF_LEVEL, EventStaFail, &fchm_info);
		return -1;
	}
	if (stl_info->fchm_info.fchm_id != (uint16_t)GMAC_FCHM_ID) {
		/* report a irqerr */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)hb_send_hardware_event(stl_info->module_id, EventId_IrqErr, CF_LEVEL, EventStaFail, &fchm_info);
		GMAC_STL_ERROR("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = gmac_uio_stl_parse_err(stl_info, uio_info, 1);

	return ret;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl inject callback
 *
 * @param[in] stl_info: the gmac stl func info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t gmac_stl_inject(struct user_stl_func *stl_info)
{
	/* trigger event */
	struct gmac_uio_info *uio_info;
	uint16_t source_id = 0;
	uint16_t err_code = 0;
	uint16_t err_code_ce = 0;
	uint16_t err_code_uce = 0;
	int32_t ret = 0;

	if (stl_info->module_id == (uint16_t)MODULE_GMAC1) {
		uio_info = &gmac0_info;
		err_code_ce = GMAC0_CE_ERRCODE;
		err_code_uce = GMAC0_UCE_ERRCODE;
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC2) {
		uio_info = &gmac1_info;
		err_code_ce = GMAC1_CE_ERRCODE;
		err_code_uce = GMAC1_UCE_ERRCODE;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	} else if (stl_info->module_id == (uint16_t)MODULE_GMAC3) {
		uio_info = &gmac2_info;
		err_code_ce = GMAC2_CE_ERRCODE;
		err_code_uce = GMAC2_UCE_ERRCODE;
#endif
	} else {
		GMAC_STL_ERROR("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	if ((uint16_t)GMAC_FCHM_ID != stl_info->fchm_info.fchm_id) {
		GMAC_STL_ERROR("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	/* distinguish source id */
	source_id = stl_info->source_id;
	err_code = stl_info->fchm_info.fchm_err_code;
	/* Check whether the error codes, source_id match */
	if( ((source_id == 1U) && ( err_code == err_code_ce)) || ((source_id >= 2U) && (err_code == err_code_uce)) ) {
		GMAC_STL_INFO("[inject] try to inject err_code:0x%x err_source 0x%x\n", stl_info->fchm_info.fchm_err_code, source_id);
		ret = gmac_uio_stl_trigger_err(uio_info, source_id);
		return ret;
	}
	GMAC_STL_INFO("[inject] fchm_err_code and source_id do not match, please checkout!\n");
	return -1;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl selfcheck callback
 *
 * @param[in] stl_info: the gmac stl func info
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
int32_t gmac_stl_selfcheck(struct user_stl_func *stl_info)
{
	GMAC_STL_INFO("[selfcheck] GMAC not support selfcheck test\n");
	return 0;
}

/**
 * @NO{S13E02C05I}
 * @ASIL{B}
 * @brief gmac stl clear callback
 *
 * @param[in] stl_info: the gmac stl func info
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
int32_t gmac_stl_clear(struct user_stl_func *stl_info)
{
	GMAC_STL_INFO("[clear] GMAC not support selfcheck test\n");
	return 0;
}
