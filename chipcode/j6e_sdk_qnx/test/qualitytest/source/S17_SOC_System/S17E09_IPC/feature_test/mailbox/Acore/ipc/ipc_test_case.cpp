#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include "gtest/gtest.h"
#include "hb_ipc_interface.h"
#include "../common/common_log.h"
#include "../common/ipc_func.h"
#include "ipc_cfg.h"
#include <sys/mman.h>
#include <fcntl.h>

#define TAG "IPCTest"
#define LOCALSEND 1
#define INSTANCE_MAX_NUM 2
#define CPU_MCU_SHM_CTL		(0x23218000)
#define CPU_MCU_SHM_CTL_SIZE 4096
extern FIFOQueue fifoqueue;

class IPCTest :public testing::Test {
protected:
	static void SetUpTestCase() {
		test_info(TAG,"Setup CaseTest test case");
	}

	static void TearDownTestCase() {
		test_info(TAG,"Tear down CaseTest test case");
	}
	virtual void SetUp()
    {
		/*define poll cfg*/
		for (int j = 0; j < 8; j++)
		{
			ipc_shm_cfg_buf_pools[j] = (ipc_pool_info){
				.num_bufs = 5,
				.buf_size = 1024,
			};
		};
		/*define channlel cfg*/
		for (int i = 0; i < 8; i++)
		{
			ipc_shm_cfg_channels[i] = (ipc_channel_info){
				.num_pools = 1,
				.pools = &ipc_shm_cfg_buf_pools[i],
				.recv_callback = data_chan_rx_cb,
				.userdata = NULL,
			};
		};
		custom_cfg = {
			.data_local_addr = 0xCF560000,
			.data_remote_addr = 0xCF510000,
			.data_size = 0x50000,
			.ctrl_local_addr = 0x0c9b0800,
			.ctrl_remote_addr = 0x0c9b0c00,
			.ctrl_size = 0x400,
			.num_chans = 8,
			.chans = ipc_shm_cfg_channels,
		};
		/*define custom_cfg*/
		custom_cfg_instances = {
			.timeout = 1000,
			.trans_flags = 0x5,
			.mbox_chan_idx = 14,
			.custom_cfg = custom_cfg,

		};

		// initQueue(&fifoqueue);
		fifoqueue.front = 0;
    	fifoqueue.rear = -1;
	}
	virtual void TearDown()
    {

	}
public:
   	ipc_pool_info ipc_shm_cfg_buf_pools[8];
	ipc_channel_info ipc_shm_cfg_channels[8];
	ipc_instance_info custom_cfg;
	ipc_instance_cfg custom_cfg_instances;
	hb_mem_common_buf_t ipc_send_buf[2];
	struct ipc_thread_arg_s
	{
		int32_t instance;
		int32_t chan_id;
		const char* data_buf;
		uint64_t size;
		const ipc_instance_cfg *cfg;

	};
	enum os_ops_e
	{
		SHM_INIT_VALUE = 0x0,
		OS_CLOSE = 0x1,
	};
	int32_t instance;
	char data[32];
	uint8_t *send_buf;
	uint64_t send_size;

};
TEST_F(IPCTest, tmp_test)
{
	uint8_t *send_buf = nullptr;
	EXPECT_EQ(hb_ipc_open_instance(14, &usercfg[14]), 0);
	EXPECT_EQ(hb_ipc_open_instance(15, &usercfg[15]), 0);
	sleep(1);
	EXPECT_EQ(0, hb_ipc_is_remote_ready(14));
	EXPECT_EQ(0, hb_ipc_is_remote_ready(15));
	EXPECT_EQ(0, hb_ipc_acquire_buf(14, 0, 100, &send_buf));
	EXPECT_EQ(0, hb_ipc_send(14, 0, send_buf, 100));
	usleep(500);
	EXPECT_EQ(hb_ipc_close_instance(14), 0);
	EXPECT_EQ(hb_ipc_close_instance(15), 0);
}

TEST_F(IPCTest, default_cfg_recv)
{
	/*default recv instance=1, send instance=0*/
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	EXPECT_EQ(recv_processData(&fifoqueue, hb_instance),0);
}

TEST_F(IPCTest, open_close_one_instance_test)
{
    EXPECT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}

TEST_F(IPCTest, open_close_max_instance_test)
{
	// for(int i = 7; i < INSTANCE_MAX_NUM; i++){
	// 	EXPECT_EQ(hb_ipc_open_instance(i,  &usercfg[hb_instance]), 0);

	// }
	// for (int i = 14; i < INSTANCE_MAX_NUM; i++)
	// {
	// 	EXPECT_EQ(hb_ipc_close_instance(i), 0);
	// }
	EXPECT_EQ(hb_ipc_open_instance(8, &usercfg[8]), 0);
	// EXPECT_EQ(hb_ipc_open_instance(22, &usercfg[22]), 0);
	// EXPECT_EQ(hb_ipc_open_instance(23, &usercfg[23]), 0);
	EXPECT_EQ(hb_ipc_open_instance(27, &usercfg[27]), 0);
	EXPECT_EQ(hb_ipc_open_instance(28, &usercfg[28]), 0);
	EXPECT_EQ(hb_ipc_close_instance(8), 0);
	// EXPECT_EQ(hb_ipc_close_instance(22), 0);
	// EXPECT_EQ(hb_ipc_close_instance(23), 0);
	EXPECT_EQ(hb_ipc_close_instance(27), 0);
	EXPECT_EQ(hb_ipc_close_instance(28), 0);

}
TEST_F(IPCTest, one_instance_send_test)
{
	/*local send use interrupt, remote recv use interrupt*/
	uint64_t size = 100;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	require_send(hb_instance, hb_chanId, size, 1);
	sleep(1);
	send_end(hb_instance, hb_chanId);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);

}

TEST_F(IPCTest, two_thread_recv_test)
{
	/* recv and send chan_id is must different*/
	pthread_t thread_id[2];
	/*2 thread to recv*/
	/*Make data_local_addr on the receiving end equal to data_remote_addr on the sending end*/
	ipc_instance_cfg recv_cfg_arry[2];
	custom_cfg_instances.mbox_chan_idx = 14;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;
	memcpy(&recv_cfg_arry[0],&custom_cfg_instances,sizeof(ipc_instance_cfg));
	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;
	memcpy(&recv_cfg_arry[1],&custom_cfg_instances,sizeof(ipc_instance_cfg));
	struct ipc_thread_arg_s recv_thread_arg = {};
	for(int i = 0; i < 2; i++){
		recv_thread_arg.instance = i;
		recv_thread_arg.cfg = &recv_cfg_arry[i];
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))open_recv_thread, (void*)&recv_thread_arg);

	}

		for (int i = 0; i < 2; i++)
		{
			pthread_join(thread_id[i], NULL);
		}

}
TEST_F(IPCTest, two_thread_send_test){

	/*2 thread to send*/
	pthread_t thread_id[2];
	ipc_instance_cfg send_cfg_arry[2];
	custom_cfg_instances.mbox_chan_idx = 15;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;
	memcpy(&send_cfg_arry[0],&custom_cfg_instances,sizeof(ipc_instance_cfg));
	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;
	memcpy(&send_cfg_arry[1],&custom_cfg_instances,sizeof(ipc_instance_cfg));
	/*open instance 0 and instance 1 to send*/
	int thread_num = 2;
	struct ipc_thread_arg_s send_thread_arg = {};
	for(int i = 0; i < thread_num; i++){
		send_thread_arg.cfg = &send_cfg_arry[i];
		send_thread_arg.instance = i;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))require_send_thread, (void*)&send_thread_arg);
	}

	for (int i = 0; i < 2; i++)
	{
		pthread_join(thread_id[i], NULL);
	}

}
TEST_F(IPCTest, send_buf_null_test)
{
	/*send data is null*/
	uint32_t i = 0, ret = 0;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance,  &usercfg[hb_instance]), 0);
	while (i < 1000)
	{

		ret = hb_ipc_is_remote_ready(hb_instance);
		if(ret == 0){
			test_debug(TAG, "remote is ready");
			break;
		}
		sleep(1);
	}
	EXPECT_EQ(hb_ipc_send(hb_instance, 0, NULL, 10), 0);//返回值需要确定
    EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, send_big_data_test)
{
	/*big data send */
	uint64_t size = 4096;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	ASSERT_EQ(require_send(hb_instance, 0, size, 1), 0);
	sleep(1);
	send_end(hb_instance, 0);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, send_bigdata_samlldata_test)
{
	/*big data and small data send */
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	for(int i = 0; i < 100; i++){
		ASSERT_EQ(require_send(hb_instance, 0, 0, 8), 0);
		sleep(1);
	}
	ASSERT_EQ(require_send(hb_instance, 0, 0, 8), 0);
	sleep(1);
	send_end(hb_instance, 0);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}

