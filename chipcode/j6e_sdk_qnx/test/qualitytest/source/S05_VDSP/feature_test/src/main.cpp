      
/*
 *			 COPYRIGHT NOTICE
 *		 Copyright 2020 Horizon Robotics, Inc.
 *			 All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// #include <sys/types.h>
// #include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
// #include <sys/time.h>
#include <errno.h>
// #include <sys/ioctl.h>
#include <rpmsg_lib.h>
#include <hb_mem_mgr.h>
#include "hb_rpmsg_interface.h"
#include "libstart_and_stop/test_lib.h"
#include <limits.h>
#include <gtest/gtest.h>
#include <rpmsg_lib.h>
#include <hb_vdsp_mgr.h>

#define VALID_TEST_NO_MIN	(0)
#define VALID_TEST_NO_MAX	(31)
#define MEM_ALLOC_SIZE		(1024)
#define RPMSG_TRANS_SIZE	(64)
#define RAMDOM_VAL			(100)
#define TEST_VAL			(0xaa)
#define NORMAL_TIMEOUT		20

#define DSP0_TC_SERVER_NAME	"dcore0_rpmsg_op"
#define DSP1_TC_SERVER_NAME	"dcore1_rpmsg_op"
#define MAX_IPCF_LENGTH 256
char CFG_FILE[MAX_IPCF_LENGTH] = "";
static int32_t ready_vdsp_id = 0;



static struct rpmsg_handle *handle = NULL;
extern int test_ipcfhal_loopback_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_normal_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_only1bit_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_only1k_test(const char* serverName, const char* message);
extern int test_ipcfhal_randomdata_and_randomlength_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_randomdata_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_error1_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_error2_test(const char* serverName, const char* message);
extern int test_ipcfhal_rxtx_error_test(const char* serverName, const char* message);
extern int test_ipcfhal_rxtx_error1_test(const char* serverName, const char* message);
extern int test_ipcfhal_performance(const char* serverName, const char* message);
extern int test_ipcfhal_bandwidth_test(const char* serverName, const char* message);
extern int hb_libipchal_two_thread_single(const char* serverName, const char* message);
extern int hb_libipchal_four_thread_single(const char* serverName, const char* message);
extern int hb_libipchal_two_thread_two_instance(const char* serverName, const char* message);
extern int hb_libipchal_two_thread_three_instance(const char* serverName, const char* message);

extern int test_ipcfhal_mixdata_only1bit_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_only1k_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_randomdata_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_error1_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_error2_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_rxtx_error_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_rxtx_error1_callback_test(const char* serverName, const char* message);
extern int hb_libipchal_three_ins_more_channel_more_thread_callback(const char* serverName, const char* message);
extern int hb_libipchal_one_ins_more_channel_more_thread_callback(const char* serverName, const char* message);
extern int test_ipcfhal_mixdata_normal_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_rxtx_counterror_callback_test(const char* serverName, const char* message);
extern int test_ipcfhal_callback_performance(const char* serverName, const char* message);
extern int test_ipcfhal_bandwidth_callback_test(const char* serverName, const char* message);
extern int hb_libipchal_three_ins_more_channel_more_thread_half_callback(const char* serverName, const char* message);
extern int hb_libipchal_three_ins_more_channel_more_thread_addtime_callback(const char* serverName, const char* message);

extern int test_vdsp_control_timesync(const char* serverName, const char* message);
extern int test_all_mem_copy(const char* serverName, const char* message);
extern int acore_link_level_testing(const char* serverName, const char* message);
extern int hb_libipchal_three_ins_more_channel_more_thread(const char* serverName, const char* message);
extern int hb_libipchal_one_ins_more_channel_more_thread(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_flow_func(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_deviation(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_deviation_repeat(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_reduce(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_repeat(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_no_address(const char* serverName, const char* message);
extern int test_hb_vdsp_unmap_four(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_exceed(const char* serverName, const char* message);
extern int test_hb_vdsp_mmu_map_4kb1(const char* serverName, const char* message);





int test_log_level(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }

    // Assuming RPMSG_TRANS_SIZE is the correct size for your message
    ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);

    printf("hb_rpmsg_recv success, acore recv is %s\n", buf);

    usleep(1000);
    hb_rpmsg_disconnect_server(handle);

    return ret;
}



int normal_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }

    // Assuming RPMSG_TRANS_SIZE is the correct size for your message
    ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
    printf("hb_rpmsg_recv success, acore recv is %s\n", buf);

    usleep(1000);
    hb_rpmsg_disconnect_server(handle);

    return ret;
}


int data_change_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
    struct timespec tv;
	int64_t start, end, between;
	int32_t flag_rpmsg = 0;
	char big_buf[240] = {0};
	char big_buf1[240] = {0};
    for (int i = 0; i < 240; i++)
    {
	    int random_ascii = rand() % 52;
        if (random_ascii < 26) {
            big_buf[i] = 'A' + random_ascii;
        } else {
            big_buf[i] = 'a' + (random_ascii - 26);
        }
    }

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
    while(1)
	{
	    clock_gettime(CLOCK_REALTIME, &tv);
		start = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		ret = hb_rpmsg_send(handle, (char *)big_buf, sizeof(big_buf));
		ret = hb_rpmsg_recv(handle, (char *)big_buf1, sizeof(big_buf1));
		printf("hb_rpmsg_recv success,acore recv is %s\n", big_buf1);
	    clock_gettime(CLOCK_REALTIME, &tv);
		end = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		between = end - start;
		printf ("start=%ld, end=%ld, between=%ld\n", start, end, between);
		if (between > 100) {
			break;
		}
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test Acore rpmsg finish\n");
			break;
		}
	}
	ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	hb_rpmsg_disconnect_server(handle);

	return ret;
}



int null_data_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
    struct timespec tv;
	int64_t start, end, between;
	int32_t flag_rpmsg = 0;
	char null_buf[32] = {0};
	char null_buf1[32] = {0};

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
    while(1)
	{
	    clock_gettime(CLOCK_REALTIME, &tv);
		start = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		ret = hb_rpmsg_send(handle, (char *)null_buf, sizeof(null_buf));
		ret = hb_rpmsg_recv(handle, (char *)null_buf1, sizeof(null_buf1));
		printf("hb_rpmsg_recv success,acore recv is %s\n", null_buf1);
	    clock_gettime(CLOCK_REALTIME, &tv);
		end = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		between = end - start;
		printf ("start=%ld, end=%ld, between=%ld\n", start, end, between);
		if (between > 100) {
			break;
		}
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test Acore rpmsg finish\n");
			break;
		}

	}
	ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	hb_rpmsg_disconnect_server(handle);
	return ret;
}


int mix_data_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	int32_t flag_rpmsg = 0;
	char big_buf[240] = {0};
	char big_buf1[240] = {0};
	char small_buf[1] = {0};
	char small_buf1[1] = {0};
    for (int i = 0; i < 240; i++)
    {
	    int random_ascii = rand() % 52;
        if (random_ascii < 26) {
            big_buf[i] = 'A' + random_ascii;
        } else {
            big_buf[i] = 'a' + (random_ascii - 26);
        }
    }
	small_buf[0] = 'A';
    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
    // ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
    while(1)
	{
		ret = hb_rpmsg_send(handle, (char *)big_buf, sizeof(big_buf));
		ret = hb_rpmsg_recv(handle, (char *)big_buf1, sizeof(big_buf1));
		printf("hb_rpmsg_recv success,acore recv  big_buf1 is %s\n", big_buf1);
		ret = hb_rpmsg_send(handle, (char *)small_buf, sizeof(small_buf));
		ret = hb_rpmsg_recv(handle, (char *)small_buf1, sizeof(small_buf1));
		printf("hb_rpmsg_recv success,acore recv small_buf1 is %c\n", small_buf1[0]);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test Acore rpmsg finish\n");
			break;
		}

	}
	ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	hb_rpmsg_disconnect_server(handle);

	return ret;
}

int send_len_error_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	unsigned char buf1[RPMSG_TRANS_SIZE];
	unsigned char buf2[RPMSG_TRANS_SIZE];
	int32_t flag_rpmsg = 0;
	strcpy((char*)buf1, "vdsp_test09");

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
    while(1)
	{
		// +1就会报错接收超时可以接收，奇怪的点是会影响后续的rpmsg通信
		ret = hb_rpmsg_send(handle, (char *)buf1, sizeof(buf1) + 1);
		ret = hb_rpmsg_recv(handle, (char *)buf2, sizeof(buf2));
		printf("hb_rpmsg_recv success,acore recv is %s\n", buf2);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test Acore rpmsg finish\n");
			break;
		}

	}
	ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	hb_rpmsg_disconnect_server(handle);

	return ret;
}

int recv_len_error_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	unsigned char buf1[RPMSG_TRANS_SIZE];
	unsigned char buf2[RPMSG_TRANS_SIZE];
	int32_t flag_rpmsg = 0;
	strcpy((char*)buf1, "vdsp_test10");

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
	while(1)
	{
		ret = hb_rpmsg_send(handle, (char *)buf1, sizeof(buf1));
		ret = hb_rpmsg_recv(handle, (char *)buf2, sizeof(buf2) + 1);
		printf("hb_rpmsg_recv success,acore recv is %s\n", buf2);
		usleep(100);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test Acore rpmsg finish\n");
			break;
		}

	}
	ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	hb_rpmsg_disconnect_server(handle);

	return ret;
}

int recv_timeout_rpmsg(const char* serverName, const char* message) {
	int32_t ret = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	unsigned char buf1[RPMSG_TRANS_SIZE];
	unsigned char buf2[RPMSG_TRANS_SIZE];
	unsigned char buf3[240];
	unsigned char buf4[240];
	int32_t flag_rpmsg = 0;
	strcpy((char*)buf1, "vdsp_test12");
	for (int i = 0; i < 240; i++)
    {
	    int random_ascii = rand() % 52;
        if (random_ascii < 26) {
            buf3[i] = 'A' + random_ascii;
        } else {
            buf3[i] = 'a' + (random_ascii - 26);
        }
    }


    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);  
	//此处跑两次结果不太一样，有点奇怪 recv_dump_error_message不清楚报错打印
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
    while(1)
	{
		ret = hb_rpmsg_send_timeout(handle, (char *)buf1, sizeof(buf1), NORMAL_TIMEOUT);
	    ret = hb_rpmsg_recv_timeout(handle, (char *)buf2, sizeof(buf2), NORMAL_TIMEOUT);
		printf("hb_rpmsg_recv success,acore recv is %s\n", buf2);
		ret = hb_rpmsg_send_timeout(handle, (char *)buf3, sizeof(buf3), 1000);
	    ret = hb_rpmsg_recv_timeout(handle, (char *)buf4, sizeof(buf4), 1000);
		printf("hb_rpmsg_recv success,acore recv is %s\n", buf4);
		flag_rpmsg++;
		if (flag_rpmsg == 10) {
			printf("test Acore rpmsg finish\n");
			break;
		}

	}
	ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	hb_rpmsg_disconnect_server(handle);

	return ret;
}

int recv_no_block_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	unsigned char buf1[RPMSG_TRANS_SIZE];
	strcpy((char*)buf, "vdsp_test14");

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_NONBLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	// ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	// usleep(1000);
	while(1)
	{
		// Assuming RPMSG_TRANS_SIZE is the correct size for your message
		ret = hb_rpmsg_send(handle, (char *)buf, RPMSG_TRANS_SIZE);
		ret = hb_rpmsg_recv(handle, (char *)buf1, RPMSG_TRANS_SIZE);
		printf("hb_rpmsg_recv success,acore recv is %s\n", buf1);
		flag_rpmsg++;
		if (flag_rpmsg == 101) {
			printf("test Acore rpmsg finish\n");
			break;
		}
	}
	// strcpy((char*)buf, "");
    // // ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	// // printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
    // usleep(1000);
    hb_rpmsg_disconnect_server(handle);

	return ret;
}

int recv_no_block_timeout_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	unsigned char buf1[RPMSG_TRANS_SIZE];
	strcpy((char*)buf, "vdsp_test16");

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_NONBLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	// ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	// usleep(1000);
	while(1)
	{
		// Assuming RPMSG_TRANS_SIZE is the correct size for your message
		ret = hb_rpmsg_send_timeout(handle, (char *)buf, sizeof(buf), NORMAL_TIMEOUT);
	    ret = hb_rpmsg_recv_timeout(handle, (char *)buf1, sizeof(buf1), NORMAL_TIMEOUT);
		printf("hb_rpmsg_recv success,acore recv is %s\n", buf1);
		flag_rpmsg++;
		if (flag_rpmsg == 100) {
			printf("test Acore rpmsg finish\n");
			break;
		}
	}
	// strcpy((char*)buf, "");
    // ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	// printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
    // usleep(1000);
    hb_rpmsg_disconnect_server(handle);

	return ret;
}

int recv_kill_and_continue_rpmsg(const char* serverName, const char* message) {
    int32_t ret = 0;
	int32_t flag_rpmsg = 0;
    unsigned char buf[RPMSG_TRANS_SIZE];
	unsigned char buf1[RPMSG_TRANS_SIZE];
	strcpy((char*)buf, "vdsp_test17");

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
	while(1)
	{
		// Assuming RPMSG_TRANS_SIZE is the correct size for your message
		ret = hb_rpmsg_send(handle, (char *)buf, RPMSG_TRANS_SIZE);
		ret = hb_rpmsg_recv(handle, (char *)buf1, RPMSG_TRANS_SIZE);
		printf("hb_rpmsg_recv success,acore recv is %s\n", buf1);
		flag_rpmsg++;
		if (flag_rpmsg == 1000) {
			printf("test Acore rpmsg finish\n");
			break;
		}
	}
	strcpy((char*)buf, "");
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
    usleep(1000);
    hb_rpmsg_disconnect_server(handle);

	return ret;
}

int test_rpmsg_performance(const char* serverName, const char* message) {
    int32_t ret = 0;
	char buf1[240]={0};
	char buf[240]={0};
    struct timespec tv;
	int64_t start, end, between;
	int64_t max_between = 0, min_between = 300, total_between = 0;
	int32_t flag_rpmsg = 0;
	int32_t error_times = 0;
	strcpy((char*)buf, "test_rpmsg_performance");

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 2000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }
	ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
	usleep(1000);
    while(1)
	{
	    clock_gettime(CLOCK_REALTIME, &tv);
		start = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		ret = hb_rpmsg_send(handle, (char *)buf, 240);
		ret = hb_rpmsg_recv(handle, (char *)buf1, 240);
		// printf("hb_rpmsg_recv success,acore recv is %s\n", buf1);
	    clock_gettime(CLOCK_REALTIME, &tv);
		end = tv.tv_sec * 1000 + tv.tv_nsec / 1000000;
		between = end - start;
		total_between += between;
		if (between > max_between) {
            max_between = between;
        }
        if (between < min_between) {
            min_between = between;
        }
		printf ("start=%ld, end=%ld, between=%ld\n", start, end, between);
		if (between > 100) {
			printf ("----bad rpmsg performance time = %ld----\n", between);
			error_times++;
		}
		flag_rpmsg++;
		if (flag_rpmsg == 3000000) {
			printf ("Max between =%ld, Min between =%ld, Average between = %.2ld\n", max_between, min_between, total_between/10000000);
			printf("error_times= %d\n",error_times);
			printf("test Acore rpmsg finish\n");
			break;
		}

	}
	ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);
	printf("hb_rpmsg_recv success, acore recv is %s\n", buf);
	hb_rpmsg_disconnect_server(handle);
	return ret;
}



int mailbox_vdsp0_acore(const char* serverName, const char* message) {
	
	// EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_TX, &usercfg[TEST_INS_TX]));
	// EXPECT_EQ(0, hb_ipc_open_instance(TEST_INS_RX, &usercfg[TEST_INS_RX]));
	// EXPECT_EQ(0, hb_ipc_is_remote_ready(TEST_INS_TX));
	// EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_RX));
	// EXPECT_EQ(0, hb_ipc_close_instance(TEST_INS_TX));

	return 0;
}

int spinlock_vdsp0_vdsp1(const char* serverName, const char* message) {
    int32_t ret = 0;
    //nothing to do
    unsigned char buf[RPMSG_TRANS_SIZE];

    ret = hb_rpmsg_connect_server(serverName, RPMSG_F_BLOCK, 1000, &handle);
    if (ret < 0) {
        printf("connect %s fail\n", serverName);
        return ret;
    }

    // Assuming RPMSG_TRANS_SIZE is the correct size for your message
    ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
    ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);

    printf("hb_rpmsg_recv success, acore recv is %s\n", buf);

    usleep(1000);
    hb_rpmsg_disconnect_server(handle);

    return ret;
	return ret;
}

int spinlock_vdsp0_Acore(const char* serverName, const char* message) {
    int32_t ret = 0;
    // for (int i = 0; i < 1000; i++)
    // {
    //     EXPECT_EQ(0, hb_hwspinlock_init());
    //     EXPECT_EQ(0, hb_hwspinlock_lock(TEST_ID, DEF_DELAY_TIMEOUT, SWLOCK_MODE));
    //     EXPECT_EQ(0, hb_hwspinlock_unlock(TEST_ID, SWLOCK_MODE));
    //     EXPECT_EQ(0, hb_hwspinlock_deinit());  
    // }

	return ret;
}

void* thread_ipc_function(void* arg) {
    int thread_num = *((int*)arg);
	int32_t ret = 0;
	unsigned char buf[240];
	unsigned char buf1[240];
	const char* message;

    printf("thread_num = %d\n", thread_num);
    if (thread_num == 1)
	{
		message = "acore_link_rpmsg";
		strcpy((char*)buf, "acore_link_rpmsg");
		ret = hb_rpmsg_connect_server("dcore0_rpmsg_op", RPMSG_F_BLOCK, 1000, &handle);
		if (ret < 0) {
			printf("connect dcore0_rpmsg_op fail\n");
		}
		// Assuming RPMSG_TRANS_SIZE is the correct size for your message
		ret = hb_rpmsg_send(handle, message, RPMSG_TRANS_SIZE);
		usleep(1000);
		while(1)
		{
			ret = hb_rpmsg_send(handle, (char *)buf, 240);
			ret = hb_rpmsg_recv(handle, (char *)buf1, 240);
			// printf("hb_rpmsg_recv success, acore recv thread_ipc_function1 is %s\n", buf);
		}
		ret = hb_rpmsg_recv(handle, (char *)buf, RPMSG_TRANS_SIZE);

		printf("hb_rpmsg_recv success, acore recv is %s\n", buf);

		usleep(1000);
		hb_rpmsg_disconnect_server(handle);
	}
	else if (thread_num == 2)
	{
		usleep(1000);
		message = "acore_link_ipcf";
		strcpy((char*)buf, "acore_link_ipcf");
		test_ipcfhal_loopback_test(DSP0_TC_SERVER_NAME , "test_ipcfhal_loopback_test_acore_link_loop");
	}
	

    return NULL;
}

int test_check_rpmsg_error_message(const char* serverName, const char* message)
{
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(1), "invalid error code"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(0), "invalid error code"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-1), "invalid arguments"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-2), "server not support"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-3), "local resource allocate fail"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-4), "kernel & userspace data transfer error"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-5), "send message is too big"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-6), "no comminication buffer available"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-7), "transfer block timeout"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-8), "operation stopped by signal"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-9), "receive buffer in not enough"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-10), "server not start"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-11), "crc check error"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-12), "check version error"));
	EXPECT_EQ(0, strcmp(hb_rpmsg_error_message(-13), "unkown error"));
	return 0;
}

void read_ipcf_json(const char *filename) {
    char cwd[MAX_IPCF_LENGTH];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        snprintf(CFG_FILE, MAX_IPCF_LENGTH, "%s/%s", cwd, filename);
    } else {
        printf("Error: Unable to get current directory!\n");
    }
}

static void signal_handler(int32_t sig)
{
	printf("%s: signal %d entry.\n", __func__, sig);
	if ((SIGINT == sig) || (SIGTERM == sig) || (SIGHUP == sig) || (SIGQUIT == sig) || (SIGILL == sig) || (SIGABRT == sig) || (SIGFPE == sig)\
	|| (SIGKILL == sig) || (SIGSEGV == sig) || (SIGPIPE == sig)) {
		(void)hb_vdsp_stop(ready_vdsp_id);
		(void)hb_vdsp_deinit(ready_vdsp_id);
		printf("%s: signal %d exit.\n", __func__, sig);
		exit(1);
	}
}

int main(int argc, char *argv[]) 
{
    int32_t ret = 0;
	pthread_t thread_rpmsg, thread_ipcf;
    int thread_rpmsg_num = 1, thread_ipcf_num = 2;

    int32_t dsp_index = atoi(argv[1]);
	const char* case_name = argv[2];
	char case_normal_name[] = "normal_rpmsg";
	read_ipcf_json("ipcf_config.json");
	printf(" CFG_FILE = %s\n",CFG_FILE);
	ready_vdsp_id = dsp_index;

	signal(SIGHUP, signal_handler);
	signal(SIGINT, signal_handler);
	signal(SIGTERM, signal_handler);
	signal(SIGQUIT, signal_handler);
	signal(SIGILL, signal_handler);
	signal(SIGABRT, signal_handler);
	signal(SIGFPE, signal_handler);
	signal(SIGKILL, signal_handler);
	signal(SIGSEGV, signal_handler);
	signal(SIGPIPE, signal_handler);

    if (argc != 3 && argc != 5) {
        printf("Usage: %s <DSP Index> <Message>\n", argv[0]);
        return 1;
    }
    //ready to run lib start and stop case 
    if (strcmp(argv[4], "acore_lib_test_func") == 0) 
	{
	    ret = acore_lib_test_func(argc, argv);
		return ret;
	}

	//ready to run rpmsg case 
	if (strcmp(case_name, "rpmsg_00001") == 0 || strcmp(case_name, "rpmsg_00002") == 0) 
	{
	    ret = normal_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, case_normal_name);
	}
	else if (strcmp(case_name, "rpmsg_00004") == 0)
	{
	    ret = data_change_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00005") == 0)
	{
	    ret = normal_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, case_normal_name);
	}
	else if (strcmp(case_name, "rpmsg_00007") == 0)
	{
	    ret = null_data_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00008") == 0)
	{
	    ret = mix_data_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00009") == 0)
	{
	    ret = send_len_error_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00010") == 0)
	{
	    ret = recv_len_error_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00012") == 0)
	{
	    ret = recv_timeout_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00014") == 0)
	{
	    ret = recv_no_block_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00016") == 0)
	{
	    ret = recv_no_block_timeout_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "rpmsg_00017") == 0)
	{
	    ret = recv_kill_and_continue_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_rpmsg_performance") == 0)
	{
	    ret = test_rpmsg_performance((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "mailbox_vdsp0_acore") == 0)
	{
	    ret = mailbox_vdsp0_acore((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	// else if (strcmp(case_name, "mailbox_vdsp1_acore") == 0)
	// {
	//     ret = mailbox_vdsp1_acore((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	// }
	// else if (strcmp(case_name, "mailbox_rcore_vdsp") == 0)
	// {
	//     ret = mailbox_rcore_vdsp((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	// }
	else if (strcmp(case_name, "spinlock_vdsp0_vdsp1") == 0)
	{
	    ret = spinlock_vdsp0_vdsp1((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "spinlock_vdsp0_Acore") == 0)
	{
	    ret = spinlock_vdsp0_Acore((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_bandwidth_test") == 0)
	{
	    ret = test_ipcfhal_bandwidth_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_loopback_test") == 0|| strcmp(case_name, "test_ipcfhal_loopback_test_1") == 0  || strcmp(case_name, "test_ipcfhal_loopback_test_2") == 0)
	{
	    ret = test_ipcfhal_loopback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_performance") == 0)
	{
	    ret = test_ipcfhal_performance((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_four_thread_single") == 0)
	{
	    ret = hb_libipchal_four_thread_single((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_two_thread_single") == 0 || strcmp(case_name, "hb_libipchal_two_thread_single_1") == 0 || strcmp(case_name, "hb_libipchal_two_thread_single_2") == 0)
	{
	    ret = hb_libipchal_two_thread_single((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_two_thread_two_instance") == 0)
	{
	    ret = hb_libipchal_two_thread_two_instance((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_two_thread_three_instance") == 0)
	{
	    ret = hb_libipchal_two_thread_three_instance((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_randomdata_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_randomdata_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_randomdata_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_randomdata_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_randomdata_and_randomlength_test") == 0 || strcmp(case_name, "test_ipcfhal_randomdata_and_randomlength_test_1") == 0 || strcmp(case_name, "test_ipcfhal_randomdata_and_randomlength_test_2") == 0)
	{
	    ret = test_ipcfhal_randomdata_and_randomlength_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_randomdata_and_randomlength_test_link") == 0 )
	{
	    ret = test_ipcfhal_randomdata_and_randomlength_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_normal_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_normal_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_normal_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_normal_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_only1bit_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1bit_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1bit_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_only1bit_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_only1k_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1k_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1k_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_only1k_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_error1_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error1_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error1_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_error1_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_error2_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error2_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error2_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_error2_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_rxtx_error_test") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error_test_1") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error_test_2") == 0)
	{
	    ret = test_ipcfhal_rxtx_error_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_rxtx_error1_test") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error1_test_1") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error1_test_2") == 0)
	{
	    ret = test_ipcfhal_rxtx_error1_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_three_ins_more_channel_more_thread") == 0)
	{
	    ret = hb_libipchal_three_ins_more_channel_more_thread((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_one_ins_more_channel_more_thread") == 0)
	{
	    ret = hb_libipchal_one_ins_more_channel_more_thread((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_only1bit_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1bit_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1bit_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_only1bit_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_only1k_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1k_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_only1k_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_only1k_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_randomdata_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_randomdata_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_randomdata_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_randomdata_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_error2_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error2_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error2_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_error2_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_error1_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error1_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_error1_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_error1_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_rxtx_error_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_rxtx_error_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_rxtx_error1_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error1_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_rxtx_error1_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_rxtx_error1_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_three_ins_more_channel_more_thread_callback") == 0)
	{
	    ret = hb_libipchal_three_ins_more_channel_more_thread_callback((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_one_ins_more_channel_more_thread_callback") == 0)
	{
	    ret = hb_libipchal_one_ins_more_channel_more_thread_callback((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_mixdata_normal_callback_test") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_normal_callback_test_1") == 0 || strcmp(case_name, "test_ipcfhal_mixdata_normal_callback_test_2") == 0)
	{
	    ret = test_ipcfhal_mixdata_normal_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_rxtx_counterror_callback_test") == 0)
	{
	    ret = test_ipcfhal_rxtx_counterror_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_callback_performance") == 0)
	{
	    ret = test_ipcfhal_callback_performance((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_ipcfhal_bandwidth_callback_test") == 0)
	{
	    ret = test_ipcfhal_bandwidth_callback_test((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_three_ins_more_channel_more_thread_half_callback") == 0)
	{
	    ret = hb_libipchal_three_ins_more_channel_more_thread_half_callback((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "hb_libipchal_three_ins_more_channel_more_thread_addtime_callback") == 0)
	{
	    ret = hb_libipchal_three_ins_more_channel_more_thread_addtime_callback((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_flow_func") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_flow_func((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_deviation") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_deviation((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_deviation_repeat") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_deviation_repeat((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}

	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_reduce") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_reduce((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}

	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_repeat") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_repeat((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}

	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_no_address") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_no_address((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}

	else if (strcmp(case_name, "test_hb_vdsp_unmap_four") == 0)
	{
	    ret = test_hb_vdsp_unmap_four((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_exceed") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_exceed((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_hb_vdsp_mmu_map_4kb1") == 0)
	{
	    ret = test_hb_vdsp_mmu_map_4kb1((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_log_level") == 0)
	{
	    ret = test_log_level((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_vdsp_control_timesync") == 0)
	{
	    ret = test_vdsp_control_timesync((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "test_all_mem_copy") == 0 || strcmp(case_name, "test_all_mem_copy_1") == 0 \
	|| strcmp(case_name, "test_all_mem_copy_2") == 0 || strcmp(case_name, "test_all_mem_copy_3") == 0 \
	|| strcmp(case_name, "test_all_mem_copy_4") == 0 || strcmp(case_name, "test_all_mem_copy_5") == 0 \
	|| strcmp(case_name, "test_all_mem_copy_6") == 0
	) 
	{
	    ret = test_all_mem_copy((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else if (strcmp(case_name, "acore_link_level_testing") == 0 )
	{
		if (pthread_create(&thread_rpmsg, NULL, thread_ipc_function, &thread_rpmsg_num) != 0) {
			perror("pthread_create");
			exit(EXIT_FAILURE);
		}
		if (pthread_create(&thread_ipcf, NULL, thread_ipc_function, &thread_ipcf_num) != 0) {
			perror("pthread_create");
			exit(EXIT_FAILURE);
		}
		if (pthread_join(thread_rpmsg, NULL) != 0) {
			perror("pthread_join");
			exit(EXIT_FAILURE);
		}
		if (pthread_join(thread_ipcf, NULL) != 0) {
			perror("pthread_join");
			exit(EXIT_FAILURE);
		}
		printf("finish ipc acore link test");
	}
	else if (strcmp(case_name, "test_check_rpmsg_error_message") == 0)
	{
	    ret = test_check_rpmsg_error_message((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
	else
	{
		ret = normal_rpmsg((dsp_index == 0) ? DSP0_TC_SERVER_NAME : DSP1_TC_SERVER_NAME, argv[2]);
	}
    return ret;
}
