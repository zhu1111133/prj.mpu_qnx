//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_CACHE_MGR_NO_LOCK_QUEUE_H_
#define SRC_CACHE_MGR_NO_LOCK_QUEUE_H_


#include <atomic>
#include <vector>
#include <memory>


namespace hobot {
namespace canhal {

template<typename T>
class LockFreeQueue {
public:
  LockFreeQueue(int capacity)
      : m_capacity(capacity)
      , m_mask(capacity - 1)
      , m_queue(new T[capacity])
      , m_enqPos(0)
      , m_deqPos(0) {
    // assert((capacity >= 2) && ((capacity & (capacity - 1)) == 0),
    //        "Capacity must be power of 2");
  }

  ~LockFreeQueue() {
      delete[] m_queue;
  }

  bool Enqueue(const T& value) {
    // only supports a single producer mode
    size_t pos = m_enqPos.load(std::memory_order_relaxed);
    size_t nextPos = (pos + 1) & m_mask;
    if (nextPos == m_deqPos.load(std::memory_order_acquire)) {
      // queue is full
      return false;
    }

    m_queue[pos] = value;
    m_enqPos.store(nextPos, std::memory_order_release);

    return true;
  }

  bool Dequeue(T& value) {
    // only supports a single consumer mode
    size_t pos = m_deqPos.load(std::memory_order_relaxed);
    if (pos == m_enqPos.load(std::memory_order_acquire)) {
      // queue is empty
      return false;
    }

    value = m_queue[pos];
    m_deqPos.store((pos + 1) & m_mask, std::memory_order_release);

    return true;
  }

 private:
  const int m_capacity;
  const size_t m_mask;
  T* const m_queue;
  std::atomic<size_t> m_enqPos;
  std::atomic<size_t> m_deqPos;
};

}
}

#endif  // SRC_CACHE_MGR_NO_LOCK_QUEUE_H_
