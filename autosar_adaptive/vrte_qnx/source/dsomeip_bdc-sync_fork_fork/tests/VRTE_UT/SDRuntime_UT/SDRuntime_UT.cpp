#include "gtest/gtest.h"

#define private public
#include "sd_runtime.cpp"
#undef private

#include "service_discovery_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
log_manager m_log_mgr;

namespace testing
{
class SdRuntimeTest : public ::testing::Test
{
protected:
    std::shared_ptr<sd_runtime> m_runtime;

    virtual void SetUp() override
    {
        m_runtime                                     = std::make_shared<sd_runtime>("sample_app");
        service_discovery_manager::get().m_state      = class_state::UNKNOWN;
        service_discovery_manager::get().m_sd_message = sd_message::UNKNOWN;
    }

    virtual void TearDown() override
    {
        m_runtime.reset();
    }
};

///
/// @brief Tests the behavior of sd_runtime::init
///
/// Expected:
/// - sd_runtime::init returns true
/// - local_gateway::init is invoked
///
TEST_F(SdRuntimeTest, Init)
{
    // Execute Test
    EXPECT_TRUE(m_runtime->init());

    // Confirm that local_gateway::init is invoked
    // local_gateway::init stub sets service_discovery_manager state to INITIALIZED
    EXPECT_EQ(service_discovery_manager::get().m_state, class_state::INITIALIZED);
}

///
/// @brief Tests the behavior of sd_runtime::init when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - sd_runtime::init returns false
/// - local_gateway::init is not invoked
///
TEST_F(SdRuntimeTest, InitLocalGwNullPtr)
{
    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execute Test
    EXPECT_FALSE(m_runtime->init());

    // Confirm that local_gateway::init is not invoked
    EXPECT_NE(service_discovery_manager::get().m_state, class_state::INITIALIZED);
}

///
/// @brief Tests the behavior of sd_runtime::start
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::start is invoked
///
TEST_F(SdRuntimeTest, Start)
{
    // Execute Test
    EXPECT_NO_THROW(m_runtime->start());

    // Confirm that local_gateway::start is invoked
    // local_gateway::start stub sets service_discovery_manager state to STARTED
    EXPECT_EQ(service_discovery_manager::get().m_state, class_state::STARTED);
}

///
/// @brief Tests the behavior of sd_runtime::start when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::start is not invoked
///
TEST_F(SdRuntimeTest, StartLocalGwNullPtr)
{
    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->start());

    // Confirm that local_gateway::start is not invoked
    EXPECT_NE(service_discovery_manager::get().m_state, class_state::STARTED);
}

///
/// @brief Tests the behavior of sd_runtime::stop
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::stop is invoked
///
TEST_F(SdRuntimeTest, Stop)
{
    // Execute Test
    EXPECT_NO_THROW(m_runtime->stop());

    // Confirm that local_gateway::stop is invoked
    // local_gateway::stop stub sets service_discovery_manager state to STOPPED
    EXPECT_EQ(service_discovery_manager::get().m_state, class_state::STOPPED);
}

///
/// @brief Tests the behavior of sd_runtime::stop when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::stop is not invoked
///
TEST_F(SdRuntimeTest, StopLocalGwNullPtr)
{
    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->stop());

    // Confirm that local_gateway::stop is not invoked
    EXPECT_NE(service_discovery_manager::get().m_state, class_state::STOPPED);
}

///
/// @brief Tests the behavior of sd_runtime::register_availability_handler
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_availability_handler is invoked
///
TEST_F(SdRuntimeTest, RegisterAvailabilityHandler)
{
    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_availability_handler([&invoked](service_id_t,
                                                                        instance_id_t,
                                                                        major_version_t,
                                                                        minor_version_t,
                                                                        const ara::core::Map<protocol_type, endpoint_t>&,
                                                                        bool,
                                                                        bool,
                                                                        bool,
                                                                        e_availability_status) { invoked = true; }));

    // Confirm that local_gateway::register_availability_handler is invoked
    EXPECT_TRUE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::register_availability_handler when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_availability_handler is not invoked
