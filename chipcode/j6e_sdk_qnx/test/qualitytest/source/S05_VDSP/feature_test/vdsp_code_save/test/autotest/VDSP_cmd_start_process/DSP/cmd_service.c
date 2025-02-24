/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <string.h>
#include <xtensa/xtutil.h>
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_rpmsg_interface.h"
#include "driver/platform.h"
#include "rpmsg_lib_internal.h"

#define RPMASG_SIZE_TEST			(64)
#define MAX_PARAM			(8)
#define NORMAL_TIMEOUT		20

rpmsg_handle *handle = NULL;

int32_t test_timer_get_time(void);
int32_t test_timer_set_time(void);
int32_t test_timer_change_period(void);
int32_t test_timer_trigger(void);
int32_t test_timer_more_trigger(void);
int32_t test_timer_period_trigger(void);
int32_t test_timer_timestamp(void);
// int32_t wdt_test_normal(void);
// int32_t wdt_test_kick_normal(void);
// int32_t wdt_test_no_init_kick(void);
// int32_t wdt_test_half_time_kick(void);
// int32_t wdt_test_ready_timeout_kick(void);
// int32_t wdt_test_get_kick_time(void);
// int32_t wdt_off_reset(void);
int32_t hb_wdt_init_test(void);
int32_t hb_wdt_kick_test(void);
int32_t hb_wwdt_inject_test(void);
int32_t hb_wwdt_enable_test(void);
int32_t hb_wwdt_disable_test(void);
int32_t hb_wwdt_get_status_test(void);
int32_t hb_idma_test_function(void);
int32_t test_xos_barrier(void);
int32_t test_xos_cond(void);
int32_t test_xos_multi_thread(void);
void save_mpu_map(const char *filename);
int32_t mpu_test_cadence(void);
int32_t mpu_test_0x00000000(void);
int32_t mpu_test_0x07ffffff(void);
int32_t smmu_test_0x08090000(void);
int32_t smmu_test_0xb55fffff(void);
int32_t smmu_test_0xb6000000(void);
int32_t smmu_test_0xefffffff(void);
int32_t smmu_test_0xf4000000(void);
int32_t firewall_test_0x20000d5c(void);
int32_t firewall_test_0x20000d04(void);
int32_t hb_mem_alloc_test(void);
int32_t test_timesync(int32_t *param);
uint64_t test_hb_vdsp_mmu_map_flow_func(uint64_t *param_map);
uint64_t test_hb_vdsp_mmu_map_4kb1(uint64_t *param_map);
uint64_t test_hb_vdsp_mmu_map_deviation_repeat(uint64_t *param_map);
int32_t spinlock_vdsp0_Acore(void);
int32_t spinlock_vdsp0_vdsp1(void);
// int32_t mailbox_vdsp0_acore(void);
int32_t hb_mem_heap_init_deinit_loop(void);
int32_t hb_mem_heap_init_more_deinit(void);
int32_t hb_mem_heap_init_free_loop(void);
int32_t hb_mem_heap_alloc_free_loop(void);
int32_t hb_mem_heap_alloc_free_threetime(void);
int32_t hb_mem_heap_alloc_fivetimes(void);
int32_t hb_mem_heap_alloc_threetimes(void);
int32_t hb_mem_heap_alloc_twotimes_free(void);
int32_t hb_mem_heap_alloc_free_fivetimes(void);
int32_t test_all_mem_copy(int32_t *param);
int32_t hb_libipchal_loopback_thread(int test_case_number);
int32_t test_ipcfhal_randomdata_and_randomlength_test(int test_case_number);
int32_t test_ipcfhal_performance(void);
int32_t hb_libipchal_two_thread_single(int test_case_number);
int32_t hb_libipchal_four_thread_single(void);
int32_t hb_libipchal_two_thread_two_instance(void);
int32_t hb_libipchal_two_thread_three_instance(void);
int32_t hb_libipchal_two_process(void);
int32_t data_change_rpmsg(void);
int32_t null_data_rpmsg(void);
int32_t test_rpmsg_performance(void);
int32_t mix_data_rpmsg(void);
int32_t send_len_error_rpmsg(void);
int32_t recv_len_error_rpmsg(void);
int32_t recv_timeout_rpmsg(void);
int32_t recv_no_block_rpmsg(void);
int32_t recv_no_block_timeout_rpmsg(void);
int32_t recv_kill_and_continue_rpmsg(void);
int32_t acore_link_rpmsg(void);
int32_t test_ipcfhal_mixdata_normal_test(int test_case_number);
int32_t test_ipcfhal_mixdata_only1bit_test(int test_case_number);
int32_t test_ipcfhal_mixdata_only1k_test(int test_case_number);
int32_t test_ipcfhal_mixdata_randomdata_test(int test_case_number);
int32_t test_ipcfhal_mixdata_error1_test(int test_case_number);
int32_t test_ipcfhal_mixdata_error2_test(int test_case_number);
int32_t test_ipcfhal_rxtx_error_test(int test_case_number);
int32_t test_ipcfhal_rxtx_error1_test(int test_case_number);
int32_t hb_libipchal_three_ins_more_channel_more_thread(void);
int32_t hb_libipchal_one_ins_more_channel_more_thread(void);

int32_t test_ipcfhal_mixdata_only1bit_callback_test(int test_case_number);
int32_t test_ipcfhal_mixdata_only1k_callback_test(int test_case_number);
int32_t test_ipcfhal_mixdata_randomdata_callback_test(int test_case_number);
int32_t test_ipcfhal_mixdata_error1_callback_test(int test_case_number);
int32_t test_ipcfhal_mixdata_error2_callback_test(int test_case_number);
int32_t test_ipcfhal_rxtx_error_callback_test(int test_case_number);
int32_t test_ipcfhal_rxtx_error1_callback_test(int test_case_number);
int32_t hb_libipchal_three_ins_more_channel_more_thread_callback(void);
int32_t hb_libipchal_one_ins_more_channel_more_thread_callback(void);
int32_t test_ipcfhal_mixdata_normal_callback_test(int test_case_number);
int32_t test_ipcfhal_rxtx_counterror_callback_test(void);
int32_t test_ipcfhal_callback_performance(void);
int32_t test_ipcfhal_bandwidth_callback_test(void);
int32_t hb_libipchal_three_ins_more_channel_more_thread_half_callback(void);

// int32_t hb_cache_flush_test(rpmsg_handle *handle_test, int32_t *param);
// int32_t hb_libipchal_normal_communication_test(void);
// int32_t acore_link_level_testing(void);

void test_log_level()
{
	int i = 0;
	for (; i < 10; i++)
	{
		DSP_INFO("test_log_level INFO !!!!!!!!!!!!!!!!!\n");
		DSP_ERR("test_log_level ERR !!!!!!!!!!!!!!!!!\n");
		DSP_WARN("test_log_level WARN!!!!!!!!!!!!!!!!!\n");
		DSP_DBG("test_log_level DBG!!!!!!!!!!!!!!!!!\n");
	}
}



static void vdsp_parse_param(int8_t *buffer, int32_t *param)
{
	int32_t i = 0, j = 0, k = 0, m = 0;
	int8_t temp_rev[RPMASG_SIZE_TEST] = {0};

	memset(param, 0 , MAX_PARAM * sizeof(int));
	for (i = 0; i < RPMASG_SIZE_TEST; i++) {
		if (buffer[i] == '#') {
			buffer[i] = '\0';
			if ((i + 1) < RPMASG_SIZE_TEST) {
				k = i;
				for (j = 0; j < RPMASG_SIZE_TEST - i; j++) {
					temp_rev[j] = buffer[k + 1];
					k++;

					if (temp_rev[j] == '#') {
						temp_rev[j] = '\0';
					}
				}

				if (m < MAX_PARAM) {
					param[m]= atoi((char *)temp_rev);
					m++;
				}
			}
		}
	}

	if (m == 0) {
		param[0] = 0;
	}
#if 0
	for (i = 0; i < MAX_PARAM; i++) {
		printf("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@param[%d] = %d\n", i, param[i]);
	}
#endif
}

// extern XosEvent event_sync;

