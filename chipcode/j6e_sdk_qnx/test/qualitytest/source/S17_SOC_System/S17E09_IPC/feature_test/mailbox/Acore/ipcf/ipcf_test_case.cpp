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
#include "../common/common_log.h"
#include "../common/ipc_func.h"
#include <getopt.h>
#include <stdint.h>
#include <iostream>
#include "ipcf_hal_errno.h"

// #include "hb_crypto.h"
class IPCFTest :public testing::Test {
protected:
	static void SetUpTestCase() {
		std::cout << "Setup CaseTest test case" << std::endl;
	}
	static void TearDownTestCase() {
		std::cout << "Tear down CaseTest test case" << std::endl;
	}
    void init_ipcinfo(ipcf_info_t *ipcf_info_setup){
        uint64_t max_size = 8192;
        ipcf_info_setup->json_file="ipcf_config.json";
        for (int i = 0; i < 2; i++)
        {
            hb_mem_alloc_com_buf(max_size, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &ipcf_info_setup->send_buf[i]);
            hb_mem_alloc_com_buf(max_size, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &ipcf_info_setup->recv_buf[i]);
            for(uint64_t j = 0; j < max_size; j++){
                ipcf_info_setup->send_buf[i].virt_addr[j] = rand()%255;
            }
        }
    }
    void deinit_ipcinfo(ipcf_info_t ipcf_info_teardown){
        for (int i = 0; i < 2; i++)
        {
            if (ipcf_info_teardown.send_buf[i].virt_addr != NULL)
            {
                hb_mem_free_buf(ipcf_info_teardown.send_buf[i].fd);
            }
            if (ipcf_info_teardown.recv_buf[i].virt_addr != NULL)
            {
                hb_mem_free_buf(ipcf_info_teardown.recv_buf[i].fd);
            }
        }
    }
    virtual void SetUp()
    {
        hb_mem_module_open();
        init_ipcinfo(&ipcfinfo);
        map_pyaddr();

    }
    virtual void TearDown()
    {
        deinit_ipcinfo(ipcfinfo);
        hb_mem_module_close();
    }
public:
    ipcf_info_t ipcfinfo;
};
extern const char* hb_chan_name;
extern int16_t hb_ipcf_size;
extern int16_t hb_count;
extern int16_t hb_instance_id;
TEST_F(IPCFTest, recv_test)
{

    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = hb_ipcf_size;
    ipcfinfo.send_count=1;
    ipcf_recv_func(ipcfinfo);
}
TEST_F(IPCFTest, loop_recv_test)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = hb_ipcf_size;
    ipcfinfo.send_count=1;
    ipcf_loop_recv_func(ipcfinfo,hb_count);
}
TEST_F(IPCFTest, loop_recv_lightCRC)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = hb_ipcf_size;
    ipcfinfo.send_count=1;
    ipcf_loop_recv_func(ipcfinfo,hb_count);
}
TEST_F(IPCFTest, recv_by8chan_test)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = hb_ipcf_size;
    ipcfinfo.send_count=1;
    ipcf_loop_recv_func(ipcfinfo,hb_count);
}
TEST_F(IPCFTest, send_test)
{
    // ipcfinfo.chan_name="cpu2cpu_ins6ch0";
    ipcfinfo.chan_name=hb_chan_name;
    printf("hb_ipc_size = %d\r\n",hb_ipcf_size);
    ipcfinfo.size = hb_ipcf_size;
    printf("ipcfinfo.size = %d\r\n",ipcfinfo.size);
    ipcfinfo.send_count=hb_count;
    ipcfinfo.lightcrc = hb_lightCRC;
    ipcf_send_func(ipcfinfo);

}
TEST_F(IPCFTest, performance_test)
{
    // ipcfinfo.chan_name="cpu2cpu_ins6ch0";
    ipcfinfo.chan_name=hb_chan_name;
    printf("hb_ipc_size = %d\r\n",hb_ipcf_size);
    ipcfinfo.size = hb_ipcf_size;
    printf("ipcfinfo.size = %d\r\n",ipcfinfo.size);
    ipcfinfo.send_count=hb_count;
    ipcfinfo.lightcrc = hb_lightCRC;
    ipcf_send_lightCRC_func(ipcfinfo);

}
TEST_F(IPCFTest, bigdata_smalldata_random_send)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = 0;
    ipcfinfo.send_count=7;
    ipcf_send_func(ipcfinfo);
    sleep(10);
}
TEST_F(IPCFTest, bigdata_send_recv)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.send_count=1;
    ipcf_send_recv_func(ipcfinfo);
}
TEST_F(IPCFTest, smalldata_send_recv)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = 10;
    ipcf_send_recv_func(ipcfinfo);
}
TEST_F(IPCFTest, bigdata_smalldata_random_send_recv)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = 0;
    ipcf_send_recv_func(ipcfinfo);
}
TEST_F(IPCFTest, loop_send_recv)
{
    ipcfinfo.chan_name=hb_chan_name;
    ipcfinfo.size = 512;
    ipcfinfo.send_count = 1000;
    ipcf_send_recv_func(ipcfinfo);
}

