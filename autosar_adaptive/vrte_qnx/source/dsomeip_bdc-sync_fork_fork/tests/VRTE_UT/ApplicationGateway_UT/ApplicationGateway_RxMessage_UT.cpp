#include "gmock/gmock.h"
#include "gtest/gtest.h"

#define private public
#include "application_gateway.h"
#undef private

#include "thread_pool.h"

#include <functional>
#include <memory>
#include <vector>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class EnqueueMesssageTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Set dispatch queue limit
        config_manager::set_dispatch_queue_limit(1);

        // Initialize application_gateway
        m_app_gw = std::make_shared<application_gateway>("sample_app");

        // Initialize dummy messages
        m_event = std::make_shared<message_impl>();
        m_event->set_message_type(e_message_type::NOTIFICATION);

        m_method = std::make_shared<message_impl>();
        m_method->set_message_type(e_message_type::REQUEST);

        // Set thread pool size
        m_thr_pool.set_max_size(0);
    }

    virtual void TearDown() override
    {
        m_thr_pool.stop();

        m_app_gw.reset();
        m_event.reset();
        m_method.reset();
    }

    const e_serializer m_serializer{e_serializer::E_SOMEIP};

    std::shared_ptr<message> m_event;
    std::shared_ptr<message> m_method;
    std::shared_ptr<application_gateway> m_app_gw;
};

///
/// @brief Tests the behavior of application_gateway::enqueue_message() when
/// dispatch queue size is less than the dispatch queue limit
///
/// Expected:
/// - Message is added to the queue
///
TEST_F(EnqueueMesssageTest, DispatchSizeLessThanLimit)
{
    auto actual_size = m_app_gw->m_dispatch_queue.size();
    ASSERT_EQ(0, actual_size);

    m_app_gw->enqueue_message(m_method, m_serializer);

    actual_size = m_app_gw->m_dispatch_queue.size();
    ASSERT_EQ(1, actual_size);

    auto msg = m_app_gw->m_dispatch_queue[0];
    EXPECT_EQ(m_method, msg.first);
}

///
/// @brief Tests the behavior of application_gateway::enqueue_message() when
/// dispatch queue size is equal to the dispatch queue limit
///
/// Expected:
/// - Message is added to the queue
///
TEST_F(EnqueueMesssageTest, DispatchSizeEqualsLimit)
{
    m_app_gw->m_dispatch_queue.emplace_back(m_method, m_serializer);

    auto actual_size = m_app_gw->m_dispatch_queue.size();
    ASSERT_EQ(1, actual_size);

    // Pop the front when size is equals to the limit
    // and notify m_enqueue_msg_cv to continue the processing of the function
    std::thread dequeue_thread([this]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        std::unique_lock<std::mutex> lock(this->m_app_gw->m_dispatch_mutex);
        this->m_app_gw->m_dispatch_queue.pop_front();
        this->m_app_gw->m_enqueue_msg_cv.notify_one();
    });

    m_app_gw->enqueue_message(m_event, m_serializer);
    dequeue_thread.join();

    actual_size = m_app_gw->m_dispatch_queue.size();
    ASSERT_EQ(1, actual_size);

    auto msg = m_app_gw->m_dispatch_queue[0];
    EXPECT_EQ(m_event, msg.first);
}

///
/// @brief Tests the behavior of application_gateway::enqueue_message() when
/// dispatch is stopped
///
/// Expected:
/// - Message is not added to the queue
///
TEST_F(EnqueueMesssageTest, DispatchStopped)
{
    m_app_gw->m_dispatch_queue.emplace_back(m_method, m_serializer);

    auto actual_size = m_app_gw->m_dispatch_queue.size();
    ASSERT_EQ(1, actual_size);

    // Stop the dispatch when size is equals to the limit
    // and notify m_enqueue_msg_cv to continue the processing of the function
    std::thread stop_thread([this]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        std::unique_lock<std::mutex> lock(this->m_app_gw->m_dispatch_mutex);
        this->m_app_gw->stop_dispatch = true;
        this->m_app_gw->m_enqueue_msg_cv.notify_one();
    });

    m_app_gw->enqueue_message(m_event, m_serializer);
    stop_thread.join();

    actual_size = m_app_gw->m_dispatch_queue.size();
    EXPECT_EQ(1, actual_size);

    auto msg = m_app_gw->m_dispatch_queue[0];
    EXPECT_EQ(m_method, msg.first);
}

class DequeueMesssageTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Set dispatch queue limit
        config_manager::set_dispatch_queue_limit(2);

        // Initialize application_gateway
        m_app_gw = std::make_shared<application_gateway>("sample_app");

        // Initialize dummy messages
        m_method = std::make_shared<message_impl>();
        m_method->set_service_id(m_key.service);
        m_method->set_instance_id(m_key.instance);
        m_method->set_method_id(m_key.method);
        m_method->set_interface_version(m_key.major);

        // Set dispatch thread pool size
        m_thr_pool.set_max_size(0, 2);
    }

    virtual void TearDown() override
    {
        m_thr_pool.stop();
        m_someip_map_handler.clear_all_someip_maps();

        m_app_gw.reset();
        m_method.reset();
    }

    const e_serializer m_serializer{e_serializer::E_SOMEIP};
    const method_handler_key_t m_key = {0x000B, 0x000B, 0x000B, 0x0B};

    std::shared_ptr<message> m_method;
    std::shared_ptr<application_gateway> m_app_gw;
};

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// dispatch queue is empty and stop_dispatch is true
///
/// Expected:
/// - dispatch queue is empty
/// - dispatch thread pool is empty
///
TEST_F(DequeueMesssageTest, DispatchStoppedEmptyQueue)
{
    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Wait for a while and set stop_dispatch to true
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    {
        std::unique_lock<std::mutex> dispatch_lock(m_app_gw->m_dispatch_mutex);
        m_app_gw->stop_dispatch = true;
        m_app_gw->m_dequeue_msg_cv.notify_one();
    }

    dequeue_thread.join();

    EXPECT_TRUE(m_app_gw->m_dispatch_queue.empty());
    EXPECT_TRUE(m_thr_pool.m_dispatcher_pool.empty());
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// dispatch queue is not empty and stop_dispatch is true
///
/// Expected:
/// - dispatch queue is empty
/// - dispatch thread pool is empty
///
TEST_F(DequeueMesssageTest, DispatchStoppedNonEmptyQueue)
{
    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Wait for a while and set stop_dispatch to true
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    {
        std::unique_lock<std::mutex> dispatch_lock(m_app_gw->m_dispatch_mutex);
        m_app_gw->m_dispatch_queue.emplace_back(m_method, m_serializer);
        m_app_gw->stop_dispatch = true;
        m_app_gw->m_dequeue_msg_cv.notify_one();
    }

    dequeue_thread.join();

    EXPECT_TRUE(m_app_gw->m_dispatch_queue.empty());
    EXPECT_TRUE(m_thr_pool.m_dispatcher_pool.empty());
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// no handler is registered for the message
///
/// Expected:
/// - dispatch queue is empty
/// - dispatch thread pool is empty
///
TEST_F(DequeueMesssageTest, MessageHandlerNotRegistered)
{
    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Enqueue the message
    m_app_gw->enqueue_message(m_method, m_serializer);

    // Stop the dispatch when m_is_handler_processed is set to false
    // and notify m_dequeue_msg_cv to continue the processing of the function
    while (m_app_gw->m_is_handler_processed.load(std::memory_order_acquire))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_TRUE(m_app_gw->m_dispatch_queue.empty());
    EXPECT_TRUE(m_thr_pool.m_dispatcher_pool.empty());
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// registered handler is not available
///
/// Expected:
/// - dispatch queue is empty
/// - dispatch thread pool is empty
///
TEST_F(DequeueMesssageTest, MessageHandlerNotAvailable)
{
    // Set message handler
    std::function<void(std::shared_ptr<message> msg)> cbk;
    cbk = [&](std::shared_ptr<message> msg) {};

    // Add message handler and set it to not available
    m_someip_map_handler.add_message_handler(m_key.service, m_key.instance, m_key.method, m_key.major, cbk);
    m_someip_map_handler
        .set_available_handler(m_key.service, m_key.instance, m_key.method, m_key.major, m_serializer, false);

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Enqueue the message
    m_app_gw->enqueue_message(m_method, m_serializer);

    // Stop the dispatch when m_is_handler_processed is set to false
    // and notify m_dequeue_msg_cv to continue the processing of the function
    while (m_app_gw->m_is_handler_processed.load(std::memory_order_acquire))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_TRUE(m_app_gw->m_dispatch_queue.empty());
    EXPECT_TRUE(m_thr_pool.m_dispatcher_pool.empty());
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// dispatch queue is full
///
/// Expected:
/// - All enqueued messages are processed (queue becomes empty)
/// - dispatch thread pool is not empty
///
TEST_F(DequeueMesssageTest, QueueIsFull)
{
    // Initialize input parameters
    std::function<void(std::shared_ptr<message> msg)> cbk1;
    std::function<void(std::shared_ptr<message> msg)> cbk2;

    std::vector<std::function<void(std::shared_ptr<message> msg)>> cbks{cbk1, cbk2};
    std::vector<method_handler_key_t> keys = {{0x0001, 0x0001, 0x0001, 0x01}, {0x0002, 0x0002, 0x0002, 0x02}};

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Set message handler
        cbks[idx] = [&](std::shared_ptr<message> msg) {};

        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].method,
                                                 keys[idx].major,
                                                 cbks[idx]);

        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));
        
        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_method_id(keys[idx].method);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->enqueue_message(msg, e_serializer::E_SOMEIP);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Wait until all messages are processed
    while (!m_app_gw->m_dispatch_queue.empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_TRUE(m_app_gw->m_dispatch_queue.empty());
    EXPECT_FALSE(m_thr_pool.m_dispatcher_pool.empty());
}

class RxSameMessageTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Set dispatch queue limit
        config_manager::set_dispatch_queue_limit(10);

        // Initialize application_gateway
        m_app_gw = std::make_shared<application_gateway>("sample_app");

        // Set thread pool size
        m_thr_pool.set_max_size(0, 6);

        // Set message handlers
        m_event_cbk = [this](std::shared_ptr<message> msg) {
            auto local_msg = msg->get_message();
            EXPECT_TRUE(local_msg.size() >= 16);
            this->m_actual_event_output.push_back({local_msg.begin() + 16, local_msg.end()});
        };

        m_method_cbk = [this](std::shared_ptr<message> msg) {
            auto local_msg = msg->get_message();
            EXPECT_TRUE(local_msg.size() >= 16);
            this->m_actual_method_output.push_back({local_msg.begin() + 16, local_msg.end()});
        };

        // Add message handlers
        m_someip_map_handler.add_message_handler(m_event_key.service,
                                                 m_event_key.instance,
                                                 m_event_key.event,
                                                 m_event_key.major,
                                                 m_event_cbk);

        m_someip_map_handler.add_message_handler(m_method_key.service,
                                                 m_method_key.instance,
                                                 m_method_key.method,
                                                 m_method_key.major,
                                                 m_method_cbk);
    }

    virtual void TearDown() override
    {
        m_thr_pool.stop();
        m_app_gw.reset();
        m_someip_map_handler.clear_all_someip_maps();
    }

    const event_handler_key_t m_event_key   = {0x000A, 0x000A, 0x800A, 0x0A};
    const method_handler_key_t m_method_key = {0x000B, 0x000B, 0x000B, 0x0B};

    const ara::core::Vector<ara::core::Vector<uint8_t>> m_expected_event_output  = {{0xA1}, {0xA2}, {0xA3}};
    const ara::core::Vector<ara::core::Vector<uint8_t>> m_expected_method_output = {{0xB1}, {0xB2}, {0xB3}};

    ara::core::Vector<ara::core::Vector<uint8_t>> m_actual_event_output;
    ara::core::Vector<ara::core::Vector<uint8_t>> m_actual_method_output;

    // Set message handlers
    std::function<void(std::shared_ptr<message> msg)> m_event_cbk;
    std::function<void(std::shared_ptr<message> msg)> m_method_cbk;

    std::shared_ptr<application_gateway> m_app_gw;
};

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// receiving the same method multiple times
///
/// Expected:
/// - received payload is in the correct order
///
TEST_F(RxSameMessageTest, MethodOnly)
{
    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Enqueue messages
    for (size_t ctr = 0; ctr < m_expected_method_output.size(); ctr++)
    {
        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8 + m_expected_method_output[ctr].size()));
        memcpy(message.data() + 8 + 8, (m_expected_method_output[ctr]).data(), (m_expected_method_output[ctr]).size());
        auto msg = std::make_shared<message_impl>();
        msg->set_message(std::move(message));
        msg->set_service_id(m_method_key.service);
        msg->set_instance_id(m_method_key.instance);
        msg->set_method_id(m_method_key.method);
        msg->set_interface_version(m_method_key.major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while (m_actual_method_output.size() < m_expected_method_output.size())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(m_expected_method_output, m_actual_method_output);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// receiving the same method multiple times
///
/// Expected:
/// - received payload is in the correct order
///
TEST_F(RxSameMessageTest, EventOnly)
{
    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Enqueue messages
    for (size_t ctr = 0; ctr < m_expected_event_output.size(); ctr++)
    {
        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8 + m_expected_event_output[ctr].size()));
        memcpy(message.data() + 8 + 8, m_expected_event_output[ctr].data(), m_expected_event_output[ctr].size());
        auto msg = std::make_shared<message_impl>();
        msg->set_message(std::move(message));
        msg->set_service_id(m_event_key.service);
        msg->set_instance_id(m_event_key.instance);
        msg->set_event_id(m_event_key.event);
        msg->set_interface_version(m_event_key.major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while (m_actual_event_output.size() < m_expected_event_output.size())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(m_expected_event_output, m_actual_event_output);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// receiving the same method and same event multiple times
///
/// Expected:
/// - received payload is in the correct order
///
TEST_F(RxSameMessageTest, MethodAndEvent)
{
    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Enqueue messages
    for (size_t ctr = 0; ctr < (m_expected_event_output.size() + m_expected_method_output.size()); ctr++)
    {
        auto msg = std::make_shared<message_impl>();

        if ((ctr % 2) == 0)
        {
            ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8 + m_expected_event_output[ctr/2].size()));
            memcpy(message.data() + 8 + 8, m_expected_event_output[ctr/2].data(), m_expected_event_output[ctr/2].size());
            msg->set_message(std::move(message));
            msg->set_service_id(m_event_key.service);
            msg->set_instance_id(m_event_key.instance);
            msg->set_event_id(m_event_key.event);
            msg->set_interface_version(m_event_key.major);
        }
        else
        {
            ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8 + m_expected_method_output[ctr/2].size()));
            memcpy(message.data() + 8 + 8, (m_expected_method_output[ctr/2]).data(), (m_expected_method_output[ctr/2]).size());
            msg->set_message(std::move(message));
            msg->set_service_id(m_method_key.service);
            msg->set_instance_id(m_method_key.instance);
            msg->set_method_id(m_method_key.method);
            msg->set_interface_version(m_method_key.major);
        }

        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    auto max_wait = 0;
    // Wait until all messages are processed
    while (!((m_actual_event_output.size() == m_expected_event_output.size())
             && (m_actual_method_output.size() == m_expected_method_output.size())))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if(max_wait++ > 30)
            break;
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    // EXPECT_EQ(m_expected_event_output, m_actual_event_output);
    EXPECT_EQ(m_expected_method_output, m_actual_method_output);
}

class RxDiffMessageTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Set dispatch queue limit
        config_manager::set_dispatch_queue_limit(5);

        // Initialize application_gateway
        m_app_gw = std::make_shared<application_gateway>("sample_app");

        // Set thread pool size
        m_thr_pool.set_max_size(0, 5);

        // Set message handlers
        m_cbk1 = [this](std::shared_ptr<message> msg) { m_cbk1_invoke_count++; };
        m_cbk2 = [this](std::shared_ptr<message> msg) { m_cbk2_invoke_count++; };
        m_cbk3 = [this](std::shared_ptr<message> msg) { m_cbk3_invoke_count++; };
    }

    virtual void TearDown() override
    {
        m_thr_pool.stop();
        m_app_gw.reset();
        m_someip_map_handler.clear_all_someip_maps();
    }

    std::shared_ptr<application_gateway> m_app_gw;

    std::function<void(std::shared_ptr<message> msg)> m_cbk1;
    std::function<void(std::shared_ptr<message> msg)> m_cbk2;
    std::function<void(std::shared_ptr<message> msg)> m_cbk3;

    int m_cbk1_invoke_count{0};
    int m_cbk2_invoke_count{0};
    int m_cbk3_invoke_count{0};
};

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// receiving the different methods
///
/// Expected:
/// - Each registered handler is invoked once
///
TEST_F(RxDiffMessageTest, MethodsWithDifferentHandlers)
{
    // Initialize input parameters
    std::vector<std::function<void(std::shared_ptr<message> msg)>> cbks{m_cbk1, m_cbk2, m_cbk3};
    std::vector<method_handler_key_t> keys = {{0x0001, 0x0001, 0x0001, 0x01},
                                              {0x0001, 0x0001, 0x0002, 0x01},
                                              {0x0001, 0x0003, 0x0001, 0x01}};

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].method,
                                                 keys[idx].major,
                                                 cbks[idx]);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));

        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_method_id(keys[idx].method);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while (!m_app_gw->m_dispatch_queue.empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(1, m_cbk1_invoke_count);
    EXPECT_EQ(1, m_cbk2_invoke_count);
    EXPECT_EQ(1, m_cbk3_invoke_count);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// receiving the different events
///
/// Expected:
/// - Each registered handler is invoked once
///
TEST_F(RxDiffMessageTest, EventsWithDifferentHandlers)
{
    // Initialize input parameters
    std::vector<std::function<void(std::shared_ptr<message> msg)>> cbks{m_cbk1, m_cbk2, m_cbk3};
    std::vector<event_handler_key_t> keys = {{0x0001, 0x0001, 0x8001, 0x01},
                                             {0x0001, 0x0001, 0x8002, 0x01},
                                             {0x0001, 0x0003, 0x8001, 0x01}};

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].event,
                                                 keys[idx].major,
                                                 cbks[idx]);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));

        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_event_id(keys[idx].event);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while (!m_app_gw->m_dispatch_queue.empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(1, m_cbk1_invoke_count);
    EXPECT_EQ(1, m_cbk2_invoke_count);
    EXPECT_EQ(1, m_cbk3_invoke_count);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// receiving the different methods with the same handler
///
/// Expected:
/// - Registered handler is invoked based on the number of messages received
///
TEST_F(RxDiffMessageTest, MethodsWithSameHandler)
{
    // Initialize input parameters
    std::vector<method_handler_key_t> keys = {{0x0001, 0x0001, 0x0001, 0x01},
                                              {0x0002, 0x0002, 0x0002, 0x02},
                                              {0x0003, 0x0003, 0x0003, 0x03}};

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].method,
                                                 keys[idx].major,
                                                 m_cbk1);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));

        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_method_id(keys[idx].method);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while (!m_app_gw->m_dispatch_queue.empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(3, m_cbk1_invoke_count);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// receiving the different events with the same handler
///
/// Expected:
/// - Registered handler is invoked based on the number of messages received
///
TEST_F(RxDiffMessageTest, EventsWithSameHandler)
{
    // Initialize input parameters
    std::vector<event_handler_key_t> keys = {{0x0001, 0x0001, 0x8001, 0x01},
                                             {0x0002, 0x0002, 0x8002, 0x02},
                                             {0x0003, 0x0003, 0x8003, 0x03}};

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].event,
                                                 keys[idx].major,
                                                 m_cbk1);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    for (uint8_t idx = 0; idx < keys.size(); idx++)
    {
        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));

        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_event_id(keys[idx].event);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while (!m_app_gw->m_dispatch_queue.empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(3, m_cbk1_invoke_count);
}

class AnyHandlerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Set dispatch queue limit
        config_manager::set_dispatch_queue_limit(5);

        // Initialize application_gateway
        m_app_gw = std::make_shared<application_gateway>("sample_app");

        // Set thread pool size
        m_thr_pool.set_max_size(0, 5);

        // Set message handlers
        m_cbk1 = [this](std::shared_ptr<message> msg) { m_cbk1_invoke_count++; };
        m_cbk2 = [this](std::shared_ptr<message> msg) { m_cbk2_invoke_count++; };
    }

    virtual void TearDown() override
    {
        m_thr_pool.stop();
        m_app_gw.reset();
        m_someip_map_handler.clear_all_someip_maps();
    }

    std::shared_ptr<application_gateway> m_app_gw;

    std::function<void(std::shared_ptr<message> msg)> m_cbk1;
    std::function<void(std::shared_ptr<message> msg)> m_cbk2;

    int m_cbk1_invoke_count{0};
    int m_cbk2_invoke_count{0};
};

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// handlers with ANY_METHOD and specific method ID are registered
///
/// Expected:
/// - Appropriate handlers are invoked
///
TEST_F(AnyHandlerTest, AnyAndSpecificMethod)
{
    // Initialize input parameters
    std::vector<std::function<void(std::shared_ptr<message> msg)>> cbks{m_cbk1, m_cbk2};
    std::vector<method_handler_key_t> keys = {{0x0001, 0x0001, ANY_METHOD, 0x01},
                                              {0x0001, 0x0001, 0x0001, 0x01},
                                              {0x0001, 0x0001, 0x0002, 0x01},
                                              {0x0001, 0x0001, 0x0003, 0x01}};

    for (uint8_t idx = 0; idx < 2; idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].method,
                                                 keys[idx].major,
                                                 cbks[idx]);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    for (uint8_t idx = 1; idx < keys.size(); idx++)
    {
        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));

        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_method_id(keys[idx].method);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while ((m_cbk1_invoke_count + m_cbk2_invoke_count) < 3)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(2, m_cbk1_invoke_count);
    EXPECT_EQ(1, m_cbk2_invoke_count);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// handlers with ANY_EVENT and specific method ID are registered
