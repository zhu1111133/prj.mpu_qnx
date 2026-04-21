//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_STD_PROTOCOL_H_
#define SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_STD_PROTOCOL_H_

#include <array>
#include "basic_comp/protocol.h"
#include "src/const_def.h"

namespace hobot {
namespace canhal {

class StdProtocol : public Protocol {
 public:
  //coverity[autosar_cpp14_a12_1_1_violation:SUPPRESS]
  StdProtocol() : Protocol("built_1.0") {
    // do nothing.
  }

  ~StdProtocol() = default;

 protected:
  virtual ErrorCode UnpackRawData(RawPack& raw_msg,
                                CanFramePack& frames);
  virtual ErrorCode PackRawData(CanFramePack &frames, RawPack &raw_msg);

 private:
  // extract frames from package
  ErrorCode ExtractCanFrames(const uint8_t *input_data, uint16_t data_len,
                           CanFramePack &frames);
 //coverity[autosar_cpp14_a12_1_1_violation:SUPPRESS]
  std::array<uint8_t, HOBOT_CAN_HAL_STD_MSG_MAX_LEN> msg_data_;
  // current msg data length, <= 3600 required
  uint16_t msg_data_len_{0u};
  uint8_t pkg_state_{0u};
  uint16_t bufidx_{0u};
  uint16_t msg_data_crc_{0u};
  uint8_t canframe_counter_{0u};
  bool first_counter_{true};
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_STD_PROTOCOL_H_
