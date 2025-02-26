#include "gtest/gtest.h"

#define private public
#include "tx_offer_service.h"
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
class TxOfferServiceTest : public ::testing::Test
{
protected:
    std::shared_ptr<tx_offer_service> m_tx_offer_service;
    virtual void SetUp() override
    {
        m_tx_offer_service = std::make_shared<tx_offer_service>();
    }
    virtual void TearDown() override
    {
        m_tx_offer_service.reset();
    }
};

///
/// @brief Tests constructor of tx_offer_service when valid values are passed
///
/// Expected:
/// - l_tx_offer_service->get_service_id() is equal to service_id(0x0063)
/// - l_tx_offer_service->get_instance_id() is equal to instance_id(0x8001)
/// - l_tx_offer_service->get_major_ver() is equal to major(0x01)
/// - l_tx_offer_service->get_minor_ver() is equal to minor(0x00000001)
/// - l_tx_offer_service->m_service_phase is equal to service_phse::INIT
/// - m_stop_state_machine_flag is false
///
TEST_F(TxOfferServiceTest, TxOfferServiceConstructorWithValidValues)
{
    // Initialize parameters
    const ara::core::String server_app_name{"sample_app_name"};
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};

    // Use local pointer for this test
    std::shared_ptr<tx_offer_service> l_tx_offer_service = nullptr;

    // Execute test
    l_tx_offer_service = std::make_shared<tx_offer_service>(server_app_name, service_id, instance_id, major, minor);

    EXPECT_EQ(l_tx_offer_service->get_server_app_name(), server_app_name);
    EXPECT_EQ(l_tx_offer_service->get_service_id(), service_id);
    EXPECT_EQ(l_tx_offer_service->get_instance_id(), instance_id);
    EXPECT_EQ(l_tx_offer_service->get_major_ver(), major);
    EXPECT_EQ(l_tx_offer_service->get_minor_ver(), minor);
    EXPECT_EQ(l_tx_offer_service->m_service_phase, service_phase::INIT);
    EXPECT_FALSE(l_tx_offer_service->m_stop_state_machine_flag);
}

///
/// @brief Tests that the set_server_app_name() executes correctly
/// when server_app_name is valid value
///
/// Expected:
/// - m_server_app_name is set correctly
///
TEST_F(TxOfferServiceTest, GetServerAppNameSet)
{
    // Initialize parameters
    const ara::core::String init_server_app_name{""};
    const ara::core::String server_app_name{"sample_app_name"};

    EXPECT_EQ(m_tx_offer_service->get_server_app_name(), init_server_app_name);

    // Execute test
    m_tx_offer_service->set_server_app_name(server_app_name);

    EXPECT_EQ(m_tx_offer_service->get_server_app_name(), server_app_name);
}

///
/// @brief Tests that the set_service_id() executes correctly
/// when service_id is valid value
///
/// Expected:
/// - m_service_id is set correctly
///
TEST_F(TxOfferServiceTest, GetServiceIdSet)
{
    // Initialize parameters
    const service_id_t init_service_id{0};
    const service_id_t service_id{0x0063};

    EXPECT_EQ(m_tx_offer_service->get_service_id(), init_service_id);

    // Execute test
    m_tx_offer_service->set_service_id(service_id);

    EXPECT_EQ(m_tx_offer_service->get_service_id(), service_id);
}

///
/// @brief Tests that the set instance_id in set_instance_id() will be
///        retrieved when get_instance_id() is invoked.
///
/// Expected:
/// - m_instance_id is set correctly
///
TEST_F(TxOfferServiceTest, GetInstanceIdSet)
{
    // Initialize parameters
    const instance_id_t init_instance_id{0};
    const instance_id_t instance_id{0x8001};

    EXPECT_EQ(m_tx_offer_service->get_instance_id(), init_instance_id);

    // Execute test
    m_tx_offer_service->set_instance_id(instance_id);

    EXPECT_EQ(m_tx_offer_service->get_instance_id(), instance_id);
}

///
/// @brief Tests that the set major_version in set_major_ver() will be
///        retrieved when get_major_ver() is invoked.
///
/// Expected:
/// - m_major_ver is set correctly
///
TEST_F(TxOfferServiceTest, GetMajorVerSet)
{
    // Initialize parameters
    const major_version_t init_major{0};
    const major_version_t major{0x01};

    EXPECT_EQ(m_tx_offer_service->get_major_ver(), init_major);

    // Execute test
    m_tx_offer_service->set_major_ver(major);

    EXPECT_EQ(m_tx_offer_service->get_major_ver(), major);
}

///
/// @brief Tests that the set minor_version in set_minor_ver() will be
///        retrieved when get_minor_ver() is invoked.
///
/// Expected:
/// - m_minor_ver is set correctly
///
TEST_F(TxOfferServiceTest, GetMinorVerSet)
{
    // Initialize parameters
    const minor_version_t init_minor{0};
    const minor_version_t minor{0x00000001};

    EXPECT_EQ(m_tx_offer_service->get_minor_ver(), init_minor);

    // Execute test
    m_tx_offer_service->set_minor_ver(minor);

    EXPECT_EQ(m_tx_offer_service->get_minor_ver(), minor);
}

///
/// @brief Tests that the set_service_phase() executes correctly
/// when phase is a valid value
///
/// Expected:
/// - m_service_phase is set correctly
///
TEST_F(TxOfferServiceTest, GetServicePhaseSet)
{
    // Initialize parameters
    const service_phase init_phase{service_phase::INIT};
    const service_phase phase{service_phase::INITIAL_WAIT};

    EXPECT_EQ(m_tx_offer_service->get_service_phase(), init_phase);

    // Execute test
    m_tx_offer_service->set_service_phase(phase);

    EXPECT_EQ(m_tx_offer_service->get_service_phase(), phase);
}

///
/// @brief Tests that the set_state_handling_cfg() executes correctly
/// when state_handling_cfg_s member values are valid
///
/// Expected:
/// - m_state_handling_cfg is set correctly
///
TEST_F(TxOfferServiceTest, GetStateHandlingCfgSet)
{
    // Initialize parameters
    state_handling_cfg_s initial_state_handling_cfg;
    state_handling_cfg_s state_handling_cfg;
    state_handling_cfg.init_delay_min.value        = 0x1;
    state_handling_cfg.init_delay_min.is_set       = true;
    state_handling_cfg.init_delay_min.is_misconfig = true;
    state_handling_cfg.init_delay_max.value        = 0x2;
    state_handling_cfg.init_delay_max.is_set       = true;
    state_handling_cfg.init_delay_max.is_misconfig = true;
    state_handling_cfg.rep_base_delay.value        = 0x3;
    state_handling_cfg.rep_base_delay.is_set       = true;
    state_handling_cfg.rep_base_delay.is_misconfig = true;
    state_handling_cfg.rep_max.value               = 0x4;
    state_handling_cfg.rep_max.is_set              = true;
    state_handling_cfg.rep_max.is_misconfig        = true;

    EXPECT_EQ(m_tx_offer_service->get_init_delay_min().value, initial_state_handling_cfg.init_delay_min.value);
    EXPECT_FALSE(m_tx_offer_service->get_init_delay_min().is_set);
    EXPECT_FALSE(m_tx_offer_service->get_init_delay_min().is_misconfig);
    EXPECT_EQ(m_tx_offer_service->get_init_delay_max().value, initial_state_handling_cfg.init_delay_max.value);
    EXPECT_FALSE(m_tx_offer_service->get_init_delay_max().is_set);
    EXPECT_FALSE(m_tx_offer_service->get_init_delay_max().is_misconfig);
    EXPECT_EQ(m_tx_offer_service->get_rep_base_delay().value, initial_state_handling_cfg.rep_base_delay.value);
    EXPECT_FALSE(m_tx_offer_service->get_rep_base_delay().is_set);
    EXPECT_FALSE(m_tx_offer_service->get_rep_base_delay().is_misconfig);
    EXPECT_EQ(m_tx_offer_service->get_rep_max().value, initial_state_handling_cfg.rep_max.value);
    EXPECT_FALSE(m_tx_offer_service->get_rep_max().is_set);
    EXPECT_FALSE(m_tx_offer_service->get_rep_max().is_misconfig);

    // Execute test
    m_tx_offer_service->set_state_handling_cfg(state_handling_cfg);

    EXPECT_EQ(m_tx_offer_service->get_init_delay_min().value, state_handling_cfg.init_delay_min.value);
    EXPECT_TRUE(m_tx_offer_service->get_init_delay_min().is_set);
    EXPECT_TRUE(m_tx_offer_service->get_init_delay_min().is_misconfig);
    EXPECT_EQ(m_tx_offer_service->get_init_delay_max().value, state_handling_cfg.init_delay_max.value);
    EXPECT_TRUE(m_tx_offer_service->get_init_delay_max().is_set);
    EXPECT_TRUE(m_tx_offer_service->get_init_delay_max().is_misconfig);
    EXPECT_EQ(m_tx_offer_service->get_rep_base_delay().value, state_handling_cfg.rep_base_delay.value);
    EXPECT_TRUE(m_tx_offer_service->get_rep_base_delay().is_set);
    EXPECT_TRUE(m_tx_offer_service->get_rep_base_delay().is_misconfig);
    EXPECT_EQ(m_tx_offer_service->get_rep_max().value, state_handling_cfg.rep_max.value);
    EXPECT_TRUE(m_tx_offer_service->get_rep_max().is_set);
    EXPECT_TRUE(m_tx_offer_service->get_rep_max().is_misconfig);
}

///
/// @brief Tests that the set_cyclic_delay() executes correctly
/// when config_param_s member values are valid
///
/// Expected:
/// - m_cyclic_delay is set correctly
///
TEST_F(TxOfferServiceTest, GetCyclicDelaySet)
{
    // Initialize parameters
    config_param_s<uint32_t> initial_delay_value;
    config_param_s<uint32_t> delay;
    delay.value        = 0x1;
    delay.is_set       = true;
    delay.is_misconfig = true;

    EXPECT_EQ(m_tx_offer_service->get_cyclic_delay().value, initial_delay_value.value);
    EXPECT_FALSE(m_tx_offer_service->get_cyclic_delay().is_set);
    EXPECT_FALSE(m_tx_offer_service->get_cyclic_delay().is_misconfig);

    // Execute test
    m_tx_offer_service->set_cyclic_delay(delay);

    EXPECT_EQ(m_tx_offer_service->get_cyclic_delay().value, delay.value);
    EXPECT_TRUE(m_tx_offer_service->get_cyclic_delay().is_set);
    EXPECT_TRUE(m_tx_offer_service->get_cyclic_delay().is_misconfig);
}

///
/// @brief Tests that the set_resp_delay_min() executes correctly
/// when config_param_s member values are valid
///
/// Expected:
/// - m_resp_delay_min is set correctly
///
TEST_F(TxOfferServiceTest, GetRespDelayMinSet)
{
    // Initialize parameters
    config_param_s<delay_t> initial_delay_min_value;
    config_param_s<delay_t> delay_min;
    delay_min.value        = 0x1;
    delay_min.is_set       = true;
    delay_min.is_misconfig = true;

    EXPECT_EQ(m_tx_offer_service->get_resp_delay_min().value, initial_delay_min_value.value);
    EXPECT_FALSE(m_tx_offer_service->get_resp_delay_min().is_set);
    EXPECT_FALSE(m_tx_offer_service->get_resp_delay_min().is_misconfig);

    // Execute test
    m_tx_offer_service->set_resp_delay_min(delay_min);

    EXPECT_EQ(m_tx_offer_service->get_resp_delay_min().value, delay_min.value);
    EXPECT_TRUE(m_tx_offer_service->get_resp_delay_min().is_set);
    EXPECT_TRUE(m_tx_offer_service->get_resp_delay_min().is_misconfig);
}

///
/// @brief Tests that the set_resp_delay_max() executes correctly
/// when config_param_s member values are valid
///
/// Expected:
/// - m_resp_delay_max is set correctly
///
TEST_F(TxOfferServiceTest, GetRespDelayMaxSet)
{
    // Initialize parameters
    config_param_s<delay_t> initial_delay_max_value;
    config_param_s<delay_t> delay_max;
    delay_max.value        = 0x1;
    delay_max.is_set       = true;
    delay_max.is_misconfig = true;

    EXPECT_EQ(m_tx_offer_service->get_resp_delay_max().value, initial_delay_max_value.value);
    EXPECT_FALSE(m_tx_offer_service->get_resp_delay_max().is_set);
    EXPECT_FALSE(m_tx_offer_service->get_resp_delay_max().is_misconfig);

    // Execute test
    m_tx_offer_service->set_resp_delay_max(delay_max);

    EXPECT_EQ(m_tx_offer_service->get_resp_delay_max().value, delay_max.value);
    EXPECT_TRUE(m_tx_offer_service->get_resp_delay_max().is_set);
    EXPECT_TRUE(m_tx_offer_service->get_resp_delay_max().is_misconfig);
}

///
/// @brief Tests that the set_sd_endpoint_cfg() executes correctly
/// when service_discovery_config_s member values are valid
///
/// Expected:
/// - m_sd_endpoing_cfg is set correctly
///
TEST_F(TxOfferServiceTest, GetSdEndpointCfgSet)
{
    // Initialize parameters
    const uint16_t initial_port_value{0};
    const ara::core::String initial_addr_value{""};
    service_discovery_config_s sd_endpoint_cfg;
    sd_endpoint_cfg.port                       = 0x2ac;
    sd_endpoint_cfg.src_ipv4_address           = "192.168.1.1";
    sd_endpoint_cfg.dst_ipv4_multicast_address = "255.255.255.1";

    EXPECT_EQ(m_tx_offer_service->get_sd_src_ipv4_addr(), initial_addr_value);
    EXPECT_EQ(m_tx_offer_service->get_sd_dst_ipv4_multicast_addr(), initial_addr_value);
    EXPECT_EQ(m_tx_offer_service->get_sd_port(), initial_port_value);

    // Execute test
    m_tx_offer_service->set_sd_endpoint_cfg(sd_endpoint_cfg);

    EXPECT_EQ(m_tx_offer_service->get_sd_src_ipv4_addr(), sd_endpoint_cfg.src_ipv4_address);
    EXPECT_EQ(m_tx_offer_service->get_sd_dst_ipv4_multicast_addr(), sd_endpoint_cfg.dst_ipv4_multicast_address);
    EXPECT_EQ(m_tx_offer_service->get_sd_port(), sd_endpoint_cfg.port);
}

///
/// @brief Tests that the set_eventgroup_list() executes correctly
/// when  eventgroup_list value is valid
///
/// Expected:
/// - m_eventgroup_list is set correctly
///
TEST_F(TxOfferServiceTest, GetEventGroupListSet)
{
    // Initialize parameters
    ara::core::Vector<eventgroup_id_t> initial_eventgroup_list_value;
    ara::core::Vector<eventgroup_id_t> eventgroup_list = {0x1, 0x2, 0x3, 0x4, 0x5};

    EXPECT_EQ(m_tx_offer_service->get_eventgroup_list(), initial_eventgroup_list_value);

    // Execute test
    m_tx_offer_service->set_eventgroup_list(eventgroup_list);

    EXPECT_EQ(m_tx_offer_service->get_eventgroup_list(), eventgroup_list);
}

class TxOfferServiceStateMachineTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_server_app_name = "sample_app_name";
        m_service_id      = 0x0063;
        m_instance_id     = 0x8001;
        m_major           = 0x01;
        m_minor           = 0x00000001;

        m_tx_offer_service = std::make_shared<tx_offer_service>(m_server_app_name,
                                                                m_service_id,
                                                                m_instance_id,
                                                                m_major,
                                                                m_minor);

        m_tx_offer_service->m_state_handling_cfg.init_delay_min.value  = 10;
        m_tx_offer_service->m_state_handling_cfg.init_delay_max.value  = 100;
        m_tx_offer_service->m_state_handling_cfg.init_delay_min.is_set = true;
        m_tx_offer_service->m_state_handling_cfg.init_delay_max.is_set = true;
        m_tx_offer_service->m_state_handling_cfg.rep_base_delay.value  = 1;
        m_tx_offer_service->m_state_handling_cfg.rep_max.value         = 5;
        m_tx_offer_service->m_cyclic_delay.value                       = 100;
        m_tx_offer_service->m_cyclic_delay.is_set                      = true;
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

        m_tx_offer_service.reset();
    }

    std::shared_ptr<tx_offer_service> m_tx_offer_service;

    ara::core::String m_server_app_name;
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major;
    minor_version_t m_minor;
};

