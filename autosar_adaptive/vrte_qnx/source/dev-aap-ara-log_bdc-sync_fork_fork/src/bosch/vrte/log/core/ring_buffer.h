//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     ring_buffer.h
/// @brief    RingBuffer class
//=============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_RING_BUFFER_H_
#define BOSCH_VRTE_LOG_CORE_RING_BUFFER_H_

#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <queue>

#include "ara/core/vector.h"
#include "core/i_log_buffer.h"
#include "core/log_message_data.h"
#include "core/log_semaphore.h"
#include "core/pool_allocator.h"
#include "ara/core/extension/mutex.h"

namespace bosch {
namespace vrte {
namespace log {

/// @class RingBuffer class
/// @brief Log message ring buffer to isolate the message forwarding in it's own thread
/// @details
///
/// One ringbuffer ring buffer is instantiated and used by the whole the logging framework.
/// When the application creates messages through the ara::log::LogStream interface,
/// they are enqueued into the ringbuffer.
/// The consumer thread dequeues these messages in a dedicated thread and forwards them to
/// the configured sinks (e.g. DLT or Console).
///
/// The ring buffer is implemented as a fixed size array, where each member holds
/// LogMessageData objects.
/// Each element is protected by isLocked atomic flag to avoid read and write to access at the same time.
/// This can lead to reordering inside of the buffer and no garantee on the dequeue order can be given.
class RingBuffer final : public ILogBuffer {
   public:
    /// @brief Creates a @c RingBuffer object
    RingBuffer();

    RingBuffer(const RingBuffer&) = delete;

    RingBuffer(RingBuffer&&) = delete;

    ~RingBuffer() = default;

    RingBuffer& operator=(const RingBuffer&) = delete;

    RingBuffer& operator=(RingBuffer&&) = delete;

    /// @brief Enqueue LogMessage
    /// @details
    /// counter_ is incremented by 1 to track message order.
    /// It will try to find an element until it succeeds to aquire a lock.
    ///
    /// This function shall be invoked from LogMessage class once a log message is ready to be sent.
    /// @param[in] logger       Logger object
    /// @param[in] logLevel     DltLogLevelType
    /// @param[in] buffer       One log message payload buffer
    /// @param[in] bufSize      Buffer size
    /// @param[in] argsNum      Number of arguments
    void EnqueueLogMessage(ILogChannel* logger, DltLogLevelType logLevel, char* buffer, size_t bufSize,
                           std::uint8_t argsNum) override;

    /// @brief If any log message data available in ring buffer
    /// @return bool true if data available, otherwise false
    bool IsLogMessageAvailable() override;

    /// @brief Enqueue SyncMessage
    /// @details
    /// counter_ is incremented by 1 to track message order.
    /// It will try to find an element until it succeeds to acquire a lock.
    ///
    /// This function shall be invoked from LogMessage class once ara::log::Sync() is invoked.
    void EnqueueSyncMessage() override;

    /// @brief Dequeue LogMessage
    /// Reads data at reader_ and store it into data parameter.
    ///
    /// This function shall be called from consumer thread when new data is available in ringBuffer_.
    /// Invocation of new data availability shall be handled between LogMessage class and consumer thread.
    /// @return Dequeued LogMessageData
    LogMessageData Dequeue() override;

    /// @brief Waits until new log message data is available in ring buffer
    /// This shall be invoked from consumer thread. Return result contain information whether
    /// to shutdown consumerThead or not.
    /// Notification will be raised from main thread with call enqueueLogMessage() function.
    /// @return bool shutdown signal status
    bool WaitForNewLogMessageData() override;

    /// @brief Notify new log message data availability
    void NotifyNewLogMessageData() noexcept override;

    /// @brief Resize buffer_. This is called on ara::core::Initialize() if SDG parameter libQueueSize is read
    /// @param[in] lib_queue_size Updated size of ring buffer (bytes)
    /// @return True if resize succeeded, otherwise false
    bool Resize(const size_t lib_queue_size) override;

    /// @brief notifies when buffer is drained
    void NotifyBufferIsDrained() noexcept override;

   private:
    class Node {
	   public:
        LogMessageData data{};
        std::atomic_bool isDequeued{};
        std::atomic_bool isLocked{};

        ~Node() = default;
        Node() = default;

        // Copy and move constructor for ara::core::Vector::resize()
        // Vector<T>.resize(count) requires T to satisfy the MoveInsertable & DefaultInsertable traits in cpp17
        Node(const Node& n) :
            data(n.data),
            isDequeued(n.isDequeued.load()),
            isLocked(n.isLocked.load()) {
        }
        Node(Node&& n) :
            data(std::move(n.data)),
            isDequeued(n.isDequeued.load()),  // atomics are neither copy nor move-constructible
            isLocked(n.isLocked.load()) {
        }

        Node& operator=(Node const& n) = delete;
        Node& operator=(Node&& n) = delete;
    };

    /// @brief maximum ring buffer elements
    /// Will be recalculated during Resize()
    size_t max_elements_ = ara::log::kRingbufferDefaultSize / sizeof(Node);

    /// @brief ring buffer
    ara::core::Vector<Node> buffer_ = ara::core::Vector<Node>(max_elements_);

    std::atomic_size_t current_write_index_{};
    std::atomic_size_t current_read_index_{};
    std::chrono::steady_clock::time_point int_tmsp_{};

    std::atomic_int overflow_{0};

    std::condition_variable new_message_{};

    /// @brief Write mutex to protect enqueueing from multiple threads at the same time
    ara::core::extension::Mutex write_mtx_{};

    /// @brief boolean flag if current_write_index_ is wrapped around the ring buffer
    std::atomic_bool is_wrap_{};

    /// @brief boolean variable to descibe whether sync is happening or not
    std::atomic_bool is_sync_{false};

    /// @brief protection for the is_sync_ member since it is accessed by clients as well as the consumer thread
    ara::core::extension::Mutex sync_state_protection_mutex_{};

    /// @brief queue of condition_variable_any
    ara::log::internal::SafeQueue<std::condition_variable*> sync_cond_queue_{};

    /// @brief  sets by consumer thread when the buffer is drained
    std::atomic_bool is_buffer_drained_{false};

    /// @brief  sets when new log message arrives in ring buffer
    std::atomic_bool is_notify_new_message_{false};

    /// @brief  mutex for dequeue
    std::mutex dequeue_mtx_{};

    /// @brief Enqueue data to ring buffer. Internally called by EnqueueLogMessage and EnqueueSyncMessage
    /// @param[in] logger       Logger object
    /// @param[in] logLevel     DltLogLevelType
    /// @param[in] buffer       One log message payload buffer
    /// @param[in] bufSize      Buffer size
    /// @param[in] argsNum      Number of arguments
    void EnqueueData(ILogChannel* logger, DltLogLevelType log_level, char* buffer, size_t buf_size,
                     std::uint8_t args_num);

    /// @brief Handles log messages during ara::log::Sync()
    /// If data is there in ring buffer it immediately exits
    /// Otherwise dequeue cond vars from sync_cond_queue_ and wakes all the user threads up
    void WaitSync();

    /// @brief Waits until new log message arrives in ring buffer, or when consumer thread
    /// drains buffer, if not during ara::log::Sync()
    void Wait();

#ifdef RINGBUFFER_INDEX
    /// @brief Mutex to print current indexes
    ara::core::extension::Mutex idx_mtx_{};
#endif
};

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_RING_BUFFER_H_
