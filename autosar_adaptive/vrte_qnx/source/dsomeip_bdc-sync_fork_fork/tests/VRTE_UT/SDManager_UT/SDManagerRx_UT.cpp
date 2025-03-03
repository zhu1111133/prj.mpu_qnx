#include "gtest/gtest.h"

#define private public
#include "service_discovery_manager.h"
#undef private

#include "config_manager.h"
#include "sd_validator.h"

namespace ara
{
namespace com
{
namespace someip
{

bool m_was_valid_sd_someip_header_invoked;
bool m_was_valid_length_invoked;
bool m_is_msg_valid;

namespace testing
{
class SDManagerRxTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize Endpoints
        src_endpoint = std::make_pair("192.168.1.11", 6000);
        dst_endpoint = std::make_pair("192.168.1.10", 5000);

        // Initialize flags
        m_was_valid_sd_someip_header_invoked = false;
        m_was_valid_length_invoked = false;
        m_is_msg_valid = true;
    }

    virtual void TearDown() override
    {
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    ip_endpoint_t src_endpoint, dst_endpoint;
    ara::core::Vector<uint8_t> received_msg_vec;
};

///
/// @brief Tests on_rx_udp_msg when COM link is DOWN
///
/// Expected:
/// - Validator for SOMEIP/SD header is NOT invoked
///
TEST_F(SDManagerRxTest, OnRxUdpMsgDown)
{
    // Set COM link status
    m_sdm.m_comm_link_status = e_link_status::CLS_LINK_DOWN;

    // Execute Test
    m_sdm.on_rx_udp_msg(src_endpoint, dst_endpoint, received_msg_vec);

    // Assertion
    // Validator for SOMEIP/SD header is NOT invoked
    EXPECT_FALSE(m_was_valid_sd_someip_header_invoked);
}

///
/// @brief Tests on_rx_udp_msg when COM link is UP
/// and SOMEIP/SD message is valid
///
/// Expected:
/// - Validator for SOMEIP/SD header is invoked
/// - Validator for SOMEIP/SD length is invoked
///
TEST_F(SDManagerRxTest, OnRxUdpMsgUpAndMsgIsValid)
{
    // Set COM link status
    m_sdm.m_comm_link_status = e_link_status::CLS_LINK_UP;

    // Execute Test
    m_sdm.on_rx_udp_msg(src_endpoint, dst_endpoint, received_msg_vec);

    // Assertion
    // Validator for SOMEIP/SD header is invoked
    EXPECT_TRUE(m_was_valid_sd_someip_header_invoked);
    // Validator for SOMEIP/SD length is invoked
    EXPECT_TRUE(m_was_valid_length_invoked);
}

///
/// @brief Tests on_rx_udp_msg when COM link is UP
/// and SOMEIP/SD message is NOT valid
///
/// Expected:
/// - Validator for SOMEIP/SD header is invoked
/// - Validator for SOMEIP/SD length is NOT invoked
///
TEST_F(SDManagerRxTest, OnRxUdpMsgUpAndMsgIsInvalid)
{
    // Set COM link status
    m_sdm.m_comm_link_status = e_link_status::CLS_LINK_UP;

    // Set SOMEIP/SD Message is NOT valid
    m_is_msg_valid = false;

    // Execute Test
    m_sdm.on_rx_udp_msg(src_endpoint, dst_endpoint, received_msg_vec);

    // Assertion
    // Validator for SOMEIP/SD header is invoked
    EXPECT_TRUE(m_was_valid_sd_someip_header_invoked);
    // Validator for SOMEIP/SD length is NOT invoked
    EXPECT_FALSE(m_was_valid_length_invoked);
}




class SDManagerResponseDelayTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_subscribe_info_1 = std::make_shared<tx_subscribe>();
        m_subscribe_info_2 = std::make_shared<tx_subscribe>();

        m_tx_offer_1 = std::make_shared<tx_offer_service>();
        m_tx_offer_2 = std::make_shared<tx_offer_service>();

        m_subscribe_info_1->m_req_min_delay.value = 4;
        m_subscribe_info_1->m_req_max_delay.value = 8;

        m_tx_offer_1->m_resp_delay_min.value = 4;
        m_tx_offer_1->m_resp_delay_max.value = 8;
    }

