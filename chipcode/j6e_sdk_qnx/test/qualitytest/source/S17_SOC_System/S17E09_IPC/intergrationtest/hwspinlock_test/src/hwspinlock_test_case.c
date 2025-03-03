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

static struct hwspinlock *hwlock, *thread_hwlock;
static uint64_t flags;
static uint32_t timeout = 1;
static uint32_t *local_ptr = NULL;
// static uint32_t i = 0;
static struct task_struct *test_thread = NULL;
static struct timespec64 test_start_time, test_cur_time;
static uint64_t os_shm_addr = 0;
static int32_t ret = 0;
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

/*multithreaded different lock_id thread function*/
static int mul_id_thread(void *arg)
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

static uint64_t get_shm_addr(uint32_t os_id)
{
	switch (os_id) {
		case MCU_TEST_ID:
			return CPU_MCU_SHM;
		case VDSP_TEST_ID:
			return CPU_VDSP_SHM;
		case BPU_TEST_ID:
			return CPU_BPU_SHM;
		default:
			return 0;
		}
}

/* api test case */
void hwspinlock_test_api_request_lock(void)
{
	CASE_INIT;

	/*request lock by valid id*/
	hwlock = hwspin_lock_request_specific(MIN_LOCK_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	hwlock = hwspin_lock_request_specific(MIN_LOCK_ID + 5);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	hwlock = hwspin_lock_request_specific(MAX_LOCK_ID - 1);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*request lock by invalid id*/
	hwlock = hwspin_lock_request_specific(MAX_LOCK_ID);
	EXPECT_NULL(hwlock);

	/*request a lock that has been requested*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_NULL(hwspin_lock_request_specific(TEST_ID));
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_api_get_id(void)
{
	CASE_INIT;

	/*get lock id by valid hwlock*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(TEST_ID, hwspin_lock_get_id(hwlock));
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*get lock id by invalid hwlock*/
	EXPECT_EQ(-EINVAL, hwspin_lock_get_id(NULL));

	// /*get lock id by the hwlock that has been freed*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_lock_get_id(hwlock));

	/*get lock id repeatedly*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(TEST_ID, hwspin_lock_get_id(hwlock));
	EXPECT_EQ(TEST_ID, hwspin_lock_get_id(hwlock));
	EXPECT_EQ(TEST_ID, hwspin_lock_get_id(hwlock));
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_api_free_lock(void)
{
	CASE_INIT;

	/*free lock by valid hwlock*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*free lock by invalid hwslock*/
	EXPECT_EQ(-EINVAL, hwspin_lock_free(NULL));

	//systerm fault
	/*free lock repeatedly*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(-EINVAL, hwspin_lock_free(hwlock));
	// EXPECT_EQ(-EINVAL, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_api_trylock(void)
{
	CASE_INIT;

	/*lock by valid parameter*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter*/
	EXPECT_EQ(-EINVAL, hwspin_trylock(NULL));

	/*lock the hwspinlock that has been taken*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	EXPECT_EQ(-EBUSY, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*lock the hwspinlock that has been freed*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_trylock(hwlock));
	// hwspin_unlock(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_trylock_irqsave(void)
{
	CASE_INIT;

	/*lock by valid parameter in irqsave mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_irqsave(hwlock, (unsigned long*)&flags));
	hwspin_unlock_irqrestore(hwlock, (unsigned long*)&flags);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter in irqsave mode*/
	EXPECT_EQ(-EINVAL, hwspin_trylock_irqsave(NULL, (unsigned long*)&flags));

	EXPECT_EQ(-EINVAL, hwspin_trylock_irqsave(hwlock, NULL));

	EXPECT_EQ(-EINVAL, hwspin_trylock_irqsave(NULL, NULL));


	/*lock the hwspinlock that has been taken in irqsave mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_irqsave(hwlock, (unsigned long*)&flags));
	hwspin_unlock_irqrestore(hwlock, (unsigned long*)&flags);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*lock the hwspinlock that has been freed in irqsave mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_trylock_irqsave(hwlock, (unsigned long*)&flags));
	// hwspin_unlock_irqrestore(hwlock, (unsigned long*)&flags);

	CASE_EXIT;
}

void hwspinlock_test_api_trylock_irq(void)
{
	CASE_INIT;

	/*lock by valid parameter in irq mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_irq(hwlock));
	hwspin_unlock_irq(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter in irq mode*/
	EXPECT_EQ(-EINVAL, hwspin_trylock_irq(NULL));

	/*lock the hwspinlock that has been taken in irq mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_irq(hwlock));
	EXPECT_EQ(-EBUSY, hwspin_trylock_irq(hwlock));
	hwspin_unlock_irq(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*lock the hwspinlock that has been freed in irq mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_trylock_irq(hwlock));
	// hwspin_unlock_irq(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_trylock_raw(void)
{
	CASE_INIT;

	/*lock by valid parameter in raw mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_raw(hwlock));
	hwspin_unlock_raw(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter in raw mode*/
	EXPECT_EQ(-EINVAL, hwspin_trylock_raw(NULL));

	CASE_EXIT;
}

void hwspinlock_test_api_trylock_atomic(void)
{
	CASE_INIT;

	/*lock by valid parameter in atomic mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_in_atomic(hwlock));;
	hwspin_unlock_in_atomic(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter in atomic mode*/
	EXPECT_EQ(-EINVAL, hwspin_trylock_in_atomic(NULL));

	CASE_EXIT;
}

void hwspinlock_test_api_lock_timeout(void)
{
	CASE_INIT;

	/*lock by valid parameter with timeout limit*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout(hwlock, timeout));
	hwspin_unlock(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter with timeout limit*/
	EXPECT_EQ(-EINVAL, hwspin_lock_timeout(NULL, timeout));


	/*lock the hwspinlock that has been taken with timeout limit*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout(hwlock, timeout));
	EXPECT_EQ(-ETIMEDOUT, hwspin_lock_timeout(hwlock, timeout));
	hwspin_unlock(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_api_lock_timeout_irqsave(void)
{
	CASE_INIT;

	/*lock by valid parameter with timeout limit in irqsave mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout_irqsave(hwlock, timeout, (unsigned long*)&flags));
	hwspin_unlock_irqrestore(hwlock, (unsigned long*)&flags);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter with timeout limit in irqsave mode*/
	EXPECT_EQ(-EINVAL, hwspin_lock_timeout_irqsave(NULL, timeout, (unsigned long*)&flags));

	EXPECT_EQ(-EINVAL, hwspin_lock_timeout_irqsave(hwlock, timeout, NULL));

	EXPECT_EQ(-EINVAL, hwspin_lock_timeout_irqsave(NULL, timeout, NULL));


	/*lock the hwspinlock that has been taken with timeout limit in irqsave mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout_irqsave(hwlock, timeout, (unsigned long*)&flags));
	hwspin_unlock_irqrestore(hwlock, (unsigned long *)&flags);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_api_lock_timeout_irq(void)
{
	CASE_INIT;

	/*lock by valid parameter with timeout limit in irq mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout_irq(hwlock, timeout));
	hwspin_unlock_irq(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter with timeout limit in irq mode*/
	EXPECT_EQ(-EINVAL, hwspin_lock_timeout_irq(NULL, timeout));

	/*lock the hwspinlock that has been taken with timeout limit in irq mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout_irq(hwlock, timeout));
	EXPECT_EQ(-ETIMEDOUT, hwspin_lock_timeout_irq(hwlock, timeout));
	hwspin_unlock_irq(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*lock the hwspinlock that has been freed with timeout limit in irq mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_lock_timeout_irq(hwlock, timeout));
	// hwspin_unlock_irq(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_lock_timeout_raw(void)
{
	CASE_INIT;

	/*lock by valid parameter with timeout limit in raw mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout_raw(hwlock, timeout));
	hwspin_unlock_raw(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*lock by invalid parameter with timeout limit in raw mode*/
	EXPECT_EQ(-EINVAL, hwspin_lock_timeout_raw(NULL, timeout));


	/*lock the hwspinlock that has been taken with timeout limit in raw mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_timeout_raw(hwlock, timeout));
	// EXPECT_EQ(-ETIMEDOUT, hwspin_lock_timeout_raw(hwlock, timeout));
	// hwspin_unlock_raw(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*lock the hwspinlock that has been freed with timeout limit in raw mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_lock_timeout_raw(hwlock, timeout));
	// hwspin_unlock_raw(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_lock_timeout_atomic(void)
{
	CASE_INIT;

	/*lock by valid parameter with timeout limit in atomic mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_lock_timeout_in_atomic(hwlock, timeout));
	hwspin_unlock_in_atomic(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*lock by invalid parameter with timeout limit in atomic mode*/
	// EXPECT_EQ(-EINVAL, hwspin_lock_timeout_in_atomic(NULL, timeout));

	// /*lock the hwspinlock that has been taken with timeout limit in atomic mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_timeout_in_atomic(hwlock, timeout));
	// EXPECT_EQ(-ETIMEDOUT, hwspin_lock_timeout_in_atomic(hwlock, timeout));
	// hwspin_unlock_in_atomic(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*lock the hwspinlock that has been freed with timeout limit in atomic mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_lock_timeout_in_atomic(hwlock, timeout));
	// hwspin_unlock_in_atomic(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_unlock(void)
{
	CASE_INIT;

	/*unlock by valid parameter*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*unlock by invalid parameter*/
	hwspin_unlock(NULL);


	// /*unlock the hwspinlock that has been unlock*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_trylock(hwlock));
	// hwspin_unlock(hwlock);
	// hwspin_unlock(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*unlock the hwspinlock that has been freed*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// hwspin_unlock(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_unlock_irqrestore(void)
{
	CASE_INIT;

	/*unlock by valid parameter in irqsave mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_irqsave(hwlock, (unsigned long*)&flags));
	hwspin_unlock_irqrestore(hwlock, (unsigned long*)&flags);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*unlock by invalid parameter in irqsave mode*/
	hwspin_unlock_irqrestore(NULL, (unsigned long*)&flags);

	hwspin_unlock_irqrestore(hwlock, NULL);

	hwspin_unlock_irqrestore(NULL, NULL);


	// /*unlock the hwspinlock that has been unlock in irqsave mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_trylock_irqsave(hwlock, (unsigned long*)&flags));
	// EXPECT_EQ(0, hwspin_unlock_irqrestore(hwlock));
	// EXPECT_EQ(0, hwspin_unlock_irqrestore(hwlock));
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*unlock the hwspinlock that has been freed in irqsave mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// EXPECT_EQ(0, hwspin_unlock_irqrestore(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_api_unlock_irq(void)
{
	CASE_INIT;

	/*unlock by valid parameter in irq mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_irq(hwlock));
	hwspin_unlock_irq(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*unlock by invalid parameter in irq mode*/
	hwspin_unlock_irq(NULL);


	// /*unlock the hwspinlock that has been unlock in irq mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_trylock_irq(hwlock));
	// hwspin_unlock_irq(hwlock);
	// hwspin_unlock_irq(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*unlock the hwspinlock that has been freed in irq mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// hwspin_unlock_irq(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_unlock_raw(void)
{
	CASE_INIT;

	/*unlock by valid parameter in raw mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_raw(hwlock));
	hwspin_unlock_raw(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*unlock by invalid parameter in raw mode*/
	hwspin_unlock_irq(NULL);


	// /*unlock the hwspinlock that has been unlock in raw mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_trylock_raw(hwlock));
	// hwspin_unlock_raw(hwlock);
	// hwspin_unlock_raw(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*unlock the hwspinlock that has been freed in raw mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// hwspin_unlock_raw(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_unlock_atomic(void)
{
	CASE_INIT;

	/*unlock by valid parameter in atomic mode*/
	hwlock = hwspin_lock_request_specific(TEST_ID);
	EXPECT_UNNULL(hwlock);
	EXPECT_EQ(0, hwspin_trylock_in_atomic(hwlock));
	hwspin_unlock_in_atomic(hwlock);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	/*unlock by invalid parameter in atomic mode*/
	hwspin_unlock_in_atomic(NULL);


	// /*unlock the hwspinlock that has been unlock in atomic mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_trylock_in_atomic(hwlock));
	// hwspin_unlock_in_atomic(hwlock);
	// hwspin_unlock_in_atomic(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));

	// /*unlock the hwspinlock that has been freed in atomic mode*/
	// hwlock = hwspin_lock_request_specific(TEST_ID);
	// EXPECT_UNNULL(hwlock);
	// EXPECT_EQ(0, hwspin_lock_free(hwlock));
	// hwspin_unlock_in_atomic(hwlock);

	CASE_EXIT;
}

void hwspinlock_test_api_vdsp(void)
{
	char cmd[RPMSG_SIZE];

	CASE_INIT;
	memset(cmd, 0, RPMSG_SIZE);
	memcpy(cmd, "VdspHwlocktest#1", sizeof("VdspHwlocktest#1"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	msleep(2000u);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	CASE_EXIT;
}

void hwspinlock_test_func_cpu_reset(void)
{
	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#3(func_vdsp_increase_getkey)-->#10(count)-->#150(lock_id)*/
	memset(cmd, 0, RPMSG_SIZE);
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
	memset(cmd, 0, RPMSG_SIZE);
	memcpy(cmd, "VdspHwlocktest#4#10#150", sizeof("VdspHwlocktest#4#10#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

/* function test case: cpu getkey overflow*/
void hwspinlock_test_func_getkey_overflow(void)
{
	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#3(func_vdsp_increase_getkey)-->#128(count)-->#150(lock_id)*/
	memset(cmd, 0, RPMSG_SIZE);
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
	memset(cmd, 0, RPMSG_SIZE);
	memcpy(cmd, "VdspHwlocktest#4#127#150", sizeof("VdspHwlocktest#4#127#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

/* performance test case */
void hwspinlock_test_perf_lock_unlock(void)
{
	CASE_INIT;
	CASE_EXIT;
}

/* scenario test case */
/*cpu trylock(success)-->cpu unlock(free)-->
-->mcu trylock(success)-->mcu unlock(free)*/
void hwspinlock_test_scen_cpu_mcu_cpu_seq(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(MCU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_MCU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	writel(SHM_INIT_VALUE, local_ptr);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*mcu trylock(success)-->mcu unlock(free)-->
-->cpu trylock(success)-->cpu unlock(free)*/
void hwspinlock_test_scen_cpu_mcu_mcu_seq(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(MCU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_MCU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	writel(SHM_INIT_VALUE, local_ptr);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*cpu trylock(success)-->mcu trylock(wait)-->cpu unlock(free)-->
-->mcu trylock(success)-->mcu unlock(free)*/
void hwspinlock_test_scen_cpu_mcu_cpu_cross(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(MCU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_MCU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	hwspin_unlock(hwlock);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*cpu trylock(success)-->mcu trylock(wait)-->
-->cpu delay 1000ms-->cpu unlock(free)-->mcu timeout*/
void hwspinlock_test_scen_cpu_mcu_mcu_timeout(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(MCU_TIMEOUT_LOCKID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_MCU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIMEOUT);
	hwspin_unlock(hwlock);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*mcu trylock(success)-->cpu trylock(wait)-->mcu unlock(free)-->
-->cpu trylock(success)-->cpu unlock(free)*/
void hwspinlock_test_scen_cpu_mcu_mcu_cross(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(MCU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_MCU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	writel(OS_DELAY_LOCK, local_ptr);
	while (readl(local_ptr) != CPUTRYLOCK);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	mdelay(CPU_DELAY_TIME);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*cpu trylock(success)-->cpu unlock(free)-->
-->vdsp trylock(success)-->vdsp unlock(free)*/
void hwspinlock_test_scen_cpu_vdsp_cross(void)
{
	int32_t times = g_RunTime;
	char cmd[RPMSG_SIZE];

	CASE_INIT;

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#0(thread0)-->#150(lock_id)*/
	memset(cmd, 0, RPMSG_SIZE);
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
	memset(cmd, 0, RPMSG_SIZE);
	memcpy(cmd, "VdspHwlocktest#2#2#0", sizeof("VdspHwlocktest#2#2#0"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	CASE_EXIT;
}

/*cpu trylock(success)-->cpu unlock(free)-->
-->bpu trylock(success)-->bpu unlock(free)*/
void hwspinlock_test_scen_cpu_bpu_cpu_seq(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(BPU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_BPU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	writel(SHM_INIT_VALUE, local_ptr);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*bpu trylock(success)-->bpu unlock(free)-->
-->cpu trylock(success)-->cpu unlock(free)*/
void hwspinlock_test_scen_cpu_bpu_bpu_seq(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(BPU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_BPU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	writel(SHM_INIT_VALUE, local_ptr);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*cpu trylock(success)-->bpu trylock(wait)-->cpu unlock(free)-->
-->bpu trylock(success)-->bpu unlock(free)*/
void hwspinlock_test_scen_cpu_bpu_cpu_cross(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(BPU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_BPU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	hwspin_unlock(hwlock);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*cpu trylock(success)-->bpu trylock(wait)-->
-->cpu delay 1000ms-->cpu unlock(free)-->bpu timeout*/
void hwspinlock_test_scen_cpu_bpu_bpu_timeout(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(BPU_TIMEOUT_LOCKID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_BPU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	writel(OS_TRYLOCK, local_ptr);
	mdelay(CPU_DELAY_TIMEOUT);
	hwspin_unlock(hwlock);
	mdelay(CPU_DELAY_TIME);
	writel(OS_UNLOCK, local_ptr);
	mdelay(CPU_DELAY_TIME);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*bpu trylock(success)-->cpu trylock(wait)-->bpu unlock(free)-->
-->cpu trylock(success)-->cpu unlock(free)*/
void hwspinlock_test_scen_cpu_bpu_bpu_cross(void)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(BPU_TEST_ID);
	EXPECT_UNNULL(hwlock);
	local_ptr = (uint32_t *)ioremap_wc(CPU_BPU_SHM, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	writel(SHM_INIT_VALUE, local_ptr);
	writel(OS_DELAY_LOCK, local_ptr);
	while (readl(local_ptr) != CPUTRYLOCK);
	EXPECT_EQ(0, hwspin_trylock(hwlock));
	hwspin_unlock(hwlock);
	mdelay(CPU_DELAY_TIME);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/* reliability test case */

/*cpu and os 24h*/
void hwspinlock_test_rely_cpu_os_cpu_seq_24h(uint32_t os_lock_id)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(os_lock_id);
	EXPECT_UNNULL(hwlock);
	os_shm_addr = get_shm_addr(os_lock_id);
	local_ptr = (uint32_t *)ioremap_wc(os_shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	ktime_get_real_ts64(&test_start_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec >= TEST_RELY_TIME) {
		writel(SHM_INIT_VALUE, local_ptr);
		ret = hwspin_trylock(hwlock);
		hwspin_unlock(hwlock);
		writel(OS_TRYLOCK, local_ptr);
		mdelay(CPU_DELAY_TIME);
		writel(OS_UNLOCK, local_ptr);
		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	writel(SHM_INIT_VALUE, local_ptr);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

void hwspinlock_test_rely_cpu_os_cpu_cross_24h(uint32_t os_lock_id)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(os_lock_id);
	EXPECT_UNNULL(hwlock);
	os_shm_addr = get_shm_addr(os_lock_id);
	local_ptr = (uint32_t *)ioremap_wc(os_shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	ktime_get_real_ts64(&test_start_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec >= TEST_RELY_TIME) {
		writel(SHM_INIT_VALUE, local_ptr);
		EXPECT_EQ(0, hwspin_trylock(hwlock));
		writel(OS_TRYLOCK, local_ptr);
		mdelay(CPU_DELAY_TIME);
		hwspin_unlock(hwlock);
		mdelay(CPU_DELAY_TIME);
		writel(OS_UNLOCK, local_ptr);
		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	writel(SHM_INIT_VALUE, local_ptr);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*cpu and os multithreaded different lock_id 24h*/
void hwspinlock_test_rely_cpu_os_mul_id_24h(uint32_t os_lock_id)
{
	CASE_INIT;

	hwlock = hwspin_lock_request_specific(os_lock_id);
	EXPECT_UNNULL(hwlock);
	os_shm_addr = get_shm_addr(os_lock_id);
	local_ptr = (uint32_t *)ioremap_wc(os_shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr );
	thread_hwlock = hwspin_lock_request_specific(os_lock_id + TEST_OFFSET);
	EXPECT_UNNULL(thread_hwlock);
	test_thread = kthread_run(mul_id_thread,
				  (void *)thread_hwlock,
				  "test_thread_id");
	if (!IS_ERR_OR_NULL(test_thread))
	{
		ktime_get_real_ts64(&test_start_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec >= TEST_RELY_TIME) {
			writel(SHM_INIT_VALUE, local_ptr);
			ret = hwspin_trylock(hwlock);
			hwspin_unlock(hwlock);
			writel(OS_TRYLOCK, local_ptr);
			mdelay(CPU_DELAY_TIME);
			writel(OS_UNLOCK, local_ptr);
			msleep(CPU_DELAY_TIME);
			ktime_get_real_ts64(&test_cur_time);
		}

		EXPECT_EQ(0, ret);
		(void)kthread_stop(test_thread);
	}

	writel(SHM_INIT_VALUE, local_ptr);
	iounmap(local_ptr);
	EXPECT_EQ(0, hwspin_lock_free(thread_hwlock));
	EXPECT_EQ(0, hwspin_lock_free(hwlock));

	CASE_EXIT;
}

/*cpu and os multithreaded different lock_id 24h*/
void hwspinlock_test_rely_cpu_vdsp_mul_id_24h(uint32_t os_lock_id)
{
	int32_t times = g_RunTime;
	char cmd[RPMSG_SIZE];
	struct hwspinlock *th0_hwlock, *th1_hwlock;

	CASE_INIT;

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#0(thread0)-->#150(lock_id)*/
	memset(cmd, 0, RPMSG_SIZE);
	memcpy(cmd, "VdspHwlocktest#2#1#0#150", sizeof("VdspHwlocktest#2#1#0#150"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);
	th0_hwlock = hwspin_lock_request_specific(150);
	EXPECT_UNNULL(th0_hwlock);

	/*VdspHwlocktest-->#2(scen)-->#1(start)-->#1(thread1)-->#170(lock_id)*/
	memset(cmd, 0, RPMSG_SIZE);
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
	memset(cmd, 0, RPMSG_SIZE);
	memcpy(cmd, "VdspHwlocktest#2#2#0", sizeof("VdspHwlocktest#2#2#0"));
	EXPECT_EQ(rpmsg_tx_test(cmd), 0);
	EXPECT_EQ(rpmsg_rx_test(vdsp_rx_data), 0);

	/*VdspHwlocktest-->#2(scen)-->#2(stop)-->#1(thread1)*/
	memset(cmd, 0, RPMSG_SIZE);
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

	if (!strcmp(buf, "hwspinlock_test_api_request_lock"))
		hwspinlock_test_api_request_lock();
	else if (!strcmp(buf, "hwspinlock_test_api_get_id"))
		hwspinlock_test_api_get_id();
	else if (!strcmp(buf, "hwspinlock_test_api_free_lock"))
		hwspinlock_test_api_free_lock();
	else if (!strcmp(buf, "hwspinlock_test_api_trylock"))
		hwspinlock_test_api_trylock();
	else if (!strcmp(buf, "hwspinlock_test_api_trylock_irqsave"))
		hwspinlock_test_api_trylock_irqsave();
	else if (!strcmp(buf, "hwspinlock_test_api_trylock_irq"))
		hwspinlock_test_api_trylock_irq();
	else if (!strcmp(buf, "hwspinlock_test_api_trylock_raw"))
		hwspinlock_test_api_trylock_raw();
	else if (!strcmp(buf, "hwspinlock_test_api_trylock_atomic"))
		hwspinlock_test_api_trylock_atomic();
	else if (!strcmp(buf, "hwspinlock_test_api_lock_timeout"))
		hwspinlock_test_api_lock_timeout();
	else if (!strcmp(buf, "hwspinlock_test_api_lock_timeout_irqsave"))
		hwspinlock_test_api_lock_timeout_irqsave();
	else if (!strcmp(buf, "hwspinlock_test_api_lock_timeout_irq"))
		hwspinlock_test_api_lock_timeout_irq();
	else if (!strcmp(buf, "hwspinlock_test_api_lock_timeout_raw"))
		hwspinlock_test_api_lock_timeout_raw();
	else if (!strcmp(buf, "hwspinlock_test_api_lock_timeout_atomic"))
		hwspinlock_test_api_lock_timeout_atomic();
	else if (!strcmp(buf, "hwspinlock_test_api_unlock"))
		hwspinlock_test_api_unlock();
	else if (!strcmp(buf, "hwspinlock_test_api_unlock_irqrestore"))
		hwspinlock_test_api_unlock_irqrestore();
	else if (!strcmp(buf, "hwspinlock_test_api_unlock_irq"))
		hwspinlock_test_api_unlock_irq();
	else if (!strcmp(buf, "hwspinlock_test_api_unlock_raw"))
		hwspinlock_test_api_unlock_raw();
	else if (!strcmp(buf, "hwspinlock_test_api_unlock_atomic"))
		hwspinlock_test_api_unlock_atomic();
	else if (!strcmp(buf, "hwspinlock_test_func_getkey_overflow"))
		hwspinlock_test_func_getkey_overflow();
	else if (!strcmp(buf, "hwspinlock_test_func_cpu_reset"))
		hwspinlock_test_func_cpu_reset();
	else if (!strcmp(buf, "hwspinlock_test_func_vdsp_getkey_overflow"))
		hwspinlock_test_func_vdsp_getkey_overflow();
	else if (!strcmp(buf, "hwspinlock_test_func_vdsp_reset"))
		hwspinlock_test_func_vdsp_reset();
	else if (!strcmp(buf, "hwspinlock_test_perf_lock_unlock"))
		hwspinlock_test_perf_lock_unlock();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_mcu_cpu_seq"))
		hwspinlock_test_scen_cpu_mcu_cpu_seq();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_mcu_mcu_seq"))
		hwspinlock_test_scen_cpu_mcu_mcu_seq();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_mcu_cpu_cross"))
		hwspinlock_test_scen_cpu_mcu_cpu_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_mcu_mcu_timeout"))
		hwspinlock_test_scen_cpu_mcu_mcu_timeout();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_mcu_mcu_cross"))
		hwspinlock_test_scen_cpu_mcu_mcu_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_vdsp_cpu_seq"))
		hwspinlock_test_scen_cpu_vdsp_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_vdsp_vdsp_seq"))
		hwspinlock_test_scen_cpu_vdsp_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_vdsp_cpu_cross"))
		hwspinlock_test_scen_cpu_vdsp_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_vdsp_vdsp_timeout"))
		hwspinlock_test_func_vdsp_reset();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_vdsp_vdsp_cross"))
		hwspinlock_test_scen_cpu_vdsp_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_vdsp_cpu_timeout"))
		hwspinlock_test_func_cpu_reset();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_bpu_cpu_seq"))
		hwspinlock_test_scen_cpu_bpu_cpu_seq();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_bpu_bpu_seq"))
		hwspinlock_test_scen_cpu_bpu_bpu_seq();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_bpu_cpu_cross"))
		hwspinlock_test_scen_cpu_bpu_cpu_cross();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_bpu_bpu_timeout"))
		hwspinlock_test_scen_cpu_bpu_bpu_timeout();
	else if (!strcmp(buf, "hwspinlock_test_scen_cpu_bpu_bpu_cross"))
		hwspinlock_test_scen_cpu_bpu_bpu_cross();
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_mcu_cpu_seq_24h"))
		hwspinlock_test_rely_cpu_os_cpu_seq_24h(MCU_TEST_ID);
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_vdsp_cpu_seq_24h"))
		hwspinlock_test_scen_cpu_vdsp_cross();
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_bpu_cpu_seq_24h"))
		hwspinlock_test_rely_cpu_os_cpu_seq_24h(BPU_TEST_ID);
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_mcu_cpu_cross_24h"))
		hwspinlock_test_rely_cpu_os_cpu_cross_24h(MCU_TEST_ID);
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_vdsp_cpu_cross_24h"))
		hwspinlock_test_scen_cpu_vdsp_cross();
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_bpu_cpu_cross_24h"))
		hwspinlock_test_rely_cpu_os_cpu_cross_24h(BPU_TEST_ID);
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_mcu_mul_id_24h"))
		hwspinlock_test_rely_cpu_os_mul_id_24h(MCU_TEST_ID);
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_vdsp_mul_id_24h"))
		hwspinlock_test_rely_cpu_vdsp_mul_id_24h(VDSP_TEST_ID);
	else if (!strcmp(buf, "hwspinlock_test_rely_cpu_bpu_mul_id_24h"))
		hwspinlock_test_rely_cpu_os_mul_id_24h(BPU_TEST_ID);
	else if (!strcmp(buf, "hwspinlock_test_api_vdsp"))
		hwspinlock_test_api_vdsp();
	else
		test_err("hwspinlock test invalid command: %s\n", buf);
}