///
/// @brief Tests that state_machine() thread can be started
///
/// Expected:
/// - offer_service_cbk_invoked is true
///
TEST_F(TxOfferServiceStateMachineTest, StartOfferService)
{
    // Initialize assertion variables
    bool offer_service_cbk_invoked{false};

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Initialize thread pool size
    m_thr_pool.set_max_size(1);

    // Execute tests
    m_tx_offer_service->start_offer_service();
    EXPECT_FALSE(m_thr_pool.m_thread_pool.empty());

    // Wait for state_machine() thread to finish execution
    while (m_tx_offer_service->get_service_phase() != service_phase::MAIN)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    m_tx_offer_service->stop_offer_service();

    // Confirm that callback is invoked
    EXPECT_TRUE(offer_service_cbk_invoked);
}

///
/// @brief Tests that state_machine() thread will not be created
///        because there are no avaiable threads
///
/// Expected:
/// - m_thr_pool is empty
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceStateMachineTest, StartOfferServiceNoThreadAvailable)
{
    // Initialize assertion variables
    bool offer_service_cbk_invoked{false};

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    m_tx_offer_service->start_offer_service();

    EXPECT_TRUE(m_thr_pool.is_empty());
    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests state_machine() when m_stop_state_machine is set to true
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceStateMachineTest, StateMachineStopStateMachineFlagIsTrue)
{
    // Initialize assertion variables
    bool offer_service_cbk_invoked{false};

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Set m_stop_state_machine_flag to true
    m_tx_offer_service->m_stop_state_machine_flag = true;

    // Execute tests
    m_tx_offer_service->state_machine();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests state_machine() when m_stop_state_machine is set to false
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceStateMachineTest, ChangeValueForStopStateMachineFlagToTrue)
{
    m_tx_offer_service->m_stop_state_machine_flag = true;


    m_tx_offer_service->resume_state_machine();
    
    EXPECT_FALSE(m_tx_offer_service->m_stop_state_machine_flag);

}

class TxOfferServiceInitialWaitPhaseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_server_app_name = "sample_app_name";
        m_service_id      = 0x0063;
        m_instance_id     = 0x8001;
        m_major           = 0x01;
        m_minor           = 0x00000001;

        m_tx_offer_service = std::make_shared<tx_offer_service>(m_server_app_name,
                                                                m_service_id,
                                                                m_instance_id,
                                                                m_major,
                                                                m_minor);

        m_tx_offer_service->m_state_handling_cfg.init_delay_min.is_set = true;
        m_tx_offer_service->m_state_handling_cfg.init_delay_max.is_set = true;
    }
    virtual void TearDown() override
    {
        m_tx_offer_service.reset();
    }

    std::shared_ptr<tx_offer_service> m_tx_offer_service;

    ara::core::String m_server_app_name;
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
/// - offer_service_cbk_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxIsGreaterThanDelayMin)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.init_delay_min.value = 10;
    m_tx_offer_service->m_state_handling_cfg.init_delay_max.value = 100;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            offer_service_cbk_invoked = true;
            actual_service_id         = service_id;
            actual_instance_id        = instance_id;
            actual_major              = major;
            actual_minor              = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_TRUE(offer_service_cbk_invoked);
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
/// - offer_service_cbk_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxIsEqualToDelayMin)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.init_delay_min.value = 10;
    m_tx_offer_service->m_state_handling_cfg.init_delay_max.value = 10;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            offer_service_cbk_invoked = true;
            actual_service_id         = service_id;
            actual_instance_id        = instance_id;
            actual_major              = major;
            actual_minor              = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_TRUE(offer_service_cbk_invoked);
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
/// - offer_service_cbk_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxIsLessThanDelayMin)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.init_delay_min.value = 100;
    m_tx_offer_service->m_state_handling_cfg.init_delay_max.value = 10;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            offer_service_cbk_invoked = true;
            actual_service_id         = service_id;
            actual_instance_id        = instance_id;
            actual_major              = major;
            actual_minor              = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_TRUE(offer_service_cbk_invoked);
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
/// - offer_service_cbk_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseDelayIsZero)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.init_delay_min.value = 0;
    m_tx_offer_service->m_state_handling_cfg.init_delay_max.value = 0;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            offer_service_cbk_invoked = true;
            actual_service_id         = service_id;
            actual_instance_id        = instance_id;
            actual_major              = major;
            actual_minor              = minor;
        });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_TRUE(offer_service_cbk_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
}

///
/// @brief Tests initial_wait_phase when init_delay_min is not set
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMinNotSet)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.init_delay_min.is_set = false;
    m_tx_offer_service->m_state_handling_cfg.init_delay_max.value  = 100;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests initial_wait_phase when init_delay_max is not set
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseDelayMaxNotSet)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.init_delay_min.value  = 10;
    m_tx_offer_service->m_state_handling_cfg.init_delay_max.is_set = false;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Execute initial_wait_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests initial_wait_phase when callback is not registered
///
/// Expected:
/// - no exception is thrown
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseCallbackNotRegistered)
{
    // Execute tests
    EXPECT_NO_THROW(m_tx_offer_service->state_machine());
}

///
/// @brief Tests initial_wait_phase when m_stop_state_machine_flag is set to true
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceInitialWaitPhaseTest, InitialWaitPhaseStopStateMachineFlagIsTrue)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Stop state machine
    m_tx_offer_service->stop_offer_service();

    m_tx_offer_service->initial_wait_phase();

    EXPECT_TRUE(m_tx_offer_service->m_stop_state_machine_flag);
    EXPECT_FALSE(offer_service_cbk_invoked);
}

class TxOfferServiceRepetitionPhaseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_server_app_name = "sample_app_name";
        m_service_id      = 0x0063;
        m_instance_id     = 0x8001;
        m_major           = 0x01;
        m_minor           = 0x00000001;

        m_tx_offer_service = std::make_shared<tx_offer_service>(m_server_app_name,
                                                                m_service_id,
                                                                m_instance_id,
                                                                m_major,
                                                                m_minor);

        m_tx_offer_service->m_state_handling_cfg.rep_base_delay.value = 100;
        m_tx_offer_service->m_state_handling_cfg.rep_max.value        = 3;
    }
    virtual void TearDown() override
    {
        m_tx_offer_service.reset();
    }

    std::shared_ptr<tx_offer_service> m_tx_offer_service;

    ara::core::String m_server_app_name;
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
/// - offer_service_cbk_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
/// - actual_invoke_count is equal to expected_invoke_count
///
TEST_F(TxOfferServiceRepetitionPhaseTest, RepetitionPhase)
{
    // Initialize parameters
    const int expected_invoke_count{m_tx_offer_service->m_state_handling_cfg.rep_max.value};
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool offer_service_cbk_invoked{false};
    int actual_invoke_count{0};

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            offer_service_cbk_invoked = true;
            actual_service_id         = service_id;
            actual_instance_id        = instance_id;
            actual_major              = major;
            actual_minor              = minor;
            actual_invoke_count += 1;
        });

    // Execute tests
    // Execute repetition_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_TRUE(offer_service_cbk_invoked);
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
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceRepetitionPhaseTest, RepetitionPhaseRepBaseDelayIsZero)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.rep_base_delay.value = 0;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Execute repetition_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests repetition_phase when rep_max is 0
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceRepetitionPhaseTest, RepetitionPhaseRepMaxIsZero)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_state_handling_cfg.rep_max.value = 0;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Execute repetition_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests repetition_phase when m_stop_state_machine_flag is set to true
///
/// Expected:
/// - m_stop_state_machine_flag is true
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceRepetitionPhaseTest, RepetitionPhaseStopStateMachineFlagIsTrue)
{
    // Initialize parameters
    int offer_service_cbk_invoked_count {0};

    // Create thread to stop state machine
    std::thread stop_thread([&]() {
        while (offer_service_cbk_invoked_count < 1)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tx_offer_service->stop_offer_service();
    });

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked_count++; });

    // Execute tests
    // Execute repetition_phase() from state_machine()
    m_tx_offer_service->state_machine();

    stop_thread.join();

    EXPECT_TRUE(m_tx_offer_service->m_stop_state_machine_flag);
    EXPECT_GE(offer_service_cbk_invoked_count, 1);
}

///
/// @brief Tests repetition_phase when callback is not registered
///
/// Expected:
/// - no exception is thrown
///
TEST_F(TxOfferServiceRepetitionPhaseTest, RepetitionPhaseCallbackNotRegistered)
{
    // Execute repetition_phase() from state_machine()
    EXPECT_NO_THROW(m_tx_offer_service->state_machine());
}

class TxOfferServiceMainPhaseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_server_app_name = "sample_app_name";
        m_service_id      = 0x0063;
        m_instance_id     = 0x8001;
        m_major           = 0x01;
        m_minor           = 0x00000001;

        m_tx_offer_service = std::make_shared<tx_offer_service>(m_server_app_name,
                                                                m_service_id,
                                                                m_instance_id,
                                                                m_major,
                                                                m_minor);

        m_tx_offer_service->m_cyclic_delay.value  = 100;
        m_tx_offer_service->m_cyclic_delay.is_set = true;
    }
    virtual void TearDown() override
    {
        m_tx_offer_service.reset();
    }

    std::shared_ptr<tx_offer_service> m_tx_offer_service;

    ara::core::String m_server_app_name;
    service_id_t m_service_id;
    instance_id_t m_instance_id;
    major_version_t m_major;
    minor_version_t m_minor;
};

///
/// @brief Tests main_phase when m_cyclic_delay
///
/// Expected:
/// - offer_service_cbk_invoked is true
/// - actual_service_id is equal to expected_service_id
/// - actual_instance_id is equal to expected_instance_id
/// - actual_major is equal to expected_major
/// - actual_minor is equal to expected_minor
///
TEST_F(TxOfferServiceMainPhaseTest, MainPhase)
{
    // Initialize parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    minor_version_t actual_minor{0};
    bool offer_service_cbk_invoked{false};

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major, minor_version_t minor) {
            offer_service_cbk_invoked = true;
            actual_service_id         = service_id;
            actual_instance_id        = instance_id;
            actual_major              = major;
            actual_minor              = minor;
        });

    // Execute tests
    // Create thread for stopping state_machine
    std::thread stop_thread([&]() {
        while (!offer_service_cbk_invoked)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tx_offer_service->stop_offer_service();
    });

    // Execute main_phase() from state_machine()
    m_tx_offer_service->state_machine();

    stop_thread.join();

    EXPECT_TRUE(offer_service_cbk_invoked);
    EXPECT_EQ(actual_service_id, m_service_id);
    EXPECT_EQ(actual_instance_id, m_instance_id);
    EXPECT_EQ(actual_major, m_major);
    EXPECT_EQ(actual_minor, m_minor);
}

///
/// @brief Tests main_phase when m_cyclic_delay is set to 0
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceMainPhaseTest, MainPhaseCyclicDelayIsZero)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_cyclic_delay.value = 0;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Execute main_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests main_phase when m_cyclic_delay is not set
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceMainPhaseTest, MainPhaseCyclicDelayNotSet)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Initialize member variables
    m_tx_offer_service->m_cyclic_delay.is_set = false;

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Execute main_phase() from state_machine()
    m_tx_offer_service->state_machine();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests main_phase when m_stop_state_machine_flag is set to true
///
/// Expected:
/// - offer_service_cbk_invoked is false
///
TEST_F(TxOfferServiceMainPhaseTest, MainPhaseStopStateMachineFlagIsTrue)
{
    // Initialize parameters
    bool offer_service_cbk_invoked{false};

    // Register m_offer_service_cbk
    m_tx_offer_service->set_send_offer_service_cbk(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { offer_service_cbk_invoked = true; });

    // Execute tests
    // Stop state machine
    m_tx_offer_service->stop_offer_service();

    m_tx_offer_service->main_phase();

    EXPECT_FALSE(offer_service_cbk_invoked);
}

///
/// @brief Tests main_phase when callback is not registered
///
/// Expected:
/// - no exception is thrown
///
TEST_F(TxOfferServiceMainPhaseTest, MainPhaseCallbackNotRegistered)
{
    // Create thread to stop state machine
    std::thread stop_thread([&]() {
        while (m_tx_offer_service->get_service_phase() != service_phase::MAIN)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tx_offer_service->stop_offer_service();
    });

    // Execute tests
    // Execute main_phase() from state_machine()
    EXPECT_NO_THROW(m_tx_offer_service->state_machine());

    stop_thread.join();

    EXPECT_TRUE(m_tx_offer_service->m_stop_state_machine_flag);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
