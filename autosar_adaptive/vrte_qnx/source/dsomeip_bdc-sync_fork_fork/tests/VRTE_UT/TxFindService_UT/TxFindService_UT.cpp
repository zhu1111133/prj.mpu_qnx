#include "gtest/gtest.h"

#define private public
#include "tx_find_service.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
thread_pool m_thr_pool;

namespace testing
{
class TxFindServiceTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_tx_find_service = std::make_shared<tx_find_service>();
    }
    virtual void TearDown() override
    {
        m_tx_find_service.reset();
    }

    std::shared_ptr<tx_find_service> m_tx_find_service;
};

///
/// @brief Tests that the set service_id in set_service_id() will be
///        retrieved when get_service_id() is invoked.
///
/// Expected:
/// - m_tx_find_service->get_service_id() is equal to service_id(0x0063)
///
TEST_F(TxFindServiceTest, GetServiceIdSet)
{
    // Initialize parameters
    const service_id_t service_id{0x0063};

    // Confirm that service_id was set to default value
    ASSERT_EQ(m_tx_find_service->get_service_id(), 0);

    // Execute test
    m_tx_find_service->set_service_id(service_id);

    EXPECT_EQ(m_tx_find_service->get_service_id(), service_id);
}

///
/// @brief Tests that the set instance_id in set_instance_id() will be
///        retrieved when get_instance_id() is invoked.
///
/// Expected:
/// - m_tx_find_service->get_instance_id() is equal to instance_id(0x8001)
///
TEST_F(TxFindServiceTest, GetInstanceIdSet)
{
    // Initialize parameters
    const instance_id_t instance_id{0x8001};

    // Confirm that instance_id was set to default value
    ASSERT_EQ(m_tx_find_service->get_instance_id(), 0);

    // Execute test
    m_tx_find_service->set_instance_id(instance_id);

    EXPECT_EQ(m_tx_find_service->get_instance_id(), instance_id);
}

///
/// @brief Tests that the set major_version in set_major_ver() will be
///        retrieved when get_major_ver() is invoked.
///
/// Expected:
/// - m_tx_find_service->get_major_ver() is equal to major(0x01)
///
TEST_F(TxFindServiceTest, GetMajorVerSet)
{
    // Initialize parameters
    const major_version_t major{0x01};

    // Confirm that major_version was set to default value
    ASSERT_EQ(m_tx_find_service->get_major_ver(), 0);

    // Execute test
    m_tx_find_service->set_major_ver(major);

    EXPECT_EQ(m_tx_find_service->get_major_ver(), major);
}

///
/// @brief Tests that the set minor_version in set_minor_ver() will be
///        retrieved when get_minor_ver() is invoked.
///
/// Expected:
/// - m_tx_find_service->get_minor_ver() is equal to minor(0x00000001)
///
TEST_F(TxFindServiceTest, GetMinorVerSet)
{
    // Initialize parameters
    const minor_version_t minor{0x00000001};

    // Confirm that minor_version was set to default value
    ASSERT_EQ(m_tx_find_service->get_minor_ver(), 0);

    // Execute test
    m_tx_find_service->set_minor_ver(minor);

    EXPECT_EQ(m_tx_find_service->get_minor_ver(), minor);
}

///
/// @brief Tests that the set sd_endpoint_cfg_list in set_sd_endpoint_cfg_list() will be
///        retrieved when get_sd_endpoint_cfg_list() is invoked.
///
/// Expected:
/// - Contents of the expected_endpoint_list and actual_endpoint_list are equal
///
TEST_F(TxFindServiceTest, GetSdEndpointCfgListSet)
{
    // Initialize parameters
    ara::core::Vector<service_discovery_config_s> expected_endpoint_list, actual_endpoint_list;

    service_discovery_config_s cfg;
    cfg.port                       = 117;
    cfg.src_ipv4_address           = "192.168.0.1";
    cfg.dst_ipv4_multicast_address = "255.255.255.254";
    cfg.network_mask               = "255.255.255.255";

    expected_endpoint_list.emplace_back(cfg);

    // Execute test
    m_tx_find_service->set_sd_endpoint_cfg_list(expected_endpoint_list);

    actual_endpoint_list = m_tx_find_service->get_sd_endpoint_list();

    // Check that actual_endpoint_list is not empty
    ASSERT_FALSE(actual_endpoint_list.empty());

    EXPECT_EQ(actual_endpoint_list[0].port, expected_endpoint_list[0].port);
    EXPECT_EQ(actual_endpoint_list[0].src_ipv4_address, expected_endpoint_list[0].src_ipv4_address);
    EXPECT_EQ(actual_endpoint_list[0].dst_ipv4_multicast_address, expected_endpoint_list[0].dst_ipv4_multicast_address);
    EXPECT_EQ(actual_endpoint_list[0].network_mask, expected_endpoint_list[0].network_mask);
}

///
/// @brief Tests that the set init_delay_min of m_state_handling_cfg
///        in set_state_handling_cfg() will be retrieved
///        when get_init_delay_min() is invoked.
///
/// Expected:
/// - actual_cfg.value is equal to value set
/// - actual_cfg.is_set is true
/// - actual_cfg.is_misconfig is false
///
TEST_F(TxFindServiceTest, GetInitDelayMinSet)
{
    // Initialize parameters
    state_handling_cfg_s expected_cfg;
    expected_cfg.init_delay_min.value  = 1;
    expected_cfg.init_delay_min.is_set = true;

    config_param_s<delay_t> actual_cfg;

    // Execute test
    m_tx_find_service->set_state_handling_cfg(expected_cfg);

    actual_cfg = m_tx_find_service->get_init_delay_min();

    EXPECT_EQ(actual_cfg.value, expected_cfg.init_delay_min.value);
    EXPECT_TRUE(actual_cfg.is_set);
    EXPECT_FALSE(actual_cfg.is_misconfig);
}

///
/// @brief Tests that the set init_delay_max of m_state_handling_cfg
///        in set_state_handling_cfg() will be retrieved
///        when get_init_delay_max() is invoked.
///
/// Expected:
/// - actual_cfg.value is equal to value set
/// - actual_cfg.is_set is true
/// - actual_cfg.is_misconfig is false
///
TEST_F(TxFindServiceTest, GetInitDelayMaxSet)
{
    // Initialize parameters
    state_handling_cfg_s expected_cfg;
    expected_cfg.init_delay_max.value  = 0xFFFFFFFF;
    expected_cfg.init_delay_max.is_set = true;

    config_param_s<delay_t> actual_cfg;

    // Execute test
    m_tx_find_service->set_state_handling_cfg(expected_cfg);

    actual_cfg = m_tx_find_service->get_init_delay_max();

    EXPECT_EQ(actual_cfg.value, expected_cfg.init_delay_max.value);
    EXPECT_TRUE(actual_cfg.is_set);
    EXPECT_FALSE(actual_cfg.is_misconfig);
}

///
/// @brief Tests that the set rep_base_delay of m_state_handling_cfg
///        in set_state_handling_cfg() will be retrieved
///        when get_rep_base_delay() is invoked.
///
/// Expected:
/// - actual_cfg.value is equal to value set
/// - actual_cfg.is_set is true
/// - actual_cfg.is_misconfig is false
///
TEST_F(TxFindServiceTest, GetRepBaseDelaySet)
{
    // Initialize parameters
    state_handling_cfg_s expected_cfg;
    expected_cfg.rep_base_delay.value  = 0xFFFFFFFF;
    expected_cfg.rep_base_delay.is_set = true;

    config_param_s<uint32_t> actual_cfg;

    // Execute test
    m_tx_find_service->set_state_handling_cfg(expected_cfg);

    actual_cfg = m_tx_find_service->get_rep_base_delay();

    EXPECT_EQ(actual_cfg.value, expected_cfg.rep_base_delay.value);
    EXPECT_TRUE(actual_cfg.is_set);
    EXPECT_FALSE(actual_cfg.is_misconfig);
}

///
/// @brief Tests that the set rep_max of m_state_handling_cfg
///        in set_state_handling_cfg() will be retrieved
///        when get_rep_max() is invoked.
///
/// Expected:
/// - actual_cfg.value is equal to value set
/// - actual_cfg.is_set is true
/// - actual_cfg.is_misconfig is false
///
TEST_F(TxFindServiceTest, GetRepMaxSet)
{
    // Initialize parameters
    state_handling_cfg_s expected_cfg;
    expected_cfg.rep_max.value  = 0xFF;
    expected_cfg.rep_max.is_set = true;

    config_param_s<uint8_t> actual_cfg;

    // Execute test
    m_tx_find_service->set_state_handling_cfg(expected_cfg);

    actual_cfg = m_tx_find_service->get_rep_max();

    EXPECT_EQ(actual_cfg.value, expected_cfg.rep_max.value);
    EXPECT_TRUE(actual_cfg.is_set);
    EXPECT_FALSE(actual_cfg.is_misconfig);
}

