#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>
#include <getopt.h>
#include <iostream>
#include "gtest/gtest.h"
#include "common_log.h"
#include "diag_driver_test.h"

using namespace std;
#define TAG "[DiagnoseDriverTest]"

#ifndef BIT
	#define BIT(n)  (1UL << (n))
#endif

int fd;
char *case_name;
uint16_t module_id=2;
uint16_t event_id=1;
uint8_t event_level=1;
uint8_t event_status=1;
uint16_t fchm_id=1;
uint16_t fchm_err_code=2;
uint8_t payload[ENV_PAYLOAD_SIZE]={0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
uint16_t timeout=0;
uint16_t vm_id=0;
int8_t location_id=1;
uint32_t addr=0;
uint32_t val=0;
uint32_t mask=0;
struct test_diag_param param;
struct fchm_info fchm_info;
struct test_diag_vm_param vm_param;
struct test_diag_location_param location_param;
struct test_diag_reg_param reg_param;
int32_t instance_id=14;

void print_info(){
    test_debug(TAG, "  -n specify test case name");
	test_debug(TAG, "  -m module_id, range: 1-163, default value: 2");
    test_debug(TAG, "  -e event_id, range: 1-54, default value: 1");
    test_debug(TAG, "  -l event_level, range: 1: NCF_LEVEL/2: CF_LEVEL, default value: 1");
    test_debug(TAG, "  -s event_status, range: 1: EventStaSuccess/2: EventStaFail, default value: 1");
    test_debug(TAG, "  -f fchm_id, range: 1-25, default value: 1");
    test_debug(TAG, "  -c fchm_err_code, range: 1...., default value: 2");
    test_debug(TAG, "  -v vm_id, range: 0-7, default value: 0");
    test_debug(TAG, "  -a addr, default value: 0");
    test_debug(TAG, "  -t timeout(ms), default value: 0");
    test_debug(TAG, "  -i instance id, default value: 14");
}

void test_parse_opts(int argc, char *argv[]){
	int cmd_ret;
	while(1){
		static const char short_opts[] = "n:m:e:l:s:f:c:v:a:o:t:i:h";
		static const struct option long_opts[] = {
            {"case_name", 			1, 0, 'n'},
			{"module_id", 			1, 0, 'm'},
			{"event_id", 			1, 0, 'e'},
			{"event_level", 		1, 0, 'l'},
			{"event_status", 		1, 0, 's'},
			{"fchm_id", 			1, 0, 'f'},
			{"fchm_err_code", 		1, 0, 'c'},
            {"vm_id", 				1, 0, 'v'},
            {"location_id", 		1, 0, 'o'},
            {"addr", 				1, 0, 'a'},
            {"timeout", 			1, 0, 't'},
            {"instance_id", 			1, 0, 'i'},
            {"help", 				0, 0, 'h'},
			{ NULL, 0, 0, 0 }
		};
		cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
		if(cmd_ret == -1){
			break;
		}
		switch(cmd_ret){
			case 'n':
				case_name = optarg;
				break;
			case 'm':
				module_id = atoi(optarg);
				break;
			case 'e':
				event_id = atoi(optarg);
				break;
			case 'l':
				event_level = atoi(optarg);
				break;
			case 's':
				event_status = atoi(optarg);
				break;
			case 'f':
				fchm_id = atoi(optarg);
				break;
            case 'c':
				fchm_err_code = atoi(optarg);
				break;
            case 'v':
				vm_id = atoi(optarg);
				break;
            case 'o':
				location_id = atoi(optarg);
				break;
            case 'a':
				addr = atoi(optarg);
				break;
            case 't':
				timeout = atoi(optarg);
				break;
            case 'i':
				instance_id = atoi(optarg);
				break;
            case 'h':
				print_info();
				break;
		default:
			test_debug(TAG, "%d", argc);
			break;
		}
	}
}

void *os_diagnose_send_event_hd_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);
	struct test_diag_param param_thread;
	test_verbose(TAG, "diag_send_event_hardware: send hardware event cycle");

	param_thread.module_id = id + 1;
    param_thread.event_id = param.event_id;
	param_thread.timeout = timeout;
	if(id == 0)
		param_thread.event_level = 2;
	else
		param_thread.event_level = 1;
    param_thread.fchm_id = param.fchm_id;
	param_thread.fchm_err_code = 2;
	param_thread.event_status = 2;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENT_CYC, &param_thread),0);
	param_thread.event_status = 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENT_CYC, &param_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_send_event_hd_payload_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);
	struct test_diag_param param_thread;
	test_verbose(TAG, "diag_send_event_hardware_payload: send hardware event cycle");

	param_thread.module_id = id + 1;
    param_thread.event_id = param.event_id;
	param_thread.timeout = timeout;
	if(id == 0)
		param_thread.event_level = 2;
	else
		param_thread.event_level = 1;
    param_thread.fchm_id = param.fchm_id;
	param_thread.fchm_err_code = 2;
    param_thread.payload = payload;
	param_thread.event_status = 2;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENTPAYLOAD_CYC, &param_thread),0);
	param_thread.event_status = 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENTPAYLOAD_CYC, &param_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_send_event_sf_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);
	struct test_diag_param param_thread;
	test_verbose(TAG, "diag_send_event_software: send software event cycle");

	param_thread.module_id = id + 1;
    param_thread.event_id = param.event_id;
	param_thread.timeout = timeout;
	if(id == 0)
		param_thread.event_level = 2;
	else
		param_thread.event_level = 1;
	param_thread.event_status = 2;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENT_CYC, &param_thread),0);
	param_thread.event_status = 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENT_CYC, &param_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_send_event_sf_payload_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);
	struct test_diag_param param_thread;
	test_verbose(TAG, "diag_send_event_software_payload: send software event cycle");

	param_thread.module_id = id + 1;
    param_thread.event_id = param.event_id;
	param_thread.timeout = timeout;
	if(id == 0)
		param_thread.event_level = 2;
	else
		param_thread.event_level = 1;
    param_thread.payload = payload;
	param_thread.event_status = 2;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENTPAYLOAD_CYC, &param_thread),0);
	param_thread.event_status = 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENTPAYLOAD_CYC, &param_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_send_event_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);
	struct test_diag_param param_thread;
	test_verbose(TAG, "diag_send_event: send event cycle");

	param_thread.module_id = id + 1;
    param_thread.event_id = param.event_id;
	param_thread.event_status = 2;
	param_thread.timeout = timeout;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENT_CYC, &param_thread),0);
	param_thread.event_status = 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENT_CYC, &param_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_send_event_payload_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);
	struct test_diag_param param_thread;
	test_verbose(TAG, "diag_send_event_payload: send event cycle");

	param_thread.module_id = id + 1;
    param_thread.event_id = param.event_id;
    param_thread.payload = payload;
	param_thread.event_status = 2;
	param_thread.timeout = timeout;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENTPAYLOAD_CYC, &param_thread),0);
	param_thread.event_status = 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENTPAYLOAD_CYC, &param_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_report_probe_sta_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);

	uint16_t module_id_thread = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_PROBESTA, module_id_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_report_remove_sta_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);

	uint16_t module_id_thread = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_REMOVESTA, module_id_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_report_suspend_sta_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);

	uint16_t module_id_thread = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_SUSPENDSTA, module_id_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_report_resume_sta_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);

	uint16_t module_id_thread = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_RESUMESTA, module_id_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_detect_switch_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);
	struct fchm_info fchm_info_thread;

	fchm_info_thread.fchm_err_code = fchm_err_code;
	fchm_info_thread.fchm_id = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IODETECTSWITCH_FCHMID_CYC, &fchm_info_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_set_vm_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);

	uint16_t fchm_err_code_thread = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETVM_CYC, fchm_err_code_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_set_answer_core_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);

	uint16_t fchm_err_code_thread = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETCORE_CYC, fchm_err_code_thread),0);

	pthread_exit(NULL);
}

void *os_diagnose_set_stl_location_thread(void *thread_id)
{
	uint16_t id = *(uint16_t *)thread_id;
	test_verbose(TAG, "this is thread %d \n", id);

	uint16_t module_id_thread = id + 1;
	EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETSTLLOCATION_CYC, module_id_thread),0);

	pthread_exit(NULL);
}

namespace diagnose_kernel{
	namespace{
		class test_diag_kernel_space_api: public :: testing::Test{
		protected:
			test_diag_kernel_space_api(){
				// You can do set-up work for each test here.
			}
			~test_diag_kernel_space_api(){
				// You can do clean-up work that doesn't throw exceptions here.
			}

			void MySetUp(){
				
			}

			void MyTearDown(){

			}
		};

		TEST_F(test_diag_kernel_space_api, register_again){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREG, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, unregister_again){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOUNREG, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, periodic_check){
			test_verbose(TAG, "periodic_check test start.");
                        int ret = ioctl(fd, J6_DIAGNOSE_PERIOD_CHECK, module_id);
                        EXPECT_EQ(ret, 0);
                }
		TEST_F(test_diag_kernel_space_api, register_unregister_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREG_UNREG_CYC, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_hd_single){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENT, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_hd_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENT_CYC, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_hd_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "diag_send_event_hardware: send hardware event cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_hd_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, send_event_hd_payload_single){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENTPAYLOAD, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_hd_payload_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOHWEVENTPAYLOAD_CYC, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_hd_payload_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "diag_send_event_hardware_payload: send hardware event cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_hd_payload_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, send_event_sf_single){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENT, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_sf_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENT_CYC, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_sf_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "diag_send_event_hardware: send hardware event cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_sf_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, send_event_sf_payload_single){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENTPAYLOAD, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_sf_payload_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSFEVENTPAYLOAD_CYC, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_sf_payload_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "diag_send_event_hardware_payload: send hardware event cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_sf_payload_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, report_probe_sta_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_PROBESTA, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, report_remove_sta_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_REMOVESTA, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, report_suspend_sta_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_SUSPENDSTA, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, report_resume_sta_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOREPORT_RESUMESTA, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, report_probe_sta_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8]={0,1,2,3,4,5,6,7};
			test_verbose(TAG, "report probe status cycle multithread");

