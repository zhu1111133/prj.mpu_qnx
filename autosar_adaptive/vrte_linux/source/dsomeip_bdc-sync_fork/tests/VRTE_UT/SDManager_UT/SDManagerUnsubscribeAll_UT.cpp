#include "gtest/gtest.h"

#define private public
#include "service_discovery_manager.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{

bool sd_map_handler::is_del_tx_subs_invoked;
bool rx_subscribe::return_non_zero;

namespace testing
{
class SDMTxUnsubscribeTest : public ::testing::TestWithParam<std::tuple<int, bool, bool, bool>>
{
protected:
    service_discovery_manager& m_sdm = service_discovery_manager::get();
};

/**
 * \test Tests the behavior of tx_unsubscribe_all()
 * 
 * Expected:
 * - sd_map_handler::del_tx_subscribe() is invoked
 * - stop_flag is set to true
 * - is_retry_subscribe_running is set to false
 *
 */
TEST_P(SDMTxUnsubscribeTest, TestUnsubscribeAll)
{
    const bool is_subs_list_empty   = std::get<1>(GetParam());
    const bool is_client_list_empty = std::get<2>(GetParam());
    const bool is_running           = std::get<3>(GetParam());

    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;
    if (!is_subs_list_empty)
    {
        std::shared_ptr<tx_subscribe> tx_subscribe_ptr = std::make_shared<tx_subscribe>();
        if (!is_client_list_empty)
        {
            std::shared_ptr<local_subscriber_s> client_endpoint_ptr = std::make_shared<local_subscriber_s>();
            client_endpoint_ptr->is_retry_subscribe_running         = is_running;
            client_endpoint_ptr->stop_flag                          = false;
            tx_subscribe_ptr->m_client_endpoint_list.emplace_back(client_endpoint_ptr);
        }
        tx_subscribe_list.emplace_back(tx_subscribe_ptr);
    }

    // Initialize flag for sd_map_handler::del_tx_subscribe() for assertion
    sd_map_handler::is_del_tx_subs_invoked = false;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.tx_unsubscribe_all(tx_subscribe_list));
    if (is_subs_list_empty)
    {
        // sd_map_handler::del_tx_subscribe() should not be invoked when tx_subscribe_list is empty
        EXPECT_FALSE(sd_map_handler::is_del_tx_subs_invoked);
    }
    else if (is_client_list_empty || (!is_running))
    {
        EXPECT_TRUE(sd_map_handler::is_del_tx_subs_invoked);
    }
    else if (is_running)
    {
        // sd_map_handler::del_tx_subscribe() should be invoked,
        // stop_flag should be set to true
        // is_retry_subscribe_running should be set to false
        // when is_retry_subscribe_running flag is (previously) set to true
        EXPECT_TRUE(sd_map_handler::is_del_tx_subs_invoked);
        EXPECT_TRUE(tx_subscribe_list[0]->m_client_endpoint_list[0]->stop_flag);
        EXPECT_FALSE(tx_subscribe_list[0]->m_client_endpoint_list[0]->is_retry_subscribe_running);
    }
    else
    {
        ADD_FAILURE();
    }
}

/**
 * @brief Tests the behavior of service_discovery_manager::tx_unsubscribe_all() when:
 *
 * 0. Specified tx subscribe list is empty
 * 1. Specified client endpoint list is empty
 * 2. Retry subscribe is running
 * 3. Retry subscribe is not running
 *
 * Test parameters:
 * - test_index              Test index to determine test name
 * - is_subs_list_empty      Flag to determine whether subscribe list is empty or not
 * - is_client_list_empty    Flag to determine whether client subscribe list is empty or not
 * - is_running              Flag to determine whether retry subscribe thread is running or not
 *
 */
INSTANTIATE_TEST_SUITE_P(
    Normal,
    SDMTxUnsubscribeTest,
    ::testing::Values(
        std::make_tuple(0, true, true, true),
        std::make_tuple(1, false, true, false),
        std::make_tuple(2, false, false, true),
        std::make_tuple(3, false, false, false)),
    [](const ::testing::TestParamInfo<SDMTxUnsubscribeTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("EmptyTxSubsList");
        testcase_str.push_back("EmptyEndpointList");
        testcase_str.push_back("RetryIsRunning");
        testcase_str.push_back("RetryIsNotRunning");
        return testcase_str[std::get<0>(info.param)];
    });

class SDMRxUnsubscribeTest : public ::testing::TestWithParam<std::tuple<int, bool, bool, bool, bool>>
{
protected:
    service_discovery_manager& m_sdm = service_discovery_manager::get();
};

/**
 * \test Tests the behavior of rx_unsubscribe_all()
 * 
 * Expected:
 * - No Exception occurs in Test Execution
 * - Subscribe Callback is invoked when link is down, 
 *   callback is set and client subscribers is not empty
 *
 */
TEST_P(SDMRxUnsubscribeTest, TestUnsubscribeAll)
{
    const bool is_subs_list_empty   = std::get<1>(GetParam());
    const bool is_client_list_empty = std::get<2>(GetParam());
    const bool is_link_down         = std::get<3>(GetParam());
    const bool is_cbk_set           = std::get<4>(GetParam());
    bool is_subscribe_cbk_invoked{false};

    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_subscribe_list;

    if (!is_subs_list_empty)
    {
        std::shared_ptr<rx_subscribe> rx_subscribe_ptr = std::make_shared<rx_subscribe>();
        if (!is_client_list_empty)
        {
            std::shared_ptr<remote_subscriber_s> remote_subscriber_ptr = std::make_shared<remote_subscriber_s>();
            rx_subscribe_ptr->m_clients_list.emplace_back(remote_subscriber_ptr);

            // reuse is_link_down flag for get_client_count:
            // get_client_count != 0 and is_link_down = false
            // get_client_count == 0 and is_link_down = true
            rx_subscribe::return_non_zero = (!is_link_down);

            m_sdm.m_lg_server_subscribe_cbk = nullptr;
            if (is_cbk_set)
            {
                lg_server_subscription_cbk_t subs_cbk;
                subs_cbk = [&is_subscribe_cbk_invoked](service_id_t,
                                                       instance_id_t,
                                                       eventgroup_id_t,
                                                       major_version_t,
                                                       bool,
                                                       bool,
                                                       option_arr_t&,
                                                       bool,
                                                       bool) { is_subscribe_cbk_invoked = true; };

                m_sdm.m_lg_server_subscribe_cbk = subs_cbk;
            }
        }
        rx_subscribe_list.emplace_back(rx_subscribe_ptr);
    }

    // Perform Test
    EXPECT_NO_THROW(m_sdm.rx_unsubscribe_all(rx_subscribe_list, is_link_down));
    EXPECT_TRUE(is_subscribe_cbk_invoked == (is_link_down && is_cbk_set && (!is_client_list_empty)));
}

/**
 * \test Tests the behavior of service_discovery_manager::tx_unsubscribe_all() when:
 *
 * 0. Specified rx subscribe list is empty
 * 1. Specified clients list is empty
 * 2. Linked up and clients list has multiple instance
 * 3. Linked down, clients list has one matched instance, and callback is set
 * 4. Linked down, clients list has one matched instance, and callback is not set
 *
 * Test parameters:
 * - test_index              Test index to determine test name
 * - is_subs_list_empty      Flag to determine whether subscribe list is empty or not
 * - is_client_list_empty    Flag to determine whether client subscribe list is empty or not
 * - is_link_down            Flag to determine whether network interface link is down or not
 * - is_cbk_set              Flag to determine whether subscribe callback is set or not
 *
 */
INSTANTIATE_TEST_SUITE_P(
    Normal,
    SDMRxUnsubscribeTest,
    ::testing::Values(
        std::make_tuple(0, true, true, true, true),
        std::make_tuple(1, false, true, true, true),
        std::make_tuple(2, false, false, false, false),
        std::make_tuple(3, false, false, true, true),
        std::make_tuple(4, false, false, true, false)),
    [](const ::testing::TestParamInfo<SDMRxUnsubscribeTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("EmptyRxSubsList");
        testcase_str.push_back("EmptyClientList");
        testcase_str.push_back("MultipleClientInstLinkedUp");
        testcase_str.push_back("OneClientInstLinkedDownCbkSet");
        testcase_str.push_back("OneClientInstLinkedDownCbkNotSet");
        return testcase_str[std::get<0>(info.param)];
    });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara