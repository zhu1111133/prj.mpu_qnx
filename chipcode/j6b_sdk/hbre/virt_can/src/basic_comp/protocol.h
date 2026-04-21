//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_BASIC_COMP_CHANNEL_PROTOCOL_H_
#define SRC_BASIC_COMP_CHANNEL_PROTOCOL_H_

#include <memory>
#include <string>
#include <vector>
#include "type_def.h"

namespace hobot {
namespace canhal {

#define CAN_HAL_RAW_MAX_COUNT 4096U

class IOChannel;
class Protocol {
 public:
  //coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
  Protocol(std::string name)
      : name_(name),
        description_(""),
        input_channel_(nullptr),
        raw_data_(static_cast<std::int32_t>(CAN_HAL_RAW_MAX_COUNT)) {
    // do nothing
  }
  virtual ~Protocol() = default;
  void SetInputChannel(std::shared_ptr<IOChannel>& channel);
  void SetOutputChannel(std::shared_ptr<IOChannel>& channel);
  ErrorCode GetCanFrames(CanFramePack &frames);
  int32_t SendCanFrames(CanFramePack &frames);
  int32_t SendCanConfigs(CanConfigPack &frames);
  // void SetDescription(std::string dis);
  // const std::string &GetDescription() const;
  const std::string &GetName() const;

 protected:
  virtual bool IsCompletedPack(RawPack& pack);

  virtual ErrorCode UnpackRawData(RawPack &raw_msg, CanFramePack &frames);
  virtual ErrorCode PackRawData(CanFramePack &frames, RawPack &raw_msg);
  virtual ErrorCode PackRawData(CanConfigPack &config_data, RawPack &raw_msg);

 private:
  bool MergeRaws(RawPack& target, RawPack& source);
 private:
  std::string name_;
  std::string description_;
  std::shared_ptr<IOChannel> input_channel_;
  std::shared_ptr<IOChannel> output_channel_;
  RawPack raw_data_;
};

}  // namespace canhal
}  // namespace hobot

#endif //  SRC_BASIC_COMP_CHANNEL_PROTOCOL_H_
