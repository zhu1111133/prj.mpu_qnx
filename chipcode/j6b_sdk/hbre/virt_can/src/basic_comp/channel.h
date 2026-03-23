//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_BASIC_COMP_CHANNEL_IO_CHANNEL_H_
#define SRC_BASIC_COMP_CHANNEL_IO_CHANNEL_H_

#include <memory>
#include "type_def.h"

namespace hobot {
namespace canhal {

class IODev;
class IOChannel {
 public:
  //coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
  IOChannel(std::shared_ptr<IODev> dev, int32_t id)
      : channel_id_(id), dev_(dev) {
    // do nothing.
  }
  ~IOChannel() = default;

  ErrorCode InitChannel();
  void DeinitChannel();
  ErrorCode GetMsgData(RawPack &buf);
  int32_t SendMsgData(RawPack &buf);
  ErrorCode GetMsgData(CanFramePack& buf);
  int32_t SendMsgData(CanFramePack &buf);
  DevType GetDevType();

 private:
  int32_t channel_id_;
  std::shared_ptr<IODev> dev_;
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_IO_CHANNEL_H_