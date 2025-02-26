#include "gtest/gtest.h"

#define private public
#include "timer_thread_pool.h"
#include "tx_subscribe.h"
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

class TxSubscribeGetterSetterTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        request_min_delay.value        = 0x0000000a;
        request_min_delay.is_set       = true;
        request_min_delay.is_misconfig = true;
        request_max_delay.value        = 0x00000014;
        request_max_delay.is_set       = true;
        request_max_delay.is_misconfig = true;
        subscribe_ttl.value            = 0x000000a4;
        subscribe_ttl.is_set           = true;
        subscribe_ttl.is_misconfig     = true;
        multicast_option_a             = std::make_shared<option_impl>();
        multicast_option_b             = std::make_shared<option_impl>();
        multicast_options.emplace_back(multicast_option_a);
        multicast_options.emplace_back(multicast_option_b);
        subscribe_retry_delay.value        = 0x00000002;
        subscribe_retry_delay.is_set       = true;
        subscribe_retry_delay.is_misconfig = true;
        subscribe_retry_max.value          = 0x03;
        subscribe_retry_max.is_set         = true;
        subscribe_retry_max.is_misconfig   = true;
    }
    virtual void TearDown() override
    {
    }
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x02};
    const eventgroup_id_t eventgroup_id{0x0003};
    config_param_s<delay_t> request_min_delay, request_max_delay, subscribe_retry_delay;
    config_param_s<ttl_t> subscribe_ttl;
    config_param_s<uint8_t> subscribe_retry_max;
    option_ptr_t multicast_option_a, multicast_option_b;
    option_arr_t multicast_options;
    std::shared_ptr<tx_subscribe> tx_subscribe_ptr = std::make_shared<tx_subscribe>(0, 0, 0, 0);
};

///
/// @brief Tests that set_service_id correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_service_id is equal to service_id
///
TEST_F(TxSubscribeGetterSetterTest, SetGetServiceId)
{
    EXPECT_EQ(0, tx_subscribe_ptr->get_service_id());

    tx_subscribe_ptr->set_service_id(service_id);

    EXPECT_EQ(service_id, tx_subscribe_ptr->get_service_id());
}

///
/// @brief Tests that set_instance_id correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_instance_id is equal to instance_id
///
TEST_F(TxSubscribeGetterSetterTest, SetGetInstanceId)
{
    EXPECT_EQ(0, tx_subscribe_ptr->get_instance_id());

    tx_subscribe_ptr->set_instance_id(instance_id);

    EXPECT_EQ(instance_id, tx_subscribe_ptr->get_instance_id());
}

///
/// @brief Tests that set_major_ver correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_major_ver is equal to major_ver
///
TEST_F(TxSubscribeGetterSetterTest, SetGetMajorVer)
{
    EXPECT_EQ(0, tx_subscribe_ptr->get_major_ver());

    tx_subscribe_ptr->set_major_ver(major_ver);

    EXPECT_EQ(major_ver, tx_subscribe_ptr->get_major_ver());
}

///
/// @brief Tests that set_eventgroup_id correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_eventgroup_id is equal to eventgroup_id
///
TEST_F(TxSubscribeGetterSetterTest, SetGetEventgroupId)
{
    EXPECT_EQ(0, tx_subscribe_ptr->get_eventgroup_id());

    tx_subscribe_ptr->set_eventgroup_id(eventgroup_id);

    EXPECT_EQ(eventgroup_id, tx_subscribe_ptr->get_eventgroup_id());
}

///
/// @brief Tests that callback set using set_tx_subscribe_callback is invoked with expected parameter values when
/// m_tx_subscribe_cbk is called
///
/// Expected:
/// - tx_subscribe_ptr->m_tx_subscribe_cbk does not throw exception
/// - cbk_service_id is equal to service_id
/// - cbk_instance_id is equal to instance_id
/// - cbk_major_ver is equal to major_ver
/// - cbk_eventgroup_id is equal to eventgroup_id
/// - cbk_src_endpoint is equal to src_endpoint
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(TxSubscribeGetterSetterTest, SetTxSubscribeCallback)
{
    // Initialize Parameters
    source_endpoint_s src_endpoint;
    src_endpoint.ip_addr  = "192.168.1.30";
    src_endpoint.tcp_port = 7000;
    src_endpoint.udp_port = 3000;

    service_id_t cbk_service_id{0};
    instance_id_t cbk_instance_id{0};
    major_version_t cbk_major_ver{0};
    eventgroup_id_t cbk_eventgroup_id{0};
    source_endpoint_s cbk_src_endpoint;
    bool is_cbk_invoked{false};
    tx_subscribe_cbk_t tx_subscribe_cbk = [&cbk_service_id,
                                           &cbk_instance_id,
                                           &cbk_major_ver,
                                           &cbk_eventgroup_id,
                                           &cbk_src_endpoint,
                                           &is_cbk_invoked](service_id_t service_id,
                                                            instance_id_t instance_id,
                                                            major_version_t major_ver,
                                                            eventgroup_id_t eventgroup_id,
                                                            const source_endpoint_s& src_endpoint) {
        cbk_service_id    = service_id;
        cbk_instance_id   = instance_id;
        cbk_major_ver     = major_ver;
        cbk_eventgroup_id = eventgroup_id;
        cbk_src_endpoint  = src_endpoint;
        is_cbk_invoked    = true;
    };

    EXPECT_EQ(nullptr, tx_subscribe_ptr->m_tx_subscribe_cbk);

    std::shared_ptr<tx_subscribe> tx_subscribe_ptr = std::make_shared<tx_subscribe>();
    tx_subscribe_ptr->set_tx_subscribe_callback(tx_subscribe_cbk);

    EXPECT_NO_THROW(
        tx_subscribe_ptr->m_tx_subscribe_cbk(service_id, instance_id, major_ver, eventgroup_id, src_endpoint));
    EXPECT_EQ(service_id, cbk_service_id);
    EXPECT_EQ(instance_id, cbk_instance_id);
    EXPECT_EQ(major_ver, cbk_major_ver);
    EXPECT_EQ(eventgroup_id, cbk_eventgroup_id);
    EXPECT_EQ(src_endpoint, cbk_src_endpoint);
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that set_req_min_delay correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_req_min_delay.value is equal to request_min_delay.value
/// - tx_subscribe_ptr->get_req_min_delay.is_set is equal to TRUE
/// - tx_subscribe_ptr->get_req_min_delay.is_misconfig is equal to TRUE
///
TEST_F(TxSubscribeGetterSetterTest, SetGetReqMinDelay)
{
    EXPECT_EQ(0, tx_subscribe_ptr->m_req_min_delay.value);
    EXPECT_FALSE(tx_subscribe_ptr->m_req_min_delay.is_set);
    EXPECT_FALSE(tx_subscribe_ptr->m_req_min_delay.is_misconfig);

    tx_subscribe_ptr->set_req_min_delay(request_min_delay);

    EXPECT_EQ(request_min_delay.value, tx_subscribe_ptr->get_req_min_delay().value);
    EXPECT_TRUE(tx_subscribe_ptr->get_req_min_delay().is_set);
    EXPECT_TRUE(tx_subscribe_ptr->get_req_min_delay().is_misconfig);
}

///
/// @brief Tests that set_req_max_delay correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_req_max_delay.value is equal to request_max_delay.value
/// - tx_subscribe_ptr->get_req_max_delay.is_set is equal to TRUE
/// - tx_subscribe_ptr->get_req_max_delay.is_misconfig is equal to TRUE
///
TEST_F(TxSubscribeGetterSetterTest, SetGetReqMaxDelay)
{
    EXPECT_EQ(0, tx_subscribe_ptr->m_req_max_delay.value);
    EXPECT_FALSE(tx_subscribe_ptr->m_req_max_delay.is_set);
    EXPECT_FALSE(tx_subscribe_ptr->m_req_max_delay.is_misconfig);

    tx_subscribe_ptr->set_req_max_delay(request_max_delay);

    EXPECT_EQ(request_max_delay.value, tx_subscribe_ptr->get_req_max_delay().value);
    EXPECT_TRUE(tx_subscribe_ptr->get_req_max_delay().is_set);
    EXPECT_TRUE(tx_subscribe_ptr->get_req_max_delay().is_misconfig);
}

///
/// @brief Tests that set_subscribe_ttl correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_subscribe_ttl.value is equal to subscribe_ttl.value
/// - tx_subscribe_ptr->get_subscribe_ttl.is_set is equal to TRUE
/// - tx_subscribe_ptr->get_subscribe_ttl.is_misconfig is equal to TRUE
///
TEST_F(TxSubscribeGetterSetterTest, SetGetSubscribeTtl)
{
    EXPECT_EQ(0, tx_subscribe_ptr->m_client_ttl.value);
    EXPECT_FALSE(tx_subscribe_ptr->m_client_ttl.is_set);
    EXPECT_FALSE(tx_subscribe_ptr->m_client_ttl.is_misconfig);

    tx_subscribe_ptr->set_subscribe_ttl(subscribe_ttl);

    EXPECT_EQ(subscribe_ttl.value, tx_subscribe_ptr->get_subscribe_ttl().value);
    EXPECT_TRUE(tx_subscribe_ptr->get_subscribe_ttl().is_set);
    EXPECT_TRUE(tx_subscribe_ptr->get_subscribe_ttl().is_misconfig);
}

///
/// @brief Tests that set_multicast_option correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_multicast_option size is equal to multicast_options size
/// - get_multicast_option[0] is equal to multicast_option_a
/// - get_multicast_option[1] is equal to multicast_option_b
///
TEST_F(TxSubscribeGetterSetterTest, SetGetMulticastOption)
{
    EXPECT_TRUE(tx_subscribe_ptr->m_multicast_option.empty());

    tx_subscribe_ptr->set_multicast_option(multicast_options);

    auto get_multicast_options = tx_subscribe_ptr->get_multicast_option();
    ASSERT_EQ(multicast_options.size(), get_multicast_options.size());
    EXPECT_EQ(multicast_option_a, get_multicast_options[0]);
    EXPECT_EQ(multicast_option_b, get_multicast_options[1]);
}

///
/// @brief Tests that set_subscribe_retry_delay correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_subscribe_retry_delay.value is equal to subscribe_retry_delay.value
/// - tx_subscribe_ptr->get_subscribe_retry_delay.is_set is equal to TRUE
/// - tx_subscribe_ptr->get_subscribe_retry_delay.is_misconfig is equal to TRUE
///
TEST_F(TxSubscribeGetterSetterTest, SetGetSubscribeRetryDelay)
{
    EXPECT_EQ(0, tx_subscribe_ptr->m_subscribe_retry_delay.value);
    EXPECT_FALSE(tx_subscribe_ptr->m_subscribe_retry_delay.is_set);
    EXPECT_FALSE(tx_subscribe_ptr->m_subscribe_retry_delay.is_misconfig);

    tx_subscribe_ptr->set_subscribe_retry_delay(subscribe_retry_delay);

    EXPECT_EQ(subscribe_retry_delay.value, tx_subscribe_ptr->get_subscribe_retry_delay().value);
    EXPECT_TRUE(tx_subscribe_ptr->get_subscribe_retry_delay().is_set);
    EXPECT_TRUE(tx_subscribe_ptr->get_subscribe_retry_delay().is_misconfig);
}

///
/// @brief Tests that set_subscribe_retry_max correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->get_subscribe_retry_max.value is equal to subscribe_retry_max.value
/// - tx_subscribe_ptr->get_subscribe_retry_max.is_set is equal to TRUE
/// - tx_subscribe_ptr->get_subscribe_retry_max.is_misconfig is equal to TRUE
///
TEST_F(TxSubscribeGetterSetterTest, SetGetSubscribeRetryMax)
{
    EXPECT_EQ(0, tx_subscribe_ptr->m_subscribe_retry_max.value);
    EXPECT_FALSE(tx_subscribe_ptr->m_subscribe_retry_max.is_set);
    EXPECT_FALSE(tx_subscribe_ptr->m_subscribe_retry_max.is_misconfig);

    tx_subscribe_ptr->set_subscribe_retry_max(subscribe_retry_max);

    EXPECT_EQ(subscribe_retry_max.value, tx_subscribe_ptr->get_subscribe_retry_max().value);
    EXPECT_TRUE(tx_subscribe_ptr->get_subscribe_retry_max().is_set);
    EXPECT_TRUE(tx_subscribe_ptr->get_subscribe_retry_max().is_misconfig);
}

///
/// @brief Tests that set_subscribe_retry_infinite correctly sets parameter value to its member variable
///
/// Expected:
/// - tx_subscribe_ptr->is_subscribe_retry_infinite is equal to TRUE
///
TEST_F(TxSubscribeGetterSetterTest, SetSubscribeRetryInfinite)
{
    EXPECT_FALSE(tx_subscribe_ptr->m_is_subscribe_retry_infinite);

    tx_subscribe_ptr->set_subscribe_retry_infinite(true);

    EXPECT_TRUE(tx_subscribe_ptr->is_subscribe_retry_infinite());
}

///
/// @brief Tests that the member variables initialized in the initializer list of tx_subscribe default constructor is
/// correct
///
/// Expected:
/// - default_tx_subscribe_ptr->get_service_id is equal to 0
/// - default_tx_subscribe_ptr->get_instance_id is equal to 0
/// - default_tx_subscribe_ptr->get_eventgroup_id is equal to 0
/// - default_tx_subscribe_ptr->get_major_ver is equal to 0
/// - default_tx_subscribe_ptr->is_subscribe_retry_infinite is equal to FALSE
///
TEST_F(TxSubscribeGetterSetterTest, GetDefaultConstructorInitValues)
{
    std::shared_ptr<tx_subscribe> default_tx_subscribe_ptr = std::make_shared<tx_subscribe>();

    EXPECT_EQ(0, default_tx_subscribe_ptr->get_service_id());
    EXPECT_EQ(0, default_tx_subscribe_ptr->get_instance_id());
    EXPECT_EQ(0, default_tx_subscribe_ptr->get_eventgroup_id());
    EXPECT_EQ(0, default_tx_subscribe_ptr->get_major_ver());
    EXPECT_FALSE(default_tx_subscribe_ptr->is_subscribe_retry_infinite());
}

class TxSubscribeClientEndpointTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        tx_subscribe_ptr                 = std::make_shared<tx_subscribe>();
        src_endpoint_a.ip_addr           = "192.168.1.30";
        src_endpoint_a.tcp_port          = 7000;
        src_endpoint_a.udp_port          = 3000;
        local_subscriber_a               = std::make_shared<local_subscriber_s>();
        local_subscriber_a->src_endpoint = src_endpoint_a;
        src_endpoint_b.ip_addr           = "192.168.1.40";
        src_endpoint_b.tcp_port          = 7001;
        src_endpoint_b.udp_port          = 3001;
        local_subscriber_b               = std::make_shared<local_subscriber_s>();
        local_subscriber_b->src_endpoint = src_endpoint_b;
    }
    virtual void TearDown() override
    {
    }
    std::shared_ptr<tx_subscribe> tx_subscribe_ptr;
    source_endpoint_s src_endpoint_a, src_endpoint_b;
    std::shared_ptr<local_subscriber_s> local_subscriber_a, local_subscriber_b;
};

///
/// @brief Tests that add_client_endpoint correctly adds subscribers to the client endpoint list when each subscriber
/// has a unique endpoint
///
/// Expected:
/// - add_client_endpoint for local_subscriber_a does not throw any exception
/// - get_client_endpoint for src_endpoint_a returns local_subscriber_a
/// - local_subscriber_a counter is set to expected_subscriber_a_counter
/// - add_client_endpoint for local_subscriber_b does not throw any exception
/// - get_client_endpoint for src_endpoint_b returns local_subscriber_b
/// - local_subscriber_b counter is set to expected_subscriber_b_counter
/// - get_client_endpoint_count returns size equal to expected_client_endpoint_map_size
///
TEST_F(TxSubscribeClientEndpointTest, AddClientEndpointDiffEndpoints)
{
    const uint8_t expected_subscriber_a_counter{0x01};
    const uint8_t expected_subscriber_b_counter{0x02};
    const size_t expected_client_endpoint_map_size{2};

    // Expect that local subscriber a was added to the client endpoint list
    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, local_subscriber_a));
    auto get_subscriber_a = tx_subscribe_ptr->get_client_endpoint(src_endpoint_a);
    EXPECT_EQ(local_subscriber_a, get_subscriber_a);
    EXPECT_EQ(expected_subscriber_a_counter, get_subscriber_a->counter);

    // Expect that local subscriber b was added to the client endpoint list
    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_b, local_subscriber_b));
    auto get_subscriber_b = tx_subscribe_ptr->get_client_endpoint(src_endpoint_b);
    EXPECT_EQ(local_subscriber_b, get_subscriber_b);
    EXPECT_EQ(expected_subscriber_b_counter, get_subscriber_b->counter);

    EXPECT_EQ(expected_client_endpoint_map_size, tx_subscribe_ptr->get_client_endpoint_count());
}

///
/// @brief Tests that add_client_endpoint correctly adds subscriber a to the client endpoint list and ignores succeeding
/// calls to add_client_endpoint with the same endpoint
///
/// Expected:
/// - add_client_endpoint for local_subscriber_a does not throw any exception
/// - get_client_endpoint for src_endpoint_a returns local_subscriber_a
/// - add_client_endpoint for duplicate_local_subscriber does not throw any exception
/// - get_client_endpoint for src_endpoint_a returns local_subscriber_b
/// - get_client_endpoint_count returns size equal to expected_client_endpoint_map_size
///
TEST_F(TxSubscribeClientEndpointTest, AddClientEndpointExistingEndpoint)
{
    const size_t expected_client_endpoint_map_size{1};
    std::shared_ptr<local_subscriber_s> duplicate_local_subscriber = std::make_shared<local_subscriber_s>();
    duplicate_local_subscriber->src_endpoint                       = src_endpoint_a;

    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, local_subscriber_a));

    // Expect that local subscriber a will not be overwritten in the client endpoint list
    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, duplicate_local_subscriber));
    auto get_subscriber_a = tx_subscribe_ptr->get_client_endpoint(src_endpoint_a);
    EXPECT_EQ(local_subscriber_a, get_subscriber_a);

    EXPECT_EQ(expected_client_endpoint_map_size, tx_subscribe_ptr->get_client_endpoint_count());
}

///
/// @brief Tests that get_client_endpoint_by_counter correctly retrieves local subscriber from the client endpoint list
/// based on the counter which was set during add_client_endpoint
///
/// Expected:
/// - add_client_endpoint for local_subscriber_a does not throw any exception
/// - add_client_endpoint for local_subscriber_b does not throw any exception
/// - get_client_endpoint_by_counter with expected_subscriber_a_counter returns local_subscriber_a
/// - get_client_endpoint_by_counter with expected_subscriber_b_counter returns local_subscriber_b
/// - get_client_endpoint_count returns size equal to expected_client_endpoint_map_size
///
TEST_F(TxSubscribeClientEndpointTest, GetClientEndpointByCounterEndpointsExist)
{
    const uint8_t expected_subscriber_a_counter{0x01};
    const uint8_t expected_subscriber_b_counter{0x02};
    const size_t expected_client_endpoint_map_size{2};

    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, local_subscriber_a));
    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_b, local_subscriber_b));

    // Expect that local subscriber a and b was added to the client endpoint list
    auto get_subscriber_a = tx_subscribe_ptr->get_client_endpoint_by_counter(expected_subscriber_a_counter);
    EXPECT_EQ(local_subscriber_a, get_subscriber_a);
    auto get_subscriber_b = tx_subscribe_ptr->get_client_endpoint_by_counter(expected_subscriber_b_counter);
    EXPECT_EQ(local_subscriber_b, get_subscriber_b);

    EXPECT_EQ(expected_client_endpoint_map_size, tx_subscribe_ptr->get_client_endpoint_count());
}

///
/// @brief Tests that get_client_endpoint_by_counter returns nullptr if the counter provided as parameter does not match
/// any local subscriber instance in the client endpoint list
///
/// Expected:
/// - add_client_endpoint for local_subscriber_a does not throw any exception
/// - get_client_endpoint_by_counter with subscriber_counter returns nullptr
/// - get_client_endpoint_count returns size equal to expected_client_endpoint_map_size
///
TEST_F(TxSubscribeClientEndpointTest, GetClientEndpointByCounterNotExisting)
{
    const uint8_t subscriber_counter{0x02};
    const size_t expected_client_endpoint_map_size{1};

    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, local_subscriber_a));

    // Expect that local subscriber a and b was added to the client endpoint list
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint_by_counter(subscriber_counter);
    EXPECT_EQ(nullptr, get_subscriber);

    EXPECT_EQ(expected_client_endpoint_map_size, tx_subscribe_ptr->get_client_endpoint_count());
}

///
/// @brief Tests that get_client_endpoint_list returns the vector of local_subscribers which were added using
/// add_client_endpoint
///
/// Expected:
/// - client_endpoint_list[0] is equal to local_subscriber_a
/// - client_endpoint_list[1] is equal to local_subscriber_b
/// - client_endpoint_list is equal to expected_client_endpoint_map_size
///
TEST_F(TxSubscribeClientEndpointTest, GetClientEndpointList)
{
    const size_t expected_client_endpoint_map_size{2};

    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, local_subscriber_a));
    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_b, local_subscriber_b));

    // Expect that local subscriber a and b was added to the client endpoint list
    auto client_endpoint_list = tx_subscribe_ptr->get_client_endpoint_list();
    EXPECT_EQ(local_subscriber_a, client_endpoint_list[0]);
    EXPECT_EQ(local_subscriber_b, client_endpoint_list[1]);

    EXPECT_EQ(expected_client_endpoint_map_size, client_endpoint_list.size());
}

///
/// @brief Tests that del_client_endpoint correctly deletes local subscriber from the client endpoint list based on the
/// source endpoint parameter and does not affect any other local subcriber instances in the map
///
/// Expected:
/// - is_subscriber_a_deleted is equal to TRUE
/// - get_subscriber_a is equal to nullptr
/// - get_subscriber_b is equal to local_subscriber_b
/// - get_client_endpoint_count returns size equal to expected_client_endpoint_map_size
///
TEST_F(TxSubscribeClientEndpointTest, DelClientEndpointEndpointExists)
{
    const size_t expected_client_endpoint_map_size{1};

    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, local_subscriber_a));
    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_b, local_subscriber_b));

    // Expect that local subscriber a will be deleted from the client endpoint list
    bool is_subscriber_a_deleted = tx_subscribe_ptr->del_client_endpoint(src_endpoint_a);
    auto get_subscriber_a        = tx_subscribe_ptr->get_client_endpoint(src_endpoint_a);
    EXPECT_TRUE(is_subscriber_a_deleted);
    EXPECT_EQ(nullptr, get_subscriber_a);

    // Expect that local subscriber b still remains in the client endpoint list
    auto get_subscriber_b = tx_subscribe_ptr->get_client_endpoint(src_endpoint_b);
    EXPECT_EQ(local_subscriber_b, get_subscriber_b);

    EXPECT_EQ(expected_client_endpoint_map_size, tx_subscribe_ptr->get_client_endpoint_count());
}

