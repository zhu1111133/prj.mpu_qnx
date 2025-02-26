#include "gtest/gtest.h"

#define private public
#include "rx_subscribe.h"
#include "timer_thread_pool.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
timer_thread_pool m_tmr_thr_pool;

namespace testing
{

class RxSubscribeGetterSetterTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }
    virtual void TearDown() override
    {
    }
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const eventgroup_id_t eventgroup_id{0x0003};
    const major_version_t major_ver{0x02};
    std::shared_ptr<rx_subscribe> rx_subscribe_ptr = std::make_shared<rx_subscribe>(0, 0, 0, 0);
};

///
/// @brief Tests that set_service_id correctly sets parameter value to its member variable
///
/// Expected:
/// - rx_subscribe_ptr->get_service_id is equal to service_id
///
TEST_F(RxSubscribeGetterSetterTest, SetGetServiceId)
{
    EXPECT_EQ(0, rx_subscribe_ptr->get_service_id());

    rx_subscribe_ptr->set_service_id(service_id);

    EXPECT_EQ(service_id, rx_subscribe_ptr->get_service_id());
}

///
/// @brief Tests that set_instance_id correctly sets parameter value to its member variable
///
/// Expected:
/// - rx_subscribe_ptr->get_instance_id is equal to instance_id
///
TEST_F(RxSubscribeGetterSetterTest, SetGetInstanceId)
{
    EXPECT_EQ(0, rx_subscribe_ptr->get_instance_id());

    rx_subscribe_ptr->set_instance_id(instance_id);

    EXPECT_EQ(instance_id, rx_subscribe_ptr->get_instance_id());
}

///
/// @brief Tests that set_eventgroup_id correctly sets parameter value to its member variable
///
/// Expected:
/// - rx_subscribe_ptr->get_eventgroup_id is equal to eventgroup_id
///
TEST_F(RxSubscribeGetterSetterTest, SetGetEventgroupId)
{
    EXPECT_EQ(0, rx_subscribe_ptr->get_eventgroup_id());

    rx_subscribe_ptr->set_eventgroup_id(eventgroup_id);

    EXPECT_EQ(eventgroup_id, rx_subscribe_ptr->get_eventgroup_id());
}

///
/// @brief Tests that set_major_ver correctly sets parameter value to its member variable
///
/// Expected:
/// - rx_subscribe_ptr->get_major_ver is equal to major_ver
///
TEST_F(RxSubscribeGetterSetterTest, SetGetMajorVer)
{
    EXPECT_EQ(0, rx_subscribe_ptr->get_major_ver());

    rx_subscribe_ptr->set_major_ver(major_ver);

    EXPECT_EQ(major_ver, rx_subscribe_ptr->get_major_ver());
}

///
/// @brief Tests that callback set using set_rx_subscribe_callback is invoked with expected parameter values when
/// m_rx_subscribe_cbk is called
///
/// Expected:
/// - m_rx_subscribe_cbk is nullptr before set_rx_subscribe_callback is called
/// - rx_subscribe_ptr->m_rx_subscribe_cbk does not throw exception
/// - cbk_service_id is equal to service_id
/// - cbk_instance_id is equal to instance_id
/// - cbk_major_ver is equal to major_ver
/// - cbk_eventgroup_id is equal to eventgroup_id
/// - cbk_event_endpoint is equal to event_endpoint
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(RxSubscribeGetterSetterTest, SetRxSubscribeCallback)
{
    event_endpoint_s event_endpoint;
    event_endpoint.multicast.first  = "255.255.255.254";
    event_endpoint.multicast.second = 4150;
    event_endpoint.tcp.first        = "192.168.1.10";
    event_endpoint.tcp.second       = 7024;

    service_id_t cbk_service_id{0};
    instance_id_t cbk_instance_id{0};
    major_version_t cbk_major_ver{0};
    eventgroup_id_t cbk_eventgroup_id{0};
    event_endpoint_s cbk_event_endpoint;
    bool is_cbk_invoked{false};
    rx_subscribe_cbk_t rx_subscribe_cbk = [&cbk_service_id,
                                           &cbk_instance_id,
                                           &cbk_major_ver,
                                           &cbk_eventgroup_id,
                                           &cbk_event_endpoint,
                                           &is_cbk_invoked](service_id_t service_id,
                                                            instance_id_t instance_id,
                                                            major_version_t major_ver,
                                                            eventgroup_id_t eventgroup_id,
                                                            const event_endpoint_s& event_endpoint) {
        cbk_service_id     = service_id;
        cbk_instance_id    = instance_id;
        cbk_major_ver      = major_ver;
        cbk_eventgroup_id  = eventgroup_id;
        cbk_event_endpoint = event_endpoint;
        is_cbk_invoked     = true;
    };

    EXPECT_EQ(nullptr, rx_subscribe_ptr->m_rx_subscribe_cbk);

    rx_subscribe_ptr->set_rx_subscribe_callback(rx_subscribe_cbk);

    EXPECT_NO_THROW(
        rx_subscribe_ptr->m_rx_subscribe_cbk(service_id, instance_id, major_ver, eventgroup_id, event_endpoint));
    EXPECT_EQ(service_id, cbk_service_id);
    EXPECT_EQ(instance_id, cbk_instance_id);
    EXPECT_EQ(major_ver, cbk_major_ver);
    EXPECT_EQ(eventgroup_id, cbk_eventgroup_id);
    EXPECT_EQ(event_endpoint, cbk_event_endpoint);
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that the member variables initialized in the initializer list of rx_subscribe default constructor is
/// correct
///
/// Expected:
/// - default_rx_subscribe_ptr->get_service_id is equal to 0
/// - default_rx_subscribe_ptr->get_instance_id is equal to 0
/// - default_rx_subscribe_ptr->get_major_ver is equal to 0
/// - default_rx_subscribe_ptr->get_eventgroup_id is equal to 0
///
TEST_F(RxSubscribeGetterSetterTest, GetDefaultConstructorInitValues)
{
    std::shared_ptr<rx_subscribe> default_rx_subscribe_ptr = std::make_shared<rx_subscribe>();

    EXPECT_EQ(0, default_rx_subscribe_ptr->get_service_id());
    EXPECT_EQ(0, default_rx_subscribe_ptr->get_instance_id());
    EXPECT_EQ(0, default_rx_subscribe_ptr->get_major_ver());
    EXPECT_EQ(0, default_rx_subscribe_ptr->get_eventgroup_id());
}

class RxSubscribeClientListTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        rx_subscribe_ptr                              = std::make_shared<rx_subscribe>();
        udp_subscriber                                = std::make_shared<remote_subscriber_s>();
        udp_subscriber->counter                       = 0;
        udp_subscriber->state                         = e_subscriber_state::SUBSCRIBED;
        udp_subscriber->server_ttl                    = 180000;
        udp_subscriber->event_endpoint.udp.first      = "192.168.1.10";
        udp_subscriber->event_endpoint.udp.second     = 7024;
        udp_subscriber->src_endpoint                  = std::make_pair("127.0.0.0", 8080);
        udp_subscriber->dst_endpoint                  = std::make_pair("192.168.0.1", 8081);
        udp_subscriber->server_app_name               = "udp_subscriber";
        tcp_subscriber                                = std::make_shared<remote_subscriber_s>();
        tcp_subscriber->counter                       = 0;
        tcp_subscriber->state                         = e_subscriber_state::SUBSCRIBED;
        tcp_subscriber->server_ttl                    = 180000;
        tcp_subscriber->event_endpoint.tcp.first      = "192.168.1.20";
        tcp_subscriber->event_endpoint.tcp.second     = 7025;
        tcp_subscriber->src_endpoint                  = std::make_pair("127.0.0.1", 8080);
        tcp_subscriber->dst_endpoint                  = std::make_pair("192.168.0.1", 8081);
        tcp_subscriber->server_app_name               = "tcp_subscriber";
        udp_tcp_subscriber                            = std::make_shared<remote_subscriber_s>();
        udp_tcp_subscriber->counter                   = 0;
        udp_tcp_subscriber->state                     = e_subscriber_state::SUBSCRIBED;
        udp_tcp_subscriber->server_ttl                = 180000;
        udp_tcp_subscriber->event_endpoint.udp.first  = "192.168.1.11";
        udp_tcp_subscriber->event_endpoint.udp.second = 7026;
        udp_tcp_subscriber->event_endpoint.tcp.first  = "192.168.1.21";
        udp_tcp_subscriber->event_endpoint.tcp.second = 7027;
        udp_tcp_subscriber->src_endpoint              = std::make_pair("127.0.0.2", 8080);
        udp_tcp_subscriber->dst_endpoint              = std::make_pair("192.168.0.1", 8081);
        udp_tcp_subscriber->server_app_name           = "udp_tcp_subscriber";
    }
    virtual void TearDown() override
    {
    }
    std::shared_ptr<rx_subscribe> rx_subscribe_ptr;
    std::shared_ptr<remote_subscriber_s> udp_subscriber, tcp_subscriber, udp_tcp_subscriber;
};

///
/// @brief Tests that get_clients_list returns remote subscriber infromation from m_clients_list
///
/// Expected:
/// - udp_subscriber is in index 0 of returned client list
/// - tcp_subscriber is in index 1 of returned client list
///
TEST_F(RxSubscribeClientListTest, GetClientsList)
{
    // Emplace subscriber information into m_clients_list
    rx_subscribe_ptr->m_clients_list.emplace_back(udp_subscriber);
    rx_subscribe_ptr->m_clients_list.emplace_back(tcp_subscriber);

    // Expect get_clients_list returns remote subscriber information from m_clients_list
    remote_subscribers_list_t client_list = rx_subscribe_ptr->get_clients_list();
    EXPECT_EQ(udp_subscriber, client_list[0]);
    EXPECT_EQ(tcp_subscriber, client_list[1]);
}

///
/// @brief Tests that add_client_to_list adds remote subscriber information to m_clients_list. When find_client_in_list
/// is called for added client with:
/// 1. udp endpoint
/// 2. tcp endpoint
/// 3. or mixed (udp/tcp)
/// it should be able to return the shared_ptr of that subscriber.
///
/// Expected:
/// - is_udp_client_added is equal to TRUE
/// - find_client_in_list for udp subscriber returns remote subscriber information correctly
/// - is_tcp_client_added is equal to TRUE
/// - find_client_in_list for tcp subscriber returns remote subscriber information correctly
/// - is_udp_tcp_client_added is equal to TRUE
/// - find_client_in_list for udp/tcp subscriber returns remote subscriber information correctly
///
TEST_F(RxSubscribeClientListTest, AddClientToListUdpAndTcpEndpoints)
{
    event_endpoint_s udp_event_endpoint, tcp_event_endpoint, udp_tcp_event_endpoint;
    // 1.) Expect that udp subscriber was successfully added to m_clients_list
    bool is_udp_client_added      = rx_subscribe_ptr->add_client_to_list(udp_subscriber);
    udp_event_endpoint.udp.first  = udp_subscriber->event_endpoint.udp.first;
    udp_event_endpoint.udp.second = udp_subscriber->event_endpoint.udp.second;

    EXPECT_TRUE(is_udp_client_added);
    std::shared_ptr<remote_subscriber_s> find_udp_client_ptr = rx_subscribe_ptr->find_client_in_list(udp_event_endpoint);
    EXPECT_EQ(udp_subscriber, find_udp_client_ptr);

    // 2.) Expect that tcp subscriber was successfully added to m_clients_list
    bool is_tcp_client_added      = rx_subscribe_ptr->add_client_to_list(tcp_subscriber);
    tcp_event_endpoint.tcp.first  = tcp_subscriber->event_endpoint.tcp.first;
    tcp_event_endpoint.tcp.second = tcp_subscriber->event_endpoint.tcp.second;

    EXPECT_TRUE(is_tcp_client_added);
    std::shared_ptr<remote_subscriber_s> find_tcp_client_ptr = rx_subscribe_ptr->find_client_in_list(tcp_event_endpoint);
    EXPECT_EQ(tcp_subscriber, find_tcp_client_ptr);

    // 3.) Expect that udp/tcp subscriber was successfully added to m_clients_list
    bool is_udp_tcp_client_added      = rx_subscribe_ptr->add_client_to_list(udp_tcp_subscriber);
    udp_tcp_event_endpoint.udp.first  = udp_tcp_subscriber->event_endpoint.udp.first;
    udp_tcp_event_endpoint.udp.second = udp_tcp_subscriber->event_endpoint.udp.second;
    udp_tcp_event_endpoint.tcp.first  = udp_tcp_subscriber->event_endpoint.tcp.first;
    udp_tcp_event_endpoint.tcp.second = udp_tcp_subscriber->event_endpoint.tcp.second;

    EXPECT_TRUE(is_udp_tcp_client_added);
    std::shared_ptr<remote_subscriber_s> find_udp_tcp_client_ptr = rx_subscribe_ptr->find_client_in_list(
        udp_tcp_event_endpoint);
    EXPECT_EQ(udp_tcp_subscriber, find_udp_tcp_client_ptr);
}

///
/// @brief Tests that add_client_to_list does not add remote subscriber information to m_clients_list if the remote
/// subscriber information already exists in the map
///
/// Expected:
/// - is_duplicate_client_added is equal to FALSE
/// - get_client_count is equal to 1
///
TEST_F(RxSubscribeClientListTest, AddClientToListDuplicateEndpoint)
{
    rx_subscribe_ptr->m_clients_list.emplace_back(udp_subscriber);
    const size_t expected_client_count{1};

    // Expect that duplicate of remote subscriber info was not added to m_clients_list
    bool is_duplicate_client_added = rx_subscribe_ptr->add_client_to_list(udp_subscriber);

    EXPECT_FALSE(is_duplicate_client_added);
    EXPECT_EQ(expected_client_count, rx_subscribe_ptr->get_client_count());
}

///
/// @brief Tests that find_client_in_list returns nullptr when the event endpoint does not match any remote subscriber
/// information from m_clients_list
///
/// Expected:
/// - return value of find_client_in_list is equal to nullptr
///
TEST_F(RxSubscribeClientListTest, FindClientInListEndpointDoesNotExist)
{
    rx_subscribe_ptr->m_clients_list.emplace_back(udp_tcp_subscriber);

    event_endpoint_s udp_event_endpoint;
    udp_event_endpoint.udp.first  = udp_subscriber->event_endpoint.udp.first;
    udp_event_endpoint.udp.second = udp_subscriber->event_endpoint.udp.second;

    std::shared_ptr<remote_subscriber_s> find_client_ptr = rx_subscribe_ptr->find_client_in_list(udp_event_endpoint);
    EXPECT_EQ(nullptr, find_client_ptr);
}

///
/// @brief Tests that del_client_from_list removes remote subscriber information from m_clients_list which matches the
/// event endpoint passed as parameter
///
/// Expected:
/// - is_client_removed is equal to TRUE
/// - find_client_in_list returns nullptr for udp event endpoint
/// - udp_tcp_subscriber is not deleted from the client list
///
TEST_F(RxSubscribeClientListTest, DelClientFromListClientExists)
{
    rx_subscribe_ptr->m_clients_list.emplace_back(udp_subscriber);
    rx_subscribe_ptr->m_clients_list.emplace_back(udp_tcp_subscriber);

    event_endpoint_s udp_event_endpoint;
    udp_event_endpoint.udp.first  = udp_subscriber->event_endpoint.udp.first;
    udp_event_endpoint.udp.second = udp_subscriber->event_endpoint.udp.second;

    // Expect that udp subscriber was successfully deleted from the map and no longer exists in m_clients_list
    bool is_client_removed   = rx_subscribe_ptr->del_client_from_list(udp_event_endpoint);
    auto find_udp_client_ptr = rx_subscribe_ptr->find_client_in_list(udp_event_endpoint);
    EXPECT_TRUE(is_client_removed);
    EXPECT_EQ(nullptr, find_udp_client_ptr);

    // Expect that udp/tcp subscriber was not affected by the deletion of udp subscriber
    event_endpoint_s udp_tcp_event_endpoint;
    udp_tcp_event_endpoint.udp.first  = udp_tcp_subscriber->event_endpoint.udp.first;
    udp_tcp_event_endpoint.udp.second = udp_tcp_subscriber->event_endpoint.udp.second;
    udp_tcp_event_endpoint.tcp.first  = udp_tcp_subscriber->event_endpoint.tcp.first;
    udp_tcp_event_endpoint.tcp.second = udp_tcp_subscriber->event_endpoint.tcp.second;
    auto find_udp_tcp_client_ptr      = rx_subscribe_ptr->find_client_in_list(udp_tcp_event_endpoint);
    EXPECT_EQ(udp_tcp_subscriber, find_udp_tcp_client_ptr);
}

///
/// @brief Tests that del_client_from_list does not remove any subscriber information from the list if the event
/// endpoint passed as parameter does not match any subscriber information
///
/// Expected:
/// - is_client_removed is equal to FALSE
/// - udp_subscriber is not deleted from the client list
///
TEST_F(RxSubscribeClientListTest, DelClientFromListClientDoesNotExist)
{
    rx_subscribe_ptr->m_clients_list.emplace_back(udp_subscriber);

    event_endpoint_s udp_event_endpoint, tcp_event_endpoint;
    udp_event_endpoint.udp.first  = udp_subscriber->event_endpoint.udp.first;
    udp_event_endpoint.udp.second = udp_subscriber->event_endpoint.udp.second;
    tcp_event_endpoint.tcp.first  = tcp_subscriber->event_endpoint.tcp.first;
    tcp_event_endpoint.tcp.second = tcp_subscriber->event_endpoint.tcp.second;

    bool is_client_removed = rx_subscribe_ptr->del_client_from_list(tcp_event_endpoint);

    // Expect that udp subscriber was not deleted from the map
    auto find_client_ptr = rx_subscribe_ptr->find_client_in_list(udp_event_endpoint);
    EXPECT_FALSE(is_client_removed);
    EXPECT_EQ(udp_subscriber, find_client_ptr);
}

class RxSubscribeTtlTimerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        rx_subscribe_ptr = std::make_shared<rx_subscribe>();
        m_tmr_thr_pool.set_max_size(3);
        is_timer_released = false;
        m_tmr_thr_pool.set_release_timer_thread_handler_stub([&]() { is_timer_released = true; });
        event_endpoint.udp.first  = "192.168.1.10";
        event_endpoint.udp.second = 7024;
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }

        while (!m_tmr_thr_pool.is_empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }

        m_tmr_thr_pool.reset_pool_size();
        m_tmr_thr_pool.set_release_timer_thread_handler_stub(nullptr);
    }
    std::shared_ptr<rx_subscribe> rx_subscribe_ptr;
    bool is_timer_released;
    event_endpoint_s event_endpoint;
};

