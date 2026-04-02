//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_CAN_DEV_H_
#define SRC_BASIC_COMP_CHANNEL_CAN_DEV_H_
// #define __iovec_defined 1
#if defined __linux__
#include <linux/can.h>
#endif
#include <sys/epoll.h>
#include <sys/socket.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <future>
#include <list>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "const_def.h"
#include "device.h"
#include "utils/log_utils.h"

namespace hobot {
namespace canhal {

enum class CanDevMode { MODE_READ, MODE_WRITE, MODE_READ_AND_WRITE };

constexpr size_t CTRL_MSG_LEN{32u};
struct EpollConfig {
  int epoll_fd{-1};
  struct iovec io_vec {};
  struct msghdr msg_hdr {};
  struct canfd_frame frame {};
  struct epoll_event events {};
  struct sockaddr_can sock_addr {};
  char ctrlmsg[CTRL_MSG_LEN];
};

class CacheQueue {
 public:
  CacheQueue(uint32_t capacity, uint32_t timeo, bool cycle_control = false,
             uint32_t cycle = 10)
      : wait_timeout_(timeo),
        empty_size_(0u),
        idle_size_(0u),
        filled_size_(0u),
        cycle_control_(cycle_control),
        cycle_ms_(cycle),
        trigger_flag_(false) {
    filled_queue_.reserve(capacity);  // allocate default fixed size
    idle_queue_.reserve(capacity);
    empty_queue_.reserve(capacity);
    if (cycle_control_) {
      trigger_flag_.store(true);
      trigger_ = std::async(std::launch::async, &CacheQueue::Trigger, this);
    }
  }

  ~CacheQueue() {
    if (cycle_control_) {
      trigger_flag_.store(false);
      trigger_.wait();
    }
    std::unique_lock<std::mutex> lk(filled_queue_mutex_);
    std::vector<CanFrame>().swap(idle_queue_);
    std::vector<CanFrame>().swap(filled_queue_);
    queue_cv_.notify_all();
  }

  bool Enqueue(const canfd_frame &src, timeval time_val, CanType type) {
    std::unique_lock<std::mutex> lk(filled_queue_mutex_);
    uint32_t exist_frame = FindExistFrame(src.can_id);
    if (exist_frame == filled_queue_.capacity()) {            // frame not exist
      if (filled_size_.load() == filled_queue_.capacity()) {  // cache is full
        uint32_t wrap_index = filled_queue_.capacity();
        filled_queue_.reserve(wrap_index * 2);
        canfd_frame_to_CanFrame(src, filled_queue_[wrap_index], time_val, type);
      } else {  // append data
        canfd_frame_to_CanFrame(src, filled_queue_[filled_size_.load()],
                                time_val, type);
        filled_size_++;
      }
    } else {  // frame exist
      canfd_frame_to_CanFrame(src, filled_queue_[exist_frame], time_val, type);
    }
    queue_cv_.notify_one();
    return true;
  }

  ErrorCode Dequeue(CanFramePack &frames) {
    if (cycle_control_) {
      std::unique_lock<std::mutex> lk(idle_queue_mutex_);
      if (idle_size_.load() == 0u) {
        idle_cv_.wait_for(lk, std::chrono::milliseconds(wait_timeout_),
                          [this] { return (idle_size_.load() != 0u); });
      }
      if (idle_size_.load() == 0u) {
        return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
      }
    } else {
      std::unique_lock<std::mutex> lk(filled_queue_mutex_);
      if (filled_size_.load() == 0u) {
        queue_cv_.wait_for(lk, std::chrono::milliseconds(wait_timeout_),
                           [this]() { return (filled_size_.load() != 0u); });
        if (filled_size_.load() == 0u) {
          return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
        }
      }
      if (idle_queue_.capacity() < filled_queue_.capacity()) {
        idle_queue_.reserve(filled_queue_.capacity());
      }
      idle_queue_.swap(filled_queue_);
      idle_size_.store(filled_size_.load());
      filled_size_.store(0u);
    }
    ErrorCode ret_val{ErrorCode::ERROR_CODE_SUCCESS};
    CanFrame *frame_ptr = frames.GetUserBufPtr();
    int32_t frame_count{0};
    if ((unsigned int)frames.GetUserBufSize() < idle_size_.load()) {
      CAN_LOG_W("user buf size [%u] is smaller than cache size [%u]",
                frames.GetUserBufSize(), idle_size_.load());
      ret_val = ErrorCode::ERROR_CODE_CACHE_TOO_SMALL;
    }
    int64_t min_mcu_ts = INT64_MAX;
    for (uint32_t i{0U}; i < idle_size_; i++) {
      if (frame_count >= frames.GetUserBufSize()) {
        break;
      }
      *frame_ptr = idle_queue_[i];
      min_mcu_ts = std::min(min_mcu_ts, idle_queue_[i].time_stamp);
      frame_ptr++;
      frame_count++;
    }
    frames.SetDataLen(frame_count);
    frames.SetTimestamp(TimeUtils::GetMonotonicMS());
    frames.SetMcuTimestamp(min_mcu_ts);
    idle_queue_.clear();
    idle_size_.store(0u);
    return ret_val;
  }

