//
// Copyright 2023 Horizon Robotics.
//

#ifndef SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_TX_PROTOCOL_H_
#define SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_TX_PROTOCOL_H_

#include "basic_comp/protocol.h"

namespace hobot {
namespace canhal {

class MatrixTxProtocol : public Protocol {
 public:
  MatrixTxProtocol() : Protocol("built_0.2") {
    // do nothing.
  }

  ~MatrixTxProtocol() = default;
  ErrorCode PackRawData(CanFramePack &frames, RawPack &raw_msg) override;
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_PROTOCOL_IMPL_MATRIX_TX_PROTOCOL_H_
