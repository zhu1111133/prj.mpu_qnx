//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_CAN_HAL_IMPL_H_
#define SRC_CAN_HAL_IMPL_H_

#include <memory>
#include <string>
#include <unordered_map>
#include "canhal/can_hal.h"
#include <atomic>
#include "node.h"

namespace hobot {
namespace canhal {

class CanHalImpl : public CanHal {
 public:
  CanHalImpl() = default;
  virtual ~CanHalImpl() = default;
  virtual ErrorCode Init();
  virtual ErrorCode Deinit();
  virtual int32_t SendMsg(const std::string target, RawPack &data);
  virtual ErrorCode RecvMsg(const std::string target, RawPack &data);
  virtual int32_t SendMsg(const std::string target, CanFramePack &data);
  virtual ErrorCode RecvMsg(const std::string target, CanFramePack &data);
  virtual int32_t SendMsg(const std::string target, CanConfigPack &data);

 private:
  ErrorCode CreateAndInitNode(const nlohmann::json &node);
  static bool NodeTargetValid(const nlohmann::json &node);

 private:
  std::unordered_map<std::string, std::shared_ptr<Node>>
      read_nodes;  // <dev - node>
  std::unordered_map<std::string, std::shared_ptr<Node>>
      write_nodes;  // <dev - node>
  std::atomic_bool inited_{false};
};

}  // namespace canhal
}  // namespace hobot

#endif  //  SRC_CAN_HAL_IMPL_H_
