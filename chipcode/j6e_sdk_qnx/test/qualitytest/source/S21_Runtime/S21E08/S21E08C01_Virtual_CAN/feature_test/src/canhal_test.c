#include "canhal/hobot_can_hal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <pthread.h>
#define MAX_RX_BUF_SIZE 4000
#define TX_BUF_SIZE 2048
#define CHASSIS_RX_SIZE (sizeof(chassis_buf) / sizeof(chassis_buf[0]))
#define RADAR_RX_SIZE (sizeof(radar_buf) / sizeof(radar_buf[0]))
#define BDCAN2_RX_SIZE (sizeof(BDCAN2_buf) / sizeof(BDCAN2_buf[0]))
#define RDCAN1_RX_SIZE (sizeof(RDCAN1_buf) / sizeof(RDCAN1_buf[0]))
#define RDCAN2_RX_SIZE (sizeof(RDCAN2_buf) / sizeof(RDCAN2_buf[0]))
#define CHCAN1_RX_SIZE (sizeof(CHCAN1_buf) / sizeof(CHCAN1_buf[0]))
#define CHCAN2_RX_SIZE (sizeof(CHCAN2_buf) / sizeof(CHCAN2_buf[0]))
#define BDCAN1_RX_SIZE (sizeof(BDCAN1_buf) / sizeof(BDCAN1_buf[0]))
#define ECAN_RX_SIZE (sizeof(ECAN_buf) / sizeof(ECAN_buf[0]))
#define ICAN_RX_SIZE (sizeof(ICAN_buf) / sizeof(ICAN_buf[0]))
#define BSWAP_32(x) \
    (uint32_t)((((uint32_t)(x) & 0xff000000) >> 24) | \
                    (((uint32_t)(x) & 0x00ff0000) >> 8) | \
                    (((uint32_t)(x) & 0x0000ff00) << 8) | \
                    (((uint32_t)(x) & 0x000000ff) << 24) \
             )
#pragma pack(1)
typedef struct {
  char *target;
  int loop_num;
} test_param;
typedef struct {
  uint16_t type;   /* Message type */
  uint16_t length; /* Data length */
  uint32_t protocol_id;
  uint8_t timestamp[8];
} MsgHeader_st;
typedef struct {
  MsgHeader_st header; /* Message header 16*/
  uint16_t sub;
  uint8_t reserved[2];
  uint64_t data;
} msg_spi;
typedef struct {
    uint8_t startFlag0;
    uint8_t startFlag1;
    uint8_t startFlag2;
    uint8_t startFlag3;
    uint8_t startFlag4;
    uint8_t frameType; /* can=0,canfd=1,can/canfd=3 */
    uint8_t count;
    uint8_t resvered;
    uint16_t length;
} msg_eth_header;
typedef struct {
    msg_eth_header eth_header;
    uint8_t timestamp[8];
    uint32_t id;
    uint8_t reserved_1;
    uint8_t frametype;
    uint8_t can_channel_id;
    uint8_t reserved_2;
    uint64_t data;
    uint16_t crc;
    uint8_t endFlag0;
    uint8_t endFlag1;
    uint8_t endFlag2;
    uint8_t endFlag3;
} msg_eth;
msg_spi *msg_hs_out;
msg_eth *msg_eth_out;
typedef struct {
    uint32_t can_id;
    uint8_t rolling_counter;
} rx_data_buf;

rx_data_buf chassis_buf[58] = { {0x7df, 0xFF}, {0x7d2, 0xFF}, {0x7da, 0xFF}, {0x22E, 0xFF}, {0x397, 0xFF}, {0x3AD, 0xFF}, {0x3A9, 0xFF}, {0x2DB, 0xFF}, {0x2DA, 0xFF}, {0x227, 0xFF}, {0x226, 0xFF}, {0x208, 0xFF}, {0x2CB, 0xFF}, {0x2CA, 0xFF}, {0x228, 0xFF}, {0x218, 0xFF}, {0xC2, 0xFF}, {0x124, 0xFF}, {0x88, 0xFF}, {0xD6, 0xFF}, {0x96, 0xFF}, {0x86, 0xFF}, {0x267, 0xFF}, {0x248, 0xFF}, {0xC0, 0xFF}, {0x176, 0xFF}, {0xA8, 0xFF}, {0xA6, 0xFF}, {0x305, 0xFF}, {0x204, 0xFF}, {0x384, 0xFF}, {0x576, 0xFF}, {0x236, 0xFF}, {0x367, 0xFF}, {0x64, 0xFF}, {0x6af, 0xFF}, {0x3B5, 0xFF}, {0x42C, 0xFF}, {0x56B, 0xFF}, {0x56A, 0xFF}, {0x55B, 0xFF}, {0x55A, 0xFF}, {0x511, 0xFF}, {0x3B7, 0xFF}, {0x565, 0xFF}, {0x6E, 0xFF}, {0x3D8, 0xFF}, {0x315, 0xFF}, {0x347, 0xFF}, {0x539, 0xFF}, {0x2CD, 0xFF}, {0x549, 0xFF}, {0x215, 0xFF}, {0x201, 0xFF}, {0x206, 0xFF}, {0x126, 0xFF}, {0xA2, 0xFF}, {0x557, 0xFF} };
rx_data_buf radar_buf[66] = { {0x576, 0xFF}, {0x6B4, 0xFF}, {0x674, 0xFF}, {0x5A4, 0xFF}, {0x39B, 0xFF}, {0x3AD, 0xFF}, {0x565, 0xFF}, {0x39D, 0xFF}, {0x384, 0xFF}, {0x358, 0xFF}, {0x317, 0xFF}, {0x221, 0xFF}, {0x336, 0xFF}, {0x335, 0xFF}, {0x243, 0xFF}, {0x334, 0xFF}, {0x242, 0xFF}, {0x328, 0xFF}, {0x241, 0xFF}, {0x327, 0xFF}, {0x233, 0xFF}, {0x326, 0xFF}, {0x232, 0xFF}, {0x325, 0xFF}, {0x231, 0xFF}, {0x256, 0xFF}, {0x218, 0xFF}, {0x208, 0xFF}, {0x2DB, 0xFF}, {0x549, 0xFF}, {0x2DA, 0xFF}, {0x2DC, 0xFF}, {0x539, 0xFF}, {0x227, 0xFF}, {0x2CB, 0xFF}, {0x2CA, 0xFF}, {0x209, 0xFF}, {0x2D4, 0xFF}, {0x206, 0xFF}, {0x215, 0xFF}, {0x237, 0xFF}, {0x236, 0xFF}, {0x176, 0xFF}, {0x86, 0xFF}, {0xD6, 0xFF}, {0x96, 0xFF}, {0xC2, 0xFF}, {0x88, 0xFF}, {0x9E, 0xFF}, {0x211, 0xFF}, {0x357, 0xFF}, {0x564, 0xFF}, {0x515, 0xFF}, {0x545, 0xFF}, {0x544, 0xFF}, {0x535, 0xFF}, {0x534, 0xFF}, {0x525, 0xFF}, {0x524, 0xFF}, {0x38A, 0xFF}, {0x585, 0xFF}, {0x584, 0xFF}, {0x586, 0xFF}, {0x3FE, 0xFF}, {0x3CD, 0xFF}, {0x505, 0xFF} };
rx_data_buf BDCAN2_buf[1] = { {0x296, 0xFF} };
rx_data_buf RDCAN1_buf[31] = { {0x96, 0xFF}, {0x9E, 0xFF}, {0x88, 0xFF}, {0x86, 0xFF}, {0xD6, 0xFF}, {0xC2, 0xFF}, {0x176, 0xFF}, {0x236, 0xFF}, {0x237, 0xFF}, {0x209, 0xFF}, {0x2CB, 0xFF}, {0x2CA, 0xFF}, {0x2D4, 0xFF}, {0x206, 0xFF}, {0x215, 0xFF}, {0x227, 0xFF}, {0x539, 0xFF}, {0x2DC, 0xFF}, {0x2DA, 0xFF}, {0x549, 0xFF}, {0x2DB, 0xFF}, {0x208, 0xFF}, {0x218, 0xFF}, {0x576, 0xFF}, {0x384, 0xFF}, {0x39B, 0xFF}, {0x39D, 0xFF}, {0x565, 0xFF}, {0x3AD, 0xFF}, {0x5A4, 0xFF}, {0x7D1, 0xFF} };
rx_data_buf RDCAN2_buf[19] = { {0x236, 0xFF}, {0x237, 0xFF}, {0x266, 0xFF}, {0x395, 0xFF}, {0x384, 0xFF}, {0x2D4, 0xFF}, {0x5A4, 0xFF}, {0x96, 0xFF}, {0x209, 0xFF}, {0x39D, 0xFF}, {0x9E, 0xFF}, {0x397, 0xFF}, {0xC2, 0xFF}, {0x176, 0xFF}, {0x86, 0xFF}, {0xD6, 0xFF}, {0x388, 0xFF}, {0x7D2, 0xFF}, {0x7DF, 0xFF} };
rx_data_buf CHCAN1_buf[5] = { {0x384, 0xFF}, {0x305, 0xFF}, {0x204, 0xFF}, {0x124, 0xFF}, {0x7DA, 0xFF} };
rx_data_buf CHCAN2_buf[10] = { {0x104, 0xFF}, {0x3A6, 0xFF}, {0x204, 0xFF}, {0x184, 0xFF}, {0x294, 0xFF}, {0x295, 0xFF}, {0x575, 0xFF}, {0x398, 0xFF}, {0x5A6, 0xFF}, {0x7D9, 0xFF} };
rx_data_buf BDCAN1_buf[5] = { {0x305, 0xFF}, {0x1F5, 0xFF}, {0x204, 0xFF}, {0xA6, 0xFF}, {0xA8, 0xFF} };
rx_data_buf ECAN_buf[27] = { {0x3D4, 0xFF}, {0x104, 0xFF}, {0x305, 0xFF}, {0x674, 0xFF}, {0x6B4, 0xFF}, {0x664, 0xFF}, {0x6AF, 0xFF}, {0x435, 0xFF}, {0x6F3, 0xFF}, {0x6F4, 0xFF}, {0x684, 0xFF}, {0x64, 0xFF}, {0x665, 0xFF}, {0x685, 0xFF}, {0x1F5, 0xFF}, {0x3B4, 0xFF}, {0x376, 0xFF}, {0x583, 0xFF}, {0x557, 0xFF}, {0x304, 0xFF}, {0x324, 0xFF}, {0x3F6, 0xFF}, {0x367, 0xFF}, {0x368, 0xFF}, {0x566, 0xFF}, {0x276, 0xFF}, {0x316, 0xFF} };
rx_data_buf ICAN_buf[34] = { {0x85, 0xFF}, {0x94, 0xFF}, {0x95, 0xFF}, {0x204, 0xFF}, {0x221, 0xFF}, {0x231, 0xFF}, {0x2D4, 0xFF}, {0x305, 0xFF}, {0x314, 0xFF}, {0x376, 0xFF}, {0x377, 0xFF}, {0x378, 0xFF}, {0x384, 0xFF}, {0x387, 0xFF}, {0x394, 0xFF}, {0x3CD, 0xFF}, {0x3D7, 0xFF}, {0x3FE, 0xFF}, {0x505, 0xFF}, {0x506, 0xFF}, {0x514, 0xFF}, {0x515, 0xFF}, {0x516, 0xFF}, {0x524, 0xFF}, {0x525, 0xFF}, {0x534, 0xFF}, {0x535, 0xFF}, {0x544, 0xFF}, {0x545, 0xFF}, {0x564, 0xFF}, {0x584, 0xFF}, {0x585, 0xFF}, {0x586, 0xFF}, {0x593, 0xFF} };

static void help_info(const char *proc) {
  printf(
      "Usage: %s target\n"
      "    example target: chassis recv_frame/recv_raw/send_frame/send_raw\n",
      proc);
}
void generateRandomValues(uint8_t buffer[], int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        buffer[i] = (uint8_t)(rand() % 20 + 1);
    }
}
static void pack_eth_msg(char *target, uint8_t *data, struct pack_info *pack_data)
{
    struct timespec sys_time;
    uint8_t *msg_ptr;
    memset(msg_eth_out, 0, TX_BUF_SIZE);  // 将内存空间清零
    msg_ptr = (uint8_t *)msg_eth_out;
    msg_eth_out->eth_header.startFlag0 = 0xa5;
    msg_eth_out->eth_header.startFlag1 = 0x3c;
    msg_eth_out->eth_header.startFlag2 = 0x96;
    msg_eth_out->eth_header.startFlag3 = 0x5a;
    msg_eth_out->eth_header.startFlag4 = 0xa5;
    msg_eth_out->eth_header.frameType = 3;
    msg_eth_out->eth_header.count = 1; /* rolling counter */
    msg_eth_out->eth_header.length = 24; /* data length,include id ext*/
    clock_gettime(CLOCK_REALTIME, &sys_time);
    sys_time.tv_sec = sys_time.tv_sec*1000 + sys_time.tv_nsec/1000000;
    printf("time sec:%ld\n", sys_time.tv_sec);
    memcpy(msg_eth_out->timestamp, &sys_time.tv_sec, 8);
    msg_eth_out->id = 1;
    msg_eth_out->frametype = 0;
    msg_eth_out->can_channel_id = 1;
    msg_eth_out->data = 0x0102030405060708u;
    msg_eth_out->endFlag0 = 0x0a;
    msg_eth_out->endFlag1 = 0x0a;
    msg_eth_out->endFlag2 = 0x09;
    msg_eth_out->endFlag3 = 0x09;
    for(int i = 0; i < msg_eth_out->eth_header.length + 10; i++)
    {
        (msg_eth_out->crc) += msg_ptr[i];
    }
    pack_data->data_num = sizeof(msg_eth);
    memcpy(data, msg_eth_out, pack_data->data_num);
}
static void send_msg(char *target, uint8_t *data, struct pack_info *pack_data)
{
    int ret = 0;
    int count = 0;
    int send_number = 10;
    while(send_number--)
    {
        uint8_t *data_ptr = data;
        printf("*********************************************\n");
        ret = canSendMsgRaw(target, data, pack_data);
        if (!ret) {
            if (count++ > 10) break;
        }
        printf("target: %s size: %d send ret: %d\n", target, pack_data->data_num, ret);
        for (int i = 0; i < pack_data->data_num; i++)
        {
            printf("0x%02x ", *data_ptr);
            if ((i+1) % 16 == 0 || (i+1) == pack_data->data_num)
                printf("\n");
            data_ptr++;
        }
        usleep(20000);
    }
}
int get_raw_data(char *target)
{
    int ret = 0;
    struct pack_info pack;
    pack.length = MAX_RX_BUF_SIZE;
    ret = canInit();
    if (ret < 0)
    {
        printf("INIT ERROR!\n");
        return ret;
    }
    while(1)
    {
        uint8_t *rx_buf = malloc(MAX_RX_BUF_SIZE);
        if (rx_buf == NULL)  //分配内存失败
        {
            printf("malloc memory fail!\n");
            return -1;
        }
        memset(rx_buf, 0, MAX_RX_BUF_SIZE);  // 将内存空间清零
        canRecvMsgRaw(target, rx_buf, &pack);
        printf("*********************************************\n");
        printf("[%s] [pack]length: %u timestamp: %ld\n", target, pack.data_num, pack.soc_ts);
        uint8_t *rx = (uint8_t *)rx_buf;
        for (int i = 0; i < pack.data_num; i++)
        {
            printf("0x%02x ", *rx);
            rx++;
            if ((i+1) % 16 == 0 || i == pack.data_num-1)
                printf("\n");
        }
        free(rx_buf);
    }
    canDeInit();
    return 0;
}
int get_frame_data(char *target)
{
    int ret = 0;
    struct pack_info pack;
    pack.length = MAX_RX_BUF_SIZE / sizeof(struct canframe);
    int frames_nums = 0;
    int pack_nums = 0;
    int sum = 0;
    uint8_t channel_id;
    rx_data_buf test_buf[64];

    while(1)
    {
        struct canframe *frame = malloc(MAX_RX_BUF_SIZE);
        if (frame == NULL)  //分配内存失败
        {
            printf("malloc memory fail!\n");
            break;
        }
        memset(frame, 0, MAX_RX_BUF_SIZE);  // 将内存空间清零
        canRecvMsgFrame(target, frame, &pack);
        frames_nums += pack.data_num;
        pack_nums ++;
        // printf("*********************************************\n");
        // printf("[%s] [pack]length: %u soc_ts: %ld mcu_ts: %ld\n", test_params->target, pack.data_num, pack.soc_ts, pack.mcu_ts);
        struct canframe *frame_1 = frame;
        channel_id = frame_1->can_channel;
        free(frame);
    }
    printf("Recv end,recv frame total:%d, recv pack total:%d \n", frames_nums, pack_nums);
    return ret;
}
void *recv_frame_data(void *arg)
{
    test_param *test_params = (test_param *)arg;
    int ret = 0;
    struct pack_info pack;
    pack.length = MAX_RX_BUF_SIZE / sizeof(struct canframe);
    time_t start_time = time(NULL); // 获取程序开始运行时的时间
    time_t end_time;
    int seconds_running = 0;
    int frames_nums = 0;
    int pack_nums = 0;
    int sum = 0;
    uint8_t channel_id;
    void *rets = NULL;
    rx_data_buf test_buf[66];
    int test_size = 0;
    uint8_t crc_sum = 0;

    if (strcmp(test_params->target, "chassis") == 0) {
	memcpy(test_buf, chassis_buf, CHASSIS_RX_SIZE);
        test_size = CHASSIS_RX_SIZE;
    } else if (strcmp(test_params->target, "radar") == 0) {
        memcpy(test_buf, radar_buf, RADAR_RX_SIZE);
        test_size = RADAR_RX_SIZE;
    } else if (strcmp(test_params->target, "bdcan2") == 0) {
	printf("bdcan2\r\n");
	for (int i = 0; i < BDCAN2_RX_SIZE; i++) {
            test_buf[i].can_id = BDCAN2_buf[i].can_id;
            test_buf[i].rolling_counter = BDCAN2_buf[i].rolling_counter;
        }
	test_size = BDCAN2_RX_SIZE;
    } else if (strcmp(test_params->target, "rdcan1") == 0) {
	printf("rdcan1\r\n");
	for (int i = 0; i < RDCAN1_RX_SIZE; i++) {
            test_buf[i].can_id = RDCAN1_buf[i].can_id;
            test_buf[i].rolling_counter = RDCAN1_buf[i].rolling_counter;
        }
        test_size = RDCAN1_RX_SIZE;
    } else if (strcmp(test_params->target, "rdcan2") == 0) {
	printf("rdcan2\r\n");
	for (int i = 0; i < RDCAN2_RX_SIZE; i++) {
	    test_buf[i].can_id = RDCAN2_buf[i].can_id;
	    test_buf[i].rolling_counter = RDCAN2_buf[i].rolling_counter;
	}
        test_size = RDCAN2_RX_SIZE;
    } else if (strcmp(test_params->target, "chcan1") == 0) {
	printf("chcan1\r\n");
	for (int i = 0; i < CHCAN1_RX_SIZE; i++) {
            test_buf[i].can_id = CHCAN1_buf[i].can_id;
            test_buf[i].rolling_counter = CHCAN1_buf[i].rolling_counter;
        }
        test_size = CHCAN1_RX_SIZE;
    } else if (strcmp(test_params->target, "chcan2") == 0) {
	printf("chcan2\r\n");
	for (int i = 0; i < CHCAN2_RX_SIZE; i++) {
            test_buf[i].can_id = CHCAN2_buf[i].can_id;
            test_buf[i].rolling_counter = CHCAN2_buf[i].rolling_counter;
        }
        test_size = CHCAN2_RX_SIZE;
    } else if (strcmp(test_params->target, "bdcan1") == 0) {
	printf("bdcan1\r\n");
	for (int i = 0; i < BDCAN1_RX_SIZE; i++) {
            test_buf[i].can_id = BDCAN1_buf[i].can_id;
            test_buf[i].rolling_counter = BDCAN1_buf[i].rolling_counter;
        }
        test_size = BDCAN1_RX_SIZE;
    } else if (strcmp(test_params->target, "ecan") == 0) {
	printf("ecan\r\n");
	for (int i = 0; i < ECAN_RX_SIZE; i++) {
            test_buf[i].can_id = ECAN_buf[i].can_id;
            test_buf[i].rolling_counter = ECAN_buf[i].rolling_counter;
        }
        test_size = ECAN_RX_SIZE;
    } else if (strcmp(test_params->target, "ican") == 0) {
	printf("ican\r\n");
	for (int i = 0; i < ICAN_RX_SIZE; i++) {
            test_buf[i].can_id = ICAN_buf[i].can_id;
            test_buf[i].rolling_counter = ICAN_buf[i].rolling_counter;
        }
        test_size = ICAN_RX_SIZE;
    }

    while(1)
    {
        struct canframe *frame = malloc(MAX_RX_BUF_SIZE);
        if (frame == NULL)  //分配内存失败
        {
            printf("malloc memory fail!\n");
            break;
        }
        memset(frame, 0, MAX_RX_BUF_SIZE);  // 将内存空间清零
        canRecvMsgFrame(test_params->target, frame, &pack);
        frames_nums += pack.data_num;
        pack_nums ++;
        // printf("*********************************************\n");
        // printf("[%s] [pack]length: %u soc_ts: %ld mcu_ts: %ld\n", test_params->target, pack.data_num, pack.soc_ts, pack.mcu_ts);
        struct canframe *frame_1 = frame;
	channel_id = frame_1->can_channel;
	for (int i = 0; i < pack.data_num; i++) {
	    for (int j = 0; j < test_size; j++) {
                if ((frame_1[i].canid & 0xFFFF) != test_buf[j].can_id) {
			//printf("canid:0x%x, canid:0x%x \n", frame_1[i].canid & 0xFFFF, test_buf[j].can_id);
			continue;
		}
		//printf("======frame canid:0x%x, rolling counter:%u\n", frame_1[i].canid, frame_1[i].data[0]);
                //printf("buf canid:0x%x, rolling counter:%u\n", test_buf[j].can_id, test_buf[j].rolling_counter);
                if (test_buf[j].rolling_counter == 0xFF) {
                    test_buf[j].rolling_counter = frame_1[i].data[0];
                } else {
                    if ((test_buf[j].rolling_counter + 1) % 16 != frame_1[i].data[0]) {
                        printf("ERROR: canid:0x%x rolling counter check fail, actual:%u, last:%u \r\n", frame_1[i].canid, frame_1[i].data[0], test_buf[j].rolling_counter);
                    }
                    test_buf[j].rolling_counter = frame_1[i].data[0];
                }
		for (int c = 0; c < 7; c++) {
		    crc_sum += frame_1[i].data[c];
		}
		/*if (crc_sum != frame_1[i].data[7]) {
		    printf("ERROR: canid:0x%x crc check fail, actual:%u, expected:%u \r\n", frame_1[i].canid, crc_sum, frame_1[i].data[7]);
		}*/
	    }
	    //printf("canid:0x%x, rolling counter:%u\r\n", frame_1[i].canid, frame_1[i].data[0]);
	}
        free(frame);
        end_time = time(NULL);
        seconds_running = difftime(end_time, start_time);
        if (seconds_running >= test_params->loop_num * 60) {
            printf("%s recv process have been running %d minutes, test end\n", test_params->target, seconds_running / 60);
            break;
        }
        
        if (sum % 1000 == 0) {
            printf("channel %u process still recving, Now package total: %d frame total: %d \n", channel_id, pack_nums, frames_nums);
        }
        sum++;
    }
    printf("Recv end,recv frame total:%d, recv pack total:%d \n", frames_nums, pack_nums);
    return rets;
}
int set_frame_data(char *target, int test_num)
{
    int ret = 0;
    struct pack_info pack = {0};
    struct timeval tv;
    uint8_t frame_cnt = 0;
    int32_t send_number = test_num;
    uint32_t delay = 10; // ms
    struct canframe frame[2] = {0};
    uint32_t frame_num = sizeof(frame) / sizeof(struct canframe);
    uint32_t canid = 0;    // 2: use can channel number
    uint32_t package_total = 0;
    uint32_t frame_total = 0;
    ret = canInit();
    if(ret < 0) {
        printf("INIT ERROR!\n");
        return ret;
    }
    if (strcmp(target, "chassis") == 0) {
        canid = 4;
    } else if (strcmp(target, "radar") == 0) {
        canid = 6;
    } else if (strcmp(target, "FC_Radar") == 0) {
        canid = 7;
    } else if (strcmp(target, "RC_Radar") == 0) {
        canid = 8;
    }
    pack.data_num = frame_num;
    pack.length = pack.data_num;
    while((send_number == -1) || send_number--) {
        printf("*********************************************\n");
        for (uint32_t i = 0; i < pack.data_num; i++) {
            gettimeofday(&tv, NULL);
            frame[i].time_stamp = (tv.tv_sec * 1000000 + tv.tv_usec) / 1000;
            frame[i].canid = BSWAP_32((i / (sizeof(canid) / sizeof(uint32_t))) + 1);
            frame[i].count = frame_cnt++;
            // frame[i].can_channel = (i % (sizeof(canid) / sizeof(uint32_t))) + 1;
            frame[i].can_channel = canid;
            // frame[i].canid =  canid[frame[i].can_channel - 1]++;
            frame[i].len = 8;
            frame[i].can_type = (frame[i].len == 8) ? 0 : 1;    // 0: 8, 1: 64
            memset(frame[i].data, 0xff, frame[i].len);
            *(uint64_t *)(frame[i].data) = frame[i].time_stamp;
            printf("[canhal_send] [%s] [canframe] canid:0x%08x  timestamp:%ld count:%02x can_type:%d can_channel:%02x len:%02x \n",
                    target, frame[i].canid, frame[i].time_stamp, frame[i].count, frame[i].can_type,
                    frame[i].can_channel, frame[i].len);
            // printf("[pack_info] [soc_ts:%ld]");
            printf("    data:");
            for (uint32_t j = 0; j < frame[i].len; j++) {
                printf("%02x ", frame[i].data[j]);
                if ((j + 1) % 20 == 0) {
                    printf("\n         ");
                }
            }
            printf("\n");
            frame_total++;
        }
        package_total++;
        ret = canSendMsgFrame(target, frame, &pack);
        if (ret < 0) {
            printf("canSendMsgFrame failed ret: %d\n", ret);
        }
        printf("target: %s size: %d send ret: %d\n", target, pack.data_num, ret);
        printf("Now send package total: %d frame total: %d\n", package_total, frame_total);
        usleep(delay * 1000);
    }
    canDeInit();
    return 0;
}
void *send_frame_data(void *arg)
{
    int ret = 0;
    test_param *test_params = (test_param *)arg;
    struct pack_info pack = {0};
    struct timeval tv;
    uint8_t frame_cnt[7] = {0,0,0,0,0,0,0};
    uint8_t frame_rc[7] = {0,0,0,0,0,0,0};
    uint8_t Can_au8Sdu8bytes[64U] = { 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa };
    int32_t test_time = test_params->loop_num;
    uint32_t delay = 10; // ms
    struct canframe frame[7];
    // uint32_t frame_num = sizeof(frame) / sizeof(struct canframe);
    uint32_t frame_num = 7;
    uint32_t canid = 0;    // 2: use can channel number
    uint32_t package_total = 0;
    uint32_t frame_total = 0;
    int all_frame_num = 0;
    time_t start_time = time(NULL); // 获取程序开始运行时的时间
    time_t end_time, test_time_1, test_time_2;
    int seconds_running, sum = 0;
    void *rets = NULL;

    if (strcmp(test_params->target, "chassis") == 0) {
        canid = 4;
    } else if (strcmp(test_params->target, "radar") == 0) {
        canid = 6;
    } else if (strcmp(test_params->target, "FC_Radar") == 0) {
        canid = 7;
    } else if (strcmp(test_params->target, "RC_Radar") == 0) {
        canid = 8;
    }
    pack.data_num = frame_num;
    pack.length = pack.data_num;
    while(1) {
        //printf("*********************************************\n");
        for (uint32_t i = 0; i < pack.data_num; i++) {
            gettimeofday(&tv, NULL);
            frame[i].time_stamp = (tv.tv_sec * 1000000 + tv.tv_usec) / 1000;
            frame[i].canid = BSWAP_32(0x131 + i);
            frame[i].count = frame_cnt[i];
            frame[i].can_channel = canid;
            if (i < 4) {
                frame[i].len = 8;
            } else {
                frame[i].len = 64;
            }
            frame[i].can_type = (frame[i].len == 8) ? 0 : 1;    // 0: 8, 1: 64

            memcpy(frame[i].data, Can_au8Sdu8bytes, frame[i].len);
            //rolling counter
            if (frame_rc[i] > 15) {
                frame_rc[i] = 0;
            }
            frame[i].data[0] = frame_rc[i];
            //crc
            frame[i].data[7] = 0;
            for (int j = 0; j < 7; j++) {
                frame[i].data[7] += frame[i].data[j];
            }
            //memset(frame[i].data, 0xff, frame[i].len);
            //*(uint64_t *)(frame[i].data) = frame[i].time_stamp;
            //frame[i].data[frame[i].len - 1] = frame[i].count;
            // printf("[canhal_send] [%s] [canframe] canid:0x%08x  timestamp:%ld count:%02x can_type:%d can_channel:%02x len:%02x \n",
            //         test_params->target, frame[i].canid, frame[i].time_stamp, frame[i].count, frame[i].can_type,
            //         frame[i].can_channel, frame[i].len);
            // printf("[pack_info] [soc_ts:%ld]");
            // printf("    data:");
            // for (uint32_t j = 0; j < frame[i].len; j++) {
            //     printf("%02x ", frame[i].data[j]);
            //     if ((j + 1) % 20 == 0) {
            //         printf("\n         ");
            //     }
            // }
            // printf("\n");
            frame_total++;
            frame_cnt[i]++;
            frame_rc[i]++;
        }
        package_total++;
        test_time_1 = time(NULL);
        ret = canSendMsgFrame(test_params->target, &frame[0], &pack);
        if (ret < 0) {
            printf("canSendMsgFrame failed ret: %d\n", ret);
        }
        test_time_2 = time(NULL);
        // printf("ts_2 - ts_1 diff: %d \n", difftime(end_time, start_time));
        // printf("target: %s size: %d send ret: %d\n", test_params->target, pack.data_num, ret);
        // printf("Now send package total: %d frame total: %d test time: %dm\n", package_total, frame_total, seconds_running / 60);
        end_time = time(NULL);
        seconds_running = difftime(end_time, start_time);
        if (seconds_running >= test_time * 60) {
            printf("%s send process have been running %d minutes, test end\n", test_params->target, seconds_running / 60);
            break;
        }
        usleep(delay * 1000);
        if (sum % 1000 == 0) {
            printf("process still sending, Now package total: %d frame total: %d\n", package_total, frame_total);
        }
        sum++;
    }
    printf("Send end, send package total: %d frame total: %d test time: %dm\n", package_total, frame_total, seconds_running / 60);

    return rets;
}
int send_raw_data(char *target)
{
    int ret = 0;
    uint8_t data[TX_BUF_SIZE] = {0};
    struct pack_info pack = {0};
    int eth_flag = 0;
    ret = canInit();
    if(ret < 0)
    {
        printf("INIT ERROR!\n");
        return ret;
    }
    printf("data channel is ipcf\n");
    msg_eth_out = (msg_eth *)malloc(sizeof(msg_eth));
    eth_flag = 1;
    pack_eth_msg(target, &data[0], &pack);
    send_msg(target, &data[0], &pack);
    canDeInit();
    free(msg_eth_out);
    return 0;
}
static void pack_config_msg(char *target, Can_Config_Filter_Type *filter, struct pack_info *pack_data) {
    printf("pack_msg");
    int ret = 0;
    int count = 0;
    uint16_t length;
    uint8_t channel_id;
    uint8_t verbose = 0;
    uint8_t check_sum = 0;
    uint8_t filter_num = 5;
    uint32_t filter_id[10];
    uint32_t filter_index = 0x266;
    for (int i = 0; i < filter_num; i++) {
        filter_id[i] = filter_index;
        filter_index++;
    }
/* can4 confilter canid */
    channel_id = 4;
    length = 4 + filter_num * 4;
    uint8_t offset = 0;
    uint8_t *index_ptr = (uint8_t *)filter;
    memcpy(index_ptr + offset, &length, 2);
    offset += 4;
    memcpy(index_ptr + offset, &channel_id, 1);
    offset += 1;
    memcpy(index_ptr + offset, &verbose, 1);
    offset += 1;
    memcpy(index_ptr + offset, &check_sum, 1);
    offset += 1;
    memcpy(index_ptr + offset, &filter_num, 1);
    offset += 1;
    memcpy(index_ptr + offset, &filter_id, 4 * filter_num);
    offset += filter_num * 4;
/* can6 confilter canid */
    channel_id = 6;
    length = 4 + filter_num * 4;
    memcpy(index_ptr + offset, &length, 2);
    offset += 4;
    memcpy(index_ptr + offset, &channel_id, 1);
    offset += 1;
    memcpy(index_ptr + offset, &verbose, 1);
    offset += 1;
    memcpy(index_ptr + offset, &check_sum, 1);
    offset += 1;
    memcpy(index_ptr + offset, &filter_num, 1);
    offset += 1;
    memcpy(index_ptr + offset, &filter_id, 4 * filter_num);
    offset += filter_num * 4;
    pack_data->data_num = offset;
    pack_data->length = sizeof(pack_data);
}
static void send_config_msg(char *target, Can_Config_Filter_Type *filter, struct pack_info pack_data)
{
    int ret = 0;
    int count = 0;
    int send_number = 1;
    while(send_number--)
    {
        uint8_t *data_ptr = (uint8_t *)filter;
        printf("*********************************************\n");
        printf("filter data_channel: %u, data_verbose:%u, data_reserved:%u, data_filter_num:%u\r\n", filter->data.can_channel, filter->data.verbose, filter->data.reserved,
        filter->data.filter_num);
        // printf("pack data:");
        if (pack_data.data_num == 0 || sizeof(pack_data) == 0) {
            printf("user111 cache is null \r\n");
        }
        ret = canSendMsgConfig(target, filter, &pack_data);
        if (ret < 0) {
            printf("Send raw data error, ret:%d \r\n", ret);
            break;
        }
        for (int i = 0; i < pack_data.data_num; i++)
        {
            printf("0x%02x ", *data_ptr);
            if ((i+1) % 16 == 0 || (i+1) == pack_data.data_num)
                printf("\n");
            data_ptr++;
        }
        usleep(20000);
    }
}
int send_config_data(char *target)
{
    int ret = 0;
    Can_Config_Filter_Type filter[10];
    struct pack_info pack = {0};
    int spi_flag = 0;
    int eth_flag = 0;
    ret = canInit();
    if(ret < 0)
    {
        printf("INIT ERROR!\n");
        return ret;
    }
    pack_config_msg(target, &filter[0], &pack);
    send_config_msg(target, &filter[0], pack);
    canDeInit();
    return 0;
}
int main(int argc, char *argv[])
{
    int ret = 0;
    char target[16] = {0};
    char action[16] = {0};
    int test_num = 1;
    pthread_t readThread;
    pthread_t writeThread;
    test_param test_params;
    if (argc < 3) {
        help_info(argv[0]);
        return 0;
    }
    strcpy(target, argv[1]);
    strcpy(action, argv[2]);
    if (argv[3] != NULL) {
        test_num = atoi(argv[3]);
    }
    test_params.target = target;
    test_params.loop_num = test_num;

    if(strcmp(action, "recv_frame") == 0) {
        ret = canInit();
        if(ret < 0) {
             printf("INIT ERROR!\n");
            return ret;
        }
        if(pthread_create(&readThread, NULL, recv_frame_data, &test_params) != 0) {
            printf("Failed to create read thread\n");
            return 1;
        }
        pthread_join(readThread, NULL);
        canDeInit();
        //ret = get_frame_data(target);
    } else if(strcmp(action, "recv_raw") == 0) {
        ret = get_raw_data(target);
    } else if(strcmp(action, "send_frame") == 0) {
        ret = canInit();
        if(ret < 0) {
            printf("INIT ERROR!\n");
            return ret;
        }
        if(pthread_create(&writeThread, NULL, send_frame_data, &test_params) != 0) {
            printf("Failed to create write thread\n");
            return 1;
        }
        pthread_join(writeThread, NULL);
        canDeInit();
        //ret = set_frame_data(target, test_num);
    } else if(strcmp(action, "send_raw") == 0) {
        ret = send_raw_data(target);
    } else if (strcmp(action, "send_config") == 0) {
        ret = send_config_data(target);
    } else if (strcmp(action, "all") == 0) {
        ret = canInit();
        if(ret < 0) {
            printf("INIT ERROR!\n");
            return ret;
        }
        if(pthread_create(&readThread, NULL, recv_frame_data, &test_params) != 0) {
            printf("Failed to create read thread\n");
            return 1;
        }
        if(pthread_create(&writeThread, NULL, send_frame_data, &test_params) != 0) {
            printf("Failed to create write thread\n");
            return 1;
        }
        pthread_join(readThread, NULL);
        pthread_join(writeThread, NULL);
        canDeInit();
    } else {
        printf("unsupport test action! \n");
    }
    return ret;
}

