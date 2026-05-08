//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include "can_dev.h"

#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <sys/epoll.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/uio.h>
#include <unistd.h>

#include <ctime>
#include <iostream>
#include <list>
#include <utility>

#include "utils/file_utils.h"
#include "utils/log_utils.h"
#include "utils/time_utils.h"

#define CHECK_CAN_CHANNEL(id)                           \
  if (!inited_.load()) {                                \
    CAN_LOG_E("CAN dev is not inited");                 \
    return ErrorCode::ERROR_CODE_DEV_NOT_INITED;        \
  }                                                     \
  if (0u == channel_list_.count(id)) {                   \
    CAN_LOG_E("CAN id: %d is not support", (id));       \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;  \
  } else if (!channel_list_[id].inited.load()) {        \
    CAN_LOG_E("CAN id: %d is not inited", (id));        \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED; \
  } else {                                              \
    if (-1 == channel_list_[id].socket_id) {            \
      CAN_LOG_E("socket: %d is not created.", (id));    \
      return ErrorCode::ERROR_CODE_DEV_CONFIG_NO_GROUP; \
    }                                                   \
  }

namespace hobot {
namespace canhal {

ErrorCode CanDev::Init(const nlohmann::json &config) {
  CAN_LOG_T("Enter CanDev::Init");
  if (inited_.load()) {
    CAN_LOG_E("CAN Dev is inited already.");
    return ErrorCode::ERROR_CODE_DEV_INITED_ALREADY;
  }

  if (config.contains("channels") && config["channels"].is_array()) {
    auto channels_info = config["channels"];
    ErrorCode ret = LoadChannelsInfo(channels_info);
    if (ErrorCode::ERROR_CODE_SUCCESS == ret) {
      CAN_LOG_T("CanDev::Init successflly.");
      inited_.store(true);
    }
    return ret;
  } else {
    return ErrorCode::ERROR_CODE_BASIC_COM_LOAD_DEV_FAILED;
  }
}

void CanDev::Denit() {
  CAN_LOG_T("Enter CanDev::Denit");
  if (!inited_.load()) {
    CAN_LOG_T("CAN dev is not inited");
    return;
  }

  inited_.store(false);
  for (auto &channel : channel_list_) {
    StopChannel(channel.first);
  }
  CAN_LOG_T("CanDev::Denit successflly.");
  return;
}

ErrorCode CanDev::InitChannel(int32_t id) {
  CAN_LOG_T("Enter InitChannel %d", id);
  if (!inited_.load()) {
    CAN_LOG_E("CAN dev is not inited");
    return ErrorCode::ERROR_CODE_DEV_NOT_INITED;
  }
  if (0u == channel_list_.count(id)) {
    CAN_LOG_E("channel id %d is not exist", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;
  }
  if (channel_list_[id].inited.load()) {
    CAN_LOG_W("channel id %d is inited already", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_INITED_ALREDY;
  }
  ErrorCode ret = CreateSocket(id);
  if (ErrorCode::ERROR_CODE_SUCCESS == ret) {
    channel_list_[id].inited.store(true);
    channel_list_[id].socketcan_data_cache_ = std::make_shared<CacheQueue>(
        channel_list_[id].cache_size, channel_list_[id].recv_timeout,
        channel_list_[id].cycle_control, channel_list_[id].cycle);
    if (channel_list_[id].mode != CanDevMode::MODE_WRITE && !StartChannel(id)) {
      return ErrorCode::ERROR_CODE_UNKNOWN;
    }
    return ErrorCode::ERROR_CODE_SUCCESS;
  }
  return ret;
}

bool CanDev::StartChannel(int32_t id) {
  CAN_LOG_I("start socketcan channel, id = %d", id);
  if (nullptr == channel_list_[id].thread_) {
    channel_list_[id].thread_ =
        std::make_shared<std::thread>(&CanDev::RecvCanFrame, this, id);
    return true;
  }
  return false;
}

void CanDev::StopChannel(int32_t id) {
  if (nullptr != channel_list_[id].socketcan_data_cache_) {
    channel_list_[id].socketcan_data_cache_.reset();
  }
  if (nullptr != channel_list_[id].thread_ &&
      channel_list_[id].thread_->joinable()) {
    channel_list_[id].thread_->join();
  }
  CAN_LOG_I("socketcan dev thread %d is stop", id);
}

void CanDev::RecvCanFrame(int32_t id) {
  CAN_LOG_I("start thread recv socketcan data, id = %d", id);
  while (/* NOT stop flag */ inited_.load()) {
    auto channel = channel_list_.find(id);
    int32_t event_count = epoll_wait(channel->second.epoll_info.epoll_fd,
                                     &channel->second.epoll_info.events, 1,
                                     channel->second.recv_timeout);

    if (-1 == event_count) {
      perror("epoll_wait");
      continue;
    }
    if (0 == event_count) {
      continue;
    }

    for (int i = 0; i < event_count; i++) {
      channel->second.epoll_info.io_vec.iov_len = sizeof(canfd_frame);
      channel->second.epoll_info.msg_hdr.msg_namelen = sizeof(sockaddr_can);
      channel->second.epoll_info.msg_hdr.msg_controllen = CTRL_MSG_LEN;
      channel->second.epoll_info.msg_hdr.msg_flags = 0;

      ssize_t bytes = recvmsg(channel->second.socket_id,
                              &channel->second.epoll_info.msg_hdr, 0);
      if (bytes < 0) {
        CAN_LOG_W("receive data from socket can failed");
        continue;
      } else {
        // get timestamp
        struct cmsghdr *cmsg_hdr = nullptr;
        struct timeval time_val = {0, 0};
        for (cmsg_hdr = CMSG_FIRSTHDR(&channel->second.epoll_info.msg_hdr);
             cmsg_hdr && (cmsg_hdr->cmsg_level == SOL_SOCKET);
             cmsg_hdr =
                 CMSG_NXTHDR(&channel->second.epoll_info.msg_hdr, cmsg_hdr)) {
          if (cmsg_hdr->cmsg_type == SO_TIMESTAMP) {
            memcpy(&time_val, CMSG_DATA(cmsg_hdr), sizeof(timeval));
            CanType cantype{CanType::CANType_Can};
            if (bytes == CAN_MTU &&
                channel_list_[id].epoll_info.frame.len <= 8u &&
                channel_list_[id].epoll_info.frame.len > 0u) {
              cantype = CanType::CANType_Can;
            } else if (bytes == CANFD_MTU &&
                       channel_list_[id].epoll_info.frame.len <= 64u &&
                       channel_list_[id].epoll_info.frame.len > 0u) {
              cantype = CanType::CANType_Canfd;
            } else {
              CAN_LOG_W("recvmsg: incomplete CAN frame_, nbytes_: %ld", bytes);
              break;
            }
            // memcpy()
            CAN_LOG_T("socketcan: canid %X, len %d.",
                      channel_list_[id].epoll_info.frame.can_id,
                      channel_list_[id].epoll_info.frame.len);
            channel_list_[id].socketcan_data_cache_->Enqueue(
                channel_list_[id].epoll_info.frame, time_val, cantype);
            break;
          }
        }
      }
    }
  }
}

void CanDev::DeinitChannel(int32_t id) {
  CAN_LOG_T("Enter DeinitChannel %d", id);
  if (channel_list_[id].inited.load()) {
    channel_list_[id].inited.store(false);
    close(channel_list_[id].socket_id);
  }
  CAN_LOG_T("DeinitChannel %d successfully", id);
}

ErrorCode CanDev::GetMsgData(int32_t id, CanFramePack &frames) {
  CHECK_CAN_CHANNEL(id);
  if (nullptr == frames.GetUserBufPtr() || 0 == frames.GetUserBufSize()) {
    CAN_LOG_E("user cache of id: %d is null", id);
    return ErrorCode::ERROR_CODE_CACHE_INVALID;
  }
  return channel_list_[id].socketcan_data_cache_->Dequeue(frames);
}

int32_t CanDev::SendMsgData(int32_t id, CanFramePack &frames) {
  // CHECK_CAN_CHANNEL(id);
  if (nullptr == frames.GetUserBufPtr() || 0 == frames.GetDataLen()) {
    CAN_LOG_E("user cache of id: %d is null", id);
    return static_cast<int32_t>(ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }
  if ((channel_list_[id].mode != CanDevMode::MODE_WRITE) &&
       channel_list_[id].mode != CanDevMode::MODE_READ_AND_WRITE) {
    CAN_LOG_E("channel mode need be write or read-write");
    return static_cast<int32_t>(ErrorCode::ERROR_CODE_IO_CHANNEL_CONFIG_INVALID);
  }
  int32_t success_bytes{0};
  struct canfd_frame frame {};
  const CanFrame *frame_ptr = frames.GetUserBufPtr();
  for (int i = 0; i < frames.GetDataLen(); i++) {
    frame.can_id = frame_ptr->canid;
    int send_bytes{0};
    if (frame_ptr->can_type == static_cast<uint8_t>(CanType::CANType_Can)) {
      frame.len = 8u;
      send_bytes = CAN_MTU;
    } else if (frame_ptr->can_type ==
               static_cast<uint8_t>(CanType::CANType_Canfd)) {
      frame.len = 64u;
      send_bytes = CANFD_MTU;
    } else {
      CAN_LOG_W("send can type %d of 0x%X unknow",
                static_cast<int>(frame_ptr->can_type), frame_ptr->canid);
      continue;
    }
    memcpy(frame.data, frame_ptr->data, frame.len);
    int32_t ret = send(channel_list_[id].socket_id, &frame, send_bytes, 0);
    if (0 >= ret) {
      CAN_LOG_E("call send canid 0x%X failed, ret is %d, %s", frame.can_id, ret,
                strerror(errno));
      continue;
    }
    success_bytes += ret;
  }
  return success_bytes;
}

ErrorCode CanDev::LoadChannelsInfo(const nlohmann::json &channels_info) {
  CAN_LOG_T("Enter LoadChannelsInfo");
  if (nullptr == channels_info) {
    CAN_LOG_E("No Channels config info");
    return ErrorCode::ERROR_CODE_DEV_NO_CHANNEL_CONFIG;
  }
  for (auto &channel_info : channels_info) {
    if (!channel_info.contains("id") || !channel_info.contains("channel")) {
      CAN_LOG_W(
          "Miss mzandatory configuration item(id,channel)in channel config "
          "info.");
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
    auto channel = channel_info["channel"];
    if (nullptr == channel) {
      CAN_LOG_E("Missing configuration item of %d.", id);
      return ErrorCode::ERROR_CODE_DEV_NO_CHANNEL_CONFIG;
    }
    channel_list_[id].dev_name = channel.value("dev", "can0");
    channel_list_[id].cycle_control = channel.value("cycle_control", false);
    channel_list_[id].cycle =
        channel.value<uint32_t>("cycle", HOBOT_CAN_HAL_CAN_DEFAULT_CYCLE);
    channel_list_[id].cache_size = channel.value<uint32_t>(
        "cache_size", HOBOT_CAN_HAL_CAN_DEFAULT_BUF_SISE);
    channel_list_[id].recv_timeout =
        channel.value<uint32_t>("recv_timeout", HOBOT_CAN_HAL_DEFAULT_TIMEOUT);
    std::string mode = channel.value("mode", "");
    if (mode == "R") {
      channel_list_[id].mode = CanDevMode::MODE_READ;
    } else if (mode == "W") {
      channel_list_[id].mode = CanDevMode::MODE_WRITE;
    } else if (mode == "RW") {
      channel_list_[id].mode = CanDevMode::MODE_READ_AND_WRITE;
    } else {
      CAN_LOG_E("can dev unknow mode [%s]", mode.c_str());
      return ErrorCode::ERROR_CODE_CONFIG_FILE_INVALID;
    }

    if (channel.contains("filter_sw") && channel.at("filter_sw").is_boolean()) {
      channel_list_[id].filter_sw = channel.at("filter_sw").get<bool>();
      // filter switch is on
      if (channel_list_[id].filter_sw) {
        if (channel.contains("filter") && channel.at("filter").is_array()) {
          for (std::string canid_str : channel.at("filter")) {
            channel_list_[id].canid_list.emplace_back(
                static_cast<uint32_t>(std::stoul(canid_str, nullptr, 0)));
          }
        } else {  // no filter configed
          CAN_LOG_E("can filter of channel [%d] is not valid", id);
          return ErrorCode::ERROR_CODE_DEV_CONFIG_NO_FILTERS;
        }
      }
    }

    CAN_LOG_T("channel %d info: dev_name %s, filter_sw %d, filter_size %lu", id,
              channel_list_[id].dev_name.c_str(), channel_list_[id].filter_sw,
              channel_list_[id].canid_list.size());
  }
  return ErrorCode::ERROR_CODE_SUCCESS;
}

ErrorCode CanDev::CreateSocket(const int32_t id) {
  if (0u == channel_list_.count(id)) {
    CAN_LOG_E("create socket for channel: %d failed.", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;
  }
  // create socket obj
  int32_t sock = socket(PF_CAN, SOCK_RAW, CAN_RAW);
  if (sock < 0) {
    CAN_LOG_E("create socket for channel: %d failed.", id);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }

  std::string &dev_name = channel_list_[id].dev_name;
  // create epoll obj
  channel_list_[id].epoll_info.epoll_fd = epoll_create(1);
  if (channel_list_[id].epoll_info.epoll_fd < 0) {
    CAN_LOG_E("epoll create failed");
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }

  // create socket
  sock = socket(PF_CAN, SOCK_RAW, CAN_RAW);
  if (sock < 0) {
    CAN_LOG_E("socket create failed fd = %d", sock);
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }

  // add epoll event.
  struct epoll_event event_setup;
  event_setup.data.fd = sock;
  event_setup.events = EPOLLIN;
  if (0 != epoll_ctl(channel_list_[id].epoll_info.epoll_fd, EPOLL_CTL_ADD, sock,
                     &event_setup)) {
    CAN_LOG_E("epoll ctl failed, errorno: %s", strerror(errno));
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }

  // Get Socket index(ifr.ifr_ifindex)
  struct ifreq ifr;
  memset(&ifr.ifr_name, 0, sizeof(ifr.ifr_name));
  strncpy(ifr.ifr_name, dev_name.c_str(), dev_name.length());
  if (ioctl(sock, SIOCGIFINDEX, &ifr) < 0) {
    CAN_LOG_E("ioctl error interface name = %s", ifr.ifr_name);
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }

  // open canfd
  int canfd_on{1};
  if (setsockopt(sock, SOL_CAN_RAW, CAN_RAW_FD_FRAMES, &canfd_on,
                 sizeof(canfd_on)) < 0) {
    CAN_LOG_E("setsockopt canfd_on error");
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }
  CAN_LOG_I("canfd_on option %d", canfd_on);

  // open timestamp
  const int timestamp_on{1};
  if (setsockopt(sock, SOL_SOCKET, SO_TIMESTAMP, &timestamp_on,
                 sizeof(timestamp_on)) < 0) {
    CAN_LOG_E("setsockopt SO_TIMESTAMP error");
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }
  CAN_LOG_I("timestamp_on option %d", timestamp_on);

  // bind socket
  struct sockaddr_can socket_addr;
  socket_addr.can_family = AF_CAN;
  socket_addr.can_ifindex = ifr.ifr_ifindex;
  if (bind(sock, (struct sockaddr *)&socket_addr, sizeof(sockaddr_can)) < 0) {
    CAN_LOG_E("bind socket failed index %d", socket_addr.can_ifindex);
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }

  // set can filter
  if (channel_list_[id].filter_sw) {
    auto list_size = channel_list_[id].canid_list.size();
    if (list_size > 0) {
      struct can_filter can_filter_list[list_size];
      int i = 0;
      for (auto &can_id : channel_list_[id].canid_list) {
        can_filter_list[i].can_id = can_id;
        can_filter_list[i].can_mask = CAN_EFF_MASK;
        ++i;
      }
      if (setsockopt(sock, SOL_CAN_RAW, CAN_RAW_FILTER, &can_filter_list,
                     sizeof(can_filter_list)) < 0) {
        CAN_LOG_E("setsockopt can_filter error");
        close(sock);
        return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
      }
    } else {
      CAN_LOG_W("It failed to set socket filter, please check the filterfile!");
    }
  }

  channel_list_[id].epoll_info.io_vec.iov_base =
      &channel_list_[id].epoll_info.frame;
  channel_list_[id].epoll_info.msg_hdr.msg_name = &socket_addr;
  channel_list_[id].epoll_info.msg_hdr.msg_iov =
      &channel_list_[id].epoll_info.io_vec;
  channel_list_[id].epoll_info.msg_hdr.msg_iovlen = 1;
  channel_list_[id].epoll_info.msg_hdr.msg_control =
      &channel_list_[id].epoll_info.ctrlmsg;

  // save socket_id
  channel_list_[id].socket_id = sock;

  return ErrorCode::ERROR_CODE_SUCCESS;
}

}  // namespace canhal
}  // namespace hobot