// =================================send
TEST_F(IPCFTest, sendby8chan)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_end;
	for (int i = 0; i < 8; i++)
	{
        char chanName[50];
        ipcf_info_t ipcfinfo_thread;
        init_ipcinfo(&ipcfinfo_thread);
        printf("---json = %s\r\n", ipcfinfo_thread.json_file);
        sprintf(chanName, "cpu2mcu_ins1ch%d",i);
        ipcfinfo_thread.chan_name=chanName;
        ipcfinfo_thread.size = rand()%1024+5;
        ipcfinfo_thread.send_count = 1;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_send_func_thread, (void*)&ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
		//sleep(1);
	}
    init_ipcinfo(&ipcfinfo_end);
    ipcfinfo_end.chan_name="cpu2mcu_ins1ch0";
    ipcf_send_end(ipcfinfo_end);
}

TEST_F(IPCFTest, sendloop_byins1_8chan)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_end;
    ipcf_info_t ipcfinfo_thread[8];
    char chanName[8][50];
	for (int i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins1ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = rand()%1024+5;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_send_func_thread, (void*)&ipcfinfo_thread[i]);
		// deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
    init_ipcinfo(&ipcfinfo_end);
    ipcfinfo_end.chan_name="cpu2mcu_ins1ch0";
    ipcf_send_end(ipcfinfo_end);
    deinit_ipcinfo(ipcfinfo_end);
}
// TEST_F(IPCFTest, recvloop_by8chan)
// {
//     pthread_t thread_id[8];
// 	for (int i = 0; i < 8; i++)
// 	{
//         char chanName[50];
//         ipcf_info_t ipcfinfo_thread;
//         init_ipcinfo(&ipcfinfo_thread);
//         printf("---json = %s\r\n", ipcfinfo_thread.json_file);
//         sprintf(chanName, "cpu2mcu_ins0ch%d",i);
//         ipcfinfo_thread.chan_name=chanName;
//         printf("hb_count = %d\r\n", hb_count);
//         ipcfinfo_thread.send_count = hb_count;
// 		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_func_thread, (void*)&ipcfinfo_thread);
// 		//deinit_ipcinfo(ipcfinfo_thread);
// 	}
// 	for (int i = 0; i < 8; i++)
// 	{
// 		pthread_join(thread_id[i], NULL);
// 		sleep(1);
// 	}
// }

TEST_F(IPCFTest, sendloop_byins2_2chan)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_end;
    ipcf_info_t ipcfinfo_thread[8];
    char chanName[8][50];
	for (int i = 0; i < 2; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins2ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = rand()%1024+5;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_send_func_thread, (void*)&ipcfinfo_thread[i]);
		// deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 2; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
    init_ipcinfo(&ipcfinfo_end);
    ipcfinfo_end.chan_name="cpu2mcu_ins2ch0";
    ipcf_send_end(ipcfinfo_end);
    deinit_ipcinfo(ipcfinfo_end);
}
TEST_F(IPCFTest, sendloop_byins0_8chan_rollingCRC)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    char chanName[8][50];
	for (int i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = 4096;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_send_rollingCRC_thread, (void*)&ipcfinfo_thread[i]);
		// deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}

}
TEST_F(IPCFTest, sendloop_byins1_8chan_rollingCRC)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    char chanName[8][50];
	for (int i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins1ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = rand()%4090+5;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_send_rollingCRC_thread, (void*)&ipcfinfo_thread[i]);
		// deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}

}

