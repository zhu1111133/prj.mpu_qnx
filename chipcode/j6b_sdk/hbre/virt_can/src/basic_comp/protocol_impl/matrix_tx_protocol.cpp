//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include "matrix_tx_protocol.h"

#include <cstring>

#include <algorithm>
#include <set>
#include <utility>

#include "utils/log_utils.h"
#include "utils/time_utils.h"

namespace hobot {
namespace canhal {

#pragma pack(1)

typedef struct {
  uint16_t message_id;   /* Message type */
  uint16_t length; /* Data length */
  uint32_t protocol_id;
  uint8_t timestamp[8];
} MsgHeader_st;

typedef struct {
  uint64_t time_stamp;
  uint32_t canid;
  uint8_t counter;
  uint8_t frame_type;
  uint8_t channel;
  uint8_t length;
} FrameHeader_st;

#pragma pack()

namespace {

// EndianSwap 16bit
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
inline uint16_t EndianSwap16Bit(uint16_t value) {
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  return ((value & 0xff00U) >> 8U) | ((value & 0x00ffU) << 8U);
}

// EndianSwap 32bit
inline uint32_t EndianSwap32Bit(uint32_t value) {
  return ((value & 0x000000FFU) << 24U) | ((value & 0x0000FF00U) << 8U) |
         ((value & 0x00FF0000U) >> 8U) | ((value & 0xFF000000U) >> 24U);
}

// EndianSwap 64bit
inline uint64_t EndianSwap64Bit(uint64_t value) {
  return ((value >> 56U) & 0x00000000000000ffU) |
         ((value >> 40U) & 0x000000000000ff00U) |
         ((value >> 24U) & 0x0000000000ff0000U) |
         ((value >> 8U) & 0x00000000ff000000U) |
         ((value << 8U) & 0x000000ff00000000U) |
         ((value << 24U) & 0x0000ff0000000000U) |
         ((value << 40U) & 0x00ff000000000000U) |
         ((value << 56U) & 0xff00000000000000U);
}

}  // namespace

ErrorCode MatrixTxProtocol::PackRawData(CanFramePack &frames, RawPack &raw_msg) {
  // check source and target buf
  if (nullptr == frames.GetUserBufPtr() || nullptr == raw_msg.GetUserBufPtr()) {
    return ErrorCode::ERROR_CODE_CACHE_INVALID;
  }

  uint8_t *data_ptr = raw_msg.GetUserBufPtr();
 //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  MsgHeader_st *msg_header = reinterpret_cast<MsgHeader_st *>(data_ptr);
  msg_header->message_id = static_cast<std::uint16_t>(0x0104);
  msg_header->protocol_id = static_cast<std::uint32_t>(0x00535049);
  memcpy(msg_header->timestamp, &(static_cast<CanFrame*>(frames.GetUserBufPtr()))->time_stamp, sizeof(msg_header->timestamp));

  uint32_t offset = sizeof(MsgHeader_st);
  CanFrame *single_frame = frames.GetUserBufPtr();
  FrameHeader_st *frame_header = nullptr;
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  for (uint8_t i = 0U; i < static_cast<uint8_t>(frames.GetDataLen()); i++) {
    // copy frame header
    if ((offset + sizeof(FrameHeader_st)) > static_cast<std::uint32_t>(CAN_HAL_RAW_MAX_COUNT)) {
      CAN_LOG_E("send len %d over max value %d. index: %d", offset, CAN_HAL_RAW_MAX_COUNT, i);
      return ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW;
    }
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    memcpy(data_ptr + offset, single_frame, sizeof(FrameHeader_st));
    offset += sizeof(FrameHeader_st);
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    frame_header = (FrameHeader_st*)(data_ptr + offset);
    // time_stamp and can id use big endian
    frame_header->time_stamp = EndianSwap64Bit(static_cast<std::uint64_t>(frame_header->time_stamp));
    frame_header->canid = EndianSwap32Bit(static_cast<std::uint32_t>(frame_header->canid));

    // copy frame data
    if ((offset + single_frame->len) > static_cast<std::uint32_t>(CAN_HAL_RAW_MAX_COUNT)) {
      CAN_LOG_E("send len %d over max value %d", offset, CAN_HAL_RAW_MAX_COUNT);
      return ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW;
    }
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    memcpy(data_ptr + offset, single_frame->data, static_cast<std::uint64_t>(single_frame->len));
    offset += single_frame->len;
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    single_frame++;
  }
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  msg_header->length = static_cast<std::uint16_t>(offset - sizeof(MsgHeader_st));
  raw_msg.SetDataLen(static_cast<int32_t>(offset));

  return ErrorCode::ERROR_CODE_SUCCESS;
}  // PackRawData

}  // namespace canhal
}  // namespace hobot
