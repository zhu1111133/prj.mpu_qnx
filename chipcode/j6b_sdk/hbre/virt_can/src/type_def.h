//
// Copyright 2023 Horizon Robotics.
//

#ifndef SRC_TYPE_DEF_H_
#define SRC_TYPE_DEF_H_

#include <string>
#include "canhal/msg_type.h"
#include "canhal/can_hal_type_def.h"

namespace hobot {
namespace canhal {

struct IOChannelInfo {
  DevType type_ {DevType::DEV_INVALID};
  uint8_t channel_id_ {0};
};

struct MsgChannelInfo {
  uint8_t id_ {0};
  std::vector<std::string> groups_;
  IOChannelInfo channel_;
  std::string protocol {"standard"};
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_TYPE_DEF_H_