///
TEST_F(SdRuntimeTest, RegisterAvailabilityHandlerLocalGwNullPtr)
{
    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_availability_handler([&invoked](service_id_t,
                                                                        instance_id_t,
                                                                        major_version_t,
                                                                        minor_version_t,
                                                                        const ara::core::Map<protocol_type, endpoint_t>&,
                                                                        bool,
                                                                        bool,
                                                                        bool,
                                                                        e_availability_status) { invoked = true; }));

    // Confirm that local_gateway::register_availability_handler is not invoked
    EXPECT_FALSE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::register_subscription_handler
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_subscription_handler is invoked
///
TEST_F(SdRuntimeTest, RegisterSubscriptionHandler)
{
    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_subscription_handler(
        [&invoked](
            service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const endpoint_t&, bool, bool, bool, bool) {
            invoked = true;
        }));

    // Confirm that local_gateway::register_subscription_handler is invoked
    EXPECT_TRUE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::register_subscription_handler when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_subscription_handler is not invoked
///
TEST_F(SdRuntimeTest, RegisterSubscriptionHandlerLocalGwNullPtr)
{
    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_subscription_handler(
        [&invoked](
            service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const endpoint_t&, bool, bool, bool, bool) {
            invoked = true;
        }));

    // Confirm that local_gateway::register_subscription_handler is not invoked
    EXPECT_FALSE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::register_subscriber_handler
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_subscriber_handler is invoked
///
TEST_F(SdRuntimeTest, RegisterSubscriberHandler)
{
    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_subscriber_handler([&invoked](service_id_t,
                                                                      instance_id_t,
                                                                      major_version_t,
                                                                      eventgroup_id_t,
                                                                      const ara::core::Map<protocol_type, endpoint_t>&,
                                                                      bool,
                                                                      bool,
                                                                      bool,
                                                                      bool) { invoked = true; }));

    // Confirm that local_gateway::register_subscriber_handler is invoked
    EXPECT_TRUE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::register_subscriber_handler when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_subscriber_handler is not invoked
///
TEST_F(SdRuntimeTest, RegisterSubscriberHandlerLocalGwNullPtr)
{
    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_subscriber_handler([&invoked](service_id_t,
                                                                      instance_id_t,
                                                                      major_version_t,
                                                                      eventgroup_id_t,
                                                                      const ara::core::Map<protocol_type, endpoint_t>&,
                                                                      bool,
                                                                      bool,
                                                                      bool,
                                                                      bool) { invoked = true; }));

    // Confirm that local_gateway::register_subscriber_handler is not invoked
    EXPECT_FALSE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::register_tcp_state_handler
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_tcp_state_handler is invoked
///
TEST_F(SdRuntimeTest, RegisterTcpStateHandler)
{
    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_tcp_state_handler([&invoked](service_id_t,
                                                                     instance_id_t,
                                                                     major_version_t,
                                                                     const ara::core::Map<protocol_type, endpoint_t>&,
                                                                     bool& connected) {
        invoked   = true;
        connected = false;
    }));

    // Confirm that local_gateway::register_tcp_state_handler is invoked
    EXPECT_TRUE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::register_tcp_state_handler when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::register_tcp_state_handler is not invoked
///
TEST_F(SdRuntimeTest, RegisterTcpStateHandlerLocalGwNullPtr)
{
    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    bool invoked = false;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->register_tcp_state_handler([&invoked](service_id_t,
                                                                     instance_id_t,
                                                                     major_version_t,
                                                                     const ara::core::Map<protocol_type, endpoint_t>&,
                                                                     bool& connected) {
        invoked   = true;
        connected = false;
    }));

    // Confirm that local_gateway::register_tcp_state_handler is not invoked
    EXPECT_FALSE(invoked);
}

///
/// @brief Tests the behavior of sd_runtime::find_service
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::find_service is invoked
///
TEST_F(SdRuntimeTest, FindService)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    minor_version_t minor_version = 0x0001;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->find_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::find_service is invoked
    // local_gateway::find_service stub sets service_discovery_manager sd_message to FIND_SERVICE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::FIND_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::find_service when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::find_service is not invoked
