#include "message_impl.h"

#include "gtest/gtest.h"

#define private public
#include "someip_map_handler.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
extern someip_map_handler m_someip_map_handler;

namespace testing
{
class SomeIpMapHandlerTestInitEvent : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
        m_someip_map_handler.clear_all_someip_maps();
    }
};

///
/// @brief Tests add, del, is_existing functions for initial event
///
/// Expected:
/// - No intial event is existing before calling add_initial_event
/// - Intial event is existing after calling add_initial_event
///
TEST_F(SomeIpMapHandlerTestInitEvent, AddInitEvent)
{
    // Test Parameters
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ara::core::Vector<uint8_t> msg{0x01, 0x02, 0x03};
    const bool is_reliable{false};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = nullptr;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());

    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Check if event is in map
    EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.find(event),
              m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.end());

    m_someip_map_handler
        .add_initial_event(service, instance, major, eventgroup, event, src_endpoint, dst_endpoint, msg, is_reliable);

    EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list[event], nullptr);
}

///
/// @brief Tests add_initial_event when event / eventgroup is not existing in map
///
/// Expected:
/// - Value (msg) added is retrieved after first call of add_initial_event
/// - New value (msg2) added is retrieved after second call of add_initial_event
///
TEST_F(SomeIpMapHandlerTestInitEvent, AddToOverwriteExistingInitialEvent)
{
    // Test Parameters
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ara::core::Vector<uint8_t> msg{0x01, 0x02, 0x03};
    const ara::core::Vector<uint8_t> msg2{0x04, 0x05, 0x06};
    const bool is_reliable{false};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = nullptr;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Check if event is in map
    EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.find(event),
              m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.end());

    m_someip_map_handler
        .add_initial_event(service, instance, major, eventgroup, event, src_endpoint, dst_endpoint, msg, is_reliable);

    // Check if message is saved
    EXPECT_EQ(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list[event]->msg, msg);

    // Add new initial event for the same event id (initial event will be overwritten with new values)
    m_someip_map_handler
        .add_initial_event(service, instance, major, eventgroup, event, src_endpoint, dst_endpoint, msg2, is_reliable);
    // Check if message is overwritten
    EXPECT_EQ(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list[event]->msg, msg2);
}

///
/// @brief Tests get_event_info to retrieve state of the specified event
///
/// Expected:
/// - e_subscriber_state::SUBSCRIBED value is retrieved based on the event/eventgroup info specified
///
TEST_F(SomeIpMapHandlerTestInitEvent, GetEventInfoRetrieveState)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    const ip_endpoint_t multicast_endpoints("224.244.224.245", 6000);
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::SUBSCRIBED;
    eventgroup_info->endpoints.multicast               = multicast_endpoints;

    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    // Confirm that nullptr is not returned by get_tx_subscribe
    EXPECT_NE(nullptr, actual_eventgroup_info);

    // Perform Test
    std::shared_ptr<tx_subscribe_info> event_info = m_someip_map_handler.get_event_info(service_id,
                                                                                        instance_id,
                                                                                        major_version,
                                                                                        multicast_endpoints,
                                                                                        event);
    // Confirm event is subscribed when all conditions are met
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
}

///
/// @brief Tests get_event_info when:
///         1. Specified endpoint is existing in map
///         2. Specified endpoint is not existing in map
///         3. Specified event is not existing in map
///         4. Specified service is not existing in map
///         3. Specified instance is not existing in map
///
/// Expected:
/// - Event info is retrieved when the endpoint is same with one of the endpoints of eventgroup
/// - Nullptr is returned when no matching endpoint found in the eventgroup endpoints
/// - Nullptr is returned when no matching event id found in the eventgroup event list
/// - Nullptr is returned when no matching service id found in the eventgroups
/// - Nullptr is returned when no matching instance id found in the eventgroups
///
TEST_F(SomeIpMapHandlerTestInitEvent, GetEventInfoForInitialEvent)
{
    // Test Parameters
    const service_id_t service{0x63};
    const service_id_t unknown_service{0x64};
    const instance_id_t instance{0x13};
    const instance_id_t unknown_instance{0x14};
    const eventgroup_id_t eventgroup{0x0001}, eventgroup2{0x0002};
    const major_version_t major{0x01};
    const event_id_t event{0x01};
    const event_id_t unknown_event{0x02};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t unknown_endpoint{"192.168.1.10", 8000};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    tx_subscribe_map_key_s key2;
    key2.service    = service;
    key2.instance   = instance;
    key2.major      = major;
    key2.eventgroup = eventgroup2;

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = nullptr;
    value->endpoints.tcp                     = dst_endpoint;
    value->state                             = e_subscriber_state::PENDING;

    std::shared_ptr<tx_subscribe_info> value2 = std::make_shared<tx_subscribe_info>();
    value2->rx_event_list[event]              = nullptr;
    value2->endpoints.tcp                     = dst_endpoint;
    value2->state                             = e_subscriber_state::UNSUBSCRIBED;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;
    m_someip_map_handler.m_tx_subscribe_someip_map[key2] = value2;

    {
        // Test get_event_info when specified endpoint is same with one of the endpoints from map
        auto event_info{m_someip_map_handler.get_event_info(service, instance, major, dst_endpoint, event)};
        EXPECT_NE(event_info, nullptr);
    }

    {
        // Test get_event_info when specified endpoint is not same with the endpoints from map
        auto event_info{m_someip_map_handler.get_event_info(service, instance, major, unknown_endpoint, event)};
        EXPECT_EQ(event_info, nullptr);
    }

    {
        // Test get_event_info when specified event id is not found in event list
        auto event_info{m_someip_map_handler.get_event_info(service, instance, major, dst_endpoint, unknown_event)};
        EXPECT_EQ(event_info, nullptr);
    }

    {
        // Test get_event_info when specified service id is not found in event list
        auto event_info{
            m_someip_map_handler.get_event_info(unknown_service, instance, major, dst_endpoint, unknown_event)};
        EXPECT_EQ(event_info, nullptr);
    }

    {
        // Test get_event_info when specified instance id is not found in event list
        auto event_info{
            m_someip_map_handler.get_event_info(service, unknown_instance, major, dst_endpoint, unknown_event)};
        EXPECT_EQ(event_info, nullptr);
    }
}

///
/// @brief Tests different ways/functions for deletion of eventgroup
/// when initial event is existing
///
/// Expected:
/// - No exception will be thrown by del_tx_subscribe
/// - No exception will be thrown by clear_tx_subscribe_map
/// - No exception will be thrown by clear_all_someip_maps
/// - Inti after calling add_initial_event
///
TEST_F(SomeIpMapHandlerTestInitEvent, DelInitEventInstance)
{
    // Test Parameters
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ara::core::Vector<uint8_t> msg{0x01, 0x02, 0x03};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    {
        // Test deleting instance using del_tx_subscribe
        std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
        value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();

        // Check if map is empty
        EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());

        m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

        EXPECT_NO_THROW(m_someip_map_handler.del_tx_subscribe(service, instance, eventgroup, major));

        EXPECT_EQ(m_someip_map_handler.m_tx_subscribe_someip_map.find(key),
                  m_someip_map_handler.m_tx_subscribe_someip_map.end());
    }

    {
        // Test deleting instance using clear_tx_subscribe_map
        std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
        value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();

        // Check if map is empty
        EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());

        m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

        EXPECT_NO_THROW(m_someip_map_handler.clear_tx_subscribe_map());

        EXPECT_EQ(m_someip_map_handler.m_tx_subscribe_someip_map.find(key),
                  m_someip_map_handler.m_tx_subscribe_someip_map.end());
    }

    {
        // Test deleting instance using clear_all_someip_maps
        std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
        value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();

        // Check if map is empty
        EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());

        m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

        EXPECT_NO_THROW(m_someip_map_handler.clear_all_someip_maps());

        EXPECT_EQ(m_someip_map_handler.m_tx_subscribe_someip_map.find(key),
                  m_someip_map_handler.m_tx_subscribe_someip_map.end());
    }
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara