// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2016-2020, Linaro Limited
 */

#include <console.h>
#include <drivers/gic.h>
#include <drivers/ns16550.h>
#include <kernel/boot.h>
#include <kernel/panic.h>
#include <kernel/tee_common_otp.h>
#include <mm/core_memprot.h>
#include <platform_config.h>
#include <stdint.h>
#include "log/optee_log.h"
#ifndef CFG_USE_MINI_HSM
#include <hsm_km_drv.h>
#include <hsm_crypto_drv.h>
#endif

static struct gic_data gic3_data __nex_bss;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ns16550_data console_data __nex_bss;

//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_NSEC, CONSOLE_UART_BASE, CONSOLE_UART_SIZE);
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_SEC, IPC0_BASE, IPC0_SIZE);
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_SEC, IPC1_BASE, IPC1_SIZE);

#ifdef DRAM_BASE
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_ddr(DRAM_BASE, DRAM_SIZE);
#endif

//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_SEC, GICD_BASE, GIC_DIST_REG_SIZE);
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_SEC, GICC_BASE, GIC_DIST_REG_SIZE);

//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_SEC, TEE_LOG_START, TEE_LOG_SIZE);

//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_SEC, HSM_LOG_BUF_BASE, HSM_LOG_BUF_SIZE);

//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
register_phys_mem(MEM_AREA_IO_SEC, HSM_LOG_V1_BUF_BASE, HSM_LOG_V1_BUF_SIZE);

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void main_init_gic(void)
{
	DMSG("main_init_gic begin\n");

	/* On ARMv8, GIC configuration is initialized in ARM-TF */
	gic_init_base_addr(&gic3_data, GIC_BASE + GICC_OFFSET,
			   GIC_BASE + GICD_OFFSET);
	itr_init(&gic3_data.chip);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void itr_core_handler(void)
{
	gic_it_handle(&gic3_data);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void console_init(void)
{
	ns16550_init(&console_data, CONSOLE_UART_BASE, IO_WIDTH_U32, 2);
	register_serial_console(&console_data.chip);
}

static TEE_Result optee_log(void)
{
#ifdef CFG_OPTEELOG
	optee_log_init(TEE_LOG_START, TEE_LOG_SIZE);
#endif
	return TEE_SUCCESS;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result tee_otp_get_hw_unique_key(struct tee_hw_unique_key *hwkey)
{
	TEE_Result res;
	if (hwkey == NULL) {
		EMSG("HUK generation failed, hwkey structure is NULL");
		return TEE_ERROR_BAD_PARAMETERS;
	}

#ifndef CFG_USE_MINI_HSM
	res = hsm_check_ipc_ready();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEE_SUCCESS) {
		EMSG("ipc not ready\n");
		memset(hwkey, 0, sizeof(struct tee_hw_unique_key));
		res = TEE_SUCCESS;
	}
	else {
		res = hsm_km_get_unique_key(hwkey);
	}
#else
	memset(hwkey, 0, sizeof(struct tee_hw_unique_key));
	res = TEE_SUCCESS;
#endif

	return res;
}

early_init(optee_log);