    virtual void TearDown() override
    {
        m_subscribe_info_1.reset();
        m_subscribe_info_2.reset();
        m_subscriptions.clear();

        m_tx_offer_1.reset();
        m_tx_offer_2.reset();
        m_tx_offer_list.clear();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    std::shared_ptr<tx_subscribe> m_subscribe_info_1, m_subscribe_info_2;
    std::shared_ptr<tx_offer_service> m_tx_offer_1, m_tx_offer_2;

    ara::core::Vector<std::shared_ptr<tx_subscribe>> m_subscriptions;
    ara::core::Vector<std::shared_ptr<tx_offer_service>> m_tx_offer_list;
};

///
/// @brief Tests get_offer_response_delay when subscribe vector is empty
///
/// Expected:
/// - actual_delay is 0
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelaySubscribeEmpty)
{
    // Test parameters
    delay_t actual_delay{99};

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(0, actual_delay);
}

///
/// @brief Tests get_offer_response_delay when min_delay is less than
///        initial min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (5)
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelayMinDelayLessThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{5};

    // Set second delay
    m_subscribe_info_2->m_req_min_delay.value = 2;

    // Insert into subscribe vector
    m_subscriptions.emplace_back(m_subscribe_info_1);
    m_subscriptions.emplace_back(m_subscribe_info_2);

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_offer_response_delay when min_delay is equal to
///        initial min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelayMinDelayEqualToInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_subscribe_info_2->m_req_min_delay.value = 4;

    // Insert into subscribe vector
    m_subscriptions.emplace_back(m_subscribe_info_1);
    m_subscriptions.emplace_back(m_subscribe_info_2);

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_offer_response_delay when min_delay is greater than
///        initial min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelayMinDelayGreaterThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_subscribe_info_2->m_req_min_delay.value = 6;

    // Insert into subscribe vector
    m_subscriptions.emplace_back(m_subscribe_info_1);
    m_subscriptions.emplace_back(m_subscribe_info_2);

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_offer_response_delay when max_delay is greater than
///        initial max_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (7)
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelayMaxDelayGreaterThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{7};

    // Set second delay
    m_subscribe_info_2->m_req_min_delay.value = 4;
    m_subscribe_info_2->m_req_max_delay.value = 10;

    // Insert into subscribe vector
    m_subscriptions.emplace_back(m_subscribe_info_1);
    m_subscriptions.emplace_back(m_subscribe_info_2);

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_offer_response_delay when max_delay is less than
///        initial max_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelayMaxDelayLessThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_subscribe_info_2->m_req_min_delay.value = 4;
    m_subscribe_info_2->m_req_max_delay.value = 6;

    // Insert into subscribe vector
    m_subscriptions.emplace_back(m_subscribe_info_1);
    m_subscriptions.emplace_back(m_subscribe_info_2);

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_offer_response_delay when max_delay is equal to
///        initial max_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelayMaxDelayEqualToInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_subscribe_info_2->m_req_min_delay.value = 4;
    m_subscribe_info_2->m_req_max_delay.value = 8;

    // Insert into subscribe vector
    m_subscriptions.emplace_back(m_subscribe_info_1);
    m_subscriptions.emplace_back(m_subscribe_info_2);

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_offer_response_delay when max_delay is less than
///        min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (0)
///
TEST_F(SDManagerResponseDelayTest, GetOfferResponseDelayMaxDelayLessThanMinDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{0};

    // Set max_delay
    m_subscribe_info_1->m_req_max_delay.value = 2;

    // Insert into subscribe vector
    m_subscriptions.emplace_back(m_subscribe_info_1);

    // Execute Test
    actual_delay = m_sdm.get_offer_response_delay(m_subscriptions);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_find_response_delay when tx_offer vector is empty
///
/// Expected:
/// - actual_delay is 0
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayTxOfferListEmpty)
{
    // Test parameters
    delay_t actual_delay{99};

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(0, actual_delay);
}

///
/// @brief Tests get_find_response_delay when min_delay is less than
///        initial min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (5)
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayMinDelayLessThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{5};

    // Set second delay
    m_tx_offer_2->m_resp_delay_min.value = 2;

    // Insert into subscribe vector
    m_tx_offer_list.emplace_back(m_tx_offer_1);
    m_tx_offer_list.emplace_back(m_tx_offer_2);

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_find_response_delay when min_delay is equal to
///        initial min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayMinDelayEqualToInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_tx_offer_2->m_resp_delay_min.value = 4;

    // Insert into subscribe vector
    m_tx_offer_list.emplace_back(m_tx_offer_1);
    m_tx_offer_list.emplace_back(m_tx_offer_2);

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_find_response_delay when min_delay is greater than
///        initial min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayMinDelayGreaterThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_tx_offer_2->m_resp_delay_min.value = 6;

    // Insert into subscribe vector
    m_tx_offer_list.emplace_back(m_tx_offer_1);
    m_tx_offer_list.emplace_back(m_tx_offer_2);

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_find_response_delay when max_delay is greater than
///        initial max_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (7)
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayMaxDelayGreaterThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{7};

    // Set second delay
    m_tx_offer_2->m_resp_delay_min.value = 4;
    m_tx_offer_2->m_resp_delay_max.value = 10;

    // Insert into subscribe vector
    m_tx_offer_list.emplace_back(m_tx_offer_1);
    m_tx_offer_list.emplace_back(m_tx_offer_2);

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_find_response_delay when max_delay is less than
///        initial max_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayMaxDelayLessThanInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_tx_offer_2->m_resp_delay_min.value = 4;
    m_tx_offer_2->m_resp_delay_max.value = 6;

    // Insert into subscribe vector
    m_tx_offer_list.emplace_back(m_tx_offer_1);
    m_tx_offer_list.emplace_back(m_tx_offer_2);

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_find_response_delay when max_delay is equal to
///        initial max_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (6)
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayMaxDelayEqualToInitialDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{6};

    // Set second delay
    m_tx_offer_2->m_resp_delay_min.value = 4;
    m_tx_offer_2->m_resp_delay_max.value = 8;

    // Insert into subscribe vector
    m_tx_offer_list.emplace_back(m_tx_offer_1);
    m_tx_offer_list.emplace_back(m_tx_offer_2);

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(expected_delay, actual_delay);
}

///
/// @brief Tests get_find_response_delay when max_delay is less than
///        min_delay
///
/// Expected:
/// - actual_delay is equal to expected_delay (0)
///
TEST_F(SDManagerResponseDelayTest, GetFindResponseDelayMaxDelayLessThanMinDelay)
{
    // Test parameters
    delay_t actual_delay{0}, expected_delay{0};

    // Set second delay
    m_tx_offer_1->m_resp_delay_max.value = 2;

    // Insert into subscribe vector
    m_tx_offer_list.emplace_back(m_tx_offer_1);

    // Execute Test
    actual_delay = m_sdm.get_find_response_delay(m_tx_offer_list);

    EXPECT_EQ(expected_delay, actual_delay);
}

class SDManagerGetOptionTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_first_entry      = std::make_shared<service_entry_impl>();
        m_second_entry     = std::make_shared<eventgroup_entry_impl>();

        m_first_entry->m_first_option_run = 0;
        m_first_entry->m_num_first_option = 0;

        m_second_entry->m_second_option_run = 0;
        m_second_entry->m_num_second_option = 0;

        m_endpoint_option  = std::make_shared<ip_option_impl>(option_type::IPv4_ENDPOINT);
        m_multicast_option = std::make_shared<ip_option_impl>(option_type::IPv4_MULTICAST);
    }

    virtual void TearDown() override
    {
        m_first_entry.reset();
        m_second_entry.reset();

        m_endpoint_option.reset();
        m_multicast_option.reset();
        m_options.clear();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    std::shared_ptr<ip_option_impl> m_endpoint_option, m_multicast_option;
    entry_ptr_t m_first_entry, m_second_entry;
    option_type m_req_option_type{option_type::IPv4_ENDPOINT};
    option_arr_t m_options;
};

///
/// @brief Tests get_req_options when option is empty
///
/// Expected:
/// - returned_options is empty
///
TEST_F(SDManagerGetOptionTest, GetReqOptionsOptionIsEmpty)
{
    // Test Parameters
    option_arr_t returned_options;

    // Execute test
    returned_options = m_sdm.get_req_options(m_options, m_req_option_type);

    EXPECT_TRUE(returned_options.empty());
}

///
/// @brief Tests get_req_options when option type is not equal to requested
///        option type
///
/// Expected:
/// - returned_options is empty
///
TEST_F(SDManagerGetOptionTest, GetReqOptionsOptionTypeNotEqualToReqOptionType)
{
    // Test Parameters
    option_arr_t returned_options;

    // Insert multicast option to options vector
    m_options.emplace_back(m_multicast_option);

    // Execute test
    returned_options = m_sdm.get_req_options(m_options, m_req_option_type);

    EXPECT_TRUE(returned_options.empty());
}

///
/// @brief Tests get_req_options when option type is equal to requested
///        option type
///
/// Expected:
/// - returned_options is not empty
/// - contents of returned vector are correct
///
TEST_F(SDManagerGetOptionTest, GetReqOptionsOptionTypeEqualToReqOptionType)
{
    // Test Parameters
    option_arr_t returned_options;

    // Insert endpoint option to options vector
    m_options.emplace_back(m_endpoint_option);

    // Execute test
    returned_options = m_sdm.get_req_options(m_options, m_req_option_type);

    ASSERT_FALSE(returned_options.empty());
    EXPECT_EQ(m_endpoint_option->get_type(), returned_options.front()->get_type());
}

///
/// @brief Tests get_rx_options when limit of first option is equal to
///        size of options vector
///
/// Expected:
/// - returned_options is not empty
/// - returned_options size is 1
/// - contents of returned vector are correct
///
TEST_F(SDManagerGetOptionTest, GetRxOptionsFirstOptionLimitEqualToOptionsSize)
{
    // Test Parameters
    option_arr_t returned_options;
    size_t expected_size{1};

    // Insert option to options vector
    m_options.emplace_back(m_endpoint_option);

    // Set option index in entry
    m_first_entry->m_num_first_option = 1;

    // Execute test
    returned_options = m_sdm.get_rx_options(m_first_entry, m_options);

    ASSERT_FALSE(returned_options.empty());
    EXPECT_EQ(expected_size, returned_options.size());
    EXPECT_EQ(m_endpoint_option->get_type(), returned_options.front()->get_type());
}

///
/// @brief Tests get_rx_options when limit of first option is less
///        than size of options vector
///
/// Expected:
/// - returned_options is not empty
/// - returned_options size is 1
/// - contents of returned vector are correct
///
TEST_F(SDManagerGetOptionTest, GetRxOptionsFirstOptionLimitLessThanOptionsSize)
{
    // Test Parameters
    option_arr_t returned_options;
    size_t expected_size{1};

    // Insert option to options vector
    m_options.emplace_back(m_multicast_option);
    m_options.emplace_back(m_endpoint_option);

    // Set option index in entry
    m_first_entry->m_num_first_option = 1;

    // Execute test
    returned_options = m_sdm.get_rx_options(m_first_entry, m_options);

    ASSERT_FALSE(returned_options.empty());
    EXPECT_EQ(expected_size, returned_options.size());
    EXPECT_EQ(m_multicast_option->get_type(), returned_options.front()->get_type());
}

///
/// @brief Tests get_rx_options when limit of first option is greater
///        than size of options vector
///
/// Expected:
/// - returned_options is empty
///
TEST_F(SDManagerGetOptionTest, GetRxOptionsFirstOptionLimitGreaterThanOptionsSize)
{
    // Test Parameters
    option_arr_t returned_options;

    // Insert option to options vector
    m_options.emplace_back(m_endpoint_option);

    // Set option index in entry
    m_first_entry->m_num_first_option = 2;

    // Execute test
    returned_options = m_sdm.get_rx_options(m_first_entry, m_options);

    EXPECT_TRUE(returned_options.empty());
}

///
/// @brief Tests get_rx_options when limit of second option is equal to
///        size of options vector
///
/// Expected:
/// - returned_options is not empty
/// - returned_options size is 1
/// - contents of returned vector are correct
///
TEST_F(SDManagerGetOptionTest, GetRxOptionsSecondOptionLimitEqualToOptionsSize)
{
    // Test Parameters
    option_arr_t returned_options;
    size_t expected_size{1};

    // Insert option to options vector
    m_options.emplace_back(m_multicast_option);

    // Set option index in entry
    m_second_entry->m_num_second_option = 1;

    // Execute test
    returned_options = m_sdm.get_rx_options(m_second_entry, m_options);

    ASSERT_FALSE(returned_options.empty());
    EXPECT_EQ(expected_size, returned_options.size());
    EXPECT_EQ(m_multicast_option->get_type(), returned_options.front()->get_type());
}

///
/// @brief Tests get_rx_options when limit of second option is less
///        than size of options vector
///
/// Expected:
/// - returned_options is not empty
/// - returned_options size is 1
/// - contents of returned vector are correct
///
TEST_F(SDManagerGetOptionTest, GetRxOptionsSecondOptionLimitLessThanOptionsSize)
{
    // Test Parameters
    option_arr_t returned_options;
    size_t expected_size{1};

    // Insert option to options vector
    m_options.emplace_back(m_endpoint_option);
    m_options.emplace_back(m_multicast_option);

    // Set option index in entry
    m_second_entry->m_num_second_option = 1;

    // Execute test
    returned_options = m_sdm.get_rx_options(m_second_entry, m_options);

    ASSERT_FALSE(returned_options.empty());
    EXPECT_EQ(expected_size, returned_options.size());
    EXPECT_EQ(m_endpoint_option->get_type(), returned_options.front()->get_type());
}

///
/// @brief Tests get_rx_options when limit of second option is greater
///        than size of options vector
///
/// Expected:
/// - returned_options is empty
///
TEST_F(SDManagerGetOptionTest, GetRxOptionsSecondOptionLimitGreaterThanOptionsSize)
{
    // Test Parameters
    option_arr_t returned_options;

    // Insert option to options vector
    m_options.emplace_back(m_endpoint_option);

    // Set option index in entry
    m_second_entry->m_num_second_option = 2;

    // Execute test
    returned_options = m_sdm.get_rx_options(m_second_entry, m_options);

    EXPECT_TRUE(returned_options.empty());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara