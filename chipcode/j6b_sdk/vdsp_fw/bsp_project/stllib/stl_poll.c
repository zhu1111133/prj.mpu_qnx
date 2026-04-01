// Copyright (c) 2020-2021 by Cadence Design Systems Inc.  ALL RIGHTS RESERVED.
// These coded instructions, statements, and computer programs are the
// copyrighted works and confidential proprietary information of Cadence Design Systems Inc.
// They may not be modified, copied, reproduced, distributed, or disclosed to
// third parties in any manner, medium, or form, in whole or in part, without
// the prior written consent of Cadence Design Systems Inc.
//
// Uncertified Software Test Library
// STL Version RI-2021.7-STL.1
#include <xtensa/hal.h>
#include <xtensa/config/core-isa.h>
#include <xtensa/config/system.h>
#include <xtensa/xt_reftb.h>
#include <stl_utils.h>
#include <stdint.h>
#include <xtensa/tie/xt_timer.h>
#include <xtensa/xos.h>
#include "hb_rpmsg_interface.h"
#include "hb_vdsp_log.h"
#include "hb_hardware_cfg.h"
#include "rpmsg_lib_internal.h"
#include "platform.h"
#include "wwdt.h"
#include "stl_eventid.h"
#include <xtensa/tie/xt_ivpn_scalarfp.h>
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#include <xtensa/tie/xt_core.h>
#include <xtensa/core-macros.h>
#include <xtensa/tie/xt_prefetch.h>
#include <xtensa/tie/xt_mmu.h>
#endif

typedef enum stl_state {
	E_STL_STATE_STOPPED = 0,
	E_STL_STATE_RUNNING,
} stl_state_e;

struct diag_vdsp_info {
	uint16_t vdsp_id;
	uint16_t event_id;
};

struct stl_cxt {
	struct thread_cxt_s thread_cxt;
	enum stl_state state;
};

