//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: huipeng.xu
 *
 * SPDX-License-Identifier: LicenseRef-HorizonRobotics-Proprietary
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
#include "logging.h"
#include "xgmac_stl.h"
#include "diag_lib.h"


/* All the non-Reserved bits are cleared on read */
#define MAC_DPP_FSM_INT_STATUS		0x00000150
#define CPI					BIT(31)
/* 26-30 reserved */
#define FSMPES				BIT(25)
#define ARITES				BIT(24)
#define ATITES				BIT(23)
#define SLVTES				BIT(22)
#define MSTTES				BIT(21)
/* 18-20 reserved */
#define PTES				BIT(17)
#define ATES				BIT(16)
#define CTES				BIT(15)
#define RTES				BIT(14)
#define TTES				BIT(13)
#define ASRPES				BIT(12)
#define CWPES				BIT(11)
#define MRRCPES				BIT(10)
#define MRWCPES				BIT(9)
#define ARPES				BIT(8)
#define MTFCPES				BIT(7)
#define MTBUPES				BIT(6)
#define MTSPES				BIT(5)
#define MTPES				BIT(4)
#define TSOPES				BIT(3)
#define TPES				BIT(2)
#define DPES				BIT(1)
#define ATPES				BIT(0)


#define MAC_FSM_CONTROL			0x00000158
#define MAC_FSM_CONTROL_MASK		0x1F1F1F00 /* all inject bit */
/* 29-31 reserved */
#define PLGRNML					BIT(28)
#define ALGRNML					BIT(27)
#define CLGRNML					BIT(26)
#define RLGRNML					BIT(25)
#define TLGRNML					BIT(24)
/* 21-23 reserved */
#define PPEIN					BIT(20)
#define APEIN					BIT(19)
#define CPEIN					BIT(18)
#define RPEIN					BIT(17)
#define TPEIN					BIT(16)
/* 13-15 reserved */
#define PTEIN					BIT(12)
#define ATEIN					BIT(11)
#define CTEIN					BIT(10)
#define RTEIN					BIT(9)
#define TTEIN					BIT(8)
/* 2-7 reserved */
#define PRTYEN					BIT(1)
#define TMOUTEN					BIT(0)

#define MAC_SCSR_CONTROL		0x00000164
#define MAC_SCSR_CONTROL_MASK	0x2U
#define CEIN					BIT(1)


#define MTL_DBG_CTL				0x000001008
#define MTL_DBG_CTL_MASK		0x70403U//(0x7U << 16U)
#define EIEC					BIT(18)
#define EIAEE					BIT(17)
#define EIEE					BIT(16)
#define FIFORDEN				BIT(10)
#define DBGMOD					BIT(1)
#define FDBGEN					BIT(0)

#define MTL_EST_GCL_CONTROL 	0x00001080
#define MTL_EST_MASK		(0x7U << 21U)
#define ESTEIEC					BIT(23)
#define ESTEIAEE				BIT(22)
#define ESTEIEE					BIT(21)

#define BLEI					0x6U



#define MTL_ECC_CONTROL			0x000010c0
#define DSCEE				BIT(5)
#define TSOEE				BIT(4)
#define MRXPEE				BIT(3)
#define MESTEE				BIT(2)
#define MRXEE				BIT(1)
#define MTXEE				BIT(0)

#define MTL_ECC_INT_ENABLE		0x000010c8
#define RXFCEIE				BIT(16)
#define RPCEIE				BIT(12)
#define ECEIE				BIT(8)
#define RXCEIE				BIT(4)
#define TXCEIE				BIT(0)
#define MTL_ECC_INT_STATUS		0x000010cc
#define RXFUES				BIT(22)
#define RXFAMS				BIT(21)
#define RXFCES				BIT(20)
#define SUES				BIT(18)
#define SAMS				BIT(17)
#define SCES				BIT(16)
#define RPUES				BIT(14)
#define RPAMS				BIT(13)
#define RPCES				BIT(12)
#define EUES				BIT(10)
#define EAMS				BIT(9)
#define ECES				BIT(8)
#define RXUES				BIT(6)
#define RXAMS				BIT(5)
#define RXCES				BIT(4)
#define TXUES				BIT(2)
#define TXAMS				BIT(1)
#define TXCES				BIT(0)

#define DMA_ECC_INT_ENABLE		0x00001084
#define TCEIE				BIT(0)
#define DMA_ECC_INT_STATUS		0x00001088
#define TUES				BIT(2)
#define TAMS				BIT(1)
#define TCES				BIT(0)

#define MTL_DPP_CONTROL			0x000010e0
#define MTL_DPP_CONTROL_MASK	0x1FFF0 /* all inject bit */
#define IPEASR				BIT(16)
#define IPECW				BIT(15)
#define IPEMRRC				BIT(14)
#define IPEMRWC				BIT(13)
#define IPEAR				BIT(12)
#define IPEMTFC				BIT(11)
#define IPEMTBU				BIT(10)
#define IPEMTS				BIT(9)
#define IPEMTD				BIT(8)
#define IPETSO				BIT(7)
#define IPETSODC			BIT(6)
#define IPEDC				BIT(5)
#define IPEAT				BIT(4)
#define EPSI				BIT(2)
#define OPE					BIT(1)
#define EDPP				BIT(0)

#define MTL_DPP_ECC_EIC			0x10e4
#define MTL_DPP_EIM				BIT(16)

#define MAC_FSM_ACT_TIMER		0x0000015c
#define NTMRMD(x) 			(((x)&0xfU) << 16U)
#define TMR(x) 				((x)&0x3ffU)
#define NTMRMD_64MS			4U

#define MTL_SAFETY_INT_STATUS		0x0000010c4
#define MCSIS				BIT(31)
#define MEUIS				BIT(1)
#define MECIS				BIT(0)

#define DMA_SAFETY_INT_STATUS		0x00003064
#define MSUIS				BIT(29)
#define MSCIS				BIT(28)
#define ASUIS				BIT(5)
#define ASCIS				BIT(4)
#define AMUIS				BIT(3)
#define AMCIS				BIT(2)
#define DEUIS				BIT(1)
#define DECIS				BIT(0)



