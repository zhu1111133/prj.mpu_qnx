//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

/**
 * @file can_config.cpp
 * @author hongxiao.liang <hongxiao.liang@horizon.ai>
 * @brief can channel configuration send to mcu
 *
 * 
 * @version 1.0
 * @date 2023.07.26
 */
/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
extern "C" {
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <getopt.h>
#include <linux/spi/spidev.h>
#include <linux/types.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
}
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <sys/stat.h>

#include "spihal/hb_spi_hal.h"
#include "json/json.h"  //< c++ json
#include "can_config_log.h"

#define MCU_REPLY_SOC_TYPE 0x0205
#define MCU_REPLY_SOC_SUBTYPE 0x0001
#define CANDEV_NUM_MIN 0
#define CANDEV_NUM_MAX 16          /* Max can channel number */
#define CAN_DBAUD_0  1000000
#define CAN_BAUD_0   500000
#define CAN_DBAUD_1  2000000
#define CAN_BAUD_1   500000
#define CAN_DBAUD_2  2000000
#define CAN_BAUD_2   1000000
#define CAN_DBAUD_3  5000000
#define CAN_BAUD_3   1000000
#define CAN_TRANS_CHANNELS_MAX 8   /* Max number of can channels transmitted using one protocol, such as eth */
#define CAN_TRANS_NUM 5            /* Max transmit proto types */
#define CAN_FILTERID_SIZE 128      /* Max can filter id size in one can channel */
#define MESSAGE_INIT_SIZE 128
#define MESSAGE_SIZE 1024

/**
 * @brief 通过spi发送can通道配置的协议格式如下：
 * spi头：
 * [uint16] type            [uint16] length
 * [uint32] protocol_id
 * [uint8] timestamp[8]     [uint16] subtype   [uint8] unused[2]
 * 
 * 数据段 1：(通道波特率)
 * [uint16] magic_id       [uint8] pack_num    [uint8] checksum8 
 * [uint8] controller_id   [uint8] config_id   [uint8] reversed[2]
 * ...
 * 
 * 数据段 2：(转发配置、时间戳类型)
 * [uint16] magic_id       [uint8] pack_num    [uint8] checksum8 
 * [uint8] channel_config[8]   
 * [uint8] link_protocol   [uint8] version     [uint8] tstamp_type  [uint8] pack_cycle   
 * [uint8] send_cycle      [uint8] reversed[3] 
 * ...
 * 
 * 数据段 3：(过滤器配置)
 * [uint16] magic_id       [uint8] pack_num    [uint8] checksum8 
 * [uint16] length         [uint8] reversed[2]   
 * [uint8] can_channel     [uint8] verbose     [uint8] checksum      [uint8] filter_num    
 * [uint32] filter_id[1-127]
 * ...
 * 
 */


/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/**
 * @struct MsgGeneral_st
 * @brief Define the descriptor of SPI message protocol stack.
 * The SPI protocol stack specifies the communication protocol between Matser
 * and Slave, and the development of the protocol requires cooperation between
 * both parties. For more information, users can refer to the communication
 * protocol documentation.
 * Note: Based on development requirements, MsgGeneral_st size <= 4KB.
 * @param header: Message Header
 * @param MsgData_un: Message data union.
 */
struct MsgGeneral_st {
  struct MsgHeader_st {
    uint16_t type;
    /**<
     * Message function ID. type or type&sub_type have agreed on what business
     * data is being transmitted between SPI Master and Slave.
     * range: The list of SPI messsage functhon ID; default: None
     */
    uint16_t length;
    /**<
     * The size of MsgData_un.
     * range: [2, 4080]; default: None
     */
    uint32_t protocol_id;
    /**<
     * Message protocol id.
     * range: SPI-0x00535049, Eth-0x00455448; default: 0x00535049
     */
    uint8_t timestamp[8];
    /**<
     * Local timestamp when sending message by the other party.
     */
  } header;