///
/// @brief Tests that the set m_find_ttl in set_find_ttl() will be retrieved
///        when get_find_ttl() is invoked.
///
/// Expected:
/// - actual_ttl.value is equal to value set
/// - actual_ttl.is_set is true
/// - actual_ttl.is_misconfig is false
///
TEST_F(TxFindServiceTest, GetFindTtlSet)
{
    // Initialize parameters
    config_param_s<ttl_t> expected_ttl, actual_ttl;
    expected_ttl.value  = 0xFFFFFFFF;
    expected_ttl.is_set = true;

    // Execute test
    m_tx_find_service->set_find_ttl(expected_ttl);

    actual_ttl = m_tx_find_service->get_find_ttl();

    EXPECT_EQ(actual_ttl.value, expected_ttl.value);
    EXPECT_TRUE(actual_ttl.is_set);
    EXPECT_FALSE(actual_ttl.is_misconfig);
}

///
/// @brief Tests that the set m_server_endpoint in set_server_endpoint() will be retrieved
///        when get_server_endpoint() is invoked.
///
/// Expected:
/// - actual_endpoint is equal to expected_endpoint
///
TEST_F(TxFindServiceTest, GetServerEndpointSet)
{
    // Initialize parameters
    ip_endpoint_t expected_endpoint, actual_endpoint;
    expected_endpoint = std::make_pair("192.168.10.11", 6000);

    // Execute test
    m_tx_find_service->set_server_endpoint(expected_endpoint);

    actual_endpoint = m_tx_find_service->get_server_endpoint();

    EXPECT_EQ(actual_endpoint, expected_endpoint);
}

///
/// @brief Tests that client is added on an empty m_client_name_list
///
/// Expected:
/// - get_client_count is equal to expected_client_count(1)
/// - client_one is added to m_client_name_list
///
TEST_F(TxFindServiceTest, AddToClientListListIsEmpty)
{
    // Initialize parameters
    const ara::core::String client_one{"client_one"};
    const size_t expected_client_count{1};

    // Confirm that m_client_name_list is empty
    ASSERT_EQ(m_tx_find_service->get_client_count(), 0);

    // Execute test
    m_tx_find_service->add_to_client_list(client_one);

    ASSERT_EQ(m_tx_find_service->get_client_count(), expected_client_count);
    EXPECT_EQ(m_tx_find_service->get_client_list()[0], client_one);
}

///
/// @brief Tests that client is added on a non-empty m_client_name_list
///
/// Expected:
/// - get_client_count is equal to expected_client_count(1)
/// - client_one is added to m_client_name_list
///
TEST_F(TxFindServiceTest, AddToClientListListIsNotEmpty)
{
    // Initialize parameters
    const ara::core::String client_one{"client_one"}, client_two{"client_two"};
    const size_t expected_client_count{2}, initial_client_count{1};

    // Insert element to m_client_name_list
    m_tx_find_service->m_client_name_list.emplace_back(client_one);

    // Confirm that m_client_name_list is not empty
    ASSERT_EQ(m_tx_find_service->get_client_count(), initial_client_count);

    // Execute test
    m_tx_find_service->add_to_client_list(client_two);

    ASSERT_EQ(m_tx_find_service->get_client_count(), expected_client_count);
    EXPECT_EQ(m_tx_find_service->get_client_list()[0], client_one);
    EXPECT_EQ(m_tx_find_service->get_client_list()[1], client_two);
}

///
/// @brief Tests that client is not added to m_client_name_list when client
///        already exists
///
/// Expected:
/// - get_client_count is equal to expected_client_count(1)
/// - client_one is not re-added to m_client_name_list
///
TEST_F(TxFindServiceTest, AddToClientListClientAlreadyInList)
{
    // Initialize parameters
    const ara::core::String client_one{"client_one"};
    const size_t expected_client_count{1};

    // Insert element to m_client_name_list
    m_tx_find_service->m_client_name_list.emplace_back(client_one);

    // Confirm that m_client_name_list is not empty
    ASSERT_EQ(m_tx_find_service->get_client_count(), expected_client_count);

    // Execute test
    m_tx_find_service->add_to_client_list(client_one);

    ASSERT_EQ(m_tx_find_service->get_client_count(), expected_client_count);
    EXPECT_EQ(m_tx_find_service->get_client_list()[0], client_one);
}

