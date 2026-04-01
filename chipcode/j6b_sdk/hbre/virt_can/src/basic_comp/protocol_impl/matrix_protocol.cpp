//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include "matrix_protocol.h"

#include <cstring>

#include <algorithm>
#include <set>
#include <utility>

#include "utils/log_utils.h"
#include "utils/time_utils.h"

namespace hobot {
namespace canhal {
//coverity[autosar_cpp14_a3_3_2_violation:SUPPRESS]
const std::set<int> canframe_data_standardlen{8, 12, 16, 20, 24, 32, 48, 64};

#pragma pack(1)

typedef struct {
  uint16_t type;   /* Message type */
  uint16_t length; /* Data length */
  uint32_t protocol_id;
  uint8_t timestamp[8];
} MsgHeader_st;

struct Ipcf_MessageHeader_st {
  uint8_t sequence;
  uint8_t part_count;
  uint8_t version;
  uint8_t checksum;
};

struct Ipcf_CanPartHeader_st {
  uint16_t can_count;
  uint8_t unused1[2];
  uint64_t time_stamp;
};

struct Ipcf_CanFrame_st {
  uint32_t canid;
  uint8_t dlc;
  uint8_t unused1[3];
};

#pragma pack()

ErrorCode MatrixProtocol::UnpackRawData(RawPack &raw_msg,
                                        CanFramePack &frames) {
  // check target buf
  if (nullptr == frames.GetUserBufPtr()) {
    return ErrorCode::ERROR_CODE_CACHE_INVALID;
  }
  uint8_t *data_ptr = raw_msg.GetUserBufPtr();
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  uint16_t data_size = static_cast<uint16_t>(raw_msg.GetDataLen());
  constexpr uint16_t kMinMsgLen = sizeof(MsgHeader_st) +
                                  sizeof(Ipcf_MessageHeader_st) +
                                  sizeof(Ipcf_CanPartHeader_st) + 16u;
  if (data_size < kMinMsgLen) {
    CAN_LOG_E("Matrix5 message length = %u < %u invalid", data_size,
              kMinMsgLen);
    return ErrorCode::ERROR_CODE_PROTO_INVALID;
  }
  //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  MsgHeader_st *spi_header = reinterpret_cast<MsgHeader_st *>(data_ptr);
  if (spi_header->length + sizeof(MsgHeader_st) != data_size) {
    CAN_LOG_E("spi_header_->length = %u, length = %u", spi_header->length,
              data_size);
    return ErrorCode::ERROR_CODE_PROTO_INVALID;
  }

  uint32_t offset = sizeof(MsgHeader_st);
  Ipcf_MessageHeader_st *header_ipcf =
    //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
      reinterpret_cast<Ipcf_MessageHeader_st *>(data_ptr + offset);
  offset += sizeof(Ipcf_MessageHeader_st);
  if (first_counter_) {
    expect_rolling_count_ = header_ipcf->sequence;
    first_counter_ = false;
  }
  ErrorCode ret_status = ErrorCode::ERROR_CODE_SUCCESS;
  if (header_ipcf->sequence != expect_rolling_count_) {
    CAN_LOG_W(
        "check rolling counter failed. expect rolling count is %d, actual "
        "rolling count is %d",
        static_cast<int32_t>(expect_rolling_count_),
        static_cast<int32_t>(header_ipcf->sequence));
    ret_status = ErrorCode::ERROR_CODE_SEQUENCE_ABNORMAL;
  }
  expect_rolling_count_ = (header_ipcf->sequence + 1u) % 16u;

  if (header_ipcf->part_count == 0u || header_ipcf->part_count > 5u) {
    CAN_LOG_E("Invalid part count = %d", header_ipcf->part_count);
    return ErrorCode::ERROR_CODE_PROTO_INVALID;
  }

  int32_t frame_count = 0;
  uint64_t pack_timestamp = UINT64_MAX;
  CanFrame *signal_frame = frames.GetUserBufPtr();
  // Part0 - PartN
  for (uint8_t i = 0U; i < header_ipcf->part_count; i++) {
    Ipcf_CanPartHeader_st *part_head =
      //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
      //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        reinterpret_cast<Ipcf_CanPartHeader_st *>(data_ptr + offset);
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    offset += sizeof(Ipcf_CanPartHeader_st);
    pack_timestamp = std::min(pack_timestamp, part_head->time_stamp);
    for (uint16_t j = 0U; j < part_head->can_count; j++) {
      if (frame_count >= frames.GetUserBufSize()) {
        ret_status = ErrorCode::ERROR_CODE_CACHE_TOO_SMALL;
        break;
      }
      if (offset + sizeof(Ipcf_CanFrame_st) > data_size) {
        CAN_LOG_E(
            "Unpack data: bounds check failed, part: %u, can_count: %u, rawdata size: %u, expect offset "
            "= %lu",
            i, j, data_size, (offset + sizeof(Ipcf_CanFrame_st)));
        return ErrorCode::ERROR_CODE_PROTO_INVALID;
      }
      Ipcf_CanFrame_st *frameheader =
        //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          reinterpret_cast<Ipcf_CanFrame_st *>(data_ptr + offset);
      //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
      offset += sizeof(Ipcf_CanFrame_st);
      uint8_t can_type = static_cast<uint8_t>((frameheader->canid >> 30U) & 0x01U);
      signal_frame->time_stamp = part_head->time_stamp;
      signal_frame->canid = (frameheader->canid & 0x1FFFFFFFU);
      signal_frame->len = frameheader->dlc;
      auto data_len = canframe_data_standardlen.lower_bound(static_cast<int32_t>(frameheader->dlc));
      if (data_len == canframe_data_standardlen.end()) {
        CAN_LOG_E("Can frame dlc %u is wrong!", frameheader->dlc);
        return ErrorCode::ERROR_CODE_PROTO_INVALID;
      }
      if ((offset + frameheader->dlc) > data_size) {
        CAN_LOG_E(
            "Unpack data: bounds check failed, rawdata size: %u, expect offset "
            "= %u",
            data_size, (offset + frameheader->dlc));
        return ErrorCode::ERROR_CODE_PROTO_INVALID;
      }
      //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
      //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
      memcpy(signal_frame->data, reinterpret_cast<uint8_t *>(data_ptr + offset),
             static_cast<uint64_t>(frameheader->dlc));
      if (static_cast<uint8_t>(CanType::CANType_Can) == can_type) {
        signal_frame->can_type = static_cast<uint8_t>(CanType::CANType_Can);
        CAN_LOG_D("can id is 0x%X, time_stamp is %ld.", signal_frame->canid,
                  signal_frame->time_stamp);
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        signal_frame++;
        frame_count++;
      } else if (static_cast<uint8_t>(CanType::CANType_Canfd) == can_type) {
        signal_frame->can_type = static_cast<uint8_t>(CanType::CANType_Canfd);
        CAN_LOG_D("can id is 0x%X, time_stamp is %ld.", signal_frame->canid,
                  signal_frame->time_stamp);
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]         
        signal_frame++;
        frame_count++;
      } else {
        CAN_LOG_E("Unknown can type %u, drop the frame!", can_type);
      }
      offset += static_cast<uint32_t>(*data_len);
    }
  }

  if (offset == (static_cast<uint32_t>(sizeof(MsgHeader_st)) + static_cast<uint32_t>(spi_header->length))) {
    CAN_LOG_D("update frame_count: %d.", frame_count);
    frames.SetDataLen(frame_count);
    frames.SetTimestamp(static_cast<uint64_t>(TimeUtils::GetMonotonicMS()));
    frames.SetMcuTimestamp(pack_timestamp);
    CAN_LOG_D("update frame_count: %d. %ld, %ld", frame_count,
              frames.GetTimestamp(), frames.GetMcuTimestamp());
  }
  return ret_status;
}  // UnpackRawData

}  // namespace canhal
}  // namespace hobot
