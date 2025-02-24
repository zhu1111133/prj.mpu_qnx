#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/time.h>
#include <time.h>
#include "gtest/gtest.h"
//#include "hb_ipc_interface.h"
#include "hb_ipcfhal_interface.h"
#include "common_log.h"
#include "ipc_func.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <hbmem.h>
#include "ipcf_hal_errno.h"
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>


#define TEST_SCHED_PRIORITY	(50)
#define IPCF_TAG "IPCFTest"
#define IPC_TAG "IPCTest"
#define TOTAL_BUF_SIZE 5120

#define time 300
int send_end_count = 0;
extern ipcf_info_t ipcfinfo;
uint32_t hb_sendDelay=0;
uint32_t hb_chan_count=8;
uint8_t hb_performance=0;

callback_info_t callback_info;
uint8_t stop_flag = 0;
uint32_t RecvCnt[3][8] = {{0}};
uint32_t CrcErrorCnt[3][8] = {{0}};
uint32_t RecvErrorCnt[3][8] = {{0}};
uint32_t RecvTotalCnt[3][8] = {{0}};
uint32_t SendTotalCnt[3][8] = {{0}};
uint32_t SendTimeoutCnt[3][8] = {{0}};
uint32_t SendErrorCnt[3][8] = {{0}};
uint32_t RecvEndCount = 0;
extern hb_mem_common_buf_t ipc_send_buf;
//Shm_Addrs_t shm_addrs;

Shm_Ctrl_t *shm_ctrl = NULL;

// struct ipc_thread_arg_s
// {
// 		int32_t instance;
// 		int32_t chan_id;
// 		const char* data_buf;
// 		uint64_t size;
// 		const ipc_instance_cfg *cfg;

// };
// 定义FIFO队列结构
// typedef struct {
//     callback_info_t data[MAX_QUEUE_SIZE];
//     int front, rear;
// } FIFOQueue;
//声明队列
FIFOQueue fifoqueue;

// 初始化FIFO队列
void initQueue(FIFOQueue* queue) {
    queue->front = 0;
    queue->rear = -1;
}

// 判断队列是否为空
bool isQueueEmpty(FIFOQueue* queue) {
    return (queue->rear < queue->front);
}

// 判断队列是否已满
bool isQueueFull(FIFOQueue* queue) {
    return (queue->rear - queue->front + 1 >= MAX_QUEUE_SIZE);
}

// 入队操作
void enqueue(FIFOQueue* queue, callback_info_t item) {
    if (!isQueueFull(queue)) {
        queue->data[++queue->rear] = item;
    }
}

// 出队操作
callback_info_t dequeue(FIFOQueue* queue) {
    if (!isQueueEmpty(queue)) {
        return queue->data[queue->front++];
    }
    callback_info_t emptyData;
    emptyData.instance = -1;
    emptyData.chan_id = -1;
    emptyData.ptr = NULL;
    emptyData.size = 0;
    return emptyData; // 队列为空时返回空的callback_info_t
}