TEST_F(IPCFTest, sendloop_byins2_2chan_rollingCRC)
{
    pthread_t thread_id[2];
    ipcf_info_t ipcfinfo_thread[2];
    char chanName[2][50];
	for (int i = 0; i < 2; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins2ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = rand()%2043+5;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_send_rollingCRC_thread, (void*)&ipcfinfo_thread[i]);
		// deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 2; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
}
TEST_F(IPCFTest, sendbychan_process)
{
    ipcfinfo.chan_name=hb_chan_name;
    printf("hb_ipc_size = %d\r\n",hb_ipcf_size);
    ipcfinfo.size = hb_ipcf_size;
    printf("ipcfinfo.size = %d\r\n",ipcfinfo.size);
    ipcfinfo.send_count=1;
    ipcf_send_func_bychan(ipcfinfo);
}
TEST_F(IPCFTest, sendend)
{
    ipcfinfo.chan_name="cpu2mcu_ins1ch0";
    ipcf_send_end(ipcfinfo);
}

// =================================recv
TEST_F(IPCFTest, recvby8chan)
{
    pthread_t thread_id[8];
	for (int i = 0; i < 8; i++)
	{
        char chanName[50];
        ipcf_info_t ipcfinfo_thread;
        init_ipcinfo(&ipcfinfo_thread);
        printf("---json = %s\r\n", ipcfinfo_thread.json_file);
        sprintf(chanName, "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread.chan_name=chanName;
        switch (i)
        {
        case 0:
            ipcfinfo_thread.size = 512;break;
        case 1:
            ipcfinfo_thread.size = 240;break;
        case 2:
            ipcfinfo_thread.size = 1024;break;
        case 3:
            ipcfinfo_thread.size = 2048;break;
        case 4:
            ipcfinfo_thread.size = 10;break;
        case 5:
            ipcfinfo_thread.size = 4096;break;
        case 6:
            ipcfinfo_thread.size = 100;break;
        case 7:
            ipcfinfo_thread.size = 3014;break;
        default:
            break;
        }
        ipcfinfo_thread.send_count = 1;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_func_thread, (void*)&ipcfinfo_thread);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 7; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
}
TEST_F(IPCFTest, recvloop_by1ins1ch)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 0; i < 1; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_rollingCRC_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 1; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
TEST_F(IPCFTest, recvloop_by1ins2ch)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 0; i < 2; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_rollingCRC_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 1; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
TEST_F(IPCFTest, recvloop_byins0_8chan)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_func_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
}
TEST_F(IPCFTest, recvloop_byins0_8chan_rollingCRC)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_rollingCRC_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
TEST_F(IPCFTest, recvloop_by1ins1chan_rollingCRC)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    init_ipcinfo(&ipcfinfo_thread[0]);
    printf("---json = %s\r\n", ipcfinfo_thread[0].json_file);
    ipcfinfo_thread[0].chan_name=hb_chan_name;
    printf("hb_count = %d\r\n", hb_count);
    ipcfinfo_thread[0].send_count = hb_count;
    pthread_create(&thread_id[0], NULL, (void* (*)(void*))ipcf_recv_rollingCRC_thread, (void*)&ipcfinfo_thread[0]);
    //deinit_ipcinfo(ipcfinfo_thread);

    pthread_join(thread_id[0], NULL);

}
TEST_F(IPCFTest, recvloop_byins9_2chan)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 0; i < 2; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins9ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_func_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 2; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
TEST_F(IPCFTest, recvloop_byins9_2chan_rollingCRC)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 0; i < 2; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins9ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_rollingCRC_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 2; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
}
TEST_F(IPCFTest, cpu2cpu_sendByins5)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    char chanName[8][50];
	for (int i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2cpu_ins5ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = rand()%1024+5;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_send_func_thread, (void*)&ipcfinfo_thread[i]);
		// deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
