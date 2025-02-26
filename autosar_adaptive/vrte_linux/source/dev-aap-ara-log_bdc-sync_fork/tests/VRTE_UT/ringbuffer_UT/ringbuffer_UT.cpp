//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <future>
#include <thread>

#include "LogSemaphoreMock.h"
#include "LogStreamStub.h"
#include "mocks/i_log_channel_mock.h"

#define private public
#include "core/ring_buffer.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;

// Needs to be defined for Resize test case
namespace bosch {
namespace vrte {
namespace log {
struct Node {
    LogMessageData data;
    std::atomic_bool isDequeued;
    std::atomic_bool isLocked;
};
}  // namespace log
}  // namespace vrte
}  // namespace bosch

class RingBuffer_UT : public ::testing::Test {
   public:
    DltLogLevelType logLevel = static_cast<DltLogLevelType>(LogLevel::kWarn);
    char buf[kLogBufMaxMsgSize] = "Test message";
    std::chrono::steady_clock::time_point steadyTime;
    std::chrono::system_clock::time_point systemTime;

    LogSemaphoreMockWrapper sem_;
};

TEST_F(RingBuffer_UT, Resize) {
    size_t new_l_size = 100000;
    size_t new_s_size = 10000;
    RingBuffer rb{};

    EXPECT_EQ(kRingbufferDefaultSize / sizeof(Node), rb.buffer_.size());
    EXPECT_TRUE(rb.Resize(new_l_size));
    EXPECT_EQ(new_l_size / sizeof(Node), rb.buffer_.size());
    EXPECT_EQ(new_l_size / sizeof(Node), rb.max_elements_);
    EXPECT_TRUE(rb.Resize(new_s_size));
    EXPECT_EQ(new_s_size / sizeof(Node), rb.buffer_.size());
    EXPECT_EQ(new_s_size / sizeof(Node), rb.max_elements_);
}

TEST_F(RingBuffer_UT, Resize_UpdateWriteReadIndex) {
    size_t new_s_size = 10000;
    RingBuffer rb{};
    rb.current_write_index_ = (new_s_size / sizeof(Node)) + 2;
    rb.current_read_index_ = (new_s_size / sizeof(Node)) + 1;

    testing::internal::CaptureStderr();
    EXPECT_TRUE(rb.Resize(new_s_size));
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_FALSE(rb.is_wrap_);
    EXPECT_THAT(
        testing::internal::GetCapturedStderr(),
        testing::HasSubstr("Warning: RingBuffer was resized smaller than before, so log messages could be dropped"));
}

TEST_F(RingBuffer_UT, Resize_UpdateWriteIndex) {
    size_t new_s_size = 10000;
    RingBuffer rb{};
    rb.current_write_index_ = (new_s_size / sizeof(Node)) + 2;

    testing::internal::CaptureStderr();
    EXPECT_TRUE(rb.Resize(new_s_size));
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.is_wrap_);
    EXPECT_THAT(
        testing::internal::GetCapturedStderr(),
        testing::HasSubstr("Warning: RingBuffer was resized smaller than before, so log messages could be dropped"));
}

TEST_F(RingBuffer_UT, Resize_UpdateReadIndex) {
    size_t new_s_size = 10000;
    RingBuffer rb{};
    rb.current_write_index_ = 1;
    rb.current_read_index_ = (new_s_size / sizeof(Node)) + 1;
    rb.is_wrap_ = true;

    testing::internal::CaptureStderr();
    EXPECT_TRUE(rb.Resize(new_s_size));
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_FALSE(rb.is_wrap_);
    EXPECT_THAT(
        testing::internal::GetCapturedStderr(),
        testing::HasSubstr("Warning: RingBuffer was resized smaller than before, so log messages could be dropped"));
}