///
/// @brief Tests that del_client_endpoint does not delete any local subscriber from the client endpoint list if the
/// source endpoint passed as parameter does not match any local subscriber instance
///
/// Expected:
/// - is_subscriber_a_deleted is equal to FALSE
/// - get_subscriber_a is equal to local_subscriber_a
/// - get_client_endpoint_count returns size equal to expected_client_endpoint_map_size
///
TEST_F(TxSubscribeClientEndpointTest, DelClientEndpointNotExisting)
{
    const size_t expected_client_endpoint_map_size{1};

    EXPECT_NO_THROW(tx_subscribe_ptr->add_client_endpoint(src_endpoint_a, local_subscriber_a));

    // Expect that local subscriber a still remains in the client endpoint list
    bool is_subscriber_a_deleted = tx_subscribe_ptr->del_client_endpoint(src_endpoint_b);
    auto get_subscriber_a        = tx_subscribe_ptr->get_client_endpoint(src_endpoint_a);
    EXPECT_FALSE(is_subscriber_a_deleted);
    EXPECT_EQ(local_subscriber_a, get_subscriber_a);

    EXPECT_EQ(expected_client_endpoint_map_size, tx_subscribe_ptr->get_client_endpoint_count());
}

class TxSubscribeAppNameTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        tx_subscribe_ptr = std::make_shared<tx_subscribe>();
        local_subscriber = std::make_shared<local_subscriber_s>();
    }
    virtual void TearDown() override
    {
    }
    std::shared_ptr<tx_subscribe> tx_subscribe_ptr;
    std::shared_ptr<local_subscriber_s> local_subscriber;
    const ara::core::String app_name_a{"application_a"};
    const ara::core::String app_name_b{"application_b"};
};

///
/// @brief Tests that add_app_name_in_list adds the app name to the client name list of the local subscriber provided if
/// the app name does not yet exist in the list
///
/// Expected:
/// - app_a_exists_in_list is equal to FALSE
/// - check_app_name_exists using app_name_a with local_subscriber is equal to TRUE
/// - app_b_exists_in_list is equal to FALSE
/// - check_app_name_exists using app_name_b with local_subscriber is equal to TRUE
/// - get_app_name_count with local_subscriber returns size equal to expected_client_name_list_size
///
TEST_F(TxSubscribeAppNameTest, AddAppNameInListNotExisting)
{
    const size_t expected_client_name_list_size{2};

    // Expect that application a is successfully added to the local subscriber client name list
    bool app_a_exists_in_list = tx_subscribe_ptr->add_app_name_in_list(local_subscriber, app_name_a);
    EXPECT_FALSE(app_a_exists_in_list);
    EXPECT_TRUE(tx_subscribe_ptr->check_app_name_exists(local_subscriber, app_name_a));

    // Expect that application b is successfully added to the local subscriber client name list
    bool app_b_exists_in_list = tx_subscribe_ptr->add_app_name_in_list(local_subscriber, app_name_b);
    EXPECT_FALSE(app_b_exists_in_list);
    EXPECT_TRUE(tx_subscribe_ptr->check_app_name_exists(local_subscriber, app_name_b));

    EXPECT_EQ(expected_client_name_list_size, tx_subscribe_ptr->get_app_name_count(local_subscriber));
}

///
/// @brief Tests that add_app_name_in_list does not add the app name to the client name list  of the local subscriber
/// provided if the app name already exists in the list
///
/// Expected:
/// - app_a_exists_in_list is equal to FALSE
/// - check_app_name_exists using app_name_a with local_subscriber is equal to TRUE
/// - app_a_exists_in_list is equal to TRUE
/// - check_app_name_exists using app_name_a with local_subscriber is equal to TRUE
/// - get_app_name_count with local_subscriber returns size equal to expected_client_name_list_size
///
TEST_F(TxSubscribeAppNameTest, AddAppNameInListExistingApp)
{
    const size_t expected_client_name_list_size{1};

    // Expect that application a is successfully added to the local subscriber client name list
    tx_subscribe_ptr->add_app_name_in_list(local_subscriber, app_name_a);

    // Expect that application a already exists and no duplicates are added to client name list
    bool app_a_exists_in_list = tx_subscribe_ptr->add_app_name_in_list(local_subscriber, app_name_a);
    EXPECT_TRUE(app_a_exists_in_list);
    EXPECT_TRUE(tx_subscribe_ptr->check_app_name_exists(local_subscriber, app_name_a));

    EXPECT_EQ(expected_client_name_list_size, tx_subscribe_ptr->get_app_name_count(local_subscriber));
}

///
/// @brief Tests that del_app_name_in_list does not delete any app name from the client name list of the local
/// subscriber if the app name provided does not exist in the list
///
/// Expected:
/// - app_a_exists_in_list is equal to FALSE
/// - app_b_is_deleted is equal to FALSE
/// - check_app_name_exists using app_name_a with local_subscriber is equal to TRUE
/// - get_app_name_count with local_subscriber returns size equal to expected_client_name_list_size
///
TEST_F(TxSubscribeAppNameTest, DelAppNameInListNotExisting)
{
    const size_t expected_client_name_list_size{1};

    // Expect that application a is successfully added to the local subscriber client name list
    tx_subscribe_ptr->add_app_name_in_list(local_subscriber, app_name_a);

    // Expect that application a remains in the client name list
    bool app_b_is_deleted = tx_subscribe_ptr->del_app_name_in_list(local_subscriber, app_name_b);
    EXPECT_FALSE(app_b_is_deleted);
    EXPECT_TRUE(tx_subscribe_ptr->check_app_name_exists(local_subscriber, app_name_a));

    EXPECT_EQ(expected_client_name_list_size, tx_subscribe_ptr->get_app_name_count(local_subscriber));
}

///
/// @brief Tests that del_app_name_in_list correctly deletes the app name from the client name list of the local
/// subscriber if the app name provided exists in the list
///
/// Expected:
/// - app_a_exists_in_list is equal to FALSE
/// - app_b_exists_in_list is equal to FALSE
/// - app_a_is_deleted is equal to TRUE
/// - check_app_name_exists using app_name_a with local_subscriber is equal to FALSE
/// - check_app_name_exists using app_name_b with local_subscriber is equal to TRUE
/// - get_app_name_count with local_subscriber returns size equal to expected_client_name_list_size
///
TEST_F(TxSubscribeAppNameTest, DelAppNameInListExistingApp)
{
    const size_t expected_client_name_list_size{1};

    // Expect that application a and b is successfully added to the local subscriber client name list
    tx_subscribe_ptr->add_app_name_in_list(local_subscriber, app_name_a);
    tx_subscribe_ptr->add_app_name_in_list(local_subscriber, app_name_b);

    // Expect that application a is deleted and application b remains in the client name list
    bool app_a_is_deleted = tx_subscribe_ptr->del_app_name_in_list(local_subscriber, app_name_a);
    EXPECT_TRUE(app_a_is_deleted);
    EXPECT_FALSE(tx_subscribe_ptr->check_app_name_exists(local_subscriber, app_name_a));
    EXPECT_TRUE(tx_subscribe_ptr->check_app_name_exists(local_subscriber, app_name_b));

    EXPECT_EQ(expected_client_name_list_size, tx_subscribe_ptr->get_app_name_count(local_subscriber));
}

class TxSubscribeTtlTimerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        tx_subscribe_ptr = std::make_shared<tx_subscribe>();
        m_tmr_thr_pool.set_max_size(3);
        is_timer_released = false;
        m_tmr_thr_pool.set_release_timer_thread_handler_stub([&]() { is_timer_released = true; });
        src_endpoint.ip_addr           = "192.168.1.30";
        src_endpoint.tcp_port          = 7000;
        src_endpoint.udp_port          = 3000;
        local_subscriber               = std::make_shared<local_subscriber_s>();
        local_subscriber->src_endpoint = src_endpoint;
        local_subscriber->state        = e_subscriber_state::SUBSCRIBED;
        tx_subscribe_ptr->add_client_endpoint(src_endpoint, local_subscriber);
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
    std::shared_ptr<tx_subscribe> tx_subscribe_ptr;
    bool is_timer_released;
    std::shared_ptr<local_subscriber_s> local_subscriber;
    source_endpoint_s src_endpoint;
};

///
/// @brief Tests that start_subscribe_ttl does not start the timer of local subscriber if the subscribe ttl set in the
/// tx_subscribe instance is equal to 0xFFFFFF
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - get_subscriber->timer_ptr is expired is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlEqualToMax)
{
    tx_subscribe_ptr->m_client_ttl.value = 0xFFFFFF;

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint));

    // Expect that no timers were started since ttl timer was equivalent to 0xFFFFFF
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
}

///
/// @brief Tests that start_subscribe_ttl does not start the timer of local subscriber in the client endpoint list since
/// endpoint passed as parameter does not match. Expect that no timers in the thread pool were retrieved and started.
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - get_subscriber->timer_ptr is expired is equal to TRUE
/// - all timers in timer thread pool is AVAILABLE and are not running
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlEndpointDoesNotExist)
{
    source_endpoint_s src_endpoint_b;
    src_endpoint_b.ip_addr  = "192.168.1.31";
    src_endpoint_b.tcp_port = 7001;
    src_endpoint_b.udp_port = 3001;

    tx_subscribe_ptr->m_client_ttl.value = 0x00000a;

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint_b));

    // Expect that timer of local subscriber instance in list was not affected and no timers were started
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
    for (size_t pool_itr = 0; pool_itr < m_tmr_thr_pool.m_pool_size; pool_itr++)
    {
        EXPECT_EQ(thread_state::E_AVAILABLE, m_tmr_thr_pool.m_timer_thread_pool[pool_itr]->m_state);
        EXPECT_FALSE(m_tmr_thr_pool.m_timer_thread_pool[pool_itr]->is_running());
    }
}

///
/// @brief Tests that start_subscribe_ttl does not start the timer of local subscriber since no more threads are
/// available from the timer thread pool
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - get_subscriber->timer_ptr is expired is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlNoAvailableTimer)
{
    tx_subscribe_ptr->m_client_ttl.value = 0x00000a;

    m_tmr_thr_pool.m_timer_thread_pool.clear();

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint));

    // Expect that no timers were started since no timers were available from timer thread pool
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
}

///
/// @brief Tests that start_subscribe_ttl starts the timer of local subscriber since there are timer threads available
/// from the timer thread pool and callback is invoked when timer expires
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - is_cbk_invoked is equal to TRUE
/// - get_subscriber->timer_ptr is expired is equal to TRUE
/// - get_subscriber->state is equal to UNSUBSCRIBED
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlTimerExpires)
{
    bool is_cbk_invoked{false};
    tx_subscribe_cbk_t tx_subscribe_cbk =
        [&is_cbk_invoked](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const source_endpoint_s&) {
            is_cbk_invoked = true;
        };
    tx_subscribe_ptr->set_tx_subscribe_callback(tx_subscribe_cbk);

    tx_subscribe_ptr->m_client_ttl.value = 0x000001;

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint));
    std::weak_ptr<timer_thread_impl> subscriber_timer_ptr = m_tmr_thr_pool.m_timer_thread_pool[0];

    while (subscriber_timer_ptr.lock()->is_running())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that callback was invoked and timer_ptr for subscriber was released
    // Expect that state of subscriber was also set to UNSUBSCRIBED
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_TRUE(is_cbk_invoked);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, get_subscriber->state);
}

///
/// @brief Tests that start_subscribe_ttl starts the timer of local subscriber since there are timer threads available
/// from the timer thread pool and callback is not invoked if timer expired but instance has already been destructed
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - is_cbk_invoked is equal to FALSE
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlInstanceDestructed)
{
    bool is_cbk_invoked{false};
    tx_subscribe_cbk_t tx_subscribe_cbk =
        [&is_cbk_invoked](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const source_endpoint_s&) {
            is_cbk_invoked = true;
        };
    tx_subscribe_ptr->set_tx_subscribe_callback(tx_subscribe_cbk);

    tx_subscribe_ptr->m_client_ttl.value = 0x000002;

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint));
    std::weak_ptr<timer_thread_impl> subscriber_timer_ptr = m_tmr_thr_pool.m_timer_thread_pool[0];
    subscriber_timer_ptr.lock()->set_stoppable_timer(false);
    tx_subscribe_ptr.reset();

    while (subscriber_timer_ptr.lock()->is_running())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that callback was not invoked
    EXPECT_FALSE(is_cbk_invoked);
    subscriber_timer_ptr.lock()->set_stoppable_timer(true);
}

///
/// @brief Tests that start_subscribe_ttl overwrites the expired timer assigned to the local subscriber with a valid
/// timer, then timer will be started.
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - get_subscriber->timer_ptr is expired is equal to FALSE
/// - get_subscriber->timer_ptr is running is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlExistingTimerIsExpired)
{
    tx_subscribe_ptr->m_client_ttl.value = 0x00000a;

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint));

    // Expect that expired timer of subscriber was overwritten with a valid timer and it is running
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    ASSERT_FALSE(get_subscriber->timer_ptr.expired());
    EXPECT_TRUE(get_subscriber->timer_ptr.lock()->is_running());
}

///
/// @brief Tests that start_subscribe_ttl starts the existing timer thread assigned to local subscriber if it is not
/// expired and is not running
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - is_timer_restarted is equal to FALSE
/// - get_subscriber->timer_ptr is expired is equal to FALSE
/// - get_subscriber->timer_ptr is running is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlExistingTimerIsNotRunning)
{
    tx_subscribe_ptr->m_client_ttl.value = 0x00000a;
    bool is_timer_restarted{false};

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    local_subscriber->timer_ptr                = timer_ptr;
    timer_ptr.lock()->set_restart_timer_handler_stub([&is_timer_restarted]() { is_timer_restarted = true; });

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint));

    // Expect that existing timer of subscriber has started running
    EXPECT_FALSE(is_timer_restarted);
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    ASSERT_FALSE(get_subscriber->timer_ptr.expired());
    EXPECT_TRUE(get_subscriber->timer_ptr.lock()->is_running());
}

///
/// @brief Tests that start_subscribe_ttl re-starts the existing timer thread assigned to local subscriber if it is not
/// expired and is currently running.
///
/// Expected:
/// - start_subscribe_ttl does not throw an exception
/// - is_timer_restarted is equal to TRUE
/// - get_subscriber->timer_ptr is expired is equal to FALSE
/// - get_subscriber->timer_ptr is running is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerTest, StartSubscribeTtlExistingTimerIsRunning)
{
    tx_subscribe_ptr->m_client_ttl.value = 0x00000a;
    bool is_timer_restarted{false};

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    local_subscriber->timer_ptr                = timer_ptr;
    timer_ptr.lock()->set_restart_timer_handler_stub([&is_timer_restarted]() { is_timer_restarted = true; });
    timer_ptr.lock()->set_timer(std::chrono::seconds(tx_subscribe_ptr->m_client_ttl.value));
    timer_ptr.lock()->start_timer([&]() { tx_subscribe_ptr->on_expiry_subscribe_ttl(src_endpoint); });

    EXPECT_NO_THROW(tx_subscribe_ptr->start_subscribe_ttl(src_endpoint));

    // Expect that existing timer of subscriber was restarted
    EXPECT_TRUE(is_timer_restarted);
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    ASSERT_FALSE(get_subscriber->timer_ptr.expired());
    EXPECT_TRUE(get_subscriber->timer_ptr.lock()->is_running());
}

///
/// @brief Tests that stop_subscribe_ttl does not stop timers of any existing local subscriber in the client endpoint
/// list if the source endpoint passed as parameter does not match any local subscriber instance
///
/// Expected:
/// - stop_subscribe_ttl does not throw an exception
/// - is_timer_stopped is equal to FALSE
/// - is_timer_released is equal to FALSE
/// - get_subscriber->timer_ptr is expired is equal to FALSE
///
TEST_F(TxSubscribeTtlTimerTest, StopSubscribeTtlEndpointDoesNotExist)
{
    source_endpoint_s src_endpoint_b;
    src_endpoint_b.ip_addr  = "192.168.1.31";
    src_endpoint_b.tcp_port = 7001;
    src_endpoint_b.udp_port = 3001;

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    bool is_timer_stopped{false};
    timer_ptr.lock()->set_stop_timer_handler_stub([&is_timer_stopped]() { is_timer_stopped = true; });
    local_subscriber->timer_ptr = timer_ptr;

    EXPECT_NO_THROW(tx_subscribe_ptr->stop_subscribe_ttl(src_endpoint_b));

    // Expect that stop handler is not invoked and timer_ptr of src_endpoint is not releaased
    EXPECT_FALSE(is_timer_stopped);
    EXPECT_FALSE(is_timer_released);
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_FALSE(get_subscriber->timer_ptr.expired());
}

///
/// @brief Tests that stop_subscribe_ttl stops the timer of the local subscriber instance which matches the source
/// endpoint passed as parameter and is released afterwards.
///
/// Expected:
/// - stop_subscribe_ttl does not throw an exception
/// - is_timer_stopped is equal to TRUE
/// - is_timer_released is equal to TRUE
/// - get_subscriber->timer_ptr is expired is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerTest, StopSubscribeTtlTimerNotExpired)
{
    tx_subscribe_ptr->m_client_ttl.value = 0x00000a;

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    bool is_timer_stopped{false};
    timer_ptr.lock()->set_stop_timer_handler_stub([&is_timer_stopped]() { is_timer_stopped = true; });
    local_subscriber->timer_ptr = timer_ptr;
    timer_ptr.lock()->set_timer(std::chrono::seconds(tx_subscribe_ptr->m_client_ttl.value));
    timer_ptr.lock()->start_timer([&]() { tx_subscribe_ptr->on_expiry_subscribe_ttl(src_endpoint); });

    EXPECT_NO_THROW(tx_subscribe_ptr->stop_subscribe_ttl(src_endpoint));

    // Expect that timer was stopped and released from local_subscriber
    EXPECT_TRUE(is_timer_stopped);
    EXPECT_TRUE(is_timer_released);
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
}

///
/// @brief Tests that stop_subscribe_ttl does not release the timer thread assigned to local subscriber instance if it
/// is expired.
///
/// Expected:
/// - stop_subscribe_ttl does not throw an exception
/// - is_timer_released is equal to FALSE
/// - get_subscriber->timer_ptr is expired is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerTest, StopSubscribeTtlTimerExpired)
{
    std::weak_ptr<timer_thread_impl> expired_weak_ptr;
    local_subscriber->timer_ptr = expired_weak_ptr;

    EXPECT_NO_THROW(tx_subscribe_ptr->stop_subscribe_ttl(src_endpoint));

    // Expect that src endpoint exists in client endpoint list but has an expired timer
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_FALSE(is_timer_released);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
}

class TxSubscribeTtlTimerExpiredTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        tx_subscribe_ptr = std::make_shared<tx_subscribe>();
        m_tmr_thr_pool.set_max_size(3);
        is_cbk_invoked = false;
        tx_subscribe_cbk_t tx_subscribe_cbk =
            [&](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, const source_endpoint_s&) {
                is_cbk_invoked = true;
            };
        tx_subscribe_ptr->set_tx_subscribe_callback(tx_subscribe_cbk);
        is_timer_released = false;
        m_tmr_thr_pool.set_release_timer_thread_handler_stub([&]() { is_timer_released = true; });
        src_endpoint.ip_addr           = "192.168.1.30";
        src_endpoint.tcp_port          = 7000;
        src_endpoint.udp_port          = 3000;
        local_subscriber               = std::make_shared<local_subscriber_s>();
        local_subscriber->src_endpoint = src_endpoint;
        local_subscriber->state        = e_subscriber_state::SUBSCRIBED;
        tx_subscribe_ptr->add_client_endpoint(src_endpoint, local_subscriber);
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
    std::shared_ptr<tx_subscribe> tx_subscribe_ptr;
    bool is_cbk_invoked, is_timer_released;
    std::shared_ptr<local_subscriber_s> local_subscriber;
    source_endpoint_s src_endpoint;
};

///
/// @brief Tests that on_expiry_subscribe_ttl does not affect any local subscriber instance in the client endpoint list
/// if the source endpoint passed as parameter does not match any subscribers. Callback is then invoked.
///
/// Expected:
/// - on_expiry_subscribe_ttl does not throw any exception
/// - is_timer_released is equal to FALSE
/// - get_subscriber->timer_ptr is expired is equal to FALSE
/// - get_subscriber->state is equal to SUBSCRIBED
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerExpiredTest, OnExpirySubscribeTtlEndpointDoesNotExist)
{
    source_endpoint_s src_endpoint_b;
    src_endpoint_b.ip_addr  = "192.168.1.31";
    src_endpoint_b.tcp_port = 7001;
    src_endpoint_b.udp_port = 3001;

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    local_subscriber->timer_ptr                = timer_ptr;

    EXPECT_NO_THROW(tx_subscribe_ptr->on_expiry_subscribe_ttl(src_endpoint_b));

    // Expect that client timer was not released and callback was invoked
    // Expect that subscriber state also remains unchanged
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_FALSE(is_timer_released);
    EXPECT_FALSE(get_subscriber->timer_ptr.expired());
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, get_subscriber->state);
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that on_expiry_subscribe_ttl does not release the timer thread of local subscriber instance if it is
/// expired. Callback is then invoked.
///
/// Expected:
/// - on_expiry_subscribe_ttl does not throw any exception
/// - is_timer_released is equal to FALSE
/// - get_subscriber->timer_ptr is expired is equal to TRUE
/// - get_subscriber->state is equal to UNSUBSCRIBED
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerExpiredTest, OnExpirySubscribeTtlTimerExpired)
{
    EXPECT_TRUE(local_subscriber->timer_ptr.expired());

    EXPECT_NO_THROW(tx_subscribe_ptr->on_expiry_subscribe_ttl(src_endpoint));

    // Expect that subscriber state changed to UNSUBSCRIBED and callback was invoked
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_FALSE(is_timer_released);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, get_subscriber->state);
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that on_expiry_subscribe_ttl releases the timer thread assigned to matching local subscriber instance.
/// Callback is then invoked.
///
/// Expected:
/// - on_expiry_subscribe_ttl does not throw any exception
/// - is_timer_released is equal to TRUE
/// - get_subscriber->timer_ptr is expired is equal to TRUE
/// - get_subscriber->state is equal to UNSUBSCRIBED
/// - is_cbk_invoked is equal to TRUE
///
TEST_F(TxSubscribeTtlTimerExpiredTest, OnExpirySubscribeTtlTimerNotExpired)
{
    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    local_subscriber->timer_ptr                = timer_ptr;

    EXPECT_NO_THROW(tx_subscribe_ptr->on_expiry_subscribe_ttl(src_endpoint));

    // Expect that subscriber state changed to UNSUBSCRIBED and callback was invoked
    // Also expect that timer ptr was released from client endpoint
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_TRUE(is_timer_released);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, get_subscriber->state);
    EXPECT_TRUE(is_cbk_invoked);
}

///
/// @brief Tests that on_expiry_subscribe_ttl releases the timer thread assigned to matching local subscriber instance.
/// Callback is not invoked since it is not set.
///
/// Expected:
/// - on_expiry_subscribe_ttl does not throw any exception
/// - is_timer_released is equal to TRUE
/// - get_subscriber->timer_ptr is expired is equal to TRUE
/// - get_subscriber->state is equal to UNSUBSCRIBED
/// - is_cbk_invoked is equal to FALSE
///
TEST_F(TxSubscribeTtlTimerExpiredTest, OnExpirySubscribeTtlCallbackIsNotSet)
{
    // unset tx_subscribe_callback
    tx_subscribe_ptr->set_tx_subscribe_callback(nullptr);

    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    local_subscriber->timer_ptr                = timer_ptr;

    EXPECT_NO_THROW(tx_subscribe_ptr->on_expiry_subscribe_ttl(src_endpoint));

    // Expect that subscriber state changed to UNSUBSCRIBED and callback was not invoked
    // Also expect that timer ptr was released from client endpoint
    auto get_subscriber = tx_subscribe_ptr->get_client_endpoint(src_endpoint);
    EXPECT_TRUE(is_timer_released);
    EXPECT_TRUE(get_subscriber->timer_ptr.expired());
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, get_subscriber->state);
    EXPECT_FALSE(is_cbk_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