TEST_F(IPCTest, bigdata_loop_send_test)
{
	/*big data loop send */
	uint64_t size = 4096;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	ASSERT_EQ(require_send(hb_instance, 0, size, 8),0);
	sleep(3);
	send_end(hb_instance, 0);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}


TEST_F(IPCTest, onechandalay_otherchantimeout_test_case28)
{
	/*open one instance, 2 thread send by different channel , recv callback delay */
	uint32_t i = 0, ret = 0;
	pthread_t thread_id[2];
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	while (i < 1000)
	{
		sleep(1);
		ret = hb_ipc_is_remote_ready(instance);
		if(ret == 0){
			test_debug(TAG, "remote is ready");
			break;
		}
		i++;
	}
	ipc_thread_arg_s send_thread_arg;
	send_thread_arg.instance = instance;
	send_thread_arg.size = 1024;
	for (int i = 0; i < 2; i++)
	{
		send_thread_arg.chan_id = i;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))require_send_thread, (void*)&send_thread_arg);
	}
}
TEST_F(IPCTest, mcuClose_before_acoreSend_case29)
{
	uint32_t instance = 0, size = 1024, ret = 0;
	int32_t mem_fd = 0;
	uint8_t *send_buf;
	void *mapped_addr;
	mem_fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (mem_fd == -1) {
        test_err(TAG, "无法打开/dev/mem设备文件");

    }

    // 将共享内存物理地址0x23218000映射到用户态地址空间
    mapped_addr = mmap(NULL, CPU_MCU_SHM_CTL_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, mem_fd, CPU_MCU_SHM_CTL);
    if (mapped_addr == MAP_FAILED) {
        test_err(TAG, "内存映射失败");

    }
	int *data = (int *)mapped_addr;
	struct ipc_instance_cfg *cfg = &custom_cfg_instances;
	cfg->mbox_chan_idx = hb_mbox_id;
	EXPECT_EQ(hb_ipc_open_instance(instance, cfg), 0);
	int i = 0;
	while (i<100)
	{
		sleep(1);
		ret = hb_ipc_is_remote_ready(instance);
		if(ret == 0){
			test_debug(TAG, "remote is ready");
			break;
		}
		i++;
	}
	//通知MCU close
	*data = OS_CLOSE;
	sleep(1);
	ret = hb_ipc_acquire_buf(instance, 0, size, &send_buf);
	if(ret != 0){
		test_err(TAG, "require_buf failed\n");
	}else{
		memset(send_buf, 1, size);
	}
	EXPECT_EQ(hb_ipc_send(instance, 0, send_buf, size), 0);
	EXPECT_EQ(hb_ipc_close_instance(instance), 0);
	munmap(mapped_addr, CPU_MCU_SHM_CTL_SIZE);
    close(mem_fd);
	*data = SHM_INIT_VALUE;
}

#if 0
TEST_F(IPCTest, case48_recv)
{

	pthread_t thread_id[2];
	/*2 thread to recv*/
	/*Make data_local_addr on the receiving end equal to data_remote_addr on the sending end*/
	ipc_instance_cfg **recv_cfg_arry[2] = {};
	custom_cfg_instances.mbox_chan_idx = 0;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;
	custom_cfg_instances.timeout = 0;
	*recv_cfg_arry[0] = &custom_cfg_instances;
	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;
	custom_cfg_instances.timeout = 0;
	*recv_cfg_arry[1] = &custom_cfg_instances;
	struct ipc_thread_arg_s recv_thread_arg = {};
	for(int i = 2; i < 4; i++){
		recv_thread_arg.instance = i;
		struct ipc_instance_cfg *cfg = *recv_cfg_arry[i];
		pthread_create(&thread_id[i], NULL, open_recv_thread, (void*)&recv_thread_arg);

	}
}
TEST_F(IPCTest, case48_send)
{
	/*2 thread to send*/
	pthread_t thread_id[2];
	ipc_instance_cfg **send_cfg_arry[2] = {};
	custom_cfg_instances.mbox_chan_idx = 0;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;
	custom_cfg_instances.timeout = 0;
	*send_cfg_arry[0] = &custom_cfg_instances;
	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;
	custom_cfg_instances.timeout = 0;
	*send_cfg_arry[1] = &custom_cfg_instances;
	/*open instance 0 and instance 1 to send*/
	int thread_num = 2;
	struct ipc_thread_arg_s send_thread_arg = {};
	for(int i = 0; i < thread_num; i++){
		send_thread_arg.cfg = *send_cfg_arry[i];
		send_thread_arg.instance = i;
		pthread_create(&thread_id[i], NULL, require_send_thread, (void*)&send_thread_arg);
	}

	for (int i = 0; i < 4; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
TEST_F(IPCTest, case49_recv)
{
    /* recv and send chan_id is must different*/
	pthread_t thread_id[2];
	/*2 thread to recv*/
	/*Make data_local_addr on the receiving end equal to data_remote_addr on the sending end*/
	ipc_instance_cfg **recv_cfg_arry[2] = {};
	custom_cfg_instances.mbox_chan_idx = 0;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;

	*recv_cfg_arry[0] = &custom_cfg_instances;
	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;

	*recv_cfg_arry[1] = &custom_cfg_instances;
	struct ipc_thread_arg_s recv_thread_arg = {};
	for(int i = 2; i < 4; i++){
		recv_thread_arg.instance = i;
		struct ipc_instance_cfg *cfg = *recv_cfg_arry[i];
		pthread_create(&thread_id[i], NULL, open_recv_thread, (void*)&recv_thread_arg);

	}
}
TEST_F(IPCTest, case49_send)
{
	/*2 thread to send*/
	pthread_t thread_id[2];
	ipc_instance_cfg **send_cfg_arry[2] = {};
	custom_cfg_instances.mbox_chan_idx = 0;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;
	custom_cfg_instances.timeout = 1;
	*send_cfg_arry[0] = &custom_cfg_instances;
	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;
	custom_cfg_instances.timeout = 1;
	*send_cfg_arry[1] = &custom_cfg_instances;
	/*open instance 0 and instance 1 to send*/
	int thread_num = 2;
	struct ipc_thread_arg_s send_thread_arg = {};
	for(int i = 0; i < thread_num; i++){
		send_thread_arg.cfg = *send_cfg_arry[i];
		send_thread_arg.instance = i;
		pthread_create(&thread_id[i], NULL, require_send_thread, (void*)&send_thread_arg);
	}

	for (int i = 0; i < 4; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}
#endif
TEST_F(IPCTest, multiprocess_test)
{
	/*多进程并行进行传输*/
	int32_t  chan_id = 0;
	uint64_t size = 512;
    custom_cfg_instances.timeout = hb_cfg_timeout;
	custom_cfg_instances.trans_flags = hb_trans_flags;
	custom_cfg_instances.mbox_chan_idx = hb_mbox_id;
	custom_cfg_instances.custom_cfg.data_local_addr = hb_data_local_addr;
	custom_cfg_instances.custom_cfg.data_remote_addr = hb_data_remote_addr;
	require_send(hb_instance, chan_id, size, 1);

}


TEST_F(IPCTest, case33_recv)
{
	/*随机退出某些线程*/
	/* recv and send chan_id is must different*/
	pthread_t thread_id[2];
	/*2 thread to recv*/
	/*Make data_local_addr on the receiving end equal to data_remote_addr on the sending end*/
	ipc_instance_cfg recv_cfg_arry[2];
	custom_cfg_instances.mbox_chan_idx = 0;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;
	memcpy(&recv_cfg_arry[0],&custom_cfg_instances,sizeof(ipc_instance_cfg));

	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;
	memcpy(&recv_cfg_arry[1],&custom_cfg_instances,sizeof(ipc_instance_cfg));

	struct ipc_thread_arg_s recv_thread_arg = {};
	for(int i = 2; i < 4; i++){
		recv_thread_arg.instance = i;
		recv_thread_arg.cfg = &recv_cfg_arry[i];
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))open_recv_thread, (void*)&recv_thread_arg);

	}
}
TEST_F(IPCTest, case33_send)
{
	/*2 thread to send*/
	pthread_t thread_id[2];
	ipc_instance_cfg send_cfg_arry[2];
	custom_cfg_instances.mbox_chan_idx = 0;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23210000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x23214000;
	custom_cfg_instances.custom_cfg.data_size = 0x4000;
	memcpy(&send_cfg_arry[0],&custom_cfg_instances,sizeof(ipc_instance_cfg));

	custom_cfg_instances.mbox_chan_idx = 1;
	custom_cfg_instances.custom_cfg.data_local_addr = 0x23219000;
	custom_cfg_instances.custom_cfg.data_remote_addr = 0x2321a000;
	custom_cfg_instances.custom_cfg.data_size = 0x1000;
	memcpy(&send_cfg_arry[1],&custom_cfg_instances,sizeof(ipc_instance_cfg));

	/*open instance 0 and instance 1 to send*/
	int thread_num = 2;
	struct ipc_thread_arg_s send_thread_arg = {};
	for(int i = 0; i < thread_num; i++){
		send_thread_arg.cfg = &send_cfg_arry[i];
		send_thread_arg.instance = i;
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))require_send_thread, (void*)&send_thread_arg);
	}

	for (int i = 0; i < 4; i++)
	{
		pthread_join(thread_id[i], NULL);
	}
}

TEST_F(IPCTest, case56)
{
	/*异常断开,需要测试Acore异常断开 Acore&Rcore Acore&VDSP; VDSP异常断开 Acore&VDSP;且ipc和ipcf都需要覆盖*/
}

TEST_F(IPCTest, timeout_0_localAndRemote_irq)
{
	/*CPU&MCU，CPU&VDSP 定制模式，使用mailboc_chan,同步模式，休眠唤醒的ack方式，本地和对端都使用中断
	（timeout=0,使用驱动默认timeout值，

	收到ack, ack中断唤醒睡眠线程

	对端通过中断接收数据） */

	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 0;
	instance_cfg.trans_flags = 0x5;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id, size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, timeout_0_localIrq_RemoteNoirq)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，休眠唤醒的ack方式，本地使用中断，对端禁用中断
	（timeout=0,使用驱动默认timeout值，

	收到ack, ack中断唤醒睡眠线程

	对端禁用中断，使用poll接收数据） */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 0;
	instance_cfg.trans_flags = 0x5;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, remoteNoACK)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，休眠唤醒的ack方式，本地使用中断，未收到ack(可以通过callbacke 里面设置延时),返回timeout错误
	（timeout=0,使用驱动默认timeout值） */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 0;
	instance_cfg.trans_flags = 0x5;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, timeout1500_localAndRemote_Irq)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，休眠唤醒的ack方式，timeout>0，本地和对端都使用中断
	（timeout>0，标志位被置位，唤醒睡眠线程， 返回发送完成，对端通过中断接收数据） */
    ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 1500;
	instance_cfg.trans_flags = 0x5;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, timeout1000_localIrq_RemoteNoIrq)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，休眠唤醒的ack方式，timeout>0，本地使用中断，对端禁用中断
	（timeout>0，标志位被置位，唤醒睡眠线程， 返回发送完成，对端禁用中断，使用poll接收数据） */
    ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 1000;
	instance_cfg.trans_flags = 0x5;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}

TEST_F(IPCTest, timeout0_spinwait_remoteIrq)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，自旋等待，屏蔽ack中断，轮询mbox寄存器标志位

	timeout = 0

	使用驱动默认timeout值

	标志位被置位，返回发送完成

	对端通过中断接收数据 */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 0;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, timeout0_spinwait_remoteNoIrq)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，自旋等待，屏蔽ack中断，轮询mbox寄存器标志位

	timeout = 0

	使用驱动默认timeout值

	标志位被置位，返回发送完成

	对端禁用中断，使用poll接收数据 */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 0;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}

TEST_F(IPCTest, timeout1000_spinwait_remoteIrq)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，自旋等待，屏蔽ack中断，轮询mbox寄存器标志位
	timeout > 0

	使用timeout值

	标志位被置位，返回发送完成

	对端通过中断接收数据 */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 1000;
	instance_cfg.trans_flags = 0x1;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, timeout1000_spinwait_remoteNoIrq)
{
	/*CPU&MCU，定制模式，使用mailboc_chan,同步模式，自旋等待，屏蔽ack中断，轮询mbox寄存器标志位
	timeout > 0

	使用timeout值

	标志位被置位，返回发送完成

	对端禁用中断，使用poll接收数据 */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 1000;
	instance_cfg.trans_flags = 0x1;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}

TEST_F(IPCTest, timeout1000_async_localAndRemoteNoIrq)
{
	/*CPU&MCU，定制模式，不使用mailbox_chan

	只支持异步模式

	本地和对端使用poll接收数据 */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 1000;
	instance_cfg.trans_flags = 0x20;
	instance_cfg.mbox_chan_idx = -1;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}

TEST_F(IPCTest, timeout1000_async_localNoIrq)
{
	/*CPU&MCU，定制模式，不使用mailbox_chan

	只支持异步模式

	本地不使用中断，对端使用中断 */
	ipc_instance_cfg instance_cfg;
	memcpy((void *)&instance_cfg, &usercfg[hb_instance], sizeof(struct ipc_instance_cfg));
	int32_t chan_id = 0;
	uint64_t size = 1024;
	instance_cfg.timeout = 1000;
	instance_cfg.trans_flags = 0x21;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &instance_cfg), 0);
	require_send(hb_instance, chan_id,size, 1);
	sleep(1);
	send_end(hb_instance, chan_id);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, send_by8chan)
{
	pthread_t thread_id[8];
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);
	printf("open instance[%d] sucess!!!\r\n", hb_instance);
	ipc_thread_arg_s send_thread_arg;
	send_thread_arg.instance = hb_instance;

	for (int i = 0; i < 8; i++)
	{
		send_thread_arg.chan_id = i;
		send_thread_arg.size = rand()%1024+4;
		// printf("creat pthread[%d] before ================\r\n", i);
		pthread_create(&thread_id[i], NULL, (void* (*)(void*))require_send_thread, (void*)&send_thread_arg);
		// printf("creat pthread[%d] after ================\r\n", i);
	}
	for (int i = 0; i < 8; i++)
	{
		pthread_join(thread_id[i], NULL);
		sleep(1);
	}
	sleep(3);
	send_end(hb_instance, 0);
	sleep(1);
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);

}
TEST_F(IPCTest, performance)
{
	int32_t instance = 0, chan_id = 0;
	uint64_t size = 1000;
    custom_cfg_instances.timeout = 1000;
	custom_cfg_instances.trans_flags = 0x5; // sync, wait ack by while(1), local no interrupt
	custom_cfg_instances.mbox_chan_idx = 22;
	open_require_send_performance(instance, chan_id, &custom_cfg_instances, size);
}
TEST_F(IPCTest, only_close)
{
	EXPECT_EQ(hb_ipc_close_instance(hb_instance), 0);
}
TEST_F(IPCTest, only_open)
{
	/*local send use interrupt, remote recv use interrupt*/
	uint64_t size = 100;
	ASSERT_EQ(hb_ipc_open_instance(hb_instance, &usercfg[hb_instance]), 0);

}
TEST_F(IPCTest, only_send)
{
	/*local send use interrupt, remote recv use interrupt*/
	uint64_t size = 100;
	require_send(hb_instance, hb_chanId, size, 1);
	sleep(1);
	send_end(hb_instance, hb_chanId);
}
