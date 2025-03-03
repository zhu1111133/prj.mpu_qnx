#include <gmock/gmock.h>

#define private public
#include "application_gateway.h"
#undef private

#include "thread_pool.h"

#include "gtest/gtest.h"
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{
extern thread_pool m_thr_pool;

namespace testing
{
class ApplicationGatewayStartStopTest : public ::testing::Test
{
protected:
    std::shared_ptr<application_gateway> m_app_gw;

    virtual void SetUp() override
    {
        m_app_gw = std::make_shared<application_gateway>("sample_app");
    }

    virtual void TearDown() override
    {
        m_someip_map_handler.clear_all_someip_maps();
        m_thr_pool.stop();
        m_app_gw.reset();
    }
};

///
/// @brief Tests that the destructor catches std::bad_weak_ptr throw by subcalls.
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - No exception is thrown by reset, which also calls the managed object's destructor.
///
TEST_F(ApplicationGatewayStartStopTest, DestructorDoesntThrowBadWeakPtr)
{
    // Initialize application_gateway with special name that causes stop() to throw std::bad_weak_ptr
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("BAD_WEAK_PTR_APP");
    app_gw->init();

    // Verify that the destructor does not throw, even if stop() throws.
    EXPECT_NO_THROW(app_gw.reset());
}

///
/// @brief Tests the behavior of application_gateway::init
/// when initialization fails
///
/// Expected:
/// - No exception is thrown
/// - m_someip_handler is initialized
/// - m_sd_runtime is set to nullptr
///
TEST_F(ApplicationGatewayStartStopTest, InitSDFailed)
{
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("");

    m_someip_map_handler.m_tx_request_route_handler = nullptr;
    m_someip_map_handler.m_rx_request_route_handler = nullptr;

    // Execute Test
    EXPECT_NO_THROW(app_gw->init());

    // Confirm that someip_map_handlers are set
    EXPECT_NE(m_someip_map_handler.m_tx_request_route_handler, nullptr);
    EXPECT_NE(m_someip_map_handler.m_rx_request_route_handler, nullptr);

    // Confirm that someip_handler is initialized
    EXPECT_NE(app_gw->m_someip_handler, nullptr);
    EXPECT_TRUE(app_gw->m_someip_handler->is_initialized());

    // Confirm that sd_runtime is reset
    EXPECT_EQ(app_gw->m_sd_runtime, nullptr);

    app_gw.reset();
}

///
/// @brief Tests the behavior of application_gateway::init
/// when initialization succeeds
///
/// Expected:
/// - No exception is thrown
/// - m_someip_handler is initialized
/// - sd_runtime::init is invoked
/// - sd_runtime register functions are invoked
///
TEST_F(ApplicationGatewayStartStopTest, InitSDSucceeded)
{
    m_someip_map_handler.m_tx_request_route_handler = nullptr;
    m_someip_map_handler.m_rx_request_route_handler = nullptr;

    // Execute Test
    EXPECT_NO_THROW(m_app_gw->init());

    // Confirm that someip_map_handlers are set
    EXPECT_NE(m_someip_map_handler.m_tx_request_route_handler, nullptr);
    EXPECT_NE(m_someip_map_handler.m_rx_request_route_handler, nullptr);

    // Confirm that someip_handler is initialized
    EXPECT_NE(m_app_gw->m_someip_handler, nullptr);
    EXPECT_TRUE(m_app_gw->m_someip_handler->is_initialized());

    // Confirm that sd_runtime is initialized
    EXPECT_NE(m_app_gw->m_sd_runtime, nullptr);
    EXPECT_EQ(m_app_gw->m_sd_runtime->m_state, class_state::INITIALIZED);

    // Confirm that sd_runtime register functions are invoked
    EXPECT_TRUE(m_app_gw->m_sd_runtime->m_availability_handler_invoked);
    EXPECT_TRUE(m_app_gw->m_sd_runtime->m_subscription_handler_invoked);
    EXPECT_TRUE(m_app_gw->m_sd_runtime->m_subscriber_handler_invoked);
    EXPECT_TRUE(m_app_gw->m_sd_runtime->m_tcp_state_handler_invoked);
}

///
/// @brief Tests the behavior of application_gateway::start
/// and application_gateway::stop
/// when application_gateway::init is not yet invoked
///
/// Expected:
/// - No exception is thrown
/// - No thread is created
///
TEST_F(ApplicationGatewayStartStopTest, StartStopNotInitialized)
{
    // Set max threads
    m_thr_pool.m_thread_pool_size = 0;

    // Execute Test
    EXPECT_NO_THROW(m_app_gw->start());

    // Confirm that no thread was created
    EXPECT_EQ(m_thr_pool.m_thread_pool.size(), 0);
    EXPECT_NO_THROW(m_app_gw->stop());
}

///
/// @brief Tests the behavior of application_gateway::start
/// and application_gateway::stop
/// when application_gateway::init is already invoked
///
/// Expected:
/// - No exception is thrown
/// - sd_runtime::start is invoked
/// - 1 thread is created
/// - sd_runtime::stop is invoked
///
TEST_F(ApplicationGatewayStartStopTest, StartStopInitialized)
{
    // Set max threads
    m_thr_pool.m_thread_pool_size = 1;

    // Initialize application_gateway
    EXPECT_NO_THROW(m_app_gw->init());
    EXPECT_EQ(m_app_gw->m_sd_runtime->m_state, class_state::INITIALIZED);

    // Execute Test
    EXPECT_NO_THROW(m_app_gw->start());

    // Confirm that sd_runtime::start is invoked
    // and 1 thread has been created
    EXPECT_EQ(m_app_gw->m_sd_runtime->m_state, class_state::STARTED);
    EXPECT_EQ(m_thr_pool.m_thread_pool.size(), 1);

    // Stop application_gateway
    // and confirm that sd_runtime::stop is invoked
    EXPECT_NO_THROW(m_app_gw->stop());
    EXPECT_EQ(m_app_gw->m_sd_runtime->m_state, class_state::STOPPED);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
