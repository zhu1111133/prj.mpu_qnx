//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_CAN_CONFIG_PROTOCOL_H_
#define SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_CAN_CONFIG_PROTOCOL_H_

#include "basic_comp/protocol.h"
#include "canhal/msg_type.h"

namespace hobot {
namespace canhal {
  
class MatrixCanConfigProtocol : public Protocol {
 public:
  MatrixCanConfigProtocol() : Protocol("built_0.3") {
    // do nothing.
  }

  ~MatrixCanConfigProtocol() = default;
  ErrorCode PackRawData(CanConfigPack &config_data, RawPack &raw_msg) override;
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_TX_PROTOCOL_H_