 private:
  void canfd_frame_to_CanFrame(const canfd_frame &src, CanFrame &dst,
                               timeval time_val, CanType type) {
    dst.canid = src.can_id;
    dst.can_type = static_cast<uint8_t>(type);
    dst.can_channel = 0u;
    dst.len = src.len;
    dst.time_stamp = time_val.tv_sec * 1000 + time_val.tv_usec / 1000;
    memcpy(dst.data, src.data, src.len);
  }

  // uint32_t MinTimestampIndex() {
  //   uint32_t wrap_index = 0u;
  //   for (uint32_t i = 1u; i < idle_size_.load(); i++) {
  //     if (idle_queue_[i].time_stamp < idle_queue_[wrap_index].time_stamp) {
  //       wrap_index = i;
  //     }
  //   }
  //   return wrap_index;
  // }

  uint32_t FindExistFrame(uint32_t canid) {
    uint32_t exist_index = filled_queue_.capacity();
    for (uint32_t i = 0u; i < filled_size_.load(); i++) {
      if (filled_queue_[i].canid == canid) {
        exist_index = i;
        break;
      }
    }
    return exist_index;
  }

  void Trigger() {
    CAN_LOG_I("CAN Trigger thread start");
    std::chrono::steady_clock::time_point start_entry =
        std::chrono::steady_clock::now();
    auto cycle_duration = std::chrono::milliseconds(cycle_ms_);

    while (trigger_flag_.load()) {
      std::this_thread::sleep_until(start_entry + cycle_duration);
      {
        std::unique_lock<std::mutex> lk(filled_queue_mutex_);
        if (filled_size_.load() == 0u) {
          start_entry = std::chrono::steady_clock::now();
          continue;
        }
        if (empty_queue_.capacity() < filled_queue_.capacity()) {
          empty_queue_.reserve(filled_queue_.capacity());
        }
        empty_queue_.swap(filled_queue_);
        empty_size_.store(filled_size_.load());
        filled_queue_.clear();
        filled_size_.store(0u);
      }
      {
        std::unique_lock<std::mutex> lk(idle_queue_mutex_);
        if (idle_queue_.capacity() < empty_queue_.capacity()) {
          idle_queue_.reserve(empty_queue_.capacity());
        }
        idle_queue_.swap(empty_queue_);
        idle_size_.store(empty_size_.load());
        empty_queue_.clear();
        empty_size_.store(0u);
        idle_cv_.notify_one();
      }
      start_entry = std::chrono::steady_clock::now();
    }
    CAN_LOG_I("CAN Trigger thread exit");
  }

 private:
  uint32_t wait_timeout_;
  std::vector<CanFrame> empty_queue_;
  std::atomic_uint32_t empty_size_;
  std::vector<CanFrame> idle_queue_;
  std::atomic_uint32_t idle_size_;
  std::mutex idle_queue_mutex_;
  std::condition_variable idle_cv_;
  std::vector<CanFrame> filled_queue_;
  std::atomic_uint32_t filled_size_;
  std::mutex filled_queue_mutex_;
  std::condition_variable queue_cv_;
  const bool cycle_control_;
  uint32_t cycle_ms_;
  std::atomic_bool trigger_flag_;
  std::future<void> trigger_;
};

struct CanChannelInfo {
  int32_t socket_id{-1};
  std::string dev_name{""};
  bool filter_sw{false};
  bool cycle_control{false};
  CanDevMode mode{CanDevMode::MODE_READ_AND_WRITE};
  uint32_t cycle{HOBOT_CAN_HAL_CAN_DEFAULT_CYCLE};
  uint32_t cache_size{HOBOT_CAN_HAL_CAN_DEFAULT_BUF_SISE};
  uint32_t recv_timeout{0u};
  std::vector<uint32_t> canid_list{};
  std::atomic_bool inited{false};
  EpollConfig epoll_info{};
  std::shared_ptr<std::thread> thread_{nullptr};
  std::shared_ptr<CacheQueue> socketcan_data_cache_{nullptr};
};

class CanDev : public IODev {
 public:
  CanDev() : IODev(DevType::DEV_CAN) {
    // do nothing.
  }
  ~CanDev() = default;
  ErrorCode Init(const nlohmann::json &config);
  void Denit();
  ErrorCode InitChannel(int32_t id);
  void DeinitChannel(int32_t id);
  ErrorCode GetMsgData(int32_t id, CanFramePack &frames) override;
  int32_t SendMsgData(int32_t id, CanFramePack &frames) override;
  ErrorCode GetMsgData(int32_t id, RawPack &buf) override {
    (void)id;
    (void)buf;
    return ErrorCode::ERROR_CODE_SUCCESS;
  }

  int32_t SendMsgData(int32_t id, RawPack &buf) override {
    (void)id;
    (void)buf;
    return 0;
  }

 private:
  ErrorCode LoadChannelsInfo(const nlohmann::json &channels_info);
  bool StartChannel(int32_t id);
  void StopChannel(int32_t id);
  void RecvCanFrame(int32_t id);
  ErrorCode CreateSocket(const int32_t id);

 private:
  std::unordered_map<int32_t, CanChannelInfo> channel_list_;  // <id, channel>
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_CAN_DEV_H_
