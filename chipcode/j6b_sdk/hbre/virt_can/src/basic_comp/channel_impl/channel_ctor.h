//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_CTOR_H_
#define SRC_BASIC_COMP_CHANNEL_CTOR_H_

#include <memory>
#include <nlohmann_json/json.hpp>
#include <unordered_map>

#include "type_def.h"

namespace hobot {
namespace canhal {

class IODev;
class IOChannel;
class ChannelConstructor {
 public:
  ChannelConstructor() = default;
  ~ChannelConstructor() = default;
  // create IO channel from DEV_TYPE and id
  std::shared_ptr<IOChannel> CreateChannel(DevType type, int32_t id);
  // register dev creator
  bool RegisterDevice(DevType type, const nlohmann::json& config);
  void UnregisterDevice();

 private:
  bool CreateAndInitDevObj(DevType type, const nlohmann::json& config);
 private:
   std::unordered_map<DevType, std::shared_ptr<IODev>> devs_;
};

}
}

#endif  // SRC_BASIC_COMP_CHANNEL_CTOR_H_
