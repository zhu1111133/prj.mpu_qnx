#include <stdio.h>
#include <assert.h>
#include <stdio.h>
#include <sys/time.h>
#include <time.h>
#include <xtensa/xos.h>
#include "hb_vdsp_common.h"
#include "hb_hardware_cfg.h"
#ifdef CONFIG_TEST_CASE
#include "hb_auto_test.h"
#endif

#define THREAD_STACK_CHECK 1

#define DEV_THREAD_NAME    "dev_ctl"
#define DEV_THREAD_PRIO    8
static XosThread dev_thread_tcb;
static uint8_t dev_thread_stack[HB_THREAD_STACK_SIZE_1];

#ifdef CONFIG_STL_THREAD
#define STL_THREAD_NAME    "stl_poll"
#define STL_THREAD_PRIO    6
static XosThread stl_thread_tcb;
static uint8_t stl_thread_stack[HB_THREAD_STACK_SIZE_1];
#endif

//my test case
#define IPC_TEST_THREAD_NAME "vdsp_ipc_send_test"
#define IPC_TEST_THREAD_PRIO   7
static XosThread vdsp_ipc_send_tcb;
static uint8_t ipc_test_thread_stack[HB_THREAD_STACK_SIZE_1];


#ifdef CONFIG_TEST_CASE
#define WORK_THREAD_NAME   "start_work"
#define WORK_THREAD_PRIO   7
static XosThread work_thread_tcb;
static uint8_t work_thread_stack[HB_THREAD_STACK_SIZE_1] __attribute__ ((section(".dram1.data")));
static int32_t thread_work_start(void * arg, int32_t unused)
{
	hb_auto_test_service();

	return 0;
}
#endif


static int32_t vdsp_ipc_send_test(void * arg, int32_t unused)
{
    //test_case();
    hb_auto_test_service();

	return 0;
}


int main(int argc, char **argv)
{
	int32_t ret;

	ret = hb_platform_init();

#ifdef THREAD_STACK_CHECK
	(void)hb_enable_stack_track(dev_thread_stack, sizeof(dev_thread_stack)/sizeof(dev_thread_stack[0]));
#endif
	ret = xos_thread_create(&dev_thread_tcb, 0, dev_thread_func, 0, DEV_THREAD_NAME,
			dev_thread_stack, sizeof(dev_thread_stack)/sizeof(dev_thread_stack[0]),
			DEV_THREAD_PRIO, 0, 0);

#ifdef CONFIG_STL_THREAD
#ifdef THREAD_STACK_CHECK
	(void)hb_enable_stack_track(stl_thread_stack, sizeof(stl_thread_stack)/sizeof(stl_thread_stack[0]));
#endif
	ret = xos_thread_create(&stl_thread_tcb, 0, stl_thread_func, 0, STL_THREAD_NAME,
			stl_thread_stack, sizeof(stl_thread_stack)/sizeof(stl_thread_stack[0]),
			STL_THREAD_PRIO, 0, 0);
#endif

#ifdef CONFIG_TEST_CASE
#ifdef THREAD_STACK_CHECK
	(void)hb_enable_stack_track(work_thread_stack, sizeof(work_thread_stack)/sizeof(work_thread_stack[0]));
#endif
	ret = xos_thread_create(&work_thread_tcb, 0, thread_work_start, 0, WORK_THREAD_NAME,
			work_thread_stack, sizeof(work_thread_stack)/sizeof(work_thread_stack[0]),
			WORK_THREAD_PRIO, 0, 0);
#endif

#ifdef CASE_MODE_DDR_TEST
#ifdef THREAD_STACK_CHECK
	(void)hb_enable_stack_track(ipc_test_thread_stack, sizeof(ipc_test_thread_stack)/sizeof(ipc_test_thread_stack[0]));
#endif
	ret = xos_thread_create(&vdsp_ipc_send_tcb, 0, vdsp_ipc_send_test, 0, IPC_TEST_THREAD_NAME,
			ipc_test_thread_stack, sizeof(ipc_test_thread_stack)/sizeof(ipc_test_thread_stack[0]),
			IPC_TEST_THREAD_PRIO, 0, 0);
	xos_start(0);
#endif


	xos_start(0);

	// Should never get here.
	return VDSP_ERR_INVALID_PARAMS;
}