TEST_F(RingBuffer_UT, Resize_error) {
    size_t new_z_size = 0;
    size_t new_m_size = sizeof(Node) - 1;
    RingBuffer rb{};

    EXPECT_EQ(kRingbufferDefaultSize / sizeof(Node), rb.buffer_.size());

    // Zero
    EXPECT_FALSE(rb.Resize(new_z_size));
    EXPECT_EQ(kRingbufferDefaultSize / sizeof(Node), rb.buffer_.size());
    EXPECT_EQ(kRingbufferDefaultSize / sizeof(Node), rb.max_elements_);

    // Less then sizeof(Node)
    EXPECT_FALSE(rb.Resize(new_m_size));
    EXPECT_EQ(kRingbufferDefaultSize / sizeof(Node), rb.buffer_.size());
    EXPECT_EQ(kRingbufferDefaultSize / sizeof(Node), rb.max_elements_);
}

TEST_F(RingBuffer_UT, EnqueueLogMessage) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_STREQ(buf, rb.buffer_[0].data.buffer);
    EXPECT_EQ(20, rb.buffer_[0].data.bufSize);
    EXPECT_EQ(1, rb.buffer_[0].data.argsNum);
    EXPECT_EQ(&lgr, rb.buffer_[0].data.logger);
    EXPECT_FALSE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
}

TEST_F(RingBuffer_UT, EnqueueLogMessage_locked) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    // Simulate the element is locked by other thread
    rb.buffer_[0].isLocked = true;

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_TRUE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    EXPECT_EQ(2, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_STREQ(buf, rb.buffer_[1].data.buffer);
    EXPECT_EQ(20, rb.buffer_[1].data.bufSize);
    EXPECT_EQ(1, rb.buffer_[1].data.argsNum);
    EXPECT_EQ(&lgr, rb.buffer_[1].data.logger);
    EXPECT_FALSE(rb.buffer_[1].isDequeued);
    EXPECT_FALSE(rb.buffer_[1].isLocked);

    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_TRUE(rb.buffer_[0].isLocked);
}

TEST_F(RingBuffer_UT, EnqueueLogMessage_Wrap) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    // Fill all elements
    for (int i = 0; i < static_cast<int>(rb.max_elements_); i++) {
        rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    }
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    // Overwrite buffer_[0]
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(1, rb.current_read_index_);

    // buffer_[0] has latest data
    EXPECT_FALSE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    // buffer_[1] has oldest data
    EXPECT_FALSE(rb.buffer_[1].isDequeued);
    EXPECT_FALSE(rb.buffer_[1].isLocked);
}

TEST_F(RingBuffer_UT, EnqueueLogMessage_MultiThread) {
    RingBuffer rb{};
    std::vector<std::thread> threads;
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    LogChannelMock lgr;

    // Spawn 10 threads
    for (int i = 0; i < 10; i++) {
        threads.push_back(std::thread([&]() { rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1); }));
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_EQ(10, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    // Verify enqueued data
    for (auto i = 0u; i < 10; i++) {
        EXPECT_FALSE(rb.buffer_[i].isDequeued);
        EXPECT_FALSE(rb.buffer_[i].isLocked);
    }
}

TEST_F(RingBuffer_UT, EnqueueLogMessage_sync) {
    RingBuffer rb{};
    rb.is_sync_ = true;
    rb.sync_cond_queue_ = {};

    std::promise<void> enqueue;
    auto f = enqueue.get_future();
    std::thread thr([&]() {
        f.wait();
        EXPECT_EQ(rb.sync_cond_queue_.empty(), true);
        rb.WaitForNewLogMessageData();
    });

    enqueue.set_value();
    usleep(1000 * 200);
    EXPECT_EQ(rb.sync_cond_queue_.empty(), true);
    rb.is_sync_ = true;  // This needs to be set here because after WaitForNewLogMessageData, is_sync_ is reset to false

    // set-up unlock the wait inside EnqueueLogMessage
    std::thread thr_unlock([&]() {
        usleep(1000 * 200);
        while (!rb.sync_cond_queue_.empty()) {
            std::condition_variable* cv = rb.sync_cond_queue_.front();
            cv->notify_one();
            rb.sync_cond_queue_.pop();
        }
    });

    rb.EnqueueLogMessage(nullptr, logLevel, buf, 20, 1);

    rb.NotifyNewLogMessageData();
    EXPECT_EQ(rb.is_sync_, true);
    thr.join();
    thr_unlock.join();
}

TEST_F(RingBuffer_UT, EnqueueLogMessage_ResizeToLarge) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    const size_t new_size = kRingbufferDefaultSize + 10000;
    const size_t new_elements = new_size / sizeof(Node);

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    // Fill all elements
    for (int i = 0; i < static_cast<int>(rb.max_elements_ - 1); i++) {
        rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    }
    EXPECT_EQ(rb.max_elements_ - 1, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    auto prev_index = rb.current_write_index_.load(std::memory_order_relaxed);
    EXPECT_TRUE(rb.Resize(new_size));
    EXPECT_EQ(new_elements, rb.buffer_.size());
    EXPECT_EQ(new_elements, rb.max_elements_);

    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);

    EXPECT_EQ(prev_index + 1, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
}

TEST_F(RingBuffer_UT, EnqueueLogMessage_ResizeToSmall) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    const size_t new_size = kRingbufferDefaultSize - 10000;
    const size_t new_elements = new_size / sizeof(Node);
    const size_t sub_ele = rb.max_elements_ - new_elements - 10;

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    // Fill all elements
    for (int i = 0; i < static_cast<int>(rb.max_elements_ - sub_ele); i++) {
        rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    }
    EXPECT_EQ(rb.max_elements_ - sub_ele, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    EXPECT_TRUE(rb.Resize(new_size));
    EXPECT_EQ(new_elements, rb.buffer_.size());
    EXPECT_EQ(new_elements, rb.max_elements_);
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);

    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(1, rb.current_read_index_);
}

TEST_F(RingBuffer_UT, EnqueueSyncMessage) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);

    std::thread notifyThread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        while (!rb.sync_cond_queue_.empty()) {
            rb.sync_cond_queue_.front()->notify_one();
            rb.sync_cond_queue_.pop();
        }
    });

    rb.EnqueueSyncMessage();
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    notifyThread.join();
}

TEST_F(RingBuffer_UT, EnqueueSyncMessage_message_not_exist) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    rb.EnqueueSyncMessage();
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
}

TEST_F(RingBuffer_UT, EnqueueSyncMessage_message_exist) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    std::thread notifyThread([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        while (!rb.sync_cond_queue_.empty()) {
            rb.sync_cond_queue_.front()->notify_one();
            rb.sync_cond_queue_.pop();
        }
    });
    rb.EnqueueSyncMessage();
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    notifyThread.join();
}

TEST_F(RingBuffer_UT, DequeueLogMessage) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    LogMessageData data = rb.Dequeue();
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(1, rb.current_read_index_);
    EXPECT_STREQ(buf, data.buffer);
    EXPECT_EQ(20, data.bufSize);
    EXPECT_EQ(1, data.argsNum);
    EXPECT_EQ(&lgr, data.logger);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
}

TEST_F(RingBuffer_UT, DequeueLogMessage_Skipped) {
    RingBuffer rb;
    LogMessageData data;
    std::vector<size_t> idx = {0, 2};
    std::vector<std::chrono::steady_clock::time_point> steadyV;
    std::vector<std::chrono::system_clock::time_point> systemV;

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    rb.current_write_index_ = 3;
    LogChannelMock lgr;

    // Simulate that buffer_[1] is skipped
    for (auto i : idx) {
        EXPECT_TRUE(rb.buffer_[i].isDequeued);
        EXPECT_FALSE(rb.buffer_[i].isLocked);
        rb.buffer_[i].data.logger = &lgr;
        memcpy(rb.buffer_[i].data.buffer, buf, 20);
        rb.buffer_[i].data.bufSize = 20;
        rb.buffer_[i].data.argsNum = 1;
        rb.buffer_[i].data.steadyTime = std::chrono::steady_clock::now();
        rb.buffer_[i].data.systemTime = std::chrono::system_clock::now();
        rb.buffer_[i].isDequeued = false;
        steadyV.push_back(rb.buffer_[i].data.steadyTime);
        systemV.push_back(rb.buffer_[i].data.systemTime);
    }

    auto j = 0u;
    for (auto i : idx) {
        data = rb.Dequeue();
        EXPECT_EQ(i + 1, rb.current_read_index_);
        EXPECT_STREQ(buf, data.buffer);
        EXPECT_EQ(20, data.bufSize);
        EXPECT_EQ(1, data.argsNum);
        EXPECT_EQ(&lgr, data.logger);
        EXPECT_EQ(steadyV[j].time_since_epoch().count(), data.steadyTime.time_since_epoch().count());
        EXPECT_EQ(systemV[j].time_since_epoch().count(), data.systemTime.time_since_epoch().count());
        EXPECT_TRUE(rb.buffer_[i].isDequeued);
        EXPECT_FALSE(rb.buffer_[i].isLocked);
        j++;
    }
}

TEST_F(RingBuffer_UT, DequeueLogMessage_Wrap) {
    RingBuffer rb{};
    LogMessageData data;
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
    LogChannelMock lgr;

    // Fill all elements + Overwrite buffer_[0]
    for (int i = 0; i < static_cast<int>(rb.max_elements_ + 1); i++) {
        rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    }
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(1, rb.current_read_index_);

    // Dequeue buffer_[1]
    data = rb.Dequeue();
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(2, rb.current_read_index_);
    EXPECT_STREQ(buf, data.buffer);
    EXPECT_EQ(20, data.bufSize);
    EXPECT_EQ(1, data.argsNum);
    EXPECT_EQ(&lgr, data.logger);
    EXPECT_TRUE(rb.buffer_[1].isDequeued);
    EXPECT_FALSE(rb.buffer_[1].isLocked);
}

TEST_F(RingBuffer_UT, DequeueLogMessage_MultiThread) {
    RingBuffer rb{};
    std::vector<std::thread> threads;
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    LogChannelMock lgr;

    // Spawn 10 threads
    for (int i = 0; i < 10; i++) {
        threads.push_back(std::thread([&]() { rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1); }));
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_EQ(10, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    // Dequeue all data, verify message order
    for (size_t i = 0; i < 10; i++) {
        LogMessageData data;
        EXPECT_FALSE(rb.buffer_[i].isDequeued);
        EXPECT_FALSE(rb.buffer_[i].isLocked);

        data = rb.Dequeue();
        EXPECT_STREQ(buf, data.buffer);
        EXPECT_EQ(20, data.bufSize);
        EXPECT_EQ(1, data.argsNum);
        EXPECT_EQ(&lgr, data.logger);
        EXPECT_TRUE(rb.buffer_[i].isDequeued);
        EXPECT_FALSE(rb.buffer_[i].isLocked);
    }

    EXPECT_EQ(10, rb.current_write_index_);
    EXPECT_EQ(10, rb.current_read_index_);
}

TEST_F(RingBuffer_UT, DequeueLogMessage_MultiLogger) {
    RingBuffer rb{};
    std::vector<std::thread> threads;
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    std::string cxt_id2 = "LOG2";

    LogChannelMock lgr;
    LogChannelMock lgr2;

    // Spawn 10 threads and enqueue 2 logger objects
    for (int i = 0; i < 10; i++) {
        threads.push_back(std::thread([&]() {
            if (i % 2 == 0) {
                rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
            } else {
                rb.EnqueueLogMessage(&lgr2, logLevel, buf, 20, 1);
            }
        }));
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_EQ(10, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    for (size_t i = 0; i < 10; i++) {
        LogMessageData data;
        EXPECT_FALSE(rb.buffer_[i].isDequeued);
        EXPECT_FALSE(rb.buffer_[i].isLocked);

        data = rb.Dequeue();
        EXPECT_STREQ(buf, data.buffer);
        EXPECT_EQ(20, data.bufSize);
        EXPECT_EQ(1, data.argsNum);
        EXPECT_TRUE((&lgr == data.logger) || (&lgr2 == data.logger));
        EXPECT_TRUE(rb.buffer_[i].isDequeued);
        EXPECT_FALSE(rb.buffer_[i].isLocked);
    }

    EXPECT_EQ(10, rb.current_write_index_);
    EXPECT_EQ(10, rb.current_read_index_);
}

TEST_F(RingBuffer_UT, DequeueLogMessage_ExceedIndex) {
    RingBuffer rb{};
    LogMessageData data;
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    rb.current_read_index_ = 1;

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(1, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
    LogChannelMock lgr;

    // Dequeue buffer_
    testing::internal::CaptureStderr();
    data = rb.Dequeue();
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(1, rb.current_read_index_);
    EXPECT_THAT(testing::internal::GetCapturedStderr(),
                testing::HasSubstr("Read index exceeds write index. Data is not dequeued."));
}

TEST_F(RingBuffer_UT, DequeueLogMessage_ResizeToLarge) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    const size_t new_size = kRingbufferDefaultSize + 10000;
    const size_t new_elements = new_size / sizeof(Node);

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    // Fill all elements
    for (int i = 0; i < static_cast<int>(rb.max_elements_ - 1); i++) {
        rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    }
    EXPECT_EQ(rb.max_elements_ - 1, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    // Dequeue all elements
    for (int i = 0; i < static_cast<int>(rb.max_elements_ - 1); i++) {
        (void)rb.Dequeue();
    }
    EXPECT_EQ(rb.max_elements_ - 1, rb.current_write_index_);
    EXPECT_EQ(rb.max_elements_ - 1, rb.current_read_index_);

    // Resize
    auto prev_index = rb.current_write_index_.load(std::memory_order_relaxed);
    EXPECT_TRUE(rb.Resize(new_size));
    EXPECT_EQ(new_elements, rb.buffer_.size());
    EXPECT_EQ(new_elements, rb.max_elements_);

    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);

    EXPECT_EQ(prev_index + 1, rb.current_write_index_);
    EXPECT_EQ(prev_index, rb.current_read_index_);

    (void)rb.Dequeue();

    EXPECT_EQ(prev_index + 1, rb.current_write_index_);
    EXPECT_EQ(prev_index + 1, rb.current_read_index_);
}

TEST_F(RingBuffer_UT, DequeueLogMessage_ResizeToSmall) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    const size_t new_size = kRingbufferDefaultSize - 10000;
    const size_t new_elements = new_size / sizeof(Node);
    const size_t sub_ele = rb.max_elements_ - new_elements - 10;

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    // Fill all elements
    for (int i = 0; i < static_cast<int>(rb.max_elements_ - sub_ele); i++) {
        rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    }
    EXPECT_EQ(rb.max_elements_ - sub_ele, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    // Dequeue all elements except last one
    for (int i = 0; i < static_cast<int>(rb.max_elements_ - sub_ele - 1); i++) {
        (void)rb.Dequeue();
    }
    EXPECT_EQ(rb.max_elements_ - sub_ele, rb.current_write_index_);
    EXPECT_EQ(rb.max_elements_ - sub_ele - 1, rb.current_read_index_);

    // Resize
    // auto prev_index = rb.current_write_index_.load(std::memory_order_relaxed);
    EXPECT_TRUE(rb.Resize(new_size));
    EXPECT_EQ(new_elements, rb.buffer_.size());
    EXPECT_EQ(new_elements, rb.max_elements_);
    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);

    // Nothing will be dequeued
    (void)rb.Dequeue();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
}

TEST_F(RingBuffer_UT, DequeueLogMessage_failed_node_isLocked) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    LogChannelMock lgr;
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    rb.buffer_[0].isLocked = true;
    std::thread thr([&]() {
        usleep(10);
        rb.buffer_[0].isLocked = false;
    });
    LogMessageData data = rb.Dequeue();
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(1, rb.current_read_index_);
    EXPECT_STREQ(buf, data.buffer);
    EXPECT_EQ(20, data.bufSize);
    EXPECT_EQ(1, data.argsNum);
    EXPECT_EQ(&lgr, data.logger);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
    thr.join();
}

TEST_F(RingBuffer_UT, WaitForNewLogMessageData_WaitSync) {
    RingBuffer rb{};

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);

    std::thread reader([&]() {
        usleep(10000);
        rb.NotifyNewLogMessageData();
    });
    std::condition_variable sync_cond;
    rb.sync_cond_queue_.push(&sync_cond);
    rb.is_sync_ = true;

    EXPECT_FALSE(rb.WaitForNewLogMessageData());
    reader.join();
}

TEST_F(RingBuffer_UT, WaitForNewLogMessageData_Wait) {
    RingBuffer rb{};

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
    EXPECT_FALSE(rb.is_buffer_drained_);

    std::thread reader([&]() {
        usleep(10000);
        rb.NotifyNewLogMessageData();
    });

    EXPECT_FALSE(rb.WaitForNewLogMessageData());
    reader.join();
}

ACTION_P(Wait, ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    return;
}

TEST_F(RingBuffer_UT, WaitSync_logMessage_not_available) {
    RingBuffer rb{};

    EXPECT_EQ(0, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_TRUE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
    LogChannelMock lgr;
    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    rb.WaitSync();
    EXPECT_EQ(1, rb.current_write_index_);
    EXPECT_EQ(0, rb.current_read_index_);
    EXPECT_FALSE(rb.buffer_[0].isDequeued);
    EXPECT_FALSE(rb.buffer_[0].isLocked);
}

TEST_F(RingBuffer_UT, NotifyBufferIsDrained) {
    // Arrange
    RingBuffer rb{};
    std::unique_lock<std::mutex> lk(rb.dequeue_mtx_);
    rb.is_buffer_drained_ = false;

    // Act
    std::thread t([&](){
        std::this_thread::sleep_for(std::chrono::seconds(2));
        rb.NotifyBufferIsDrained();
    });
    t.detach();

    // Wait for notification
    rb.new_message_.wait(lk, [&](){ return rb.is_buffer_drained_; });

    // Assert
    EXPECT_TRUE(rb.is_buffer_drained_);
}

TEST_F(RingBuffer_UT, IsLogMessageAvailable) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    LogChannelMock lgr;

    rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    EXPECT_TRUE(rb.IsLogMessageAvailable());

    (void)rb.Dequeue();
    EXPECT_FALSE(rb.IsLogMessageAvailable());
}

TEST_F(RingBuffer_UT, IsLogMessageAvailable_error) {
    RingBuffer rb{};

    EXPECT_FALSE(rb.IsLogMessageAvailable());
}

TEST_F(RingBuffer_UT, IsLogMessageAvailable_Wrap) {
    RingBuffer rb{};
    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();
    LogChannelMock lgr;

    // Fill all elements
    for (int i = 0; i < static_cast<int>(rb.max_elements_ + 1); i++) {
        rb.EnqueueLogMessage(&lgr, logLevel, buf, 20, 1);
    }

    for (int i = 0; i < static_cast<int>(rb.max_elements_); i++) {
        EXPECT_TRUE(rb.IsLogMessageAvailable());
        (void)rb.Dequeue();
    }

    EXPECT_FALSE(rb.IsLogMessageAvailable());
}

TEST_F(RingBuffer_UT, IsLogMessageAvailable_SmallBuffer) {
    RingBuffer rb{};
    rb.Resize(3 * sizeof(RingBuffer::Node));
    EXPECT_EQ(rb.max_elements_, 3);

    steadyTime = std::chrono::steady_clock::now();
    systemTime = std::chrono::system_clock::now();

#define ENQ rb.EnqueueLogMessage(nullptr, logLevel, buf, 20, 1)
#define DEQ (void)rb.Dequeue()
#define EXP(RI, WI, AV)                     \
    EXPECT_EQ(rb.current_read_index_, RI);  \
    EXPECT_EQ(rb.current_write_index_, WI); \
    EXPECT_EQ(rb.IsLogMessageAvailable(), AV)

    EXP(0, 0, false);

    // Single Enq
    ENQ;
    EXP(0, 1, true);
    DEQ;
    EXP(1, 1, false);

    // Double Enq
    ENQ;
    ENQ;
    EXP(1, 0, true);
    DEQ;
    DEQ;
    EXP(0, 0, false);

    // Full Enq
    ENQ;
    ENQ;
    ENQ;
    EXP(0, 0, true);
    DEQ;
    DEQ;
    DEQ;
    EXP(0, 0, false);

#undef EXP
#undef ENQ
#undef DEQ
}
