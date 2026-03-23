//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_PROTOCOL_H_
#define SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_PROTOCOL_H_

#include "basic_comp/protocol.h"

namespace hobot {
namespace canhal {

class MatrixProtocol : public Protocol {
 public:
  MatrixProtocol() : Protocol("built_0.1") {
    // do nothing.
  }

  ~MatrixProtocol() = default;
  ErrorCode UnpackRawData(RawPack &raw_msg, CanFramePack &frames) override;

 private:
  uint8_t expect_rolling_count_{0u};
  bool first_counter_{true};
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_PROTOCOL_H_
