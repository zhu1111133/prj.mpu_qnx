/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HB_AUTO_TEST_H
#define HB_AUTO_TEST_H

#include <stdlib.h>
#include <stdio.h>
#include <xtensa/config/core.h>
#include <xtensa/xos.h>
#include <xtensa/xtutil.h>
#include "hb_hardware_cfg.h"
#include "hb_rpmsg_interface.h"
#include "driver/platform.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RPMASG_SIZE			(128)
#define MAX_RPMASG_SIZE			(240)

#define SW_L1INT_MASK	(XCHAL_INTLEVEL1_MASK & XCHAL_INTTYPE_MASK_SOFTWARE)
#define SW_L1INT_BIT	(SW_L1INT_MASK & -SW_L1INT_MASK)

#define TIMER_INTERVAL	(0x1423)
#define STACK_SIZE		(0x400 + XCHAL_TOTAL_SA_SIZE)

#define VDSP_LOG_TEST			"vdsp_log_test"
#define VDSP_ABNORMAL_LOG_TEST	"vdsp_abnormal_log_test"
#define VDSP_MEM_ALLOC_TEST		"vdsp_mem_alloc_test"
#define VDSP_LITEMMU_TEST		"vdsp_litemmu_test"
#define VDSP_BPU_TEST			"vdsp_bpu_test"
#define VDSP_SPINLOCK_TEST		"vdsp_spinlock_test"
#define VDSP_IDMA_TEST			"vdsp_idma_test"


#define AUTOTC_RESULT_ERR (-1)

#define THREAD_BASIC_TC (0)
#define THREAD_PRIORITY_TC (1)
#define CPULOAD_TC (2)
#define THREAD_STATE_TC (3)
#define THREAD_ID_TC (4)
#define TIMER_BASIC_TC (5)
#define TIMER_PERIOD_TC (6)
#define THREAD_SLEEP_TC (7)
#define TIMESTAMP_TC (8)
#define MUTEX_TC_1 (9)
#define MUTEX_TC_0 (10)
#define SEM_TC_1 (11)
#define SEM_TC_0 (12)
#define UART_INIT_TC (13)
#define UART_IDENIT_TC (14)
#define UART_GETPARAM_TC (15)
#define UART_PUTPARAM_TC (16)
#define UART_SEND_TC (17)
#define WDT_TIMEOUT_CONFIG_TC (18)
#define WDT_TIMEOUT_GET_TC (19)
#define WDT_TPOLL_TC (20)
#define WDT_SWITCH (21)
#define WDT_KICK (22)

extern uint64_t xos_system_cycles;
extern XosThread perf_test_tcb;

int32_t hb_test_start();
int32_t hb_test_stop();

void hb_auto_test_service(void);
int32_t hb_stresstest_start(void);
void hb_auto_test_service_bpu(void);

int32_t flip_ivp_test(rpmsg_handle *handle_test, int32_t *param);
int hb_dsp_flip(void *flip_spec, void *non, void *tm);
int32_t flip_stress_test(rpmsg_handle *handle_test, int32_t *param);
int32_t memstress_test(rpmsg_handle *handle_test, int32_t *param);

int32_t hb_mem_heap_initialize_test_param_check(void);
int32_t hb_mem_heap_initialize_test_flow_func(void);
int32_t hb_mem_heap_initialize_test_flow_exp(void);
int32_t hb_mem_heap_deinitialize_test_param_check(void);
int32_t hb_mem_heap_deinitialize_test_flow_func(void);
int32_t hb_mem_heap_deinitialize_test_flow_exp(void);
int32_t hb_mem_heap_alloc_test_param_check(void);
int32_t hb_mem_heap_alloc_test_flow_func(void);
int32_t hb_mem_heap_alloc_test_flow_exp(void);
int32_t hb_mem_heap_free_test_param_check(void);
int32_t hb_mem_heap_free_test_flow_func(void);
int32_t hb_mem_heap_free_test_flow_exp(void);
int32_t hb_mem_heap_free_test_flow_exp2(void);
int32_t hb_mem_heap_get_status_test_param_check(void);
int32_t hb_mem_heap_get_status_test_flow_func(void);
int32_t hb_mem_heap_get_status_test_flow_exp(void);
int32_t hb_mem_heap_allflow_func(void);
int32_t hb_mem_heap_allflow_exp(void);
int32_t hb_mem_heap_initialize_deinit_test_loop(void);
int32_t hb_mem_heap_alloc_free_test_loop(void);
int32_t hb_mem_heap_all_test_loop(void);
int32_t hb_mem_heap_multi_thread_test(void);

int32_t hb_mem_vdsp_acore_rpmsg_test1_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_mem_vdsp_acore_rpmsg_test2_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_mem_vdsp_acore_rpmsg_test3_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_mem_vdsp_acore_rpmsg_test4_func(rpmsg_handle *handle_test, int32_t *param);

int32_t hb_mem_rpmsg_vdsp_api_test_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_libipc_vdsp_api_test_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_libipcfhal_vdsp_api_test_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_msg_vdsp_api_test_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_libipcfhal_multi_thread_test_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_hwlock_test_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_trace_test_func(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_stl_test_func(rpmsg_handle *handle_test, int32_t *param);

int32_t XosCond_test(void);
int32_t XosBarrier_test(void);
int32_t exception_test_entry();
int32_t mutex_tc(void);
int32_t sem_tc(void);

int32_t hb_idma_init(void);
int32_t hb_idma_task_mode_add_then_sched_test();
int32_t hb_idma_task_mode_add_and_sched_test(void);
int32_t hb_idma_fixbuffer_add_and_sched_test();
int32_t hb_idma_fixbuffer_add_then_sched_test();
int32_t hb_idma_test_performance(void);
int32_t hb_mem_test_performance(rpmsg_handle *handle_test, int32_t *param);

int32_t thread_basic_tc();
int32_t thread_priority_tc();
int32_t cpuload_tc();
int32_t thread_state_tc();
int32_t thread_id_tc();
int32_t thread_clkfreq_tc(rpmsg_handle *handle_test, int32_t *param);
int32_t xos_interrupt_test(void);

int32_t timer_basic_tc();
int32_t timer_period_tc();
int32_t timer_period_change_tc(void);
int32_t thread_sleep_tc();
int32_t timestamp_tc();

int32_t hb_wdt_init_test(void);
int32_t hb_wdt_kick_test(void);
int32_t hb_wwdt_inject_test(void);
int32_t hb_wwdt_enable_test(void);
int32_t hb_wwdt_disable_test(void);

int32_t hb_cache_flush_test(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_cache_invalidate_test(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_cache_bypass_test(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_cache_through_test(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_cache_noop_test(rpmsg_handle *handle_test, int32_t *param);

int32_t hb_uart_getparam_test(void);
int32_t hb_uart_check_test(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_loglevel_check_test(rpmsg_handle *handle_test, int32_t *param);
int32_t hb_coredump_test(rpmsg_handle *handle_test, int32_t *param);

int32_t mpu_test(void);
int32_t smmu_test(rpmsg_handle *handle_test, int32_t *param);
int32_t excinfo_test(void);
int32_t mpu_test_cadence(void);
int32_t hb_getsystimes_test(rpmsg_handle *handle_test, int32_t *param);

int32_t uart_init_tc();
int32_t uart_deinit_tc();
int32_t uart_getparam_tc();
int32_t uart_putparam_tc(int32_t id);
int32_t uart_send_tc();
int32_t wdt_timeout_config_tc(uint32_t target_count);
int32_t wdt_timeout_get_tc();
int32_t wdt_poll();
int32_t wdt_switch(uint32_t on);
int32_t wdt_kick();
int32_t litemmu_tc();
int32_t bpu_tc_init();
int32_t bpu_tc_setfc();
int32_t bpu_tc_checkfc();
int32_t avl_id_tc();
int32_t all_cap_tc();
int32_t avl_cap_tc();
int32_t dual_bpu_tc();
int32_t idma_tc();
int32_t vdsp_log_test();
int32_t vdsp_abnormal_log_test();
int32_t hb_mem_alloc_test();
int32_t hb_litemmu_test();
int32_t hb_bpu_test();
int32_t idma_test();
int32_t vdsp_idma_test();
int32_t hb_vdsp_msg_test(rpmsg_handle *handle_test, int32_t *param);
int32_t fpMatrixMultiply128x128_F32_test();

static inline void writel(uint32_t value, uint32_t addr)
{
	*(volatile uint32_t *)(addr) = (value);
}

static inline uint32_t readl(const uint32_t addr)
{
	return (*(volatile uint32_t *)(addr));
}

#ifdef __cplusplus
}
#endif
#endif /* HB_VDSP_COREDUMP_H */
