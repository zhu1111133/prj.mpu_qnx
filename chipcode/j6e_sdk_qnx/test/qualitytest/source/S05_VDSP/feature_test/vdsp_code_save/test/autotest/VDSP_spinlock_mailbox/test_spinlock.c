#include <xtensa/xos.h>
#include "hb_hwlock_test.h"
#include "../bsp_project/driver/hwspinlock/common/hb_hwspinlock.h"
// #include "comm_test.h"


int32_t spinlock_vdsp0_Acore(void)   //hwspinlock_test_scen_cpu_bpu_cpu_cross
{
    int i;
	hb_hwspinlock_init();
	/*flags = SWLOCK_MODE*/
    for (i = 0; i < 1000; i++) {
        hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE);
        hb_hwspinlock_unlock(TEST_ID);

        /*flags = RAW_MODE*/
        hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, RAW_MODE);
        hb_hwspinlock_unlock(TEST_ID);
    }

	hb_hwspinlock_deinit();
    return 0;
}

int32_t spinlock_vdsp0_vdsp1(void)
{
	// hb_hwspinlock_init();

	// /*flags = SWLOCK_MODE*/
	// hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE);
	// hb_hwspinlock_unlock(TEST_ID);

	// /*flags = RAW_MODE*/
	// hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, RAW_MODE);
	// hb_hwspinlock_unlock(TEST_ID);

	// hb_hwspinlock_deinit();
    return 0;
}

// #define REP_COUNT		(500000U)
// #define THREAD_CNT		(3U)
// #define FINAL_RESULT	(150)
// #define HWSPINLOCK_REG_BASE    (0x43980000U)
// #define HWSPINLOCK_REG_RESET_OFF    (0xfc)
// /*
//  *  Below is Xosthread realated value
//  *   value/range:see xos_thread.h
//  *   Attention:None
//  */
// static XosThread test_threads[THREAD_CNT];
// static uint8_t   test_stacks[THREAD_CNT][STACK_SIZE];
// static char*     t_names[] = {
// 	"THREAD_1",
// 	"THREAD_2",
// 	"THREAD_3",
// 	"THREAD_4",
// };
// static int test_value = 0;

// static int32_t vdsp_hwspinlock_func_0(void *arg, int32_t unused);
// static int32_t vdsp_hwspinlock_func_1(void *arg, int32_t unused);
// static int32_t vdsp_hwspinlock_func_2(void *arg, int32_t unused);

// //need Acore print sync test
// volatile static uint32_t spin_taken[128] = {0};

// static int32_t vdsp_hwspinlock_cal(void)
// {
// 	int32_t ret, i;
// //	volatile uint32_t current_lock_base = 0x43980000U;

// 	for(i = 0; i < 50; i++) {
// 		ret = hobot_hwspinlock_lock(0);
// 		test_value++;
// 		ret = hobot_hwspinlock_unlock(0);
// 	}

// 	return 0;
// }

// static int32_t vdsp_hwspinlock_func_0(void *arg, int32_t unused)
// {
// 	vdsp_hwspinlock_cal();

// 	return 0;
// }

// static int32_t vdsp_hwspinlock_func_1(void *arg, int32_t unused)
// {
// 	vdsp_hwspinlock_cal();

// 	return 0;
// }
// static int32_t vdsp_hwspinlock_func_2(void *arg, int32_t unused)
// {
// 	vdsp_hwspinlock_cal();

// 	return 0;
// }

// static int32_t vdsp_hwspinlock_thread_test()
// {
// 	uint32_t cnt[THREAD_CNT];
// 	int32_t val;
// 	int32_t ret;
// 	int32_t i = 0;

// 	cnt[i] = 0;
// 	ret = xos_thread_create(&test_threads[0], 0, vdsp_hwspinlock_func_0, 0, t_names[0], test_stacks[0], STACK_SIZE, 7, 0, 0);
// 	ret += xos_thread_create(&test_threads[1], 0, vdsp_hwspinlock_func_1, 0, t_names[1], test_stacks[1], STACK_SIZE, 7, 0, 0);
// 	ret += xos_thread_create(&test_threads[2], 0, vdsp_hwspinlock_func_2, 0, t_names[2], test_stacks[2], STACK_SIZE, 7, 0, 0);
// 	if (ret) {
// 		printf("ERROR: creating test threads\n");
// 		return ret;
// 	}
// 	ret = xos_thread_join(&test_threads[0], &val);
// 	ret += xos_thread_join(&test_threads[1], &val);
// 	ret += xos_thread_join(&test_threads[2], &val);

// 	xos_thread_delete(&test_threads[0]);
// 	xos_thread_delete(&test_threads[1]);
// 	xos_thread_delete(&test_threads[2]);

// 	if(test_value != FINAL_RESULT) {
// 		DSP_ERR("final result wrong final result = %d\n", test_value);
// 		return -1;
// 	}
// 	test_value = 0;

// 	return 0;
// }


// static int32_t vdsp_hwspinlock_reset(void)
// {

// 	*(volatile uint32_t *)(HWSPINLOCK_REG_BASE + HWSPINLOCK_REG_RESET_OFF) = (0x1);
// 	*(volatile uint32_t *)(HWSPINLOCK_REG_BASE + HWSPINLOCK_REG_RESET_OFF) = (0x0);

// 	return 0;
// }


// int32_t spinlock_vdsp0_vdsp1()
// {
// 	int ret;
    
// 	ret = vdsp_hwspinlock_reset();
// 	if(ret < 0) {
// 		DSP_ERR("vdsp_hwspinlock_reset failed\n");
// 		return ret;
// 	}

// 	ret = vdsp_hwspinlock_thread_test();
// 	if(ret < 0) {
// 		DSP_ERR("vdsp_hwspinlock_thread_test failed\n");
// 		return ret;
// 	}

// 	DSP_INFO("vdsp_hwspinlock_thread_test done\n");
// 	return 0;
// }