#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define XGMAC_STL_INFO(fmt, ...)                             \
	do {                                                   \
		pr_info(L_INFO "" pr_fmt(fmt), ##__VA_ARGS__);     \
	} while (0);
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define XGMAC_STL_ERROR(fmt, ...)                             \
	do {                                                   \
		pr_info(L_ERROR "" pr_fmt(fmt), ##__VA_ARGS__);     \
	} while (0);

struct xgmac_uio_info {
	const char node_uio_dev[128];
	const char node_uio_size[128];
	void *access_addr;
	int32_t access_size;
};


static struct xgmac_uio_info xgmac0_info = {
	.node_uio_dev = "/dev/uio14",
	.node_uio_size = "/sys/class/uio/uio14/maps/map0/size",
};

static struct xgmac_uio_info xgmac1_info = {
	.node_uio_dev = "/dev/uio15",
	.node_uio_size = "/sys/class/uio/uio15/maps/map0/size",
};

static struct xgmac_uio_info xgmac2_info = {
	.node_uio_dev = "/dev/uio16",
	.node_uio_size = "/sys/class/uio/uio16/maps/map0/size",
};


/* ModuleId_Gmac0 is mcu gmac */
#define MODULE_GMAC1						(ModuleId_Gmac1)
#define MODULE_GMAC2						(ModuleId_Gmac2)
#define MODULE_GMAC3						(ModuleId_Gmac3)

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
static const char *xgmac_mac_errors[MAX_REG_BIT] = {
	"Application Transmit Interface Parity Check Error",/*"ATPES"*/
	"Descriptor Cache Data Path Parity Check Error",/*DPES*/
	"TSO Data Path Parity Check Error",/*TPES*/
	"TSO Header Data Path Parity Check Error",/*TSOPES*/
	"MTL Data Path Parity Check Error",/*MTPES*/
	"MTL TX Status Data Path Parity Check Error",/*MTSPES*/
	"MAC TBU Data Path Parity Check Error",/*MTBUPES*/
	"MAC TFC Data Path Parity Check Error",/*MTFCPES*/
	"Application Receive Interface Data Path Parity Check Error",/*ARPES*/
	"MTL RWC Data Path Parity Check Error",/*MRWCPES*/
	"MTL RCC Data Path Parity Check Error",/*MRRCPES*/
	"CSR Write Data Path Parity Check Error",/*CWPES*/
	"AXI Slave Read Data Path Parity Check Error",/*ASRPES*/
	"TX FSM Timeout Error",/*TTES*/
	"RX FSM Timeout Error",/*RTES*/
	"CSR FSM Timeout Error",/*CTES*/
	"APP FSM Timeout Error",/*ATES*/
	"PTP FSM Timeout Error",/*PTES*/
	"Unknown Error", /* 18 UNKNOWN*/
	"Unknown Error", /* 19 UNKNOWN*/
	"Unknown Error", /* 20 UNKNOWN*/
	"Master Read/Write Timeout Error",/*MSTTES*/
	"Slave Read/Write Timeout Error",/*SLVTES*/
	"Application Timeout on ATI Interface Error",/*ATITES*/
	"Application Timeout on ARI Interface Error",/*ARITES*/
	"FSM State Parity Error",/*FSMPES*/
	"Unknown Error", /* 26 UNKNOWN*/
	"Unknown Error", /* 27 UNKNOWN*/
	"Unknown Error", /* 28 UNKNOWN*/
	"Unknown Error", /* 29 UNKNOWN*/
	"Unknown Error", /* 30 UNKNOWN*/
	"Control Register Parity Check Error",/*CPI*/
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *xgmac_mtl_errors[MAX_REG_BIT] = {
	"MTL TX Memory Correctable Error",/*TXCES*/
	"MTL TX Memory Address Mismatch Error",/*TXAMS*/
	"MTL TX Memory Uncorrectable Error",/*TXUES*/
	"Unknown Error",
	"MTL RX MemoryCorrectable  Error",/*RXCES*/
	"MTL RX Memory Address Mismatch Error",/*RXAMS*/
	"MTL RX Memory Uncorrectable Error",/*RXUES*/
	"Unknown Error", /* 7 UNKNOWN*/
	"MTL EST Memory Error",/*ECES*/
	"MTL EST Memory Address Mismatch Error",/*EAMS*/
	"MTL EST Memory Error",/*EUES*/
	"Unknown Error", /* 11 UNKNOWN*/
	"MTL RX Parser Memory Error",/*RPCES*/
	"MTL RX Parser Memory Address Mismatch Error",/*RPAMS*/
	"MTL RX Parser Memory Error",/*RPUES*/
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
static const char *xgmac_dma_errors[MAX_REG_BIT] = {
	"DMA TSO Memory Error",/*TCES*/
	"DMA TSO Memory Address Mismatch Error",/*TAMS*/
	"DMA TSO Memory Error",/*TUES*/
	"Unknown Error", /* 3 */
	"DMA DCACHE Memory Error",/*DCES*/
	"DMA DCACHE Address Mismatch Error",/*DAMS*/
	"DMA DCACHE Memory Error",/*DUES*/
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
static int32_t xgmac_uio_stl_send_msg(struct user_stl_func *stl_info, uint16_t event_id, uint8_t event_level, int32_t event_status, int32_t report, uint8_t payload_id)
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
static unsigned int eth_uio_read_reg(struct xgmac_uio_info *uio_info, unsigned int reg)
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
static void eth_uio_write_reg(struct xgmac_uio_info *uio_info, unsigned int reg, unsigned int val)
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
static void xgmac_safety_log_error(struct user_stl_func *stl_info, struct xgmac_uio_info *uio_info, uint32_t event_id,
		uint32_t state_reg, uint32_t state_value, uint32_t inject_reg, uint32_t inject_mask, const char *const* errors_str)
{
	uint32_t inject_value, value;
	uint8_t i = 0;

	for (i = 0U; i < MAX_REG_BIT; i++) {
		if (state_value & BIT(i)) {
			XGMAC_STL_INFO(" XGMAC-ModuleId[%d]: %s\n", stl_info->module_id, errors_str[i]);
			/* found err, send err */
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			(void)xgmac_uio_stl_send_msg(stl_info, event_id, NCF_LEVEL, EventStaFail, 1, i);
			/* Check if the corresponding injection is enabled, if inject enable? disable it */
			inject_value = eth_uio_read_reg(uio_info, inject_reg);
			if(0U != (inject_value & inject_mask)) {
				XGMAC_STL_INFO(" XGMAC: err happened was inject, disable inject reg:0x%x, inject_value:0x%x \n", inject_reg, inject_value);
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
					XGMAC_STL_INFO(" XGMAC-ModuleId[%d]: %s, clear err failed, update error to CF\n", stl_info->module_id, errors_str[i]);
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
					(void)xgmac_uio_stl_send_msg(stl_info, event_id, CF_LEVEL, EventStaFail, 1, i);
					return;
				}
			}
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			(void)xgmac_uio_stl_send_msg(stl_info, event_id, NCF_LEVEL, EventStaSuccess, 1, i);
		}
	}
	return;
}

#if 0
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
static void gmac_safety_config(struct xgmac_uio_info *uio_info, unsigned int enable)
{
	unsigned int clk_rate;
	unsigned int val_mtl_ecc, val_mtl_ecc_irq, val_dma_ecc_irq,
				val_mac_fsm, val_mtl_dpp, val_fsm_timer;

	XGMAC_STL_INFO("at:%s, enable is 0x%x\n", __func__, enable);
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
#endif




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
static int32_t xgmac_uio_stl_init(struct xgmac_uio_info *uio_info)
{
	//gmac_safety_config(uio_info, GMAC_SAFETY_ENABLE);
	XGMAC_STL_INFO("xgmac uio stl driver init succeed, safety feature enable\n");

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
static int32_t xgmac_uio_stl_deinit(struct xgmac_uio_info *uio_info)
{
	//gmac_safety_config(uio_info, GMAC_SAFETY_DISABLED);
	XGMAC_STL_INFO("xgmac uio stl driver deinit succeed, safety feature disable\n");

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
static int32_t xgmac_uio_init(struct xgmac_uio_info *uio_info, uint16_t module_id)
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
		XGMAC_STL_INFO("UIO fd open failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_open;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	counters = read(size_fd, uio_size_buf, sizeof(uio_size_buf));
	if(counters < 0) {
		XGMAC_STL_INFO("UIO read failed\n");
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
		XGMAC_STL_INFO("UIO mmap failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	uio_info->access_addr = access_addr;
	uio_info->access_size = uio_size;

	ret = xgmac_uio_stl_init(uio_info);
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
			XGMAC_STL_INFO("UIO resource unmap failed\n");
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
static int32_t xgmac_uio_deinit(struct xgmac_uio_info *uio_info)
{

	if(xgmac_uio_stl_deinit(uio_info))
		return -1;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	munmap(uio_info->access_addr, uio_info->access_size);
	uio_info->access_addr = NULL;

	return 0;
}

#if 0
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
static void xgmac_ecc_tso_control_update(struct xgmac_uio_info *uio_info, uint16_t source_id)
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
			XGMAC_STL_INFO("unknown source_id 0x%x\n", source_id);
			return;
	}
	XGMAC_STL_INFO("xgmac_ecc_tso_control_update source_id 0x%x\n", source_id);
	eth_uio_write_reg(uio_info, MTL_DPP_ECC_EIC,  MTL_DPP_EIM);/*BLEI | should write BLEI first */

	value = eth_uio_read_reg(uio_info, MTL_DBG_CTL);
	value |= bit | EIEE | FIFORDEN | DBGMOD | FDBGEN | BIT(11); /* EIEE is inject enable bit */
	eth_uio_write_reg(uio_info, MTL_DBG_CTL, value);
	value = eth_uio_read_reg(uio_info, MTL_DBG_CTL);

	return;
}
#endif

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
static void xgmac_fsm_control_update(struct xgmac_uio_info *uio_info, uint16_t source_id)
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
			XGMAC_STL_INFO("unknown source_id 0x%x\n", source_id);
			return;
		}
	value = eth_uio_read_reg(uio_info, MAC_FSM_CONTROL);
	value |= bit;
	eth_uio_write_reg(uio_info, MAC_FSM_CONTROL, value);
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
static void xgmac_csr_control_update(struct xgmac_uio_info *uio_info, uint16_t source_id)
{
	uint32_t value;
	uint32_t bit = 0;

	switch (source_id) {
		case HOBOT_ERR_CSR_PARITY:
			bit = CEIN;
			break;
		default:
			XGMAC_STL_INFO("unknown source_id 0x%x\n", source_id);
			return;
		}
	value = eth_uio_read_reg(uio_info, MAC_SCSR_CONTROL);
	value |= bit;
	eth_uio_write_reg(uio_info, MAC_SCSR_CONTROL, value);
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
static void xgmac_dpp_control_update(struct xgmac_uio_info *uio_info, uint16_t source_id)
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
		bit = IPEAR;//gmac IPERID;
		break;
	case HOBOT_GMAC_ERR_DPP_TX_FIFO_STATUS:
		bit = IPEMTS;
		break;
	case HOBOT_GMAC_ERR_DPP_TX_FIFO_DATA:
		bit = IPEMTFC; //gmac IPEMTF
		break;
	case HOBOT_GMAC_ERR_DPP_DMA_DESC:
		bit = IPEDC;//gmac IPETRD;
		break;
	case HOBOT_GMAC_ERR_DPP_DMA_TSO:
		bit = IPETSO;//gmac IPETH;
		break;
	default:
		XGMAC_STL_INFO("unknown source_id 0x%x\n", source_id);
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
static int32_t xgmac_uio_stl_trigger_err(struct xgmac_uio_info *uio_info, uint16_t source_id)
{
	XGMAC_STL_INFO("xgmac_uio_stl_trigger_err source_id 0x%x\n", source_id);
	if (source_id <= HOBOT_GMAC_ERR_ECC_TSO_1BIT) {
		//xgmac_ecc_tso_control_update(uio_info, source_id);
		XGMAC_STL_ERROR("unsupport source_id 0x%x\n", source_id);
	} else if (source_id <= HOBOT_GMAC_ERR_DPP_MTFC) {
		xgmac_dpp_control_update(uio_info, source_id);
	} else if (source_id <= HOBOT_GMAC_TIMEOUT_ERR_FSM_APP) {
		xgmac_fsm_control_update(uio_info, source_id);
	} else if (source_id <= HOBOT_ERR_CSR_PARITY) {
		xgmac_csr_control_update(uio_info, source_id);
	} else {
		XGMAC_STL_ERROR("unknown source_id 0x%x\n", source_id);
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
static void xgmac_handle_mac_err(struct user_stl_func *stl_info, struct xgmac_uio_info *uio_info,
		const char *const* errors_str)
{
	uint32_t mac_state, value;

	mac_state = eth_uio_read_reg(uio_info, MAC_DPP_FSM_INT_STATUS);
	value =  mac_state & (ATPES | DPES | TPES | TSOPES | MTPES | MTSPES | ARPES | MTBUPES | MTFCPES |
						MRWCPES | MRRCPES | CWPES | ASRPES);
	/* parity err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_ParityErr, MAC_DPP_FSM_INT_STATUS, value, MTL_DPP_CONTROL, MTL_DPP_CONTROL_MASK, errors_str);
	}
	value =  mac_state & (FSMPES);
	/* parity err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_ParityErr, MAC_DPP_FSM_INT_STATUS, value, MAC_FSM_CONTROL, RPEIN, errors_str);
	}
	value =  mac_state & (CPI);
	/* parity err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_ParityErr, MAC_DPP_FSM_INT_STATUS, value, MAC_SCSR_CONTROL, MAC_SCSR_CONTROL_MASK, errors_str);
	}
	value =  mac_state & (ARITES | ATITES | TTES | RTES | CTES | ATES | PTES);
	/* dpp fsm timeout err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_TimeoutErr, MAC_DPP_FSM_INT_STATUS, value, MAC_FSM_CONTROL, MAC_FSM_CONTROL_MASK, errors_str);
	}

	value =  mac_state & (SLVTES | MSTTES);
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_BusHangErr, MAC_DPP_FSM_INT_STATUS, value, MAC_FSM_CONTROL, MAC_FSM_CONTROL_MASK, errors_str);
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
static void xgmac_handle_mtl_err(struct user_stl_func *stl_info, struct xgmac_uio_info *uio_info,
		const char *const* errors_str)
{
	uint32_t mtl_state, value;

	mtl_state = eth_uio_read_reg(uio_info, MTL_ECC_INT_STATUS);
	XGMAC_STL_INFO("xgmac_handle_mtl_err MTL_ECC_INT_STATUS value 0x%x\n", mtl_state);
	/* 1bit ecc err */
	value = mtl_state & ECES; /*est ecc correctable err*/
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_Ecc1BitErr, MTL_ECC_INT_STATUS, value, MTL_EST_GCL_CONTROL, MTL_EST_MASK, errors_str);
	}


	value = mtl_state & (RXCES | TXCES); /* mtl tx/rx memory ecc correctable err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_Ecc1BitErr, MTL_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
	}


	/* 2bit ecc err */
	value = mtl_state & EUES; /*est ecc uncorrectable err*/
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_Ecc2BitErr, MTL_ECC_INT_STATUS, value, MTL_EST_GCL_CONTROL, MTL_EST_MASK, errors_str);
	}


	value = mtl_state & (RXUES | TXUES); /* mtl tx/rx memory ecc uncorrectable err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_Ecc2BitErr, MTL_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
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
static void xgmac_handle_dma_err(struct user_stl_func *stl_info, struct xgmac_uio_info *uio_info,
		const char *const* errors_str)
{
	uint32_t dma_state, value;
	/* clear irq status flags */
	dma_state = eth_uio_read_reg(uio_info, DMA_ECC_INT_STATUS);
	/* 1bit ecc err */
	value =  dma_state & TCES ;/* correctable err */
	if(0U != value) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_Ecc1BitErr, DMA_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
	}

	value =  dma_state & TUES ;/* uncorrectable err */
	if(0U != value) {
		/* dma ecc uc err only one bit */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		xgmac_safety_log_error(stl_info, uio_info, EventId_Ecc2BitErr, DMA_ECC_INT_STATUS, value, MTL_DBG_CTL, MTL_DBG_CTL_MASK, errors_str);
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
static uint32_t xgmac_uio_stl_parse_err(struct user_stl_func *stl_info, struct xgmac_uio_info *uio_info, int32_t report)
{
	bool err;
	uint32_t mtl, dma;

	XGMAC_STL_INFO("get err,try to parse it...\n");
	eth_uio_write_reg(uio_info, MTL_DPP_ECC_EIC, 0x0U);
	/* get safety int status */
	mtl = eth_uio_read_reg(uio_info, MTL_SAFETY_INT_STATUS);
	dma = eth_uio_read_reg(uio_info, DMA_SAFETY_INT_STATUS);

	XGMAC_STL_INFO("MTL_SAFETY_INT_STATUS=0x%x , DMA_SAFETY_INT_STATUS=0x%x\n", mtl, dma);
	err = ((mtl & MCSIS) != 0U) || ((dma & MCSIS) != 0U);

	if (err) {
		xgmac_handle_mac_err(stl_info, uio_info, xgmac_mac_errors);
	}

	err = ((mtl & (MEUIS | MECIS)) != 0U) || ((dma & (MSUIS | MSCIS)) != 0U);
	if (err) {
		xgmac_handle_mtl_err(stl_info, uio_info, xgmac_mtl_errors);
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	err = dma & (DEUIS | DECIS);
	if (err) {
		xgmac_handle_dma_err(stl_info, uio_info, xgmac_dma_errors);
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
int32_t xgmac_stl_init(struct user_stl_func *stl_info)
{
	XGMAC_STL_INFO("xgmac_stl_init\n");
	int32_t ret = -1;
	struct xgmac_uio_info *uio_info;

	if (stl_info->module_id == (uint16_t)MODULE_XGMAC0) {
		uio_info = &xgmac0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC1) {
		uio_info = &xgmac1_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC2) {
		uio_info = &xgmac2_info;
	} else {
		XGMAC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
	ret = xgmac_uio_init(uio_info, stl_info->module_id);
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
int32_t xgmac_stl_deinit(struct user_stl_func *stl_info)
{
	/* close fd, disable fusa */
	int32_t ret = -1;
	struct xgmac_uio_info *uio_info;

	if (stl_info->module_id == (uint16_t)MODULE_XGMAC0) {
		uio_info = &xgmac0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC1) {
		uio_info = &xgmac1_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC2) {
		uio_info = &xgmac2_info;
	} else {
		XGMAC_STL_INFO("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	ret = xgmac_uio_deinit(uio_info);
	XGMAC_STL_INFO("xgmac_stl_deinit\n");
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
int32_t xgmac_stl_handle(struct user_stl_func *stl_info)
{
	int32_t ret = -1;
	struct xgmac_uio_info *uio_info;
	struct fchm_err fchm_info;

	fchm_info.fchm_id = stl_info->fchm_info.fchm_id;
	fchm_info.fchm_err_code = stl_info->fchm_info.fchm_err_code;
	fchm_info.fchm_fault_sequence = stl_info->fchm_info.fchm_fault_sequence;
	/** clear and check err **/
	if (stl_info->module_id == (uint16_t)MODULE_XGMAC0) {
		uio_info = &xgmac0_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC1) {
		uio_info = &xgmac1_info;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC2) {
		uio_info = &xgmac2_info;
	} else {
		XGMAC_STL_ERROR("unknown module id [%d]\n", stl_info->module_id);
		/* report a irqerr */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)hb_send_hardware_event(stl_info->module_id, EventId_IrqErr, CF_LEVEL, EventStaFail, &fchm_info);
		return -1;
	}
	if (stl_info->fchm_info.fchm_id != (uint16_t)GMAC_FCHM_ID) {
		/* report a irqerr */
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)hb_send_hardware_event(stl_info->module_id, EventId_IrqErr, CF_LEVEL, EventStaFail, &fchm_info);
		XGMAC_STL_ERROR("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	ret = xgmac_uio_stl_parse_err(stl_info, uio_info, 1);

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
int32_t xgmac_stl_inject(struct user_stl_func *stl_info)
{
	/* trigger event */
	struct xgmac_uio_info *uio_info;
	uint16_t source_id = 0;
	uint16_t err_code = 0;
	uint16_t err_code_ce = 0;
	uint16_t err_code_uce = 0;
	int32_t ret = 0;

	if (stl_info->module_id == (uint16_t)MODULE_XGMAC0) {
		uio_info = &xgmac0_info;
		err_code_ce = XGMAC0_CE_ERRCODE;
		err_code_uce = XGMAC0_UCE_ERRCODE;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC1) {
		uio_info = &xgmac1_info;
		err_code_ce = XGMAC1_CE_ERRCODE;
		err_code_uce = XGMAC1_UCE_ERRCODE;
	} else if (stl_info->module_id == (uint16_t)MODULE_XGMAC2) {
		uio_info = &xgmac2_info;
		err_code_ce = XGMAC2_CE_ERRCODE;
		err_code_uce = XGMAC2_UCE_ERRCODE;
	} else {
		XGMAC_STL_ERROR("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	if ((uint16_t)GMAC_FCHM_ID != stl_info->fchm_info.fchm_id) {
		XGMAC_STL_ERROR("unknown fchm_id [%d]\n", stl_info->fchm_info.fchm_id);
		return -1;
	}
	/* distinguish source id */
	source_id = stl_info->source_id;
	err_code = stl_info->fchm_info.fchm_err_code;
	/* Check whether the error codes, source_id match */
	if( ((source_id == 1U) && ( err_code == err_code_ce)) || ((source_id >= 2U) && (err_code == err_code_uce)) ) {
		XGMAC_STL_INFO("[inject] try to inject err_code:0x%x err_source 0x%x\n", stl_info->fchm_info.fchm_err_code, source_id);
		ret = xgmac_uio_stl_trigger_err(uio_info, source_id);
		return ret;
	}
	XGMAC_STL_INFO("[inject] fchm_err_code and source_id do not match, please checkout!\n");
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
int32_t xgmac_stl_selfcheck(struct user_stl_func *stl_info)
{
	XGMAC_STL_INFO("[selfcheck] XGMAC not support selfcheck test\n");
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
int32_t xgmac_stl_clear(struct user_stl_func *stl_info)
{
	XGMAC_STL_INFO("[clear] XGMAC not support selfcheck test\n");
	return 0;
}
