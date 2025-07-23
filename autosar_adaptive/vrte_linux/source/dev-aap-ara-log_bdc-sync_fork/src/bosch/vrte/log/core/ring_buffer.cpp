//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     ring_buffer.cpp
/// @brief    Ring Buffer
//=============================================================================

#include "core/ring_buffer.h"

#include "core/internal_log.h"

using std::chrono::duration_cast;
using std::chrono::nanoseconds;
using std::chrono::steady_clock;
using std::chrono::system_clock;

namespace bosch {
namespace vrte {
namespace log {

RingBuffer::RingBuffer() {
    int_tmsp_ = steady_clock::now();
    for (auto i = 0U; i < max_elements_; i++) {
        buffer_[i].isDequeued.store(true, std::memory_order_relaxed);
        buffer_[i].isLocked.store(false, std::memory_order_relaxed);
        (void)std::memset(buffer_[i].data.buffer, 0, 20U);
        buffer_[i].data.steadyTime = int_tmsp_;
        buffer_[i].data.systemTime = system_clock::now();
    }
    current_write_index_.store(0U, std::memory_order_relaxed);
    current_read_index_.store(0U, std::memory_order_relaxed);
    is_wrap_ = false;
}

bool RingBuffer::Resize(const size_t lib_queue_size) {
    auto new_element = lib_queue_size / sizeof(Node);

    if ((new_element == 0U) || (new_element == max_elements_)) {
        // Ring buffer size does not change
        return false;
    }

    buffer_.resize(new_element);

    // If new_size is smaller than max_elements_, raise a warning and drop log messages
    // If new_size is larger than max_elements_, initialize newly added elements
    if (new_element < max_elements_) {
        std::stringstream ss;
        ss << "Warning: RingBuffer was resized smaller than before, so log messages could be dropped, "
           << "maximum " << (max_elements_ - new_element) << " log messages\n";
        WARN_LOG(ss.str());

        // Update index
        auto is_w = (current_write_index_.load(std::memory_order_relaxed) >= new_element);
        auto is_r = (current_read_index_.load(std::memory_order_relaxed) >= new_element);
        if (is_w && is_r) {
            // Case: Resize when both writer and reader is exceeding the maximum
            // Set both index to 0
            current_write_index_.store(0U, std::memory_order_relaxed);
            current_read_index_.store(0U, std::memory_order_relaxed);
        } else if (is_w) {
            // Case: Resize when writer is exceeding the maximum but reader is not
            // Set writer to 0, set is_wrap_ to true
            current_write_index_.store(0U, std::memory_order_relaxed);
            is_wrap_.store(true, std::memory_order_relaxed);
        } else if (is_r) {
            // Case: Resize when reader is exceeding the maximum but writer is not
            // Set reader to 0, set is_wrap_ to false
            current_read_index_.store(0U, std::memory_order_relaxed);
            is_wrap_.store(false, std::memory_order_relaxed);
        }
    } else {
        for (auto i = max_elements_; i < new_element; i++) {
            buffer_[i].isDequeued.store(true, std::memory_order_relaxed);
            buffer_[i].isLocked.store(false, std::memory_order_relaxed);
            (void)std::memset(buffer_[i].data.buffer, 0, 20U);
            buffer_[i].data.steadyTime = int_tmsp_;
            buffer_[i].data.systemTime = system_clock::now();
        }
    }
    max_elements_ = new_element;

    return true;
}

void RingBuffer::EnqueueLogMessage(ILogChannel* logger, DltLogLevelType logLevel, char* buffer, size_t bufSize,
                                   std::int32_t argsNum) {
    sync_state_protection_mutex_.lock();
    if (is_sync_) {
        std::mutex sync_cond_mutex;  // mutex for sync_cond_
        std::condition_variable
            sync_cond;  // @brief Condition variable to wait until log messages are synced to console
        sync_cond_queue_.push(&sync_cond);
        std::unique_lock<std::mutex> lk(sync_cond_mutex);
        sync_state_protection_mutex_.unlock();
        sync_cond.wait(lk);
    } else {
        sync_state_protection_mutex_.unlock();
    }
    this->EnqueueData(logger, logLevel, buffer, bufSize, argsNum);
}

void RingBuffer::EnqueueSyncMessage() {
    sync_state_protection_mutex_.lock();
    if (IsLogMessageAvailable()) {
        is_sync_ = true;
        std::mutex sync_cond_mutex_;  // mutex for sync_cond_
        std::condition_variable
            sync_cond_;  // @brief Condition variable to wait until log messages are synced to console
        sync_cond_queue_.push(&sync_cond_);
        std::unique_lock<std::mutex> lk(sync_cond_mutex_);
        sync_state_protection_mutex_.unlock();
        sync_cond_.wait(lk);
    } else {
        sync_state_protection_mutex_.unlock();
    }
}

void RingBuffer::EnqueueData(ILogChannel* logger, DltLogLevelType log_level, char* buffer, size_t buf_size,
                             std::int32_t args_num) {
    Node* node;
    size_t writer;
    size_t new_writer;

    while (true) {
        writer = current_write_index_.load(std::memory_order_relaxed);

        node = &buffer_[writer % max_elements_];

        new_writer = (writer + 1U) % max_elements_;
        auto write_idx_inc_success =
            current_write_index_.compare_exchange_strong(writer, new_writer, std::memory_order_relaxed);

        if (write_idx_inc_success) {
            // Try-lock the element, if fails go to next element
            bool is_locked = false;
            if (node->isLocked.compare_exchange_strong(is_locked, true, std::memory_order_relaxed)) {
                break;
#ifdef RINGBUFFER_INDEX
            } else {
                std::stringstream ss;
                ss << "node->isLocked failed for write index=" << new_writer;
                DEBUG_LOG(ss.str());
#endif
            }
        }
    }

    if (new_writer < writer) {
#ifdef RINGBUFFER_INDEX
        {
            std::lock_guard<std::mutex> lk(idx_mtx_);
            DEBUG_LOG("is_wrap_ is set to true");
        }
#endif
        is_wrap_.store(true, std::memory_order_relaxed);
    }

    bool is_dequeued = node->isDequeued.load(std::memory_order_relaxed);
    if (!is_dequeued) {
        // If data is not dequeued yet, increment read index
        size_t reader = current_read_index_.exchange(new_writer, std::memory_order_relaxed);
        ++overflow_;
#ifdef RINGBUFFER_INDEX
        std::stringstream ss;
        ss << "read index will be updated with write index " << new_writer << " (old read index=" << reader << ")";
        DEBUG_LOG(ss.str());
#else
        (void)reader;
#endif
    }

#ifdef RINGBUFFER_INDEX
    {
        std::lock_guard<std::mutex> lk(idx_mtx_);
        std::stringstream ss;
        ss << "writer=[" << writer << "], new_writer=[" << new_writer << "], is_wrap=[" << is_wrap_ << "]";
        DEBUG_LOG(ss.str());
    }
#endif

    auto stdy = steady_clock::now();
    auto syst = system_clock::now();
    node->data.SetLogMessageData(logger, log_level, buffer, buf_size, args_num, stdy, syst);
    node->isDequeued.store(false, std::memory_order_release);
    node->isLocked.store(false, std::memory_order_release);

    if (is_dequeued) {
        this->NotifyNewLogMessageData();
    }
}

LogMessageData RingBuffer::Dequeue() {
    LogMessageData data;
    Node* node;
    size_t reader;
    size_t new_reader;

    while (true) {
        reader = current_read_index_.load(std::memory_order_relaxed);

        // Reader should not exceed writer
        if (!is_wrap_ && reader >= current_write_index_) {
            WARN_LOG("Read index exceeds write index. Data is not dequeued.");
#ifdef RINGBUFFER_INDEX
            {
                std::lock_guard<std::mutex> lk(idx_mtx_);
                std::stringstream ss;
                ss << "reader=[" << reader << "], writer=[" << current_write_index_ << "], is_wrap=[" << is_wrap_
                   << "]";
                DEBUG_LOG(ss.str());
            }
#endif
            data.logger = nullptr;
            return data;
        }

        node = &buffer_[reader % max_elements_];
        // Try-lock the element, if fails try again
        bool is_locked = false;
        if (node->isLocked.compare_exchange_strong(is_locked, true, std::memory_order_relaxed)) {
            new_reader = (reader + 1U) % max_elements_;
            auto read_idx_inc_success =
                current_read_index_.compare_exchange_strong(reader, new_reader, std::memory_order_relaxed);
            if (read_idx_inc_success) {
                data = node->data;

                if (new_reader < reader) {
#ifdef RINGBUFFER_INDEX
                    {
                        std::lock_guard<std::mutex> lk(idx_mtx_);
                        DEBUG_LOG("is_wrap_ is set to false");
                    }
#endif
                    is_wrap_.store(false, std::memory_order_relaxed);
                }

#ifdef RINGBUFFER_INDEX
                std::stringstream ss;
                ss << "[" << reader << "] steadyTime=" << data.steadyTime.time_since_epoch().count();
                DEBUG_LOG(ss.str());
#endif
                // Check whether the node data is valid and break the loop
                if (!node->isDequeued.load()) {
                    break;
                }
            }
            node->isLocked.store(false, std::memory_order_release);
#ifdef RINGBUFFER_INDEX
        } else {
            std::stringstream ss;
            ss << "node->isLocked failed for read index=" << reader;
            DEBUG_LOG(ss.str());
#endif
        }
    }

    node->isDequeued.store(true, std::memory_order_release);

    // Overflow counter shall be set to 0
    int over_flow = overflow_.exchange(0, std::memory_order_relaxed);
    if (over_flow > 0) {
        std::stringstream ss;
        ss << over_flow << " log messages were lost due to ring buffer overflow!";
        WARN_LOG(ss.str());
    }

#ifdef RINGBUFFER_INDEX
    {
        std::lock_guard<std::mutex> lk(idx_mtx_);
        std::stringstream ss;
        ss << "reader=[" << reader << "], new_reader=[" << new_reader << "], is_wrap=[" << is_wrap_ << "]";
        DEBUG_LOG(ss.str());
    }
#endif

    // Unlock the element
    node->isLocked.store(false, std::memory_order_release);
    return data;
}

bool RingBuffer::WaitForNewLogMessageData() {
    if (is_sync_) {
        WaitSync();
    } else {
        Wait();
    }

    return false;
}

void RingBuffer::WaitSync() {
    if (!IsLogMessageAvailable()) {
        std::lock_guard<std::mutex> sync_lock(sync_state_protection_mutex_);
        while (!sync_cond_queue_.empty()) {
            std::condition_variable* cv = sync_cond_queue_.front();
            cv->notify_one();
            sync_cond_queue_.pop();
        }

        is_sync_ = false;
    }
}

void RingBuffer::Wait() {
    std::unique_lock<std::mutex> lk(dequeue_mtx_);
    new_message_.wait(lk, [&] { return is_notify_new_message_ || is_buffer_drained_; });
    is_notify_new_message_ = false;
}

void RingBuffer::NotifyNewLogMessageData() noexcept {
    {
        std::lock_guard<std::mutex> lk(dequeue_mtx_);
        is_notify_new_message_ = true;
    }
    new_message_.notify_all();
}

void RingBuffer::NotifyBufferIsDrained() noexcept {
    {
        std::lock_guard<std::mutex> lk(dequeue_mtx_);
        is_buffer_drained_ = true;
    }
    new_message_.notify_all();
}

bool RingBuffer::IsLogMessageAvailable() {
    auto writer = current_write_index_.load(std::memory_order_relaxed);
    auto reader = current_read_index_.load(std::memory_order_relaxed);
    auto cnt = (is_wrap_) ? ((max_elements_ - reader) + writer) : (writer - reader);
    return (cnt == 0U) ? false : true;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