static const uint32_t crcTable[256] = {
    0x00000000, 0x04C11DB7, 0x09823B6E, 0x0D4326D9, 0x130476DC, 0x17C56B6B, 0x1A864DB2, 0x1E475005,
    0x2608EDB8, 0x22C9F00F, 0x2F8AD6D6, 0x2B4BCB61, 0x350C9B64, 0x31CD86D3, 0x3C8EA00A, 0x384FBDBD,
    0x4C11DB70, 0x48D0C6C7, 0x4593E01E, 0x4152FDA9, 0x5F15ADAC, 0x5BD4B01B, 0x569796C2, 0x52568B75,
    0x6A1936C8, 0x6ED82B7F, 0x639B0DA6, 0x675A1011, 0x791D4014, 0x7DDC5DA3, 0x709F7B7A, 0x745E66CD,
    0x9823B6E0, 0x9CE2AB57, 0x91A18D8E, 0x95609039, 0x8B27C03C, 0x8FE6DD8B, 0x82A5FB52, 0x8664E6E5,
    0xBE2B5B58, 0xBAEA46EF, 0xB7A96036, 0xB3687D81, 0xAD2F2D84, 0xA9EE3033, 0xA4AD16EA, 0xA06C0B5D,
    0xD4326D90, 0xD0F37027, 0xDDB056FE, 0xD9714B49, 0xC7361B4C, 0xC3F706FB, 0xCEB42022, 0xCA753D95,
    0xF23A8028, 0xF6FB9D9F, 0xFBB8BB46, 0xFF79A6F1, 0xE13EF6F4, 0xE5FFEB43, 0xE8BCCD9A, 0xEC7DD02D,
    0x34867077, 0x30476DC0, 0x3D044B19, 0x39C556AE, 0x278206AB, 0x23431B1C, 0x2E003DC5, 0x2AC12072,
    0x128E9DCF, 0x164F8078, 0x1B0CA6A1, 0x1FCDBB16, 0x018AEB13, 0x054BF6A4, 0x0808D07D, 0x0CC9CDCA,
    0x7897AB07, 0x7C56B6B0, 0x71159069, 0x75D48DDE, 0x6B93DDDB, 0x6F52C06C, 0x6211E6B5, 0x66D0FB02,
    0x5E9F46BF, 0x5A5E5B08, 0x571D7DD1, 0x53DC6066, 0x4D9B3063, 0x495A2DD4, 0x44190B0D, 0x40D816BA,
    0xACA5C697, 0xA864DB20, 0xA527FDF9, 0xA1E6E04E, 0xBFA1B04B, 0xBB60ADFC, 0xB6238B25, 0xB2E29692,
    0x8AAD2B2F, 0x8E6C3698, 0x832F1041, 0x87EE0DF6, 0x99A95DF3, 0x9D684044, 0x902B669D, 0x94EA7B2A,
    0xE0B41DE7, 0xE4750050, 0xE9362689, 0xEDF73B3E, 0xF3B06B3B, 0xF771768C, 0xFA325055, 0xFEF34DE2,
    0xC6BCF05F, 0xC27DEDE8, 0xCF3ECB31, 0xCBFFD686, 0xD5B88683, 0xD1799B34, 0xDC3ABDED, 0xD8FBA05A,
    0x690CE0EE, 0x6DCDFD59, 0x608EDB80, 0x644FC637, 0x7A089632, 0x7EC98B85, 0x738AAD5C, 0x774BB0EB,
    0x4F040D56, 0x4BC510E1, 0x46863638, 0x42472B8F, 0x5C007B8A, 0x58C1663D, 0x558240E4, 0x51435D53,
    0x251D3B9E, 0x21DC2629, 0x2C9F00F0, 0x285E1D47, 0x36194D42, 0x32D850F5, 0x3F9B762C, 0x3B5A6B9B,
    0x0315D626, 0x07D4CB91, 0x0A97ED48, 0x0E56F0FF, 0x1011A0FA, 0x14D0BD4D, 0x19939B94, 0x1D528623,
    0xF12F560E, 0xF5EE4BB9, 0xF8AD6D60, 0xFC6C70D7, 0xE22B20D2, 0xE6EA3D65, 0xEBA91BBC, 0xEF68060B,
    0xD727DDD6, 0xD3E6A601, 0xDEA580D8, 0xDA649D6F, 0xC423CD6A, 0xC0E2D0DD, 0xCDA1F604, 0xC960EBB3,
    0xBD3E8D7E, 0xB9FF90C9, 0xB4BCB610, 0xB07DABA7, 0xAE3AFBA2, 0xAAFBE615, 0xA7B8C0CC, 0xA379DD7B,
    0x9B3660C6, 0x9FF77D71, 0x92B45BA8, 0x9675461F, 0x8832161A, 0x8CF30BAD, 0x81B02D74, 0x857130C3,
    0x5D8A9099, 0x594B8D2E, 0x5408ABF7, 0x50C9B640, 0x4E8EE645, 0x4A4FFBF2, 0x470CDD2B, 0x43CDC09C,
    0x7B827D21, 0x7F436096, 0x7200464F, 0x76C15BF8, 0x68860BFD, 0x6C47164A, 0x61043093, 0x65C52D24,
    0x119B4BE9, 0x155A565E, 0x18197087, 0x1CD86D30, 0x029F3D35, 0x065E2082, 0x0B1D065B, 0x0FDC1BEC,
    0x3793A651, 0x3352BBE6, 0x3E119D3F, 0x3AD08088, 0x2497D08D, 0x2056CD3A, 0x2D15EBE3, 0x29D4F654,
    0xC5A92679, 0xC1683BCE, 0xCC2B1D17, 0xC8EA00A0, 0xD6AD50A5, 0xD26C4D12, 0xDF2F6BCB, 0xDBEE767C,
    0xE3A1CBC1, 0xE760D676, 0xEA23F0AF, 0xEEE2ED18, 0xF0A5BD1D, 0xF464A0AA, 0xF9278673, 0xFDE69BC4,
    0x89B8FD09, 0x8D79E0BE, 0x803AC667, 0x84FBDBD0, 0x9ABC8BD5, 0x9E7D9662, 0x933EB0BB, 0x97FFAD0C,
    0xAFB010B1, 0xAB710D06, 0xA6322BDF, 0xA2F33668, 0xBCB4666D, 0xB8757BDA, 0xB5365D03, 0xB1F740B4
};
long getcurrentTime(){

	struct timeval tv;
	gettimeofday(&tv, NULL);
	// time_t sec = tv.tv_sec;
	// suseconds_t usec = tv.tv_usec;
	long micorseconds = tv.tv_sec * 1000000 + tv.tv_usec;
	printf("micorseconds=%ld\r\n", micorseconds);
	long nanoseconds = tv.tv_sec * 1000000000 + tv.tv_usec * 1000;
	printf("nanoseconds=%ld\r\n", nanoseconds);
	return nanoseconds;

}
#define CLOCKFD 3
#define FD_TO_CLOCKID(fd)   ((clockid_t) ((((unsigned int) ~fd) << 3) | CLOCKFD))
#define CLOCKID_TO_FD(clk)  ((unsigned int) ~((clk) >> 3))

timespec phc_open(const char *phc)
{
    clockid_t clkid;
    struct timespec ts;
    struct timex tx;
    int fd;

    memset(&tx, 0, sizeof(tx));
    // struct timespec rtc_snapshot;

    fd = open(phc, O_RDWR);
    if (fd < 0)
        printf("open rtc dev failed\r\n");

    clkid = FD_TO_CLOCKID(fd);

    if (clock_gettime(clkid, &ts)) {
        close(fd);
        printf("get rtc time failed\r\n");
    }
    // printf("time = %ld:%ld\n", ts.tv_sec, ts.tv_nsec);

    // read(fd, &rtc_snapshot, sizeof(rtc_snapshot));
    // printf("snapshot = %ld:%ld\n", rtc_snapshot.tv_sec, rtc_snapshot.tv_nsec);
	close(fd);
    return ts;
}
clockid_t only_phc_open(const char *phc)
{
    clockid_t clkid;
    struct timex tx;
    int fd;

    memset(&tx, 0, sizeof(tx));
    // struct timespec rtc_snapshot;

    fd = open(phc, O_RDWR);
    if (fd < 0)
        printf("open rtc dev failed\r\n");

    clkid = FD_TO_CLOCKID(fd);
    return clkid;
}

void writeCurTimeToBuf(uint8_t *buf, timespec tv){

	*(unsigned int *)(&buf[4]) = tv.tv_sec;
	*(unsigned int *)(&buf[8]) = tv.tv_nsec;
	// printf("acore time = %ld:%ld\r\n", tv.tv_sec, tv.tv_nsec);
}
timespec readCurTimeFromBuf(uint8_t *buf){
	timespec tv;
	tv.tv_sec = *(unsigned int *)(&buf[4]);
	tv.tv_nsec = *(unsigned int *)(&buf[8]);
	// printf(" time = %ld:%ld\r\n", tv.tv_sec, tv.tv_nsec);
	return tv;
}
int32_t get_performance_time(timespec tv1, timespec tv2){
	uint32_t per_time = ((tv1.tv_sec - tv2.tv_sec)*1000000000 + (tv1.tv_nsec - tv2.tv_nsec));
	if( per_time > 200*1000 ){
		printf("ipc performance test error !!!  acore_time= %ld:%ld, mcu_time = %ld:%ld, per_time = %d\r\n", tv1.tv_sec, tv1.tv_nsec, tv2.tv_sec, tv2.tv_nsec, per_time);
		return -1;
	}
	return 0;
}
uint32_t crc32(uint8_t *data, size_t length) {

    uint32_t crc = 0xFFFFFFFF;
    uint8_t *bytes = data;

    for (uint32_t i = 0; i < length; i++) {
        crc = (crc << 8) ^ crcTable[((crc >> 24) ^ bytes[i]) & 0xFF];
    }

    return crc;
}
int32_t check_recv_crc(uint8_t *buf, size_t size){
	if ((buf == NULL) || (size - 4) <=0)
	{
		printf("null buffer or err size=%ld\r\n", size);
		return -1;
	}
	printf("================size = %ld \r\n", size);
	uint32_t crc_result = crc32(buf, size-4);
	uint32_t *ptr = nullptr;
	ptr = (uint32_t *)(&buf[size-4]);
	if(crc_result != *ptr){
		test_err(IPC_TAG, " crc check error acore_crc_result=%d, mcu_crc_result=%d\n",crc_result, *ptr);
		return -1;
	}else{
		return 0;
	}

}
void set_send_crc(uint8_t *buf, size_t size)
{
	printf("=========size = %ld\r\n", size);
	if (buf == NULL || (size - 4) <=0)
	{
		printf("null buffer or err size=%ld\r\n", size);
		return;
	}
// long micorseconds = getcurrentTime();
	timespec tv = phc_open("/dev/hrtc0");
	writeCurTimeToBuf(buf, tv);
	readCurTimeFromBuf(buf);
	uint32_t crc_result = crc32(buf, size-4);
	uint32_t *ptr = nullptr;
	ptr = (uint32_t *)(&buf[size-4]);
	*ptr = crc_result;
	printf("acore_crc_result = %d\r\n",*ptr);
}

void send_rollingCounter_CRC(uint8_t *buf, size_t size, uint32_t rollingCnt)
{
	uint32_t *buff = (uint32_t *)buf;
	uint32_t *buff_rollcnt = (uint32_t *)&buf[size -4];
	buff[0]=rollingCnt;
	buff_rollcnt[0]=rollingCnt;
	// printf("buf[0]=%d, buff_rollcnt[0]=%d\r\n", buff[0], buff_rollcnt[0]);
	// long micorseconds = getcurrentTime();
	timespec tv = phc_open("/dev/hrtc0");
	writeCurTimeToBuf(buf, tv);
	return;

}
int32_t check_recv_rollingCounter_CRC(uint8_t *buff, size_t size, uint32_t rollingCnt)
{
	//printf("buf[0]=%d, buf[size-1]=%d, rollingCnt=%d\r\n", buf[0], buf[size-1], rollingCnt);

	uint32_t *buf = (uint32_t *)buff;
	uint32_t *buff_rollcnt = (uint32_t *)&buff[size -4];
	if (buf[0] != rollingCnt || buff_rollcnt[0] != rollingCnt)
	{

		printf("check crc error, *buf[0]=%d, buff_rollcnt[0]=%d, rollingCnt=%d\r\n", buf[0], buff_rollcnt[0],rollingCnt);
		return -1;
	}else{
		return 0;
	}
}

#if 0
// 数据处理函数，包括CRC校验
int32_t recv_processData(FIFOQueue* queue, int32_t instance)
{
    uint32_t i = 0;
	int32_t ret = 0;
    uint32_t rcvcnt = 0;
    char str1[9] = "deadbeef";
    char str2[9] ;
    int8_t rcv_over = 0;
    while(rcv_over == 0 && i < 5000 )
    {
        if(!isQueueEmpty(queue))
        {
            rcvcnt++;
            EXPECT_EQ(check_recv_crc(queue->data[queue->front].ptr,queue->data[queue->front].size),0);
            printf("=========queue->data->instance[%d],queue->data->chan_id[%d],queue->data->size = %ld \r\n",queue->data[queue->front].instance, queue->data[queue->front].chan_id, queue->data[queue->front].size);
            if(queue->data[queue->front].size == 13  )
            {
                memcpy(str2,queue->data[queue->front].ptr,9);
                for(uint8_t j = 0; j < 8; j++)
                {
                    printf("%c" ,str2[j]);
					printf("\n");
                }
                if(strncmp(str1,str2, 8)==0){
                    printf("send deadbeef = recv deadbeef \r\n");
                    rcv_over = 1;
                    EXPECT_EQ(hb_ipc_release_buf(queue->data[queue->front].instance, queue->data[queue->front].chan_id, queue->data[queue->front].ptr),0);
                    return 0;
                }

            }
            EXPECT_EQ(hb_ipc_release_buf(queue->data[queue->front].instance, queue->data[queue->front].chan_id, queue->data[queue->front].ptr),0);
            dequeue(queue);
            printf("=========after dequeue front = %d \r\n", queue->front);
        }
        i++;
		sleep(1);
	}
	if(i >= 5000){
		test_err(IPC_TAG,"recv queue is null\n");
		EXPECT_EQ(hb_ipc_close_instance(instance), 0);
		ret = -1;
		return ret;
	}
	return ret;
}
// 带延时的回调
// int32_t recv_processData(FIFOQueue* queue, int32_t instance)
// {
// 	sleep(20);
// }

void data_chan_rx_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{

		if (buf == NULL) test_err(IPC_TAG, " buf invalid parameter\n");
		if (size <= 0) test_err(IPC_TAG, " size invalid parameter\n");
		callback_info.instance=instance;
		callback_info.chan_id=chan_id;
		callback_info.ptr=buf;
		callback_info.size=size;
		test_info(IPC_TAG, "ptr=%p",(void*)(callback_info.ptr));
		test_info(IPC_TAG, "buf addr=%p",(void*)buf);
		enqueue(&fifoqueue,callback_info);
}

/*ipc*/
void data_chan_rx_cb_delay(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
		int32_t ret;
		volatile static int32_t num = 0;
		if (buf == NULL) test_err(IPC_TAG, " buf invalid parameter\n");
		if (size <= 0) test_err(IPC_TAG, " size invalid parameter\n");
		sleep(10);
		for(uint64_t i =0; i< size; i++){
			printf("recv_buf[i]= %d\r\n", buf[i]);
		}
		ret = hb_ipc_release_buf(instance, chan_id, buf);
		if(ret != 0) test_err(IPC_TAG, " hb_ipc_release_buf failed\n");
		test_pass(IPC_TAG, " recv release buf success\n");
		num++;
		ASSERT_EQ(hb_ipc_close_instance(instance), 0);
}

int32_t require_send(int32_t instance, int32_t chanId, uint64_t size, uint32_t send_num)
{
    int32_t ret = 0;
	uint8_t *send_buf = nullptr;
	// uint64_t used_total_size = 0;
	uint64_t send_size = 0;
	uint32_t i = 0;
	while (i < time)
	{

		ret = hb_ipc_is_remote_ready(instance);
		if(ret == 0){
			test_info(IPC_TAG, "remote is ready");
			break;
		}else{
			test_info(IPC_TAG, "remote is not ready");
		}
		i++;
		sleep(1);
	}
	printf("send_num = %d\r\n", send_num);
	for (uint32_t i = 0; i < send_num; i++)
	{
		send_size = (size == 0)?rand()%1024+5:size;
		// used_total_size += send_size;
		// if (used_total_size < TOTAL_BUF_SIZE)
		// {
			ret = hb_ipc_acquire_buf(instance, chanId, send_size, &send_buf);
			if (ret != 0)
			{
				test_info(IPC_TAG, "hb_ipc_acquire_buf fail");
				return ret;
			}
			memset(send_buf, 0, send_size);
			for (uint64_t j = 0; j < send_size; j++)
			{
				send_buf[j] = rand()%512+5;
			}
			set_send_crc(send_buf,send_size);
			ret = hb_ipc_send(instance, chanId, send_buf, send_size);
			if (ret != 0)
			{
				test_info(IPC_TAG, "hb_ipc_send fail");
				return ret;
			}
			test_info(IPC_TAG, "send_size = %ld", send_size);
		// }
	}
	return ret;

}
void send_end(int32_t instance, int32_t chanId)
{
	printf("entry send end===========\r\n");
	uint8_t *send_buf = nullptr;
	char str1[9] = "deadbeef";
	//buf_size=13，becase the last four bytes is crc result
	ASSERT_EQ(hb_ipc_acquire_buf(instance, chanId, 13, &send_buf), 0);
	ASSERT_NE(nullptr,send_buf);
	memset(send_buf, 0, 13);
	memcpy(send_buf, str1, 13);
	set_send_crc(send_buf,13);
	ASSERT_EQ(hb_ipc_send(instance, chanId, send_buf, 13), 0);
}
void open_require_send_thread(void *arg)
{
	ipc_thread_arg_s arg_tmp = *(ipc_thread_arg_s *)arg;
	uint8_t *send_buf;
	uint64_t size = 100;
    ASSERT_EQ(hb_ipc_open_instance(arg_tmp.instance, arg_tmp.cfg), 0);
	ASSERT_EQ(hb_ipc_acquire_buf(arg_tmp.instance, 0, size, &send_buf),0);
	memset(send_buf, 0, size);
	//hb_get_hwrng(send_buf, size);
	for (uint64_t i = 0; i < size; i++)
	{
		send_buf[i] = rand()%512+5;
	}
	EXPECT_EQ(hb_ipc_send(arg_tmp.instance, 0, send_buf, size), 0);
	// if(arg_tmp.cfg->trans_flags == 0x15)
    EXPECT_EQ(hb_ipc_close_instance(arg_tmp.instance), 0);

}
void open_recv_thread(void *arg)
{
	ipc_thread_arg_s arg_tmp = *(ipc_thread_arg_s *)arg;
	ASSERT_EQ(hb_ipc_open_instance(arg_tmp.instance, arg_tmp.cfg), 0);
	recv_processData(&fifoqueue, arg_tmp.instance);
}
void require_send_thread(void *arg)
{

	int ret = 0;
	ipc_thread_arg_s arg_tmp = *(ipc_thread_arg_s *)arg;
	uint8_t *send_buf;
	test_info(IPC_TAG, "instance[%d] chan[%d] start send\r\n", arg_tmp.instance, arg_tmp.chan_id);
	ret = hb_ipc_acquire_buf(arg_tmp.instance, arg_tmp.chan_id, arg_tmp.size, &send_buf);
	if(ret != 0){
		test_err(IPC_TAG, " require_buf failed\r\n");
	}else{
		memset(send_buf, 0, arg_tmp.size);
		//hb_get_hwrng(send_buf, arg_tmp.size);
		for (u_int64_t i = 0; i < arg_tmp.size; i++)
		{
			send_buf[i] = rand()%512+5;
		}
		set_send_crc(send_buf,arg_tmp.size);
		EXPECT_EQ(hb_ipc_send(arg_tmp.instance, arg_tmp.chan_id, send_buf, arg_tmp.size), 0);
	}
}
void open_require_send_performance(int32_t instance, int32_t chanId, ipc_instance_cfg* cfg, uint64_t size)
{
    int ret = 0;
	uint8_t *send_buf;
	struct timeval tv_begin, tv_end;
	int16_t i = 0;
    ASSERT_EQ(hb_ipc_open_instance(instance, cfg), 0);
	while (i < time)
	{
		sleep(1);
		ret = hb_ipc_is_remote_ready(instance);
		if(ret == 0){
			test_debug(IPC_TAG, "remote is ready");
			break;
		}
		sleep(1);
		i++;
	}
	ret = hb_ipc_acquire_buf(instance, chanId, size, &send_buf);
	if(ret != 0){
		test_err(IPC_TAG, " require_buf failed\n");
	}else{
		memset(send_buf, 0, size);
		//hb_get_hwrng(send_buf, size);
		for (u_int64_t i = 0; i < size; i++)
		{
			send_buf[i] = rand()%512+5;
		}

	}

	gettimeofday(&tv_begin, NULL);
	send_buf[1] = tv_begin.tv_usec;
	uint32_t crc_result = crc32(&send_buf[1], size-1);
	send_buf[0] = crc_result;
	ASSERT_EQ(hb_ipc_send(instance, chanId, send_buf, size), 0);
	gettimeofday(&tv_end, NULL);
    ASSERT_EQ(hb_ipc_close_instance(instance), 0);
}
#endif
/*ipcf*/
void ipcf_send_recv_func(ipcf_info_t ipcfinfo){
    ipcfhal_chan_t channel = {0,};
    int16_t size = 0;
	int32_t ret = 0;
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		size = (ipcfinfo.size == 0)?rand()%512+5:ipcfinfo.size;
		printf("ipcf_send_recv_func:ipcfinfo.size=%d, size=%d", ipcfinfo.size, size);
		set_send_crc(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr,size);
		ret=hb_ipcfhal_send(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, &channel);
		EXPECT_EQ(ret,size);
		EXPECT_EQ(hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, size, 1000, &channel),IPCF_HAL_E_OK);
		//uint32_t recv_crc_result = crc32(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, size-4);
		ret = check_recv_crc(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, size);
		ASSERT_EQ(ret,0);
    }
	hb_ipcfhal_deinit(&channel);
}
void ipcf_send_func(ipcf_info_t ipcfinfo){
	ipcfhal_chan_t channel = {0,};
    int16_t size = 0;
	int32_t ret = 0;
	char str1[9] = "deadbeef";
	hb_mem_common_buf_t endbuf;

    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		size = (ipcfinfo.size == 0)?rand()%512+5:ipcfinfo.size;
		printf("ipcf_send_func:ipcfinfo.size=%d, size=%d, send_cnt=%d, ", ipcfinfo.size, size, j);
		if(ipcfinfo.lightcrc == 1){
			send_rollingCounter_CRC(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, j+1);
		}else{
			set_send_crc(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr,size);
		}

		ret=hb_ipcfhal_send(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, &channel);
		EXPECT_EQ(ret,size);
		usleep(10000);
	}
	hb_mem_alloc_com_buf(13, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &endbuf);
	memset(endbuf.virt_addr, 0, 13);
	memcpy(endbuf.virt_addr, str1, 13);
	set_send_crc(endbuf.virt_addr,13);
	ret=hb_ipcfhal_send(endbuf.virt_addr, 13, &channel);
	EXPECT_EQ(ret,13);
	sleep(10);
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void ipcf_send_lightCRC_func(ipcf_info_t ipcfinfo){
	ipcfhal_chan_t channel = {0,};
    int16_t size = 0;
	int32_t ret = 0;


    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		size = (ipcfinfo.size == 0)?rand()%512+5:ipcfinfo.size;
		printf("ipcf_send_func:ipcfinfo.size=%d, size=%d, send_cnt=%d, \r\n", ipcfinfo.size, size, j);
		send_rollingCounter_CRC(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, j+1);
		ret=hb_ipcfhal_send(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, &channel);
		EXPECT_EQ(ret,size);
		usleep(hb_sendDelay);
	}
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void ipcf_send_func_thread(void *arg){
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = {0,};
    int16_t size = 0;
	int32_t ret = 0;
	printf("--------chanme = %s \r\n", ipcfinfo.chan_name);
	printf("--------json_file = %s \r\n", ipcfinfo.json_file);
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
	printf("--------chanme = %s, channel.id = %d, channel.name= %s \r\n", ipcfinfo.chan_name, channel.id, channel.name);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		size = (ipcfinfo.size == 0)?rand()%1024+5:ipcfinfo.size;
		printf("ipcf_send_func_thread:ipcfinfo.size=%d, size=%d", ipcfinfo.size, size);
		set_send_crc(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr,size);
		ret=hb_ipcfhal_send(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, &channel);
		EXPECT_EQ(ret,size);
		printf("ipcf_send_func_thread:ipcfinfo.size=%d, size=%d\r\n", ipcfinfo.size, size);
		usleep(10000);
	}
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void ipcf_send_rollingCRC_thread(void *arg){
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = {0,};
    int16_t size = 0;
	int32_t ret = 0;
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
	printf("--------chanme = %s, channel.id = %d, channel.name= %s \r\n", ipcfinfo.chan_name, channel.id, channel.name);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		size = (ipcfinfo.size == 0)?rand()%4096+5:ipcfinfo.size;
		send_rollingCounter_CRC(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr,size, j);
		printf("ipcfinfo.size=%d, size=%d, data[0]=%d, data[size-1]=%d\r\n", ipcfinfo.size, size, ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr[0],ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr[size-1]);
		ret=hb_ipcfhal_send(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, &channel);
		EXPECT_EQ(ret,size);
		usleep(10000);
	}
	// sleep(10);
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void ipcf_recv_func_thread(void *arg){
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = {0,};
	int32_t ret = 0;

	printf("--------chanme = %s \r\n", ipcfinfo.chan_name);
	printf("--------json_file = %s \r\n", ipcfinfo.json_file);
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
	printf("--------chanme = %s, channel.id = %d, channel.name= %s \r\n",
			ipcfinfo.chan_name, channel.id, channel.name);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);

    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		ret = hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, 4096, 20000000, &channel);
		if (ret < 0){
			printf("hb_ipcfhal_recv err, chan_name=%s,ret=%d\r\n", ipcfinfo.chan_name, ret);
			return;
		}
		printf("-----%s, recv size = %d\r\n", ipcfinfo.chan_name, ret);
		ret = check_recv_crc(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ret);
		ASSERT_EQ(ret,0);
	}
	sleep(10);
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void ipcf_recv_rollingCRC_thread(void *arg){
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = {0,};
	clockid_t clkid;
	struct timespec acore_time;
	struct timespec test_start_time, test_end_time;
	int32_t ret = 0;
	printf("--------chanme = %s \r\n", ipcfinfo.chan_name);
	printf("--------json_file = %s \r\n", ipcfinfo.json_file);
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
	printf("--------chanme = %s, channel.id = %d, channel.name= %s \r\n", ipcfinfo.chan_name, channel.id, channel.name);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
	clkid = only_phc_open("/dev/hrtc0");
	struct sched_param param = {.sched_priority = TEST_SCHED_PRIORITY,};
	(void)sched_setscheduler(0, SCHED_FIFO, &param);
    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		clock_gettime(CLOCK_MONOTONIC, &test_start_time);
		ret = hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, 8192, 20000000, &channel);
		if (ret < 0){
			printf("hb_ipcfhal_recv err, chan_name=%s,ret=%d\r\n", ipcfinfo.chan_name, ret);
			return;
		}
		//printf("-----%s, recv size = %d\r\n", ipcfinfo.chan_name, ret);
		clock_gettime(CLOCK_MONOTONIC, &test_end_time);
		clock_gettime(clkid, &acore_time);
		printf("test_start_time=%ld:%ld, test_end_time=%ld:%ld\r\n", test_start_time.tv_sec,test_start_time.tv_nsec,  test_end_time.tv_sec,test_end_time.tv_nsec);
		ret = check_recv_rollingCounter_CRC(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ret, j);
		ASSERT_EQ(ret,0);
		timespec mcu_time = readCurTimeFromBuf(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr);
		get_performance_time(acore_time, mcu_time);
	 }
	sleep(10);
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}

uint8_t map_pyaddr(){
	uint32_t size = 4096;
	//uint64_t baseaddr = 0;
	//uint64_t flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN;

	int fd = open("/dev/mem", O_RDWR | O_SYNC);
	if (fd < 0) {
        perror("open");
        return -1;
    }
	void *mapped = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0xCDC0000);
    if (mapped == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return -1;
    }
	//baseaddr = hbmem_mmap((uint64_t)0xCDC0000, size, flags);

	printf("--------baseaddr=0X%lX------\r\n", (uint64_t)mapped);
	shm_ctrl = (Shm_Ctrl_t*)mapped;
	return 1;
}

void clear_crc_result(){
    for (uint32_t i = 0; i < 2; i++){
        for (uint32_t j = 0; j < 8; j++){
            RecvCnt[i][j] = 0;
            CrcErrorCnt[i][j] = 0;
        }
    }
}

void print_crc_result(uint32_t instance){
    for (uint32_t j = 0; j < 8; j++){
        printf("instanceId=%d, chanId=%d, RecvCnt=%d, CrcErrorCnt=%d\r\n", instance, j, RecvCnt[instance][j], CrcErrorCnt[instance][j]);
    }
}

void init_ipcf_channel(ipcfhal_chan_t *channel, ipcf_info_t ipcfinfo_thread){
	printf("--------chanme = %s \r\n", ipcfinfo_thread.chan_name);
	printf("--------json_file = %s \r\n", ipcfinfo_thread.json_file);

	ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo_thread.chan_name, channel, ipcfinfo_thread.json_file), 0);
	printf("--------init_ipcf_channel 111 = %s \r\n", ipcfinfo_thread.json_file);
	ASSERT_EQ(hb_ipcfhal_init(channel), 0);
	printf("--------init_ipcf_channel 222 = %s \r\n", ipcfinfo_thread.json_file);
	ASSERT_GE(hb_ipcfhal_config(channel), 0);
	printf("--------stability_ipcf_send_thread:ipcfinfo_thread.chan_name =%s,id=%d, name=%s\r\n", ipcfinfo_thread.chan_name, channel->id, channel->name);

}

void stability_ipcf_recv_thread(void *arg){
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = ipcfinfo.channel;
	int32_t ret = 0;
	uint32_t ins_id = ipcfinfo.instance;
	uint32_t chan_id = channel.id;
	//printf("-------entry thread\r\n");
	// shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] = 0;
	while (1){
		if (shm_ctrl->mcu_status == MCU_START_TRANSFER ){
			//printf("-------entry if\r\n");
			shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] = CPU_RECV_START;
			//printf("before recv ,shm_ctrl->cpu_chan_recv_status[%d][%d] addr = %p \r\n",ins_id, chan_id, (void*)&(shm_ctrl->cpu_chan_recv_status[ins_id][chan_id]));
			ret = hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, channel.ipcf_hal.pkg_size_max, 500000000, &channel);
			if (ret < 0){
				RecvErrorCnt[ins_id][chan_id] += 1;
				printf("Error:hb_ipcfhal_recv err, chan_name=%s,ret=%d, RecvErrorCnt=%d\r\n", ipcfinfo.chan_name, ret, RecvErrorCnt[ins_id][chan_id]);
			}else{
				if(hb_performance == 1){
					timespec acore_time = phc_open("/dev/hrtc0");
					timespec mcu_time = readCurTimeFromBuf(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr);
        			get_performance_time(acore_time, mcu_time);
				}
				RecvTotalCnt[ins_id][chan_id] += 1;
				ret = check_recv_rollingCounter_CRC(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ret, RecvTotalCnt[ins_id][chan_id]);
				if (ret != 0){
					CrcErrorCnt[ins_id][chan_id] += 1;
					printf("Error:Crc check error,ret=%d, CrcErrorCnt=%d, RecvTotalCnt=%d \r\n", ret, CrcErrorCnt[ins_id][chan_id], RecvTotalCnt[ins_id][chan_id]);
				}
				else
				{
					// printf("Crc check ok,ins_id %d chan_id %d, CrcErrorCnt=%d, RecvTotalCnt=%d \r\n", ins_id,chan_id, CrcErrorCnt[ins_id][chan_id], RecvTotalCnt[ins_id][chan_id]);
				}
			}

		}
		else
		{
			usleep(10);
		}

	}

	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}

void stability_ipcf_recv_thread_bak(void *arg){
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = ipcfinfo.channel;
	int32_t ret = 0;
	uint32_t ins_id = ipcfinfo.instance;
	uint32_t chan_id = channel.id;
	// shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] = 0;
	while (1){
		if (shm_ctrl->mcu_status == MCU_START_TRANSFER){
			// if(shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] == 0 ){
				shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] = CPU_RECV_START;
			// }else{
			// 	printf("start receive, chan_name=%s, mcu_chan_send_status=%d, cpu_chan_recv_status=%d\r\n", ipcfinfo.chan_name, shm_ctrl->mcu_chan_send_status[ins_id][chan_id], shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] );
			// 	return;
			// }

			if (shm_ctrl->mcu_chan_send_status[ins_id][chan_id] == MCU_SEND_START){
				printf("start receive, chan_name=%s, mcu_chan_send_status=%d\r\n", ipcfinfo.chan_name, shm_ctrl->mcu_chan_send_status[ins_id][chan_id] );

				for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
				{
					ret = hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, channel.ipcf_hal.pkg_size_max, 20000000, &channel);
					if (ret < 0){
						RecvErrorCnt[ins_id][chan_id] += 1;
						printf("Error:hb_ipcfhal_recv err, chan_name=%s,ret=%d, RecvErrorCnt=%d", ipcfinfo.chan_name, ret, RecvErrorCnt[ins_id][chan_id]);
					}else{
						RecvCnt[ins_id][chan_id] += 1;
						RecvTotalCnt[ins_id][chan_id] += 1;
						ret = check_recv_rollingCounter_CRC(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ret, j);
						if (ret != 0){
							CrcErrorCnt[ins_id][chan_id] += 1;
							printf("Error:Crc check error,ret=%d, CrcErrorCnt=%d, RecvCnt=%d \r\n", ret, CrcErrorCnt[ins_id][chan_id], RecvCnt[ins_id][chan_id]);
						}
					}
				}
				if (RecvCnt[ins_id][chan_id] == ipcfinfo.send_count){
					//本轮结束
					shm_ctrl->cpu_chan_recv_end_status[ins_id][chan_id] = CPU_RECV_END;
					printf("receive end, chan_name=%s, CrcErrorCnt=%d, RecvCnt=%d, RecvTotalCnt=%d\r\n", ipcfinfo.chan_name, CrcErrorCnt[ins_id][chan_id], RecvCnt[ins_id][chan_id], RecvTotalCnt[ins_id][chan_id]);
				}
			}
			usleep(10);
		}
		usleep(10);
	}

	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void custmer_ipcf_recv_thread(void *arg){
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = ipcfinfo.channel;
	int32_t ret = 0;
	uint32_t ins_id = ipcfinfo.instance;
	uint32_t chan_id = channel.id;
	// shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] = 0;
	while (1){
		if (shm_ctrl->mcu_status == MCU_START_TRANSFER ){
			shm_ctrl->cpu_chan_recv_status[ins_id][chan_id] = CPU_RECV_START;
			ret = hb_ipcfhal_recv(ipcfinfo.recv_buf[0].virt_addr, channel.ipcf_hal.pkg_size_max, 20000000, &channel);
			if (ret < 0){
				RecvErrorCnt[ins_id][chan_id] += 1;
				printf("Error:hb_ipcfhal_recv err, chan_name=%s,ret=%d, RecvErrorCnt=%d", ipcfinfo.chan_name, ret, RecvErrorCnt[ins_id][chan_id]);
			}else{

			}
		}
		else
		{
			usleep(10);
		}

	}

	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}

void print_monitor_status(void *arg){
	// uint32_t i = 0;
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	uint32_t ins_id = ipcfinfo.instance;
	while(1){
		// if ((i % 200) == 0){
			for (uint32_t j = 0; j < hb_chan_count; j++){
				printf("print_monitor_status:instanceId=%d, chanId=%d, RecvTotalCnt=%d, CrcErrorCnt=%d, SendTotalCnt=%d, SendErrorCnt=%d, SendTimeoutCnt=%d\r\n",
							ins_id, j, RecvTotalCnt[ins_id][j], CrcErrorCnt[ins_id][j],SendTotalCnt[ins_id][j], SendErrorCnt[ins_id][j],SendTimeoutCnt[ins_id][j]);

				printf("shm_ctrl->cpu_chan_recv_status[%d][%d] = 0x%x, addr = %p \r\n",ins_id,j,shm_ctrl->cpu_chan_recv_status[ins_id][j], (void*)&(shm_ctrl->cpu_chan_recv_status[ins_id][j]));
				printf("shm_ctrl->mcu_chan_recv_status[%d][%d] = 0x%x addr = %p \r\n",ins_id,j,shm_ctrl->mcu_chan_recv_status[ins_id][j], (void*)&(shm_ctrl->mcu_chan_recv_status[ins_id][j]));
			}

			printf("shm_ctrl->mcu_status = 0x%x \r\n",shm_ctrl->mcu_status);
			printf("shm_ctrl->cpu_status[%d] = 0x%x \r\n",ins_id, shm_ctrl->cpu_status[ins_id]);


		// }

		usleep(1000000);
	}
}

void stability_ipcf_send_thread(void *arg)
{
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = ipcfinfo.channel;
	//uint32_t maxsize = 0;
    int16_t size = 0;
	int32_t ret = 0;
	uint32_t ins_id = ipcfinfo.instance;
	uint32_t chan_id = channel.id;
	// uint32_t j = 0;
    //maxsize = channel.ipcf_hal.pkg_size_max;

	while(1){
		if ((shm_ctrl->mcu_status == MCU_START_TRANSFER)   && (shm_ctrl->mcu_chan_recv_status[ins_id][chan_id] == MCU_RECV_START)){
			shm_ctrl->mcu_chan_recv_status[ins_id][chan_id] = MCU_RECV_END ;
			// for ( j = 0; j < ipcfinfo.send_count; j++)
			{
				size = (ipcfinfo.size == 0)?rand()%1024+5:ipcfinfo.size;
				send_rollingCounter_CRC(ipcfinfo.send_buf[0].virt_addr,size, SendTotalCnt[ins_id][chan_id]+1);
				ret=hb_ipcfhal_send(ipcfinfo.send_buf[0].virt_addr, size, &channel);
				if (ret != size){
					SendErrorCnt[ins_id][chan_id] += 1;
					printf("Error:Send error,ret =%d, ins_id=%d, channel.id=%d, SendErrorCnt = %d \r\n", ret, ins_id, chan_id,SendErrorCnt[ins_id][chan_id]);

				}else{
					SendTotalCnt[ins_id][chan_id] += 1;
					// printf("Info:send OK, chan_name =%s, rollingCount=%d, size=%d, SendTotalCnt=%d\r\n", ipcfinfo.chan_name, SendTotalCnt[ins_id][chan_id], size, SendTotalCnt[ins_id][chan_id]);
				}
				usleep(hb_sendDelay);
			}
		}
		else
		{
			// printf("shm_ctrl->mcu_status = 0x%x ,shm_ctrl->mcu_chan_recv_status[%d][%d] = %x \r\n",shm_ctrl->mcu_status,ins_id,chan_id,shm_ctrl->mcu_chan_recv_status[ins_id][chan_id]);
		}
		// shm_ctrl-> cpu_chan_send_status[ins_id][chan_id] = CPU_SEND_END;
		usleep(10);

	}
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}

void custmer_ipcf_send_thread(void *arg)
{
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)arg;
	ipcfhal_chan_t channel = ipcfinfo.channel;
	//uint32_t maxsize = 0;
    int16_t size = 0;
	int32_t ret = 0;
	uint32_t ins_id = ipcfinfo.instance;
	uint32_t chan_id = channel.id;
	// uint32_t j = 0;
    //maxsize = channel.ipcf_hal.pkg_size_max;

	while(1){

		size = (ipcfinfo.size == 0)?rand()%1024+5:ipcfinfo.size;
		send_rollingCounter_CRC(ipcfinfo.send_buf[0].virt_addr,size, SendTotalCnt[ins_id][chan_id]+1);
		ret=hb_ipcfhal_send(ipcfinfo.send_buf[0].virt_addr, size, &channel);
		if (ret != size){
			SendErrorCnt[ins_id][chan_id] += 1;
			printf("Error:Send error,ret =%d, ins_id=%d, channel.id=%d, SendErrorCnt = %d \r\n", ret, ins_id, chan_id,SendErrorCnt[ins_id][chan_id]);

		}else{
			SendTotalCnt[ins_id][chan_id] += 1;
			// printf("Info:send OK, chan_name =%s, rollingCount=%d, size=%d, SendTotalCnt=%d\r\n", ipcfinfo.chan_name, SendTotalCnt[ins_id][chan_id], size, SendTotalCnt[ins_id][chan_id]);
		}
		usleep(hb_sendDelay);

	}
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}

void ipcf_send_end(ipcf_info_t ipcfinfo){
	char str1[9] = "deadbeef";
	hb_mem_common_buf_t endbuf;
	ipcfhal_chan_t channel = {0,};
	int32_t ret = 0;
	ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
	hb_mem_alloc_com_buf(13, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &endbuf);
	memset(endbuf.virt_addr, 0, 13);
	memcpy(endbuf.virt_addr, str1, 13);
	set_send_crc(endbuf.virt_addr,13);
	ret=hb_ipcfhal_send(endbuf.virt_addr, 13, &channel);
	EXPECT_EQ(ret,13);
}
void ipcf_recv_func(ipcf_info_t ipcfinfo){
	ipcfhal_chan_t channel = {0,};
	int32_t ret = 0;
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
	EXPECT_EQ(hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ipcfinfo.size, 100000000, &channel),ipcfinfo.size);
	ret = check_recv_crc(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ipcfinfo.size);
	ASSERT_EQ(ret,0);
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void ipcf_loop_recv_func(ipcf_info_t ipcfinfo, int16_t recv_count){
	ipcfhal_chan_t channel = {0,};
	int32_t ret = 0;
    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
	for (int i = 0; i < recv_count; i++)
	{
		EXPECT_GE(hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, 8192, 100000, &channel),0);
		ret = check_recv_crc(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ipcfinfo.size);
		ASSERT_EQ(ret,0);
	}
	ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}
void ipcf_send_func_bychan(ipcf_info_t ipcfinfo){
	ipcfhal_chan_t channel = {0,};
    int16_t size = 0;
	int32_t ret = 0;

    ASSERT_GE(hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, &channel, ipcfinfo.json_file), 0);
    ASSERT_EQ(hb_ipcfhal_init(&channel), 0);
    ASSERT_GE(hb_ipcfhal_config(&channel), 0);
    for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		size = (ipcfinfo.size == 0)?rand()%512+5:ipcfinfo.size;//TODO
		printf("ipcfinfo.size =%d, size=%d\r\n", ipcfinfo.size, size);
		set_send_crc(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr,size);
		ret=hb_ipcfhal_send(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, &channel);
		EXPECT_EQ(ret,size);
	}
}
int32_t cmd_start(ipcfhal_chan_t *cmd_hd, uint8_t *cmd, uint32_t size, ipcf_info_t ipcfinfo)
{
	int32_t ret = 0;
	ret = hb_ipcfhal_getchan_byjson(ipcfinfo.chan_name, cmd_hd, ipcfinfo.json_file);
	if (ret != 7) {
		printf("chan_name not found, ret = %d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_init(cmd_hd);
	if (ret != 0) {
		printf("chan_name init failed, ret =%d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_config(cmd_hd);
	if (ret != 0) {
		printf("chan_name config failed, ret =%d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_send(cmd, size, cmd_hd);
	if (ret != (int32_t)size) {
		printf("cmd send failed, ret =%d\n", ret);
		return ret;
	}
	return 0;
}
int32_t cmd_stop(ipcfhal_chan_t *cmd_hd)
{
	int32_t ret = 0;
	uint8_t result_data[32] = {0};
	uint8_t success_data[32] = {"succ"};
	uint8_t stop_data[32] = {"IpcTest_Stop"};
	ret = hb_ipcfhal_send(stop_data, sizeof(stop_data), cmd_hd);
	if (ret != sizeof(stop_data)) {
		printf(" send stop failed, ret = %d\n", ret);
		return ret;
	}
	ret = hb_ipcfhal_recv(result_data, 32, 2000, cmd_hd);
	if (ret <= 0) {
		printf(" recv result failed, ret = %d\n", ret);
		return ret;
	}
	if (strcmp((const char*)result_data, (const char*)success_data) != 0) {
		printf(" recv result failed\n");
		return ret;
	}
	(void)hb_ipcfhal_deinit(cmd_hd);
	return 0;
}
void tx_pthread(void *argv)
{
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)argv;
	int16_t size = 0;
	int32_t ret = 0;
	for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		size = (ipcfinfo.size == 0)?rand()%4096+5:ipcfinfo.size;
		send_rollingCounter_CRC(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr,size, j);
		printf("ipcfinfo.size=%d, size=%d, data[0]=%d, data[size-1]=%d\r\n", ipcfinfo.size, size, ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr[0],ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr[size-1]);
		ret=hb_ipcfhal_send(ipcfinfo.send_buf[ipcfinfo.send_count %2].virt_addr, size, &(ipcfinfo.channel));
		EXPECT_EQ(ret,size);
		usleep(10000);
	}

}
void rx_pthread(void *argv)
{
	ipcf_info_t ipcfinfo = *(ipcf_info_t *)argv;
	int32_t ret = 0;
	for (uint32_t j = 0; j < ipcfinfo.send_count; j++)
    {
		ret = hb_ipcfhal_recv(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, 8192, 20000000, &(ipcfinfo.channel));
		if (ret < 0){
			printf("hb_ipcfhal_recv err, chan_name=%s,ret=%d", ipcfinfo.chan_name, ret);
			return;
		}
		printf("-----%s, recv size = %d\r\n", ipcfinfo.chan_name, ret);
		ret = check_recv_rollingCounter_CRC(ipcfinfo.recv_buf[ipcfinfo.send_count %2].virt_addr, ret, j);
	}

}
