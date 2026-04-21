/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <assert.h>
#include <stdio.h>
#include <sys/time.h>
#include <string.h>
#include <xtensa/xos.h>
#include <xtensa/xtruntime.h>
#include "heartbeat/heartbeat.h"
#include "hb_vdsp_log.h"
#include "hb_rpmsg_interface.h"
#include "hb_vdsp_common.h"
#include "hb_mem_allocator.h"
#include "hb_mem_mgr.h"
#include "hb_hardware_cfg.h"
#include "hb_hwspinlock.h"
#include "hb_time_sync.h"
#include "hb_vdsp_msg.h"
#include "ns16550.h"
#include "coredump.h"
#include "hb_mbox.h"
#include "rpmsg_lite.h"
#include "ipc_os.h"
#include "ipcf_hal.h"
#include "ipc_shm.h"
#include "watchdog.h"
#include "stl_utils.h"
#include "devcontrol.h"
#include "dsp_log.h"
#include "platform.h"
#include "trace.h"

#define EXIT_CODE					(0x0a0a0505)
#define INVALID_PARAM				(-1)

#define HD							"  stack%%use"
#define LN							" -----------"

#define MESSAGE_LEN					(64)

#define TRACE_THREAD_NAME			"traceT"
#define TRACE_THREAD_PRIO			(7)

#define VDSP_BOOTARGS_SIZE (512U)
#define VDSP_BOOTDATA_MAGIC (0xCCDDEEFFU)

struct vdsp_boot_data {
	/*
	 * Modifications to global variables within the __memmap_init function will be optimized by the compiler
	 * and volatile must be used.
	 */
	volatile uint32_t magic_code;
	uint32_t version;
	uint8_t boot_args[VDSP_BOOTARGS_SIZE];
	timesync_event ts;
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static XosThread trace_thread_tcb;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint8_t trace_thread_stack[HB_THREAD_STACK_SIZE_1] __attribute__((aligned(8)));
static uint32_t running_state = 0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t g_vdsp_thread_stop = 0;

static struct vdsp_boot_data boot_data = {0x0, 0x01};

typedef int32_t (*devcontrol_func)(char *);

struct devcontrol_st
{
	char *devcontrol_name;
	devcontrol_func devcontrol_cb;
};
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_platform_init(void)
{
	int32_t ret = 0;
	uint32_t i = 0U;

	ret = hb_hwspinlock_init();
	if (ret < 0) {
		DSP_ERR("hb_hwspinlock_init fail.\n");
		return VDSP_ERR_FAULT;
	}

	ret = vdsp_server_wait_inited();
	if (ret != VDSP_OK) {
		DSP_ERR("vdsp_server_wait_inited fail.\n");
		return VDSP_ERR_FAULT;
	}

	//hb_wdt_on must run before xos_start_system_timer
	ret = hb_wdt_on();
	if (ret < 0) {
		DSP_ERR("hb_wdt_on fail.\n");
		return VDSP_ERR_FAULT;
	}

	//use timer0 as systemtimer; 10ms a tick
	xos_start_system_timer(0, TICK_CYCLES);

	xtos_memep_initrams();

	// Initialize the memory manager
	for (i = 0; i < (uint32_t)HB_MEMORY_HEAP_MAX; i++) {
		memset(&hb_heap_manager[i], 0x00, sizeof(hb_heap_manager[0]));
		xos_mutex_create(&hb_heap_manager[i].mem_lock, 0, 0);
	}

	//for abnormal exiting
	mbox_deconfig_chan_boot();
	mbox_deconfig_chan_rpmsg();
	mbox_deconfig_chan_log();
	mbox_deconfig_chan_ipc();
	for (i = 0; i < sizeof(g_ipc_plat_dev)/sizeof(g_ipc_plat_dev[0]); i++) {
		ret = hb_ipc_probe(&g_ipc_plat_dev[i]);
		if (ret < 0) {
			DSP_ERR("hb_ipc_probe %d instance fail.\n", i);
			return VDSP_ERR_FAULT;
		}
	}

	ret = hb_mbox_init();
	if (ret < 0) {
		DSP_ERR("hb_mbox_init fail.\n");
		return VDSP_ERR_FAULT;
	}

	mbox_config_chan_boot();
	mbox_config_chan_log();

	ret = rpmsg_lib_init();
	if(ret != 0) {
		DSP_ERR("rpmsg_lib_init fail.\n");
		return VDSP_ERR_FAULT;
	}

	ret = ipcfhal_init();
	if(ret != 0) {
		DSP_ERR("ipcfhal_init fail.\n");
		return VDSP_ERR_FAULT;
	}

	if (vdsp_get_msg_state() == MSG_MODE_ON) {
		ret = vdsp_msg_ctx_init();
		if (ret < 0) {
			DSP_ERR("vdsp_msg_ctx_init fail with ret:%d\n", ret);
			return VDSP_ERR_FAULT;
		}
	}

	DSP_INFO("msg_mode: %d\n", vdsp_get_msg_state());

	ret = hb_vdsp_reg_interrupt_for_waiti();
	if(ret != 0) {
		DSP_ERR("hb_vdsp_reg_interrupt_for_waiti fail.\n");
		return VDSP_ERR_FAULT;
	}

	hb_enable_coredump();

#ifdef CONFIG_PLATFORM_INIT_BUILTIN_THREADS
	ret = devctl_start();
	if (ret != 0) {
		DSP_ERR("devctl_start fail with ret:%d\n", ret);
		return VDSP_ERR_FAULT;
	}

	ret = hb_stl_start();
	if (ret != 0) {
		DSP_ERR("hb_stl_start fail with ret:%d\n", ret);
		return VDSP_ERR_FAULT;
	}
#endif

	DSP_INFO("--------WELCOME VDSP%d START---------\n", xthal_get_prid());

	return ret;
}

static int32_t exit_handler(int32_t exitcode)
{
	return exitcode;
}

static int32_t hb_xos_tiny_printf(void * arg, const char * fmt, ...)
{
	int32_t n;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ap;

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ap, fmt); /*PRQA S 5140*/
	n = vprintf(fmt, ap);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(ap);

	return n;
}

/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief dump threads info
 *
 * @data_read xos_all_threads
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void hb_xos_display_threads(void * arg, XosPrintFunc * print_fn)
{
	XosThread *    thread;
#if XOS_OPT_STATS
	XosThreadStats stats = {
		.thread           = NULL,
		.cpu_pct          = 0,
		.normal_switches  = 0,
		.preempt_switches = 0,
		.cycle_count      = 0
	};
#endif

	int32_t  n  = 0;

	(*print_fn)(arg, "THREAD TCB   Name      Pri     WakeV       StackBase-StackEnd  "HD"   State   cycle count   "
		"normal_switches/preempt_switches\n");
	(*print_fn)(arg,   "---------- ---------- ----- -----------  ----------------------"LN" ------- ------------- "
		"----------------------------------\n");
	for (thread = xos_all_threads; thread != XOS_NULL; thread = thread->all_next) {
		(*print_fn)(arg, "0x%8x %-10s %d(%2d) 0x%8x   0x%08x..0x%08x",
				thread,
				thread->name,
				thread->base_priority, thread->curr_priority,
				thread->wake_value,
				thread->stack_base, thread->stack_end);

		// See how deep the stack seems to have went, according to pattern saved in stack:
		{
			uint32_t s;
			int32_t stack_size;
			int32_t percent_use;
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
			for (s = (((uint32_t)thread->stack_base + 3U) & ~0x3U); s < (uint32_t)thread->stack_end; s += 4U) {
				if ((*(uint32_t*)s) != XOS_STACK_CHECKVAL) {
					break;
				}
			}
			// Assume stack always smaller than 20 MB (2GB / 100):
			stack_size = thread->stack_end - thread->stack_base;
			if (stack_size == 0) {
				(*print_fn)(arg, "   -------");
			}
			else {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
				percent_use = ((((uint32_t)thread->stack_end - s) * 100U) + (stack_size/2)) / stack_size;
				(*print_fn)(arg, " %8d%%", percent_use);
			}
		}

		(*print_fn)(arg, " %8s", thread->ready ?
			((thread == xos_curr_threadptr) ? "running" : "ready") : thread->block_cause);

#if XOS_OPT_STATS
		xos_thread_get_stats(thread, &stats);
		(*print_fn)(arg, " %12llu  %20d/%d",
			stats.cycle_count, stats.normal_switches, stats.preempt_switches);
#endif
		(*print_fn)(arg, "\n");
		n++;
	}

	(*print_fn)(arg, "(%d threads)\n", n);
}

