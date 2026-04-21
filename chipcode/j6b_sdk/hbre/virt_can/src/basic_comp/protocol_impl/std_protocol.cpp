//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include "std_protocol.h"

#include <algorithm>
#include <cstring>

#include "canhal/msg_type.h"
#include "utils/log_utils.h"
namespace {
// EndianSwap 16bit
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

 //coverity[autosar_cpp14_a7_2_3_violation:SUPPRESS]
typedef enum {
  HB_CAN2ETH_MSG_STARTFLG_0 = 0,
  HB_CAN2ETH_MSG_STARTFLG_1 = 1,
  HB_CAN2ETH_MSG_STARTFLG_2 = 2,
  HB_CAN2ETH_MSG_STARTFLG_3 = 3,
  HB_CAN2ETH_MSG_STARTFLG_4 = 4,
  HB_CAN2ETH_MSG_FRAMETYPE = 5,
  HB_CAN2ETH_MSG_COUNT = 6,
  HB_CAN2ETH_MSG_RESERVED = 7,
  HB_CAN2ETH_MSG_LENGTH0 = 8,
  HB_CAN2ETH_MSG_LENGTH1 = 9,
  HB_CAN2ETH_MSG_DATA = 10,
  HB_CAN2ETH_MSG_CRC0 = 11,
  HB_CAN2ETH_MSG_CRC1 = 12,
  HB_CAN2ETH_MSG_ENDFLAG0 = 13,
  HB_CAN2ETH_MSG_ENDFLAG1 = 14,
  HB_CAN2ETH_MSG_ENDFLAG2 = 15,
  HB_CAN2ETH_MSG_ENDFLAG3 = 16
} HB_can2eth_idx_type;

}  // namespace

namespace hobot {
namespace canhal {
#pragma pack(1)
struct StandardProtoHeader {
  uint8_t frame_head;  //< frame_head of the signals
  uint8_t type;
  uint8_t type_para;
  uint8_t magic_data1;
  uint8_t magic_data2;
  uint8_t frame_type;
  uint8_t count;
  uint8_t reserved5;
  uint16_t length;
};

struct CanFrameHeader {
  uint64_t time_stamp;
  uint32_t canid;
  uint8_t counter;
  uint8_t frame_type;
  uint8_t channel;
  uint8_t length;
};
#pragma pack()

constexpr uint16_t kHeaderLength = 10U;
constexpr uint16_t kBottomLength = 6U;
//coverity[autosar_cpp14_m0_1_4_violation:SUPPRESS]
constexpr uint8_t kStandardCanId = 0U;
//coverity[autosar_cpp14_m0_1_4_violation:SUPPRESS]
constexpr uint8_t kExtendedCanId = 1U;
//coverity[autosar_cpp14_m0_1_4_violation:SUPPRESS]
constexpr uint8_t kStandardCanfdId = 2U;
//coverity[autosar_cpp14_m0_1_4_violation:SUPPRESS]
constexpr uint8_t kExtendedCanfdId = 3U;
//coverity[autosar_cpp14_m0_1_4_violation:SUPPRESS]
constexpr uint16_t kDataLengthMax = 3600U;
//coverity[autosar_cpp14_m0_1_4_violation:SUPPRESS]
constexpr uint16_t kCanFrameHeaderLen = sizeof(CanFrameHeader);

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
inline uint32_t GetMessageLength(uint16_t length_in_header) {
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  return static_cast<uint32_t>(kHeaderLength + kBottomLength + length_in_header);
}

//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
inline bool PackageCheckCrc(const uint8_t *data, uint16_t data_len) {
  uint16_t crc = 0U;
  for (uint16_t i = 0U; i < data_len - kBottomLength; i++) {
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    crc += *(data + i);
  }
  const uint16_t expected_crc =
   //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
   //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
      *reinterpret_cast<const uint16_t *>(data + data_len - kBottomLength);
  CAN_LOG_E("CRC expect %04x actual %04x", EndianSwap16Bit(expected_crc), crc);
  return (crc == EndianSwap16Bit(expected_crc));
}

inline void PackageCrc(uint8_t *data, uint16_t data_len) {
  uint16_t crc = 0U;
  for (uint16_t i = 0U; i < data_len - kBottomLength; i++) {
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    crc += *(data + i);
  }
  //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  *((uint16_t *)(data + data_len - kBottomLength)) = EndianSwap16Bit(crc);

}


ErrorCode StdProtocol::ExtractCanFrames(const uint8_t *input_data,
                                        uint16_t data_len,
                                        CanFramePack &frames) {
  uint16_t offset{0u};
  int32_t frame_count{frames.GetDataLen()};
  uint64_t pack_timestamp = UINT64_MAX;
  CanFrame *single_frame = nullptr;
  ErrorCode return_value{ErrorCode::ERROR_CODE_SUCCESS};
  while (offset + kCanFrameHeaderLen < data_len) {
    if (frame_count >= frames.GetUserBufSize()) {
      return_value = ErrorCode::ERROR_CODE_CACHE_TOO_SMALL;
      break;
    }
    single_frame =
     //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
     //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        reinterpret_cast<CanFrame *>(frames.GetUserBufPtr() + frame_count);
    const CanFrameHeader *canframe_header =
     //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
     //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        reinterpret_cast<const CanFrameHeader *>(input_data + offset);
    offset += kCanFrameHeaderLen;
    // can frame rolling counter
    if (first_counter_) {
      canframe_counter_ = canframe_header->counter;
      first_counter_ = false;
    }

    if (canframe_header->counter != canframe_counter_) {
      CAN_LOG_W("frame sequence is discontinuous, expect %u, actual %u",
                (canframe_counter_), canframe_header->counter);
      return_value = ErrorCode::ERROR_CODE_SEQUENCE_ABNORMAL;
    }
    canframe_counter_ = canframe_header->counter + 1U;
    if (canframe_header->frame_type == kStandardCanId || canframe_header->frame_type == kExtendedCanId) {
      single_frame->can_type = static_cast<uint8_t>(CanType::CANType_Can);
    } else if (canframe_header->frame_type == kStandardCanfdId || canframe_header->frame_type == kExtendedCanfdId) {
      single_frame->can_type = static_cast<uint8_t>(CanType::CANType_Canfd);
    } else {
      offset += (kCanFrameHeaderLen + canframe_header->length);
      CAN_LOG_W("can type [%d] is not support", canframe_header->frame_type);
      continue;
    }
    single_frame->time_stamp = EndianSwap64Bit(canframe_header->time_stamp);
    single_frame->canid = EndianSwap32Bit(canframe_header->canid);
    single_frame->can_channel = canframe_header->channel;
    single_frame->len = canframe_header->length;
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    memcpy(single_frame->data, input_data + offset, static_cast<uint64_t>(canframe_header->length));
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    offset += single_frame->len;
    pack_timestamp = std::min(pack_timestamp, single_frame->time_stamp);
    CAN_LOG_T("ETH recv: canid %x channel %d type %d len %d ts %lu",
              single_frame->canid, static_cast<int>(single_frame->can_channel),
              static_cast<int>(single_frame->can_type),
              static_cast<int>(single_frame->len), single_frame->time_stamp);
    ++frame_count;
  }
  CAN_LOG_D("offset = %u, msg_len = %d", offset, data_len);
  if (offset == data_len) {
    frames.SetTimestamp(static_cast<uint64_t>(TimeUtils::GetMonotonicMS()));
    frames.SetMcuTimestamp(pack_timestamp);
    frames.SetDataLen(frame_count);
    CAN_LOG_D("EXTRACT %d frames", frame_count);
    return return_value;
  }
  return_value = ErrorCode::ERROR_CODE_PROTO_INVALID;
  return return_value;
}

ErrorCode StdProtocol::UnpackRawData(RawPack &raw_msg, CanFramePack &frames) {
  ErrorCode return_value{ErrorCode::ERROR_CODE_SUCCESS};
 //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  uint16_t recv_len = static_cast<uint16_t>(raw_msg.GetDataLen());
  //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
  uint8_t *data = reinterpret_cast<uint8_t *>(raw_msg.GetUserBufPtr());
  //The following commented code is used for CRC error-checking self-testing.
  //data[7]= data[7]+1;
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  for (uint16_t i = 0U; i < recv_len; i++) {
    switch (pkg_state_) {
      case HB_CAN2ETH_MSG_STARTFLG_0: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == 0xa5U) {
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          if (((i + 4U) < recv_len) && (data[i + 1U] == 0x3cU) &&
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
              (data[i + 2U] == 0x96U) && (data[i + 3U] == 0x5aU) && (data[i + 4U] == 0xa5U)) {
            //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
            //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
            msg_data_crc_ = static_cast<std::uint16_t>(data[i]) + static_cast<std::uint16_t>(data[i + 1U]) + \
            //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
            static_cast<std::uint16_t>(data[i + 2U]) + static_cast<std::uint16_t>(data[i + 3U]) + static_cast<std::uint16_t>(data[i + 4U]);  // 0x276;
            pkg_state_ = HB_CAN2ETH_MSG_FRAMETYPE;
            i = i + 4U;
          } else {
            //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
            msg_data_crc_ = data[i];
            pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_1;
          }
        }
      } break;
      case HB_CAN2ETH_MSG_STARTFLG_1: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == 0x3cU) {
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          msg_data_crc_ += data[i];
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_2;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("Startflag1 not match 0x3c %x", data[i]);
        }
      } break;
      case HB_CAN2ETH_MSG_STARTFLG_2: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == 0x96U) {
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          msg_data_crc_ += data[i];
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_3;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("Startflag2 not match 0x96 %x", data[i]);
        }
      } break;
      case HB_CAN2ETH_MSG_STARTFLG_3: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == 0x5aU) {
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          msg_data_crc_ += data[i];
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_4;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_I("Startflag3 not match 0x5a %x", data[i]);
        }
      } break;
      case HB_CAN2ETH_MSG_STARTFLG_4: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == 0xa5U) {
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          msg_data_crc_ += data[i];
          pkg_state_ = HB_CAN2ETH_MSG_FRAMETYPE;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_I("Startflag4 not match 0xa5 %x", data[i]);
        }
      } break;
      case HB_CAN2ETH_MSG_FRAMETYPE: {
        //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        msg_data_crc_ += data[i];
        pkg_state_ = HB_CAN2ETH_MSG_COUNT;
      } break;
      case HB_CAN2ETH_MSG_COUNT: {
        // message rolling counter
        //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        msg_data_crc_ += data[i];
        pkg_state_ = HB_CAN2ETH_MSG_RESERVED;
      } break;
      case HB_CAN2ETH_MSG_RESERVED: {
        //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        msg_data_crc_ += data[i];
        pkg_state_ = HB_CAN2ETH_MSG_LENGTH0;
      } break;
      case HB_CAN2ETH_MSG_LENGTH0: {
        //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        msg_data_len_ = (static_cast<std::uint16_t>(data[i]) << 8U);
        //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        msg_data_crc_ += data[i];
        pkg_state_ = HB_CAN2ETH_MSG_LENGTH1;
      } break;
      case HB_CAN2ETH_MSG_LENGTH1: {
        //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        msg_data_len_ += static_cast<std::uint16_t>(data[i]);
        if (msg_data_len_ > HOBOT_CAN_HAL_STD_MSG_MAX_LEN) {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          CAN_LOG_D("Message Length=%d exceed max", msg_data_len_);
        } else {
          bufidx_ = 0U;
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          msg_data_crc_ += data[i];
          pkg_state_ = HB_CAN2ETH_MSG_DATA;
        }
      } break;
      case HB_CAN2ETH_MSG_DATA: {  // save data which in message
        if (((i + msg_data_len_) <= recv_len) && (bufidx_ == 0U)) {
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          memcpy(&msg_data_[0], &data[i], static_cast<std::uint64_t>(msg_data_len_));
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          for (uint32_t j = static_cast<std::uint32_t>(i); j < static_cast<std::uint32_t>(msg_data_len_ + i); j++) {
            //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
            //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
            msg_data_crc_ += data[j];
          }
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          i = i + msg_data_len_ - 1U;
          pkg_state_ = HB_CAN2ETH_MSG_CRC0;
        } else {
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          msg_data_[bufidx_] = data[i];
          //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          msg_data_crc_ += data[i];
          bufidx_++;
          if (bufidx_ >= msg_data_len_) {
            pkg_state_ = HB_CAN2ETH_MSG_CRC0;
          }
        }
      } break;
      case HB_CAN2ETH_MSG_CRC0: {  // crc0
       //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
        uint8_t *ptr_calCrc = reinterpret_cast<uint8_t *>(&msg_data_crc_);
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (ptr_calCrc[1] == data[i]) {
          pkg_state_ = HB_CAN2ETH_MSG_CRC1;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          return_value = ErrorCode::ERROR_CODE_CRC_ERROR;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("Crc0 = %x not match %x,%x,%x,%x", data[i], msg_data_crc_,
                    data[i - 1U], data[i + 1U], data[i + 2U]);
        }
      } break;
      case HB_CAN2ETH_MSG_CRC1: {  // crc1
       //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
        uint8_t *ptr_calCrc = reinterpret_cast<uint8_t *>(&msg_data_crc_);
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (ptr_calCrc[0] == data[i]) {
          pkg_state_ = HB_CAN2ETH_MSG_ENDFLAG0;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          return_value = ErrorCode::ERROR_CODE_CRC_ERROR;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("Crc1 =%x not match %x", data[i], msg_data_crc_);
        }
      } break;
      case HB_CAN2ETH_MSG_ENDFLAG0: {  // end flag
      //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == '\n') {
          pkg_state_ = HB_CAN2ETH_MSG_ENDFLAG1;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("endflag1= %x not match '\\n'", data[i]);
        }
      } break;
      case HB_CAN2ETH_MSG_ENDFLAG1: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == '\n') {
          pkg_state_ = HB_CAN2ETH_MSG_ENDFLAG2;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("endflag2=%x not match '\\n'", data[i]);
        }
      } break;
      case HB_CAN2ETH_MSG_ENDFLAG2: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == '\t') {
          pkg_state_ = HB_CAN2ETH_MSG_ENDFLAG3;
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("endflag3=%x not match '\\t'", data[i]);
        }
      } break;
      case HB_CAN2ETH_MSG_ENDFLAG3: {
        //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
        if (data[i] == '\t') {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          // message is valid, extract can frames
          CAN_LOG_T("recv len = %u, msg data len = %u, i = %u", recv_len,
                    msg_data_len_, i);
          ErrorCode extract_ret =
              ExtractCanFrames(msg_data_.data(), msg_data_len_, frames);
          return_value =
              (return_value == ErrorCode::ERROR_CODE_SEQUENCE_ABNORMAL)
                  ? (ErrorCode::ERROR_CODE_SEQUENCE_ABNORMAL)
                  : (extract_ret);
        } else {
          pkg_state_ = HB_CAN2ETH_MSG_STARTFLG_0;
          //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
          CAN_LOG_D("endflag4=%x not match '\\t'", data[i]);
        }
      } break;
      default:
        //
        break;
    }
  }
  return return_value;
}

ErrorCode StdProtocol::PackRawData(CanFramePack &frames, RawPack &raw_msg) {
  uint8_t *data_ptr = raw_msg.GetUserBufPtr();

  StandardProtoHeader *header =
   //coverity[autosar_cpp14_a5_2_4_violation:SUPPRESS]
      reinterpret_cast<StandardProtoHeader *>(data_ptr);
  header->frame_head = 0xa5U;
  header->type = 0x3cU;
  header->type_para = 0x96U;
  header->magic_data1 = 0x5aU;
  header->magic_data2 = 0xa5U;
  header->frame_type = (static_cast<CanFrame*>(frames.GetUserBufPtr()))->can_type;
  // package rolling counter
  static uint8_t package_rolling_counter = 0U;
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  header->count = package_rolling_counter++;

  uint16_t offset{kHeaderLength};
  CanFrame *single_frame = frames.GetUserBufPtr();
  CanFrameHeader *frame_header = nullptr;
  for (uint32_t i = 0U; i < static_cast<uint32_t>(frames.GetDataLen()); i++) {
    // copy frame header
    if ((offset + sizeof(CanFrameHeader)) > (CAN_HAL_RAW_MAX_COUNT - kBottomLength)) {
      CAN_LOG_E("send len %d over max value %d. index: %d", offset, CAN_HAL_RAW_MAX_COUNT, i);
      return ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW;
    }
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    memcpy(data_ptr + offset, single_frame, sizeof(CanFrameHeader));
    //coverity[ autosar_cpp14_a5_2_2_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    frame_header = (CanFrameHeader*)(data_ptr + offset);
    // time_stamp and can id use big endian
    frame_header->time_stamp = EndianSwap64Bit(static_cast<std::uint64_t>(frame_header->time_stamp));
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    frame_header->canid = EndianSwap32Bit(frame_header->canid);

    // copy frame data
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    if ((offset + single_frame->len) > (CAN_HAL_RAW_MAX_COUNT - kBottomLength)) {
      CAN_LOG_E("send len %d over max value %d", offset, CAN_HAL_RAW_MAX_COUNT);
      return ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW;
    }
    offset += sizeof(CanFrameHeader);
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    memcpy(data_ptr + offset, single_frame->data, static_cast<std::uint64_t>(single_frame->len));
    offset += single_frame->len;
    //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    single_frame++;
  }
  header->length = EndianSwap16Bit(static_cast<std::uint16_t>(offset - kHeaderLength));
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  raw_msg.SetDataLen(static_cast<int32_t>(offset + kBottomLength));

  // package crc
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  PackageCrc(raw_msg.GetUserBufPtr(), static_cast<uint16_t>(raw_msg.GetDataLen()));
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  uint8_t *bottom = (data_ptr + offset + (kBottomLength - 4U));
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  bottom[0] = '\n';
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  bottom[1] = '\n';
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  bottom[2] = '\t';
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  bottom[3] = '\t';
  CAN_LOG_D("eth pack len %d", raw_msg.GetDataLen());

  return ErrorCode::ERROR_CODE_SUCCESS;
}

}  // namespace canhal
}  // namespace hobot