///
/// @brief Tests that start_server_subscribe_ttl_timer does not add a timer to m_timer_map since subscribe ttl timer
/// passed as parameter is equal to 0xFFFFFF
///
/// Expected:
/// - start_server_subscribe_ttl_timer does not throw an exception
/// - m_timer_map is empty
///
TEST_F(RxSubscribeTtlTimerTest, StartServerSubscribeTtlTimerEqualToMax)
{
    const uint32_t subscribe_ttl{0xFFFFFF};

    EXPECT_NO_THROW(rx_subscribe_ptr->start_server_subscribe_ttl_timer(event_endpoint, subscribe_ttl));

    // Expect that no timers were started since ttl timer was equivalent to 0xFFFFFF
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map.empty());
}

///
/// @brief Tests that start_server_subscribe_ttl_timer adds an expired timer for the event endpoint in m_timer_map since
/// no more timer threads are available from timer thread pool
///
/// Expected:
/// - start_server_subscribe_ttl_timer does not throw an exception
/// - m_timer_map is not empty
/// - timer thread of event endpoint which was added to m_timer_map is expired
///
TEST_F(RxSubscribeTtlTimerTest, StartServerSubscribeTtlTimerNoAvailableTimer)
{
    const uint32_t subscribe_ttl{0x00000a};

    m_tmr_thr_pool.m_timer_thread_pool.clear();

    EXPECT_NO_THROW(rx_subscribe_ptr->start_server_subscribe_ttl_timer(event_endpoint, subscribe_ttl));

    // Expect that expired timer was added to m_timer_map since no timers were available from timer thread pool
    EXPECT_FALSE(rx_subscribe_ptr->m_timer_map.empty());
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map[event_endpoint].expired());
}

///
/// @brief Tests that start_server_subscribe_ttl_timer adds a valid timer for the event endpoint in m_timer_map since
/// there are timer threads available from timer thread pool and callback is invoked when timer expires
///
/// Expected:
/// - start_server_subscribe_ttl_timer does not throw an exception
/// - is_cbk_invoked is equal to TRUE
/// - timer thread of event endpoint is deleted from m_timer_map
///
TEST_F(RxSubscribeTtlTimerTest, StartServerSubscribeTtlTimerTimerExpires)
{
    bool is_cbk_invoked{false};
    rx_subscribe_cbk_t rx_subscribe_cbk =
        [&is_cbk_invoked](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const event_endpoint_s&) {
            is_cbk_invoked = true;
        };
    rx_subscribe_ptr->set_rx_subscribe_callback(rx_subscribe_cbk);

    const uint32_t subscribe_ttl{0x000001};

    EXPECT_NO_THROW(rx_subscribe_ptr->start_server_subscribe_ttl_timer(event_endpoint, subscribe_ttl));
    std::weak_ptr<timer_thread_impl> subscriber_timer_ptr = m_tmr_thr_pool.m_timer_thread_pool[0];

    while (subscriber_timer_ptr.lock()->is_running())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that event endpoint timer was deleted from m_timer_map
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_TRUE(is_cbk_invoked);
    EXPECT_EQ(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
}

///
/// @brief Tests that start_server_subscribe_ttl_timer adds a valid timer for the event endpoint in m_timer_map since
/// there are timer threads available from timer thread pool and callback is not invoked if timer expired but instance
/// has already been destructed
///
/// Expected:
/// - start_server_subscribe_ttl_timer does not throw an exception
/// - is_cbk_invoked is equal to FALSE
///
TEST_F(RxSubscribeTtlTimerTest, StartServerSubscribeTtlTimerInstanceDestructed)
{
    bool is_cbk_invoked{false};
    rx_subscribe_cbk_t rx_subscribe_cbk =
        [&is_cbk_invoked](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const event_endpoint_s&) {
            is_cbk_invoked = true;
        };
    rx_subscribe_ptr->set_rx_subscribe_callback(rx_subscribe_cbk);

    const uint32_t subscribe_ttl{0x000002};

    EXPECT_NO_THROW(rx_subscribe_ptr->start_server_subscribe_ttl_timer(event_endpoint, subscribe_ttl));
    std::weak_ptr<timer_thread_impl> subscriber_timer_ptr = m_tmr_thr_pool.m_timer_thread_pool[0];
    subscriber_timer_ptr.lock()->set_stoppable_timer(false);
    rx_subscribe_ptr.reset();

    while (subscriber_timer_ptr.lock()->is_running())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that callback was not invoked
    EXPECT_FALSE(is_cbk_invoked);
    subscriber_timer_ptr.lock()->set_stoppable_timer(true);
}

///
/// @brief Tests that start_server_subscribe_ttl_timer retrieve a timer thread from timer thread pool if existing timer
/// of event endpoint is expired. Timer thread overwrites the expired timer in m_timer_map and timer is started.
///
/// Expected:
/// - start_server_subscribe_ttl_timer does not throw an exception
/// - m_timer_map size is equal to 1
/// - timer thread of event endpoint in m_timer_map is running
///
TEST_F(RxSubscribeTtlTimerTest, StartServerSubscribeTtlTimerExistingTimerIsExpired)
{
    const uint32_t subscribe_ttl{0x00000a};
    const size_t expected_timer_map_size{1};

    std::weak_ptr<timer_thread_impl> expired_weak_ptr;
    rx_subscribe_ptr->m_timer_map[event_endpoint] = expired_weak_ptr;

    EXPECT_NO_THROW(rx_subscribe_ptr->start_server_subscribe_ttl_timer(event_endpoint, subscribe_ttl));

    // Expect that expired timer of event endpoint was overwritten with a valid timer and it is running
    EXPECT_EQ(expected_timer_map_size, rx_subscribe_ptr->m_timer_map.size());
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map[event_endpoint].lock()->is_running());
}

///
/// @brief Tests that start_server_subscribe_ttl_timer does not retrieve a timer thread from timer thread pool if
/// existing timer of event endpoint is not running. Existing timer thread is then started.
///
/// Expected:
/// - start_server_subscribe_ttl_timer does not throw an exception
/// - is_timer_restarted is equal to FALSE
/// - m_timer_map size is equal to 1
/// - timer thread of event endpoint in m_timer_map is running
///
TEST_F(RxSubscribeTtlTimerTest, StartServerSubscribeTtlTimerExistingTimerIsNotRunning)
{
    const uint32_t subscribe_ttl{0x00000a};
    const size_t expected_timer_map_size{1};
    bool is_timer_restarted{false};

    std::weak_ptr<timer_thread_impl> timer_ptr    = m_tmr_thr_pool.get_timer_thread();
    rx_subscribe_ptr->m_timer_map[event_endpoint] = timer_ptr;
    timer_ptr.lock()->set_restart_timer_handler_stub([&is_timer_restarted]() { is_timer_restarted = true; });

    EXPECT_NO_THROW(rx_subscribe_ptr->start_server_subscribe_ttl_timer(event_endpoint, subscribe_ttl));

    // Expect that existing timer of event endpoint has started running
    EXPECT_FALSE(is_timer_restarted);
    EXPECT_EQ(expected_timer_map_size, rx_subscribe_ptr->m_timer_map.size());
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map[event_endpoint].lock()->is_running());
}

///
/// @brief Tests that start_server_subscribe_ttl_timer does not retrieve a timer thread from timer thread pool if
/// existing timer of event endpoint is currently running. Existing timer thread is then re-started.
///
/// Expected:
/// - start_server_subscribe_ttl_timer does not throw an exception
/// - is_timer_restarted is equal to TRUE
/// - m_timer_map size is equal to 1
/// - timer_thread of event endpoint in m_timer_map is running
///
TEST_F(RxSubscribeTtlTimerTest, StartServerSubscribeTtlTimerExistingTimerIsRunning)
{
    const uint32_t subscribe_ttl{0x00000a};
    const size_t expected_timer_map_size{1};
    bool is_timer_restarted{false};

    std::weak_ptr<timer_thread_impl> timer_ptr    = m_tmr_thr_pool.get_timer_thread();
    rx_subscribe_ptr->m_timer_map[event_endpoint] = timer_ptr;
    timer_ptr.lock()->set_restart_timer_handler_stub([&is_timer_restarted]() { is_timer_restarted = true; });
    timer_ptr.lock()->set_timer(std::chrono::seconds(subscribe_ttl));
    timer_ptr.lock()->start_timer([&]() { rx_subscribe_ptr->on_expiry_server_subscribe_ttl_timer(event_endpoint); });

    EXPECT_NO_THROW(rx_subscribe_ptr->start_server_subscribe_ttl_timer(event_endpoint, subscribe_ttl));

    // Expect that existing timer of event endpoint was restarted
    EXPECT_TRUE(is_timer_restarted);
    EXPECT_EQ(expected_timer_map_size, rx_subscribe_ptr->m_timer_map.size());
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map[event_endpoint].lock()->is_running());
}

///
/// @brief Tests that stop_server_subscribe_ttl_timer does not delete existing event endpoint instance from the
/// m_timer_map since the event endpoint passed as parameter does not match. Expect that stop_timer was not called and
/// timer is not released.
///
/// Expected:
/// - stop_server_subscribe_ttl_timer does not throw any exception
/// - is_timer_stopped is equal to FALSE
/// - is_timer_released is equal to FALSE
/// - event_endpoint_timer exists in m_timer_map
///
TEST_F(RxSubscribeTtlTimerTest, StopServerSubscribeTtlTimerEndpointDoesNotExist)
{
    event_endpoint_s event_endpoint_b;
    event_endpoint_b.udp.first  = "192.168.1.11";
    event_endpoint_b.udp.second = 7025;

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    bool is_timer_stopped{false};
    timer_ptr.lock()->set_stop_timer_handler_stub([&is_timer_stopped]() { is_timer_stopped = true; });
    rx_subscribe_ptr->m_timer_map[event_endpoint] = timer_ptr;

    EXPECT_NO_THROW(rx_subscribe_ptr->stop_server_subscribe_ttl_timer(event_endpoint_b));

    // Expect that event endpoint timer was not deleted from m_timer_map
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_FALSE(is_timer_stopped);
    EXPECT_FALSE(is_timer_released);
    EXPECT_NE(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
}

///
/// @brief Tests that stop_server_subscribe_ttl_timer deletes endpoint instance with a valid timer from the m_timer_map
/// which matches the event endpoint passed as parameter. Expect that stop_timer was called and timer was released.
///
/// Expected:
/// - stop_server_subscribe_ttl_timer does not throw any exception
/// - is_timer_stopped is equal to TRUE
/// - is_timer_released is equal to TRUE
/// - event_endpoint does not exist in m_timer_map
///
TEST_F(RxSubscribeTtlTimerTest, StopServerSubscribeTtlTimerNotExpired)
{
    const uint32_t subscribe_ttl{0x00000a};

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    bool is_timer_stopped{false};
    timer_ptr.lock()->set_stop_timer_handler_stub([&is_timer_stopped]() { is_timer_stopped = true; });
    rx_subscribe_ptr->m_timer_map[event_endpoint] = timer_ptr;
    timer_ptr.lock()->set_timer(std::chrono::seconds(subscribe_ttl));
    timer_ptr.lock()->start_timer([&]() { rx_subscribe_ptr->on_expiry_server_subscribe_ttl_timer(event_endpoint); });

    EXPECT_NO_THROW(rx_subscribe_ptr->stop_server_subscribe_ttl_timer(event_endpoint));

    // Expect that event endpoint timer was deleted from m_timer_map
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_TRUE(is_timer_stopped);
    EXPECT_TRUE(is_timer_released);
    EXPECT_EQ(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
}

///
/// @brief Tests that stop_server_subscribe_ttl_timer deletes endpoint instance with an expired timer from the
/// m_timer_map which matches the event endpoint passed as parameter. Expect that release_timer_thread was not called on
/// expired timer.
///
/// Expected:
/// - stop_server_subscribe_ttl_timer does not throw any exception
/// - is_timer_released is equal to FALSE
/// - event_endpoint does not exist in m_timer_map
///
TEST_F(RxSubscribeTtlTimerTest, StopServerSubscribeTtlTimerExpired)
{
    std::weak_ptr<timer_thread_impl> expired_weak_ptr;
    rx_subscribe_ptr->m_timer_map[event_endpoint] = expired_weak_ptr;

    EXPECT_NO_THROW(rx_subscribe_ptr->stop_server_subscribe_ttl_timer(event_endpoint));

    // Expect that event endpoint timer was deleted from m_timer_map
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_FALSE(is_timer_released);
    EXPECT_EQ(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
}

class RxSubscribeTtlTimerExpiredTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        rx_subscribe_ptr = std::make_shared<rx_subscribe>();
        m_tmr_thr_pool.set_max_size(3);
        event_endpoint.udp.first  = "192.168.1.10";
        event_endpoint.udp.second = 7024;
        is_cbk_invoked            = false;
        rx_subscribe_ptr->set_rx_subscribe_callback(
            [&](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const event_endpoint_s&) {
                is_cbk_invoked = true;
            });
        is_timer_released = false;
        m_tmr_thr_pool.set_release_timer_thread_handler_stub([&]() { is_timer_released = true; });
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }

        while (!m_tmr_thr_pool.is_empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }

        m_tmr_thr_pool.reset_pool_size();
        m_tmr_thr_pool.set_release_timer_thread_handler_stub(nullptr);
    }
    std::shared_ptr<rx_subscribe> rx_subscribe_ptr;
    event_endpoint_s event_endpoint;
    bool is_cbk_invoked, is_timer_released;
};

///
/// @brief Tests that on_expiry_server_subscribe_ttl_timer does not delete existing event endpoint instance in the
/// m_timer_map since endpoint passed as parameter does not match. Expect that callback that was set is invoked and
/// timer is not released.
///
/// Expected:
/// - on_expiry_server_subscribe_ttl_timer does not throw any exception
/// - is_timer_released is equal to FALSE
/// - event_endpoint exists in m_timer_map
/// - m_timer_map size is equal to 1
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(RxSubscribeTtlTimerExpiredTest, OnExpiryServerSubscribeTtlTimerEventEndpointDoesNotExist)
{
    event_endpoint_s event_endpoint_b;
    event_endpoint_b.udp.first  = "192.168.1.11";
    event_endpoint_b.udp.second = 7025;

    std::weak_ptr<timer_thread_impl> timer_ptr    = m_tmr_thr_pool.get_timer_thread();
    rx_subscribe_ptr->m_timer_map[event_endpoint] = timer_ptr;
    const size_t expected_timer_map_size{1};

    EXPECT_NO_THROW(rx_subscribe_ptr->on_expiry_server_subscribe_ttl_timer(event_endpoint_b));

    // Expect that event endpoint timer was not deleted from the timer map and callback was invoked
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_FALSE(is_timer_released);
    EXPECT_NE(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
    EXPECT_EQ(expected_timer_map_size, rx_subscribe_ptr->m_timer_map.size());
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that on_expiry_server_subscribe_ttl_timer deletes existing event endpoint instance with expired timer
/// from the m_timer_map since endpoint passed as parameter matches. Expect that callback that was set is invoked and
/// expired timer is not released.
///
/// Expected:
/// - on_expiry_server_subscribe_ttl_timer does not throw any exception
/// - is_timer_released is equal to FALSE
/// - event endpoint instance is deleted from m_timer_map
/// - m_timer_map is empty
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(RxSubscribeTtlTimerExpiredTest, OnExpiryServerSubscribeTtlTimerTimerExpired)
{
    std::weak_ptr<timer_thread_impl> expired_weak_ptr;
    rx_subscribe_ptr->m_timer_map[event_endpoint] = expired_weak_ptr;

    EXPECT_NO_THROW(rx_subscribe_ptr->on_expiry_server_subscribe_ttl_timer(event_endpoint));

    // Expect that event endpoint timer was deleted from the timer map and callback was invoked
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_FALSE(is_timer_released);
    EXPECT_EQ(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map.empty());
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that on_expiry_server_subscribe_ttl_timer deletes existing event endpoint instance with a valid timer
/// from the m_timer_map since endpoint passed as parameter matches. Expect that callback that was set is invoked and
/// timer is released.
///
/// Expected:
/// - on_expiry_server_subscribe_ttl_timer does not throw any exception
/// - is_timer_released is equal to TRUE
/// - event endpoint instance is deleted from m_timer_map
/// - m_timer_map is empty
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(RxSubscribeTtlTimerExpiredTest, OnExpiryServerSubscribeTtlTimerTimerNotExpired)
{
    std::weak_ptr<timer_thread_impl> timer_ptr    = m_tmr_thr_pool.get_timer_thread();
    rx_subscribe_ptr->m_timer_map[event_endpoint] = timer_ptr;

    EXPECT_NO_THROW(rx_subscribe_ptr->on_expiry_server_subscribe_ttl_timer(event_endpoint));

    // Expect that event endpoint timer was deleted from the timer map and callback was invoked
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_TRUE(is_timer_released);
    EXPECT_EQ(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map.empty());
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that on_expiry_server_subscribe_ttl_timer deletes existing event endpoint instance with a valid timer
/// from the m_timer_map since endpoint passed as parameter matches. Expect that callback was not invoked since it was
/// not set and timer is released.
///
/// Expected:
/// - on_expiry_server_subscribe_ttl_timer does not throw any exception
/// - is_timer_released is equal to TRUE
/// - event endpoint instance is deleted from m_timer_map
/// - m_timer_map is empty
/// - is_cbk_invoked is equal to FALSE
///
TEST_F(RxSubscribeTtlTimerExpiredTest, OnExpiryServerSubscribeTtlTimerCallbackIsNotSet)
{
    // unset rx_subscribe_callback
    rx_subscribe_ptr->set_rx_subscribe_callback(nullptr);

    std::weak_ptr<timer_thread_impl> timer_ptr    = m_tmr_thr_pool.get_timer_thread();
    rx_subscribe_ptr->m_timer_map[event_endpoint] = timer_ptr;

    EXPECT_NO_THROW(rx_subscribe_ptr->on_expiry_server_subscribe_ttl_timer(event_endpoint));

    // Expect that event endpoint timer was deleted from the timer map and callback was not invoked
    auto event_endpoint_timer = rx_subscribe_ptr->m_timer_map.find(event_endpoint);
    EXPECT_TRUE(is_timer_released);
    EXPECT_EQ(rx_subscribe_ptr->m_timer_map.end(), event_endpoint_timer);
    EXPECT_TRUE(rx_subscribe_ptr->m_timer_map.empty());
    EXPECT_FALSE(is_cbk_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
