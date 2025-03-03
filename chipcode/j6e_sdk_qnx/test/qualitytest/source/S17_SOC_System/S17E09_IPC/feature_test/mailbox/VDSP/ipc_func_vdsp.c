#include <stdio.h>
#include <stdlib.h>
#include <xtensa/xtutil.h>
#include "hb_ipc_interface.h"
#include "hb_vdsp_log.h"
#include "hb_auto_test.h"
#include "hb_rpmsg_interface.h"
#include "driver/platform.h"
#include "ipc_func_vdsp.h"

#define TIME 100
#define TOTAL_BUF_SIZE 51200

callback_info_t callback_info;
uint32_t cc, performance_time;
uint8_t RecvBuf[512] = {0};
// 定义FIFO队列结构
typedef struct {
    callback_info_t data[MAX_QUEUE_SIZE];
    int front, rear;
} FIFOQueue;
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
uint32_t crc32(const void *data, size_t length) {
    uint32_t crc = 0xFFFFFFFF;

    const uint8_t *bytes = (const uint8_t *)data;

    for (size_t i = 0; i < length; i++) {
        crc = (crc << 8) ^ crcTable[((crc >> 24) ^ bytes[i]) & 0xFF];
    }

    return crc;
}
int32_t check_recv_crc(uint8_t *buf, size_t size){
	uint32_t crc_result = crc32(buf, size-4);
	uint32_t *ptr = NULL;
	ptr = (uint32_t *)(&buf[size-4]);
	if(crc_result != *ptr){
		DSP_ERR(" crc check error\n");
		return -1;
	}else{
		return 0;
	}

}
void set_send_crc(uint8_t *buf, size_t size)
{
	uint32_t crc_result = crc32(buf, size-4);
	uint32_t *ptr = NULL;
	ptr = (uint32_t *)(&buf[size-4]);
	*ptr = crc_result;
}
// 数据处理函数，包括CRC校验
int32_t recv_processData(FIFOQueue* queue) {
	int32_t i = 0, ret = 0;
    while (i < TIME) {
		if(!isQueueEmpty(queue)){
			check_recv_crc(queue->data->ptr,queue->data->size);
			dequeue(queue);
			ret = hb_ipc_release_buf(queue->data->instance, queue->data->chan_id, queue->data->ptr);
            if(ret != 0){
                DSP_ERR("release buf failed\n");
                return -1;
            }
			return 0;
		}
		i++;
    }
	if(i >= TIME){
		DSP_ERR("recv queue is null");
		return -1;
	}

}
void data_chan_rx_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
		if (buf == NULL) DSP_ERR(" buf invalid parameter\n");
		if (size <= 0) DSP_ERR(" size invalid parameter\n");
		callback_info.instance=instance;
		callback_info.chan_id=chan_id;
		callback_info.ptr=buf;
		callback_info.size=size;
		enqueue(&fifoqueue,callback_info);

}
/*ipc*/
int32_t vdsp_Ipc_Send_Func(int32_t instance, int32_t chanId, struct ipc_instance_cfg* cfg, uint64_t size, uint32_t send_num)
{
    int32_t ret = 0;
	uint8_t *send_buf = NULL;
	uint64_t used_total_size = 0,send_size = 0;
	uint32_t i = 0;
    ret = hb_ipc_open_instance(instance, cfg);
    if(ret != 0){
        DSP_ERR("vdsp open instance failed\n");
        return -1;
    }
	while (i < TIME)
	{

		ret = hb_ipc_is_remote_ready(instance);
		if(ret == 0){
			DSP_INFO("remote is ready");
			break;
		}
		i++;
		// sleep(1);
	}
	for (uint32_t i = 0; i < send_num; i++)
	{
		send_size = (size == 0)?rand()%512:size;
		used_total_size += send_size;
		if (used_total_size < TOTAL_BUF_SIZE)
		{
			ret = hb_ipc_acquire_buf(instance, chanId, send_size, &send_buf);
            if(ret != 0 || send_buf == NULL){
                DSP_ERR("vdsp open instance failed\n");
                return -1;
            }
			memset(send_buf, 0, send_size);
			for (uint64_t i = 0; i < send_size; i++)
			{
				send_buf[i] = rand()%512;
			}
			set_send_crc(send_buf,send_size);
			ret = hb_ipc_send(instance, chanId, send_buf, send_size);
            if (ret <=0 )
            {
                DSP_ERR("vdsp send failed\n");
                return -1;
            }

		}

	}
    ret = hb_ipc_close_instance(instance);
    if (ret <=0 )
    {
        DSP_ERR("vdsp close failed\n");
        return -1;
    }
}
void vdsp_Ipc_Recv_Func(int32_t instance, struct ipc_instance_cfg* cfg)
{
    int32_t ret = 0;
    ret = hb_ipc_open_instance(instance, cfg);
    if(ret == 0)
    {
        DSP_INFO("Instance open Success\r\n");
        ret = recv_processData(&fifoqueue);
        if(ret != 0 ){
            DSP_ERR("recv data check crc failed\r\n");
        }
    }
    else
    {
        DSP_INFO("Instance 0 open Failed\r\n");
    }

}
#if 0
void performance_Func(uint8_t instanceId, uint8_t chanId, ipc_instance_cfg* cfg)
{
    uint8_t *Buf = NULL;
    int32_t ret = 0;
    while(1)
    {
        ret = hb_ipc_open_instance(instanceId, cfg);
        if(ret == 0)
        {
            DSP_INFO("Instance open Success\r\n");
            while(1)
            {
                ret = hb_ipc_is_remote_ready(instanceId);
                if(ret >= 0)
                {
                    DSP_INFO("Remote Core ready\r\n");
                    break;
                }
            }
            break;
        }
        else
        {
            DSP_INFO("Instance 0 open Failed\r\n");
        }
    }
    if (RecvBuf[0] != 0)
    {
        ret = hb_ipc_acquire_buf(instanceId, chanId, 100, &Buf);
        if(ret == 0)
        {
            for (int i = 0; i < 100; i++)
            {
                Buf[i] = rand();
            }

            ret = hb_ipc_send(instanceId, chanId, Buf, sizeof(Buf));
            if(ret == 0)
            {
                TaskATimes += 1u;
            }
            else
            {
                DSP_INFO("Send failed, TaskATimes = %d, RetVal %x \r\n", TaskATimes,RetVal);
            }
        }
        else
        {
            DSP_INFO("AcquireBuffs failed %d, TaskATimes = %d\r\n", RetVal, TaskATimes);
        }
        vTaskDelay(MS_TO_TICK(100));
    }
    while(1){
        if(RecvBuf[0] != 0){
            percormance_time = cc - (uint32_t)RecvBuf;
            break;
        }
    }

}
#endif
