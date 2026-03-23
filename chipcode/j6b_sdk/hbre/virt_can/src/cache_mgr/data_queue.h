//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_CACHEE_MGR_DATA_QUEUE_H_
#define SRC_CACHEE_MGR_DATA_QUEUE_H_

#include <atomic>
#include <condition_variable>
#include <list>
#include <memory>
#include <mutex>
#include <vector>
#include "utils/time_utils.h"

namespace hobot {
namespace canhal {

template <typename T>
class DataQueue {
 public:
  DataQueue(int32_t capacity, uint8_t ac_timeout = 20, uint8_t de_timeout = 20);

  ~DataQueue();

  /**
   * @brief Get idle cache from queue
   */
  T *Dequeue();

  /**
   * @brief Insert cache filled to queue
   */
  bool Enqueue(T *buff);

  /**
   * @brief Get filled cache from queue
   */
  T *Acquire();

  /**
   * @brief Release cache used to queue
   */
  bool Release(T *buff);

 private:
  int32_t capacity_;
  int32_t count_{0};
  uint8_t wait_filled_timeout_;
  uint8_t wait_idle_timeout_;
  std::list<T *> idle_queue_;
  std::list<T *> filled_queue_;
  std::mutex idle_queue_mutex_;
  std::condition_variable idle_queue_cv_;
  std::mutex filled_queue_mutex_;
  std::condition_variable filled_queue_cv_;
};

template <typename T>
DataQueue<T>::DataQueue(int32_t capacity, uint8_t ac_timeout,
                        uint8_t de_timeout)
    : capacity_(capacity),
      wait_filled_timeout_(ac_timeout),
      wait_idle_timeout_(de_timeout) {
  // do nothing.
}

template <typename T>
DataQueue<T>::~DataQueue() {
  capacity_ = 0;
  {
    std::unique_lock<std::mutex> lock(idle_queue_mutex_);
    for (auto &item : idle_queue_) {
      if (nullptr != item) {
        delete item;
      }
    }
    idle_queue_.clear();
  }
  {
    std::unique_lock<std::mutex> lock(filled_queue_mutex_);
    for (auto &item : filled_queue_) {
      if (nullptr != item) {
        delete item;
      }
    }
    filled_queue_.clear();
  }
  count_ = 0;
}

template <typename T>
T *DataQueue<T>::Dequeue() {
  std::unique_lock<std::mutex> lock(idle_queue_mutex_);
  if (0 == capacity_) {
    return nullptr;
  }
  if (idle_queue_.empty()) {
    // If the number of cache does not exceed the capacity, create a new cache.
    if (count_ < capacity_) {
      count_++;
      return new T();
    } else {
      auto buff = Acquire();
      if (nullptr != buff) {
        buff->Clear();
      }
      return buff;
    }
  } else {
    T *node = idle_queue_.front();
    idle_queue_.pop_front();
    return node;
  }
}

template <typename T>
bool DataQueue<T>::Enqueue(T *buff) {
  std::unique_lock<std::mutex> lock(filled_queue_mutex_);
  if (nullptr != buff) {
    if (0 == capacity_) {
      delete buff;
    } else {
      filled_queue_.push_back(buff);
      filled_queue_cv_.notify_one();
    }
    return true;
  } else {
    return false;
  }
}

template <typename T>
T *DataQueue<T>::Acquire() {
  std::unique_lock<std::mutex> lock(filled_queue_mutex_);
  if (0 == capacity_) {
    return nullptr;
  }
  if (filled_queue_.empty()) {
    filled_queue_cv_.wait_for(lock,
                              std::chrono::milliseconds(wait_filled_timeout_),
                              [=]() { return !filled_queue_.empty(); });
  }
  if (filled_queue_.empty()) {
    return nullptr;
  } else {
    T *node = filled_queue_.front();
    filled_queue_.pop_front();
    return node;
  }
}

template <typename T>
bool DataQueue<T>::Release(T *buff) {
  std::unique_lock<std::mutex> lock(idle_queue_mutex_);
  if (nullptr != buff) {
    if (0 == capacity_) {
      delete buff;
    } else {
      buff->Clear();
      idle_queue_.push_back(buff);
      idle_queue_cv_.notify_one();
    }
    return true;
  } else {
    return false;
  }
}

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_CACHEE_MGR_DATA_QUEUE_H_