void hb_auto_test_service()
{
	int32_t ret, result, param[MAX_PARAM] = {0};
	int8_t buffer_rev[RPMASG_SIZE_TEST] = {0};
	uint64_t param_map[10] = {0};
    wait_link_up();
#ifdef CONFIG_VDSP0
#ifndef RPMSG_NOBLOCK
#define RPMSG_NOBLOCK_TEST 0
	ret = hb_rpmsg_start_server("dcore0_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
	}
#else
#define RPMSG_NOBLOCK_TEST 10
    ret = hb_rpmsg_start_server("dcore0_rpmsg_op", RPMSG_F_NONBLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
	}
    
#endif

#elif CONFIG_VDSP1
	ret = hb_rpmsg_start_server("dcore1_rpmsg_op", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server fail!!!!!!!!!!!!!!!!!\n");
	}

#else
#endif
	/* Receive test commands from ARM in a loop,
	 * and the internal rpmsg receiving API is a blocking function
	 */
	DSP_INFO("ATTENTION!!! This Firmware is only used to test!!!\n");
	// xos_event_set(&event_sync, BOOT_COMPLETE_EVNET_MASK_BIT1);
	ret = vdsp_server_ready(BOOT_COMPLETE_EVNET_MASK_BIT1);
	if ( RPMSG_NOBLOCK_TEST == 10 )
	{
    	unsigned char buf[RPMASG_SIZE_TEST]={0};
		int32_t flag_rpmsg = 0;
		memset(buf, 65, sizeof(buf));
    	while(1)
		{
			if (flag_rpmsg == 0)
			{
				ret = hb_rpmsg_recv(handle, (char *)buf, sizeof(buf));
				ret = hb_rpmsg_send(handle, (char *)buf, sizeof(buf));
			}
			if (strcmp((char*)buf, "vdsp_test14") == 0)
			{
				ret = hb_rpmsg_recv(handle, (char *)buf, sizeof(buf));
			    ret = hb_rpmsg_send(handle, (char *)buf, sizeof(buf));
				flag_rpmsg++;
				DSP_INFO("hb_rpmsg_recv success,vdsp cmd is %s\n", buf);
				DSP_INFO("flag_rpmsg is %d\n", flag_rpmsg);
			}
			if (strcmp((char*)buf, "vdsp_test16") == 0)
			{
				ret = hb_rpmsg_recv_timeout(handle, (char *)buf, sizeof(buf), NORMAL_TIMEOUT);
				ret = hb_rpmsg_send_timeout(handle, (char *)buf, sizeof(buf), NORMAL_TIMEOUT);
				flag_rpmsg++;
				DSP_INFO("hb_rpmsg_recv success,vdsp cmd is %s\n", buf);
				DSP_INFO("flag_rpmsg is %d\n", flag_rpmsg);
			}
			if (flag_rpmsg == 100) {
				DSP_INFO("test vdsp rpmsg finish\n");
				return;
			}
			// DSP_INFO("test vdsp rpmsg wait\n");
		}
	}
	while (hb_is_thread_stop() != 1) {
		memset(buffer_rev, 0, sizeof(buffer_rev));
		ret = hb_rpmsg_recv(handle, (char *)buffer_rev, RPMASG_SIZE_TEST);
		DSP_INFO("AUTOTEST_DSP:hb_rpmsg_recv,cmd is %s\n", buffer_rev);

		if (ret < 0 && (RPMSG_NOBLOCK_TEST == 10)) {
			DSP_ERR("[ERROR]AUTOTEST_DSP:hb_rpmsg_recv,cmd is NULL\n");
			break;
		}
		// vdsp_parse_param(buffer_rev, param);

		if (strcmp((char *)buffer_rev, "test_timer_get_time") == 0) {
			test_timer_get_time();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_timer_set_time") == 0) {
			test_timer_set_time();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_timer_change_period") == 0) {
			test_timer_change_period();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_timer_trigger") == 0) {
			test_timer_trigger();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_timer_more_trigger") == 0) {
			test_timer_more_trigger();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_timer_period_trigger") == 0) {
			test_timer_period_trigger();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_timer_timestamp") == 0) {
			test_timer_timestamp();
			xos_thread_sleep_msec(rand() % 1000);
        } else if (strcmp((char *)buffer_rev, "hb_wdt_init_test") == 0) {
			hb_wdt_init_test();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_wdt_kick_test") == 0) {
			hb_wdt_kick_test();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_wwdt_inject_test") == 0) {
			hb_wwdt_inject_test();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_wwdt_enable_test") == 0) {
			hb_wwdt_enable_test();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_wwdt_disable_test") == 0) {
			hb_wwdt_disable_test();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_wwdt_get_status_test") == 0) {
			hb_wwdt_get_status_test();
			xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "wdt_test_normal") == 0) {
		// 	wdt_test_normal();
		// 	xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "wdt_test_kick_normal") == 0) {
		// 	wdt_test_kick_normal();
		// 	xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "wdt_test_no_init_kick") == 0) {
		// 	wdt_test_no_init_kick();
		// 	xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "wdt_test_half_time_kick") == 0) {
		// 	wdt_test_half_time_kick();
		// 	xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "wdt_test_ready_timeout_kick") == 0) {
		// 	wdt_test_ready_timeout_kick();
		// 	xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "wdt_test_get_kick_time") == 0) {
		// 	wdt_test_get_kick_time();
		// 	xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "wdt_off_reset") == 0) {
		// 	wdt_off_reset();
		// 	xos_thread_sleep_msec(rand() % 1000);	
		} else if (strcmp((char *)buffer_rev, "hb_idma_test_function") == 0) {
			hb_idma_test_function();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_xos_barrier") == 0) {
			test_xos_barrier();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_xos_cond") == 0) {
			test_xos_cond();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_xos_multi_thread") == 0) {
			test_xos_multi_thread();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "save_mpu_map") == 0) {
			const char *file_path = "mpu_map.h";
			save_mpu_map(file_path);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "mpu_test_cadence") == 0) {
			mpu_test_cadence();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "mpu_test_0x00000000") == 0) {
			mpu_test_0x00000000();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "mpu_test_0x07ffffff") == 0) {
			mpu_test_0x07ffffff();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "smmu_test_0x08090000") == 0) {
			smmu_test_0x08090000();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "smmu_test_0xb55fffff") == 0) {
			smmu_test_0xb55fffff();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "smmu_test_0xb6000000") == 0) {
			smmu_test_0xb6000000();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "smmu_test_0xefffffff") == 0) {
			smmu_test_0xefffffff();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "smmu_test_0xf4000000") == 0) {
			smmu_test_0xf4000000();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "firewall_test_0x20000d5c") == 0) {
			firewall_test_0x20000d5c();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "firewall_test_0x20000d04") == 0) {
			firewall_test_0x20000d04();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_alloc_test") == 0) {
			hb_mem_alloc_test();
			xos_thread_sleep_msec(10*1000);
		} else if (strstr((const char *)buffer_rev, "test_vdsp_control_timesync") != NULL) {
			sscanf((const char *)buffer_rev, "test_vdsp_control_timesync#%d", &param[0]);
			DSP_INFO("test_vdsp_control_timesync in %x\n",param[0]);
			test_timesync(param);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_flow_func") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_flow_func#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_mmu_map_flow_func in %llx\n",param_map[0]);
			test_hb_vdsp_mmu_map_flow_func(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_deviation") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_deviation#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_mmu_map_deviation in %x\n",param_map[0]);
			test_hb_vdsp_mmu_map_flow_func(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_reduce") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_reduce#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_mmu_map_reduce in %x\n",param_map[0]);
			test_hb_vdsp_mmu_map_flow_func(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_deviation_repeat") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_deviation_repeat#%lld#%lld#%lld", &param_map[0], &param_map[1], &param_map[2]);
			DSP_INFO("test_hb_vdsp_mmu_map_deviation_repeat in %x %x %x\n",param_map[0], param_map[1], param_map[2]);
			test_hb_vdsp_mmu_map_deviation_repeat(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_repeat") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_repeat#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_mmu_map_repeat in %x\n",param_map[0]);
			test_hb_vdsp_mmu_map_flow_func(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_no_address") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_no_address#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_mmu_map_no_address in %x\n",param_map[0]);
			test_hb_vdsp_mmu_map_flow_func(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_unmap_four") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_unmap_four#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_unmap_four in %x\n",param_map[0]);
			test_hb_vdsp_mmu_map_flow_func(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_exceed") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_exceed#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_mmu_map_exceed in %x\n",param_map[0]);
			test_hb_vdsp_mmu_map_flow_func(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strstr((const char *)buffer_rev, "test_hb_vdsp_mmu_map_4kb1") != NULL) {
			sscanf((const char *)buffer_rev, "test_hb_vdsp_mmu_map_4kb1#%lld", &param_map[0]);
			DSP_INFO("test_hb_vdsp_mmu_map_4kb1 in %x\n",param_map[0]);
			test_hb_vdsp_mmu_map_4kb1(param_map);
			xos_thread_sleep_msec(rand() % 1000);
		}else if (strcmp((char *)buffer_rev, "normal_rpmsg") == 0) {
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00004") == 0) {
			data_change_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00007") == 0) {
			null_data_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_rpmsg_performance") == 0) {
			test_rpmsg_performance();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00008") == 0) {
			mix_data_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00009") == 0) {
			send_len_error_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00010") == 0) {
			recv_len_error_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00012") == 0) {
			recv_timeout_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00014") == 0) {
			recv_no_block_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00016") == 0) {
			recv_no_block_timeout_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "rpmsg_00017") == 0) {
			recv_kill_and_continue_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "acore_link_rpmsg") == 0) {
			acore_link_rpmsg();
			xos_thread_sleep_msec(rand() % 1000);
		//continue add 
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_init_deinit_loop") == 0) {
			hb_mem_heap_init_deinit_loop();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_init_more_deinit") == 0) {
			hb_mem_heap_init_more_deinit();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_init_free_loop") == 0) {
			hb_mem_heap_init_free_loop();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_alloc_free_loop") == 0) {
			hb_mem_heap_alloc_free_loop();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_alloc_free_threetime") == 0) {
			hb_mem_heap_alloc_free_threetime();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_alloc_fivetimes") == 0) {
			hb_mem_heap_alloc_fivetimes();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_alloc_threetimes") == 0) {
			hb_mem_heap_alloc_threetimes();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_alloc_twotimes_free") == 0) {
			hb_mem_heap_alloc_twotimes_free();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_mem_heap_alloc_free_fivetimes") == 0) {
			hb_mem_heap_alloc_free_fivetimes();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strstr((const char *)buffer_rev, "test_all_mem_copy") != NULL) {
			sscanf((const char *)buffer_rev, "test_all_mem_copy#%d#%d#%d", &param[0], &param[1], &param[2]);
			DSP_INFO("test_all_mem_copy in %x ----%x ----%d\n",param[0], param[1], param[2]);
			test_all_mem_copy(param);
			xos_thread_sleep_msec(rand() % 1000);
		//continue add 
		// } else if (strcmp((char *)buffer_rev, "mailbox_vdsp0_acore") == 0) {
		// 	mailbox_vdsp0_acore();
		// 	xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "spinlock_vdsp0_vdsp1") == 0) {
			spinlock_vdsp0_vdsp1();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "spinlock_vdsp0_Acore") == 0) {
			spinlock_vdsp0_Acore();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_loopback_test") == 0 ) {
			hb_libipchal_loopback_thread(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_loopback_test_1") == 0 ) {
			hb_libipchal_loopback_thread(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_loopback_test_2") == 0) {
			hb_libipchal_loopback_thread(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_randomdata_and_randomlength_test") == 0 ) {
			test_ipcfhal_randomdata_and_randomlength_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_randomdata_and_randomlength_test_1") == 0 ) {
			test_ipcfhal_randomdata_and_randomlength_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_randomdata_and_randomlength_test_2") == 0) {
			test_ipcfhal_randomdata_and_randomlength_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_randomdata_and_randomlength_test_link") == 0) {
			test_ipcfhal_randomdata_and_randomlength_test(-1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_normal_test") == 0 ) {
			test_ipcfhal_mixdata_normal_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_normal_test_1") == 0 ) {
			test_ipcfhal_mixdata_normal_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_normal_test_2") == 0) {
			test_ipcfhal_mixdata_normal_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1bit_test") == 0 ) {
			test_ipcfhal_mixdata_only1bit_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1bit_test_1") == 0 ) {
			test_ipcfhal_mixdata_only1bit_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1bit_test_2") == 0) {
			test_ipcfhal_mixdata_only1bit_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1k_test") == 0 ) {
			test_ipcfhal_mixdata_only1k_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1k_test_1") == 0 ) {
			test_ipcfhal_mixdata_only1k_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1k_test_2") == 0) {
			test_ipcfhal_mixdata_only1k_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_randomdata_test") == 0 ) {
			test_ipcfhal_mixdata_randomdata_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_randomdata_test_1") == 0 ) {
			test_ipcfhal_mixdata_randomdata_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_randomdata_test_2") == 0) {
			test_ipcfhal_mixdata_randomdata_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error1_test") == 0 ) {
			test_ipcfhal_mixdata_error1_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error1_test_1") == 0 ) {
			test_ipcfhal_mixdata_error1_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error1_test_2") == 0) {
			test_ipcfhal_mixdata_error1_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error2_test") == 0 ) {
			test_ipcfhal_mixdata_error2_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error2_test_1") == 0 ) {
			test_ipcfhal_mixdata_error2_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error2_test_2") == 0) {
			test_ipcfhal_mixdata_error2_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error_test") == 0 ) {
			test_ipcfhal_rxtx_error_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error_test_1") == 0 ) {
			test_ipcfhal_rxtx_error_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error_test_2") == 0) {
			test_ipcfhal_rxtx_error_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error1_test") == 0 ) {
			test_ipcfhal_rxtx_error1_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error1_test_1") == 0 ) {
			test_ipcfhal_rxtx_error1_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error1_test_2") == 0) {
			test_ipcfhal_rxtx_error1_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_performance") == 0) {
			test_ipcfhal_performance();
			xos_thread_sleep_msec(rand() % 1000);
        } else if (strcmp((char *)buffer_rev, "hb_libipchal_two_thread_single") == 0) {
			hb_libipchal_two_thread_single(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_two_thread_single_1") == 0) {
			hb_libipchal_two_thread_single(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_two_thread_single_2") == 0) {
			hb_libipchal_two_thread_single(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_four_thread_single") == 0) {
			hb_libipchal_four_thread_single();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_two_thread_two_instance") == 0) {
			hb_libipchal_two_thread_two_instance();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_two_thread_three_instance") == 0) {
			hb_libipchal_two_thread_three_instance();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_three_ins_more_channel_more_thread") == 0) {
			hb_libipchal_three_ins_more_channel_more_thread();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_one_ins_more_channel_more_thread") == 0) {
			hb_libipchal_one_ins_more_channel_more_thread();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_two_process") == 0) {
			hb_libipchal_two_process();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_log_level") == 0) {
			test_log_level();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1bit_callback_test") == 0 ) {
			test_ipcfhal_mixdata_only1bit_callback_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1bit_callback_test_1") == 0 ) {
			test_ipcfhal_mixdata_only1bit_callback_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1bit_callback_test_2") == 0 ) {
			test_ipcfhal_mixdata_only1bit_callback_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1k_callback_test") == 0 ) {
			test_ipcfhal_mixdata_only1k_callback_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1k_callback_test_1") == 0 ) {
			test_ipcfhal_mixdata_only1k_callback_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_only1k_callback_test_2") == 0 ) {
			test_ipcfhal_mixdata_only1k_callback_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_randomdata_callback_test") == 0 ) {
			test_ipcfhal_mixdata_randomdata_callback_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_randomdata_callback_test_1") == 0 ) {
			test_ipcfhal_mixdata_randomdata_callback_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_randomdata_callback_test_2") == 0) {
			test_ipcfhal_mixdata_randomdata_callback_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error1_callback_test") == 0 ) {
			test_ipcfhal_mixdata_error1_callback_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error1_callback_test_1") == 0 ) {
			test_ipcfhal_mixdata_error1_callback_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error1_callback_test_2") == 0) {
			test_ipcfhal_mixdata_error1_callback_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error2_callback_test") == 0 ) {
			test_ipcfhal_mixdata_error2_callback_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error2_callback_test_1") == 0 ) {
			test_ipcfhal_mixdata_error2_callback_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_error2_callback_test_2") == 0) {
			test_ipcfhal_mixdata_error2_callback_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error_callback_test") == 0 ) {
			test_ipcfhal_rxtx_error_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error_callback_test_1") == 0 ) {
			test_ipcfhal_rxtx_error_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error_callback_test_2") == 0) {
			test_ipcfhal_rxtx_error_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error1_callback_test") == 0 ) {
			test_ipcfhal_rxtx_error1_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error1_callback_test_1") == 0 ) {
			test_ipcfhal_rxtx_error1_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_error1_callback_test_2") == 0) {
			test_ipcfhal_rxtx_error1_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_three_ins_more_channel_more_thread_callback") == 0) {
			hb_libipchal_three_ins_more_channel_more_thread_callback();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_one_ins_more_channel_more_thread_callback") == 0) {
			hb_libipchal_one_ins_more_channel_more_thread_callback();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_normal_callback_test") == 0 ) {
			test_ipcfhal_mixdata_normal_callback_test(0);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_normal_callback_test_1") == 0 ) {
			test_ipcfhal_mixdata_normal_callback_test(1);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_mixdata_normal_callback_test_2") == 0) {
			test_ipcfhal_mixdata_normal_callback_test(2);
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_rxtx_counterror_callback_test") == 0) {
			test_ipcfhal_rxtx_counterror_callback_test();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_callback_performance") == 0) {
			test_ipcfhal_callback_performance();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_ipcfhal_bandwidth_callback_test") == 0) {
			test_ipcfhal_bandwidth_callback_test();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "hb_libipchal_three_ins_more_channel_more_thread_half_callback") == 0) {
			hb_libipchal_three_ins_more_channel_more_thread_half_callback();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (sizeof(buffer_rev) != 0) {
			xos_thread_sleep_msec(rand() % 1000);
		// } else if (strcmp((char *)buffer_rev, "test_hwspinlock") == 0) {
		// 	test_hwspinlock();
		// 	xos_thread_sleep_msec(rand() % 1000);
		/*
		} else if (strcmp((char *)buffer_rev, "test_bpu_func") == 0) {
			test_bpu_func();
			result += dual_bpu_tc();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_m1count_api") == 0) {
			test_m1count_api();
			xos_thread_sleep_msec(rand() % 1000);
		} else if (strcmp((char *)buffer_rev, "test_m1count_func") == 0) {
			test_m1count_api();
			xos_thread_sleep_msec(rand() % 1000);
		*/
		} else {
			DSP_ERR("invalid auto test case\n");
		}
        DSP_INFO("vdsp ready send cmd is %s\n", buffer_rev);
		ret = hb_rpmsg_send(handle, (char *)buffer_rev, RPMASG_SIZE_TEST);
		if (ret < 0) {
			DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
		}
	}
}




void hb_auto_test_service_bpu(void)
{
	int32_t ret, result, param[MAX_PARAM] = {0};
	int8_t buffer_rev[MAX_RPMASG_SIZE] = {0};
	char rb_success_buf[RPMASG_SIZE_TEST] = "success";
	char rb_fail_buf[RPMASG_SIZE_TEST] = "failed";
	rpmsg_handle *handle_gtest_bpu = NULL;

	DSP_INFO("hb_auto_test_service!!\n");
	wait_link_up();

	ret = hb_rpmsg_start_server("dcore0_rpmsg_bpu", RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0, &handle_gtest_bpu);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_bpu_start_server fail!!!!!!!!!!!!!!!!!\n");
	}

	/* Receive test commands from ARM in a loop,
	 * and the internal rpmsg receiving API is a blocking function
	 */
	DSP_INFO("ATTENTION!!! This Firmware is only used to test!!!\n");
	ret = vdsp_server_ready(BOOT_COMPLETE_EVNET_MASK_BIT2);
	if (ret != VDSP_OK) {
		DSP_ERR("vdsp_server_ready rpmsg_bpu fail.\n");
		hb_rpmsg_stop_server(handle_gtest_bpu);
		return;
	} else {
		DSP_INFO("vdsp_server_ready rpmsg_bpu success.\n");
	}

	while (hb_is_thread_stop() != 1) {
		ret = hb_rpmsg_recv(handle_gtest_bpu, (char *)buffer_rev, MAX_RPMASG_SIZE);
		DSP_INFO("AUTOTEST_DSP:hb_rpmsg_recv,cmd is %s\n", buffer_rev);
		if (ret < 0) {
			DSP_ERR("[ERROR]AUTOTEST_DSP:hb_rpmsg_recv,cmd is NULL\n");
			break;
		}

		// vdsp_parse_param(buffer_rev, param);
/*
Parameter meaning of the test case:
(1)hb_bpu_test
	IN: param[0]
		meaning: bpu test case execute time(Unit: seconds), 0 or no parameter for executing only one time.
		range: [0, 4294967295]

(2)...
*/
		// result = exec_auto_test(handle_gtest_bpu, buffer_rev, param);
		DSP_INFO("%s test result is %d\n", buffer_rev, result);

		if (0 == result) {
			strncpy((void *)buffer_rev, (void *)rb_success_buf, RPMASG_SIZE_TEST);
		} else {
			strncpy((void *)buffer_rev, (void *)rb_fail_buf, RPMASG_SIZE_TEST);
		}
		ret = hb_rpmsg_send(handle_gtest_bpu, (char *)buffer_rev, RPMASG_SIZE_TEST);
		if (ret < 0) {
			DSP_ERR("rpmsg_send error !!!!!!!!!!!!!!!!!!!!!!!!!!![[[%d]]]\n", ret);
		}

		DSP_INFO("\n");
	}
}


/**
 * test support threads
 */
static struct thread_cxt_s rpmsg_op_thread_cxt = {
	.th_name = "rpmsg_op",
	.stack_track = true,
	.prio = 7,
};

static struct thread_cxt_s rpmsg_bpu_thread_cxt = {
	.th_name = "rpmsg_bpu",
	.stack_track = true,
	.prio = 7,
};

static int32_t rpmsg_op_thread_func(void * arg, int32_t unused)
{
	hb_auto_test_service();
	return 0;
}

static int32_t rpmsg_bpu_thread_func(void * arg, int32_t unused)
{
	hb_auto_test_service_bpu();
	return 0;
}

int32_t hb_test_start()
{
	int32_t ret;

	// rpmsg_op
	if (rpmsg_op_thread_cxt.stack_track) {
		hb_enable_stack_track(rpmsg_op_thread_cxt.stack, sizeof(rpmsg_op_thread_cxt.stack));
	}
	ret = xos_thread_create(
		&rpmsg_op_thread_cxt.th, XOS_NULL,
		rpmsg_op_thread_func, XOS_NULL,
		rpmsg_op_thread_cxt.th_name,
		rpmsg_op_thread_cxt.stack, sizeof(rpmsg_op_thread_cxt.stack),
		rpmsg_op_thread_cxt.prio, XOS_NULL, 0);

	// 	rpmsg_bpu
	if (rpmsg_bpu_thread_cxt.stack_track) {
		hb_enable_stack_track(rpmsg_bpu_thread_cxt.stack, sizeof(rpmsg_bpu_thread_cxt.stack));
	}
	ret = xos_thread_create(
		&rpmsg_bpu_thread_cxt.th, XOS_NULL,
		rpmsg_bpu_thread_func, XOS_NULL,
		rpmsg_bpu_thread_cxt.th_name,
		rpmsg_bpu_thread_cxt.stack, sizeof(rpmsg_bpu_thread_cxt.stack),
		rpmsg_bpu_thread_cxt.prio, XOS_NULL, 0);

	return ret;
}

int32_t hb_test_stop()
{
	return 0;
}