  /**
   * @union MsgData_un
   * @brief Message data union. Here are the possible current structural
   * scenarios: 1. Message has sub-type, 2. Message does not have sub-type.
   */
  union MsgData_un {
    /**
     * @struct subInMsgData_st
     * @brief Message has sub-type.
     */
    struct subInMsgData_st {
      uint16_t  sub_type;   /**< sub message function ID. */
      uint8_t   unused[2];
      uint64_t  buffer;     /**< application data in the messages. */
    } si_msgdata;

    /**
     * @struct subnoInMsgData_st
     * @brief Message does not have sub-type.
     */
    struct subnoInMsgData_st {
      uint64_t  buffer;     /**< application data in the messages. */
    } sn_msgdata;
  } msgdata;
};


/**
 * @struct GetVersionMsg_st
 * @brief The protocol was developed according to @MsgGeneral_st.
 * @param header: Message Header.
 * @param subInMsgData_st: The utils message data (struct of sub-type in
 * message).
 */
struct GetVersionMsg_st {
  struct MsgHeader_st {
    uint16_t  type;          /* Message message function ID */
    uint16_t  length;        /* Data length */
    uint32_t  protocol_id;   /* protocol id */
    uint8_t   timestamp[8];  /* timestamp when sending */
  } header;

  struct subInMsgData_st {
    uint16_t  sub_type;     /* sub message function ID. */
    uint8_t   unused[2];
    struct AppData_st {
      uint8_t   unused[4];
      uint8_t   version[32];/* Software version. */
    } appdata;              /* The utils message application data. */
  } si_msgdata;
};

typedef struct {
  uint16_t  type;          /* Message message function ID */
  uint16_t  length;        /* Data length */
  uint32_t  protocol_id;   /* protocol id */
  uint8_t   timestamp[8];  /* timestamp when sending */
} MsgHeader_st;

typedef struct {
  MsgHeader_st header;
  uint16_t sub;
  uint8_t unused[2];
  uint16_t ack;
  uint8_t unused1[2];
} MsgCanConfigCfgAck_st;

typedef struct {
  uint16_t  subtype;          /* Message message function ID */
  uint8_t   unused[2];  /* timestamp when sending */
} MsgSubHeader_st;

typedef struct {
  uint16_t magic_id;
  uint8_t pack_num;
  uint8_t checksum8;
}Can_Config_Header_Type;

typedef struct {
  uint8_t controller_id;
  uint8_t config_id;
  uint8_t reversed[2];
}Can_Config_Baudrate_Type;

typedef struct {
  uint8_t channel_config[8];
  uint8_t link_protocol;
  uint8_t version;
  uint8_t tstamp_type;
  uint8_t pack_cycle;
  uint8_t send_cycle;
  uint8_t reversed[3];
}Can_Config_Trans_Type;

typedef struct{
  uint8_t     can_channel;
  uint8_t     verbose;
  uint8_t     reserved;
  uint8_t     filter_num;
  uint32_t    filter_id[CAN_FILTERID_SIZE];
}can_filter_info_t;

typedef struct {
  uint16_t length;
  uint8_t reversed[2];
  can_filter_info_t data;
}Can_Config_Filter_Type;

struct ERROR_INFO {
    uint16_t num;
    char str[64];
};

struct ERROR_INFO error_table[] = {
  {10001, "HB_CAN_FILTER_SET_CHANNEL_INVALID"},
  {10002, "HB_CAN_FILTER_SET_FAIL"},
  {10003, "HB_CAN_FILTER_REPEAT_SET_FAIL"},
  {10004, "HB_CAN_FILTER_SET_CANID_VOER"},
  {10005, "HB_CAN_FILTER_CHECK_CRC_ERROR"},
  {10006, "HB_CAN_FILTER_CHECK_LENGTH_ERROR"},
  {11001, "HB_CAN_CONFIG_SET_CONTROLLERID_INVALID"},
  {11002, "HB_CAN_CONFIG_SET_FAIL"},
  {11003, "HB_CAN_CONFIG_SET_BAUDTATE_INVALID"},
  {12001, "HB_CAN_TRANS_SET_CHANNEL_INVALID"},
  {12002, "HB_CAN_TRANS_SET_LINK_PROTOCOL_INVALID"},
  {12003, "HB_CAN_TRANS_SET_TSSTAMP_TYPE_INVALID"},
  {12004, "HB_CAN_TRANS_SET_SEND_PACK_CYCLE_INVALID"},
  {12005, "HB_CAN_TRANS_SET_CHANNEL_CONFLICT"},
  {13001, "HB_CAN_HEADER_INVALID"},
  {13002, "HB_CAN_HEADER_CHECK_CRC_ERROR"},
  {14001, "HB_CAN_REPEAT_CONFIG"},
};
/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/
/* Declare a structural SPIHAL_Group for Users to use SPI service */
Can_Config_Header_Type *baudrate_header;
Can_Config_Header_Type *Trans_header;
Can_Config_Header_Type *Filter_header;
Can_Config_Baudrate_Type *baudrate_config;
Can_Config_Trans_Type Trans_config_[CAN_TRANS_NUM];
Can_Config_Filter_Type Filter_Can_[CANDEV_NUM_MAX];
uint32_t filterid[CAN_FILTERID_SIZE];
int numItems = 0;
int out_cycle,iner_cycle = 0;
struct SPIHAL_Group MSG_GROUP_CAN_CONFIG;  // SPIHAL api
const char *can_config_file = "/system/etc/can_controllers.json";
const char *spi_can_config_file = "/system/etc/spi_can_config.json";
uint8_t error_size = sizeof(error_table) / sizeof(error_table[0]);

void print_string(int num) {
    for (int i = 0; i < error_size; i++) {
        if (error_table[i].num == num) {
            printf("error id:%d error info: %s\n", error_table[i].num, error_table[i].str);
            return;
        }
    }
    printf("unknown error!\n");
}
/**
 * @brief Hal_Can_Config_Crc_Cal：Add all data in units of 8 bytes
 * 
 * @param data 
 * @param length 
 * @return uint8_t 
 */
static uint8_t Hal_Can_Config_Crc_Cal(uint8_t *data, uint16_t length) {
  uint8_t crc_value = 0;
  for (int i = 0; i < length; i++) {
    crc_value += data[i];
  }
  return crc_value;
}

/**
 * @brief initItem:Init transform channnel, 0xFF means disable
 * 
 * @param channel 
 */
void initItem(uint8_t *channel)
{
  int init_num = 0;
  for (init_num = 0; init_num < CAN_TRANS_CHANNELS_MAX; init_num++)
  {
    channel[init_num] = 0xFF;
  }
  return ;
}

/**
 * @brief addItem:Add can controller id in transfrom channel, add item enable
 * 
 * @param channel 
 * @param newData 
 * @param return channel number of element 
 */
int addItem(uint8_t *channel, int newData)
{
  int add_num = 0;
  if (channel[0] == 0xFF) {
    channel[0] = newData;
    return 1;
  }
  for (add_num = CAN_TRANS_CHANNELS_MAX-1; add_num > 0 ; add_num--)
  {
    if (channel[add_num] != 0xFF)
      break;
  }
  channel[add_num + 1] = newData;
  return add_num + 2;
}

/**
 * @brief string_to_int32:Transform string such: 0x301, 0x302, 0x303, 0x304, 0x305
 *        to int32 array
 * 
 * @param str 
 * @return struct uint32* 
 */
void string_to_int32(std::string str_)
{
  int str_num = 0;
  char *str = const_cast<char*>(str_.c_str());
  char *token = strtok(str, ", ");
  while (token != NULL) {
      sscanf(token, "%x", &filterid[str_num]);
      token = strtok(NULL, ", ");
      str_num++;
  }
  return ;
}

/**
 * @brief Parse the JSON file and fill it with the structure
 * pack spi message and send it 
 * 
 */
