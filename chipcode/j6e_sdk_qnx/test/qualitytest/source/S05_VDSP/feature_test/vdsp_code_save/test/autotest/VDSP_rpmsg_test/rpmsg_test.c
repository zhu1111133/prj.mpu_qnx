#include <string.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_rpmsg_interface.h"
#include "rpmsg_lib_internal.h"
#include "driver/platform.h"
#include <xtensa/xos.h>
#include "hb_vdsp_common.h"
#include "../hwlock_test/comm_test.h"
#include "../../../bsp_project/driver/hwspinlock/common/hb_hwspinlock.h"
#include "../../../bsp_project/driver/hwspinlock/common/hwspinlock_hardware.h"


// #define RPMSG_TRANS_SIZE			           (32)
#define NORMAL_TIMEOUT		20
#define RPMSG_TRANS_SIZE	(64)
#define TEST_SLEEP_1MS		(1u)//ms

extern XosEvent event_sync;
// static rpmsg_server_tc_flag;

extern rpmsg_handle *handle;


void rpmsg_test() 
{
// 	int32_t ret = 0, result = -1, flag_rpmsg = 0;
// 	int8_t buffer_rev[RPMSG_TRANS_SIZE] = {0};

//     wait_link_up();
// #ifdef CONFIG_VDSP0
// 	ret = hb_rpmsg_start_server("dcore0_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle);
// 	if (ret != 0) {
// 		DSP_ERR("hb_rpmsg_start_server fail!\n");
// 	}
//     rpmsg_server_tc_flag = 1;
 
// #elif CONFIG_VDSP1
// 	ret = hb_rpmsg_start_server("dcore1_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle);
// 	if (ret != 0) {
// 		DSP_ERR("hb_rpmsg_start_server fail!\n");
// 	}
//     rpmsg_server_tc_flag = 1;
// #endif

//     DSP_INFO("ATTENTION!!! This Firmware is only used to test!!!\n");
//     xos_event_set(&event_sync, 2);
	
// 	while (1) {
// 		ret = hb_rpmsg_recv(handle, (char *)buffer_rev, RPMSG_TRANS_SIZE);
// 		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buffer_rev);

// 		if (ret < 0) {
// 			DSP_ERR("[ERROR] hb_rpmsg_recv fail,cmd is NULL\n");
// 			break;
// 		}
        
//         ret = hb_rpmsg_send(handle, (char *)buffer_rev, RPMSG_TRANS_SIZE);
// 		if (ret < 0) {
// 			DSP_ERR("[ERROR] hb_rpmsg_send fail\n", ret);
// 		}
// 		flag_rpmsg++;
// 		if (flag_rpmsg == 10) {
// 			DSP_INFO("test vdsp rpmsg finish\n");
//             ret = hb_rpmsg_stop_server(handle);
// 			if (ret < 0) {
// 				DSP_ERR("test vdsp rpmsg finish");
// 			}
// 			break;
// 		}

//     }
}

int32_t hb_libipchal_loopback_thread(int test_case_number);

static XosThread work_thread_tcb_server1;
static XosThread work_thread_tcb_server2;
static uint8_t thread_stack1[HB_THREAD_STACK_SIZE_1];
static uint8_t thread_stack2[HB_THREAD_STACK_SIZE_1];
static int32_t thread_work_start1(void *arg, int32_t unused) {
    DSP_INFO("ready to start thread_ipcf 1 \n");
	hb_libipchal_loopback_thread(0);
    return 0;
}

static int32_t thread_work_start2(void *arg, int32_t unused) {
	int32_t ret = 0;
	uint32_t timeout = 100u;
	uint32_t lock_cnt = 0u;

    DSP_INFO("ready to start thread_ipcf 2 \n");
	while (1) {
		lock_cnt++;
		ret = hb_hwspinlock_lock(150, timeout, SWLOCK_MODE);
		if (ret < 0) {
			DSP_INFO("hb_hwspinlock_lock error, ret = %d\n", ret);
		}

		xos_thread_sleep_msec(TEST_SLEEP_1MS);
		ret = hb_hwspinlock_unlock(150);
		if (ret < 0) {
			DSP_INFO("hb_hwspinlock_unlock error, ret = %d\n", ret);
		}
		if (lock_cnt % 1000u == 10u) {
			DSP_INFO("LockId[%u]\t LockCount[%u]\n",
				150, lock_cnt);
		}

		xos_thread_sleep_msec(TEST_SLEEP_1MS);
	}
    return 0;
}


int acore_link_rpmsg() {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
	char big_buf[240] = {0};
	int32_t flag_ipcf = 0;
    wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)big_buf, sizeof(big_buf));
		ret = hb_rpmsg_send(handle, (char *)big_buf, sizeof(big_buf));
		// DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", big_buf);
		if (flag_ipcf == 0 && strcmp(big_buf, "acore_link_ipcf"))
		{
			flag_ipcf = 1;
			DSP_INFO("ready to start thread_ipcf \n");
			ret = xos_thread_create(&work_thread_tcb_server1, 0, thread_work_start1, NULL,
					"start_work_xos_test_thread1", thread_stack1, sizeof(thread_stack1)/sizeof(thread_stack1[0]), 7, 0, 0);
			ret = xos_thread_create(&work_thread_tcb_server2, 0, thread_work_start2, NULL,
					"start_work_xos_test_thread2", thread_stack2, sizeof(thread_stack2)/sizeof(thread_stack2[0]), 7, 0, 0);
		}
	}
	ret = xos_thread_join(&work_thread_tcb_server1, &ret);
	if (ret < 0) {
		xos_fatal_error(-1, "Error joining thread thread_work_start1\n");
	}
	ret = xos_thread_join(&work_thread_tcb_server2, &ret);
	if (ret < 0) {
		xos_fatal_error(-1, "Error joining thread thread_work_start2\n");
	}

	xos_thread_delete(&work_thread_tcb_server1);
	xos_thread_delete(&work_thread_tcb_server2);
	return ret;
}


