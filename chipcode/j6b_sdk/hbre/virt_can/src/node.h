//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_NODE_H_
#define SRC_NODE_H_

// #include <memory>
#include <string>
#include <vector>
#include <nlohmann_json/json.hpp>
#include <fcntl.h>
#include "canhal/msg_type.h"
#include "type_def.h"

#define CLOCKFD 3
#define FD_TO_CLOCKID(fd)	((clockid_t) ((((uint32_t) ~fd) << 3) | CLOCKFD))
// #include "basic_comp/channel/io_channel.h"
// #include "basic_comp/protocol/protocol.h"

namespace hobot {
namespace canhal{

enum class NodeMode {
  NODE_MODE_R = 0,
  NODE_MODE_W,
  NODE_MODE_RW
};

struct ChannelInfo {
  DevType dev_type {DevType::DEV_INVALID};
  int32_t channel_id{-1};
  int32_t max_delay;
};

struct NodeParams {
  int32_t id {-1};
  std::string target_dev{};
  NodeMode mode {NodeMode::NODE_MODE_R};
  ChannelInfo channel_info;
  std::string protocol{};
};

class Protocol;
class IOChannel;

class Node {
 public:
  Node() {
    // do nothing.
  }
  virtual ~Node() = default;

  ErrorCode Init(const nlohmann::json& node);
  void Deinit();
  int32_t SendMsg(RawPack& data);
  ErrorCode RecvMsg(RawPack& data);
  int32_t SendMsg(CanFramePack& data);
  ErrorCode RecvMsg(CanFramePack& data);
  int32_t SendMsg(CanConfigPack& data);

  const std::string& GetTarget() const;
  const NodeMode& GetNodeMode() const;


 private:
  bool LoadConfigProfile (const nlohmann::json& node);

 private:
  NodeParams params_;
//   std:: string name_;
  std::shared_ptr<Protocol> proto_handler_{nullptr};
  std::shared_ptr<IOChannel> channel_{nullptr};
  int32_t err_cnt = 0;
  int64_t timeline = 0;
  int32_t fd = 0;
//   std::shared_ptr<DataQueue<CanFramePack>> can_frame_queue_{nullptr};
//   std::shared_ptr<DataQueue<RawPack>> raw_queue_{nullptr};
};

}
}

#endif // SRC_NODE_H_