/**
 * @NO{S05E02C06U}
 * @ASIL{B}
 * @brief stl poll entry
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
static void stl_poll();

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define STL_REL_VERSION 0x00001510
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t dram0_test_buf[(XTSTL_DRAM0_BUF_BYTES/4)] __attribute__((aligned(XTSTL_DRAM0_BUF_BYTES), section(".dram0.data"))) = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t idma_ecc_enc_dram0_test_buf[(XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES/4)] __attribute__((aligned(XTSTL_IDMA_ECC_ENC_DRAM0_BUF_BYTES), section(".dram0.data"))) = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t dram1_test_buf[(XTSTL_DRAM1_BUF_BYTES/4)] __attribute__((aligned(XTSTL_DRAM1_BUF_BYTES), section(".dram1.data"))) = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t idma_ecc_enc_dram1_test_buf[(XTSTL_IDMA_ECC_ENC_DRAM1_BUF_BYTES/4)] __attribute__((aligned(XTSTL_IDMA_ECC_ENC_DRAM1_BUF_BYTES), section(".dram1.data"))) = {0};
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t iram0_test_buf[XCHAL_INST_FETCH_WIDTH/4] __attribute__((aligned(XCHAL_INST_FETCH_WIDTH), section(".iram0.text"))) = {0};
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t sysram_test_buf[STL_PIF_WIDTH/4] __attribute__((aligned(STL_PIF_WIDTH), section(".sram.data"))) = {0};
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t sysram_test_buf[STL_PIF_WIDTH/4] __attribute__((aligned(STL_PIF_WIDTH), section(".stl.noncached.data"))) = {0};
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t externint_ex_ops_en = 1; //L32EX/S32EX test enable passed to xtstl_externint()
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static uint32_t dcache_ways_test_buf[XTSTL_DCACHE_BUF_BYTES/4] __attribute__((aligned(XTSTL_DCACHE_BUF_BYTES), section(".sram.data"))) = {0};
static uint32_t icache_ways_test_buf[XTSTL_ICACHE_BUF_BYTES/4] __attribute__((aligned(XTSTL_ICACHE_BUF_BYTES/2), section(".sram.text"))) = {0};
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t idma_sram_buf[XTSTL_IDMA_SRAM_BUF_BYTES/4] __attribute__((aligned(XCHAL_IDMA_DATA_WIDTH), section(".noncached.data"))) = {0};
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t idma_sram_buf[XTSTL_IDMA_SRAM_BUF_BYTES/4] __attribute__((aligned(XCHAL_IDMA_DATA_WIDTH), section(".sram.data"))) = {0};
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t idma_dram0_buf[XTSTL_IDMA_DRAM_BUF_BYTES/4] __attribute__((aligned(XCHAL_DATA_WIDTH), section(".dram0.data"))) = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t idma_dram1_buf[XTSTL_IDMA_DRAM_BUF_BYTES/4] __attribute__((aligned(XCHAL_DATA_WIDTH), section(".dram1.data"))) = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t idma_poll_limit = 1500;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t regfile_ls_buf_dram0[STL_MAX_REGFILE_WIDTH/4] __attribute__((aligned(STL_MAX_REGFILE_WIDTH), section(".dram0.data"))) = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t regfile_ls_buf_dram1[STL_MAX_REGFILE_WIDTH/4] __attribute__((aligned(STL_MAX_REGFILE_WIDTH), section(".dram1.data"))) = {0};

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define TBEXIT (0xa3000)
volatile uint32_t _reftb_exit_location __attribute__((section(".stl.data"))) = 0;
#else
#define TBEXIT (0xcea7d000)
#endif

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
static uint32_t* mpu_dummy_pointer = (uint32_t *) 0xB3FFC000U;
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
static uint32_t* mpu_dummy_pointer = (uint32_t *) 0xF3FFC000U;
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static rpmsg_handle *stl_handle = NULL;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct stl_cxt g_stl_cxt = {
	.thread_cxt = {
		.th_name = "stl_poll",
		.stack_track = true,
		.prio = 7,
	},
	.state = E_STL_STATE_STOPPED,
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t stl_thread_func(void * arg, int32_t unused)
{
	int32_t ret = 0;

	DSP_INFO("STL thread started\n");

	wait_link_up();

	ret = hb_rpmsg_start_server("dcore%d_acore_diag_errcode", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL,0, &stl_handle);
	if(ret != 0)
		DSP_ERR("hb_rpmsg_start_server fail!,ret =%d\n",ret);

	ret = vdsp_server_ready(BOOT_COMPLETE_EVENT_MASK_BIT3);
	if (ret != VDSP_OK) {
		DSP_ERR("vdsp_server_ready acore_diag_errcode fail.\n");
		ret = hb_rpmsg_stop_server(stl_handle);
		if(ret != 0)
			DSP_ERR("hb_rpmsg_stop_server acore_diag_errcode fail!,ret =%d\n",ret);
		return ret;
	} else {
		DSP_INFO("vdsp_server_ready acore_diag_errcode success.\n");
	}

	stl_poll();

	return ret;
}

/**
 * @NO{S05E02C06I}
 * @ASIL{B}
 * @brief send diag msg via rpmsg
 *
 * @param[in] eventid: stl eventid
 *
 * @retval "0": successful
 * @retval "<0": send error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_diag_send_msg(enum stl_eventid eventid)
{
	int32_t ret;
	struct diag_vdsp_info vdsp_diag_msg;

	vdsp_diag_msg.vdsp_id = (uint16_t)xthal_get_prid();
	vdsp_diag_msg.event_id = (uint16_t)eventid;

	ret = hb_rpmsg_send(stl_handle, (char *)&vdsp_diag_msg, sizeof(vdsp_diag_msg));
	if(ret < 0){
		DSP_ERR("stl message send fail,ret is %d\n",ret);
		return ret;
	}

	return 0;
}

static int hb_stl_wwdt_keyreg_check()
{
	return (0 == hb_wwdt_keyreg_check()) ? XTSTL_PASS : XTSTL_FAIL;
}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static __attribute__((noinline, optnone)) int hb_xtstl_vec_reg_csrparity()
{
	int64_t val = 0;
	xb_int64 v = IVP_LSN_4X64_I(&val, 0);
	return xtstl_vec_reg_csrparity();
}
#endif

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static void stl_loop()
{
	int32_t i = 0;
#define STL_CASE_BEFORE_INTR_0()           \
	uint32_t ps;                           \
	(void)xos_preemption_disable();        \
	ps = xos_disable_interrupts()
#define STL_CASE_AFTER_INTR_0()            \
	xos_restore_interrupts(ps);            \
	(void)xos_preemption_enable()
#define STL_CASE_BEFORE_INTR_1()
#define STL_CASE_AFTER_INTR_1()
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define STL_CASE_BEFORE_INTR(n) STL_CASE_BEFORE_INTR_##n()
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define STL_CASE_AFTER_INTR(n) STL_CASE_AFTER_INTR_##n()

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define STL_CASE(interruptible, case_expr, _stl_eventid)             \
	do {                                                             \
		int case_ret = 0;                                            \
		uint32_t count_start, count_end;                             \
		count_start = XT_RSR_CCOUNT();                               \
		STL_CASE_BEFORE_INTR(interruptible);                         \
		case_ret = (case_expr);                                      \
		STL_CASE_AFTER_INTR(interruptible);                          \
		count_end = XT_RSR_CCOUNT();                                 \
		if (XTSTL_PASS != case_ret) {                                \
			DSP_ERR("STL Failed: " #case_expr " 0x%x\n", case_ret);  \
			int send_ret = vdsp_diag_send_msg(_stl_eventid);         \
			if (send_ret != 0) {                                     \
				DSP_ERR("stl diag rpmsg send fail, ret is %d, stl_eventid:%d\n", \
					send_ret, (_stl_eventid));                       \
			}                                                        \
		}                                                            \
		DSP_DBG("STL CASE[%02d]: count cost:%6d %s\n", ++i, count_end - count_start, #case_expr); \
	} while(0)                                                       \

	STL_CASE(1, xtstl_win_rot(), EventIdXtstl_winrotErr);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	STL_CASE(0, xtstl_icache_ways(icache_ways_test_buf), EventIdXtstl_icachewaysErr);
#else
	STL_CASE(0, xtstl_icache_ways(), EventIdXtstl_icachewaysErr);
#endif
#if 0
	// Those testcase will trigger corrected ecc error 16
	STL_CASE(0, xtstl_icache_prot_iram0(), EventIdXtstl_icacheprotiram0Err);
	STL_CASE(0, xtstl_itag_prot_iram0(), EventIdXtstl_itagprotiram0Err);
	STL_CASE(0, xtstl_dcache_ways(), EventIdXtstl_dcachewaysErr);
	STL_CASE(0, xtstl_iram_prot(iram0_test_buf), EventIdXtstl_iramprotErr);
	STL_CASE(0, xtstl_dcacheb0_prot(), EventIdXtstl_dcacheb0protErr);
	STL_CASE(0, xtstl_dcacheb1_prot(), EventIdXtstl_dcacheb1protErr);
	STL_CASE(0, xtstl_dtag_prot(), EventIdXtstl_dtagprotErr);
	STL_CASE(0, xtstl_dram_prot(dram0_test_buf, XTSTL_DRAM0_BUF_BYTES), EventIdXtstl_dramprot0Err);
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	STL_CASE(0, xtstl_loadstore(dram0_test_buf), EventIdXtstl_loadstore0Err);
#else
	STL_CASE(1, xtstl_loadstore(dram0_test_buf), EventIdXtstl_loadstore0Err);
#endif
	STL_CASE(1, xtstl_sg(dram0_test_buf), EventIdXtstl_sg0Err);
	STL_CASE(0, xtstl_sg_ecc_enc(dram0_test_buf), EventIdXtstl_sgeccenc0Err);
#if 0
	// This testcase will trigger corrected ecc error 16
	STL_CASE(0, xtstl_dram_prot(dram1_test_buf, XTSTL_DRAM1_BUF_BYTES), EventIdXtstl_dramprot1Err);
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	STL_CASE(0, xtstl_loadstore(dram1_test_buf), EventIdXtstl_loadstore1Err);
#else
	STL_CASE(1, xtstl_loadstore(dram1_test_buf), EventIdXtstl_loadstore1Err);
#endif
	STL_CASE(1, xtstl_sg(dram1_test_buf), EventIdXtstl_sg1Err);
	STL_CASE(0, xtstl_sg_ecc_enc(dram1_test_buf), EventIdXtstl_sgeccenc1Err);
	STL_CASE(0, xtstl_externint(sysram_test_buf, externint_ex_ops_en), EventIdXtstl_externintErr);
	STL_CASE(1, xtstl_instfetch(), EventIdXtstl_instfetchErr);
	STL_CASE(0, xtstl_sr(), EventIdXtstl_srErr);
	STL_CASE(0, xtstl_er(), EventIdXtstl_erErr);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	STL_CASE(1, xtstl_iram_loadstore(iram0_test_buf), EventIdXtstl_iramloadstoreErr);
	STL_CASE(1, xtstl_iram0_l32r(), EventIdXtstl_iram0l32rErr);
#endif
	STL_CASE(1, xtstl_regfile_loadstore(regfile_ls_buf_dram0), EventIdXtstl_regfileloadstore0Err);
	STL_CASE(1, xtstl_regfile_loadstore(regfile_ls_buf_dram1), EventIdXtstl_regfileloadstore1Err);
#if 0
	STL_CASE(1, xtstl_idma(idma_sram_buf, idma_dram0_buf), EventIdXtstl_idma0Err);
	STL_CASE(0, xtstl_idma_ecc_enc(idma_ecc_enc_dram0_test_buf, idma_poll_limit), EventIdXtstl_idmaeccenc0Err);
	STL_CASE(1, xtstl_idma(idma_sram_buf, idma_dram1_buf), EventIdXtstl_idma1Err);
	STL_CASE(0, xtstl_idma_ecc_enc(idma_ecc_enc_dram1_test_buf, idma_poll_limit), EventIdXtstl_idmaeccenc1Err);
#else
	UNUSED(idma_poll_limit);
#endif
	STL_CASE(0, xtstl_mpu(), EventIdXtstl_mpuErr);
	STL_CASE(0, xtstl_mpu_entry(mpu_dummy_pointer), EventIdXtstl_mpuentryErr);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t dataIndex = 0;
	STL_CASE(1, xtstl_dsp_vq8_all_noDspOpts(dataIndex), EventIdXtstl_dspvq8allnoDspOptsErr);
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	STL_CASE(0, xtstl_ar_reg_csrparity(), EventIdXtstl_ar_reg_csrparityErr);
	STL_CASE(0, hb_xtstl_vec_reg_csrparity(), EventIdXtstl_vec_reg_csrparityErr);
#endif
	STL_CASE(0, xtstl_csrparity(), EventIdXtstl_csrparityErr);
	STL_CASE(0, xtstl_wwdt(), EventIdXtstl_wwdtErr);
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	STL_CASE(1, hb_stl_wwdt_keyreg_check(), EventIdXtstl_hbwwdtkeyregcheckErr);
}

static void stl_poll()
{
	uint32_t ccount1, ccount2;

	DSP_INFO("%s: entry.\n", __func__);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	int32_t ret = 0;
	if(STL_REL_VERSION != xtstl_version()){
		DSP_ERR("STL Failed : xtstl_version expect[0x%x] != actual[0x%x]\n", STL_REL_VERSION, xtstl_version());
		ret = vdsp_diag_send_msg(EventIdXtstl_versionErr);
		if (ret != 0) {
			DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_versionErr);
		}
	}
#endif
#ifdef CONFIG_J6X_SPARKLER
	//once
#else
	while ((hb_is_thread_stop() != 1) && (g_stl_cxt.state == E_STL_STATE_RUNNING))
#endif
	{
		ccount1 = XT_RSR_CCOUNT();

#ifdef CONFIG_J6X_SPARKLER
		// // Initialize WWDT
		uint32_t wwdt_bound_reg_val = 0xafffffff;
		uint32_t wwdt_bound_reg_addr = 0x00100808;
		XT_WER(wwdt_bound_reg_val, wwdt_bound_reg_addr);
		uint32_t wwdt_init_reg_val = 0xdfffffff;
		uint32_t wwdt_init_reg_addr = 0x00100804;
		XT_WER(wwdt_init_reg_val, wwdt_init_reg_addr);
#endif
		// set_testbench_exit_location((unsigned int *)TBEXIT);
#if 1
		stl_loop();
#else
		int32_t ret = 0;
		int32_t result = 0;
		uint32_t ps;

		(void)xos_preemption_disable();
		ps = xos_disable_interrupts();

		result = xtstl_win_rot();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_win_rot 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_winrotErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_winrotErr);
			}
		}

		result = xtstl_icache_ways();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_icache_ways 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_icachewaysErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_icachewaysErr);
			}
		}

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_icache_prot_iram0();
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_icache_prot_iram0 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_icacheprotiram0Err);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_icacheprotiram0Err);
		// 	}
		// }

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_itag_prot_iram0();
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_itag_prot_iram0 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_itagprotiram0Err);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_itagprotiram0Err);
		// 	}
		// }

		// This testcase will cause cannot trigger interrupt to acore
		// result = xtstl_dcache_ways();
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_dcache_ways 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_dcachewaysErr);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_dcachewaysErr);
		// 	}
		// }

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_iram_prot(iram0_test_buf);
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_iram_prot 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_iramprotErr);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_iramprotErr);
		// 	}
		// }

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_dcacheb0_prot();
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_dcacheb0_prot 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_dcacheb0protErr);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_dcacheb0protErr);
		// 	}
		// }

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_dcacheb1_prot();
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_dcacheb1_prot 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_dcacheb1protErr);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_dcacheb1protErr);
		// 	}
		// }

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_dtag_prot();
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_dtag_prot 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_dtagprotErr);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_dtagprotErr);
		// 	}
		// }

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_dram_prot(dram0_test_buf, XTSTL_DRAM0_BUF_BYTES);
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_dram_prot 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_dramprot0Err);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_dramprot0Err);
		// 	}
		// }

		result = xtstl_loadstore(dram0_test_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_loadstore 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_loadstore0Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_loadstore0Err);
			}
		}

		result = xtstl_sg(dram0_test_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_sg 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_sg0Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_sg0Err);
			}
		}

		result = xtstl_sg_ecc_enc(dram0_test_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_sg_ecc_enc 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_sgeccenc0Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_sgeccenc0Err);
			}
		}

		// This testcase will trigger corrected ecc error 16
		// result = xtstl_dram_prot(dram1_test_buf, XTSTL_DRAM1_BUF_BYTES);
		// if(XTSTL_PASS != result) {
		// 	DSP_ERR("STL Failed : xtstl_dram_prot 0x%x\n", result);
		// 	ret = vdsp_diag_send_msg(EventIdXtstl_dramprot1Err);
		// 	if (ret != 0) {
		// 		DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_dramprot1Err);
		// 	}
		// }

		result = xtstl_loadstore(dram1_test_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_loadstore 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_loadstore1Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_loadstore1Err);
			}
		}

		result = xtstl_sg(dram1_test_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_sg 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_sg1Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_sg1Err);
			}
		}

		result = xtstl_sg_ecc_enc(dram1_test_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_sg_ecc_enc 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_sgeccenc1Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_sgeccenc1Err);
			}
		}

		result = xtstl_externint(sysram_test_buf, externint_ex_ops_en);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_externint 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_externintErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_externintErr);
			}
		}

		result = xtstl_instfetch();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_instfetch 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_instfetchErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_instfetchErr);
			}
		}

		result = xtstl_sr();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_sr 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_srErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_srErr);
			}
		}

		result = xtstl_er();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_er 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_erErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_erErr);
			}
		}

		result = xtstl_iram_loadstore(iram0_test_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_iram_loadstore 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_iramloadstoreErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_iramloadstoreErr);
			}
		}

		result = xtstl_iram0_l32r();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_iram0_l32r 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_iram0l32rErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_iram0l32rErr);
			}
		}

		result = xtstl_regfile_loadstore(regfile_ls_buf_dram0);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_regfile_loadstore 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_regfileloadstore0Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_regfileloadstore0Err);
			}
		}

		result = xtstl_regfile_loadstore(regfile_ls_buf_dram1);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_regfile_loadstore 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_regfileloadstore1Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_regfileloadstore1Err);
			}
		}
#if 0
		DSP_DBG("xtstl_idma idma_sram_buf-0x%x idma_dram0_buf-0x%x idma_dram1_buf-0x%x.\n", idma_sram_buf, idma_dram0_buf, idma_dram1_buf);
		result = xtstl_idma(idma_sram_buf, idma_dram0_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_idma dram0 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_idma0Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_idma0Err);
			}
		}

		result = xtstl_idma_ecc_enc(idma_ecc_enc_dram0_test_buf, idma_poll_limit);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_idma_ecc_enc dram0 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_idmaeccenc0Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_idmaeccenc0Err);
			}
		}

		result = xtstl_idma(idma_sram_buf, idma_dram1_buf);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_idma dram1 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_idma1Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_idma1Err);
			}
		}

		result = xtstl_idma_ecc_enc(idma_ecc_enc_dram1_test_buf, idma_poll_limit);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_idma_ecc_enc dram1 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_idmaeccenc1Err);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_idmaeccenc1Err);
			}
		}
#endif
		result = xtstl_mpu();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_mpu 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_mpuErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_mpuErr);
			}
		}

		result = xtstl_mpu_entry(mpu_dummy_pointer);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_mpu_entry 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_mpuentryErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_mpuentryErr);
			}
		}

		uint32_t dataIndex = 0;
		result = xtstl_dsp_vq8_all_noDspOpts(dataIndex);
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_dsp_vq8_all_noDspOpts 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_dspvq8allnoDspOptsErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_dspvq8allnoDspOptsErr);
			}
		}

		result = xtstl_csrparity();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_csrparity 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_csrparityErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_csrparityErr);
			}
		}

#ifdef CONFIG_J6X_SPARKLER
		result = xtstl_wwdt();
		if(XTSTL_PASS != result) {
			DSP_ERR("STL Failed : xtstl_wwdt 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_wwdtErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_wwdtErr);
			}
		}
#endif
		xos_restore_interrupts(ps);
		(void)xos_preemption_enable();

		result = hb_wwdt_keyreg_check();
		if(0 != result) {
			DSP_ERR("STL Failed : hb_wwdt_keyreg_check 0x%x\n", result);
			ret = vdsp_diag_send_msg(EventIdXtstl_hbwwdtkeyregcheckErr);
			if (ret != 0) {
				DSP_ERR("stl diag rpmsg send fail,ret is %d,event id %d\n", ret, EventIdXtstl_hbwwdtkeyregcheckErr);
			}
		}
#endif
		ccount2 = XT_RSR_CCOUNT();
		DSP_DBG("%s: STL Passed ALL cnt=%d, ccount1=%d, ccount2=%d.\n", __func__, ccount2-ccount1, ccount1, ccount2);

		xos_thread_sleep_msec(STL_THREAD_TEST_PERIOD);
	}
	DSP_INFO("%s: exit.\n", __func__);
}

int32_t xtlx_correctecc_injection(char *recvbuf)
{
	DSP_INFO("%s: run %s.\n", __func__, recvbuf);

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	xtstl_icache_prot_noncached();
#else
	xtstl_icache_prot_iram0();
#endif
	// xtstl_itag_prot_iram0();
	// xtstl_dcache_ways();
	// xtstl_iram_prot(iram0_test_buf);
	// xtstl_dcacheb0_prot();
	// xtstl_dcacheb1_prot();
	// xtstl_dtag_prot();
	// xtstl_dram_prot(dram0_test_buf, XTSTL_DRAM0_BUF_BYTES);
	// xtstl_dram_prot(dram1_test_buf, XTSTL_DRAM1_BUF_BYTES);

	return 0;
}

int32_t xtlx_arithmetic_injection(char *recvbuf)
{
	DSP_INFO("%s: run %s.\n", __func__, recvbuf);

	const float testa = 8.0f;
	float testb, testc;
	unsigned int fcr, fsr;
	int my_procid = XT_RSR_PRID();
	DSP_INFO("my_procid:%d\n", my_procid);
	DSP_INFO("arithmetic error test\n");
	fcr = XT_RUR_FCR();
	fcr |= (0x1u << 5u);
	XT_WUR_FCR(fcr);

	fcr = XT_RUR_FCR();
	DSP_INFO("fcr:0x%x\n", fcr);

	testb = 0.0f;
	testc = testa / testb;
	DSP_INFO("testc:%f\n", testc);

	fsr = XT_RUR_FSR();
	DSP_INFO("fsr:0x%x\n", fsr);

	return 0;
}

// intent to trigger a FUSA(PFatalError/double_exception_error),
// and only work for debug(VDSP_BTYPE=debug make) build
int32_t hb_stl_inject_pfatal()
{
	int a = 1;
	static int b = 0;
	int c = a/b;
	UNUSED(c);

	return 0;
}

int32_t hb_stl_start()
{
	int32_t ret;

	if (g_stl_cxt.thread_cxt.stack_track) {
		hb_enable_stack_track(g_stl_cxt.thread_cxt.stack, sizeof(g_stl_cxt.thread_cxt.stack));
	}

	g_stl_cxt.state = E_STL_STATE_RUNNING;

	ret = xos_thread_create(&g_stl_cxt.thread_cxt.th, XOS_NULL, stl_thread_func, XOS_NULL, g_stl_cxt.thread_cxt.th_name,
		g_stl_cxt.thread_cxt.stack, sizeof(g_stl_cxt.thread_cxt.stack),
		g_stl_cxt.thread_cxt.prio, XOS_NULL, 0);

	return ret;
}

int32_t hb_stl_stop()
{
	int32_t ret = 0;
	int32_t th_ec = XOS_OK;

	if (g_stl_cxt.state != E_STL_STATE_RUNNING) {
		return 0;
	}

	g_stl_cxt.state = E_STL_STATE_STOPPED;

	ret = xos_thread_join(&g_stl_cxt.thread_cxt.th, &th_ec);
	if (ret != XOS_OK) {
		DSP_WARN("stl thread join failed ret:%d and ec:%d\n", ret, th_ec);
	}

	xos_thread_delete(&g_stl_cxt.thread_cxt.th);
	if (ret != XOS_OK) {
		DSP_WARN("stl thread delete failed ret:%d\n", ret);
	}

	return ret;
}
