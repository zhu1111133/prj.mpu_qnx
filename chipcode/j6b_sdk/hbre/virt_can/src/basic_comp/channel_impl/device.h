//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_IO_DEV_H_
#define SRC_BASIC_COMP_CHANNEL_IO_DEV_H_

#include <memory>
#include <atomic>
#include <nlohmann_json/json.hpp>
#include "channel.h"
#include "type_def.h"

namespace hobot {
namespace canhal {

enum class ChannelStatus {
  CHANNEL_STATUS_INVALID = 0,
  CHANNEL_STATUS_IDLE = 1,
  CHANNEL_STATUS_OCCUPIED
};

class IODev {
 public:
  IODev(DevType type) : inited_(false), type_(type) {
    // do nothing.
  }
  ~IODev() = default;
  virtual ErrorCode Init(const nlohmann::json& config) = 0;
  virtual void Denit() = 0;
  virtual ErrorCode InitChannel(int32_t id) = 0;
  virtual void DeinitChannel(int32_t id) = 0;
  virtual ErrorCode GetMsgData(int32_t id, RawPack& buf) = 0;
  virtual int32_t SendMsgData(int32_t id, RawPack& buf) = 0;
  virtual ErrorCode GetMsgData(int32_t id, CanFramePack &frames) {
    static_cast<void>(id);
    static_cast<void>(frames);
    return ErrorCode::ERROR_CODE_SUCCESS;
  };
  virtual int32_t SendMsgData(int32_t id, CanFramePack &frames) {
    static_cast<void>(id);
    static_cast<void>(frames);
    return 0;
  };

  DevType GetType() { return type_; }

 protected:
  std::atomic_bool inited_;
  DevType type_;

 private:
  std::unordered_map<int32_t, ChannelStatus> channel_status_;  // <id, channel>
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_IO_DEV_H_
