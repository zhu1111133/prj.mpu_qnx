//=========================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=========================================================================================
//
/// @file     ring_buffer.cpp
/// @brief    Ring Buffer
//=========================================================================================

#include "core/ring_buffer.h"

#include "core/internal_log.h"
#include "core/system_calls.h"

using std::chrono::duration_cast;
using std::chrono::nanoseconds;
using std::chrono::steady_clock;
using std::chrono::system_clock;

namespace bosch {
namespace vrte {
namespace log {

RingBuffer::RingBuffer() : ILogBuffer() {
    int_tmsp_ = steady_clock::now();
    for (size_t i = 0U; i < max_elements_; i++) {
        buffer_[i].isDequeued.store(true, std::memory_order_relaxed);
        buffer_[i].isLocked.store(false, std::memory_order_relaxed);
        (void)std::memset(buffer_[i].data.buffer_, 0, ara::log::kLogBufMaxMsgSize);
        buffer_[i].data.steady_time_ = int_tmsp_;
        buffer_[i].data.system_time_ = system_clock::now();
    }
    current_write_index_.store(0U, std::memory_order_relaxed);
    current_read_index_.store(0U, std::memory_order_relaxed);
    is_wrap_ = false;
}

bool RingBuffer::Resize(const size_t lib_queue_size) {
    size_t new_element = lib_queue_size / sizeof(Node);

    if ((new_element == 0U) || (new_element == max_elements_)) {
        // Ring buffer size does not change
        return false;
    }

    buffer_.resize(new_element);

    // If new_size is smaller than max_elements_, raise a warning and drop log messages
    // If new_size is larger than max_elements_, initialize newly added elements
    if (new_element < max_elements_) {
        WARN_LOG("Warning: RingBuffer was resized smaller than before, so log messages could be dropped, "
                 << "maximum " << (max_elements_ - new_element) << " log messages\n");

        // Update index
        bool is_w = (current_write_index_.load(std::memory_order_relaxed) >= new_element);
        bool is_r = (current_read_index_.load(std::memory_order_relaxed) >= new_element);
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
        for (size_t i = max_elements_; i < new_element; i++) {
            buffer_[i].isDequeued.store(true, std::memory_order_relaxed);
            buffer_[i].isLocked.store(false, std::memory_order_relaxed);
            (void)std::memset(buffer_[i].data.buffer_, 0, 20U);
            buffer_[i].data.steady_time_ = int_tmsp_;
            buffer_[i].data.system_time_ = system_clock::now();
        }
    }
    max_elements_ = new_element;

    return true;
}
// RULECHECKER_comment(1, 1, check_max_parameters, "It's intentional because it depends on the function that is ultimately called and the arguments of the function cannot be changed.", true)
void RingBuffer::EnqueueLogMessage(ILogChannel* logger, DltLogLevelType logLevel, char* buffer, size_t bufSize,
                                   std::uint8_t argsNum) {
    sync_state_protection_mutex_.lock();
    if (is_sync_.load(std::memory_order_relaxed)) {
        std::mutex sync_cond_mutex;  // mutex for sync_cond. Hint: can not use ara::core mutex here because of std::condition_variable doesn't work currently with ara::core mutex and std::condition_variable_any has heap allocation.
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
        is_sync_.store(true, std::memory_order_relaxed);
        std::mutex sync_cond_mutex;  // mutex for sync_cond. Hint: can not use ara::core mutex here because of std::condition_variable doesn't work currently with ara::core mutex and std::condition_variable_any has heap allocation.
        std::condition_variable
            sync_cond;  // @brief Condition variable to wait until log messages are synced to console
        sync_cond_queue_.push(&sync_cond);
        std::unique_lock<std::mutex> lk(sync_cond_mutex);
        sync_state_protection_mutex_.unlock();
        sync_cond.wait(lk);
    } else {
        sync_state_protection_mutex_.unlock();
    }
}
// RULECHECKER_comment(2, 1, check_max_parameters, "It's intentional because it depends on the function that is ultimately called and the arguments of the function cannot be changed.", true)
// RULECHECKER_comment(1, 1, check_max_control_nesting_depth, "It's intentional as it's caused by directive for Internal-log", true)
void RingBuffer::EnqueueData(ILogChannel* logger, DltLogLevelType log_level, char* buffer, size_t buf_size,
                             std::uint8_t args_num) {
    Node* node;
    size_t writer;
    size_t new_writer;

    while (true) {
        writer = current_write_index_.load(std::memory_order_relaxed);

        node = &buffer_[writer % max_elements_];

        // writer is never > max_elements_, max_elements_ is never = size_t max
        // (max_elements_ is calculate size_t values / sizeof(Node))
        // so here, writer + 1U does not wrap.
        // coverity[autosar_cpp14_a4_7_1_violation] writer + 1U does not wrap by design.
        new_writer = (writer + 1U) % max_elements_;
        auto write_idx_inc_success =
            OsCompare_exchange_strong(current_write_index_, writer, new_writer, std::memory_order_relaxed);

        if (write_idx_inc_success) {
            // Try-lock the element, if fails go to next element
            bool is_locked = false;
            if (node->isLocked.compare_exchange_strong(is_locked, true, std::memory_order_acq_rel)) {
                break;
#ifdef RINGBUFFER_INDEX
            } else {
                DEBUG_LOG("node->isLocked failed for write index=" << new_writer);
#endif
            }
        }
    }

    if (new_writer < writer) {
#ifdef RINGBUFFER_INDEX
        {
            std::lock_guard<ara::core::extension::Mutex> lk(idx_mtx_);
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
        DEBUG_LOG("read index will be updated with write index " << new_writer << " (old read index=" << reader << ")");
#else
        (void)reader;
#endif
    }

#ifdef RINGBUFFER_INDEX
    {
        std::lock_guard<ara::core::extension::Mutex> lk(idx_mtx_);
        DEBUG_LOG("writer=[" << writer << "], new_writer=[" << new_writer << "], is_wrap=[" << is_wrap_ << "]");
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
// RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "It's intentional as it's caused by directive for Internal-log", true)
// RULECHECKER_comment(1, 1, check_max_control_nesting_depth, "It's intentional as it's caused by directive for Internal-log", true)
LogMessageData RingBuffer::Dequeue() {
    LogMessageData data{};
    Node* node;
    // coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
    size_t reader;
    // coverity[autosar_cpp14_m3_4_1_violation] This parameter/struct definition is defined centrally together with related parameters, for clean segregation & easy configuration changes when required.
    size_t new_reader;

    while (true) {
        reader = current_read_index_.load(std::memory_order_relaxed);

        // Reader should not exceed writer
        if (!is_wrap_ && reader >= current_write_index_) {
            WARN_LOG("Read index exceeds write index. Data is not dequeued.");
#ifdef RINGBUFFER_INDEX
            {
                std::lock_guard<ara::core::extension::Mutex> lk(idx_mtx_);
                DEBUG_LOG("reader=[" << reader << "], writer=[" << current_write_index_ << "], is_wrap=[" << is_wrap_
                                     << "]");
            }
#endif
            data.logger_ = nullptr;
            // If data.logger is nullptr, there is no problem because the caller performs a null check before usage.
            // coverity[cert_exp33_c_violation] data.logger is explicitly uninitialized by setting it to nullptr,
            // because it is an error case and the caller performs a null check before usage.
            return data;
        }

        node = &buffer_[reader % max_elements_];
        // Try-lock the element, if fails try again
        bool is_locked = false;
        if (node->isLocked.compare_exchange_strong(is_locked, true, std::memory_order_acq_rel)) {
            // reader is never > max_elements_, max_elements_ is never = size_t max
            // (max_elements_ is calculate size_t values / sizeof(Node))
            // so here, reader + 1U does not wrap.
            // coverity[autosar_cpp14_a4_7_1_violation] (reader + 1U) does not overflow/wrap by design.
            new_reader = (reader + 1U) % max_elements_;
            auto read_idx_inc_success =
                OsCompare_exchange_strong(current_read_index_, reader, new_reader, std::memory_order_relaxed);
            if (read_idx_inc_success) {
                data = node->data;

                if (new_reader < reader) {
#ifdef RINGBUFFER_INDEX
                    {
                        std::lock_guard<ara::core::extension::Mutex> lk(idx_mtx_);
                        DEBUG_LOG("is_wrap_ is set to false");
                    }
#endif
                    is_wrap_.store(false, std::memory_order_relaxed);
                }

#ifdef RINGBUFFER_INDEX
                DEBUG_LOG("[" << reader << "] steadyTime=" << data.steady_time_.time_since_epoch().count());
#endif
                // Check whether the node data is valid and break the loop
                if (!node->isDequeued.load()) {
                    break;
                }
            }
            node->isLocked.store(false, std::memory_order_release);
#ifdef RINGBUFFER_INDEX
        } else {
            DEBUG_LOG("node->isLocked failed for read index=" << reader);
#endif
        }
    }

    node->isDequeued.store(true, std::memory_order_release);

    // Overflow counter shall be set to 0
    int over_flow = overflow_.exchange(0, std::memory_order_relaxed);
    if (over_flow > 0) {
        WARN_LOG(over_flow << " log messages were lost due to ring buffer overflow! Max elements:" << max_elements_
                           << "RingBuffer size:" << max_elements_ * sizeof(sizeof(Node)));
    }

#ifdef RINGBUFFER_INDEX
    {
        std::lock_guard<ara::core::extension::Mutex> lk(idx_mtx_);
        DEBUG_LOG("reader=[" << reader << "], new_reader=[" << new_reader << "], is_wrap=[" << is_wrap_ << "]");
    }
#endif

    // Unlock the element
    node->isLocked.store(false, std::memory_order_release);
    return data;
}

bool RingBuffer::WaitForNewLogMessageData() {
    bool is_sync_value = is_sync_.load(std::memory_order_relaxed);
#ifdef RINGBUFFER_INDEX
    { DEBUG_LOG("Starts waiting for a new message or synchronization via Sync(). is_sync_:" << is_sync_value); }
#endif
    if (is_sync_value) {
        WaitSync();
    } else {
        Wait();
    }
#ifdef RINGBUFFER_INDEX
    { DEBUG_LOG("Finished waiting"); }
#endif
    return false;
}

void RingBuffer::WaitSync() {
    if (!IsLogMessageAvailable()) {
        std::lock_guard<ara::core::extension::Mutex> sync_lock(sync_state_protection_mutex_);
        while (!sync_cond_queue_.empty()) {
            std::condition_variable* cv = sync_cond_queue_.front();
            cv->notify_one();
            sync_cond_queue_.pop();
        }

        is_sync_.store(false, std::memory_order_relaxed);
    }
}

void RingBuffer::Wait() {
    std::unique_lock<std::mutex> lk(dequeue_mtx_);
    new_message_.wait(lk, [&] {
        return is_buffer_drained_.load(std::memory_order_relaxed) || is_notify_new_message_.load(std::memory_order_relaxed);
        });
    is_notify_new_message_.store(false, std::memory_order_relaxed);
}

void RingBuffer::NotifyNewLogMessageData() noexcept {
    {
        std::lock_guard<std::mutex> lk(dequeue_mtx_);
        is_notify_new_message_.store(true, std::memory_order_relaxed);
    }
    new_message_.notify_all();
}

void RingBuffer::NotifyBufferIsDrained() noexcept {
    {
        std::lock_guard<std::mutex> lk(dequeue_mtx_);
        is_buffer_drained_.store(true, std::memory_order_relaxed);
    }
    new_message_.notify_all();
}

bool RingBuffer::IsLogMessageAvailable() {
    auto writer = current_write_index_.load(std::memory_order_relaxed);
    auto reader = current_read_index_.load(std::memory_order_relaxed);
    // is_wrap_ is true when reader < writer.
    // coverity[autosar_cpp14_a4_7_1_violation] Since is_wrap_ is true when reader < writer, (max_elements_ - reader + writer) does not overflow/wrap by design.
    size_t cnt = (is_wrap_) ? ((max_elements_ - reader) + writer) : (writer - reader);
    return (cnt == 0U) ? false : true;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