///
TEST_F(SdRuntimeTest, FindServiceLocalGwNullPtr)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    minor_version_t minor_version = 0x0001;

    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->find_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::find_service is not invoked
    EXPECT_NE(service_discovery_manager::get().m_sd_message, sd_message::FIND_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::stop_find_service
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::stop_find_service is invoked
///
TEST_F(SdRuntimeTest, StopFindService)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    minor_version_t minor_version = 0x0001;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->stop_find_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::stop_find_service is invoked
    // local_gateway::stop_find_service stub sets service_discovery_manager sd_message to STOP_FIND_SERVICE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::STOP_FIND_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::stop_find_service when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::stop_find_service is not invoked
///
TEST_F(SdRuntimeTest, StopFindServiceLocalGwNullPtr)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    minor_version_t minor_version = 0x0001;

    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->stop_find_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::stop_find_service is not invoked
    EXPECT_NE(service_discovery_manager::get().m_sd_message, sd_message::STOP_FIND_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::offer_service
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::offer_service is invoked
///
TEST_F(SdRuntimeTest, OfferService)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00000000;

    // Execte test
    EXPECT_NO_THROW(m_runtime->offer_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::offer_service is invoked
    // local_gateway::offer_service stub sets service_discovery_manager sd_message to OFFER_SERVICE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::OFFER_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::offer_service when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::offer_service is not invoked
///
TEST_F(SdRuntimeTest, OfferServiceLocalGwNullPtr)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00000000;

    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execte test
    EXPECT_NO_THROW(m_runtime->offer_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::offer_service is not invoked
    EXPECT_NE(service_discovery_manager::get().m_sd_message, sd_message::OFFER_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::stop_offer_service
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::stop_offer_service is invoked
///
TEST_F(SdRuntimeTest, StopOfferService)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00000000;

    // Execte test
    EXPECT_NO_THROW(m_runtime->stop_offer_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::stop_offer_service is invoked
    // local_gateway::stop_offer_service stub sets service_discovery_manager sd_message to STOP_OFFER_SERVICE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::STOP_OFFER_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::stop_offer_service when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::stop_offer_service is not invoked
///
TEST_F(SdRuntimeTest, StopOfferServiceLocalGwNullPtr)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00000000;

    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execte test
    EXPECT_NO_THROW(m_runtime->stop_offer_service(service_id, instance_id, major_version, minor_version));

    // Confirm that local_gateway::stop_offer_service is not invoked
    EXPECT_NE(service_discovery_manager::get().m_sd_message, sd_message::STOP_OFFER_SERVICE);
}

///
/// @brief Tests the behavior of sd_runtime::subscribe
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::subscribe is invoked
///
TEST_F(SdRuntimeTest, SubscribeEventgroup)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    eventgroup_id_t eventgroup_id = 0x0001;
    ara::core::Map<protocol_type, endpoint_t> endpoints;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::subscribe is invoked
    // local_gateway::subscribe stub sets service_discovery_manager sd_message to SUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Tests the behavior of sd_runtime::subscribe when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::subscribe is not invoked
///
TEST_F(SdRuntimeTest, SubscribeEventgroupLocalGwNullPtr)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    eventgroup_id_t eventgroup_id = 0x0001;
    ara::core::Map<protocol_type, endpoint_t> endpoints;

    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::subscribe is not invoked
    EXPECT_NE(service_discovery_manager::get().m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Tests the behavior of sd_runtime::unsubscribe
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::unsubscribe is invoked
///
TEST_F(SdRuntimeTest, UnsubscribeEventgroup)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    eventgroup_id_t eventgroup_id = 0x0001;
    ara::core::Map<protocol_type, endpoint_t> endpoints;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::unsubscribe is invoked
    // local_gateway::unsubscribe stub sets service_discovery_manager sd_message to UNSUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::UNSUBSCRIBE);
}

///
/// @brief Tests the behavior of sd_runtime::unsubscribe when
///        sd_runtime::sd_runtime_impl::m_local_gw is nullptr
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::unsubscribe is not invoked
///
TEST_F(SdRuntimeTest, UnsubscribeEventgroupLocalGwNullPtr)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x0001;
    eventgroup_id_t eventgroup_id = 0x0001;
    ara::core::Map<protocol_type, endpoint_t> endpoints;

    // Set m_local_gw to nullptr
    m_runtime->m_sd_runtime->m_local_gw = nullptr;

    // Execute Test
    EXPECT_NO_THROW(m_runtime->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::unsubscribe is not invoked
    EXPECT_NE(service_discovery_manager::get().m_sd_message, sd_message::UNSUBSCRIBE);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara