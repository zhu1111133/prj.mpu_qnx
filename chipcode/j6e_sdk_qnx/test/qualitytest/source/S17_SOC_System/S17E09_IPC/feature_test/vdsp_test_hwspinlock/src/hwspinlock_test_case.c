#include <linux/hwspinlock.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/kthread.h>
#include <linux/time.h>

#include "testcase.h"
#include "hobot_rpmsg.h"
#include "hb_hwspinlock_reset.h"

#define MIN_LOCK_ID		(128)/**< min lock id*/
#define MAX_LOCK_ID		(192)/**< max lock id*/

#define SHM_SIZE		(0x100)
#define SHM_OFFSET		(0x8)
#define CPU_MCU_SHM		(0x23218000)
#define CPU_VDSP_SHM		(0x807ff00)
#define CPU_BPU_SHM		(0x23218000)

#define MCU_TIMEOUT_LOCKID	(MIN_LOCK_ID + 15)
#define VDSP_TIMEOUT_LOCKID	(MIN_LOCK_ID + 31)
#define CPU_TIMEOUT_LOCKID	(MIN_LOCK_ID + 30)
#define BPU_TIMEOUT_LOCKID	(MIN_LOCK_ID + 47)
#define CPU_DELAY_TIME		(10)//ms
#define CPU_DELAY_TIMEOUT	(1000)//ms
#define MCU_TEST_ID		(MIN_LOCK_ID)
#define VDSP_TEST_ID		(MIN_LOCK_ID + 24)
#define BPU_TEST_ID		(MIN_LOCK_ID + 32)
#define TEST_ID			(128)/**< default lock id*/
#define GETKEY_OVERFLOW_ID	(VDSP_TIMEOUT_LOCKID - 1)/**< overflow*/
#define GETKEY_OVERFLOW_VAL	(0x7f)/**< overflow*/
#define TEST_OFFSET		(1)
#define TEST_RELY_TIME		(86400ULL)//s, 24h
#define RPMSG_SIZE		(128)

enum test_type_e
{
	API_TEST = 1,
	FUNCTION_TEST,
	PERFORMANCE_TEST,
	SCENARIO_TEST,
	RELIABILITY_TEST,
	TESTABILITY_TEST
};

enum os_ops_e
{
	SHM_INIT_VALUE = 0x0,
	OS_TRYLOCK = 0x1,
	OS_UNLOCK,
	OS_DELAY_LOCK,
	OS_TIMEOUT_LOCK,
	OS_AND_CPU_24H,
	CPUTRYLOCK = 0xaa,
	OS_FINISH_CASE = 0xee,
	OS_FREE = 0xff,
};

static struct hwspinlock *hwlock;
static struct task_struct *test_thread0 = NULL;
static struct task_struct *test_thread1 = NULL;
static struct task_struct *test_thread0_block = NULL;
static struct task_struct *test_thread1_block = NULL;
struct rpmsg_handle *handle = NULL;
char vdsp_rx_data[RPMSG_SIZE];

static int32_t rpmsg_tx_test(char *buf)
{
	test_dbg("vdsp %s %d\n", buf, RPMSG_SIZE);
	handle = NULL;
	(void)hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 0, &handle);
	(void)hb_rpmsg_send(handle, buf, RPMSG_SIZE);
	msleep(1000);

	return 0;
}

static int32_t rpmsg_rx_test(char *buf)
{
	int32_t status = 0;
	(void)hb_rpmsg_recv(handle, buf, RPMSG_SIZE);
	test_dbg("vdsp hb_rpmsg_recv buf %s\n", buf);
	if (strcmp(buf, "success") != 0) {
		status = -1;
	}

	(void)hb_rpmsg_disconnect_server(handle);
	handle = NULL;

	return status;
}


void hwspinlock_test_func_cpu_reset(void)
{
	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#3(func_vdsp_increase_getkey)-->#10(count)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#3#10#150", sizeof("VdspHwlocktest#3#10#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	hwlock = hwspin_lock_request_specific(150);
	EXPECT_UNNULL(hwlock);

	EXPECT_EQ(-EBUSY, hwspin_trylock(hwlock));
	EXPECT_EQ(0, hb_hwspinlock_reset(hwlock));
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);

	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_func_vdsp_reset(void)
{
	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#3(func_vdsp_increase_getkey)-->#10(count)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#4#10#150", sizeof("VdspHwlocktest#4#10#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

/* function test case: cpu getkey overflow*/
void hwspinlock_test_func_getkey_overflow(void)
{
	CASE_INIT;

	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#3(func_vdsp_increase_getkey)-->#128(count)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#3#127#150", sizeof("VdspHwlocktest#3#127#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	hwlock = hwspin_lock_request_specific(150);
	EXPECT_UNNULL(hwlock);

	EXPECT_EQ(-EBUSY, hwspin_trylock(hwlock));
	EXPECT_EQ(0, hb_hwspinlock_reset(hwlock));
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);

	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_func_vdsp_getkey_overflow(void)
{
	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#3(func_vdsp_increase_getkey)-->#10(count)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#4#127#150", sizeof("VdspHwlocktest#4#127#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

/*cpu trylock(success)-->cpu unlock(free)-->
-->vdsp trylock(success)-->vdsp unlock(free)*/
void hwspinlock_test_scen_cpu_vdsp_cross(void)
{
	int32_t times = g_RunTime;
	char cmd[RPMSG_SIZE];
	int32_t flag = 0;

	CASE_INIT;

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#0(thread0)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#150", sizeof("VdspHwlocktest#2#1#0#150"));
	hwlock = hwspin_lock_request_specific(150);
	EXPECT_UNNULL(hwlock);

	while (times--) {
		EXPECT_EQ(0, hwspin_trylock(hwlock));
		mdelay(g_Period);
		hwspin_unlock(hwlock);
		msleep(1);
		if ( flag == 0 )
		{
			EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	        EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
			flag = 1;
		}
	}

	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*VdspHwlocktest-->#2(scen)-->#0(thread0)-->#2(stop)*/
	memcpy(cmd, "VdspHwlocktest#2#2#0", sizeof("VdspHwlocktest#2#2#0"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

/*vdsp trylock(success)-->vdsp unlock(free)-->
-->cpu trylock(success)-->cpu unlock(free)*/
void hwspinlock_test_scen_vdsp_cpu_cross(void)
{
	int32_t times = g_RunTime;
	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#0(thread0)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#150", sizeof("VdspHwlocktest#2#1#0#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	hwlock = hwspin_lock_request_specific(150);
	EXPECT_UNNULL(hwlock);

	while (times--) {
		EXPECT_EQ(0, hwspin_trylock(hwlock));
		mdelay(g_Period);
		hwspin_unlock(hwlock);
		msleep(1);
	}

	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*VdspHwlocktest-->#2(scen)-->#0(thread0)-->#2(stop)*/
	memcpy(cmd, "VdspHwlocktest#2#2#0", sizeof("VdspHwlocktest#2#2#0"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}



/*cpu and os multithreaded different lock_id 24h*/
void hwspinlock_test_rely_cpu_vdsp_mul_id_24h(void)
{
	int32_t times = 3600;
	char cmd[RPMSG_SIZE];
	struct hwspinlock *th0_hwlock, *th1_hwlock;

	CASE_INIT;

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#0(thread0)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#150", sizeof("VdspHwlocktest#2#1#0#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	th0_hwlock = hwspin_lock_request_specific(150);
	EXPECT_UNNULL(th0_hwlock);

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#1(thread1)-->#170(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#170", sizeof("VdspHwlocktest#2#1#1#170"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	th1_hwlock = hwspin_lock_request_specific(170);
	EXPECT_UNNULL(th1_hwlock);

	while (times--) {
		EXPECT_EQ(0, hwspin_trylock(th0_hwlock));
		mdelay(g_Period);
		hwspin_unlock(th0_hwlock);
		msleep(1);

		EXPECT_EQ(0, hwspin_trylock(th1_hwlock));
		mdelay(g_Period);
		hwspin_unlock(th1_hwlock);
		msleep(1);
	}

	EXPECT_EQ(0, hwspin_lock_free(th0_hwlock));
	EXPECT_EQ(0, hwspin_lock_free(th1_hwlock));

	/*VdspHwlocktest-->#2(scen)-->#2(stop)-->#0(thread0)*/
	memcpy(cmd, "VdspHwlocktest#2#2#0", sizeof("VdspHwlocktest#2#2#0"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	/*VdspHwlocktest-->#2(scen)-->#2(stop)-->#1(thread1)*/
	memcpy(cmd, "VdspHwlocktest#2#2#1", sizeof("VdspHwlocktest#2#2#1"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

static int mul0_kthread(void *arg)
{
	struct hwspinlock *lock = (struct hwspinlock *)arg;
	int32_t thread_ret = 0;

	while (!kthread_should_stop()) {
		thread_ret = hwspin_trylock(lock);
		msleep(CPU_DELAY_TIME);
		hwspin_unlock(lock);
		msleep(CPU_DELAY_TIME);
	}

	EXPECT_EQ(0, thread_ret);

	return thread_ret;
}

static int mul1_kthread(void *arg)
{
	struct hwspinlock *lock = (struct hwspinlock *)arg;
	int32_t thread_ret = 0;

	while (!kthread_should_stop()) {
		thread_ret = hwspin_trylock(lock);
		hwspin_unlock(lock);
		msleep(CPU_DELAY_TIME);
	}

	EXPECT_EQ(0, thread_ret);

	return thread_ret;
}


/*cpu and os multithreaded different lock_id 24h*/
void hwspinlock_test_rely_cpu_vdsp_mul_kthread(void)
{
	int32_t times = g_RunTime;
	char cmd[RPMSG_SIZE];
	struct hwspinlock *th0_hwlock, *th1_hwlock;

	CASE_INIT;

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#0(thread0)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#150", sizeof("VdspHwlocktest#2#1#0#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	th0_hwlock = hwspin_lock_request_specific(150);
	test_thread0 = kthread_run(mul0_kthread,
				  (void *)th0_hwlock,
				  "test_thread_id0");

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#1(thread1)-->#170(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#170", sizeof("VdspHwlocktest#2#1#1#170"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	th1_hwlock = hwspin_lock_request_specific(170);
	test_thread1 = kthread_run(mul1_kthread,
				  (void *)th1_hwlock,
				  "test_thread_id1");

	while (times--) {
	}
	(void)kthread_stop(test_thread0);
	(void)kthread_stop(test_thread1);

	EXPECT_EQ(0, hwspin_lock_free(th0_hwlock));
	EXPECT_EQ(0, hwspin_lock_free(th1_hwlock));

	/*VdspHwlocktest-->#2(scen)-->#2(stop)-->#0(thread0)*/
	memcpy(cmd, "VdspHwlocktest#2#2#0", sizeof("VdspHwlocktest#2#2#0"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	/*VdspHwlocktest-->#2(scen)-->#2(stop)-->#1(thread1)*/
	memcpy(cmd, "VdspHwlocktest#2#2#1", sizeof("VdspHwlocktest#2#2#1"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

static int mul0_kthread_block(void *arg)
{
	struct hwspinlock *lock = (struct hwspinlock *)arg;
	int32_t thread_ret = 0;

	while (!kthread_should_stop()) {
		thread_ret = hwspin_trylock(lock);
		msleep(800);
		hwspin_unlock(lock);
		msleep(CPU_DELAY_TIME);
	}

	EXPECT_EQ(0, thread_ret);

	return thread_ret;
}

static int mul1_kthread_block(void *arg)
{
	struct hwspinlock *lock = (struct hwspinlock *)arg;
	int32_t thread_ret = 0;

	while (!kthread_should_stop()) {
		thread_ret = hwspin_trylock(lock);
		msleep(800);
		hwspin_unlock(lock);
		msleep(CPU_DELAY_TIME);
	}

	EXPECT_EQ(0, thread_ret);

	return thread_ret;
}



/*cpu and os multithreaded different lock_id 24h*/
void hwspinlock_test_rely_cpu_vdsp_mul_kthread_block(void)
{
	int32_t times = g_RunTime;
	char cmd[RPMSG_SIZE];
	struct hwspinlock *th0_hwlock_block, *th1_hwlock_block;

	CASE_INIT;

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#0(thread0)-->#150(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#150", sizeof("VdspHwlocktest#2#1#0#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	th0_hwlock_block = hwspin_lock_request_specific(150);
	test_thread0_block = kthread_run(mul0_kthread_block,
				  (void *)th0_hwlock_block,
				  "test_thread_id0");

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#1(thread1)-->#170(lock_id)*/
	memcpy(cmd, "VdspHwlocktest#2#1#0#170", sizeof("VdspHwlocktest#2#1#1#170"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	th1_hwlock_block = hwspin_lock_request_specific(170);
	test_thread1_block = kthread_run(mul1_kthread_block,
				  (void *)th1_hwlock_block,
				  "test_thread_id1");

	while (times--) {
	}
	(void)kthread_stop(test_thread0_block);
	(void)kthread_stop(test_thread1_block);

	EXPECT_EQ(0, hwspin_lock_free(th0_hwlock_block));
	EXPECT_EQ(0, hwspin_lock_free(th1_hwlock_block));

	/*VdspHwlocktest-->#2(scen)-->#2(stop)-->#0(thread0)*/
	memcpy(cmd, "VdspHwlocktest#2#2#0", sizeof("VdspHwlocktest#2#2#0"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	/*VdspHwlocktest-->#2(scen)-->#2(stop)-->#1(thread1)*/
	memcpy(cmd, "VdspHwlocktest#2#2#1", sizeof("VdspHwlocktest#2#2#1"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}



/******************************************************************************/
/*----------------------------------test command------------------------------*/
/******************************************************************************/
void command_handle(const char *buf)
{
	test_dbg("hwspinlock test cmd: %s\n", buf);
	if (!strcmp(buf, "hwspinlock_test_func_vdsp_getkey_overflow"))
		hwspinlock_test_func_vdsp_getkey_overflow();
	else if (!strcmp(buf, "hwspinlock_test_func_getkey_overflow"))
		hwspinlock_test_func_getkey_overflow();
	else if (!strcmp(buf, "hwspinlock_test_func_cpu_reset_timeout"))
		hwspinlock_test_func_cpu_reset();
	else if (!strcmp(buf, "hwspinlock_test_func_vdsp_reset_timeout"))
		hwspinlock_test_func_vdsp_reset();
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_vdsp_mul_kthread"))
		hwspinlock_test_rely_cpu_vdsp_mul_kthread();
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_vdsp_mul_kthread_block"))
		hwspinlock_test_rely_cpu_vdsp_mul_kthread_block();
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_vdsp_mul_id_24h"))
		hwspinlock_test_rely_cpu_vdsp_mul_id_24h();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_vdsp_cross"))
		hwspinlock_test_scen_cpu_vdsp_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_vdsp_cpu_cross"))
		hwspinlock_test_scen_vdsp_cpu_cross();
	else
		test_err("hwspinlock test invalid command: %s\n", buf);
}
