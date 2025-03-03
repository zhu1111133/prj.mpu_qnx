#include "gtest/gtest.h"

#define private public
#include "sd_validator.h"
#undef private

#include "ara/core/vector.h"

namespace ara
{
namespace com
{
namespace someip
{
bool m_return_unknown_option;
namespace testing
{
class SDValidateOptionTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests that option is invalid when option is UNKNOWN
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionTest, IsValidOptionUnknownOption)
{
    // Test parameters
    bool is_valid{false};

    option_ptr_t option = std::make_shared<option_impl>();
    option->m_type      = option_type::UNKNOWN;

    // Perform Test
    is_valid = sd_validator::is_valid_option(option, entry_type::FIND_SERVICE);

    EXPECT_FALSE(is_valid);

    is_valid = sd_validator::is_valid_option(option, entry_type::OFFER_SERVICE);

    EXPECT_FALSE(is_valid);

    is_valid = sd_validator::is_valid_option(option, entry_type::SUBS_EVENT_GRP);

    EXPECT_FALSE(is_valid);

    is_valid = sd_validator::is_valid_option(option, entry_type::SUBS_EVENT_GRP_ACK);

    EXPECT_FALSE(is_valid);

    is_valid = sd_validator::is_valid_option(option, entry_type(0xFF));

    EXPECT_FALSE(is_valid);
}

class SDValidateOptionFindTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_entry                                   = std::make_shared<service_entry_impl>();
        m_entry->m_type                           = entry_type::FIND_SERVICE;
        m_entry->m_service_id                     = 0x0063;
        m_entry->m_instance_id                    = 0x8001;
        m_entry->m_major_version_id               = 0x01;
        m_entry->m_first_option.m_num_of_options  = 0;
        m_entry->m_second_option.m_num_of_options = 0;

        m_return_unknown_option = false;
    }

    virtual void TearDown() override
    {
        m_options.clear();
        m_entry.reset();
    }

    entry_ptr_t m_entry;
    ara::core::Vector<option_ptr_t> m_options;

    const entry_type m_type{entry_type::FIND_SERVICE};
    const uint32_t m_addr{0xC0A80001};
    const uint32_t m_mask{0xFFFFFFFC};
};

///
/// @brief Tests that option is valid when option vector is empty
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionFindTest, IsValidOptionArrOptionEmpty)
{
    // Test parameters
    bool is_valid{false};

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is valid when option type is IPv4_ENDPOINT
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionFindTest, IsValidOptionArrIpv4EndpointOption)
{
    // Test parameters
    bool is_valid{false};

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    option->m_type                         = option_type::IPv4_ENDPOINT;

    m_options.emplace_back(option);
    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when option type is UNKNOWN
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionFindTest, IsValidOptionArrUnknownOption)
{
    // Test parameters
    bool is_valid{true};

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    option->m_type                         = option_type::UNKNOWN;

    m_options.emplace_back(option);
    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is invalid when number of first and second option
///        is not equal to the size of option
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionFindTest, IsValidOptionArrNumOfOptionNotEqualtoOptionSize)
{
    // Test parameters
    bool is_valid{true};

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    option->m_type                         = option_type::IPv4_ENDPOINT;

    m_options.emplace_back(option);

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

class SDValidateOptionOfferTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_entry                                   = std::make_shared<service_entry_impl>();
        m_entry->m_type                           = entry_type::OFFER_SERVICE;
        m_entry->m_service_id                     = 0x0063;
        m_entry->m_instance_id                    = 0x8001;
        m_entry->m_major_version_id               = 0x01;
        m_entry->m_first_option.m_num_of_options  = 0;
        m_entry->m_second_option.m_num_of_options = 0;

        m_option_1             = std::make_shared<ip_option_impl>();
        m_option_1->m_type     = option_type::IPv4_ENDPOINT;
        m_option_1->m_port     = 117;
        m_option_1->m_length   = 0x0009;
        m_option_1->m_protocol = protocol_type::TCP;

        m_option_2             = std::make_shared<ip_option_impl>();
        m_option_2->m_type     = option_type::IPv4_ENDPOINT;
        m_option_2->m_port     = 601;
        m_option_2->m_length   = 0x0009;
        m_option_2->m_protocol = protocol_type::UDP;

        m_option_3             = std::make_shared<ip_option_impl>();
        m_option_3->m_type     = option_type::IPv4_ENDPOINT;
        m_option_3->m_port     = 116;
        m_option_3->m_length   = 0x0009;
        m_option_3->m_protocol = protocol_type::TCP;

        m_option_4             = std::make_shared<ip_option_impl>();
        m_option_4->m_type     = option_type::IPv4_ENDPOINT;
        m_option_4->m_port     = 600;
        m_option_4->m_length   = 0x0009;
        m_option_4->m_protocol = protocol_type::UDP;

        m_option_1->m_ip_address.emplace_back(192);
        m_option_1->m_ip_address.emplace_back(168);
        m_option_1->m_ip_address.emplace_back(0);
        m_option_1->m_ip_address.emplace_back(1);

        m_option_2->m_ip_address.emplace_back(192);
        m_option_2->m_ip_address.emplace_back(168);
        m_option_2->m_ip_address.emplace_back(0);
        m_option_2->m_ip_address.emplace_back(2);

        m_option_3->m_ip_address.emplace_back(192);
        m_option_3->m_ip_address.emplace_back(168);
        m_option_3->m_ip_address.emplace_back(0);
        m_option_3->m_ip_address.emplace_back(1);

        m_option_4->m_ip_address.emplace_back(192);
        m_option_4->m_ip_address.emplace_back(168);
        m_option_4->m_ip_address.emplace_back(0);
        m_option_4->m_ip_address.emplace_back(2);

        m_return_unknown_option = false;
    }

    virtual void TearDown() override
    {
        m_options.clear();
        m_option_1.reset();
        m_option_2.reset();
        m_option_3.reset();
        m_option_4.reset();
        m_entry.reset();
    }

    entry_ptr_t m_entry;
    ara::core::Vector<option_ptr_t> m_options;
    std::shared_ptr<ip_option_impl> m_option_1, m_option_2, m_option_3, m_option_4;

    const entry_type m_type{entry_type::OFFER_SERVICE};
    const uint32_t m_addr{0xC0A80001};
    const uint32_t m_mask{0xFFFFFFFC};
};

///
/// @brief Tests that option is invalid when option vector is empty
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrOptionEmpty)
{
    // Test parameters
    bool is_valid{true};

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is invalid when option is IPv4_MULTICAST
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4MulticastOption)
{
    // Test parameters
    bool is_valid{true};

    m_option_1->m_type = option_type::IPv4_MULTICAST;

    m_options.emplace_back(m_option_1);
    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is valid when option is IPv4_ENDPOINT and
///        protocol is TCP
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4EndpointTcpOption)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_1);

    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is valid when option is IPv4_ENDPOINT and
///        protocol is UDP
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4EndpointUdpOption)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_2);

    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is valid when option is IPv4_ENDPOINT and
///        protocol is UDP and TCP
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4EndpointTcpUdpOption)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_1);
    m_options.emplace_back(m_option_2);

    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when option is IPv4_ENDPOINT and
///        two TCP endpoints are set and they have different content
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4Endpoint2TcpOptionDifferentContent)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_1);
    m_options.emplace_back(m_option_3);

    m_entry->m_first_option.m_index_of_option  = 0;
    m_entry->m_first_option.m_num_of_options   = 1;
    m_entry->m_second_option.m_index_of_option = 1;
    m_entry->m_second_option.m_num_of_options  = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is ignored when
///        two TCP endpoints are set and they have the same type and the same content
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4Endpoint2TcpOptionSameContent)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_1);
    m_options.emplace_back(m_option_1);

    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when option is IPv4_ENDPOINT and
///        two UDP endpoints are set and they have different content
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4Endpoint2UdpOptionDifferentContent)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_2);
    m_options.emplace_back(m_option_4);

    m_entry->m_first_option.m_index_of_option  = 0;
    m_entry->m_first_option.m_num_of_options   = 1;
    m_entry->m_second_option.m_index_of_option = 1;
    m_entry->m_second_option.m_num_of_options  = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is ignored when
///        two UDP endpoints are set and they have the same type and the same content
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrIpv4Endpoint2UdpOptionSameContent)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_2);
    m_options.emplace_back(m_option_2);

    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when number of first and second option
///        is not equal to the size of option
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrNumOfOptionNotEqualtoOptionSize)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_1);

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that is_valid_options_arr will return false when
///        dynamic_pointer_cast fails for entry
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionOfferTest, IsValidOptionArrDynamicPointerCastFails)
{
    // Test parameters
    bool is_valid{true};

    // Create dummy
    std::shared_ptr<option_impl> dummy_option = std::make_shared<option_impl>();
    dummy_option->m_type                      = option_type::IPv4_ENDPOINT;
    dummy_option->m_length                    = 0x0009;

    m_options.emplace_back(dummy_option);
    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

class SDValidateOptionSubscribeTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_entry                                   = std::make_shared<eventgroup_entry_impl>();
        m_entry->m_type                           = entry_type::SUBS_EVENT_GRP;
        m_entry->m_service_id                     = 0x0063;
        m_entry->m_instance_id                    = 0x8001;
        m_entry->m_major_version_id               = 0x01;
        m_entry->m_first_option.m_num_of_options  = 0;
        m_entry->m_second_option.m_num_of_options = 0;

        m_option_1             = std::make_shared<ip_option_impl>();
        m_option_1->m_type     = option_type::IPv4_ENDPOINT;
        m_option_1->m_port     = 117;
        m_option_1->m_length   = 0x0009;
        m_option_1->m_protocol = protocol_type::TCP;

        m_option_2             = std::make_shared<ip_option_impl>();
        m_option_2->m_type     = option_type::IPv4_ENDPOINT;
        m_option_2->m_port     = 601;
        m_option_2->m_length   = 0x0009;
        m_option_2->m_protocol = protocol_type::UDP;

        m_option_3             = std::make_shared<ip_option_impl>();
        m_option_3->m_type     = option_type::IPv4_ENDPOINT;
        m_option_3->m_port     = 116;
        m_option_3->m_length   = 0x0009;
        m_option_3->m_protocol = protocol_type::TCP;

        m_option_4             = std::make_shared<ip_option_impl>();
        m_option_4->m_type     = option_type::IPv4_ENDPOINT;
        m_option_4->m_port     = 600;
        m_option_4->m_length   = 0x0009;
        m_option_4->m_protocol = protocol_type::UDP;

        m_option_1->m_ip_address.emplace_back(192);
        m_option_1->m_ip_address.emplace_back(168);
        m_option_1->m_ip_address.emplace_back(0);
        m_option_1->m_ip_address.emplace_back(1);

        m_option_2->m_ip_address.emplace_back(192);
        m_option_2->m_ip_address.emplace_back(168);
        m_option_2->m_ip_address.emplace_back(0);
        m_option_2->m_ip_address.emplace_back(2);

        m_option_3->m_ip_address.emplace_back(192);
        m_option_3->m_ip_address.emplace_back(168);
        m_option_3->m_ip_address.emplace_back(0);
        m_option_3->m_ip_address.emplace_back(1);

        m_option_4->m_ip_address.emplace_back(192);
        m_option_4->m_ip_address.emplace_back(168);
        m_option_4->m_ip_address.emplace_back(0);
        m_option_4->m_ip_address.emplace_back(2);

        m_return_unknown_option = false;
    }

    virtual void TearDown() override
    {
        m_options.clear();
        m_option_1.reset();
        m_option_2.reset();
        m_option_3.reset();
        m_option_4.reset();
        m_entry.reset();
    }

    entry_ptr_t m_entry;
    ara::core::Vector<option_ptr_t> m_options;
    std::shared_ptr<ip_option_impl> m_option_1, m_option_2, m_option_3, m_option_4;

    const entry_type m_type{entry_type::SUBS_EVENT_GRP};
    const uint32_t m_addr{0xC0A80001};
    const uint32_t m_mask{0xFFFFFFFC};
};

///
/// @brief Tests that option is invalid when option vector is empty
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrOptionEmpty)
{
    // Test parameters
    bool is_valid{true};

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is invalid when option is IPv4_MULTICAST
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4MulticastOption)
{
    // Test parameters
    bool is_valid{true};

    m_option_1->m_type = option_type::IPv4_MULTICAST;

    m_options.emplace_back(m_option_1);

    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is invalid when allowed_option_type is UNKNOWN
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrAllowedOptionTypeIsUnkown)
{
    // Test parameters
    bool is_valid{false};

    m_return_unknown_option = true;

    m_options.emplace_back(m_option_1);

    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is valid when option is IPv4_ENDPOINT and
///        protocol_type is TCP
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4EndpointTcpOption)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_1);

    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is valid when option is IPv4_ENDPOINT and
///        protocol_type is UDP
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4EndpointUdpOption)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_2);

    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is valid when option is IPv4_ENDPOINT and
///        protocol_type is UDP and TCP
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4EndpointTcpUdpOption)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_1);
    m_options.emplace_back(m_option_2);

    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when option is IPv4_ENDPOINT and
///        two TCP endpoints are set and they have different content
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4Endpoint2TcpOptionDifferentContent)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_1);
    m_options.emplace_back(m_option_3);

    m_entry->m_first_option.m_index_of_option  = 0;
    m_entry->m_first_option.m_num_of_options   = 1;
    m_entry->m_second_option.m_index_of_option = 1;
    m_entry->m_second_option.m_num_of_options  = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is ignored when
///        two TCP endpoints are set and they have the same type and the same content
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4Endpoint2TcpOptionSameContent)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_1);
    m_options.emplace_back(m_option_1);

    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when option is IPv4_ENDPOINT and
///        two UDP are set and they have different content
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4Endpoint2UdpOptionDifferentContent)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_2);
    m_options.emplace_back(m_option_4);

    m_entry->m_first_option.m_index_of_option  = 0;
    m_entry->m_first_option.m_num_of_options   = 1;
    m_entry->m_second_option.m_index_of_option = 1;
    m_entry->m_second_option.m_num_of_options  = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is ignored when
///        two UDP endpoints are set and they have the same type and the same content
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrIpv4Endpoint2UdpOptionSameContent)
{
    // Test parameters
    bool is_valid{false};

    m_options.emplace_back(m_option_2);
    m_options.emplace_back(m_option_2);

    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when number of first and second option
///        is not equal to the size of option
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubscribeTest, IsValidOptionArrNumOfOptionNotEqualToOptionSize)
{
    // Test parameters
    bool is_valid{true};

    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

class SDValidateOptionSubAckTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_entry                                   = std::make_shared<eventgroup_entry_impl>();
        m_entry->m_type                           = entry_type::SUBS_EVENT_GRP_ACK;
        m_entry->m_service_id                     = 0x0063;
        m_entry->m_instance_id                    = 0x8001;
        m_entry->m_major_version_id               = 0x01;
        m_entry->m_first_option.m_num_of_options  = 0;
        m_entry->m_second_option.m_num_of_options = 0;

        m_option_1             = std::make_shared<ip_option_impl>();
        m_option_1->m_type     = option_type::IPv4_MULTICAST;
        m_option_1->m_port     = 117;
        m_option_1->m_length   = 0x0009;
        m_option_1->m_protocol = protocol_type::UDP;

        m_option_2             = std::make_shared<ip_option_impl>();
        m_option_2->m_type     = option_type::IPv4_ENDPOINT;
        m_option_2->m_port     = 601;
        m_option_2->m_length   = 0x0009;
        m_option_2->m_protocol = protocol_type::UDP;

        m_option_1->m_ip_address.emplace_back(224);
        m_option_1->m_ip_address.emplace_back(0);
        m_option_1->m_ip_address.emplace_back(0);
        m_option_1->m_ip_address.emplace_back(1);

        m_option_2->m_ip_address.emplace_back(224);
        m_option_2->m_ip_address.emplace_back(0);
        m_option_2->m_ip_address.emplace_back(0);
        m_option_2->m_ip_address.emplace_back(2);

        m_return_unknown_option = false;
    }

    virtual void TearDown() override
    {
        m_options.clear();
        m_option_1.reset();
        m_option_2.reset();
        m_entry.reset();
    }

    entry_ptr_t m_entry;
    ara::core::Vector<option_ptr_t> m_options;
    std::shared_ptr<ip_option_impl> m_option_1, m_option_2;

    const entry_type m_type{entry_type::SUBS_EVENT_GRP_ACK};
    const uint32_t m_addr{0xC0A80001};
    const uint32_t m_mask{0xFFFFFFFC};
};

///
/// @brief Tests that option is valid when option vector is empty
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionSubAckTest, IsValidOptionArrOptionEmpty)
{
    // Test parameters
    bool is_valid{true};

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when option IPv4_ENDPOINT
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubAckTest, IsValidOptionIpv4EndpointOption)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_2);
    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is valid when option is IPv4_MULTICAST
///
/// Expected:
/// - is_valid is TRUE
///
TEST_F(SDValidateOptionSubAckTest, IsValidOptionIpv4MulticastOption)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_1);
    m_entry->m_first_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_TRUE(is_valid);
}

///
/// @brief Tests that option is invalid when 2 IPv4_MULTICAST options are set
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubAckTest, IsValidOption2Ipv4MulticastOption)
{
    // Test parameters
    bool is_valid{true};

    m_option_2->m_type = option_type::IPv4_MULTICAST;

    m_options.emplace_back(m_option_1);
    m_options.emplace_back(m_option_2);
    m_entry->m_first_option.m_num_of_options  = 1;
    m_entry->m_second_option.m_num_of_options = 1;

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that option is invalid when number of first and second option
///        is not equal to the size of option
///
/// Expected:
/// - is_valid is FALSE
///
TEST_F(SDValidateOptionSubAckTest, IsValidOptionNumOfOptionNotEqualToOptionSize)
{
    // Test parameters
    bool is_valid{true};

    m_options.emplace_back(m_option_1);

    // Perform Test
    is_valid = sd_validator::is_valid_options_arr(m_entry, m_options, m_type);

    EXPECT_FALSE(is_valid);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara