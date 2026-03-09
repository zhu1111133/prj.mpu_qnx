//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_BASIC_COMPS_MGR_H_
#define SRC_BASIC_COMPS_MGR_H_

#include <memory>
#include <mutex>
#include <unordered_map>
#include <nlohmann_json/json.hpp>
#include "type_def.h"
#include "protocol.h"
#include "channel.h"

namespace hobot {
namespace canhal {

struct ProtocolComp {
  std::shared_ptr<Protocol> protocol_ptr {nullptr};
  uint32_t used_count{0u};
};

struct ChannelComp {
  std::shared_ptr<IOChannel> channel_ptr {nullptr};
  uint32_t used_count{0u};
};

class ChannelConstructor;
class CompsMgr {
 public:
  static CompsMgr& Instance();

  ~CompsMgr() = default;

  ErrorCode Init(const nlohmann::json& config);
  ErrorCode Deinit();
  std::shared_ptr<IOChannel> ApplyChannel(DevType type, int32_t id);
  std::shared_ptr<Protocol> ApplyProtocol(std::string name);

  void ReleaseChannel(DevType type, int32_t id);
  void ReleaseProtocol(std::shared_ptr<Protocol> &protocol);

 private:
  /**
   * @brief register device channel json
   * @param[in] dev_type device type
   * @param[in] profile channel.json
   */
  ErrorCode RegisterDevice(DevType dev_type, std::string profile);
  void UnregisterDevices();

 private:
  CompsMgr() = default;
  CompsMgr(const CompsMgr&) = default;
  std::unique_ptr<ChannelConstructor> channel_constructor_;
  // std::unordered_map<std::string, ProtocolComp> proto_handlers_;
  std::unordered_map<DevType, std::unordered_map<int32_t, ChannelComp>> channels_;
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMPS_MGR_H_