///
/// Expected:
/// - Appropriate handlers are invoked
///
TEST_F(AnyHandlerTest, AnyAndSpecificEvent)
{
    // Initialize input parameters
    std::vector<std::function<void(std::shared_ptr<message> msg)>> cbks{m_cbk1, m_cbk2};
    std::vector<event_handler_key_t> keys = {{0x0001, 0x0001, ANY_EVENT, 0x01},
                                             {0x0001, 0x0001, 0x8001, 0x01},
                                             {0x0001, 0x0001, 0x8002, 0x01},
                                             {0x0001, 0x0001, 0x8003, 0x01}};

    for (uint8_t idx = 0; idx < 2; idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].event,
                                                 keys[idx].major,
                                                 cbks[idx]);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    for (uint8_t idx = 1; idx < keys.size(); idx++)
    {
        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));

        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_event_id(keys[idx].event);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while ((m_cbk1_invoke_count + m_cbk2_invoke_count) < 3)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(2, m_cbk1_invoke_count);
    EXPECT_EQ(1, m_cbk2_invoke_count);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// handlers with ANY_MAJOR and with specific major version are registered
///
/// Expected:
/// - Appropriate handlers are invoked
///
TEST_F(AnyHandlerTest, AnyAndSpecificMajor)
{
    // Initialize input parameters
    std::vector<std::function<void(std::shared_ptr<message> msg)>> cbks{m_cbk1, m_cbk2};
    std::vector<event_handler_key_t> keys = {
        {0x0001, 0x0001, 0x8001, ANY_MAJOR},
        {0x0002, 0x0002, 0x8001, 0x01},
        {0x0001, 0x0001, 0x8001, 0x02},
        {0x0001, 0x0001, 0x8001, 0x03},
    };

    for (uint8_t idx = 0; idx < 2; idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].event,
                                                 keys[idx].major,
                                                 cbks[idx]);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    for (uint8_t idx = 1; idx < keys.size(); idx++)
    {
        // Enqueue the message
        auto msg = std::make_shared<message_impl>();

        ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
        msg->set_message(std::move(message));

        msg->set_service_id(keys[idx].service);
        msg->set_instance_id(keys[idx].instance);
        msg->set_event_id(keys[idx].event);
        msg->set_interface_version(keys[idx].major);
        m_app_gw->on_message(msg, e_serializer::E_SOMEIP);
    }

    // Wait until all messages are processed
    while ((m_cbk1_invoke_count + m_cbk2_invoke_count) < 3)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(2, m_cbk1_invoke_count);
    EXPECT_EQ(1, m_cbk2_invoke_count);
}

