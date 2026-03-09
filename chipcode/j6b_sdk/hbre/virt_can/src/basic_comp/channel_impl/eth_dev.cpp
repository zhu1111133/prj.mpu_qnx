//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include "eth_dev.h"
#include <arpa/inet.h>
#include <linux/tcp.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include "const_def.h"
#include "utils/file_utils.h"
#include "utils/log_utils.h"
#include "utils/time_utils.h"

#define CHECK_ETH_CHANNEL(id)                           \
  if (!inited_.load()) {                                \
    CAN_LOG_E("ETH dev is not inited");                 \
    return ErrorCode::ERROR_CODE_DEV_NOT_INITED;        \
  }                                                     \
  if (0u == channel_list_.count(id)) {                   \
    CAN_LOG_E("ETH id: %d is not support", (id));       \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;  \
  } else if (!channel_list_[id].inited.load()) {        \
    CAN_LOG_E("ETH id: %d is not inited", (id));        \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED; \
  } else {                                              \
  }

namespace hobot {
namespace canhal {

ErrorCode EthDev::Init(const nlohmann::json &config) {
  CAN_LOG_T("Enter EthDev::Init");
  if (inited_.load()) {
    CAN_LOG_E("SPI Dev is inited already.");
    return ErrorCode::ERROR_CODE_DEV_INITED_ALREADY;
  }

  if (config.contains("channels") && config["channels"].is_array()) {
    nlohmann::json channels_info = config["channels"];
    ErrorCode ret = LoadChannelsInfo(channels_info);
    if (ErrorCode::ERROR_CODE_SUCCESS == ret) {
      CAN_LOG_T("EthDev::Init successflly.");
      inited_.store(true);
    }
    return ret;
  }
  return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED;
}

void EthDev::Denit() {
  CAN_LOG_T("Enter EthDev::Denit");
  if (!inited_.load()) {
    CAN_LOG_T("SPI dev is not inited");
    return;
  }

  CAN_LOG_T("EthDev::Denit successflly.");
  return;
}

ErrorCode EthDev::InitChannel(int32_t id) {
  CAN_LOG_T("Enter InitChannel %d", id);
  if (!inited_.load()) {
    CAN_LOG_E("ETH dev is not inited");
    return ErrorCode::ERROR_CODE_DEV_NOT_INITED;
  }
  if (0u == channel_list_.count(id)) {
    CAN_LOG_E("channel %d is not exist", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;
  }
  if (channel_list_[id].inited.load()) {
    CAN_LOG_W("channel %d is inited already", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_INITED_ALREDY;
  }
  ErrorCode ret = CreateTCPSocket(id);
  if (ErrorCode::ERROR_CODE_SUCCESS == ret) {
    ret = ReconnectTargetService(id, HOBOT_CAN_HAL_ETH_CONNECT_TIMES, true);
    if (ErrorCode::ERROR_CODE_SUCCESS == ret) {
      channel_list_[id].inited.store(true);
    }
  }
  return ret;
}

void EthDev::DeinitChannel(int32_t id) {
  CAN_LOG_T("Enter DeinitChannel %d", id);
  // CHECK_ETH_CHANNEL(id);
  if (channel_list_[id].inited.load()) {
    channel_list_[id].inited.store(false);
    close(channel_list_[id].socket_id_);
  }
  CAN_LOG_T("DeinitChannel %d successfully", id);
}

ErrorCode EthDev::GetMsgData(int32_t id, RawPack &buf) {
  CHECK_ETH_CHANNEL(id);
  if (nullptr == buf.GetUserBufPtr() || 0 == buf.GetUserBufSize()) {
    CAN_LOG_E("user cache of id:%d is null", id);
    return ErrorCode::ERROR_CODE_CACHE_INVALID;
  }

  int32_t ret = recv(channel_list_[id].socket_id_, buf.GetUserBufPtr(),
                     buf.GetUserBufSize(), 0);
  if (0 < ret) {
    buf.SetDataLen(ret);
    buf.SetTimestamp(TimeUtils::GetMonotonicMS());
    ts_recorder_ = TimeUtils::GetMonotonicMS();
    return ErrorCode::ERROR_CODE_SUCCESS;
  } else if (ret == 0) {
    return ReconnectTargetService(id);
  } else {
    CAN_LOG_E("ETH recv of id:%d failed, ret is %d, %s", id, ret,
              strerror(errno));
    if (ts_recorder_ <=
        (TimeUtils::GetMonotonicMS() - channel_list_[id].wait_reconnect)) {
      return ReconnectTargetService(id);  // try to reconnect
    }
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }
}

int32_t EthDev::SendMsgData(int32_t id, RawPack &buf) {
  // CHECK_ETH_CHANNEL(id);
  if (nullptr == buf.GetUserBufPtr() || 0 == buf.GetDataLen()) {
    CAN_LOG_E("user cache of id:%d is null", id);
    return static_cast<int32_t>(ErrorCode::ERROR_CODE_CACHE_INVALID);
  }

  return send(channel_list_[id].socket_id_, buf.GetUserBufPtr(),
              buf.GetDataLen(), MSG_NOSIGNAL);
}

ErrorCode EthDev::LoadChannelsInfo(const nlohmann::json &channels_info) {
  CAN_LOG_T("Enter LoadChannelsInfo");
  if (channels_info.empty()) {
    CAN_LOG_E("No Channels config info");
    return ErrorCode::ERROR_CODE_DEV_NO_CHANNEL_CONFIG;
  }
  for (auto &channel_info : channels_info) {
    if (!channel_info.contains("id") || !channel_info.contains("channel")) {
      CAN_LOG_W(
          "Miss mzandatory configuration \
            item(id,channel)in channel config info.");
      continue;
    }
    // load channel id
    int32_t id =
        channel_info.value("id", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
    if (id < 0 || id > HOBOT_CAN_HAL_IO_CHANNEL_MAX_NUM) {
      CAN_LOG_E("id: %d is invalid.", id);
      return ErrorCode::ERROR_CODE_IO_CHANNEL_INVALID_ID;
    }

    // load channel info
    if (channel_info.contains("channel") &&
        channel_info["channel"].is_object()) {
      nlohmann::json channel = channel_info["channel"];
      channel_list_[id].ip_addr = channel.value("ip", "");
      channel_list_[id].port = channel.value<uint16_t>("port", 0u);
      channel_list_[id].snd_timeo = channel.value("snd_timeo", 100);
      channel_list_[id].recv_timeo = channel.value("recv_timeo", 100);
      channel_list_[id].wait_reconnect = channel.value("wait_reconnect", 2000);

      CAN_LOG_T(
          "channel %d, info: ip_addr %s, port %d, snd_timeo %d, recv_timeo %d, "
          "link_type %s",
          id, channel_list_[id].ip_addr.c_str(), channel_list_[id].port,
          channel_list_[id].snd_timeo, channel_list_[id].recv_timeo,
          channel_list_[id].link_type.c_str());
    } else {
      CAN_LOG_E("Missing configuration item of %d.", id);
      return ErrorCode::ERROR_CODE_DEV_NO_CHANNEL_CONFIG;
    }
  }
  return ErrorCode::ERROR_CODE_SUCCESS;
}

ErrorCode EthDev::CreateTCPSocket(const int32_t id) {
  CAN_LOG_T("Eth create socket");
  if (0u == channel_list_.count(id)) {
    CAN_LOG_E("create socket for channel: %d failed.", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;
  }
  // create socket obj
  int32_t sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    CAN_LOG_E("create socket for channel: %d failed.", id);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }

  // set SO_RCVTIMEO
  struct timeval recv_timeo {0, 0};
  memset(&recv_timeo, 0x00, sizeof(timeval));
  recv_timeo.tv_sec = static_cast<time_t>(channel_list_[id].recv_timeo / 1000);
  recv_timeo.tv_usec =
      static_cast<suseconds_t>((channel_list_[id].recv_timeo % 1000) * 1000);
  if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &recv_timeo, sizeof(timeval)) <
      0) {
    CAN_LOG_E("Set timeout value fail: %s", strerror(errno));
    CAN_LOG_E("setsockopt SO_RCVTIMEO for channel: %d failed.", id);
    close(sock);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }

  // set TCP_NODELAY switch
  int32_t no_delay_sw{1};
  if (setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, &no_delay_sw,
                 sizeof(int32_t)) < 0) {
    CAN_LOG_E("Close Nagle error: %s", strerror(errno));
    close(sock);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }

  // set SO_SNDTIMEO
  struct timeval snd_timeo {0, 0};
  snd_timeo.tv_sec = static_cast<time_t>(channel_list_[id].snd_timeo / 1000);
  snd_timeo.tv_usec =
      static_cast<suseconds_t>((channel_list_[id].snd_timeo % 1000) * 1000);
  if (setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &snd_timeo, sizeof(timeval)) <
      0) {
    CAN_LOG_E("Set send timeout value fail: %s", strerror(errno));
    close(sock);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }

  channel_list_[id].socket_id_ = sock;
  CAN_LOG_I("create socket, id = %d, sock = %d", id, sock);
  return ErrorCode::ERROR_CODE_SUCCESS;
}

ErrorCode EthDev::ConnectTargetService(const int32_t id) {
  CAN_LOG_T("Eth connect to server, id = %d sock = %d", id,
            channel_list_[id].socket_id_);
  // CHECK_ETH_CHANNEL(id);

  // connect to service
  int32_t sock = channel_list_[id].socket_id_;
  struct sockaddr_in target_node;
  target_node.sin_addr.s_addr = inet_addr(channel_list_[id].ip_addr.c_str());
  target_node.sin_family = AF_INET;
  target_node.sin_port = htons(channel_list_[id].port);
  int connect_ret =
      connect(sock, (struct sockaddr *)&target_node, sizeof(target_node));
  if (connect_ret < 0) {
    char ipaddress[INET_ADDRSTRLEN] = {0};
    inet_ntop(AF_INET, &target_node.sin_addr, ipaddress, INET_ADDRSTRLEN);
    CAN_LOG_E("connect ipAddress: %s, port: %d failed. Error: %s", ipaddress,
              ntohs(target_node.sin_port), strerror(errno));
    close(sock);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }

  struct timeval recovery_snd_timeo {0, 0};
  recovery_snd_timeo.tv_sec = 0;
  recovery_snd_timeo.tv_usec = 0;
  if (setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &recovery_snd_timeo,
                 sizeof(recovery_snd_timeo)) < 0) {
    CAN_LOG_E("Set restore connect timeout value fail: %s", strerror(errno));
    close(sock);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }
  CAN_LOG_I("client tcp socket creat success");
  return ErrorCode::ERROR_CODE_SUCCESS;
}

ErrorCode EthDev::ReconnectTargetService(const int32_t id, const int32_t times,
                                         bool first_connect) {
  CAN_LOG_T("Eth connect to server");
  // CHECK_ETH_CHANNEL(id);
  CloseSocket(id);
  int32_t repeat_count = times;
  while ((repeat_count--) > 0) {
    if (ErrorCode::ERROR_CODE_SUCCESS == CreateTCPSocket(id) &&
        ErrorCode::ERROR_CODE_SUCCESS == ConnectTargetService(id)) {
      if (first_connect) {
        return ErrorCode::ERROR_CODE_SUCCESS;
      }
      return ErrorCode::ERROR_CODE_DEV_RECONNECT;
    }
  }
  return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
}

void EthDev::CloseSocket(const int32_t id) {
  // CHECK_ETH_CHANNEL(id);
  int32_t sock = channel_list_[id].socket_id_;
  close(sock);
}

}  // namespace canhal
}  // namespace hobot