int data_change_rpmsg() {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
	char big_buf[240] = {0};
    wait_link_up();
	// ret = hb_rpmsg_send(handle, "begin", 32);
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)big_buf, sizeof(big_buf));
		ret = hb_rpmsg_send(handle, (char *)big_buf, sizeof(big_buf));
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", big_buf);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}

int null_data_rpmsg() {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
	char null_buf[32] = {0};
    wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)null_buf, sizeof(null_buf));
		ret = hb_rpmsg_send(handle, (char *)null_buf, sizeof(null_buf));
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", null_buf);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}

int test_rpmsg_performance() {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
	char buffer_rev[240] = {0};
    wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)buffer_rev, sizeof(buffer_rev));
		ret = hb_rpmsg_send(handle, (char *)buffer_rev, sizeof(buffer_rev));
		// DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buffer_rev);
		flag_rpmsg++;
		if (flag_rpmsg == 3000000) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}


int mix_data_rpmsg() {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
	char big_buf[240] = {0};
	char small_buf[1] = {0};
    wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)big_buf, sizeof(big_buf));
		ret = hb_rpmsg_send(handle, (char *)big_buf, sizeof(big_buf));
		DSP_INFO("hb_rpmsg_recv success,big_buf is %s\n", big_buf);
		ret = hb_rpmsg_recv(handle, (char *)small_buf, sizeof(small_buf));
		ret = hb_rpmsg_send(handle, (char *)small_buf, sizeof(small_buf));
		DSP_INFO("hb_rpmsg_recv success,small_buf is %c\n", small_buf[0]);
		//A single character will be interpreted as a control character
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}


int send_len_error_rpmsg() {
    int32_t ret = 0;
	int8_t buffer_rev[RPMSG_TRANS_SIZE] = {0};
	int32_t flag_rpmsg = 0;	
    wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)buffer_rev, sizeof(buffer_rev));
		ret = hb_rpmsg_send(handle, (char *)buffer_rev, sizeof(buffer_rev) + 1);
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buffer_rev);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}


int recv_len_error_rpmsg() {
    int32_t ret = 0;
	int8_t buffer_rev[RPMSG_TRANS_SIZE] = {0};
	int32_t flag_rpmsg = 0;
    wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)buffer_rev, sizeof(buffer_rev) + 1);
		ret = hb_rpmsg_send(handle, (char *)buffer_rev, sizeof(buffer_rev));
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buffer_rev);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}

int recv_timeout_rpmsg() {
    int32_t ret = 0, result = -1;
	int8_t buffer_rev[RPMSG_TRANS_SIZE] = {0};
	int8_t buffer_rev1[240] = {0};
	int32_t flag_rpmsg = 0;
    wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv_timeout(handle, (char *)buffer_rev, sizeof(buffer_rev), NORMAL_TIMEOUT);
		ret = hb_rpmsg_send_timeout(handle, (char *)buffer_rev, sizeof(buffer_rev), NORMAL_TIMEOUT);
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buffer_rev);
		ret = hb_rpmsg_recv_timeout(handle, (char *)buffer_rev1, sizeof(buffer_rev1), 1000);
		ret = hb_rpmsg_send_timeout(handle, (char *)buffer_rev1, sizeof(buffer_rev1), 1000);
		DSP_INFO("hb_rpmsg_recv1 success,cmd is %s\n", buffer_rev1);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}

int recv_no_block_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	int32_t flag_rpmsg = 0;
	wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv(handle, (char *)buf, sizeof(buf));
		ret = hb_rpmsg_send(handle, (char *)buf, sizeof(buf));
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buf);
		flag_rpmsg++;
		if (flag_rpmsg == 10000) {
			printf("test vdsp rpmsg finish\n");
			break;
		}

	}
	return ret;
}

int recv_no_block_timeout_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	int32_t flag_rpmsg = 0;
	wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv_timeout(handle, (char *)buf, sizeof(buf), NORMAL_TIMEOUT);
		ret = hb_rpmsg_send_timeout(handle, (char *)buf, sizeof(buf), NORMAL_TIMEOUT);
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buf);
		flag_rpmsg++;
		if (flag_rpmsg == 10000) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}


int recv_kill_and_continue_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	int32_t flag_rpmsg = 0;
	wait_link_up();
    while(1)
	{
		ret = hb_rpmsg_recv_timeout(handle, (char *)buf, sizeof(buf), NORMAL_TIMEOUT);
		ret = hb_rpmsg_send_timeout(handle, (char *)buf, sizeof(buf), NORMAL_TIMEOUT);
		DSP_INFO("hb_rpmsg_recv success,cmd is %s\n", buf);
		flag_rpmsg++;
		if (flag_rpmsg == 1000) {
			printf("test vdsp rpmsg finish\n");
			break;
		}
	}
	return ret;
}

