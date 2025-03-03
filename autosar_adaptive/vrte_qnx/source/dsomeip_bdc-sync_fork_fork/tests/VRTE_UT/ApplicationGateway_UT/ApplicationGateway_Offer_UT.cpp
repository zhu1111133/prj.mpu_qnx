#include "gtest/gtest.h"
#include <gmock/gmock.h>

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
extern thread_pool m_thr_pool;

namespace testing
{
class ApplicationGatewayTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize Threads
        config_manager& cfg_mgr   = config_manager::get_instance();
        cfg_mgr.empty_config_flag = false;
        m_thr_pool.set_max_size(10, 5);
    }
    virtual void TearDown() override
    {
        // Stop Thread
        m_thr_pool.stop();
        m_someip_map_handler.clear_all_someip_maps();
    }
};

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is unavailable
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerServiceUnavailable)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerServiceAvailable)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{0x2};
    const major_version_t major{0x2};
    const minor_version_t minor{0x2};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    minor_version_t result_minor{0};
    bool result_is_available = false;
    bool result_is_expired   = false;
    bool is_handler_invoked  = false;
    bool any_flag            = false;

    availability_handler_t handler = [&](service_id_t service,
                                         instance_id_t instance,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool is_available,
                                         bool is_expired) {
        result_service_id   = service;
        result_instance_id  = instance;
        result_major        = major;
        result_minor        = minor;
        result_is_available = is_available;
        result_is_expired   = is_expired;
        is_handler_invoked  = true;
    };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Add available offer
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.at(0), nullptr);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(minor, result_minor);
    EXPECT_TRUE(result_is_available);
    EXPECT_FALSE(result_is_expired);
    EXPECT_TRUE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available but
/// application_gateway::stop() is invoked
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerServiceAvailableStopped)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{0x2};
    const major_version_t major{0x2};
    const minor_version_t minor{0x2};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Invoke stop
    app_gw->stop();

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and application_gateway::unregister_availability_handler() deletes
/// the availability handler from the map when the service is available even if handler set is null
///
/// Expected:
/// - register_availability_handler does not throw an exception
/// - handler is registered in map using register_availability_handler()
/// - handler is deleted from map using unregister_availability_handler()
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerServiceAvailableHandlerNotSet)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{0x2};
    const major_version_t major{0x2};
    const minor_version_t minor{0x2};
    bool any_flag                  = false;
    availability_handler_t handler = nullptr;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    EXPECT_NO_THROW(app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler));

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    availability_handler_key_t key = {service_id, instance_id, major};
    ASSERT_EQ(m_someip_map_handler.m_availability_handlers.count(key), 1);

    // Check handler result
    EXPECT_EQ(result.at(0), nullptr);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and application_gateway::unregister_availability_handler() deletes
/// the availability handler from the map when the service is available and ANY_INSTANCE is set
/// even if handler set is null
///
/// Expected:
/// - register_availability_handler does not throw an exception
/// - handler is registered in map using register_availability_handler()
/// - handler is deleted from map using unregister_availability_handler()
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyInstanceHandlerNotSet)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x2};
    const minor_version_t minor{0x2};
    bool any_flag                  = false;
    availability_handler_t handler = nullptr;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    EXPECT_NO_THROW(app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler));

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    availability_handler_key_t key        = {service_id, instance_id, major};
    availability_handler_minor_key_t key2 = {minor, any_flag};
    auto handler_value                    = m_someip_map_handler.m_availability_handlers.find(key);
    EXPECT_NE(handler_value, m_someip_map_handler.m_availability_handlers.end());
    ASSERT_NE(handler_value->second.find(key2), handler_value->second.end());

    // Check handler result
    EXPECT_EQ(result.at(0), nullptr);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is unavailable when the
/// instance_id is set to ANY_INSTANCE and the service is the first element in the service_instance_map
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - find_service is sent
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyInstanceServiceUnavailableFirstElement)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is invoked
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is unavailable when the
/// instance_id is set to ANY_INSTANCE and the service is NOT the first element in the service_instance_map
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - find_service is sent
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyInstanceServiceUnavailableNotFirstElement)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is invoked
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// instance_id is set to ANY_INSTANCE
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - find_service is not sent
/// - handler is invoked multiple times
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyInstanceServiceAvailable)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x2};
    const minor_version_t minor{0x2};
    bool any_flag                       = false;
    service_id_t result_service_id[2]   = {0, 0};
    instance_id_t result_instance_id[2] = {0, 0};
    major_version_t result_major[2]     = {0, 0};
    minor_version_t result_minor[2]     = {0, 0};
    int invoke_count{0}, expected_invoke_count{2};
    bool result_is_available[2]           = {false, false};
    bool result_is_expired[2]             = {false, false};
    bool is_handler_invoked[2]            = {false, false};
    instance_id_t expected_instance_id[2] = {0x2, 0x4};

    availability_handler_t handler = [&](service_id_t service,
                                         instance_id_t instance,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool is_available,
                                         bool is_expired) {
        result_service_id[invoke_count]   = service;
        result_instance_id[invoke_count]  = instance;
        result_major[invoke_count]        = major;
        result_minor[invoke_count]        = minor;
        result_is_available[invoke_count] = is_available;
        result_is_expired[invoke_count]   = is_expired;
        is_handler_invoked[invoke_count]  = true;
        invoke_count++;
    };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Add available offer
    m_someip_map_handler.add_rx_offer(service_id, expected_instance_id[0], major, minor);
    m_someip_map_handler.add_rx_offer(service_id, expected_instance_id[1], major, minor);

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is not sent
    EXPECT_NE(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is invoked
    EXPECT_EQ(invoke_count, expected_invoke_count);
    for (int itr = 0; itr < invoke_count; itr++)
    {
        EXPECT_EQ(service_id, result_service_id[itr]);
        EXPECT_EQ(expected_instance_id[itr], result_instance_id[itr]);
        EXPECT_EQ(major, result_major[itr]);
        EXPECT_EQ(minor, result_minor[itr]);
        EXPECT_TRUE(result_is_available[itr]);
        EXPECT_FALSE(result_is_expired[itr]);
        EXPECT_TRUE(is_handler_invoked[itr]);
    }

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// instance_id is set to ANY_INSTANCE but stop_handler is set to true
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyInstanceServiceAvailableStopped)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x2};
    const minor_version_t minor{0x2};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Stop handler
    app_gw->stop_handler = true;

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// instance_id is set to ANY_INSTANCE but service_id is not found in required_services of the config
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - find_service is not sent
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyInstanceServiceNotFound)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x3};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x3};
    const minor_version_t minor{0x3};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Add available but not match offer
    m_someip_map_handler.add_rx_offer(0x1, 0x1, 0x1, 0x1);

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is not sent
    EXPECT_NE(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// instance_id is set to ANY_INSTANCE but no services exist in the config
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyInstanceNoConfig)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x3};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x3};
    const minor_version_t minor{0x3};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = true;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when service is unavailable when
/// major version is set to ANY_MAJOR and service_instance is the first element
///
/// Expected:
/// - find_service is sent
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMajorServiceUnavailableFirstElement)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const major_version_t major{ANY_MAJOR};
    const minor_version_t minor{0x1};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is invoked
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when service is unavailable when
/// major version is set to ANY_MAJOR and service_instance is not the first element
///
/// Expected:
/// - find_service is sent
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMajorServiceUnavailableNotFirstElement)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{ANY_MAJOR};
    const minor_version_t minor{0x1};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is invoked
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// major version is set to ANY_MAJOR
///
/// Expected:
/// - find_service is not sent
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - handler is invoked multiple times
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMajorServiceAvailable)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{0x2};
    const major_version_t major{ANY_MAJOR};
    const minor_version_t minor{0x2};
    bool any_flag = false;
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    minor_version_t result_minor{0};
    int invoke_count{0}, expected_invoke_count{1};
    bool result_is_available{false};
    bool result_is_expired{false};
    bool is_handler_invoked{false};
    major_version_t expected_major{0x2};

    availability_handler_t handler = [&](service_id_t service,
                                         instance_id_t instance,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool is_available,
                                         bool is_expired) {
        result_service_id   = service;
        result_instance_id  = instance;
        result_major        = major;
        result_minor        = minor;
        result_is_available = is_available;
        result_is_expired   = is_expired;
        is_handler_invoked  = true;
        invoke_count++;
    };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Add available offer
    m_someip_map_handler.add_rx_offer(service_id, instance_id, expected_major, minor);

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is not sent
    EXPECT_NE(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is invoked
    EXPECT_EQ(invoke_count, expected_invoke_count);
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(expected_major, result_major);
    EXPECT_EQ(minor, result_minor);
    EXPECT_TRUE(result_is_available);
    EXPECT_FALSE(result_is_expired);
    EXPECT_TRUE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// major version is set to ANY_MAJOR but no services exist in the config
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMajorNoConfig)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x3};
    const instance_id_t instance_id{0x3};
    const major_version_t major{ANY_MAJOR};
    const minor_version_t minor{0x3};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = true;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when service is unavailable when
/// minor version is set to ANY_MINOR and service_instance is the first element
///
/// Expected:
/// - find_service is sent
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMinorServiceUnavailableFirstElement)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{ANY_MINOR};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is invoked
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when service is unavailable when
/// minor version is set to ANY_MINOR and service_instance is not the first element
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - find_service is sent
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMinorServiceUnavailableNotFirstElement)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{ANY_MINOR};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is invoked
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// minor version is set to ANY_MINOR
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - find_service is not sent
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - handler is invoked multiple times
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMinorServiceAvailable)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x2};
    const instance_id_t instance_id{0x2};
    const major_version_t major{0x2};
    const minor_version_t minor{ANY_MINOR};
    bool any_flag = false;
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    minor_version_t result_minor{0};
    int invoke_count{0}, expected_invoke_count{1};
    bool result_is_available{false};
    bool result_is_expired{false};
    bool is_handler_invoked{false};
    minor_version_t expected_minor{0x2};

    availability_handler_t handler = [&](service_id_t service,
                                         instance_id_t instance,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool is_available,
                                         bool is_expired) {
        result_service_id   = service;
        result_instance_id  = instance;
        result_major        = major;
        result_minor        = minor;
        result_is_available = is_available;
        result_is_expired   = is_expired;
        is_handler_invoked  = true;
        invoke_count++;
    };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    app_gw->m_sd_runtime = std::make_shared<sd_runtime>("sample_app");

    // Add available offer
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, expected_minor);

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    // Check if find_service is not sent
    EXPECT_NE(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is invoked
    EXPECT_EQ(invoke_count, expected_invoke_count);
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(expected_minor, result_minor);
    EXPECT_TRUE(result_is_available);
    EXPECT_FALSE(result_is_expired);
    EXPECT_TRUE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map when the service is available when the
/// minor version is set to ANY_MINOR but no services exist in the config
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyMinorNoConfig)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x3};
    const instance_id_t instance_id{0x3};
    const major_version_t major{0x3};
    const minor_version_t minor{ANY_MINOR};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = true;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map with any_flag true and that application_gateway::unregister_availability_handler()
/// deletes the availability handler from the map with any_flag true
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - nullptr is returned by get_availability_handler after unregister_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterAvailabilityHandlerAnyFlagTrue)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    bool any_flag           = true;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Unregister availability handler
    app_gw->unregister_availability_handler(service_id, instance_id, major, minor, any_flag);

    result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_EQ(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map with service id of any
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterAvailabilityHandlerAnyService)
{
    // Initialize Handler Keys
    const instance_id_t instance_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(ANY_SERVICE, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(ANY_SERVICE, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map with handler of nullptr
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
///
TEST_F(ApplicationGatewayTest, RegisterAvailabilityHandlerNullptr)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    bool any_flag = false;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Add available offer
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, nullptr);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that application_gateway::register_availability_handler() adds the availability
/// handler to the map when stop handler is true
///
/// Expected:
/// - nullptr is not returned by get_availability_handler after register_availability_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, RegisterAvailabilityHandlerStopHandlerIsTrue)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    bool any_flag           = false;
    bool is_handler_invoked = false;
    availability_handler_t handler =
        [&is_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");
    app_gw->stop_handler                        = true;

    // Add available offer
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register availability handler
    app_gw->register_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    auto result = m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor);

    // Check handler result
    EXPECT_NE(result.empty(), true);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Test that checks is_available of application_gateway returns true when service instance is available
///
/// Expected:
/// - app_gw->is_available() equals to true
///
TEST_F(ApplicationGatewayTest, IsAvailableServiceIntanceAvailable)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000000};

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Execute test
    EXPECT_TRUE(app_gw->is_available(service_id, instance_id, major, minor));
}

///
/// @brief Test that checks is_available of application_gateway returns false when service instance is not available
///
/// Expected:
/// - app_gw->is_available() equals to false
///
TEST_F(ApplicationGatewayTest, IsAvailableServiceIntanceNotAvailable)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Test Parameters
    const service_id_t service_id{0x0063};
    const service_id_t unknown_service_id{0x0064};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000000};

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Execute test
    EXPECT_FALSE(app_gw->is_available(unknown_service_id, instance_id, major, minor));
}

///
/// @brief Test that checks on_rx_offer_service() of application_gateway throws no exceptions when protocol type is udp
///
/// Expected:
/// - No exception is thrown when invoking on_rx_offer_service
/// - app_gw->is_available() equals to true
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxOfferServiceUdp)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");
    app_gw->init();

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x0001};
    const event_id_t event{0x8002};
    const bool is_reboot_detected{false};
    bool any_flag = false;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xc8a8000a, 0x1771);

    // Initialize Tx Subscribe
    std::shared_ptr<tx_subscribe_info> sub_info = std::make_shared<tx_subscribe_info>();
    sub_info->state                             = e_subscriber_state::UNSUBSCRIBED;
    sub_info->service_id                        = service;
    sub_info->instance_id                       = instance;
    sub_info->major                             = major;
    sub_info->eventgroup                        = eventgroup;

    // Add Tx Subscribe in map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, sub_info);

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // find_service is invoked after register_availability
    EXPECT_NE(app_gw->m_sd_runtime->m_sd_message, sd_message::FIND_SERVICE);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_offer_service(service, instance, major, minor, is_reboot_detected, ipv4_endpoints));

    // app_gw->is_available should be true
    EXPECT_TRUE(app_gw->is_available(service, instance, major, minor));

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // subscribe_handler_invoked is equals to true
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Test that checks on_rx_offer_service() of application_gateway throws no exceptions when protocol type is tcp
///
/// Expected:
/// - No exception is thrown when invoking on_rx_offer_service
/// - app_gw->is_available() equals to true
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxOfferServiceTcp)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const bool is_reboot_detected{false};
    bool any_flag = false;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xc8a8000a, 0x1771);

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_offer_service(service, instance, major, minor, is_reboot_detected, ipv4_endpoints));

    // app_gw->is_available should be true
    EXPECT_TRUE(app_gw->is_available(service, instance, major, minor));

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);
}

///
/// @brief Test that checks on_rx_offer_service() of application_gateway throws no exceptions when reboot is detected
///
/// Expected:
/// - No exception is thrown when invoking on_rx_offer_service
/// - app_gw->is_available() equals to true
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxOfferServiceRebootDetected)
{
    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x0001};
    const event_id_t event{0x8002};
    const bool is_reboot_detected{true};
    bool any_flag = false;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xc8a8000a, 0x1771);

    // Add Rx Offer in map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Initialize Route Info
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->udp.dst.addr          = "200.168.0.10";
    route_info->udp.dst.port          = 6001;

    // Add Tx Request Route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Initialize Tx Subscribe
    std::shared_ptr<tx_subscribe_info> sub_info = std::make_shared<tx_subscribe_info>();
    sub_info->state                             = e_subscriber_state::SUBSCRIBED;
    sub_info->service_id                        = service;
    sub_info->instance_id                       = instance;
    sub_info->major                             = major;
    sub_info->eventgroup                        = eventgroup;

    // Add Tx Subscribe in map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, sub_info);

    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");
    app_gw->init();

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // no handler is invoked yet
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::UNKNOWN);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_offer_service(service, instance, major, minor, is_reboot_detected, ipv4_endpoints));

    // app_gw->is_available should be true
    EXPECT_TRUE(app_gw->is_available(service, instance, major, minor));

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // subscribe_handler_invoked is equals to true
    EXPECT_EQ(app_gw->m_sd_runtime->m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Test that checks on_rx_offer_service() of application_gateway throws no exceptions when configuration is null
///
/// Expected:
/// - No exception is thrown when invoking on_rx_offer_service
/// - app_gw->is_available() is equal to false
/// - is_availability_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, OnRxOfferServiceConfigIsNull)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set service-instance values
    const service_id_t service{0x0067};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const bool is_reboot_detected{false};
    bool any_flag = false;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xc8a8000a, 0x1771);

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_offer_service(service, instance, major, minor, is_reboot_detected, ipv4_endpoints));

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // Check if availability handler is not invoked
    EXPECT_FALSE(is_availability_handler_invoked);
}

///
/// @brief Test that checks on_rx_offer_service() of application_gateway throws no exceptions when protocol is not defined
///
/// Expected:
/// - No exception is thrown when invoking on_rx_offer_service
/// - app_gw->is_available() is equal to true
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxOfferServiceProtocolIsNotDefined)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const bool is_reboot_detected{false};
    bool any_flag = false;
    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::INIT] = std::make_pair(0xc8a8000a, 0x1771);

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_offer_service(service, instance, major, minor, is_reboot_detected, ipv4_endpoints));

    // app_gw->is_available should be true
    EXPECT_TRUE(app_gw->is_available(service, instance, major, minor));

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);
}

///
/// @brief Tests that notify_availability_status will not throw any exception when handler is not set and other
/// availability handler of another service won't be invoked
///
/// Expected:
/// - notify_availability_status will not throw any exceptions
/// - availability_handler_invoked is equal to FALSE
///
TEST_F(ApplicationGatewayTest, NotifyAvailabilityStatusHandlerNotSet)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const service_id_t service_id_b{0x0064};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};
    bool any_flag{false};
    bool availability_handler_invoked{false};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Add availability handler for a separate service
    m_someip_map_handler.add_availability_handler(service_id_b,
                                                  instance_id,
                                                  major,
                                                  minor,
                                                  any_flag,
                                                  [&availability_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  minor_version_t,
                                                                                  bool,
                                                                                  bool) {
                                                      availability_handler_invoked = true;
                                                  });

    // Call notify_availability_status function and expect no exceptions will be thrown and no availability handlers
    // will be called
    EXPECT_NO_THROW(app_gw_ptr->notify_availability_status(service_id, instance_id, major, minor, true, true));
    EXPECT_FALSE(availability_handler_invoked);
}

///
/// @brief Tests that notify_availability_status will not throw any exception and the availability_handler will be
/// invoked for the msg and status will be updated based on the parameters passed
///
/// Expected:
/// - notify_availability_status will not throw any exceptions
/// - availability_handler_invoked is equal to TRUE
/// - is_available is equal to TRUE
/// - has_expired is equal to FALSE
///
TEST_F(ApplicationGatewayTest, NotifyAvailabilityStatusSuccess)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};
    bool any_flag{false};
    bool availability_handler_invoked{false};
    bool is_available{false};
    bool has_expired{true};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Add availability handler for a separate service
    m_someip_map_handler.add_availability_handler(service_id,
                                                  instance_id,
                                                  major,
                                                  minor,
                                                  any_flag,
                                                  [&availability_handler_invoked,
                                                   &is_available,
                                                   &has_expired](service_id_t,
                                                                 instance_id_t,
                                                                 major_version_t,
                                                                 minor_version_t,
                                                                 bool available,
                                                                 bool expired) {
                                                      availability_handler_invoked = true;
                                                      is_available                 = available;
                                                      has_expired                  = expired;
                                                  });

    // Call notify_availability_status function and expect no exceptions will be thrown availability handler is called
    EXPECT_NO_THROW(app_gw_ptr->notify_availability_status(service_id, instance_id, major, minor, true, false));
    EXPECT_TRUE(availability_handler_invoked);
    EXPECT_TRUE(is_available);
    EXPECT_FALSE(has_expired);
}



///
/// @brief Test notify_subscription_status() is called
///        only once after on_rx_stop_offer_service
///
/// Expected:
/// - No exception is thrown when invoking on_rx_stop_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
//  - subscribe_state_handler_invoked_count is 1
///
TEST_F(ApplicationGatewayTest, OnRxStopOfferServiceOneNotification)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    int subscribe_state_handler_invoked_count = 0;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked, &subscribe_state_handler_invoked_count](
                                                                                  service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
        subscribe_state_handler_invoked_count++;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::PENDING;
    info->rx_event_list[event]              = nullptr;
    std::shared_ptr<tx_subscribe_info> info2= std::make_shared<tx_subscribe_info>();
    info2->service_id                        = service;
    info2->instance_id                       = instance;
    info2->major                             = major;
    info2->eventgroup                        = eventgroup + 1;
    info2->state                             = e_subscriber_state::PENDING;
    info2->rx_event_list[event]              = nullptr;

    ip_endpoint_t src_endpoint         = std::make_pair("192.168.1.10", 0x8000);
    ip_endpoint_t dst_endpoint         = std::make_pair("192.168.1.20", 0x8001);
    endpoint_t mcast_endpoint          = std::make_pair(0xe0e0e0e1, 0x7000);
    ara::core::Vector<uint8_t> msg_vec = {0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01,
                                          0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    bool is_reliable                   = false;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup + 1, major, event, info2);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Add initial events info
    m_someip_map_handler
        .add_initial_event(service, instance, major, eventgroup, event, src_endpoint, dst_endpoint, msg_vec, is_reliable);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(app_gw->on_rx_subscribe_ack(service,
                                                  instance,
                                                  major,
                                                  eventgroup,
                                                  mcast_endpoint,
                                                  false));

    // Expect that no exception is thrown
    EXPECT_NO_THROW(app_gw->on_rx_subscribe_ack(service,
                                                  instance,
                                                  major,
                                                  eventgroup + 1,
                                                  mcast_endpoint,
                                                  false));

    is_availability_handler_invoked = false;
    is_subscribe_state_handler_invoked = false;
    subscribe_state_handler_invoked_count = 0;

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_stop_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // event_info->rx_event_list[event] should be nullptr (initial event is deleted)
    EXPECT_EQ(event_info->rx_event_list[event], nullptr);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);

    // Check subscribe_state_handler_invoked_count is 1 (only called after last eventgroup is removed)
    EXPECT_EQ(subscribe_state_handler_invoked_count, 1);
}

///
/// @brief Tests that notify_availability_status will not throw any exception and the availability_handler will not be
/// called when stop_handler is equal to TRUE
///
/// Expected:
/// - notify_availability_status will not throw any exceptions
/// - availability_handler_invoked is equal to TRUE
/// - is_available is equal to TRUE
/// - has_expired is equal to FALSE
///
TEST_F(ApplicationGatewayTest, NotifyAvailabilityStatusStopHandlerIsTrue)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};
    bool any_flag{false};
    bool availability_handler_invoked{false};
    bool is_available{false};
    bool has_expired{true};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");
    app_gw_ptr->stop_handler                        = true;

    // Add availability handler for a separate service
    m_someip_map_handler.add_availability_handler(service_id,
                                                  instance_id,
                                                  major,
                                                  minor,
                                                  any_flag,
                                                  [&availability_handler_invoked,
                                                   &is_available,
                                                   &has_expired](service_id_t,
                                                                 instance_id_t,
                                                                 major_version_t,
                                                                 minor_version_t,
                                                                 bool available,
                                                                 bool expired) {
                                                      availability_handler_invoked = true;
                                                      is_available                 = available;
                                                      has_expired                  = expired;
                                                  });

    // Call notify_availability_status function and expect no exceptions will be thrown and no availability handlers
    // will be called
    EXPECT_NO_THROW(app_gw_ptr->notify_availability_status(service_id, instance_id, major, minor, true, false));
    EXPECT_FALSE(availability_handler_invoked);
    EXPECT_FALSE(is_available);
    EXPECT_TRUE(has_expired);
}

///
/// @brief Test that checks on_rx_stop_offer_service() will not throw exception and service-instance is deleted from
///        rx offer and tx request route related maps.
///
/// Expected:
/// - No exception is thrown when invoking on_rx_stop_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxStopOfferServiceSuccess)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    ip_endpoint_t src_endpoint         = std::make_pair("192.168.1.10", 0x8000);
    ip_endpoint_t dst_endpoint         = std::make_pair("192.168.1.20", 0x8001);
    ara::core::Vector<uint8_t> msg_vec = {0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01,
                                          0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    bool is_reliable                   = false;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Add initial events info
    m_someip_map_handler
        .add_initial_event(service, instance, major, eventgroup, event, src_endpoint, dst_endpoint, msg_vec, is_reliable);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_stop_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // event_info->rx_event_list[event] should be nullptr (initial event is deleted)
    EXPECT_EQ(event_info->rx_event_list[event], nullptr);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks on_rx_stop_offer_service() will not throw exception and service-instance is deleted from
///        rx offer and tx request route related maps when eventgroup list is empty
///
/// Expected:
/// - No exception is thrown when invoking on_rx_stop_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info is null
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, OnRxStopOfferServiceEventGroupListEmpty)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0064};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_stop_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info is nullptr
    EXPECT_EQ(event_info, nullptr);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is not invoked
    EXPECT_FALSE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks on_rx_stop_offer_service() will not throw exception and service-instance is deleted from
///        rx offer and tx request route related maps when rx_offer_map is set empty.
///
/// Expected:
/// - No exception is thrown when invoking on_rx_stop_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxStopOfferServiceRxOfferMapIsEmpty)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_stop_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks on_rx_stop_offer_service() will not throw exception and service-instance is deleted from
///        rx offer and tx request route related maps when tx_request_route_map is set empty.
///
/// Expected:
/// - No exception is thrown when invoking on_rx_stop_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxStopOfferServiceTxRequestRouteMapIsEmpty)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_rx_stop_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks get_available_instances() of application_gateway get all service-instances when
///         service-instance is defined in rx_offer_map
///
/// Expected:
/// - instances map is not empty
/// - std::get<0>(itr->first) equals to service_id
/// - std::get<1>(itr->first) equals to instance_id
/// - std::get<2>(itr->first) equals to major
/// - std::get<3>(itr->first) equals to minor
/// - itr->second equals to true
///
TEST_F(ApplicationGatewayTest, GetAvailableInstancesServiceInstanceIsAvailable)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw         = std::make_shared<application_gateway>("sample_app");
    std::shared_ptr<available_instance_map_t> instances = std::make_shared<available_instance_map_t>();

    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000000};

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_ver, minor_ver);

    // Execute test
    app_gw->get_available_instances(instances);

    // Check if instances map is not empty
    EXPECT_FALSE(instances->empty());

    // Check if contents of instances map matched expected results
    ara::core::Map<available_instance_key_t, bool>::iterator itr;
    for (itr = instances->begin(); itr != instances->end(); itr++)
    {
        EXPECT_EQ(std::get<0>(itr->first), service_id);
        EXPECT_EQ(std::get<1>(itr->first), instance_id);
        EXPECT_EQ(std::get<2>(itr->first), major_ver);
        EXPECT_EQ(std::get<3>(itr->first), minor_ver);
        EXPECT_TRUE(itr->second);
    }
}

///
/// @brief Test that checks get_available_instances() of application_gateway not get service-instances when
///        service-instance is not defined
///
/// Expected:
/// - instances map is empty
///
TEST_F(ApplicationGatewayTest, GetAvailableInstancesServiceInstanceIsNotAvailable)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw         = std::make_shared<application_gateway>("sample_app");
    std::shared_ptr<available_instance_map_t> instances = std::make_shared<available_instance_map_t>();

    // Execute test
    app_gw->get_available_instances(instances);

    // Check if instances map is empty
    EXPECT_TRUE(instances->empty());
}

///
/// @brief Test that checks on_expiry_offer_service() will not throw exception and service-instance is deleted from
///        rx offer and tx request route related maps.
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnExpiryOfferServiceSuccess)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_expiry_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks on_expiry_offer_service() will only call
///        notify subscription changed once
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
/// - subscribe_state_handler_invoked_count is 1
///
TEST_F(ApplicationGatewayTest, OnExpiryOfferServiceOneNotification)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    int subscribe_state_handler_invoked_count = 0;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked, &subscribe_state_handler_invoked_count](
                                                                                  service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
        subscribe_state_handler_invoked_count++;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::PENDING;
    info->rx_event_list[event]              = nullptr;
    std::shared_ptr<tx_subscribe_info> info2= std::make_shared<tx_subscribe_info>();
    info2->service_id                        = service;
    info2->instance_id                       = instance;
    info2->major                             = major;
    info2->eventgroup                        = eventgroup + 1;
    info2->state                             = e_subscriber_state::PENDING;
    info2->rx_event_list[event]              = nullptr;
    endpoint_t mcast_endpoint          = std::make_pair(0xe0e0e0e1, 0x7000);

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup + 1, major, event, info2);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(app_gw->on_rx_subscribe_ack(service,
                                                  instance,
                                                  major,
                                                  eventgroup,
                                                  mcast_endpoint,
                                                  false));

    // Expect that no exception is thrown
    EXPECT_NO_THROW(app_gw->on_rx_subscribe_ack(service,
                                                  instance,
                                                  major,
                                                  eventgroup + 1,
                                                  mcast_endpoint,
                                                  false));

    is_availability_handler_invoked = false;
    is_subscribe_state_handler_invoked = false;
    subscribe_state_handler_invoked_count = 0;

    // Execute test
    EXPECT_NO_THROW(app_gw->on_expiry_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);

    // Check subscribe_state_handler_invoked_count is 1 (only called after last eventgroup is removed)
    EXPECT_EQ(subscribe_state_handler_invoked_count, 1);
}

///
/// @brief Test that checks on_expiry_offer_service() will not throw exception and service-instance is deleted from
///        rx offer and tx request route related maps when eventgroup list is empty
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info is null
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, OnExpiryOfferServiceEventGroupListEmpty)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0064};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_expiry_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info is nullptr
    EXPECT_EQ(event_info, nullptr);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is not invoked
    EXPECT_FALSE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks on_expiry_offer_service() will not throw exception and service-instance is deleted from
///        rx offer and tx request route related maps when rx_offer_map is set empty.
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnExpiryOfferServiceRxOfferMapIsEmpty)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_expiry_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks on_expiry_offer_service() will not throw exception and service-instance is deleted from
///        rx offer, tx subscribe and tx request route related maps when tx_request_route_map is set empty.
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnExpiryOfferServiceTxRequestRouteMapIsEmpty)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set service-instance values
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00};
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service;
    info->instance_id                       = instance;
    info->major                             = major;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Register availability handler
    app_gw->register_availability_handler(service, instance, major, minor, any_flag, availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service, instance, major, minor);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service, instance, major, event, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service,
                                                                               instance,
                                                                               major,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service, instance, major, minor);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service, instance, eventgroup, major, event, info);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service, instance, major, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_expiry_offer_service(service, instance, major, minor));

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service, instance, eventgroup, major);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service, instance, major, minor));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service, instance, major), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test that checks on_expiry_find_service() of application_gateway
/// throws no exceptions when service-instance is defined
///
/// Expected:
/// - availability_result is not nullptr
/// - No exception is thrown when invoking on_expiry_find_service()
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnExpiryFindServiceInstanceDefined)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");
    bool is_available                           = false;
    bool has_expired                            = false;

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00;
    bool any_flag                 = false;

    // Register availability handler
    app_gw->register_availability_handler(service_id,
                                          instance_id,
                                          major_version,
                                          minor_version,
                                          any_flag,
                                          availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service_id,
                                                                             instance_id,
                                                                             major_version,
                                                                             minor_version);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Execute test
    EXPECT_NO_THROW(
        app_gw->on_expiry_find_service(service_id, instance_id, major_version, minor_version, is_available, has_expired));

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);
}

///
/// @brief Test that checks on_expiry_find_service() of application_gateway
/// throws no exceptions when service-instance is not defined
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_find_service()
/// - availability_result is nullptr
/// - is_availability_handler_invoked is false
///
TEST_F(ApplicationGatewayTest, OnExpiryFindServiceInstanceIsNotDefined)
{
    // Initialized pointer
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");
    bool is_available                           = false;
    bool has_expired                            = false;

    // Set availability handler
    bool is_availability_handler_invoked = false;
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    service_id_t service_id           = 0x0063;
    instance_id_t instance_id         = 0x0013;
    service_id_t unknown_service_id   = 0x0064;
    instance_id_t unknown_instance_id = 0x0012;
    major_version_t major_version     = 0x01;
    minor_version_t minor_version     = 0x00;
    bool any_flag                     = false;

    // Register availability handler
    app_gw->register_availability_handler(service_id,
                                          instance_id,
                                          major_version,
                                          minor_version,
                                          any_flag,
                                          availability_handler);

    // Execute test
    EXPECT_NO_THROW(app_gw->on_expiry_find_service(unknown_service_id,
                                                   unknown_instance_id,
                                                   major_version,
                                                   minor_version,
                                                   is_available,
                                                   has_expired));

    // Get availability handler result
    auto availability_result = m_someip_map_handler.get_availability_handler(unknown_service_id,
                                                                             unknown_instance_id,
                                                                             major_version,
                                                                             minor_version);

    // Check if availability handler is nullptr
    EXPECT_EQ(availability_result.empty(), true);

    // Check if availability handler is not invoked
    EXPECT_FALSE(is_availability_handler_invoked);
}

///
/// @brief Tests that offer_service will not throw any exception when static_sd_enabled is equal to TRUE or
/// service is not configured
///
/// Expected:
/// - offer_service will not throw any exceptions
/// - m_sd_message is UNKNOWN
///
TEST_F(ApplicationGatewayTest, OfferServiceNotInConfigOrStatic)
{
    // Test Parameters
    const uint8_t service_count{2};
    const service_id_t service_ids[service_count]{0xdead, 0xcccc};
    const instance_id_t instance_ids[service_count]{0xbeef, 0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw_ptr->init());

    // Execute offer_service for a service which does not exist in the map or a service with static SD enabled
    for (uint8_t service_idx = 0; service_idx < service_count; service_idx++)
    {
        // Call offer_service function and expect no exceptions will be thrown
        EXPECT_NO_THROW(app_gw_ptr->offer_service(service_ids[service_idx], instance_ids[service_idx], major, minor));
        // Check that offer_service of sd_runtime is not invoked
        EXPECT_EQ(app_gw_ptr->m_sd_runtime->m_sd_message, sd_message::UNKNOWN);
    }

    // Clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that offer_service will not throw any exception when static_sd_enabled is equal to FALSE and
/// service is configured
///
/// Expected:
/// - offer_service will not throw any exceptions
/// - Service was added to tx_offer map
/// - m_sd_message is OFFER_SERVICE
///
TEST_F(ApplicationGatewayTest, OfferServiceSuccess)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw_ptr->init());

    // Call offer_service function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->offer_service(service_id, instance_id, major, minor));
    // Check that service was added to tx_offer_map
    tx_offer_key_t offer_key{service_id, instance_id, major};
    EXPECT_EQ(m_someip_map_handler.m_tx_offer_map.count(offer_key), (std::size_t)(1));
    // Check that offer_service of sd_runtime is invoked
    EXPECT_EQ(app_gw_ptr->m_sd_runtime->m_sd_message, sd_message::OFFER_SERVICE);

    // Clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that stop_offer_service will not throw any exception when static_sd_enabled is equal to TRUE or
/// service is not configured
///
/// Expected:
/// - stop_offer_service will not throw any exceptions
/// - m_sd_message is UNKNOWN
///
TEST_F(ApplicationGatewayTest, StopOfferServiceNotInConfigOrStatic)
{
    // Test Parameters
    const uint8_t service_count{2};
    const service_id_t service_ids[service_count]{0xdead, 0xcccc};
    const instance_id_t instance_ids[service_count]{0xbeef, 0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw_ptr->init());

    // Execute offer_service for a service which does not exist in the map or a service with static SD enabled
    for (uint8_t service_idx = 0; service_idx < service_count; service_idx++)
    {
        // Call offer_service function and expect no exceptions will be thrown
        EXPECT_NO_THROW(
            app_gw_ptr->stop_offer_service(service_ids[service_idx], instance_ids[service_idx], major, minor));
        // Check that no messages were enqueued to m_tx_queue
        // Check that stop_offer_service of sd_runtime is not invoked
        EXPECT_EQ(app_gw_ptr->m_sd_runtime->m_sd_message, sd_message::UNKNOWN);
    }

    // Clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that stop_offer_service will not throw any exception when static_sd_enabled is equal to FALSE and
/// service is configured but is not available
///
/// Expected:
/// - stop_offer_service will not throw any exceptions
/// - m_sd_message is UNKNOWN
///
TEST_F(ApplicationGatewayTest, StopOfferServiceNotAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw_ptr->init());

    // Add service to tx_offer_map and set availability to false
    tx_offer_key_t offer_key{service_id, instance_id, major};
    tx_offer_value_t offer_value{{minor, false}};
    m_someip_map_handler.m_tx_offer_map[offer_key] = offer_value;

    // Call offer_service function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->stop_offer_service(service_id, instance_id, major, minor));
    // Check that stop_offer_service of sd_runtime is not invoked
    EXPECT_EQ(app_gw_ptr->m_sd_runtime->m_sd_message, sd_message::UNKNOWN);

    // Clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that stop_offer_service will not throw any exception when static_sd_enabled is equal to FALSE and service
/// is configured. It will also check that the service availability has been set to FALSE if the server is not yet closed
///
/// Expected:
/// - stop_offer_service will not throw any exceptions
/// - tx_offer_key is not detected in m_tx_offer_map
/// - service instance's availability in m_instance map of someip_handler is equal to FALSE
///
TEST_F(ApplicationGatewayTest, StopOfferServiceServerNotClosed)
{
    // Test Parameters
    const service_id_t service_id{0x0064};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw_ptr->init());

    // Add service to tx_offer_map with availability set to true
    tx_offer_key_t tx_offer_key{service_id, instance_id, major};
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);
    EXPECT_EQ(m_someip_map_handler.m_tx_offer_map.count(tx_offer_key), (std::size_t)(1));
    // Add service to someip_handler m_instance map
    ip_endpoint_t src_address{"192.168.1.11", 6000};
    so_addr_info protocol_key{true, src_address.second, src_address.first, e_socket_type::UNKNOWN};
    service_instance_t instance_key{service_id, instance_id, major};
    app_gw_ptr->m_someip_handler->m_instance[protocol_key][instance_key] = true;

    // Call offer_service function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->stop_offer_service(service_id, instance_id, major, minor));
    // Expect that service instance has been deleted from tx offer map
    EXPECT_EQ(m_someip_map_handler.m_tx_offer_map.count(tx_offer_key), (std::size_t)(0));
    // Check that service availability of instance is equal to false
    EXPECT_FALSE(app_gw_ptr->m_someip_handler->m_instance[protocol_key][instance_key]);
    // Check that stop_offer_service of sd_runtime is invoked
    EXPECT_EQ(app_gw_ptr->m_sd_runtime->m_sd_message, sd_message::STOP_OFFER_SERVICE);

    // Clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that stop_offer_service will not throw any exception when static_sd_enabled is equal to FALSE and
/// service is configured. It will also check that the service has been deleted from someip_handler's map if the server
/// is already closed
///
/// Expected:
/// - stop_offer_service will not throw any exceptions
/// - tx_offer_key is not detected in m_tx_offer_map
/// - service instance's count in m_instance map of someip_handler is equal to 0
///
TEST_F(ApplicationGatewayTest, StopOfferServiceServerClosed)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw_ptr->init());

    // Add service to tx_offer_map with availability set to true
    tx_offer_key_t tx_offer_key{service_id, instance_id, major};
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);
    EXPECT_EQ(m_someip_map_handler.m_tx_offer_map.count(tx_offer_key), (std::size_t)(1));
    // Add service to someip_handler m_instance map
    ip_endpoint_t src_address{"192.168.1.10", 6001};
    so_addr_info protocol_key{true, src_address.second, src_address.first, e_socket_type::UNKNOWN};
    service_instance_t instance_key{service_id, instance_id, major};
    app_gw_ptr->m_someip_handler->m_instance[protocol_key][instance_key] = true;

    // Call offer_service function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->stop_offer_service(service_id, instance_id, major, minor));
    // Expect that service instance has been deleted from tx offer map
    EXPECT_EQ(m_someip_map_handler.m_tx_offer_map.count(tx_offer_key), (std::size_t)(0));
    // Check that protocol_key no longer exist in someip_handler's m_instance
    EXPECT_EQ(app_gw_ptr->m_someip_handler->m_instance.count(protocol_key), (std::size_t)(0));
    // Check that stop_offer_service of sd_runtime is invoked
    EXPECT_EQ(app_gw_ptr->m_sd_runtime->m_sd_message, sd_message::STOP_OFFER_SERVICE);

    // Clean-up
    app_gw_ptr.reset();
}

///
/// @brief Test that checks on_expiry_find_service() of application_gateway
/// is called when availability status is E_FIND_TTL_EXPIRED

/// Expected:
/// - availability_result is not nullptr
/// - No exception is thrown when invoking on_expiry_find_service()
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnExpiryFindServiceInvoked)
{
    bool is_availability_handler_invoked{false};
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00;
    bool any_flag                 = false;

    // Set availability handler
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register availability handler
    app_gw->register_availability_handler(service_id,
                                          instance_id,
                                          major_version,
                                          minor_version,
                                          any_flag,
                                          availability_handler);

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    auto availability_result = m_someip_map_handler.get_availability_handler(service_id,
                                                                             instance_id,
                                                                             major_version,
                                                                             minor_version);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_availability_handler_stub());

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);
}

///
/// @brief Test that checks on_expiry_offer_service() of application_gateway is called when availability status is
/// E_OFFER_TTL_EXPIRED
///
/// Expected:
/// - availability_result is not nullptr
/// - No exception is thrown when invoking on_expiry_offer_service()
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnExpiryOfferServiceInvoked)
{
    bool is_availability_handler_invoked{false};
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00;
    bool any_flag                 = false;

    // Set availability handler
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Register availability handler
    app_gw->register_availability_handler(service_id,
                                          instance_id,
                                          major_version,
                                          minor_version,
                                          any_flag,
                                          availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service_id,
                                                                             instance_id,
                                                                             major_version,
                                                                             minor_version);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_offer_ttl_expired_availability_handler_stub());

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);
}

///
/// @brief Test that checks on_rx_offer_service() of application_gateway is called when availability status is E_UPDATED
/// and is_available is TRUE
///
/// Expected:
/// - availability_result is not nullptr
/// - No exception is thrown when invoking on_rx_offer_service()
/// - app_gw->is_available() equals to true
/// - is_availability_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxOfferServiceInvoked)
{
    bool is_availability_handler_invoked{false};
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00;
    bool any_flag                 = false;

    // Set availability handler
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Register availability handler
    app_gw->register_availability_handler(service_id,
                                          instance_id,
                                          major_version,
                                          minor_version,
                                          any_flag,
                                          availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service_id,
                                                                             instance_id,
                                                                             major_version,
                                                                             minor_version);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_offer_service_availability_handler_stub());

    // app_gw->is_available should be true
    EXPECT_TRUE(app_gw->is_available(service_id, instance_id, major_version, minor_version));

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);
}

///
/// @brief Test that checks on_rx_stop_offer_service() of application_gateway is called when availability status is
/// E_UPDATED and is_available is FALSE
///
/// Expected:
/// - availability_result is not nullptr
/// - subscribe_result is not nullptr
/// - No exception is thrown when invoking on_rx_stop_offer_service()
/// - app_gw->is_available() is equal to false
/// - event_info->state is equal to e_subscriber_state::UNSUBSCRIBED
/// - m_someip_map_handler.get_tx_request_route is nullptr
/// - is_availability_handler_invoked is true
/// - is_subscribe_state_handler_invoked is true
///
TEST_F(ApplicationGatewayTest, OnRxStopOfferServiceInvoked)
{
    bool is_availability_handler_invoked{false};
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00;
    const eventgroup_id_t eventgroup{0x01};
    bool any_flag = false;

    // Set availability handler
    availability_handler_t availability_handler =
        [&is_availability_handler_invoked](service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool) {
            is_availability_handler_invoked = true;
        };

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Set tx_request_route_ptr_t and tx_subscribe_info
    const event_id_t event{0x8001};
    tx_request_route_ptr_t route_info       = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_version;
    info->eventgroup                        = eventgroup;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Register availability handler
    app_gw->register_availability_handler(service_id,
                                          instance_id,
                                          major_version,
                                          minor_version,
                                          any_flag,
                                          availability_handler);
    auto availability_result = m_someip_map_handler.get_availability_handler(service_id,
                                                                             instance_id,
                                                                             major_version,
                                                                             minor_version);

    // Check availability handler result
    EXPECT_NE(availability_result.empty(), true);

    // Register subscription state handler
    app_gw->register_subscriptionstate_handler(service_id,
                                               instance_id,
                                               major_version,
                                               event,
                                               subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                               instance_id,
                                                                               major_version,
                                                                               event);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_version, minor_version);

    // Add test parameters to m_tx_subscribe_someip_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup, major_version, event, info);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info);

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_stop_offer_service_availability_handler_stub());

    // Get subscription state
    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup, major_version);

    // app_gw->is_available should be false
    EXPECT_FALSE(app_gw->is_available(service_id, instance_id, major_version, minor_version));

    // event_info->state should be UNSUBSCRIBED
    EXPECT_EQ(event_info->state, e_subscriber_state::UNSUBSCRIBED);

    // m_someip_map_handler.get_tx_request_route is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version), nullptr);

    // Check if availability handler is invoked
    EXPECT_TRUE(is_availability_handler_invoked);

    // Check if subscribe state handler is invoked
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