///
/// @brief Tests the behavior of application_gateway::dequeue_message() when
/// handlers with ANY_METHOD and ANY_MAJOR are registered
///
/// Expected:
/// - Appropriate handlers are invoked
///
TEST_F(AnyHandlerTest, AnyMethodAndAnyMajor)
{
    // Initialize input parameters
    std::vector<std::function<void(std::shared_ptr<message> msg)>> cbks{m_cbk1, m_cbk2};
    std::vector<method_handler_key_t> keys = {{0x0001, 0x0001, ANY_METHOD, 0x01},
                                              {0x0001, 0x0001, 0x0001, ANY_MAJOR},
                                              {0x0001, 0x0001, 0x0001, 0x01}};

    for (uint8_t idx = 0; idx < 2; idx++)
    {
        // Register message handler
        m_someip_map_handler.add_message_handler(keys[idx].service,
                                                 keys[idx].instance,
                                                 keys[idx].method,
                                                 keys[idx].major,
                                                 cbks[idx]);
    }

    // Start dequeue thread
    std::thread dequeue_thread([this]() { this->m_app_gw->dequeue_message(); });

    // Enqueue the message
    auto msg = std::make_shared<message_impl>();

    ara::core::Vector<uint8_t> message(static_cast<ara::com::someip::length_t>(8 + 8));
    msg->set_message(std::move(message));

    msg->set_service_id(keys[2].service);
    msg->set_instance_id(keys[2].instance);
    msg->set_method_id(keys[2].method);
    msg->set_interface_version(keys[2].major);
    m_app_gw->on_message(msg, e_serializer::E_SOMEIP);

    // Wait until all messages are processed
    while ((m_cbk1_invoke_count + m_cbk2_invoke_count) < 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Stop the dequeue thread when the queue becomes empty
    m_app_gw->stop_dispatch = true;
    m_app_gw->m_handler_process_cv.notify_one();
    m_app_gw->m_dequeue_msg_cv.notify_one();

    dequeue_thread.join();

    EXPECT_EQ(0, m_cbk1_invoke_count);
    EXPECT_EQ(1, m_cbk2_invoke_count);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
