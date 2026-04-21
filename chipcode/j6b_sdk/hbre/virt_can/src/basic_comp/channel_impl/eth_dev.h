//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_ETH_DEV_H_
#define SRC_BASIC_COMP_CHANNEL_ETH_DEV_H_

#include <string>
#include <unordered_map>
#include "device.h"

namespace hobot {
namespace canhal {

struct EthChannelInfo {
  int32_t socket_id_ {-1};
  std::string ip_addr {""};
  uint16_t port {0u};
  std::string link_type {"connect"};
  int32_t snd_timeo {0};
  int32_t recv_timeo {-1};
  int32_t wait_reconnect {0};
  std::atomic_bool inited {false};
};

class EthDev : public IODev{
  public:
   EthDev() : IODev(DevType::DEV_ETH), ts_recorder_(0) {
    // do nothing.
   }
   ~EthDev() = default;
  virtual ErrorCode Init(const nlohmann::json& config);
  virtual void Denit();
  virtual ErrorCode InitChannel(int32_t id);
  virtual void DeinitChannel(int32_t id);
  virtual ErrorCode GetMsgData(int32_t id, RawPack& buf);
  virtual int32_t SendMsgData(int32_t id, RawPack& buf);

 private:
  ErrorCode LoadChannelsInfo(const nlohmann::json& channels_info);
  ErrorCode CreateTCPSocket(const int32_t id);
  ErrorCode ConnectTargetService(const int32_t id);
  ErrorCode ReconnectTargetService(const int32_t id, const int32_t times = 5, bool first_connect = false);
  void CloseSocket(const int32_t id);

 private:
  std::unordered_map<int32_t, EthChannelInfo> channel_list_;  // <id, channel>
  int64_t ts_recorder_;
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_ETH_DEV_H_