#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include "gtest/gtest.h"
#include "hb_ipcfhal_interface.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <hbmem.h>
#include <getopt.h>
#include <stdint.h>
#include <iostream>
#include "ipcf_hal_errno.h"
#include "ipcf_func.h"
extern struct cmd_json *cmd_json_arr;
extern struct thread_info thread_info_arr[64];
extern hb_mem_common_buf_t send_buf[64];
extern hb_mem_common_buf_t recv_buf[64];
extern uint8_t config_num;
const char* json_file="";
static uint8_t hb_performance;


// #include "hb_crypto.h"
class IPCFTest :public testing::Test {
protected:
        static void SetUpTestCase() {
                std::cout << "Setup CaseTest test case" << std::endl;
        }
        static void TearDownTestCase() {
                std::cout << "Tear down CaseTest test case" << std::endl;
        }

    virtual void SetUp()
    {
        parse_json(json_file);
        init_buf(config_num);

    }
    virtual void TearDown()
    {
        deinit_buf(config_num);
        printf("deinit buf sucess\r\n");

    }
};
// cd /map/ ./ipcf_test --gtest_filter=IPCFTest.onlyrecv_bychan -f 3ins8chn.json
TEST_F(IPCFTest, onlyrecv_bychan)
{
    pthread_t *thread_id = new pthread_t[config_num * 2];


    for (uint32_t i = 0; i < config_num; i++)
    {

        ASSERT_GE(hb_ipcfhal_getchan_byjson(cmd_json_arr[i].chanName, &thread_info_arr[i].channel, "ipcf_config.json"), 0);
        ASSERT_EQ(hb_ipcfhal_init(&thread_info_arr[i].channel), 0);
        ASSERT_GE(hb_ipcfhal_config(&thread_info_arr[i].channel), 0);
        thread_info_arr[i].pthreadID = i;
    }

    for (uint32_t i = 0; i < config_num; i++)
    {
        pthread_create(&thread_id[i], NULL, (void* (*)(void*))recv_thread, (void*)&thread_info_arr[i]);
    }



    for (uint32_t i = 0; i < config_num; i++)

    {
        pthread_join(thread_id[i], NULL);
        sleep(1);
    }
    for(uint32_t i = 0; i < config_num; i++)
    {
        ASSERT_EQ(hb_ipcfhal_deinit(&thread_info_arr[i].channel),0);
    }
}
// cd /map/ ./ipcf_test --gtest_filter=IPCFTest.stability_sendrecvloop_bychan
TEST_F(IPCFTest, stability_sendrecvloop_bychan)
{
    pthread_t *thread_id = new pthread_t[config_num * 2];


    for (uint32_t i = 0; i < config_num; i++)
    {

        ASSERT_GE(hb_ipcfhal_getchan_byjson(cmd_json_arr[i].chanName, &thread_info_arr[i].channel, "ipcf_config.json"), 0);
        ASSERT_EQ(hb_ipcfhal_init(&thread_info_arr[i].channel), 0);
        ASSERT_GE(hb_ipcfhal_config(&thread_info_arr[i].channel), 0);
        thread_info_arr[i].pthreadID = i;
    }

    for (uint32_t i = 0; i < config_num; i++)
    {
        pthread_create(&thread_id[i], NULL, (void* (*)(void*))recv_thread, (void*)&thread_info_arr[i]);
    }

    for (uint32_t i = config_num; i < config_num*2; i++)
    {
        thread_info_arr[i-config_num].pthreadID = i-config_num;
        pthread_create(&thread_id[i], NULL, (void* (*)(void*))send_thread, (void*)&thread_info_arr[i-config_num]);
    }



    for (uint32_t i = 0; i < config_num*2; i++)
    // for (uint32_t i = 0; i < config_num; i++)
    // for (uint32_t i = config_num; i < config_num*2; i++)
    {
        pthread_join(thread_id[i], NULL);
        sleep(1);
    }
    for(uint32_t i = 0; i < config_num; i++)
    {
        ASSERT_EQ(hb_ipcfhal_deinit(&thread_info_arr[i].channel),0);
    }
}
// cd /map/ ./ipcf_test --gtest_filter=IPCFTest.parsejson
TEST_F(IPCFTest, parsejson){
    char buf[64];
    for(int i =0; i < config_num; i++ ){
        for (int j = 0; j < 64; j+=4) {
            *(uint32_t*)(buf+j) = *(uint32_t*)(cmd_json_arr[i].chanName+j);
        }
        printf("cmd_json_arr[%d].chanName = %s\r\n", i, buf);
        printf("cmd_json_arr[%d].instanceID = %d\r\n", i, cmd_json_arr[i].instanceID);
        printf("cmd_json_arr[%d].chanID = %d\r\n", i, cmd_json_arr[i].chanID);
        printf("cmd_json_arr[%d].cpu_send_size = %u\r\n", i, cmd_json_arr[i].cpu_send_size);
        printf("cmd_json_arr[%d].mcu_send_size = %u\r\n", i, cmd_json_arr[i].mcu_send_size);
        printf("cmd_json_arr[%d].cpu_send_num = %lu\r\n", i, cmd_json_arr[i].cpu_send_num);
        printf("cmd_json_arr[%d].use_irq = %d\r\n", i, cmd_json_arr[i].use_irq);
        printf("cmd_json_arr[%d].use_mdma = %d\r\n", i, cmd_json_arr[i].use_mdma);
        printf("cmd_json_arr[%d].cpu_recv_status = 0x%lx\r\n", i, cmd_json_arr[i].cpu_recv_status);
        printf("cmd_json_arr[%d].mcu_recv_status = 0x%lx\r\n", i, cmd_json_arr[i].mcu_recv_status);
        printf("cmd_json_arr[%d].coreID = %d\r\n", i, cmd_json_arr[i].coreID);
    }
}

/******************************************************************************/
/*-----------------------------------Main-----------------------------------*/
/******************************************************************************/

void print_usage(const char *prog){
    printf("Usage: %s \n", prog);
    puts(
        "-f --json_file\n"
        "-p --hb_performance\n"


      );
}

void parse_opts(int argc, char *argv[]){
     while (1) {
       static const char short_options[] = "a:b:c:d:e:f:l:p:";
       static const struct option long_options[] = {
            {"json_file",1,0,'f'},
            {"hb_performance",1,0,'p'},
            {NULL,0,0,0},
       };
       int cmd_ret;
       cmd_ret = getopt_long(argc, argv, short_options, long_options, NULL);
       if (cmd_ret == -1){
            break;
        }
        switch (cmd_ret) {
            case 'f': json_file = optarg;break;
            case 'p': hb_performance = atoi(optarg);break;
            default: print_usage(argv[0]);break;
        }
    }
}
int main(int argc, char* argv[]){

    parse_opts(argc, argv);
    testing::GTEST_FLAG(output) = "xml:";
        ::testing::InitGoogleTest(&argc, argv);
        return RUN_ALL_TESTS();
}