			for(i=0;i<8;i++){
				data[i] = i;
				rc = pthread_create(&tids[i],NULL,os_diagnose_report_probe_sta_thread,(void *)(&data[i]));
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, report_remove_sta_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8]={0,1,2,3,4,5,6,7};
			test_verbose(TAG, "report remove status cycle multithread");

			for(i=0;i<8;i++){
				data[i] = i;
				rc = pthread_create(&tids[i],NULL,os_diagnose_report_remove_sta_thread,(void *)(&data[i]));
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, report_suspend_sta_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8]={0,1,2,3,4,5,6,7};
			test_verbose(TAG, "report suspend status cycle multithread");

			for(i=0;i<8;i++){
				data[i] = i;
				rc = pthread_create(&tids[i],NULL,os_diagnose_report_suspend_sta_thread,(void *)(&data[i]));
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, report_resume_sta_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8]={0,1,2,3,4,5,6,7};
			test_verbose(TAG, "report resume status cycle multithread");

			for(i=0;i<8;i++){
				data[i] = i;
				rc = pthread_create(&tids[i],NULL,os_diagnose_report_resume_sta_thread,(void *)(&data[i]));
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, report_sta_cycle_multithread){
			int32_t i,j,rc;
			pthread_t tids[8];
			int32_t data[8]={0,1,2,3,4,5,6,7};
			test_verbose(TAG, "report status cycle multithread");

			for(i=0;i<8;i++){
				j = i/2;
				switch(j){
				case 0:
					rc = pthread_create(&tids[i],NULL,os_diagnose_report_probe_sta_thread,(void *)(&data[i])); 
            		break;
				case 1:
					rc = pthread_create(&tids[i],NULL,os_diagnose_report_remove_sta_thread,(void *)(&data[i])); 
            		break;
				case 2:
					rc = pthread_create(&tids[i],NULL,os_diagnose_report_suspend_sta_thread,(void *)(&data[i])); 
            		break;
				case 3:
					rc = pthread_create(&tids[i],NULL,os_diagnose_report_resume_sta_thread,(void *)(&data[i]));
            		break;
				}
				if(rc){
				test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, detect_switch_off_again){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IODETECTSWITCH_OFF, &fchm_info),0);
		}
		TEST_F(test_diag_kernel_space_api, detect_switch_on_again){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IODETECTSWITCH_ON, &fchm_info),0);
		}
		TEST_F(test_diag_kernel_space_api, detect_switch_on_off_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IODETECTSWITCH_OFFON_CYC, &fchm_info),0);
		}
		TEST_F(test_diag_kernel_space_api, detect_switch_fchm_id_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IODETECTSWITCH_FCHMID_CYC, &fchm_info),0);
		}
		TEST_F(test_diag_kernel_space_api, detect_switch_fchm_id_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "fchm_code_detect_switch: fchm_id cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_detect_switch_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, set_vm_single){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETVM, &vm_param),0);
		}
		TEST_F(test_diag_kernel_space_api, set_vm_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETVM_CYC, fchm_err_code),0);
		}
		TEST_F(test_diag_kernel_space_api, set_vm_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "fchm_code_set_vm: cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_set_vm_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, set_answer_core_single){
			if(vm_param.vm_id==0 || vm_param.vm_id>2){
				test_err(TAG, "error! core id range: ACORE_ANS = 1, RCORE_ANS = 2");
			}
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETCORE, &vm_param),0);
		}
		TEST_F(test_diag_kernel_space_api, set_answer_core_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETCORE_CYC, fchm_err_code),0);
		}
		TEST_F(test_diag_kernel_space_api, set_answer_core_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "fchm_code_set_answer_core: cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_set_answer_core_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, write_read_reg_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IORWREG_CYC, &reg_param),0);
		}
		TEST_F(test_diag_kernel_space_api, get_moduleid_again){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOGETMODULEID, &fchm_info),0);
		}
		TEST_F(test_diag_kernel_space_api, get_moduleid_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOGETMODULEID_CYC, fchm_err_code),0);
		}
		TEST_F(test_diag_kernel_space_api, set_stl_location){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETSTLLOCATION, &location_param),0);
		}
		TEST_F(test_diag_kernel_space_api, set_stl_location_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOSETSTLLOCATION_CYC, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, set_stl_location_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "diag_set_stl_location: cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_set_stl_location_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, usr_register_again){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_USR_IOREG, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, usr_unregister_again){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_USR_IOUNREG, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, usr_register_unregister_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_USR_IOREG_UNREG_CYC, module_id),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_single){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENT, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENT_CYC, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "diag_send_event: send event cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, send_event_payload_single){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENTPAYLOAD, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_payload_cycle){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOEVENTPAYLOAD_CYC, &param),0);
		}
		TEST_F(test_diag_kernel_space_api, send_event_payload_cycle_multithread){
			int32_t i,rc;
			pthread_t tids[8];
			int32_t data[8];
			test_verbose(TAG, "diag_send_event_payload: send event cycle multithread");
			
			for(i=0;i<8;i++){
				data[i] = i;
				rc =  pthread_create(&tids[i],NULL,os_diagnose_send_event_payload_thread,(void *)(&data[i])); 
				if(rc){
					test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<8;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, send_event_cycle_all_multithread){
			int32_t i,j,rc;
			pthread_t tids[12];
			int32_t data[12]={0,1,2,3,4,5,6,7,8,9,10,11};
			test_verbose(TAG, "hb_send_event: send event cycle multithread");

			for(i=0;i<12;i++){
				j = i/2;
				switch(j){
				case 0:
					rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_hd_thread,(void *)(&data[i])); 
            		break;
				case 1:
					rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_hd_payload_thread,(void *)(&data[i])); 
            		break;
				case 2:
					rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_sf_thread,(void *)(&data[i])); 
            		break;
				case 3:
					rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_sf_payload_thread,(void *)(&data[i]));
            		break;
				case 4:
					rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_thread,(void *)(&data[i])); 
            		break;
				case 5:
					rc = pthread_create(&tids[i],NULL,os_diagnose_send_event_payload_thread,(void *)(&data[i])); 
            		break;
				}
				if(rc){
				test_err(TAG, "error:failed creat pthread %d",i);
				}
			}

			for(i=0;i<12;i++){
				pthread_join(tids[i],NULL); 
			}
		}
		TEST_F(test_diag_kernel_space_api, hb_ipc_close_instance){
			EXPECT_EQ(ioctl(fd, J6_DIAGNOSE_IOCLOSEIPC, instance_id),0);
		}
	
	} // namespace
} // namespace diagnose_kernel

int main(int argc, char **argv)
{
	::testing::InitGoogleTest(&argc, argv);
	int ret = 0;

	if(argc<1){
		print_info();
		exit(1);
	}
	test_parse_opts(argc, argv);

    param.module_id = module_id;
    param.event_id = event_id;
    param.event_level = event_level;
    param.event_status = event_status;
    param.fchm_id = fchm_id;
    param.fchm_err_code = fchm_err_code;
    param.payload = payload;
    param.timeout = timeout;
	test_debug(TAG, "module_id=%d,event_id=%d,event_level=%d,event_status=%d,fchm_id=%d,fchm_err_code=%d,timeout=%d", param.module_id,param.event_id,param.event_level,param.event_status,param.fchm_id,param.fchm_err_code,param.timeout);

    fchm_info.fchm_id = fchm_id;
    fchm_info.fchm_err_code = fchm_err_code;

    vm_param.fchm_id = fchm_id;
    vm_param.fchm_err_code = fchm_err_code;
    vm_param.vm_id = vm_id;

    reg_param.module_id = module_id;
    reg_param.addr = addr;
    reg_param.val = val;
    reg_param.mask = mask;

	location_param.module_id = module_id;
	location_param.location = location_id;

	fd = open("/dev/j6_diagnose_driver_test", O_RDWR);
	test_debug(TAG, "fd=%d", fd);
	if (fd < 0) {
		test_err(TAG, "Unable to open /dev/j6_diagnose_driver_test");
		exit(1);
	}
	test_debug(TAG, "fd=%d", fd);

	ret = RUN_ALL_TESTS();

    close(fd);
    if (ret != 0) {
        test_debug(TAG, "ioctl, fd=%d, ret=%d\n", fd, ret);
		test_err(TAG, "diagnose driver test FAIL!!!\n");
        exit(1);
    }else
		test_pass(TAG, "diagnose driver test PASS!!!\n");
    
    return ret;
}
