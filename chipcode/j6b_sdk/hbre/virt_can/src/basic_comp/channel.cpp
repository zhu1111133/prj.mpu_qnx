//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#include "channel.h"
#include "device.h"
#include "utils/log_utils.h"

namespace hobot {
namespace canhal {

ErrorCode IOChannel::InitChannel() {
  CAN_LOG_T("Enter IOChannel::InitChannel");
  if (nullptr != dev_) {
    return dev_->InitChannel(channel_id_);
  }
  return ErrorCode::ERROR_CODE_IO_CHANNEL_INIT_FAILED;
}

void IOChannel::DeinitChannel() {
  CAN_LOG_T("Enter IOChannel::DeinitChannel");
  if (nullptr != dev_) {
    dev_->DeinitChannel(channel_id_);
  }
}

ErrorCode IOChannel::GetMsgData(RawPack &buf) {
  CAN_LOG_T("Enter IOChannel::GetMsgData");
  if (nullptr != dev_) {
    return dev_->GetMsgData(channel_id_, buf);
  }
  return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED;
}

ErrorCode IOChannel::GetMsgData(CanFramePack &frames) {
  CAN_LOG_T("Enter IOChannel::GetMsgData");
  if (nullptr != dev_) {
    return dev_->GetMsgData(channel_id_, frames);
  }
  return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED;
}

int32_t IOChannel::SendMsgData(RawPack &buf) {
  CAN_LOG_T("Enter IOChannel::SendMsgData\n");
  if (nullptr != dev_) {
    return dev_->SendMsgData(channel_id_, buf);
  }
  CAN_LOG_D("IOChannel::SendMsgData failed");
  return -1;
}

DevType IOChannel::GetDevType() { return dev_->GetType(); }

int32_t IOChannel::SendMsgData(CanFramePack &buf) {
  CAN_LOG_T("Enter IOChannel::SendMsgData");
  if (nullptr != dev_) {
    return dev_->SendMsgData(channel_id_, buf);
  }
  CAN_LOG_D("IOChannel::SendMsgData failed");
  return -1;
}

}  // namespace canhal
}  // namespace hobot