/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief dump threads info cycling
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
static int32_t cycle_check(void * arg, int32_t unused)
{
	const int32_t countMax = 32;
	int32_t  count = countMax;
	XosThreadStats stats[countMax];
	int32_t  i;
	uint32_t ps;

	while (running_state != 0U && hb_is_thread_stop() != 1) {
		ps= xos_disable_interrupts();
		DSP_INFO("\nDSP%d Status----------\n", xthal_get_prid());
		hb_xos_display_threads(NULL, &hb_xos_tiny_printf);
		if (XOS_ERR_INVALID_PARAMETER == xos_get_cpu_load(stats, &count, 0)) {
			DSP_ERR("xos_get_cpu_load fail due to invalid paramerter\n");
			break;
		}
		DSP_INFO("THREAD NAME   CPU LOAD\n");
		DSP_INFO("------------  ----------\n");
		for (i = 0; i < count; i++) {
			DSP_INFO("%-10s      %d %%\n",
				stats[i].thread == XOS_THD_STATS_INTR ? "intr" : xos_thread_get_name(stats[i].thread),
				stats[i].cpu_pct);
		}
		DSP_INFO("\n");
		DSP_INFO("\n");
		xos_restore_interrupts(ps);
		xos_thread_sleep_msec(3000);
	}

	xos_thread_exit(EXIT_CODE);

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_is_thread_stop(void)
{
	return g_vdsp_thread_stop;
}

static int32_t dsp_sleep(char *recvbuf)
{
	int32_t ret = VDSP_OK, i = 0;

	//1. deinit all tasks
	g_vdsp_thread_stop = 1;

	//no used, must disable wwdt in acore
	// hb_wdt_off();

	DSP_INFO("vdsp will enter sleep\n");
	if (vdsp_get_msg_state() == MSG_MODE_ON) {
		vdsp_msg_ctx_deinit();
	}
	ipcfhal_deinit();
	rpmsg_lib_deinit();

	for (i = 0; i < sizeof(g_ipc_plat_dev)/sizeof(g_ipc_plat_dev[0]); i++) {
		ret = hb_ipc_remove(&g_ipc_plat_dev[i]);
		if (ret < 0) {
			DSP_ERR("hb_ipc_remove %d instance fail.\n", i);
		}
	}

	mbox_deconfig_chan_boot();
	mbox_deconfig_chan_rpmsg();
	mbox_deconfig_chan_log();
	mbox_deconfig_chan_ipc();
	hb_mbox_deinit();

#ifdef CONFIG_PLATFORM_INIT_BUILTIN_THREADS
	hb_stl_stop();
#else
	//wait stl thread exit
	xos_thread_sleep_msec(STL_THREAD_TEST_PERIOD);
#endif
	//todo : wait all threads exit, then hb_hwspinlock_deinit
	//hb_hwspinlock_deinit();

	xthal_icache_all_invalidate();
	xthal_dcache_all_writeback_inv();

#if !defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	//2. trigger a interrupt from host core
	//change interrupt to nmi
	xthal_interrupt_make_nmi(CPU_TRIG_VDSP_INTERRUPT0);
#else
	// SIGIB trigger vdsp intr type is nmi and no need xthal_interrupt_make_nmi
#endif

	DSP_INFO("%s trigger an interrupt start.\n", __func__);
	hb_vdsp_reginter_trig(CPU_TRIG_VDSP_INTERRUPT0);
	DSP_UART_OUT("%s trigger an interrupt end.\n", __func__);

	//3. waiti - no used
	XT_WAITI(VDSP_WAITI_TIME);
	DSP_UART_OUT("%s XT_WAITI no used.\n", __func__);

	return ret;
}

static int32_t dsp_loglevel(char *recvbuf)
{
	int32_t ret = VDSP_OK;
	int32_t level;

	if(strcmp(recvbuf, "loglevel0") == 0) {
		level = ERR_TYPE_LEVEL;
		log_change_console_level(level);
	} else if (strcmp(recvbuf, "loglevel1") == 0) {
		level = WARN_TYPE_LEVEL;
		log_change_console_level(level);
	} else if (strcmp(recvbuf, "loglevel2") == 0) {
		level = INFO_TYPE_LEVEL;
		log_change_console_level(level);
	} else if (strcmp(recvbuf, "loglevel3") == 0) {
		level = DBG_TYPE_LEVEL;
		log_change_console_level(level);
	} else {
		DSP_WARN("%s %s is not support.\n", __func__, recvbuf);
	}

	return ret;
}

static int32_t dsp_uart_switch(char *recvbuf)
{
	int32_t ret = VDSP_OK;

	if(strcmp(recvbuf, "uartsw0") == 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_uart_ns16550_put_param(UART0_COM);
	else if (strcmp(recvbuf, "uartsw1") == 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_uart_ns16550_put_param(UART1_COM);
	else if (strcmp(recvbuf, "uartsw2") == 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_uart_ns16550_put_param(UART2_COM);
	else if (strcmp(recvbuf, "uartsw3") == 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hb_uart_ns16550_put_param(UART3_COM);
	else
		DSP_WARN("%s %s is not support.\n", __func__, recvbuf);

	DSP_INFO("%s %s.\n", __func__, recvbuf);
	return ret;
}

static int32_t dsp_thread_on(char *recvbuf)
{
	int32_t ret = VDSP_OK;
	uint32_t cnt = 0;

	if(running_state == 1U){
		DSP_INFO("trace_thread have on\n");
		return VDSP_OK;
	}
	running_state = 1;

#ifdef THREAD_STACK_CHECK
	(void)hb_enable_stack_track(trace_thread_stack, sizeof(trace_thread_stack)/sizeof(trace_thread_stack[0]));
#endif
	ret = xos_thread_create(&trace_thread_tcb, NULL, cycle_check, &cnt, TRACE_THREAD_NAME,
			trace_thread_stack, sizeof(trace_thread_stack)/sizeof(trace_thread_stack[0]),
			TRACE_THREAD_PRIO, NULL, 0);
	if (ret) {
		xos_fatal_error(-1, "Error creating trace_thread\n");
		return VDSP_ERR_INVALID_PARAMS;
	}

	xos_thread_set_exit_handler(&trace_thread_tcb, exit_handler);

	return VDSP_OK;
}

static int32_t dsp_thread_off(char *recvbuf)
{
	int32_t ret = VDSP_OK;
	int32_t ecode;

	if(running_state == 0U){
		DSP_INFO("trace_thread have off\n");
		return VDSP_OK;
	}
	running_state = 0;
	//ret = xos_thread_abort(&trace_thread_tcb, EXIT_CODE);
	//DSP_INFO("------------------------------------------ret is %d\n",ret);
	ret = xos_thread_join(&trace_thread_tcb, &ecode);
	if (ret) {
		xos_fatal_error(-1, "Error joining thread trace_thread\n");
		return VDSP_ERR_INVALID_PARAMS;
	}

	if (ecode != EXIT_CODE)
		DSP_INFO("abort trace_thread failed\n");
	else
		DSP_INFO("abort trace_thread OK\n");

	xos_thread_delete(&trace_thread_tcb);

	return VDSP_OK;
}

static int32_t dsp_wdt_on(char *recvbuf)
{
	int32_t ret = VDSP_OK;

	// wwdt cannot reinit in RI-2023.11
	// ret = hb_wdt_on();

	return ret;
}

static int32_t dsp_wdt_off(char *recvbuf)
{
	int32_t ret = VDSP_OK;

	ret = hb_wdt_off();
	if (VDSP_OK != ret) {
		DSP_INFO("%s-%d: wwdt is already off.\n", __func__, __LINE__);
	}

	// wait stl thread stopped, wwdt ctrl reg will be disabled by acore later
	hb_stl_stop();

	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t get_sys_loading()
{
	uint32_t ret = 0;
	const int32_t countMax = 32;
	int32_t count = countMax;
	XosThreadStats stats[countMax];
	if (XOS_ERR_INVALID_PARAMETER == xos_get_cpu_load(stats, &count, 0)) {
		DSP_WARN("xos_get_cpu_load fail due to invalid paramerter\n");
		return 0;
	}

	for (int32_t i = 0; i < count; i++) {
		// skip idle thread
		const char *name = (stats[i].thread == XOS_THD_STATS_INTR)
			? "intr" : xos_thread_get_name(stats[i].thread);
		if (0 == strncmp("idle", name, 4)) {
			continue;
		}
		ret += stats[i].cpu_pct;
	}

	return ret;
}

static int32_t dsp_shell_loading(struct devcontrol_cxt *cxt, const char *cmd)
{
	char buf[4];
	(void)snprintf(buf, sizeof(buf), "%d", get_sys_loading());
	return hb_rpmsg_send(cxt->handle, buf, sizeof(buf));
}

static int32_t dsp_shell_heartbeat_enable_get(struct devcontrol_cxt *cxt, const char *cmd)
{
	char buf[4];
	(void)snprintf(buf, sizeof(buf), "%d", hb_heartbeat_is_enabled());
	return hb_rpmsg_send(cxt->handle, buf, sizeof(buf));
}

static int32_t dsp_stoi(char *p)
{
	int32_t val = 0;
	if (NULL != p) {
		sscanf(p, "%d", &val);
	}
	return val;
}

static int32_t dsp_shell_heartbeat_enable_set(struct devcontrol_cxt *cxt, const char *cmd)
{
	int32_t ret = 0;
	int32_t val = 0;
	uint32_t interval = 0;
	// str: "heartbeat_enable_set {0,1} [100]"
	char *p, *p2;
	p = strstr(cmd, " ");
	p2 = strstr(&p[1], " ");

	if (NULL != p2) {
		interval = (uint32_t)dsp_stoi(p2);
		hb_heartbeat_interval_set(interval);
	}

	val = dsp_stoi(p);
	if (0 == val) {
		if (0 != hb_heartbeat_is_enabled()) {
			hb_heartbeat_disable();
		} else {
			DSP_WARN("heartbeat disable fail due to not running\n");
		}
	} else {
		if (0 == hb_heartbeat_is_enabled()) {
			hb_heartbeat_enable();
		} else {
			DSP_WARN("heartbeat enable fail due to running\n");
		}
		ret = hb_rpmsg_send(cxt->handle, (char*)&ret, sizeof(ret));
	}

	return ret;
}

static int32_t dsp_shell_heartbeat_interval_get(struct devcontrol_cxt *cxt, const char *cmd)
{
	char buf[MESSAGE_LEN];
	(void)snprintf(buf, sizeof(buf), "%d", hb_heartbeat_interval_get());
	return hb_rpmsg_send(cxt->handle, buf, strlen(buf));
}

static int32_t dsp_shell_heartbeat_interval_set(struct devcontrol_cxt *cxt, const char *cmd)
{
	int32_t val = 0;

	// str: "heartbeat_interval_set 100"
	char *p = strstr(cmd, " ");
	val = dsp_stoi(p);
	hb_heartbeat_interval_set((uint32_t)val);

	return 0;
}

static int32_t dsp_shell_heartbeat_inject(struct devcontrol_cxt *cxt, const char *cmd)
{
	int32_t val = 0;

	// str: "heartbeat_inject 1"
	char *p = strstr(cmd, " ");
	val = dsp_stoi(p);
	DSP_INFO("heartbeat inject:%d\n", val);
	hb_heartbeat_inject_set((int8_t)val);

	return 0;
}

static int32_t dsp_shell_wwdt_off(struct devcontrol_cxt *cxt, const char *cmd)
{
	int32_t ret = VDSP_OK;

	// wait stl thread stopped, wwdt ctrl reg will be disabled by acore later
	hb_stl_stop();

	ret = hb_wdt_off();
	if (VDSP_OK != ret) {
		DSP_INFO("%s-%d: wwdt is already off.\n", __func__, __LINE__);
	}

	// reply acore drv off is done
	char buf[MESSAGE_LEN];
	(void)snprintf(buf, sizeof(buf), "%d", hb_wwdt_is_inited());
	return hb_rpmsg_send(cxt->handle, buf, strlen(buf));
}

static int32_t dsp_shell_wwdt_inject(struct devcontrol_cxt *cxt, const char *cmd)
{
	int32_t ret = VDSP_OK;

	ret = hb_wdt_off();
	if (VDSP_OK != ret) {
		DSP_INFO("%s-%d: wwdt is already off.\n", __func__, __LINE__);
	}

	// avoid fusa event 15,17 report
	dsp_sleep(NULL);

	return 0;
}

static int32_t dsp_shell_status_get(struct devcontrol_cxt *cxt, const char *cmd)
{
	char buf[4] = {};
	(void)snprintf(buf, sizeof(buf), "%d", hb_is_thread_stop() != 1);
	return hb_rpmsg_send(cxt->handle, buf, sizeof(buf));
}

static int32_t dsp_shell_msg_state_get(struct devcontrol_cxt *cxt, const char *cmd)
{
	char buf[4] = {};
	(void)snprintf(buf, sizeof(buf), "%d", vdsp_get_msg_state());
	return hb_rpmsg_send(cxt->handle, buf, sizeof(buf));
}

static int32_t dsp_shell_trace_enable_set(struct devcontrol_cxt *cxt, const char *cmd)
{
	int32_t ret = 0;
	uint32_t shm_addr = 0u;
	uint32_t shm_size = 0u;
	char *p, *p2;

	DSP_INFO("trace cmd: %s\n", cmd);
	/*cmd = "trace_enable_set shm_addr shm_size*/
	p = strstr(cmd, " ");
	if (NULL == p) return -1;
	p2 = strstr(&p[1], " ");
	if (NULL == p2) return -1;
	shm_addr = (uint32_t)dsp_stoi(p);
	shm_size = (uint32_t)dsp_stoi(p2);
	DSP_INFO("trace shm_addr: 0x%x, shm_size: 0x%x\n", shm_addr, shm_size);
	hb_trace_enable(shm_addr, shm_size);

	return hb_rpmsg_send(cxt->handle, (char*)&ret, sizeof(ret));
}

#define DSP_SHELL_PROMPT "$"
static int32_t dsp_shell(struct devcontrol_cxt *cxt)
{
	int32_t ret = VDSP_OK;

	const static struct {
		const char *cmd;
		int32_t (*cmd_func)(struct devcontrol_cxt *cxt, const char *cmd);
	}cmd_table[] = {
		{"status_get", dsp_shell_status_get},
		{"msg_mode_get", dsp_shell_msg_state_get},
		{"loading", dsp_shell_loading},
		{"heartbeat_enable_get", dsp_shell_heartbeat_enable_get},
		{"heartbeat_enable_set", dsp_shell_heartbeat_enable_set},
		{"heartbeat_interval_get", dsp_shell_heartbeat_interval_get},
		{"heartbeat_interval_set", dsp_shell_heartbeat_interval_set},
		{"heartbeat_inject", dsp_shell_heartbeat_inject},
		{"wwdt_inject", dsp_shell_wwdt_inject},
		{"wdt_off", dsp_shell_wwdt_off},
		{"trace_enable_set", dsp_shell_trace_enable_set},
	};

	const char *cmd = &cxt->recvbuf[strlen(DSP_SHELL_PROMPT)];
	for (uint32_t i = 0; i < sizeof(cmd_table)/sizeof(cmd_table[0]); ++i) {
		if (0 == strncmp(cmd, cmd_table[i].cmd, strlen(cmd_table[i].cmd))) {
			ret = cmd_table[i].cmd_func(cxt, cmd);
			break;
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct devcontrol_st devcontrol_items[] = {
	{DSP_SLEEP,				dsp_sleep},
	{DSP_LOGLEVEL,			dsp_loglevel},
	{DSP_THREAD_ON,			dsp_thread_on},
	{DSP_THREAD_OFF,		dsp_thread_off},
	{DSP_WWDT_ON,			dsp_wdt_on},
	{DSP_WWDT_OFF,			dsp_wdt_off},
	{DSP_UART_SWITCH,		dsp_uart_switch},
	{DSP_CORRECTECC_INJECT,		xtlx_correctecc_injection},
	{DSP_ARITHMETIC_INJECT,		xtlx_arithmetic_injection},
};

static int32_t exec_devcontrol(struct devcontrol_cxt *cxt)
{
	int32_t result = VDSP_ERR_INVALID_PARAMS;
	uint32_t idx = 0;
	uint32_t item_cnt = sizeof(devcontrol_items)/sizeof(struct devcontrol_st);
	char *buffer = cxt->recvbuf;

	if (0 == strncmp(cxt->recvbuf, DSP_SHELL_PROMPT, strlen(DSP_SHELL_PROMPT))) {
		return dsp_shell(cxt);
	}

	DSP_INFO("%s: buffer-%s item_cnt-%d\n", __func__, buffer, item_cnt);
	for(idx = 0; idx < item_cnt; ++idx) {
		if (strncmp(buffer, devcontrol_items[idx].devcontrol_name, strlen(devcontrol_items[idx].devcontrol_name)) == 0) {
			DSP_INFO("%s: idx-%d-%s\n", __func__, idx, devcontrol_items[idx].devcontrol_name);
			if (NULL != devcontrol_items[idx].devcontrol_cb) {
				result = devcontrol_items[idx].devcontrol_cb(buffer);
				DSP_INFO("%s: idx-%d-%s result=%d\n", __func__, idx, devcontrol_items[idx].devcontrol_name, result);
			}
			break;
		}
	}
	return result;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t dev_thread_func(void * arg, int32_t unused)
{
	int32_t ret;
	uint32_t dsp_id;
	int32_t result;
	rpmsg_handle *handle = NULL;
	char buffer_rev[MESSAGE_LEN] = {0};

	wait_link_up();

	ret = hb_rpmsg_start_server("dcore%d_device_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL,0, &handle);
	if(ret != 0)
		DSP_ERR("hb_rpmsg_start_server fail!,ret =%d\n",ret);

	DSP_INFO("-----rpmsg start device server ok-----\n");

	dsp_id = xthal_get_prid();

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	DSP_INFO("wait bit(0x%x)-----\n", BOOT_COMPLETE_EVENT_MASK_BIT);
	ret = vdsp_server_waitall_timeout(BOOT_SERVER_WAIT_TIMEOUT_MS);
	if (ret != VDSP_OK) {
		DSP_ERR("vdsp_server_waitall_timeout fail.\n");
		ret = hb_rpmsg_stop_server(handle);
		if(ret != 0)
			DSP_ERR("hb_rpmsg_stop_server device_op fail!,ret =%d\n",ret);
		dsp_sleep(NULL);
		return VDSP_ERR_FAULT;
	} else {
		DSP_INFO("vdsp_server_waitall_timeout success.\n");
	}

	ret = vdsp_vic_int_to_acore(dsp_id, IPI_REASON_BOOT_SYNC);
	if(ret) {
		DSP_WARN("vdsp_vic_int_to_acore, ret = %d\n", ret);
	}
	mbox_log_enable();

	/*
	 * Receive test commands from ARM in a loop,
	 * and the internal rpmsg receiving API is a blocking function
	 */
	while(1) {
		ret = hb_rpmsg_recv(handle, buffer_rev, MESSAGE_LEN);
		if (ret < 0) {
			DSP_ERR("hb_rpmsg_recv,cmd is NULL\n");
			break;
		}
		struct devcontrol_cxt cxt = { handle, buffer_rev, };
		result = exec_devcontrol(&cxt);
		DSP_DBG("dev_ctrl:'%s' -> %d\n", buffer_rev, result);
	}

	return VDSP_ERR_FAULT;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct thread_cxt_s devctl_thread_cxt = {
	.th_name = "dev_ctl",
	.stack_track = true,
	.prio = 8,
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t devctl_start()
{
	int32_t ret;

	if (devctl_thread_cxt.stack_track) {
		hb_enable_stack_track(devctl_thread_cxt.stack, sizeof(devctl_thread_cxt.stack));
	}

	ret = xos_thread_create(&devctl_thread_cxt.th, XOS_NULL, dev_thread_func, XOS_NULL, devctl_thread_cxt.th_name,
		devctl_thread_cxt.stack, sizeof(devctl_thread_cxt.stack),
		devctl_thread_cxt.prio, XOS_NULL, 0);

	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void __memmap_init()
{
	(void)hobot_memcpy((uint8_t*)&boot_data, (const uint8_t*)&_logbuffer_start, sizeof(boot_data));
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void board_init(void)
{
	// Do not call C stdio related routines from this function.
	config_reg_mpu_region_attr();
	xos_set_clock_freq(DSP_FREQ);
	(void)init_subsys_time();
#ifdef CONFIG_UART_INIT_BY_VDSP
	uart_init();
#endif
	mbox_log_disable();
}

// param1=val1 param2=val2 ...
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void __setup_check(const char *str, void (*fn)(char *))
{
	if (VDSP_BOOTDATA_MAGIC != boot_data.magic_code) {
		return;
	}

	const char *args = (const char *)boot_data.boot_args;
	for (;;) {
		char kv[128] = {};
		const char *p_kv_begin = args;
		const char *p_kv_end = strstr(args, " ");
		if (NULL != p_kv_end) {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			strncpy(kv, p_kv_begin, (size_t)(p_kv_end - p_kv_begin));
		} else {
			strncpy(kv, p_kv_begin, sizeof(kv));
		}

		char key[128] = {};
		char val[128] = {};
		const char *p_v = strstr(kv, "=");
		if (NULL != p_v) {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			strncpy(key, kv, (size_t)(p_v - kv + 1));
			strncpy(val, &p_v[1], sizeof(val));
		} else {
			strncpy(key, kv, sizeof(key));
		}
		if (0 == strncmp(str, key, strlen(str))) {
			fn(val);
		}

		if (NULL == p_kv_end) {
			break;
		}

		args = &p_kv_end[1];
	}
}

static void loglevel_setup(char *str)
{
	log_change_console_level(dsp_stoi(str));
}
__setup("loglevel=", loglevel_setup);

static void uartlog_state_setup(char *str)
{
	hb_vdsp_get_log_attr()->uart.state = dsp_stoi(str);
}
__setup("uartlog.state=", uartlog_state_setup)

static void uartlog_level_setup(char *str)
{
	hb_vdsp_get_log_attr()->uart.level = dsp_stoi(str);
}
__setup("uartlog.level=", uartlog_level_setup)

static void shmlog_state_setup(char *str)
{
	hb_vdsp_get_log_attr()->shm.state = dsp_stoi(str);
}
__setup("shmlog.state=", shmlog_state_setup)

static void shmlog_level_setup(char *str)
{
	hb_vdsp_get_log_attr()->shm.level = dsp_stoi(str);
}
__setup("shmlog.level=", shmlog_level_setup)

static void boottime_setup(char *str)
{
	if (0 != dsp_stoi(str)) {
		init_subsys_time();
		timesync_handler(&boot_data.ts);
	}
}
__setup("boottime=", boottime_setup)

static void clk_setup(char *str)
{
	uint32_t freq = (uint32_t)dsp_stoi(str);
	xos_set_clock_freq(freq);
}
__setup("clk=", clk_setup)

static void dsp0_msgmode_setup(char *str)
{
	if (xthal_get_prid() == NUM_VDSP0) {
		vdsp_set_msg_state(dsp_stoi(str));
	}
}
__setup("vdsp0.msgmode=", dsp0_msgmode_setup)

static void dsp1_msgmode_setup(char *str)
{
	if (xthal_get_prid() == NUM_VDSP1) {
		vdsp_set_msg_state(dsp_stoi(str));
	}
}
__setup("vdsp1.msgmode=", dsp1_msgmode_setup)
