#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/io.h>
#include <linux/time.h>
#include <linux/kthread.h>
#include <linux/string.h>
#include <linux/semaphore.h>

#include "ipc-test-cfg.h"

/*shm info*/
#define SHM_SIZE		(0x100)
#define SHM_OFFSET		(0x8)
#define CPU_MCU_SHM		(0xc984f00)
#define CPU_VDSP_SHM		(0x807ff00)
#define CPU_BPU_SHM		(0x23210000)

/*param info*/
#define CPU_DELAY_TIME		(800)//ms,FPGA 800ms
#define CPU_DELAY_TIMEOUT	(1000)//ms
#define TEST_CHAN		(0)
#define MIN_CHAN		(0)
#define TEST_POOL		(0)
#define MIN_POOL		(0)
#define TEST_BUF_SIZE		(32)
#define LOOP_TIMES		(50)
#define TEST_RELY_TIME		(10)//(86400ULL)//s, 24h
#define TIME_SEC_TO_NS		(1000000000L)//seconds convert to nanoseconds
#define TEST_OFFSET		(1)
#define TEST_THREAD_ERR		(-1)
#define TEST_BUF_NUM		(5)
#define PERF_CPU2MCU		(1000000ULL)//ns, 1ms
#define PERF_CPU2VDSP		(100000ULL)//ns, 100us
#define PERF_CPU2BPU		(100000ULL)//ns, 100us
#define PERF_BIT_CNT		(3)
#define PERF_LOOP_CNT		(1 << PERF_BIT_CNT)
#define TEST_DATA_LEN		(32)
#define TEST_THREAD_NUM		(4)
#define TEST_LOOP_NUM		(5)
#define TEST_MCU_SYNC_INS	(3)
#define TEST_MCU_SYNC_SLEEP_INS	(4)
#define TEST_MCU_ASYNC_INS	(8)

enum test_ins_e
{
	MIN_INS = 0,
	MAX_INS = 30,
	TYPICAL_INS = 5,
	TEST_INS = 27,
	TEST_INS_TX = 27,
	TEST_INS_RX = 28
};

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
	OS_OPEN,
	OS_CLOSE,
	OS_ACQUIRE,
	OS_SEND,
	OS_POLL,
	OS_READY,
	OS_ACQUIRE_SEND,
	OS_SYNC_SLEEP_OPEN,
	OS_SYNC_SPIN_OPEN,
	OS_FINISH_CASE = 0xee, /**< finish case*/
	OS_FREE = 0xff
};

enum os_test_ins
{
	MCU_TEST_INS = 6,
	VDSP_TEST_INS = 22,
	BPU_TEST_INS = 32
};

enum os_shm_e
{
	DDR_LOCAL_SHM = 0xC0000000,
	DDR_REMOTE_SHM = 0xC0040000,
	AONSRAM_LOCAL_SHM = 0x23210000,
	AONSRAM_REMOTE_SHM = 0x232140000,
};
typedef struct LIBIPCGTestContext {
	struct ipc_instance_cfg *test_tx_cfg;
	struct ipc_instance_cfg *test_rx_cfg;
	int32_t tx_test_chan;
	int32_t state;
	bool Is_Enable;
	int32_t check_result;
} LIBIPCGTestContext;

static DEFINE_SPINLOCK(send_lock);
static uint32_t *local_ptr = NULL;
static uint8_t *tx_buf = NULL;
static int32_t times = LOOP_TIMES;
static struct timespec64 test_start_time, test_cur_time;
static int32_t ret = 0;
static uint64_t shm_addr = CPU_MCU_SHM;
static struct task_struct *test_thread = NULL;
static struct task_struct * test_threads[TEST_THREAD_NUM];
static int32_t thread_arg = 0;
static int32_t i = 0;
static uint64_t test_perf_time = 0;
struct ipc_instance_cfg tmp_tx, tmp_rx;
static struct semaphore ipc_sem;
static int32_t end_flag = 0;
static LIBIPCGTestContext user_cfg;
static char thread_name[64];


static uint8_t crc8(uint8_t *data, uint16_t length) {
	int32_t i;
	uint8_t crc = 0;
	while(length--)
	{
		crc ^= *data++;
		for ( i = 0; i < 8; i++ )
		{
			if ( crc & 0x80 )
				crc = (crc << 1) ^ 0x07;
			else
				crc <<= 1;
		}
	}
	return crc;
}

void ipc_test_handler(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;

	test_dbg("ipc_test_handler entry\n");
	// test_dbg("recv string: %s\n", buf);
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	test_dbg("hb_ipc_release_buf ret: %d\n", ret);
}

// send in callback
void ipc_test_handler_send(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;

	tx_buf = NULL;
	test_dbg("ipc_test_handler_send entry\n");
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	EXPECT_EQ(0, hb_ipc_acquire_buf(instance, chan_id, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(instance, chan_id, tx_buf, TEST_BUF_SIZE));
	test_err("hb_ipc_release_buf ret: %d\n", ret);
}

void ipc_test_data_check_handler(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;
	uint8_t rx_crc_result = 0;
	test_dbg("ipc_test_handler entry\n");

	rx_crc_result = crc8(buf, TEST_DATA_LEN - 1);
	EXPECT_EQ(rx_crc_result, buf[TEST_DATA_LEN - 1]);
	printk("qyy rx:%d tx:%d",rx_crc_result, buf[TEST_DATA_LEN - 1]);
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	test_dbg("hb_ipc_release_buf ret: %d\n", ret);
}

void ipc_test_handler_timeout_valid(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;

	test_dbg("ipc_test_handler entry\n");
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	msleep(100);//100ms
	test_dbg("hb_ipc_release_buf ret: %d\n", ret);
}

void ipc_test_handler_timeout_invalid(uint8_t *userdata, int32_t instance, int32_t chan_id,
			uint8_t *buf, uint64_t size)
{
	int32_t ret = 0;

	test_dbg("ipc_test_handler entry\n");
	ret = hb_ipc_release_buf(instance, chan_id, buf);
	msleep(700);//700ms
	test_dbg("hb_ipc_release_buf ret: %d\n", ret);
}

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------------assistant function-----------------------*/
/******************************************************************************/
static uint64_t get_shm_addr(int32_t os_ins)
{
	switch (os_ins) {
		case MCU_TEST_INS:
			return CPU_MCU_SHM;
		case VDSP_TEST_INS:
			return CPU_VDSP_SHM;
		case BPU_TEST_INS:
			return CPU_BPU_SHM;
		default:
			return 0;
		}
}

/*get performance time*/
static uint64_t get_perf_time(int32_t os_ins)
{
	switch (os_ins) {
		case MCU_TEST_INS:
			return PERF_CPU2MCU;
		case VDSP_TEST_INS:
			return PERF_CPU2VDSP;
		case BPU_TEST_INS:
			return PERF_CPU2BPU;
		default:
			return 0;
		}
}

/*multithreaded different channels thread function*/
static int mul_chan_send_thread(void *arg)
{
	int32_t thread_ins = *((int32_t *)arg);
	uint8_t *thread_tx_buf = NULL;
	int32_t thread_ret = 0;

	while (!kthread_should_stop()) {
		thread_ret = hb_ipc_acquire_buf(thread_ins, TEST_CHAN + TEST_OFFSET,
					 TEST_BUF_SIZE, &thread_tx_buf);
		if (thread_ret < 0) {
			break;
		}

		thread_ret = hb_ipc_send(thread_ins, TEST_CHAN + TEST_OFFSET,
				  thread_tx_buf, TEST_BUF_SIZE);
		if (thread_ret < 0) {
			break;
		}

		msleep(CPU_DELAY_TIME);
	}

	EXPECT_EQ(0, thread_ret);
	while(!kthread_should_stop()) {
		msleep(CPU_DELAY_TIMEOUT);
	}

	return thread_ret;
}

/*multithreaded different instance thread function*/
static int mul_ins_send_thread(void *arg)
{
	int32_t thread_ins = *((int32_t *)arg);
	uint8_t *thread_tx_buf = NULL;
	int32_t thread_ret = 0;

	while (!kthread_should_stop()) {
		thread_ret = hb_ipc_acquire_buf(thread_ins, TEST_CHAN,
					 TEST_BUF_SIZE, &thread_tx_buf);
		if (thread_ret < 0) {
			break;
		}

		thread_ret = hb_ipc_send(thread_ins, TEST_CHAN,
				  thread_tx_buf, TEST_BUF_SIZE);
		if (thread_ret < 0) {
			break;
		}

		msleep(CPU_DELAY_TIME);
	}

	EXPECT_EQ(0, thread_ret);
	while(!kthread_should_stop()) {
		msleep(CPU_DELAY_TIMEOUT);
	}

	return thread_ret;
}

void test_case_init(void)
{
	int32_t ret = 0;

	ret = hb_ipc_open_instance(TEST_MCU_SYNC_INS, &usercfg[TEST_MCU_SYNC_INS]);
	pr_info("ipc kernel test init instance[%d], ret = %d\n", TEST_MCU_SYNC_INS, ret);
	ret = hb_ipc_open_instance(TEST_MCU_ASYNC_INS, &usercfg[TEST_MCU_ASYNC_INS]);
	pr_info("ipc kernel test init instance[%d], ret = %d\n", TEST_MCU_ASYNC_INS, ret);
	ret = hb_ipc_open_instance(TEST_MCU_SYNC_SLEEP_INS, &usercfg[TEST_MCU_SYNC_SLEEP_INS]);
	pr_info("ipc kernel test init instance[%d], ret = %d\n", TEST_MCU_SYNC_SLEEP_INS, ret);
}

void test_case_deinit(void)
{
	int32_t ret = 0;

	ret = hb_ipc_close_instance(TEST_MCU_SYNC_INS);
	pr_info("ipc kernel test deinit instance[%d], ret = %d\n", TEST_MCU_SYNC_INS, ret);
	ret = hb_ipc_close_instance(TEST_MCU_ASYNC_INS);
	pr_info("ipc kernel test deinit instance[%d], ret = %d\n", TEST_MCU_ASYNC_INS, ret);
	ret = hb_ipc_close_instance(TEST_MCU_SYNC_SLEEP_INS);
	pr_info("ipc kernel test deinit instance[%d], ret = %d\n", TEST_MCU_SYNC_SLEEP_INS, ret);
}
/******************************************************************************/
/*----------------------------------api testing-------------------------------*/
/******************************************************************************/
/*kernel ipc single api case*/
/*kernel open api valid value test --> instance valid*/
void ipc_test_api_single_open_valid_ins(void)
{
	CASE_INIT;

	/*instance = MIN_INS*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS, &usercfg[TEST_INS]));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS));

	CASE_EXIT;
}

/*kernel open api valid value test --> cfg valid*/
void ipc_test_api_single_open_valid_cfg(void)
{
	CASE_INIT;

	/*cfg = usercfg[MIN_INS]*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS, &usercfg[TEST_INS]));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS));

	CASE_EXIT;
}

/*kernel open api invalid value test --> instance invalid*/
void ipc_test_api_single_open_invalid_ins(void)
{
	CASE_INIT;

	/*instance = MIN_INS - 1*/
	EXPECT_NE(0, hb_ipc_open_instance(MIN_INS - 1, &usercfg[TEST_INS]));

	CASE_EXIT;
}

/*kernel open api invalid value test --> cfg invalid*/
void ipc_test_api_single_open_invalid_cfg(void)
{
	CASE_INIT;

	/*cfg = NULL*/
	EXPECT_NE(0, hb_ipc_open_instance(TEST_INS, NULL));

	CASE_EXIT;
}

/*kernel open api repeated call test*/
void ipc_test_api_single_open_repeat(void)
{
	CASE_INIT;

	/*instance = TEST_INS*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS, &usercfg[TEST_INS]));
	EXPECT_EQ(-EBUSY, hb_ipc_open_instance(TEST_INS, &usercfg[TEST_INS]));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS));

	CASE_EXIT;
}

/*kernel close api valid value test --> instance valid*/
void ipc_test_api_single_close_valid_ins(void)
{
	CASE_INIT;

	/*instance = TEST_INS*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS, &usercfg[TEST_INS]));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS));

	CASE_EXIT;
}

/*kernel close api invalid value test --> instance invalid*/
void ipc_test_api_single_close_invalid_ins(void)
{
	CASE_INIT;

	/*instance = MIN_INS - 1*/
	EXPECT_NE(0, hb_ipc_close_instance(MIN_INS - 1));

	CASE_EXIT;
}

/*kernel close api repeated call test*/
void ipc_test_api_single_close_repeat(void)
{
	CASE_INIT;

	/*instance = TEST_INS*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS, &usercfg[TEST_INS]));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS));
	EXPECT_EQ(-EINVAL, hb_ipc_close_instance(TEST_INS));

	CASE_EXIT;
}

/*kernel close api series test: no opened*/
void ipc_test_api_series_close(void)
{
	CASE_INIT;

	/*instance = TEST_INS*/
	EXPECT_EQ(-EINVAL, hb_ipc_close_instance(TEST_INS));

	CASE_EXIT;
}

/*kernel ready api valid value test --> instance valid*/
void ipc_test_api_single_ready_valid_ins(void)
{
	CASE_INIT;

	/*remote opened*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*remote close*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_NE(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel ready api invalid value test --> instance invalid*/
void ipc_test_api_single_ready_invalid_ins(void)
{
	CASE_INIT;

	/*instance = MIN_INS - 1*/
	EXPECT_NE(0, hb_ipc_is_remote_ready(MIN_INS - 1));

	CASE_EXIT;
}

/*kernel ready api repeated call test*/
void ipc_test_api_single_ready_repeat(void)
{
	CASE_INIT;

	/*remote opened*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel ready api series test: no opened*/
void ipc_test_api_series_ready(void)
{
	CASE_INIT;

	/*instance = TEST_INS*/
	EXPECT_NE(0, hb_ipc_is_remote_ready(TEST_INS));

	CASE_EXIT;
}

/*kernel ready api series test: close-->ready*/
void ipc_test_api_series_close_ready(void)
{
	CASE_INIT;

	/*instance = TEST_INS*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_NE(0, hb_ipc_is_remote_ready(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel acquire api valid value test --> instance valid*/
void ipc_test_api_single_acquire_valid_ins(void)
{
	CASE_INIT;

	/*instance = TEST_INS_TX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*instance = TEST_INS_RX*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_RX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel acquire api valid value test --> chan_id valid*/
void ipc_test_api_single_acquire_valid_chan(void)
{
	CASE_INIT;

	/*chan_id = TEST_CHAN*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel acquire api valid value test --> bufsize valid*/
void ipc_test_api_single_acquire_valid_size(void)
{
	CASE_INIT;

	/*size = TEST_BUF_SIZE*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel acquire api valid value test --> buf valid*/
void ipc_test_api_single_acquire_valid_buf(void)
{
	CASE_INIT;

	/*buf = tx_buf*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel acquire api invalid value test --> instance invalid*/
void ipc_test_api_single_acquire_invalid_ins(void)
{
	CASE_INIT;

	/*chan_id = TEST_CHAN*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_acquire_buf(MIN_INS - 1, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));

	CASE_EXIT;
}

/*kernel acquire api invalid value test --> chan_id invalid*/
void ipc_test_api_single_acquire_invalid_chan(void)
{
	CASE_INIT;

	/*chan_id = TEST_CHAN*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_acquire_buf(TEST_INS, MIN_CHAN - 1, TEST_BUF_SIZE, &tx_buf));

	CASE_EXIT;
}

/*kernel acquire api invalid value test --> bufsize invalid*/
void ipc_test_api_single_acquire_invalid_size(void)
{
	CASE_INIT;

	/*chan_id = TEST_CHAN*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_acquire_buf(TEST_INS, TEST_CHAN, 0, &tx_buf));

	CASE_EXIT;
}

/*kernel acquire api invalid value test --> buf invalid*/
void ipc_test_api_single_acquire_invalid_buf(void)
{
	CASE_INIT;

	/*chan_id = TEST_CHAN*/
	EXPECT_NE(0, hb_ipc_acquire_buf(TEST_INS, TEST_CHAN, TEST_BUF_SIZE, NULL));

	CASE_EXIT;
}

/*kernel acquire api repeated call test*/
void ipc_test_api_single_acquire_repeat(void)
{
	CASE_INIT;

	/*buf = tx_buf*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	for (i = 0; i < TEST_BUF_NUM; i++) {
		EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	}
	EXPECT_NE(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel acquire api series test: no opened, acquire*/
void ipc_test_api_series_acquire(void)
{
	CASE_INIT;

	/*instance = TEST_INS_TX*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));

	CASE_EXIT;
}

/*kernel acquire api series test: close --> acquire*/
void ipc_test_api_series_close_acquire(void)
{
	CASE_INIT;

	/*instance = TEST_INS_TX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_NE(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));

	CASE_EXIT;
}

/*kernel release api valid value test --> instance valid*/
void ipc_test_api_single_release_valid_ins(void)
{
	CASE_INIT;

	/*instance = TEST_INS_RX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	// EXPECT_EQ(0, hb_ipc_release_buf(TEST_INS_RX, TEST_CHAN, tx_buf));//no rx buf
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*instance = TEST_INS_TX*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_RX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	// EXPECT_EQ(0, hb_ipc_release_buf(TEST_INS_TX, TEST_CHAN, tx_buf));//no rx buf
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel release api valid value test --> chan_id valid*/
void ipc_test_api_single_release_valid_chan(void)
{
	CASE_INIT;

	/*chan_id = TEST_CHAN*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	// EXPECT_EQ(0, hb_ipc_release_buf(TEST_INS_RX, TEST_CHAN, tx_buf));//no rx buf
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel release api valid value test --> buf valid*/
void ipc_test_api_single_release_valid_buf(void)
{
	CASE_INIT;

	/*buf = tx_buf*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	// EXPECT_EQ(0, hb_ipc_release_buf(TEST_INS_RX, TEST_CHAN, tx_buf));//no rx buf
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel release api invalid value test --> instance invalid*/
void ipc_test_api_single_release_invalid_ins(void)
{
	CASE_INIT;

	/*instance = MIN_INS - 1*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_release_buf(MIN_INS - 1, TEST_CHAN, tx_buf));

	CASE_EXIT;
}

/*kernel release api invalid value test --> chan_id invalid*/
void ipc_test_api_single_release_invalid_chan(void)
{
	CASE_INIT;

	/*chan_id = MIN_CHAN - 1*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_release_buf(TEST_INS, MIN_CHAN - 1, tx_buf));

	CASE_EXIT;
}

/*kernel release api invalid value test --> buf invalid*/
void ipc_test_api_single_release_invalid_buf(void)
{
	CASE_INIT;

	/*buf = NULL*/
	EXPECT_NE(0, hb_ipc_release_buf(TEST_INS, TEST_CHAN, NULL));

	CASE_EXIT;
}

/*kernel release api repeated call test*/
void ipc_test_api_single_release_repeat(void)
{
	CASE_INIT;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	// EXPECT_EQ(0, hb_ipc_release_buf(TEST_INS_RX, TEST_CHAN, tx_buf));//no rx buf
	// EXPECT_NE(0, hb_ipc_release_buf(TEST_INS_RX, TEST_CHAN, tx_buf));//no rx buf
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel release api series test: no opened, release*/
void ipc_test_api_series_release(void)
{
	CASE_INIT;

	EXPECT_NE(0, hb_ipc_release_buf(TEST_INS, TEST_CHAN, tx_buf));

	CASE_EXIT;
}

/*kernel release api series test: open --> release*/
void ipc_test_api_series_open_release(void)
{
	CASE_INIT;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_NE(0, hb_ipc_release_buf(TEST_INS_RX, TEST_CHAN, tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel release api series test: close --> release*/
void ipc_test_api_series_close_release(void)
{
	CASE_INIT;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	// EXPECT_NE(0, hb_ipc_release_buf(TEST_INS_RX, TEST_CHAN, tx_buf));//no rx buf

	CASE_EXIT;
}

/*kernel send api valid value test --> instance valid*/
void ipc_test_api_single_send_valid_ins(void)
{
	CASE_INIT;

	/*instance = TEST_INS_TX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel send api valid value test --> chan_id valid*/
void ipc_test_api_single_send_valid_chan(void)
{
	CASE_INIT;

	/*chan_id = TEST_CHAN*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel send api valid value test --> size valid*/
void ipc_test_api_single_send_valid_size(void)
{
	CASE_INIT;

	/*size = TEST_BUF_SIZE*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel send api valid value test --> buf valid*/
void ipc_test_api_single_send_valid_buf(void)
{
	CASE_INIT;

	/*buf = tx_buf*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel send api invalid value test --> instance invalid*/
void ipc_test_api_single_send_invalid_ins(void)
{
	CASE_INIT;

	/*instance = tx_buf*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_send(MIN_INS - 1, TEST_CHAN, tx_buf, TEST_BUF_SIZE));

	CASE_EXIT;
}

/*kernel send api invalid value test --> chan_id invalid*/
void ipc_test_api_single_send_invalid_chan(void)
{
	CASE_INIT;

	/*chan_id = MIN_CHAN - 1*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_send(TEST_INS, MIN_CHAN - 1, tx_buf, TEST_BUF_SIZE));

	CASE_EXIT;
}

/*kernel send api invalid value test --> size invalid*/
void ipc_test_api_single_send_invalid_size(void)
{
	CASE_INIT;

	/*size = 0*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_send(TEST_INS, TEST_CHAN, tx_buf, TEST_BUF_SIZE));

	CASE_EXIT;
}

/*kernel send api invalid value test --> buf invalid*/
void ipc_test_api_single_send_invalid_buf(void)
{
	CASE_INIT;

	/*buf = tx_buf*/
	EXPECT_NE(0, hb_ipc_send(TEST_INS, TEST_CHAN, NULL, TEST_BUF_SIZE));

	CASE_EXIT;
}

/*kernel send api repeated call test*/
void ipc_test_api_single_send_repeat(void)
{
	CASE_INIT;

	/*instance = TEST_INS_TX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel send api series test: on opened, send*/
void ipc_test_api_series_send(void)
{
	CASE_INIT;

	/*instance = TEST_INS*/
	tx_buf = NULL;
	EXPECT_NE(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));

	CASE_EXIT;
}

/*kernel send api series test: open --> send*/
void ipc_test_api_series_open_send(void)
{
	CASE_INIT;

	/*instance = TEST_INS_TX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_NE(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel send api series test: close --> send*/
void ipc_test_api_series_close_send(void)
{
	CASE_INIT;

	/*instance = TEST_INS_TX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_NE(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));

	CASE_EXIT;
}

/*kernel api series test: normal*/
void ipc_test_api_series_normal(void)
{
	CASE_INIT;

	/*instance = TEST_INS_RX*/
	tx_buf = NULL;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;

	CASE_EXIT;
}

/*kernel api paired loop test: open --> close*/
void ipc_test_api_loop_open_close(void)
{
	CASE_INIT;

	times = LOOP_TIMES;
	while (times--)
	{
		/*instance = TEST_INS*/
		EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS, &usercfg[TEST_INS]));
		EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS));
	}
	times = 0;

	CASE_EXIT;
}

/*kernel api paired loop test: acquire --> release*/
void ipc_test_api_loop_acquire_release(void)
{
	CASE_INIT;

	times = LOOP_TIMES;
	while (times--)
	{
		/*instance = TEST_INS_TX*/
		tx_buf = NULL;
		EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
		EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
		EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
		EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
		EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
		EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
		msleep(CPU_DELAY_TIME);
		EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
		EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	}
	times = 0;

	CASE_EXIT;
}

/******************************************************************************/
/*----------------------------------multi thread testing--------------------------*/
/******************************************************************************/
static int32_t user_pthread(void *argv)
{
	int32_t ret_val;
	int32_t test_count = TEST_LOOP_NUM;
	bool state = false;

	while (test_count--) {
		ret_val = hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]);
		state = (ret_val == 0) || (ret_val == -EBUSY);
		EXPECT_EQ(true, state);
		ret_val = hb_ipc_close_instance(TEST_INS_TX);
		state = (ret_val == 0) || (ret_val == -EINVAL);
		EXPECT_EQ(true, state);
	}
	msleep(CPU_DELAY_TIMEOUT);
	end_flag++;
	while (!kthread_should_stop()) {
		msleep(CPU_DELAY_TIMEOUT/10);
	}
	return ret_val;
}

/*library api multi thread test: thread AB use same instance and same channel*/
/*library api multi thread test: thread AB open repeated*/
void ipc_test_multithread_same_ins_same_channel_open_repeated(void)
{
	CASE_INIT;
	user_cfg.test_tx_cfg = &usercfg[TEST_INS_TX];
	user_cfg.tx_test_chan = TEST_CHAN;

	test_threads[0] = kthread_run(user_pthread,
					(void *)&user_cfg,
					"test_pthread1");
	test_threads[1] = kthread_run(user_pthread,
					(void *)&user_cfg,
					"test_pthread2");
	if (!IS_ERR_OR_NULL(test_threads[0]) && !IS_ERR_OR_NULL(test_threads[1]))
	{
		while (end_flag != 2) {
			msleep(CPU_DELAY_TIMEOUT/10);
		}
		(void)kthread_stop(test_threads[0]);
		(void)kthread_stop(test_threads[1]);
	}
	end_flag = 0;
	CASE_EXIT;
}

static int32_t test_user_pthread1(void *argv)
{
	uint8_t *tx_buf = NULL;
	LIBIPCGTestContext *pth_arg = (struct LIBIPCGTestContext *)argv;
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, pth_arg->test_tx_cfg));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, pth_arg->test_rx_cfg));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, pth_arg->tx_test_chan, TEST_BUF_SIZE, &tx_buf));
	if (tx_buf != NULL) {
		EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, pth_arg->tx_test_chan, tx_buf, TEST_BUF_SIZE));
	}
	up(&ipc_sem);

	end_flag++;
	while (!kthread_should_stop()) {
		msleep(CPU_DELAY_TIME/10);
	}
	return 0;
}

static int32_t test_user_pthread2(void *argv)
{
	LIBIPCGTestContext *pth_arg = (struct LIBIPCGTestContext *)argv;
	down(&ipc_sem);
	EXPECT_EQ(-EBUSY, hb_ipc_open_instance(TEST_INS_TX, pth_arg->test_tx_cfg));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	end_flag++;
	while (!kthread_should_stop()) {
		msleep(CPU_DELAY_TIME/10);
	}
	return 0;
}

/*library api multi thread test: thread AB use same instance and same channel*/
/*library api multi thread test: thread AB send and thread B close*/
void ipc_test_multithread_same_ins_same_channel_send_close(void)
{
	CASE_INIT;
	user_cfg.test_tx_cfg = &usercfg[TEST_INS_TX];
	user_cfg.test_rx_cfg = &usercfg[TEST_INS_RX];
	user_cfg.tx_test_chan = TEST_CHAN;
	sema_init(&ipc_sem, 0);

	test_threads[1] = kthread_run(test_user_pthread2,
					(LIBIPCGTestContext *)&user_cfg,
					"test_user_pthread2");
	test_threads[0] = kthread_run(test_user_pthread1,
					(LIBIPCGTestContext *)&user_cfg,
					"test_user_pthread1");

	if (!IS_ERR_OR_NULL(test_threads[0]) && !IS_ERR_OR_NULL(test_threads[1]))
	{
		ktime_get_real_ts64(&test_start_time);
		ktime_get_real_ts64(&test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME &&
			end_flag < 2) {
			test_err("[%llu]while end_flag %d\n", test_cur_time.tv_sec - test_start_time.tv_sec, end_flag);
			msleep(CPU_DELAY_TIMEOUT/10);
			ktime_get_real_ts64(&test_cur_time);
		}

		(void)kthread_stop(test_threads[0]);
		(void)kthread_stop(test_threads[1]);
	}
	end_flag = 0;
	CASE_EXIT;
}

static int32_t user_data_check_pthread(void *argv)
{
	int32_t test_count = TEST_LOOP_NUM;
	uint8_t crc_result = 0;
	uint8_t data[TEST_DATA_LEN] = {
					0x0, 0x1, 0xa, 0x3, 0x4, 0x5, 0x6, 0x7,
					0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
					0xf, 0xe, 0xd, 0xc, 0xb, 0xa, 0x9, 0x8,
					0x7, 0x6, 0x5, 0x4, 0x3, 0x2, 0x1, 0x0
				};
	uint8_t *tx_buf = NULL;
	// int32_t ret = 0;
	LIBIPCGTestContext *pth_arg = (struct LIBIPCGTestContext *)argv;
	crc_result = crc8(data, TEST_DATA_LEN - 1);
	data[TEST_DATA_LEN - 1] = crc_result;
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	while (test_count--) {
		EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, pth_arg->tx_test_chan, TEST_BUF_SIZE, &tx_buf));
		if (tx_buf == NULL) {
			test_warn("pid[%d] acquire buf failed, buf is NULL, count %d, retry acquire\n",
				current->pid ,test_count);
			continue;
		}
		memcpy(tx_buf, data, sizeof(data));
		EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, pth_arg->tx_test_chan, tx_buf, TEST_BUF_SIZE));
		msleep(CPU_DELAY_TIME/10);
	}
	end_flag++;
	while (!kthread_should_stop()) {
		msleep(CPU_DELAY_TIME/10);
	}

	return 0;
}

/*library api multi thread test: thread AB use same instance and same channel*/
/*library api multi thread test: thread AB send and cata check*/
void ipc_test_multithread_same_ins_same_channel_data_check(void)
{

	CASE_INIT;
	user_cfg.test_tx_cfg = &usercfg[TEST_INS_TX];
	user_cfg.test_rx_cfg = &usercfg[TEST_INS_RX];
	user_cfg.tx_test_chan = TEST_CHAN;
	user_cfg.test_tx_cfg->custom_cfg.chans[TEST_CHAN].recv_callback = ipc_test_data_check_handler;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, user_cfg.test_tx_cfg));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, user_cfg.test_rx_cfg));
	for (int32_t i = 0; i < TEST_THREAD_NUM; i++) {
		snprintf(thread_name, sizeof(thread_name), "test_pthread_%d", i);
		test_threads[i] = kthread_run(user_data_check_pthread,
						(LIBIPCGTestContext *)&user_cfg,
						thread_name);
	}

	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME &&
		end_flag < TEST_THREAD_NUM) {
			msleep(CPU_DELAY_TIMEOUT/10u);
			ktime_get_real_ts64(&test_cur_time);
	}
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	for (i = 0; i < TEST_THREAD_NUM; i++) {
		(void)kthread_stop(test_threads[i]);
	}
	end_flag = 0;

	CASE_EXIT;
}

/******************************************************************************/
/*----------------------------------function testing--------------------------*/
/******************************************************************************/
/*kernel functin test all case*/
/*不收发数据， 一端close，重新open, 另一端不变，重复1分钟*/
void test_func_cpu_cpu_reconnect_open1(void)
{
	CASE_INIT;
	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_close_instance(TEST_INS_TX);
		if (ret < 0) {
			test_err("tx hb_ipc_close_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]);
		if (ret < 0) {
			test_err("tx hb_ipc_ahb_ipc_open_instancecquire_buf failed, ret = %d\n", ret);
			break;
		}

		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	CASE_EXIT;
}

/*收发数据后， 一端close，重新open, 另一端不变，重复1分钟*/
void test_func_cpu_cpu_reconnect_open1_tx(void)
{
	CASE_INIT;
	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		ret = hb_ipc_is_remote_ready(TEST_INS_TX);
		if (ret < 0) {
			test_err("tx hb_ipc_is_remote_ready failed, ret = %d\n", ret);
			break;
		}

		ret = hb_ipc_is_remote_ready(TEST_INS_RX);
		if (ret < 0) {
			test_err("rx hb_ipc_is_remote_ready failed, ret = %d\n", ret);
			break;
		}

		/*tx_ins*/
		ret = hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf);
		if (ret < 0) {
			test_err("tx hb_ipc_acquire_buf failed, ret = %d\n", ret);
			break;
		}
		ret = hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE);
		if (ret < 0) {
			test_err("tx hb_ipc_send failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_close_instance(TEST_INS_TX);
		if (ret < 0) {
			test_err("tx hb_ipc_close_instance failed, ret = %d\n", ret);
			break;
		}
		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]);
		if (ret < 0) {
			test_err("tx hb_ipc_open_instance failed, ret = %d\n", ret);
			break;
		}
		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	CASE_EXIT;
}

/*不收发数据， 两端都close，重新open，重复1分钟*/
void test_func_cpu_cpu_reconnect_open2(void)
{
	CASE_INIT;
	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_close_instance(TEST_INS_TX);
		if (ret < 0) {
			test_err("tx hb_ipc_close_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]);
		if (ret < 0) {
			test_err("tx hb_ipc_open_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_close_instance(TEST_INS_RX);
		if (ret < 0) {
			test_err("tx hb_ipc_close_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]);
		if (ret < 0) {
			test_err("tx hb_ipc_open_instance failed, ret = %d\n", ret);
			break;
		}

		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	CASE_EXIT;
}

/*收发数据后，两端都close，重新open，重复1分钟*/
void test_func_cpu_cpu_reconnect_open2_tx(void)
{
	CASE_INIT;
	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		/*tx_ins*/
		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf);
		if (ret < 0) {
			test_err("tx hb_ipc_acquire_buf failed, ret = %d\n", ret);
			break;
		}
		ret = hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE);
		if (ret < 0) {
			test_err("tx hb_ipc_send failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_close_instance(TEST_INS_TX);
		if (ret < 0) {
			test_err("tx hb_ipc_close_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]);
		if (ret < 0) {
			test_err("tx hb_ipc_open_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_close_instance(TEST_INS_RX);
		if (ret < 0) {
			test_err("tx hb_ipc_close_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]);
		if (ret < 0) {
			test_err("tx hb_ipc_open_instance failed, ret = %d\n", ret);
			break;
		}

		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	CASE_EXIT;
}

/*收发数据后，一端close，另一端发送数据，本端再Open，然后收发数据*/
void test_func_cpu_cpu_reconnect_close_tx(void)
{
	CASE_INIT;
	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	/*tx_ins*/
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_RX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(-EAGAIN, hb_ipc_send(TEST_INS_RX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		/*tx_ins*/
		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf);
		if (ret < 0) {
			test_err("tx hb_ipc_acquire_buf failed, ret = %d\n", ret);
			break;
		}
		ret = hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE);
		if (ret < 0) {
			test_err("tx hb_ipc_send failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_close_instance(TEST_INS_TX);
		if (ret < 0) {
			test_err("tx hb_ipc_close_instance failed, ret = %d\n", ret);
			break;
		}

		msleep(CPU_DELAY_TIME);
		ret = hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]);
		if (ret < 0) {
			test_err("tx hb_ipc_open_instance failed, ret = %d\n", ret);
			break;
		}

		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	CASE_EXIT;
}

/******************************************************************************/
/*----------------------------------performance testing-----------------------*/
/******************************************************************************/
/*kernel cpu and os performance test case*/
/*kernel cpu and os performance test: custom_irq_sync_sleep*/
void ipc_test_perf_cpu_os_custom_irq_sync_sleep(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	shm_addr = get_shm_addr(os_ins);
	EXPECT_NE(0, shm_addr);
	if (shm_addr == 0)
		goto err_ins;
	test_perf_time = get_perf_time(os_ins);
	EXPECT_NE(0, test_perf_time);
	if (test_perf_time == 0)
		goto err_ins;
	i = PERF_LOOP_CNT;
	tx_buf = NULL;
	usercfg[os_ins].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	local_ptr = (uint32_t *)ioremap_wc(shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr);
	if (!local_ptr)
		goto err_deinit;
	writel(SHM_INIT_VALUE, local_ptr);

	EXPECT_EQ(0, hb_ipc_open_instance(os_ins, &usercfg[os_ins]));
	writel(OS_SYNC_SLEEP_OPEN, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	writel(OS_READY, local_ptr);
	msleep(CPU_DELAY_TIME);
	/*first loop, inaccurate delay*/
	EXPECT_EQ(0, hb_ipc_acquire_buf(os_ins, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(os_ins, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	ktime_get_real_ts64(&test_start_time);
	while (i--) {
		EXPECT_EQ(0, hb_ipc_acquire_buf(os_ins, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
		EXPECT_EQ(0, hb_ipc_send(os_ins, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	}

	ktime_get_real_ts64(&test_cur_time);
	test_dbg("performance time: %lld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_GT(test_perf_time,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	msleep(CPU_DELAY_TIME);
	writel(OS_CLOSE, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins));

	/*deinit cfg*/
	iounmap((void *)local_ptr);
err_deinit:
	usercfg[os_ins].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
err_ins:

	CASE_EXIT;
}

/*kernel cpu and os performance test: custom_irq_sync_spin*/
void ipc_test_perf_cpu_os_custom_irq_sync_spin(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	shm_addr = get_shm_addr(os_ins);
	EXPECT_NE(0, shm_addr);
	if (shm_addr == 0)
		goto err_ins;
	test_perf_time = get_perf_time(os_ins);
	EXPECT_NE(0, test_perf_time);
	if (test_perf_time == 0)
		goto err_ins;
	i = PERF_LOOP_CNT;
	tx_buf = NULL;
	usercfg[os_ins].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	local_ptr = (uint32_t *)ioremap_wc(shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr);
	if (!local_ptr)
		goto err_deinit;
	writel(SHM_INIT_VALUE, local_ptr);

	EXPECT_EQ(0, hb_ipc_open_instance(os_ins, &usercfg[os_ins]));
	writel(OS_SYNC_SPIN_OPEN, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	writel(OS_READY, local_ptr);
	msleep(CPU_DELAY_TIME);
	/*first loop, inaccurate delay*/
	EXPECT_EQ(0, hb_ipc_acquire_buf(os_ins, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(os_ins, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	ktime_get_real_ts64(&test_start_time);
	while (i--) {
		EXPECT_EQ(0, hb_ipc_acquire_buf(os_ins, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
		EXPECT_EQ(0, hb_ipc_send(os_ins, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	}

	ktime_get_real_ts64(&test_cur_time);
	test_dbg("performance time: %lld[ns]\n",
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	EXPECT_GT(test_perf_time,
		((test_cur_time.tv_sec - test_start_time.tv_sec) * TIME_SEC_TO_NS +
		(test_cur_time.tv_nsec - test_start_time.tv_nsec)) >> PERF_BIT_CNT);
	msleep(CPU_DELAY_TIME);
	writel(OS_CLOSE, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins));

	/*deinit cfg*/
	iounmap((void *)local_ptr);
err_deinit:
	usercfg[os_ins].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
err_ins:

	CASE_EXIT;
}

/******************************************************************************/
/*----------------------------------scenario testing--------------------------*/
/******************************************************************************/
/*kernel cpu and cpu scenario test case*/
/*kernel cpu and cpu scenario test: custom_irq_sync_sleep*/
void ipc_test_scen_cpu_cpu_custom_irq_sync_sleep(void)
{
	CASE_INIT;

	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	CASE_EXIT;
}

/*kernel cpu and cpu scenario test: custom_irq_sync_spin*/
void ipc_test_scen_cpu_cpu_custom_irq_sync_spin(void)
{
	CASE_INIT;

	/*valid timeout, callback no delay*/
	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	usercfg[TEST_INS_TX].timeout = 100;
	usercfg[TEST_INS_RX].timeout = 100;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	/*valid timeout, callback delay 100ms*/
	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	usercfg[TEST_INS_TX].timeout = 200;
	usercfg[TEST_INS_RX].timeout = 200;
	usercfg[TEST_INS_RX].custom_cfg.chans[TEST_CHAN].recv_callback = ipc_test_handler_timeout_valid;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	/*invalid timeout, callback delay 700ms*/
	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	usercfg[TEST_INS_TX].timeout = 200;
	usercfg[TEST_INS_RX].timeout = 200;
	usercfg[TEST_INS_RX].custom_cfg.chans[TEST_CHAN].recv_callback = ipc_test_handler_timeout_invalid;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(-ETIME, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	/*invalid timeout, timeout > 500ms*/
	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	usercfg[TEST_INS_TX].timeout = 1000;
	usercfg[TEST_INS_RX].timeout = 1000;
	usercfg[TEST_INS_RX].custom_cfg.chans[TEST_CHAN].recv_callback = ipc_test_handler_timeout_valid;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	usercfg[TEST_INS_RX].custom_cfg.chans[TEST_CHAN].recv_callback = ipc_test_handler;

	CASE_EXIT;
}

/*kernel cpu and cpu scenario test: custom_irq_async_spin*/
void ipc_test_scen_cpu_cpu_custom_irq_async_spin(void)
{
	CASE_INIT;

	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = ASYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = ASYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	CASE_EXIT;
}

/*kernel cpu and cpu scenario test: async send in callback*/
void ipc_test_scen_cpu_cpu_async_cb_tx(void)
{
	CASE_INIT;

	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = ASYNC_TRANS;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = ASYNC_TRANS;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	usercfg[TEST_INS_RX].custom_cfg.chans[TEST_CHAN].recv_callback = ipc_test_handler_send;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	spin_lock(&send_lock);
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	spin_unlock(&send_lock);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_RX].custom_cfg.chans[TEST_CHAN].recv_callback = ipc_test_handler;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	CASE_EXIT;
}

/*kernel cpu and cpu scenario test:using dts information*/
void ipc_test_scen_cpu_cpu_dts_cfg(void)
{
	CASE_INIT;

	/*init cfg*/
	tx_buf = NULL;
	tmp_tx = usercfg[TEST_INS_TX];
	tmp_rx = usercfg[TEST_INS_RX];
	tmp_tx.trans_flags = ASYNC_TRANS;
	tmp_tx.mbox_chan_idx = TEST_INS_TX;
	tmp_tx.custom_cfg.data_local_addr = 0;
	tmp_tx.custom_cfg.data_remote_addr = 0;
	tmp_tx.custom_cfg.data_size = 0;
	tmp_tx.custom_cfg.ctrl_local_addr = 0;
	tmp_tx.custom_cfg.ctrl_remote_addr = 0;
	tmp_tx.custom_cfg.ctrl_size = 0;
	tmp_rx.trans_flags = ASYNC_TRANS;
	tmp_rx.mbox_chan_idx = TEST_INS_RX;
	tmp_rx.custom_cfg.data_local_addr = 0;
	tmp_rx.custom_cfg.data_remote_addr = 0;
	tmp_rx.custom_cfg.data_size = 0;
	tmp_rx.custom_cfg.ctrl_local_addr = 0;
	tmp_rx.custom_cfg.ctrl_remote_addr = 0;
	tmp_rx.custom_cfg.ctrl_size = 0;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &tmp_tx));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &tmp_rx));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	CASE_EXIT;
}

/*kernel cpu and os scenario test case*/
/*kernel cpu and os scenario test: custom_irq_sync_sleep*/
void ipc_test_scen_cpu_os_custom_irq_sync_sleep(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	EXPECT_EQ(0, hb_ipc_acquire_buf(os_ins, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(os_ins, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);

	CASE_EXIT;
}

/*kernel cpu and os scenario test: custom_irq_sync_spin*/
void ipc_test_scen_cpu_os_custom_irq_sync_spin(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	EXPECT_EQ(0, hb_ipc_acquire_buf(os_ins, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(os_ins, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);

	CASE_EXIT;
}

/*kernel cpu and os scenario test: custom_irq_async_spin*/
void ipc_test_scen_cpu_os_custom_irq_async_spin(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	EXPECT_EQ(0, hb_ipc_acquire_buf(os_ins, TEST_CHAN, TEST_BUF_SIZE, &tx_buf));
	EXPECT_EQ(0, hb_ipc_send(os_ins, TEST_CHAN, tx_buf, TEST_BUF_SIZE));
	msleep(CPU_DELAY_TIME);

	CASE_EXIT;
}

/******************************************************************************/
/*----------------------------------reliability testing--------------------------*/
/******************************************************************************/
/*kernel cpu and cpu reliability test case*/
/*kernel cpu and cpu reliability test: custom_irq_sync_sleep*/
void ipc_test_rely_cpu_cpu_custom_irq_sync_sleep_24h(void)
{
	CASE_INIT;

	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		ret = hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf);
		if (ret < 0)
			break;
		ret = hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE);
		if (ret < 0)
			break;
		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	ret = 0;

	CASE_EXIT;
}

/*kernel cpu and cpu reliability test: custom_irq_sync_spin*/
void ipc_test_rely_cpu_cpu_custom_irq_sync_spin_24h(void)
{
	CASE_INIT;

	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		ret = hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf);
		if (ret < 0)
			break;
		ret = hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE);
		if (ret < 0)
			break;
		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	ret = 0;

	CASE_EXIT;
}

/*kernel cpu and cpu reliability test: custom_irq_async_spin*/
void ipc_test_rely_cpu_cpu_custom_irq_async_spin_24h(void)
{
	CASE_INIT;

	/*init cfg*/
	tx_buf = NULL;
	usercfg[TEST_INS_TX].trans_flags = ASYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = ASYNC_TRANS | SPIN_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;

	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_RX));

	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		ret = hb_ipc_acquire_buf(TEST_INS_TX, TEST_CHAN, TEST_BUF_SIZE, &tx_buf);
		if (ret < 0)
			break;
		ret = hb_ipc_send(TEST_INS_TX, TEST_CHAN, tx_buf, TEST_BUF_SIZE);
		if (ret < 0)
			break;
		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}

	EXPECT_EQ(0, ret);
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	/*deinit cfg*/
	usercfg[TEST_INS_TX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_TX].mbox_chan_idx = TEST_INS_TX;
	usercfg[TEST_INS_RX].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[TEST_INS_RX].mbox_chan_idx = TEST_INS_RX;
	ret = 0;

	CASE_EXIT;
}

/*kernel cpu and os reliability test case*/
/*kernel cpu and os reliability test: custom_irq_sync_sleep*/
void ipc_test_rely_cpu_os_custom_irq_sync_sleep_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
					TEST_BUF_SIZE, &tx_buf);
		if (ret < 0) {
			break;
		}

		ret = hb_ipc_send(os_ins, TEST_CHAN,
				tx_buf, TEST_BUF_SIZE);
		if (ret < 0) {
			break;
		}

		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}
	msleep(CPU_DELAY_TIME);

	CASE_EXIT;
}

/*kernel cpu and os reliability test: custom_irq_sync_spin*/
void ipc_test_rely_cpu_os_custom_irq_sync_spin_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
					TEST_BUF_SIZE, &tx_buf);
		if (ret < 0) {
			break;
		}

		ret = hb_ipc_send(os_ins, TEST_CHAN,
				tx_buf, TEST_BUF_SIZE);
		if (ret < 0) {
			break;
		}

		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}
	msleep(CPU_DELAY_TIME);

	CASE_EXIT;
}

/*kernel cpu and mcu reliability test: custom_irq_async_spin*/
void ipc_test_rely_cpu_os_custom_irq_async_spin_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	ktime_get_real_ts64(&test_start_time);
	ktime_get_real_ts64(&test_cur_time);
	while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
		ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
					TEST_BUF_SIZE, &tx_buf);
		if (ret < 0) {
			break;
		}

		ret = hb_ipc_send(os_ins, TEST_CHAN,
				tx_buf, TEST_BUF_SIZE);
		if (ret < 0) {
			break;
		}

		msleep(CPU_DELAY_TIME);
		ktime_get_real_ts64(&test_cur_time);
	}
	EXPECT_EQ(0, ret);
	msleep(CPU_DELAY_TIME);

	CASE_EXIT;
}

/*kernel cpu and os reliability test: multithreaded different channels*/
/*kernel cpu and os reliability test: custom_irq_sync_sleep_mul_chan*/
void ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_chan_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	thread_arg = os_ins;
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	test_thread = kthread_run(mul_chan_send_thread,
				  (void *)&thread_arg,
				  "test_thread_chan");
	if (!IS_ERR_OR_NULL(test_thread))
	{
		ktime_get_real_ts64(&test_start_time);
		ktime_get_real_ts64(&test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
			ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
						TEST_BUF_SIZE, &tx_buf);
			if (ret < 0) {
				break;
			}

			ret = hb_ipc_send(os_ins, TEST_CHAN,
					tx_buf, TEST_BUF_SIZE);
			if (ret < 0) {
				break;
			}
			test_err("test run time(s): %lld\n", test_cur_time.tv_sec - test_start_time.tv_sec);
			msleep(CPU_DELAY_TIME);
			ktime_get_real_ts64(&test_cur_time);
		}

		EXPECT_EQ(0, ret);
		(void)kthread_stop(test_thread);
	}

	msleep(CPU_DELAY_TIME);
	test_thread = NULL;

	CASE_EXIT;
}

/*kernel cpu and os reliability test: custom_irq_sync_spin_mul_chan*/
void ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_chan_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	thread_arg = os_ins;
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	test_thread = kthread_run(mul_chan_send_thread,
				  (void *)&thread_arg,
				  "test_thread_chan");
	if (!IS_ERR_OR_NULL(test_thread))
	{
		ktime_get_real_ts64(&test_start_time);
		ktime_get_real_ts64(&test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
			ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
						TEST_BUF_SIZE, &tx_buf);
			if (ret < 0) {
				break;
			}

			ret = hb_ipc_send(os_ins, TEST_CHAN,
					tx_buf, TEST_BUF_SIZE);
			if (ret < 0) {
				break;
			}

			msleep(CPU_DELAY_TIME);
			ktime_get_real_ts64(&test_cur_time);
		}

		EXPECT_EQ(0, ret);
		(void)kthread_stop(test_thread);
	}
	msleep(CPU_DELAY_TIME);
	/*deinit cfg*/
	test_thread = NULL;

	CASE_EXIT;
}

/*kernel cpu and mcu reliability test: custom_irq_async_spin_mul_chan*/
void ipc_test_rely_cpu_os_custom_irq_async_spin_mul_chan_24h(int32_t os_ins)
{
	CASE_INIT;
	/*init cfg*/
	thread_arg = os_ins;
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	test_thread = kthread_run(mul_chan_send_thread,
				  (void *)&thread_arg,
				  "test_thread_chan");
	if (!IS_ERR_OR_NULL(test_thread))
	{
		ktime_get_real_ts64(&test_start_time);
		ktime_get_real_ts64(&test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
			ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
						TEST_BUF_SIZE, &tx_buf);
			if (ret < 0) {
				break;
			}

			ret = hb_ipc_send(os_ins, TEST_CHAN,
					tx_buf, TEST_BUF_SIZE);
			if (ret < 0) {
				break;
			}

			msleep(CPU_DELAY_TIME);
			ktime_get_real_ts64(&test_cur_time);
		}

		EXPECT_EQ(0, ret);
		(void)kthread_stop(test_thread);
	}
	msleep(CPU_DELAY_TIME);

	/*deinit cfg*/
	test_thread = NULL;

	CASE_EXIT;
}

/*kernel cpu and os reliability test: multithreaded different instance*/
/*kernel cpu and os reliability test: custom_irq_sync_sleep_mul_ins*/
void ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_ins_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	shm_addr = get_shm_addr(os_ins);
	EXPECT_NE(0, shm_addr);
	if (shm_addr == 0)
		goto err_ins;
	tx_buf = NULL;

	usercfg[os_ins].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	thread_arg = os_ins + TEST_OFFSET;
	local_ptr = (uint32_t *)ioremap_wc(shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr);
	if (!local_ptr)
		goto err_deinit;
	writel(SHM_INIT_VALUE, local_ptr);

	EXPECT_EQ(0, hb_ipc_open_instance(os_ins, &usercfg[os_ins]));
	EXPECT_EQ(0, hb_ipc_open_instance(os_ins + TEST_OFFSET, &usercfg[os_ins + TEST_OFFSET]));
	writel(OS_SYNC_SLEEP_OPEN, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	writel(OS_READY, local_ptr);
	msleep(CPU_DELAY_TIME);
	test_thread = kthread_run(mul_ins_send_thread,
				  (void *)&thread_arg,
				  "test_thread_ins");
	if (!IS_ERR_OR_NULL(test_thread))
	{
		ktime_get_real_ts64(&test_start_time);
		ktime_get_real_ts64(&test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
			ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
						TEST_BUF_SIZE, &tx_buf);
			if (ret < 0) {
				break;
			}

			ret = hb_ipc_send(os_ins, TEST_CHAN,
					tx_buf, TEST_BUF_SIZE);
			if (ret < 0) {
				break;
			}

			msleep(CPU_DELAY_TIME);
			ktime_get_real_ts64(&test_cur_time);
		}

		EXPECT_EQ(0, ret);
		(void)kthread_stop(test_thread);
	}

	writel(OS_CLOSE, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins + TEST_OFFSET));
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins));

	/*deinit cfg*/
	iounmap((void *)local_ptr);
	test_thread = NULL;
err_deinit:

	usercfg[os_ins].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	ret = 0;
err_ins:

	CASE_EXIT;
}

/*kernel cpu and os reliability test: custom_irq_sync_spin_mul_chan*/
void ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_ins_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	shm_addr = get_shm_addr(os_ins);
	EXPECT_NE(0, shm_addr);
	if (shm_addr == 0)
		goto err_ins;
	tx_buf = NULL;

	usercfg[os_ins].trans_flags = SYNC_TRANS | SPIN_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	thread_arg = os_ins + TEST_OFFSET;
	local_ptr = (uint32_t *)ioremap_wc(shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr);
	if (!local_ptr)
		goto err_deinit;
	writel(SHM_INIT_VALUE, local_ptr);

	EXPECT_EQ(0, hb_ipc_open_instance(os_ins, &usercfg[os_ins]));
	EXPECT_EQ(0, hb_ipc_open_instance(os_ins + TEST_OFFSET, &usercfg[os_ins + TEST_OFFSET]));
	writel(OS_SYNC_SPIN_OPEN, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	writel(OS_READY, local_ptr);
	msleep(CPU_DELAY_TIME);

	test_thread = kthread_run(mul_ins_send_thread,
				  (void *)&thread_arg,
				  "test_thread_ins");
	if (!IS_ERR_OR_NULL(test_thread))
	{
		ktime_get_real_ts64(&test_start_time);
		ktime_get_real_ts64(&test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
			ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
						TEST_BUF_SIZE, &tx_buf);
			if (ret < 0) {
				break;
			}

			ret = hb_ipc_send(os_ins, TEST_CHAN,
					tx_buf, TEST_BUF_SIZE);
			if (ret < 0) {
				break;
			}

			msleep(CPU_DELAY_TIME);
			ktime_get_real_ts64(&test_cur_time);
		}

		EXPECT_EQ(0, ret);
		(void)kthread_stop(test_thread);
	}

	writel(OS_CLOSE, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins + TEST_OFFSET));
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins));

	/*deinit cfg*/
	iounmap((void *)local_ptr);
	test_thread = NULL;
err_deinit:

	usercfg[os_ins].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	ret = 0;
err_ins:

	CASE_EXIT;
}

/*kernel cpu and mcu reliability test: custom_irq_async_spin_mul_chan*/
void ipc_test_rely_cpu_os_custom_irq_async_spin_mul_ins_24h(int32_t os_ins)
{
	CASE_INIT;

	/*init cfg*/
	shm_addr = get_shm_addr(os_ins);
	EXPECT_NE(0, shm_addr);
	if (shm_addr == 0)
		goto err_ins;
	tx_buf = NULL;
	usercfg[os_ins].trans_flags = ASYNC_TRANS | SPIN_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	thread_arg = os_ins + TEST_OFFSET;
	local_ptr = (uint32_t *)ioremap_wc(shm_addr, SHM_SIZE);
	EXPECT_UNNULL(local_ptr);
	if (!local_ptr)
		goto err_deinit;
	writel(SHM_INIT_VALUE, local_ptr);

	EXPECT_EQ(0, hb_ipc_open_instance(os_ins, &usercfg[os_ins]));
	EXPECT_EQ(0, hb_ipc_open_instance(os_ins + TEST_OFFSET, &usercfg[os_ins + TEST_OFFSET]));
	writel(OS_OPEN, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_is_remote_ready(os_ins));
	writel(OS_READY, local_ptr);
	msleep(CPU_DELAY_TIME);

	test_thread = kthread_run(mul_ins_send_thread,
				  (void *)&thread_arg,
				  "test_thread_ins");
	if (!IS_ERR_OR_NULL(test_thread))
	{
		ktime_get_real_ts64(&test_start_time);
		ktime_get_real_ts64(&test_cur_time);
		while (test_cur_time.tv_sec - test_start_time.tv_sec < TEST_RELY_TIME) {
			ret = hb_ipc_acquire_buf(os_ins, TEST_CHAN,
						TEST_BUF_SIZE, &tx_buf);
			if (ret < 0) {
				break;
			}

			ret = hb_ipc_send(os_ins, TEST_CHAN,
					tx_buf, TEST_BUF_SIZE);
			if (ret < 0) {
				break;
			}

			msleep(CPU_DELAY_TIME);
			ktime_get_real_ts64(&test_cur_time);
		}

		EXPECT_EQ(0, ret);
		(void)kthread_stop(test_thread);
	}

	writel(OS_CLOSE, local_ptr);
	msleep(CPU_DELAY_TIME);
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins + TEST_OFFSET));
	EXPECT_EQ(0, hb_ipc_close_instance(os_ins));

	/*deinit cfg*/
	iounmap((void *)local_ptr);
	test_thread = NULL;
err_deinit:
	usercfg[os_ins].trans_flags = SYNC_TRANS | SLEEP_WAIT;
	usercfg[os_ins].mbox_chan_idx = os_ins;
	ret = 0;
err_ins:

	CASE_EXIT;
}

/******************************************************************************/
/*----------------------------------testability testing-----------------------*/
/******************************************************************************/
/*kernel testability test all case*/

/******************************************************************************/
/*----------------------------------test case number--------------------------*/
/******************************************************************************/

/******************************************************************************/
/*----------------------------------test command------------------------------*/
/******************************************************************************/
void command_handle(const char *buf)
{
	test_dbg("ipc test cmd: %s\n", buf);

	if (!strcmp(buf, "ipc_test_api_single_open_valid_ins"))
		ipc_test_api_single_open_valid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_open_valid_cfg"))
		ipc_test_api_single_open_valid_cfg();
	else if (!strcmp(buf, "ipc_test_api_single_open_invalid_ins"))
		ipc_test_api_single_open_invalid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_open_invalid_cfg"))
		ipc_test_api_single_open_invalid_cfg();
	else if (!strcmp(buf, "ipc_test_api_single_open_repeat"))
		ipc_test_api_single_open_repeat();
	else if (!strcmp(buf, "ipc_test_api_single_close_valid_ins"))
		ipc_test_api_single_close_valid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_close_invalid_ins"))
		ipc_test_api_single_close_invalid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_close_repeat"))
		ipc_test_api_single_close_repeat();
	else if (!strcmp(buf, "ipc_test_api_series_close"))
		ipc_test_api_series_close();
	else if (!strcmp(buf, "ipc_test_api_single_ready_valid_ins"))
		ipc_test_api_single_ready_valid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_ready_invalid_ins"))
		ipc_test_api_single_ready_invalid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_ready_repeat"))
		ipc_test_api_single_ready_repeat();
	else if (!strcmp(buf, "ipc_test_api_series_ready"))
		ipc_test_api_series_ready();
	else if (!strcmp(buf, "ipc_test_api_series_close_ready"))
		ipc_test_api_series_close_ready();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_valid_ins"))
		ipc_test_api_single_acquire_valid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_valid_chan"))
		ipc_test_api_single_acquire_valid_chan();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_valid_size"))
		ipc_test_api_single_acquire_valid_size();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_valid_buf"))
		ipc_test_api_single_acquire_valid_buf();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_invalid_ins"))
		ipc_test_api_single_acquire_invalid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_invalid_chan"))
		ipc_test_api_single_acquire_invalid_chan();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_invalid_size"))
		ipc_test_api_single_acquire_invalid_size();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_invalid_buf"))
		ipc_test_api_single_acquire_invalid_buf();
	else if (!strcmp(buf, "ipc_test_api_single_acquire_repeat"))
		ipc_test_api_single_acquire_repeat();
	else if (!strcmp(buf, "ipc_test_api_series_acquire"))
		ipc_test_api_series_acquire();
	else if (!strcmp(buf, "ipc_test_api_series_close_acquire"))
		ipc_test_api_series_close_acquire();
	else if (!strcmp(buf, "ipc_test_api_single_release_valid_ins"))
		ipc_test_api_single_release_valid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_release_valid_chan"))
		ipc_test_api_single_release_valid_chan();
	else if (!strcmp(buf, "ipc_test_api_single_release_valid_buf"))
		ipc_test_api_single_release_valid_buf();
	else if (!strcmp(buf, "ipc_test_api_single_release_invalid_ins"))
		ipc_test_api_single_release_invalid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_release_invalid_chan"))
		ipc_test_api_single_release_invalid_chan();
	else if (!strcmp(buf, "ipc_test_api_single_release_invalid_buf"))
		ipc_test_api_single_release_invalid_buf();
	else if (!strcmp(buf, "ipc_test_api_single_release_repeat"))
		ipc_test_api_single_release_repeat();
	else if (!strcmp(buf, "ipc_test_api_series_release"))
		ipc_test_api_series_release();
	else if (!strcmp(buf, "ipc_test_api_series_open_release"))
		ipc_test_api_series_open_release();
	else if (!strcmp(buf, "ipc_test_api_series_close_release"))
		ipc_test_api_series_close_release();
	else if (!strcmp(buf, "ipc_test_api_single_send_valid_ins"))
		ipc_test_api_single_send_valid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_send_valid_chan"))
		ipc_test_api_single_send_valid_chan();
	else if (!strcmp(buf, "ipc_test_api_single_send_valid_size"))
		ipc_test_api_single_send_valid_size();
	else if (!strcmp(buf, "ipc_test_api_single_send_valid_buf"))
		ipc_test_api_single_send_valid_buf();
	else if (!strcmp(buf, "ipc_test_api_single_send_invalid_ins"))
		ipc_test_api_single_send_invalid_ins();
	else if (!strcmp(buf, "ipc_test_api_single_send_invalid_chan"))
		ipc_test_api_single_send_invalid_chan();
	else if (!strcmp(buf, "ipc_test_api_single_send_invalid_size"))
		ipc_test_api_single_send_invalid_size();
	else if (!strcmp(buf, "ipc_test_api_single_send_invalid_buf"))
		ipc_test_api_single_send_invalid_buf();
	else if (!strcmp(buf, "ipc_test_api_single_send_repeat"))
		ipc_test_api_single_send_repeat();
	else if (!strcmp(buf, "ipc_test_api_series_send"))
		ipc_test_api_series_send();
	else if (!strcmp(buf, "ipc_test_api_series_open_send"))
		ipc_test_api_series_open_send();
	else if (!strcmp(buf, "ipc_test_api_series_close_send"))
		ipc_test_api_series_close_send();
	else if (!strcmp(buf, "ipc_test_api_series_normal"))
		ipc_test_api_series_normal();
	else if (!strcmp(buf, "ipc_test_api_loop_open_close"))
		ipc_test_api_loop_open_close();
	else if (!strcmp(buf, "ipc_test_api_loop_acquire_release"))
		ipc_test_api_loop_acquire_release();
	else if (!strcmp(buf, "test_func_cpu_cpu_reconnect_open1"))
		test_func_cpu_cpu_reconnect_open1();
	else if (!strcmp(buf, "test_func_cpu_cpu_reconnect_open1_tx"))
		test_func_cpu_cpu_reconnect_open1_tx();
	else if (!strcmp(buf, "test_func_cpu_cpu_reconnect_open2"))
		test_func_cpu_cpu_reconnect_open2();
	else if (!strcmp(buf, "test_func_cpu_cpu_reconnect_open2_tx"))
		test_func_cpu_cpu_reconnect_open2_tx();
	else if (!strcmp(buf, "test_func_cpu_cpu_reconnect_close_tx"))
		test_func_cpu_cpu_reconnect_close_tx();
	else if (!strcmp(buf, "ipc_test_perf_cpu_mcu_custom_irq_sync_sleep"))
		ipc_test_perf_cpu_os_custom_irq_sync_sleep(MCU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_perf_cpu_vdsp_custom_irq_sync_sleep"))
		ipc_test_perf_cpu_os_custom_irq_sync_sleep(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_perf_cpu_bpu_custom_irq_sync_sleep"))
		ipc_test_perf_cpu_os_custom_irq_sync_sleep(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_perf_cpu_mcu_custom_irq_sync_spin"))
		ipc_test_perf_cpu_os_custom_irq_sync_spin(MCU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_perf_cpu_vdsp_custom_irq_sync_spin"))
		ipc_test_perf_cpu_os_custom_irq_sync_spin(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_perf_cpu_bpu_custom_irq_sync_spin"))
		ipc_test_perf_cpu_os_custom_irq_sync_spin(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_cpu_custom_irq_sync_sleep"))
		ipc_test_scen_cpu_cpu_custom_irq_sync_sleep();
	else if (!strcmp(buf, "ipc_test_scen_cpu_cpu_custom_irq_sync_spin"))
		ipc_test_scen_cpu_cpu_custom_irq_sync_spin();
	else if (!strcmp(buf, "ipc_test_scen_cpu_cpu_custom_irq_async_spin"))
		ipc_test_scen_cpu_cpu_custom_irq_async_spin();
	else if (!strcmp(buf, "ipc_test_scen_cpu_cpu_async_cb_tx"))
		ipc_test_scen_cpu_cpu_async_cb_tx();
	else if (!strcmp(buf, "ipc_test_scen_cpu_cpu_dts_cfg"))
		ipc_test_scen_cpu_cpu_dts_cfg();
	else if (!strcmp(buf, "ipc_test_multithread_same_ins_same_channel_open_repeated"))
		ipc_test_multithread_same_ins_same_channel_open_repeated();
	else if (!strcmp(buf, "ipc_test_multithread_same_ins_same_channel_send_close"))
		ipc_test_multithread_same_ins_same_channel_send_close();
	else if (!strcmp(buf, "ipc_test_multithread_same_ins_same_channel_data_check"))
		ipc_test_multithread_same_ins_same_channel_data_check();
	else if (!strcmp(buf, "ipc_test_scen_cpu_mcu_custom_irq_sync_sleep"))
		ipc_test_scen_cpu_os_custom_irq_sync_sleep(TEST_MCU_SYNC_SLEEP_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_vdsp_custom_irq_sync_sleep"))
		ipc_test_scen_cpu_os_custom_irq_sync_sleep(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_bpu_custom_irq_sync_sleep"))
		ipc_test_scen_cpu_os_custom_irq_sync_sleep(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_mcu_custom_irq_sync_spin"))
		ipc_test_scen_cpu_os_custom_irq_sync_spin(TEST_MCU_SYNC_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_vdsp_custom_irq_sync_spin"))
		ipc_test_scen_cpu_os_custom_irq_sync_spin(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_bpu_custom_irq_sync_spin"))
		ipc_test_scen_cpu_os_custom_irq_sync_spin(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_mcu_custom_irq_async_spin"))
		ipc_test_scen_cpu_os_custom_irq_async_spin(TEST_MCU_ASYNC_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_vdsp_custom_irq_async_spin"))
		ipc_test_scen_cpu_os_custom_irq_async_spin(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_scen_cpu_bpu_custom_irq_async_spin"))
		ipc_test_scen_cpu_os_custom_irq_async_spin(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_cpu_custom_irq_sync_sleep_24h"))
		ipc_test_rely_cpu_cpu_custom_irq_sync_sleep_24h();
	else if (!strcmp(buf, "ipc_test_rely_cpu_cpu_custom_irq_sync_spin_24h"))
		ipc_test_rely_cpu_cpu_custom_irq_sync_spin_24h();
	else if (!strcmp(buf, "ipc_test_rely_cpu_cpu_custom_irq_async_spin_24h"))
		ipc_test_rely_cpu_cpu_custom_irq_async_spin_24h();
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_sync_sleep_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_24h(TEST_MCU_SYNC_SLEEP_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_sync_sleep_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_sync_sleep_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_sync_spin_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_24h(TEST_MCU_SYNC_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_sync_spin_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_sync_spin_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_async_spin_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_24h(TEST_MCU_ASYNC_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_async_spin_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_async_spin_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_sync_sleep_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_chan_24h(TEST_MCU_SYNC_SLEEP_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_sync_sleep_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_chan_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_sync_sleep_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_chan_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_sync_spin_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_chan_24h(TEST_MCU_SYNC_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_sync_spin_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_chan_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_sync_spin_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_chan_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_async_spin_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_mul_chan_24h(TEST_MCU_ASYNC_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_async_spin_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_mul_chan_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_async_spin_mul_chan_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_mul_chan_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_sync_sleep_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_ins_24h(MCU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_sync_sleep_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_ins_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_sync_sleep_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_sleep_mul_ins_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_sync_spin_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_ins_24h(MCU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_sync_spin_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_ins_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_sync_spin_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_sync_spin_mul_ins_24h(BPU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_mcu_custom_irq_async_spin_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_mul_ins_24h(MCU_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_vdsp_custom_irq_async_spin_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_mul_ins_24h(VDSP_TEST_INS);
	else if (!strcmp(buf, "ipc_test_rely_cpu_bpu_custom_irq_async_spin_mul_ins_24h"))
		ipc_test_rely_cpu_os_custom_irq_async_spin_mul_ins_24h(BPU_TEST_INS);
	else
		test_err("ipc test invalid command: %s\n", buf);
}