TEST_F(IPCFTest, cpu2cpu_recvByins6)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    char chanName[8][50];
	for (int i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2cpu_ins6ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_func_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
TEST_F(IPCFTest, recvloop_byins0_4chan)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 0; i < 4; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_func_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 0; i < 4; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
}
TEST_F(IPCFTest, recvloop_byins1_4chan)
{
    pthread_t thread_id[8];
    ipcf_info_t ipcfinfo_thread[8];
    // int index[8]={0,1,2,3,4,5,6,7};
    char chanName[8][50];
	for (int i = 4; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins1ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        printf("hb_count = %d\r\n", hb_count);
        ipcfinfo_thread[i].send_count = hb_count;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))ipcf_recv_func_thread, (void*)&ipcfinfo_thread[i]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
	for (int i = 4; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
}

TEST_F(IPCFTest, test_perf_cpu2mcu_1kb) {

	phc_open("/dev/hrtc0");
}

#if 0
TEST_F(IPCFTest, test_rely_cpu2mcu_mulps) {

    pthread_t tid_tx0 = 0;
	pthread_t tid_rx0 = 0;
    pid_t ps_pid, child1, child2, child3;
	ps_pid = fork();
	ASSERT_TRUE(ps_pid >= 0);
	if (ps_pid > 0) {
		EXPECT_EQ(0,
			hb_ipcfhal_getchan_byjson(
			"cpu2mcu_ins0ch0",
			&(ipcfinfo.channel),
			ipcfinfo.json_file));
	} else {
		child1 = fork();
		if (child1 > 0) {
			EXPECT_EQ(0,
				hb_ipcfhal_getchan_byjson(
				"cpu2mcu_ins1ch0",
				&(ipcfinfo.channel),
				ipcfinfo.json_file));
		} else {
			child2 = fork();
			if (child2 > 0) {
				EXPECT_EQ(0,
					hb_ipcfhal_getchan_byjson(
					"cpu2mcu_ins2ch0",
					&(ipcfinfo.channel),
					ipcfinfo.json_file));
			} else {
				child3 = fork();
				if (child3 > 0) {
					EXPECT_EQ(0,
						hb_ipcfhal_getchan_byjson(
						"cpu2mcu_ins9ch0",
						&(ipcfinfo.channel),
						ipcfinfo.json_file));
				} else {
					EXPECT_EQ(0,
						hb_ipcfhal_getchan_byjson(
						"cpu2mcu_ins10ch0",
						&(ipcfinfo.channel),
						ipcfinfo.json_file));
				}
			}
		}
	}
    EXPECT_EQ(0, hb_ipcfhal_init(&(ipcfinfo.channel)));
	EXPECT_EQ(0, hb_ipcfhal_config(&(ipcfinfo.channel)));
    ipcfinfo.send_count=1;
    pthread_create(&tid_tx0, NULL, (void* (*)(void*))tx_pthread, (void*)&ipcfinfo);
    pthread_create(&tid_rx0, NULL, (void* (*)(void*))rx_pthread, (void*)&ipcfinfo);
    if (ps_pid > 0) {
		wait(NULL);
		printf("child process[%d] exit\n", ps_pid);
	} else {
		if (child1 > 0) {
			wait(NULL);
		} else {
			if (child2 > 0) {
				wait(NULL);
			} else {
				if (child3 > 0) {
					wait(NULL);
				} else {
					exit(0);
				}
			}
		}
		printf("child process[%d] exiting\n", ps_pid);
		exit(0);
	}
}
#endif
TEST_F(IPCFTest, stop_stability)
{
    ipcf_info_t ipcfinfo_thread[hb_chan_count];
    char chanName[hb_chan_count][50];
    ipcfhal_chan_t channel = {0,};
	for (uint32_t i = 0; i < hb_chan_count; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        hb_ipcfhal_getchan_byjson(ipcfinfo_thread[i].chan_name, &channel, ipcfinfo_thread[i].json_file);
        hb_ipcfhal_deinit(&channel);
    }
    for (uint32_t i = 0; i < hb_chan_count; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins1ch%d",i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        hb_ipcfhal_getchan_byjson(ipcfinfo_thread[i].chan_name, &channel, ipcfinfo_thread[i].json_file);
        hb_ipcfhal_deinit(&channel);
    }
}

TEST_F(IPCFTest, stability_sendloop_by8chan)
{
    pthread_t thread_id[hb_chan_count];
    ipcf_info_t ipcfinfo_thread[hb_chan_count];
    char chanName[hb_chan_count][50];

	for (uint32_t i = 0; i < hb_chan_count; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins%dch%d",hb_instance_id,i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = hb_ipcf_size;
        ipcfinfo_thread[i].instance = hb_instance_id;
        ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo_thread[i].chan_name, &ipcfinfo_thread[i].channel, ipcfinfo_thread[i].json_file), 0);
        ASSERT_EQ(hb_ipcfhal_init(&ipcfinfo_thread[i].channel), 0);
        printf("--------init_ipcf_channel 222 = %s \r\n", ipcfinfo_thread[i].json_file);
        ASSERT_GE(hb_ipcfhal_config(&ipcfinfo_thread[i].channel), 0);
        printf("--------stability_ipcf_send_thread:ipcfinfo_thread.chan_name =%s,channel->id=%d, channel->name=%s\r\n", ipcfinfo_thread[i].chan_name, ipcfinfo_thread[i].channel.id, ipcfinfo_thread[i].channel.name);

		pthread_create(&thread_id[i], NULL, (void* (*)(void*))stability_ipcf_send_thread, (void*)&ipcfinfo_thread[i]);
	}

	for (uint32_t i = 0; i < hb_chan_count; i++)
	{
		pthread_join(thread_id[i], NULL);
        sleep(1);
	}
}


TEST_F(IPCFTest, stability_sendrecvloop_bychan)
{
    pthread_t thread_id[100];
    ipcf_info_t ipcfinfo_thread[100];
    char chanName[100][50];

    for (uint32_t i = 0; i < hb_chan_count; i++)
	{
        init_ipcinfo(&ipcfinfo_thread[i]);
        printf("---json = %s\r\n", ipcfinfo_thread[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins%dch%d",hb_instance_id,i);
        ipcfinfo_thread[i].chan_name=chanName[i];
        ipcfinfo_thread[i].send_count = hb_count;
        ipcfinfo_thread[i].size = hb_ipcf_size;
        ipcfinfo_thread[i].instance = hb_instance_id;
        ipcfinfo_thread[i].channel = {0,};
        ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo_thread[i].chan_name, &ipcfinfo_thread[i].channel, ipcfinfo_thread[i].json_file), 0);
        ASSERT_EQ(hb_ipcfhal_init(&ipcfinfo_thread[i].channel), 0);
        ASSERT_GE(hb_ipcfhal_config(&ipcfinfo_thread[i].channel), 0);
        printf("--------init_ipcf_channel:ipcfinfo_thread.chan_name =%s,channel->id=%d, channel->name=%s-------\r\n", ipcfinfo_thread[i].chan_name, ipcfinfo_thread[i].channel.id, ipcfinfo_thread[i].channel.name);
    }

	for (uint32_t i = 0; i < hb_chan_count; i++)
	{
    	pthread_create(&thread_id[i], NULL, (void* (*)(void*))stability_ipcf_recv_thread, (void*)&ipcfinfo_thread[i]);
	}

    for (uint32_t i = hb_chan_count; i < hb_chan_count*2; i++)
	{
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))stability_ipcf_send_thread, (void*)&ipcfinfo_thread[i-hb_chan_count]);
		//deinit_ipcinfo(ipcfinfo_thread);
	}
    pthread_create(&thread_id[hb_chan_count*2], NULL, (void* (*)(void*))print_monitor_status, (void*)&ipcfinfo_thread[0]);


    shm_ctrl->cpu_status[hb_instance_id] = CPU_START_TRANSFER ;

	for (uint32_t i = 0; i <= hb_chan_count*2; i++)
	{
		pthread_join(thread_id[i], NULL);
        sleep(1);
	}
}
TEST_F(IPCFTest, customer_sendrecvloop_bychan)
{
    pthread_t thread_id[10];
    ipcf_info_t ipcfinfo_thread;

    init_ipcinfo(&ipcfinfo_thread);
    ipcfinfo_thread.chan_name = hb_chan_name;
    ipcfinfo_thread.send_count = hb_count;
    ipcfinfo_thread.size = hb_ipcf_size;
    ipcfinfo_thread.instance = hb_instance_id;
    ipcfinfo_thread.channel = {0,};
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo_thread.chan_name, &ipcfinfo_thread.channel, ipcfinfo_thread.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&ipcfinfo_thread.channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&ipcfinfo_thread.channel), 0);
    printf("--------init_ipcf_channel:ipcfinfo_thread.chan_name =%s,channel->id=%d, channel->name=%s-------\r\n", ipcfinfo_thread.chan_name, ipcfinfo_thread.channel.id, ipcfinfo_thread.channel.name);

    pthread_create(&thread_id[0], NULL, (void* (*)(void*))custmer_ipcf_recv_thread, (void*)&ipcfinfo_thread);

    pthread_create(&thread_id[1], NULL, (void* (*)(void*))custmer_ipcf_send_thread, (void*)&ipcfinfo_thread);


    pthread_create(&thread_id[2], NULL, (void* (*)(void*))print_monitor_status, (void*)&ipcfinfo_thread);


    shm_ctrl->cpu_status[hb_instance_id] = CPU_START_TRANSFER ;

	for (uint32_t i = 0; i <= 3; i++)
	{
		pthread_join(thread_id[i], NULL);
        sleep(1);
	}
}
//========================API

TEST_F(IPCFTest, getchan_byjson_apiloop)
{
    ipcf_info_t ipcfinfo_arr[50];
    char chanName[100][50];
    for (uint32_t i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_arr[i]);
        printf("---json = %s\r\n", ipcfinfo_arr[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins0ch%d",i);
        ASSERT_GE(hb_ipcfhal_getchan_byjson(chanName[i], &ipcfinfo_arr[i].channel, ipcfinfo_arr[i].json_file), 0);
    }
    for (uint32_t i = 0; i < 8; i++)
	{
        init_ipcinfo(&ipcfinfo_arr[i]);
        printf("---json = %s\r\n", ipcfinfo_arr[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins1ch%d",i);
        ASSERT_GE(hb_ipcfhal_getchan_byjson(chanName[i], &ipcfinfo_arr[i].channel, ipcfinfo_arr[i].json_file), 0);
    }
    for (uint32_t i = 0; i < 2; i++)
	{
        init_ipcinfo(&ipcfinfo_arr[i]);
        printf("---json = %s\r\n", ipcfinfo_arr[i].json_file);
        sprintf(chanName[i], "cpu2mcu_ins2ch%d",i);
        ASSERT_GE(hb_ipcfhal_getchan_byjson(chanName[i], &ipcfinfo_arr[i].channel, ipcfinfo_arr[i].json_file), 0);
    }
}
TEST_F(IPCFTest, init_config_deinit_apiloop)
{
    ipcf_info_t ipcfinfo_test;
    init_ipcinfo(&ipcfinfo_test);
    printf("---json = %s\r\n", ipcfinfo_test.json_file);
    ASSERT_GE(hb_ipcfhal_getchan_byjson("cpu2mcu_ins0ch0", &ipcfinfo_test.channel, ipcfinfo_test.json_file), 0);

    for(int i = 0; i < 1000; i++){
        ASSERT_EQ(hb_ipcfhal_init(&ipcfinfo_test.channel), 0);
        ASSERT_GE(hb_ipcfhal_config(&ipcfinfo_test.channel), 0);
        ASSERT_EQ(hb_ipcfhal_deinit(&ipcfinfo_test.channel), 0);
    }
}
TEST_F(IPCFTest, init_config_recv_deinit_apiloop)
{
    ipcf_info_t ipcfinfo_test;
    init_ipcinfo(&ipcfinfo_test);
    printf("---json = %s\r\n", ipcfinfo_test.json_file);
    ASSERT_GE(hb_ipcfhal_getchan_byjson("cpu2mcu_ins0ch0", &ipcfinfo_test.channel, ipcfinfo_test.json_file), 0);

    for(int i = 0; i < 1000; i++){
        ASSERT_EQ(hb_ipcfhal_init(&ipcfinfo_test.channel), 0);
        ASSERT_GE(hb_ipcfhal_config(&ipcfinfo_test.channel), 0);
        ASSERT_LE(hb_ipcfhal_recv(ipcfinfo.recv_buf[0].virt_addr, 8192, 20000000, &ipcfinfo_test.channel), 0);
        ASSERT_EQ(hb_ipcfhal_deinit(&ipcfinfo_test.channel), 0);
    }
}
TEST_F(IPCFTest, init_config_send_deinit_apiloop)
{
    ipcf_info_t ipcfinfo_test;
    init_ipcinfo(&ipcfinfo_test);
    printf("---json = %s\r\n", ipcfinfo_test.json_file);
    ASSERT_GE(hb_ipcfhal_getchan_byjson("cpu2mcu_ins0ch0", &ipcfinfo_test.channel, ipcfinfo_test.json_file), 0);

    for(int i = 0; i < 1000; i++){
        ASSERT_EQ(hb_ipcfhal_init(&ipcfinfo_test.channel), 0);
        ASSERT_GE(hb_ipcfhal_config(&ipcfinfo_test.channel), 0);
        ASSERT_EQ(hb_ipcfhal_send(ipcfinfo.send_buf[0].virt_addr, 10, &ipcfinfo_test.channel), 10);
        ASSERT_EQ(hb_ipcfhal_deinit(&ipcfinfo_test.channel), 0);
    }
}
TEST_F(IPCFTest, test_api_param_strerror) {
	int32_t err_code;
	char *p;

	// error code to string description by valid parameter
	err_code = IPCF_HAL_E_OK;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General OK\n", p);

	err_code = -IPCF_HAL_E_NOK;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("General Not OK\n", p);

	err_code = -IPCF_HAL_E_CONFIG_FAIL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Config fail\n", p);

	err_code = -IPCF_HAL_E_WRONG_CONFIGURATION;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Wrong configuration\n", p);

	err_code = -IPCF_HAL_E_NULL_POINTER;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A null pointer was passed as an argument\n", p);

	err_code = -IPCF_HAL_E_PARAM_INVALID;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("A parameter was invalid\n", p);

	err_code = -IPCF_HAL_E_LENGTH_TOO_SMALL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Length too small\n", p);

	err_code = -IPCF_HAL_E_INIT_FAILED;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Initialization failed\n", p);

	err_code = -IPCF_HAL_E_UNINIT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Called before initialization\n", p);

	err_code = -IPCF_HAL_E_BUFFER_OVERFLOW;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source address or destination address Buffer overflow\n", p);

	err_code = -IPCF_HAL_E_ALLOC_FAIL;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Source alloc fail\n", p);

	err_code = -IPCF_HAL_E_TIMEOUT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Expired the time out\n", p);

	err_code = -IPCF_HAL_E_REINIT;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Re initilize\n", p);

	err_code = -IPCF_HAL_E_BUSY;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Busy\n", p);

	err_code = -IPCF_HAL_E_CHANNEL_INVALID;
	EXPECT_EQ(0, hb_ipcfhal_trans_err(err_code, &p));
	EXPECT_STREQ("Channel is invalid\n", p);

	// error code to string description by NULL error buffer
	err_code = -IPCF_HAL_E_NOK;
	EXPECT_EQ(-IPCF_HAL_E_NOK, hb_ipcfhal_trans_err(err_code, NULL));
}

TEST_F(IPCFTest, test_getVersion_loop) {
	uint32_t major, minor, patch;
    for(int i = 0; i< 1000; i++){
        EXPECT_EQ(0, hb_ipcfhal_get_version(&major, &minor, &patch));
    }
}
