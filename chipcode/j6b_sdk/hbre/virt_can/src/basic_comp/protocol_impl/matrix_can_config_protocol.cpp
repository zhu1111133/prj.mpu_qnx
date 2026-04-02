//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include "matrix_can_config_protocol.h"

#include <cstring>

#include <algorithm>
#include <set>
#include <utility>

#include "utils/log_utils.h"
#include "utils/time_utils.h"

#define CANDEV_NUM_MAX 16U         /* Max can channel number */
#define CAN_FILTERID_NUMBER_MAX 128U      /* Max can filter id size in one can channel */

namespace hobot {
namespace canhal {

#pragma pack(1)

typedef struct {
  uint16_t type;   /* Message type */
  uint16_t length; /* Data length */
  uint32_t protocol_id;
  uint8_t timestamp[8];
  uint16_t subtype;   /* Sub type */
  uint8_t unused[2];
} MsgHeader_st;

typedef struct{
  uint16_t magic_id;
  uint8_t pack_num;
  uint8_t checksum8;
}Can_Config_Header_Type;

/**
 * @brief Hal_Can_Config_Crc_Cal：Add all data in units of 8 bytes
 * 
 * @param data 
 * @param length 
 * @return uint8_t 
 */
static uint8_t Hal_Can_Config_Crc_Cal(uint8_t *data, uint16_t length) {
  uint8_t crc_value = 0U;
  for (uint16_t i = 0U; i < length; i++) {
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    crc_value += data[i];
  }
  return crc_value;
}

void CanConfigPrint(uint8_t *buf, uint8_t len) {
    uint8_t i, j= 0U;
    uint8_t m = 16U;
    uint8_t mul = len / m; 
    uint8_t remain = len % m;
    int32_t tmp_len = 0;
    char tmp_buf[256];
    for (i = 0U; i < mul; i++) {                
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          CAN_LOG_D(
              "0x%04x: %02X %02X %02X %02X %02X %02X %02X %02X "              
              "%02X %02X %02X %02X %02X %02X %02X %02X", i * m,             
              buf[i * m + 0U], buf[i * m + 1U], buf[i * m + 2U],                 
              buf[i * m + 3U], buf[i * m + 4U], buf[i * m + 5U], buf[i * m + 6U], 
              buf[i * m + 7U], buf[i * m + 8U], buf[i * m + 9U], buf[i * m + 10U], 
              buf[i * m + 11U], buf[i * m + 12U], buf[i * m + 13U],              
              buf[i * m + 14U], buf[i * m + 15U]);                              
    }
    if (remain > 0U) {                                                     
          for (j = 0U; j < remain; j++) {    
            //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]                                  
            tmp_len += snprintf(&tmp_buf[tmp_len], static_cast<std::int32_t>(sizeof(tmp_buf)) - tmp_len, 
            //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
            "%02X ", buf[mul * m + j]);                                       
        } 
        CAN_LOG_D("0x%04x: %s", (mul * m), tmp_buf);
    }


}

ErrorCode MatrixCanConfigProtocol::PackRawData(CanConfigPack &config_data, RawPack &raw_msg) {
  // check source and target buf
  CAN_LOG_D("Enter PackRawData!");
  if (nullptr == config_data.GetUserBufPtr() || nullptr == raw_msg.GetUserBufPtr()) {
    return ErrorCode::ERROR_CODE_CACHE_INVALID;
  }

  uint8_t *data_ptr = raw_msg.GetUserBufPtr();
  uint8_t channel_count = 0U;
  //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  MsgHeader_st *msg_header = reinterpret_cast<MsgHeader_st *>(data_ptr);
  msg_header->type = static_cast<std::uint16_t>(0x0303);  /* can config proto */
  msg_header->protocol_id = static_cast<std::uint32_t>(0x00535049);
  msg_header->subtype = static_cast<std::uint16_t>(0x52); /* can config proto */
  //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  Can_Config_Header_Type *cfg_header = reinterpret_cast<Can_Config_Header_Type *>(data_ptr + 20);
  cfg_header->magic_id = static_cast<std::uint16_t>(0xA33A); /* 0xA33A: can confilter config */
  uint32_t offset = 0U;
  Can_Config_Filter_Type *filter = config_data.GetUserBufPtr();
  while (offset < static_cast<std::uint32_t>(config_data.GetDataLen())) {
    if (filter->length > CAN_FILTERID_NUMBER_MAX * 4U + 4U) {
        CAN_LOG_E("filter number %d exceed max %d in channel can%d", (filter->length - 4U)/4U,
            CAN_FILTERID_NUMBER_MAX, filter->data.can_channel);
        return ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW;
    }
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    offset += static_cast<std::uint32_t>(filter->length + 4U);
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    channel_count++;
  }
  if (channel_count > CANDEV_NUM_MAX) {
    CAN_LOG_E("can config channel number %d exceed max %d", channel_count, CANDEV_NUM_MAX);
    return ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW;
  }
  CAN_LOG_D("Filter data:");
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
  CanConfigPrint((uint8_t*)(config_data.GetUserBufPtr()), static_cast<uint8_t>(offset));
  cfg_header->pack_num = channel_count;
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  msg_header->length = static_cast<uint16_t>(offset) + 4U + 4U;
  //coverity[autosar_cpp14_m5_0_3_violation:SUPPRESS]
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  memcpy(data_ptr + 24, config_data.GetUserBufPtr(), offset);
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
   //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  cfg_header->checksum8 = Hal_Can_Config_Crc_Cal(data_ptr + 24, static_cast<uint16_t>(offset));
  raw_msg.SetDataLen(static_cast<int32_t>((offset + 24U)));
  CAN_LOG_D("Msg:");
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  CanConfigPrint(static_cast<std::uint8_t *>(data_ptr), static_cast<uint8_t>(offset) + 24U);

  return ErrorCode::ERROR_CODE_SUCCESS;
}  // PackRawData

}  // namespace canhal
}  // namespace hobot
