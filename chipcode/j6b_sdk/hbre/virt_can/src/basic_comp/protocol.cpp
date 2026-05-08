//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#include <cstring>
#include "protocol.h"
#include "basic_comp/channel.h"
#include "utils/log_utils.h"

#define CAN_FRAME_SUB_PAKE_MAX_COUNT 50

namespace hobot {
namespace canhal {

void Protocol::SetInputChannel(std::shared_ptr<IOChannel>& channel) {
  input_channel_ = channel;
}

void Protocol::SetOutputChannel(std::shared_ptr<IOChannel>& channel) {
  output_channel_ = channel;
}

int32_t Protocol::SendCanFrames(CanFramePack &frames) {
  CAN_LOG_D("SendCanFrames.");
  if (nullptr == output_channel_) {
    CAN_LOG_E("output_channel_ is nullptr.");
    return -1;
  }
  // socketcan don't need handle protocol
  if (output_channel_->GetDevType() == DevType::DEV_CAN) {
    return output_channel_->SendMsgData(frames);
  }
  RawPack raw_data(static_cast<std::int32_t>(CAN_HAL_RAW_MAX_COUNT));
  auto ret = PackRawData(frames, raw_data);
  if (ret != ErrorCode::ERROR_CODE_SUCCESS) {
    CAN_LOG_W("frame pack error\n");
    return static_cast<std::int32_t>(ret);
  }
  return output_channel_->SendMsgData(raw_data);
}

ErrorCode Protocol::GetCanFrames(CanFramePack &frames) {
  CAN_LOG_D("GetCanFrames.");
  if (nullptr == input_channel_) {
    CAN_LOG_E("input_channel_ is nullptr.");
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED;
  }
  frames.CleanAll();
  // socketcan don't need handle protocol
  if (input_channel_->GetDevType() == DevType::DEV_CAN) {
    return input_channel_->GetMsgData(frames);
  }
  raw_data_.CleanAll();
  auto recv_ret = input_channel_->GetMsgData(raw_data_);
  if (ErrorCode::ERROR_CODE_SUCCESS == recv_ret) {
    auto ret = UnpackRawData(raw_data_, frames);
    CAN_LOG_D("UnpackRawData ret:%d", (int)ret);

    if(ret != ErrorCode::ERROR_CODE_SUCCESS) {
      return ret;
    }

    if (ret != ErrorCode::ERROR_CODE_PROTO_INVALID && !frames.GetDataLen()) {
      CAN_LOG_D("not completed pack");
      int32_t protocol_frame_count = 0;
      while (true) {
        if (protocol_frame_count++ > CAN_FRAME_SUB_PAKE_MAX_COUNT) {
          raw_data_.CleanAll();
          CAN_LOG_E("protocol_frame_count > CAN_FRAME_SUB_PAKE_MAX_COUNT");
          return ErrorCode::ERROR_CODE_PROTO_INVALID;
        }
        // recv remain data
        raw_data_.CleanAll();
        if (ErrorCode::ERROR_CODE_SUCCESS !=
            input_channel_->GetMsgData(raw_data_)) {
          continue;
        }
        // try extract frames
        auto merge_ret = UnpackRawData(raw_data_, frames);

        if(merge_ret != ErrorCode::ERROR_CODE_SUCCESS) {
          return merge_ret;
        }

        if (merge_ret != ErrorCode::ERROR_CODE_PROTO_INVALID &&
            !frames.GetDataLen()) {
          continue;
        }
        return merge_ret;
      }
    }
    return ret;
  } else {
    return recv_ret;
  }
}

int32_t Protocol::SendCanConfigs(CanConfigPack &frames) {
  CAN_LOG_D("Enter Protocol::SendCanConfigs");
  if (nullptr == output_channel_) {
    CAN_LOG_E("output_channel_ is nullptr.");
    return -1;
  }
  if (output_channel_->GetDevType() == DevType::DEV_SPI || output_channel_->GetDevType() == DevType::DEV_IPCF) {
    RawPack raw_data(static_cast<std::int32_t>(CAN_HAL_RAW_MAX_COUNT));
    auto ret = PackRawData(frames, raw_data);
    if (ret != ErrorCode::ERROR_CODE_SUCCESS) {
      CAN_LOG_W("frame pack error\n");
      return static_cast<std::int32_t>(ret);
    }
    return output_channel_->SendMsgData(raw_data);
  }
  else {
    CAN_LOG_E("output_channel_ not support can config.");
    return -1;
  }
}
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
bool Protocol::MergeRaws(RawPack& target, RawPack& source) {
  //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
  if (target.GetDataLen() + source.GetDataLen() > target.GetUserBufSize()) {
    CAN_LOG_E("DATA LEN OVERFLOW!");
    return false;
  }
  //coverity[autosar_cpp14_m5_0_3_violation:SUPPRESS]
  //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
  memcpy(target.GetUserBufPtr() + target.GetDataLen(), source.GetUserBufPtr(), static_cast<uint32_t>(source.GetDataLen()));
  target.SetDataLen(target.GetDataLen() + source.GetDataLen());
  return true;
}

ErrorCode Protocol::UnpackRawData(RawPack &raw_msg, CanFramePack &frames) {
  static_cast<void>(raw_msg);
  static_cast<void>(frames);
  CAN_LOG_D("Enter Protocol::UnpackRawData");
  return ErrorCode::ERROR_CODE_SUCCESS;
}

ErrorCode Protocol::PackRawData(CanFramePack &frames, RawPack &raw_msg) {
  CAN_LOG_D("Enter Protocol::PackRawData");
  static_cast<void>(raw_msg);
  static_cast<void>(frames);
  return ErrorCode::ERROR_CODE_SUCCESS;
}

ErrorCode Protocol::PackRawData(CanConfigPack &config_data, RawPack &raw_msg) {
  CAN_LOG_D("Enter Protocol::PackRawData CanConfig");
  static_cast<void>(config_data);
  static_cast<void>(raw_msg);
  return ErrorCode::ERROR_CODE_SUCCESS;
}
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
bool Protocol::IsCompletedPack(RawPack& pack) {
  static_cast<void>(pack);
  return true;
}

// void Protocol::SetDescription(std::string dis) {
//   description_ = dis;
// };

// const std::string &Protocol::GetDescription() const { return description_; };
 //coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
const std::string &Protocol::GetName() const { return name_; }
}  // namespace canhal
}  // namespace hobot