///
/// @brief Tests deletion of client from an empty m_client_name_list
///
/// Expected:
/// - del_from_client_list() returns false
///
TEST_F(TxFindServiceTest, DelFromClientListListIsEmpty)
{
    // Initialize parameters
    const ara::core::String client_one{"client_one"};

    // Confirm that m_client_name_list is empty
    ASSERT_EQ(m_tx_find_service->get_client_count(), 0);

    // Execute test
    EXPECT_FALSE(m_tx_find_service->del_from_client_list(client_one));
}

///
/// @brief Tests deletion of client from m_client_name_list
///
/// Expected:
/// - del_from_client_list() returns true
/// - get_client_count() is equal to 0
///
TEST_F(TxFindServiceTest, DelFromClientListListIsNotEmpty)
{
    // Initialize parameters
    const ara::core::String client_one{"client_one"};
    const size_t expected_client_count{0}, initial_client_count{1};

    // Insert element to m_client_name_list
    m_tx_find_service->m_client_name_list.emplace_back(client_one);

    // Confirm that m_client_name_list is not empty
    ASSERT_EQ(m_tx_find_service->get_client_count(), initial_client_count);

    // Execute test
    EXPECT_TRUE(m_tx_find_service->del_from_client_list(client_one));
    EXPECT_EQ(m_tx_find_service->get_client_count(), expected_client_count);
}

///
/// @brief Tests deletion of non-existing client from m_client_name_list
///
/// Expected:
/// - del_from_client_list() returns false
/// - get_client_count() is equal to 1
///
TEST_F(TxFindServiceTest, DelFromClientListClientNotExisting)
{
    // Initialize parameters
    const ara::core::String client_one{"client_one"}, client_two{"client_two"};
    const size_t expected_client_count{1};

    // Insert element to m_client_name_list
    m_tx_find_service->m_client_name_list.emplace_back(client_one);

    // Confirm that m_client_name_list is not empty
    ASSERT_EQ(m_tx_find_service->get_client_count(), expected_client_count);

    // Execute test
    EXPECT_FALSE(m_tx_find_service->del_from_client_list(client_two));
    ASSERT_EQ(m_tx_find_service->get_client_count(), expected_client_count);
}

class TxFindServiceStateMachineTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_service_id  = 0x0063;
        m_instance_id = 0x8001;
        m_major       = 0x01;
        m_minor       = 0x00000001;

        m_tx_find_service = std::make_shared<tx_find_service>(m_service_id, m_instance_id, m_major, m_minor);

        // Initialize member variables
        m_tx_find_service->m_state_handling_cfg.init_delay_min.value  = 10;
        m_tx_find_service->m_state_handling_cfg.init_delay_max.value  = 50;
        m_tx_find_service->m_state_handling_cfg.init_delay_min.is_set = true;
        m_tx_find_service->m_state_handling_cfg.init_delay_max.is_set = true;
        m_tx_find_service->m_state_handling_cfg.rep_base_delay.value  = 10;
        m_tx_find_service->m_state_handling_cfg.rep_max.value         = 5;
        m_tx_find_service->m_find_ttl.value                           = 1;
        m_tx_find_service->m_find_ttl.is_set                          = true;
    }
    virtual void TearDown() override
    {
        if (!m_thr_pool.is_empty())
        {
            m_thr_pool.stop();
        }

        while (!(m_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        m_thr_pool.reset_pool_size();

        m_tx_find_service.reset();
    }

    std::shared_ptr<tx_find_service> m_tx_find_service;

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major;
    minor_version_t m_minor;
};

///
/// @brief Tests that state_machine() thread can be started
///
/// Expected:
/// - find_service_cbk_invoked is true
//  - find_ttl_expire_cbk_invoked is true
///
TEST_F(TxFindServiceStateMachineTest, StartFindService)
{
    // Initialize assertion variables
    bool find_service_cbk_invoked{false};
    bool find_ttl_expire_cbk_invoked{false};

    // Register m_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_service_cbk_invoked = true;
        });

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_ttl_expire_cbk_invoked = true;
        });

    // Initialize thread pool size
    m_thr_pool.set_max_size(1);

    // Execute tests
    m_tx_find_service->start_find_service();

    // Wait for state_machine() thread to finish execution
    for (auto& thr : m_thr_pool.m_thread_pool)
    {
        while (thr->m_running.load(std::memory_order_acquire))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    EXPECT_TRUE(find_service_cbk_invoked);
    EXPECT_TRUE(find_ttl_expire_cbk_invoked);
}

///
/// @brief Tests that state_machine() thread will not be created
///        because there are no avaiable threads
///
/// Expected:
/// - m_thr_pool.is_empty() returns true
/// - find_service_cbk_invoked is true
//  - find_ttl_expire_cbk_invoked is true
///
TEST_F(TxFindServiceStateMachineTest, StartFindServiceNoThreadAvailable)
{
    // Initialize assertion variables
    bool find_service_cbk_invoked{false};
    bool find_ttl_expire_cbk_invoked{false};

    // Register m_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_service_cbk_invoked = true;
        });

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_ttl_expire_cbk_invoked = true;
        });

    // Execute tests
    m_tx_find_service->start_find_service();

    EXPECT_TRUE(m_thr_pool.is_empty());
    EXPECT_FALSE(find_service_cbk_invoked);
    EXPECT_FALSE(find_ttl_expire_cbk_invoked);
}

///
/// @brief Tests state_machine() when m_stop_state_machine is set to true
///
/// Expected:
/// - find_service_cbk_invoked is false
//  - find_ttl_expire_cbk_invoked is false
///
TEST_F(TxFindServiceStateMachineTest, StateMachineStopStateMachineFlagIsTrue)
{
    // Initialize assertion variables
    bool find_service_cbk_invoked{false};
    bool find_ttl_expire_cbk_invoked{false};

    // Register m_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_service_cbk_invoked = true;
        });

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_ttl_expire_cbk_invoked = true;
        });

    // Execute tests
    // Stop the state machine
    m_tx_find_service->stop_state_machine();

    m_tx_find_service->state_machine();

    EXPECT_FALSE(find_service_cbk_invoked);
    EXPECT_FALSE(find_ttl_expire_cbk_invoked);
}

///
/// @brief Tests state_machine() when m_stop_state_machine is set to false
///
/// Expected:
/// - find_service_cbk_invoked is false
//  - find_ttl_expire_cbk_invoked is false
///
TEST_F(TxFindServiceStateMachineTest, StateMachineStopStateMachineFlagIsFalse)
{
    // Initialize assertion variables
    bool find_service_cbk_invoked{false};
    bool find_ttl_expire_cbk_invoked{false};

    // Register m_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_service_cbk_invoked = true;
        });

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            find_ttl_expire_cbk_invoked = true;
        });

    // Execute tests
    // Start the state machine
    m_tx_find_service->resume_state_machine();

    m_tx_find_service->state_machine();

    EXPECT_TRUE(find_service_cbk_invoked);
    EXPECT_TRUE(find_ttl_expire_cbk_invoked);
    EXPECT_FALSE(m_tx_find_service->m_stop_state_machine_flag);

}

class TxFindServiceInitialWaitPhaseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_service_id  = 0x0063;
        m_instance_id = 0x8001;
        m_major       = 0x01;
        m_minor       = 0x00000001;

        m_tx_find_service = std::make_shared<tx_find_service>(m_service_id, m_instance_id, m_major, m_minor);

        // Initialize member variables
        m_tx_find_service->m_state_handling_cfg.init_delay_min.value  = 10;
        m_tx_find_service->m_state_handling_cfg.init_delay_max.value  = 100;
        m_tx_find_service->m_state_handling_cfg.init_delay_min.is_set = true;
        m_tx_find_service->m_state_handling_cfg.init_delay_max.is_set = true;
    }
    virtual void TearDown() override
    {
        m_tx_find_service.reset();
    }

    std::shared_ptr<tx_find_service> m_tx_find_service;

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major;
    minor_version_t m_minor;
};

///
/// @brief Tests initial_wait_phase when init_delay_max is greater than
///        init_delay_min
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxIsGreaterThanDelayMin)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool callback_invoked{false};

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked   = true;
            actual_service_id  = service_id;
            actual_instance_id = instance_id;
            actual_major       = major;
            actual_minor       = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
}

///
/// @brief Tests initial_wait_phase when init_delay_max is equal to
///        init_delay_min
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxIsEqualToDelayMin)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_state_handling_cfg.init_delay_min.value = 10;
    m_tx_find_service->m_state_handling_cfg.init_delay_max.value = 10;

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked   = true;
            actual_service_id  = service_id;
            actual_instance_id = instance_id;
            actual_major       = major;
            actual_minor       = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
}

///
/// @brief Tests initial_wait_phase when init_delay_max is less than
///        init_delay_min
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxIsLessThanDelayMin)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_state_handling_cfg.init_delay_min.value = 10;
    m_tx_find_service->m_state_handling_cfg.init_delay_max.value = 5;

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked   = true;
            actual_service_id  = service_id;
            actual_instance_id = instance_id;
            actual_major       = major;
            actual_minor       = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
}

///
/// @brief Tests initial_wait_phase when init_delay_max and init_delay_min
///        is 0
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseDelayIsZero)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_state_handling_cfg.init_delay_min.value = 0;
    m_tx_find_service->m_state_handling_cfg.init_delay_max.value = 0;

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked   = true;
            actual_service_id  = service_id;
            actual_instance_id = instance_id;
            actual_major       = major;
            actual_minor       = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
}

///
/// @brief Tests initial_wait_phase when init_delay_min is not set
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMinNotSet)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_state_handling_cfg.init_delay_min.is_set = false;

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests initial_wait_phase when init_delay_max is not set
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxNotSet)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_state_handling_cfg.init_delay_max.is_set = false;

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests initial_wait_phase when callback is not registered
///
/// Expected:
/// - no exception is thrown
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseCallbackNotRegistered)
{
    // Execute tests
    EXPECT_NO_THROW(m_tx_find_service->state_machine());
}

///
/// @brief Tests initial_wait_phase when m_stop_state_machine_flag is set to true
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(TxFindServiceInitialWaitPhaseTest, InitialWaitPhaseStopStateMachineFlagIsTrue)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Stop state machine
    m_tx_find_service->stop_find_service();

    m_tx_find_service->initial_wait_phase();

    EXPECT_TRUE(m_tx_find_service->m_stop_state_machine_flag);
    EXPECT_FALSE(callback_invoked);
}

class TxFindServiceRepetitionPhaseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_service_id  = 0x0063;
        m_instance_id = 0x8001;
        m_major       = 0x01;
        m_minor       = 0x00000001;

        m_tx_find_service = std::make_shared<tx_find_service>(m_service_id, m_instance_id, m_major, m_minor);

        // Initialize member variables
        m_tx_find_service->m_state_handling_cfg.rep_base_delay.value = 100;
        m_tx_find_service->m_state_handling_cfg.rep_max.value        = 3;
    }
    virtual void TearDown() override
    {
        m_tx_find_service.reset();
    }

    std::shared_ptr<tx_find_service> m_tx_find_service;

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major;
    minor_version_t m_minor;
};

///
/// @brief Tests repetition_phase when rep_base_delay and rep_max values
///        are set
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
/// - actual_invoke_count is equal to expected_invoke_count
///
TEST_F(TxFindServiceRepetitionPhaseTest, RepetitionPhase)
{
    // Initialize parameters
    const int expected_invoke_count{m_tx_find_service->m_state_handling_cfg.rep_max.value};
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool callback_invoked{false};
    int actual_invoke_count{0};

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked   = true;
            actual_service_id  = service_id;
            actual_instance_id = instance_id;
            actual_major       = major;
            actual_minor       = minor;
            actual_invoke_count += 1;
        });

    // Execute tests
    // Execute repetition_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
    EXPECT_EQ(actual_invoke_count, expected_invoke_count);
}

///
/// @brief Tests repetition_phase when rep_base_delay is 0
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(TxFindServiceRepetitionPhaseTest, RepetitionPhaseRepBaseDelayIsZero)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_state_handling_cfg.rep_base_delay.value = 0;

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Execute repetition_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests repetition_phase when rep_max is 0
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(TxFindServiceRepetitionPhaseTest, RepetitionPhaseRepMaxIsZero)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_state_handling_cfg.rep_max.value = 0;

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Execute repetition_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests repetition_phase when m_stop_state_machine_flag is set to true
///
/// Expected:
/// - m_stop_state_machine_flag is true
/// - callback_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
/// - actual_invoke_count is equal to expected_invoke_count
///
TEST_F(TxFindServiceRepetitionPhaseTest, RepetitionPhaseStopStateMachineFlagIsTrue)
{
    // Initialize parameters
    const int expected_invoke_count{1};
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool callback_invoked{false};
    int actual_invoke_count{0};

    // Register m_send_find_service_cbk
    m_tx_find_service->set_send_find_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked   = true;
            actual_service_id  = service_id;
            actual_instance_id = instance_id;
            actual_major       = major;
            actual_minor       = minor;
            actual_invoke_count += 1;
        });

    // Execute tests
    // Create thread for stopping state_machine
    std::thread stop_thread([&]() {
        while (actual_invoke_count < 1)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tx_find_service->find_service_seen();
    });

    // Execute repetition_phase() from state_machine()
    m_tx_find_service->state_machine();

    stop_thread.join();

    EXPECT_TRUE(m_tx_find_service->m_stop_state_machine_flag);
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
    EXPECT_GE(actual_invoke_count, expected_invoke_count);
}

///
/// @brief Tests repetition_phase when callback is not registered
///
/// Expected:
/// - no exception is thrown
///
TEST_F(TxFindServiceRepetitionPhaseTest, RepetitionPhaseCallbackNotRegistered)
{
    // Execute repetition_phase() from state_machine()
    EXPECT_NO_THROW(m_tx_find_service->state_machine());
}

class TxFindServiceMainPhaseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_service_id  = 0x0063;
        m_instance_id = 0x8001;
        m_major       = 0x01;
        m_minor       = 0x00000001;

        m_tx_find_service = std::make_shared<tx_find_service>(m_service_id, m_instance_id, m_major, m_minor);

        // Initialize member variables
        m_tx_find_service->m_find_ttl.value  = 1;
        m_tx_find_service->m_find_ttl.is_set = true;
    }
    virtual void TearDown() override
    {
        m_tx_find_service.reset();
    }

    std::shared_ptr<tx_find_service> m_tx_find_service;

    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major;
    minor_version_t m_minor;
};

///
/// @brief Tests main_phase when m_find_ttl is set and ttl value is not zero
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxFindServiceMainPhaseTest, MainPhase)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool callback_invoked{false};

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked   = true;
            actual_service_id  = service_id;
            actual_instance_id = instance_id;
            actual_major       = major;
            actual_minor       = minor;
        });

    // Execute tests
    // Execute main_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
}

///
/// @brief Tests main_phase when m_find_ttl is set and ttl value is 0xFFFFFF
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(TxFindServiceMainPhaseTest, MainPhaseTtlIsMax)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_find_ttl.value = 0xFFFFFF;

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Execute main_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests main_phase when m_find_ttl is not set
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(TxFindServiceMainPhaseTest, MainPhaseTtlNotSet)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Initialize member variables
    m_tx_find_service->m_find_ttl.is_set = false;

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Execute main_phase() from state_machine()
    m_tx_find_service->state_machine();

    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests main_phase when m_stop_state_machine_flag is set to true
///
/// Expected:
/// - callback_invoked is false
/// - actual_service_id is not equal to expected_service_id
/// - actual_instance_id is not equal to expected_instance_id
/// - actual_major is equal not to expected_major
/// - actual_minor is equal not to expected_minor
///
TEST_F(TxFindServiceMainPhaseTest, MainPhaseStopStateMachineFlagIsTrue)
{
    // Initialize parameters
    bool callback_invoked{false};

    // Register m_find_ttl_expire_cbk
    m_tx_find_service->set_find_ttl_expire_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            callback_invoked = true;
        });

    // Execute tests
    // Stop state machine
    m_tx_find_service->stop_find_service();

    m_tx_find_service->main_phase();

    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests main_phase when callback is not registered
///
/// Expected:
/// - no exception is thrown
///
TEST_F(TxFindServiceMainPhaseTest, MainPhaseCallbackNotRegistered)
{
    // Execute tests
    // Execute main_phase() from state_machine()
    EXPECT_NO_THROW(m_tx_find_service->state_machine());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
