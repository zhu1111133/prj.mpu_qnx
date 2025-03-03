#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <iostream>
#include <sys/mman.h>
#include "gtest/gtest.h"
#include "hb_ipcfhal_interface.h"
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include <hbmem.h>
#include <getopt.h>
#include "ipcf_hal_errno.h"
#include <fstream>
#include "nlohmann_json/json.hpp"
#include "common_log.h"
#include "ipcf_func.h"
/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define IPC_TAG "ipcf"
#define START (0xA1)
#define END (0xA2)
#define CLOCKFD 3
#define FD_TO_CLOCKID(fd)   ((clockid_t) ((((unsigned int) ~fd) << 3) | CLOCKFD))
#define CLOCKID_TO_FD(clk)  ((unsigned int) ~((clk) >> 3))
#define TIMEOUT_SECONDS 20  // 设置超时时间为5秒

using json = nlohmann::json;


/******************************************************************************/
/*---------------------------- Local variables  ------------------------------*/
/******************************************************************************/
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

/******************************************************************************/
/*---------------------------- Global variables  -----------------------------*/
/******************************************************************************/
volatile struct cmd_json *cmd_json_arr;

struct thread_info thread_info_arr[64] = {0};

uint64_t SendTotalCnt[8][8] = {{0}};
uint64_t RecvTotalCnt[8][8] = {{0}};
uint64_t SendErrorCnt[8][8] = {{0}};
uint64_t RecvErrorCnt[8][8] = {{0}};

hb_mem_common_buf_t send_buf[64] = {0};
hb_mem_common_buf_t recv_buf[64] = {0};

uint8_t config_num = 0;;
/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/


/******************************************************************************/
/*---------------------------- CtlBuf Function -------------------------------*/
/******************************************************************************/
void init_buf(uint32_t config_num){
    uint64_t max_size = 8192;
    hb_mem_module_open();
    for(uint32_t i = 0; i < config_num; i++){
        hb_mem_alloc_com_buf(max_size, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &send_buf[i]);
        hb_mem_alloc_com_buf(max_size, HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN, &recv_buf[i]);
        for(uint64_t j = 0; j < max_size; j++){
            send_buf[i].virt_addr[j] = rand()%255;
        }
    }
}
void deinit_buf(uint32_t config_num){
    for(uint32_t i = 0; i < config_num; i++){
        if (send_buf[i].virt_addr != NULL)
        {
            hb_mem_free_buf(send_buf[i].fd);
        }

        if (recv_buf[i].virt_addr != NULL)
        {
            hb_mem_free_buf(recv_buf[i].fd);
        }


    }
    hb_mem_module_close();

}

int8_t parse_json(const char* json_file){
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    char buf[64];
	if (fd < 0) {
        perror("open");
        return -1;
    }

    cmd_json_arr = (struct cmd_json *)mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0xCDC0000);

    // 打开文件
    // std::ifstream inputFile("8ins8chn.json");
    std::ifstream inputFile(json_file);
    if (!inputFile.is_open()) {
        std::cerr << "Unable to open file." << std::endl;
        return 1;
    }

    // 解析JSON
    json configData;
    inputFile >> configData;  // 读取文件内容到JSON对象
    config_num = configData["config_num"];

    for(uint8_t i = 0; i < config_num; i++){
        std::string configName = "config_" + std::to_string(i);
        cmd_json_arr[i].config_num = config_num;
        std::string str_chanName = configData[configName]["chanName"];
        strncpy(buf, str_chanName.c_str(), 64);
        for (int j = 0; j < 64; j+=4) {
            *(uint32_t*)(cmd_json_arr[i].chanName+j) = *(uint32_t*)(buf+j);
        }
        cmd_json_arr[i].instanceID = configData[configName]["instanceID"];
        cmd_json_arr[i].chanID = configData[configName]["chanID"];
        cmd_json_arr[i].cpu_send_size = configData[configName]["cpu_send_size"];
        cmd_json_arr[i].mcu_send_size = configData[configName]["mcu_send_size"];
        cmd_json_arr[i].cpu_send_num = configData[configName]["cpu_send_num"];
        cmd_json_arr[i].mcu_send_num = configData[configName]["mcu_send_num"];
        cmd_json_arr[i].send_delay = configData[configName]["send_delay"];
        cmd_json_arr[i].test_per = configData[configName]["test_per"];
        cmd_json_arr[i].use_irq = configData[configName]["use_irq"];
        cmd_json_arr[i].use_mdma = configData[configName]["use_mdma"];
        std::string str_tmp;
        str_tmp = configData[configName]["cpu_recv_status"];
        cmd_json_arr[i].cpu_recv_status = strtoul(str_tmp.c_str(), NULL, 16);

        str_tmp = configData[configName]["mcu_recv_status"];
        cmd_json_arr[i].mcu_recv_status = strtoul(str_tmp.c_str(), NULL, 16);
        cmd_json_arr[i].coreID = configData[configName]["coreID"];
        cmd_json_arr[i].once_num = configData[configName]["once_num"];
        cmd_json_arr[i].mcu_sendTimeout = configData[configName]["mcu_sendTimeout"];
    }
    return 0;
}
//mcu同一channel不能在同一个核上跑？
void checkcoreID(){

}
/******************************************************************************/
/*----------------------------Get Time Function -------------------------------*/
/******************************************************************************/
timespec phc_open(const char *phc)
{
    clockid_t clkid;
    struct timespec ts;
    struct timex tx;
    int fd;

    memset(&tx, 0, sizeof(tx));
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
	close(fd);
    return ts;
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

/******************************************************************************/
/*---------------------------- CRC Function -------------------------------*/
/******************************************************************************/


void send_rollingCounter_CRC(uint8_t *buf, size_t size, uint32_t rollingCnt)
{
	uint32_t *buff = (uint32_t *)buf;
	uint32_t *buff_rollcnt = (uint32_t *)&buf[size -4];
	buff[0]=rollingCnt;
	buff_rollcnt[0]=rollingCnt;
	// printf("buf[0]=%d, buff_rollcnt[0]=%d\r\n", buff[0], buff_rollcnt[0]);
	timespec tv = phc_open("/dev/hrtc0");
	writeCurTimeToBuf(buf, tv);
    if(rollingCnt == 1){
		buff[12]=0xffaabb;
	}else if (rollingCnt == 2){
		buff[12]=12;
	}
	return;

}
int32_t check_recv_rollingCounter_CRC(uint8_t *buff, size_t size, uint32_t rollingCnt)
{
    if(size <= 4 || size > 8192){
        test_err(IPC_TAG,"size=%ld is err!!!\r\n", size);
        return -1;
    }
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



/******************************************************************************/
/*---------------------------- Send Recv Function -------------------------------*/
/******************************************************************************/
void send_thread(void *arg){
    uint32_t ret = 0;
    thread_info thread_arg = *(thread_info *)arg;
    uint8_t pthreadID = thread_arg.pthreadID;
    ipcfhal_chan_t channel = thread_arg.channel;
    uint8_t ins_id = cmd_json_arr[pthreadID].instanceID;
    uint8_t chan_id = cmd_json_arr[pthreadID].chanID;
    uint32_t size = cmd_json_arr[pthreadID].cpu_send_size;
    for(uint64_t i = 0; i < cmd_json_arr[pthreadID].cpu_send_num; i++)
    {
        time_t start_time = time(NULL);  // 记录当前时间
        while(1){

            //printf("[%d][%d] mcu_recv_status = 0x%lx\r\n", ins_id, chan_id, cmd_json_arr[pthreadID].mcu_recv_status);
            if(cmd_json_arr[pthreadID].mcu_recv_status == START){
                cmd_json_arr[pthreadID].mcu_recv_status = END;
                for (uint8_t j = 0; j < cmd_json_arr[pthreadID].once_num; j++)
                {
                    //printf("[%d][%d]=======================j = %d, once_num = %d\r\n",ins_id, chan_id, j, cmd_json_arr[pthreadID].once_num);
                    send_rollingCounter_CRC(send_buf[pthreadID].virt_addr,size, SendTotalCnt[ins_id][chan_id]+1);
                    ret=hb_ipcfhal_send(send_buf[pthreadID].virt_addr, size, &channel);
                    if (ret != size){
                        SendErrorCnt[ins_id][chan_id] += 1;
                        printf("Error:Send error,ret =%d, ins_id=%d, chan_id=%d, SendErrorCnt = %ld, errframeID = %ld \r\n", ret, ins_id, chan_id,SendErrorCnt[ins_id][chan_id], SendTotalCnt[ins_id][chan_id]+1);

                    }else{
                        SendTotalCnt[ins_id][chan_id] += 1;
                        printf("Info:send OK, [%d][%d],  size=%d, SendTotalCnt=%ld\r\n", ins_id, chan_id, size, SendTotalCnt[ins_id][chan_id]);

                    }
                }
                break;
                //usleep(cmd_json_arr[pthreadID].send_delay);
            }else if (difftime(time(NULL), start_time) > TIMEOUT_SECONDS) {// 先检查超时
                printf("Error: Operation timed out after %d seconds.\n", TIMEOUT_SECONDS);
                break;  // 超时，跳出循环
            }
        }


    }

    while(1)
    {
        if(cmd_json_arr[pthreadID].mcu_recv_status == START)
            break;
        else
        {
            sleep(1);
        }
    }

    //同时收发时要在所有的线程退出再deinit
	//ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);

}

void recv_thread(void *arg){
    int32_t ret = 0;
    thread_info thread_arg = *(thread_info *)arg;
    uint8_t pthreadID = thread_arg.pthreadID;
    ipcfhal_chan_t channel = thread_arg.channel;
	uint8_t ins_id = cmd_json_arr[pthreadID].instanceID;
    uint8_t chan_id= cmd_json_arr[pthreadID].chanID;
	for(uint64_t i = 0; i < cmd_json_arr[pthreadID].mcu_send_num; i++)
    {

        cmd_json_arr[pthreadID].cpu_recv_status = START;
        for(uint8_t j = 0; j < cmd_json_arr[pthreadID].once_num; j++){
            ret = hb_ipcfhal_recv(recv_buf[pthreadID].virt_addr, 8192, 500000000, &channel);
            if (ret < 0){
                printf("Error:hb_ipcfhal_recv err, [%d][%d],ret=%d,  RecvErrorCnt=%ld\r\n", ins_id, chan_id, ret,  RecvErrorCnt[ins_id][chan_id]);
                RecvErrorCnt[ins_id][chan_id] += 1;

            }else{

                if(cmd_json_arr[pthreadID].test_per == 1){
                    timespec acore_time = phc_open("/dev/hrtc0");
                    timespec mcu_time = readCurTimeFromBuf(recv_buf[pthreadID].virt_addr);
                    get_performance_time(acore_time, mcu_time);
                }
                RecvTotalCnt[ins_id][chan_id] += 1;
                //printf("recv size = %d, RecvTotalCnt[%d][%d] = %ld\r\n",ret, ins_id, chan_id, RecvTotalCnt[ins_id][chan_id]);
                ret = check_recv_rollingCounter_CRC(recv_buf[pthreadID].virt_addr, ret, RecvTotalCnt[ins_id][chan_id]);
                if (ret != 0){
                    RecvErrorCnt[ins_id][chan_id] += 1;
                    printf("Error:Crc check error,ret=%d, CrcErrorCnt=%ld, RecvTotalCnt=%ld \r\n", ret, RecvErrorCnt[ins_id][chan_id], RecvTotalCnt[ins_id][chan_id]);

                }
                else
                {
                    printf("Crc check ok,ins_id %d chan_id %d,  RecvTotalCnt=%ld \r\n", ins_id,chan_id,  RecvTotalCnt[ins_id][chan_id]);
                }
            }
        }
	}


	//ASSERT_EQ(hb_ipcfhal_deinit(&channel),0);
}