static int SetTerminalCanConfig(char *filepath) {
  char *filename = filepath;
  struct stat statbuf;
  int ret = 0;
  int count = 0, countMax = 3;
  int number = 0;
  int transnum = 0;
  char candev_num[10] = {0};
  int64_t msec = 0;
  struct timeval tv;
  char proto_0[] = "Data for transproto[0]";
  char proto = 0;
  char* transproto[5];
  char* transproto_0;
  transproto_0 = proto_0;
  int filterid_num = 0;
  int dbaud, baud = 0;
  int one_proto_element_size = 0;
  int one_proto_num = 0;
  char msg_init[MESSAGE_INIT_SIZE];
  int channel_id[CANDEV_NUM_MAX] = {0};
  uint8_t data[MESSAGE_SIZE] = {0};
  uint16_t index = 0;
  uint8_t index_front = 0;
  Json::CharReaderBuilder builder;
  Json::Value jsonRoot;
  Json::Value jsonCandev;
  std::ifstream ifs;
  std::string errs;

  char baud_msg[MESSAGE_SIZE] = "can controller baud msg: \n";
  char proto_msg[MESSAGE_SIZE] = "transmit proto msg: \n";
  char filter_msg[MESSAGE_SIZE] = "can controller filter msg: \n";
  
  jsonRoot.clear();
  jsonCandev.clear();

  MsgCanConfigCfgAck_st HbspiRecvMsg;   /* Send Message sample */
  memset(&HbspiRecvMsg, 0, sizeof(HbspiRecvMsg));

  MsgHeader_st *spi_header = (MsgHeader_st *)(data + index);
  index += sizeof(MsgHeader_st);

  MsgSubHeader_st *spi_subheader = (MsgSubHeader_st*)(data + index);
  index += sizeof(MsgSubHeader_st);

  /* check the json file */
  if (filename == NULL) {
    CAN_HAL_LOGERR("json file is null !!\n");
    ret = -1;
    goto out;
  }

  if (0 != stat(filename, &statbuf)) {
    CAN_HAL_LOGERR("stat json file failed !!\n");
    ret = -1;
    goto out;
  }
  if (0 == statbuf.st_size) {
    CAN_HAL_LOGERR("json file size is zero !!\n");
    ret = -1;
    goto out;
  }

  /* open and import the json file */
  ifs.open(filename);
  if (!ifs) {
    CAN_HAL_LOGERR("open %s fail !!\n", filename);
    ret = -1;
    goto err;
  }
  if (!Json::parseFromStream(builder, ifs, &jsonRoot, &errs)) {
    CAN_HAL_LOGERR("parse %s fail !!\n", filename);
    ret = -1;
    goto err;
  }


  /**
   * init structure
  */
  for (int i = 0; i < CAN_TRANS_NUM; ++i) {
    initItem(Trans_config_[i].channel_config);
    transproto[i] = &proto;
  }

  /* get the spi_dev_num */
  number = jsonRoot["number"].asInt();
  CAN_HAL_LOGDEBUG("number: %d\n", number);
  if ((number < CANDEV_NUM_MIN) || (number > CANDEV_NUM_MAX)) {
    CAN_HAL_LOGERR("can dev number exceed range!");
    ret = -1;
    goto err;
  }

  /**
   * @brief baud rate parse 
    500K+1M（default）：0x00
    500K+2M：0x01
    1M + 2M：0x02
    1M + 5M：0x03
   * 
   */
  baudrate_header = (Can_Config_Header_Type *)(data + index);
  baudrate_header->magic_id = 0xA11A;
  baudrate_header->pack_num = number;
  index += sizeof(Can_Config_Header_Type);

  for (out_cycle = CANDEV_NUM_MIN; out_cycle < number; out_cycle++) {
    CAN_HAL_LOGDEBUG("***********start parse and pack baud****************\n");
    filterid_num = 0;
    baudrate_config = (Can_Config_Baudrate_Type *)(data + index + out_cycle * sizeof(Can_Config_Baudrate_Type));
    snprintf(candev_num, sizeof(candev_num), "candev_%d", out_cycle);
    CAN_HAL_LOGDEBUG("candev: %s\n", candev_num);
    jsonCandev = jsonRoot[candev_num];
    if (!jsonCandev.isNull()) {
/* baud config setting assign*/
      baudrate_config->controller_id = jsonCandev["control_id"].asInt();
      if (channel_id[baudrate_config->controller_id] == 1)
      {
        CAN_HAL_LOGERR("candev_%d control_id %d repeated! set failed!\n", out_cycle, baudrate_config->controller_id);
        ret = -1;
        goto err;
      }
      channel_id[baudrate_config->controller_id] = 1;
      dbaud = jsonCandev["dbaud_rate"].asInt();
      baud = jsonCandev["baud_rate"].asInt();
      CAN_HAL_LOGDEBUG("parse baud done!\n");
      if ((dbaud == CAN_DBAUD_0) && (baud == CAN_BAUD_0))
        baudrate_config->config_id = 0;
      else if ((dbaud == CAN_DBAUD_1) && (baud == CAN_BAUD_1))
        baudrate_config->config_id = 1;
      else if ((dbaud == CAN_DBAUD_2) && (baud == CAN_BAUD_2))
        baudrate_config->config_id = 2;
      else if ((dbaud == CAN_DBAUD_3) && (baud == CAN_BAUD_3))
        baudrate_config->config_id = 3;
      else {
        CAN_HAL_LOGERR("dbaud_rate data is not available \n"
                "500K+1M(default):0x00\n"
                "500K+2M:0x01\n"
                "1M + 2M:0x02\n"
                "1M + 5M:0x03\n"
                "see more info in -h\n");
        ret = -1;
        goto err;
      }
      sprintf(msg_init, "can controller id=%d dbaud=%d baud=%d\n", baudrate_config->controller_id, dbaud, baud);
      strcat(baud_msg, msg_init);
      baudrate_header->checksum8 = Hal_Can_Config_Crc_Cal(data + index, baudrate_header->pack_num * sizeof(Can_Config_Baudrate_Type));
      CAN_HAL_LOGDEBUG("parse and pack baudrete end\n");

/* transform channel setting assign*/
      CAN_HAL_LOGDEBUG("***********start parse proto************************\n");
      for (iner_cycle = 0; iner_cycle < transnum + 1; iner_cycle++)
      {
        if (strcmp(transproto[iner_cycle], (jsonCandev["proto"].asString()).c_str()) == 0)//existing proto
        {
          CAN_HAL_LOGDEBUG("exit proto, add element...\n");
          if (jsonCandev["control_id"].isNull()) {
            ret = -1;
            CAN_HAL_LOGERR("control id is not available\n");
            goto err;
          }
          else {
            one_proto_element_size = addItem(Trans_config_[iner_cycle].channel_config, jsonCandev["control_id"].asInt());
            //for(one_proto_num = 1; one_proto_num < one_proto_element_size; one_proto_num++) {
            sprintf(msg_init, "%d ", Trans_config_[iner_cycle].channel_config[one_proto_element_size - 1]);
            strcat(proto_msg, msg_init);
            //}
            break;
          }
        }
      }
      if (iner_cycle == transnum + 1)//new proto
      {
        iner_cycle = iner_cycle - 1;
        transnum++;
        CAN_HAL_LOGDEBUG("transproto[0] = %s\n",transproto[0]);
        CAN_HAL_LOGDEBUG("transproto[1] = %s\n", transproto[1]);
        transproto[iner_cycle] = (char*)malloc(strlen(transproto[iner_cycle]) + 1);
        transproto_0 = const_cast<char*>((jsonCandev["proto"].asString()).c_str());
        strcpy(transproto[iner_cycle], transproto_0);

        CAN_HAL_LOGDEBUG("transproto[0] = %s\n", transproto[0]);
        CAN_HAL_LOGDEBUG("transproto[1] = %s\n", transproto[1]);
        addItem(Trans_config_[iner_cycle].channel_config, jsonCandev["control_id"].asInt());

        
        /**
         * @brief transform proto type
         * eth:0 
         * spi:1 
         * ipcf:2 
         * 
         */
        if (strcmp(transproto[iner_cycle], "ETH") == 0 || strcmp(transproto[iner_cycle], "eth") == 0)
          Trans_config_[iner_cycle].link_protocol = 0;
        else if (strcmp(transproto[iner_cycle], "SPI") == 0 || strcmp(transproto[iner_cycle], "spi") == 0)
          Trans_config_[iner_cycle].link_protocol = 1;
        else if (strcmp(transproto[iner_cycle], "IPCF") == 0 || strcmp(transproto[iner_cycle], "ipcf") == 0)
          Trans_config_[iner_cycle].link_protocol = 2;
        else{
          CAN_HAL_LOGERR("transform proto is not available,\n" 
                "eth :0x00\n"
                "spi :0x01\n"
                "ipcf:0x02\n"
                "see more info in -h");
          ret = -1;
          goto err;
        }
        /**
         * @brief timestamp type 
         * soft:0 (default)
         * hard:1
         * 
         */
        if (strcmp(jsonCandev["time_stamp_type"].asString().c_str(), "soft") == 0)
          Trans_config_[iner_cycle].tstamp_type = 0;
        else if (strcmp(jsonCandev["time_stamp_type"].asString().c_str(), "hard") == 0)
          Trans_config_[iner_cycle].tstamp_type = 1;
        else {
          CAN_HAL_LOGERR("timestamp type is not available,\n"
                "soft :0x00\n"
                "hard :0x01\n"
                "see more info in -h\n");
          ret = -1;
          goto err;
        }

        /**
         * @brief pack_cycle 1-255
         * 
         */
        Trans_config_[iner_cycle].pack_cycle = jsonCandev["subpacket_assembly_cycle"].asInt();
        if (Trans_config_[iner_cycle].pack_cycle < 1)
        {
          CAN_HAL_LOGERR("pack_cycle out of range, see more info in -h\n");
          goto err;
        }
        
        /**
         * @brief send_cycle 1-255
         * 
         */
        Trans_config_[iner_cycle].send_cycle = jsonCandev["packet_transmission_cycle"].asInt();
        if (Trans_config_[iner_cycle].send_cycle < 1)
        {
          CAN_HAL_LOGERR("send_cycle out of range, see more info in -h\n");
          goto err;
        }
        sprintf(msg_init, "proto=%s time_stamp_type=%s subpacket_assembly_cycle=%d packet_transmission_cycle=%d can controller id=", 
                        transproto[iner_cycle], Trans_config_[iner_cycle].tstamp_type ? "hard":"soft", Trans_config_[iner_cycle].pack_cycle, Trans_config_[iner_cycle].send_cycle);
        strcat(proto_msg, msg_init);
        sprintf(msg_init, "%d ", Trans_config_[iner_cycle].channel_config[0]);
        strcat(proto_msg, msg_init);
      }
      CAN_HAL_LOGDEBUG("parse proto end\n");


/* can confilter setting fill*/
    CAN_HAL_LOGDEBUG("***********start parse can confilter****************\n");
    Filter_Can_[out_cycle].data.filter_num = jsonCandev["can_filter_num"].asInt();
    if (!Filter_Can_[out_cycle].data.filter_num)
      continue;
    Filter_Can_[out_cycle].length = (1 + Filter_Can_[out_cycle].data.filter_num) * 4;
    Filter_Can_[out_cycle].data.can_channel = baudrate_config->controller_id;
    sprintf(msg_init, "can controller id=%d can filter id=", Filter_Can_[out_cycle].data.can_channel);
    strcat(filter_msg, msg_init);
    string_to_int32(jsonCandev["can_filter_id"].asString());
    while(filterid[filterid_num] && filterid_num < Filter_Can_[out_cycle].data.filter_num)
    {
      Filter_Can_[out_cycle].data.filter_id[filterid_num] = filterid[filterid_num];
      sprintf(msg_init, "0x%x ", Filter_Can_[out_cycle].data.filter_id[filterid_num]);
      strcat(filter_msg, msg_init);
      filterid_num++;
    }
    if (filterid_num != Filter_Can_[out_cycle].data.filter_num) {
      CAN_HAL_LOGERR("can_filter_num and can_filter_id number not match, please check can_controllers.json\n", out_cycle);
      ret = -1;
      goto err;
    }
    strcat(filter_msg, "\n");
    CAN_HAL_LOGDEBUG("parse can confilter done!\n\n");
    if (out_cycle == number - 1)
      printf("\n");
/* parse json done */
    } else {
      CAN_HAL_LOGERR("json candev empty: %d\n", out_cycle);
      ret = -1;
      goto err;
    }

  } /* end of out cycle*/
  for (iner_cycle = 0; iner_cycle < transnum; iner_cycle++)
    free(transproto[iner_cycle]);


/**
 * @brief pack spi message
 * start from transform configuration
 * 
 */

/* pack transform message*/
  CAN_HAL_LOGDEBUG("***********start pack proto message*****************\n");
  index += baudrate_header->pack_num * sizeof(Can_Config_Baudrate_Type);
  Trans_header = (Can_Config_Header_Type *)(data + index);
  Trans_header->magic_id = 0xA22A;
  Trans_header->pack_num = transnum;
  index += sizeof(Can_Config_Header_Type);
  for (int i = 0; i < transnum; i++)
    memcpy(data + index + i*sizeof(Can_Config_Trans_Type), &Trans_config_[i], sizeof(Can_Config_Trans_Type));
  Trans_header->checksum8 = Hal_Can_Config_Crc_Cal(data + index, Trans_header->pack_num * sizeof(Can_Config_Trans_Type));
  index += Trans_header->pack_num * sizeof(Can_Config_Trans_Type);
  CAN_HAL_LOGDEBUG("pack proto message done!\n");


/* pack can confilter */
  CAN_HAL_LOGDEBUG("**********start pack can confilter message**********\n");
  Filter_header = (Can_Config_Header_Type *)(data + index);
  Filter_header->magic_id = 0xA33A;
  Filter_header->pack_num = number;
  index += sizeof(Can_Config_Header_Type);

  index_front = index;
  for (int i = 0; i < number; i++)
  {
  /* if filter_num = 0, skip pack cconfilter structure */
    if (Filter_Can_[i].data.filter_num == 0)
      continue;
    memcpy(data + index, &Filter_Can_[i], Filter_Can_[i].length + 4);
    index += Filter_Can_[i].length + 4;
  }
  Filter_header->checksum8 = Hal_Can_Config_Crc_Cal(data + index_front, index-index_front);
  CAN_HAL_LOGDEBUG("pack can confilter message done!\n\n\n");

  /* Fill in the data to be sent.
   *    The data needs to be filled by Users based on own business */
  if (0 == gettimeofday(&tv, NULL)) {
    msec = (tv.tv_sec * 1000000 + tv.tv_usec) / 1000;
  }

  spi_header->type = 0x0303;
  spi_header->protocol_id = 0x00535049;
  spi_header->length = index - sizeof(MsgHeader_st);
  *(int64_t *)spi_header->timestamp = msec;

  spi_subheader->subtype = 0x0052;

  CAN_HAL_LOGINFO("%s", baud_msg);
  CAN_HAL_LOGINFO("%s", proto_msg);
  printf("\n");
  CAN_HAL_LOGINFO("%s", filter_msg);

  CAN_HAL_print(data, index, "Totol package length=%d\n", index);
  if (index > 4096) {
    CAN_HAL_LOGERR("Package exceed spi max range 4KB!!\n");
    goto err;
  }

  /* Send Hbspi messsage data.
   *    User sends service message, Synchronous send.
   */
  if ((ret = HorizonHal_Group_Send((const uint8_t *)&data, index, &MSG_GROUP_CAN_CONFIG)) < 0) {
    CAN_HAL_LOGERR("send message fail, ret %d\r\n", ret);
    goto err;
  }

  /* Attempting to receive User's SPI messsages.
   *    Attempt to receive messages up to 3 times. If receive fail, print an
   * error log. If receive success, immediately exit while.
   */
  while (count < countMax) {
    /* Recv Hbspi messsage data.
     *    Get received messages from cache in SPI service. Users can choose the
     * receive method, Block, Block timeout, or Non-blocking.
     */
    if ((ret = HorizonHal_Group_Recv((uint8_t *)&HbspiRecvMsg,
                                     sizeof(HbspiRecvMsg),
                                     200,
                                     &MSG_GROUP_CAN_CONFIG)) > 0) {
      printf("Ack: %d\n", HbspiRecvMsg.ack);
      if (HbspiRecvMsg.header.type == MCU_REPLY_SOC_TYPE && HbspiRecvMsg.sub == MCU_REPLY_SOC_SUBTYPE) {
        if (HbspiRecvMsg.ack == 0) {
          printf("can config set success!\n");
        }
        else {
          printf("can config set failed!\n");
          print_string(HbspiRecvMsg.ack);
        }
      }
      break;
    } else {
      CAN_HAL_LOGERR("recv error, ret %d\n", ret);
    }

    usleep(100000);
    count++;
  }

err:
  ifs.close();
out:
  return ret;
}


void can_config_print_usage(void) {
  printf("Usage Information:\n"
         "can_config [can_controllers.json] [spi_can_config.json]: send can controller config to mcu\n"
         "default can config file: /system/etc/can_controllers.json\n"
         "default spi can config file: /system/etc/spi_can_config.json\n");
}

/**
 * @brief mcu_set_canchannel
 * 
 * 
 */
int main(int argc, char *argv[])
{
  int ret = 0;
  int option_index = 0;
  char *filepath = const_cast<char*>(can_config_file);
  char *spi_can_filepath = const_cast<char *>(spi_can_config_file);
  if (argc < 1)
  {
    can_config_print_usage();
    return -1;
  }
  else if (argc == 2)
    filepath = argv[1];
  else if (argc > 2)
  {
    filepath = argv[1];
    spi_can_filepath = argv[2];
  }

 /* check the json file */
  if (filepath == NULL) {
    CAN_HAL_LOGERR("json file is null !!\n");
    can_config_print_usage();
    CAN_HAL_LOGERR("Please check config file!\n");
    ret = -1;
    return ret;
  }

  while ((option_index = getopt(argc, argv, "ha:b")) != -1) {
  switch (option_index) {
      case 'a':
        /* reserve option */
        break;
      case 'b':
        /* reserve option */
        break;
      case 'h':
        can_config_print_usage();
        return 0;
      default:
        break;
    }
  }

  CAN_HAL_LOGDEBUG("can_filename : %s\n", filepath);
  CAN_HAL_LOGDEBUG("spi_can_filename : %s\n", spi_can_filepath);

  if (access(filepath, F_OK) == -1 || access(spi_can_filepath, F_OK) == -1) {
    can_config_print_usage();
    ret = -1;
    return ret;
  }

  ret = HorizonHal_Group_GetGroupbyJson("can_config",
                                       &MSG_GROUP_CAN_CONFIG,
                                       spi_can_filepath);
  if (ret < 0) {
    CAN_HAL_LOGERR("[can_config] ERROR: get group info by config file fail, ret %d.\n", ret);
    return 0;
  }
  ret = HorizonHal_Group_Init(&MSG_GROUP_CAN_CONFIG);
  if (ret < 0) {
    CAN_HAL_LOGERR("[can_config] ERROR: spi init fail, ret %d.\n", ret);
    return 0;
  }
  ret = HorizonHal_Group_Config(&MSG_GROUP_CAN_CONFIG);
  if (ret < 0) {
    CAN_HAL_LOGERR("[can_config] ERROR: spi config fail, ret %d.\n", ret);
    HorizonHal_Group_Deinit(&MSG_GROUP_CAN_CONFIG);
    return ret;
  }
  ret = SetTerminalCanConfig(filepath);
  if (ret < 0) {
    CAN_HAL_LOGERR("[can_config] ERROR: spi config fail, ret %d.\n", ret);
    HorizonHal_Group_Deinit(&MSG_GROUP_CAN_CONFIG);
    return ret;
  }
  HorizonHal_Group_Deinit(&MSG_GROUP_CAN_CONFIG);
  return ret;
}
