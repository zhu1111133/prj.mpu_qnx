#include "ara/core/vector.h"

#include "gtest/gtest.h"
#define private public
#include "sd_validator.h"
#undef private

#define INVALID_ID 0x00AB
#define INVALID_VERSION 0xAB
#define INVALID_TYPE 0xAB
#define SERVICE_ID 0x0063
#define INSTANCE_ID 0x0013
#define EVENTGRP_ID 0x0001
#define MAJOR_VER 0x01
#define MINOR_VER 0x00

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SDValidateMsgTest
    : public ::testing::TestWithParam<
          std::tuple<int, uint16_t, uint16_t, uint16_t, uint8_t, minor_version_t, option_type, entry_type, bool>>
{
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

/**
 * \test Tests the behavior of is_sd_message_valid()
 *
 * Expected:
 * - The return value is correct
 */
TEST_P(SDValidateMsgTest, ValidateMessage)
{
    // Declare parameters for getting the passed parameters
    uint16_t service_id;
    uint16_t instance_id;
    uint16_t eventgroup_id;
    uint8_t major_version;
    minor_version_t minor_version;
    option_type opt_type;
    entry_type entry_msg_type;

    bool expected_return;
    int test_index;

    std::tie(test_index,
             service_id,
             instance_id,
             eventgroup_id,
             major_version,
             minor_version,
             opt_type,
             entry_msg_type,
             expected_return)
        = GetParam();

    // Initialize entry ptr based on entry type
    entry_ptr_t sd_entry{nullptr};
    if ((entry_type::FIND_SERVICE == entry_msg_type && test_index != 7) || (entry_type::OFFER_SERVICE == entry_msg_type))
    {
        sd_entry = std::make_shared<service_entry_impl>();
        (std::dynamic_pointer_cast<service_entry_impl>(sd_entry))->m_minor_version = minor_version;
    }
    else if ((entry_type::SUBS_EVENT_GRP == entry_msg_type && test_index != 7)
             || (entry_type::SUBS_EVENT_GRP_ACK == entry_msg_type))
    {
        sd_entry = std::make_shared<eventgroup_entry_impl>();
        (std::dynamic_pointer_cast<eventgroup_entry_impl>(sd_entry))->m_eventgroup_id = eventgroup_id;
    }
    else
    {
        // For unknown/invalid entry type
        sd_entry = std::make_shared<entry_impl>();
    }

    // Initialize sd_entry->m_type with different value for testing of invalid entry_type
    sd_entry->m_type        = (entry_msg_type == entry_type(INVALID_TYPE) ? entry_type::FIND_SERVICE : entry_msg_type);
    sd_entry->m_service_id  = service_id;
    sd_entry->m_instance_id = instance_id;
    sd_entry->m_major_version_id               = major_version;
    sd_entry->m_first_option.m_num_of_options  = 1;
    sd_entry->m_second_option.m_num_of_options = 0;

    // Set config services/required services map
    {
        bool set_map_content{false};

        // Expected to return empty map once for each valid entry type
        set_map_content = !((test_index == 0) && (entry_msg_type != entry_type(INVALID_TYPE)));

        if (set_map_content)
        {
            service_instance_t service_instance = service_instance_t{SERVICE_ID, INSTANCE_ID, MAJOR_VER};
            config_manager::get_instance().services[service_instance] = std::make_shared<service_instance_config_s>();
            config_manager::get_instance().services[service_instance]->major_version.value        = MAJOR_VER;
            config_manager::get_instance().services[service_instance]->minor_version.value        = MINOR_VER;
            config_manager::get_instance().services[service_instance]->sd_config.src_ipv4_address = "192.168.1.10";
            config_manager::get_instance().services[service_instance]->sd_config.network_mask     = "224.244.224.245";
            config_manager::get_instance().services[service_instance]->eventgroups[EVENTGRP_ID]
                = std::make_shared<eventgroup_config_s>();
        }
    }

    ara::core::Vector<option_ptr_t> options;

    option_ptr_t option_instance = std::make_shared<ip_option_impl>();
    option_instance->m_type      = opt_type;
    option_instance->m_length    = SD_IPv4_ENDPOINT_OPTION_LENGTH;
    (std::dynamic_pointer_cast<ip_option_impl>(option_instance))->m_ip_address
        = (opt_type != option_type::IPv4_MULTICAST ? IP_address_t({192, 168, 1, 10})
                                                   : IP_address_t({224, 244, 224, 245}));
    (std::dynamic_pointer_cast<ip_option_impl>(option_instance))->m_port     = 0x7722;
    (std::dynamic_pointer_cast<ip_option_impl>(option_instance))->m_protocol = (opt_type != option_type::IPv4_MULTICAST
                                                                                    ? protocol_type::TCP
                                                                                    : protocol_type::UDP);
    options.emplace_back(option_instance);
    EXPECT_EQ(expected_return, sd_validator::is_sd_message_valid(sd_entry, options, entry_msg_type));
}

/**
 * \test Tests the behavior of sd_validator::is_sd_message_valid() and related fns when:
 *
 * 0. entry_type set is invalid
 *
 * Test parameters:
 * - test_index        Test index to determine test name
 * - service_id        Service ID of SD Messafe
 * - eventgroup_id     Eventgroup ID of SD Message
 * - major_version     Major version of SD Message
 * - minor_version     Minor version of SD Message
 * - opt_type          Option type of SD Message
 * - entry_msg_type    Entry type of SD Message
 *
 */
INSTANTIATE_TEST_SUITE_P(InvalidEntryCase,
                         SDValidateMsgTest,
                         ::testing::Values(
                             // Test InvalidEntryTypeValue
                             std::make_tuple(0,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::UNKNOWN,
                                             entry_type(INVALID_TYPE),
                                             false)),
                         [](const ::testing::TestParamInfo<SDValidateMsgTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("InvalidEntryTypeValue");
                             return testcase_str[std::get<0>(info.param)];
                         });

/**
 * \test Tests the behavior of sd_validator::is_sd_message_valid() and related fns, for FIND_SERVICE entry type when:
 *
 * 0. Service map from config is empty
 * 1. Provided Service ID is invalid
 * 2. Provided Instance ID is invalid
 * 3. Provided Major version is invalid
 * 4. Provided Minor version is invalid
 * 5. Provided parameter values are valid
 * 6. Provided parameter values are valid with ANY_INSTANCE, ANY_MAJOR and ANY_MINOR
 * 7. Provided type of entry_impl is invalid
 *
 * Test parameters:
 * - test_index        Test index to determine test name
 * - service_id        Service ID of SD Messafe
 * - eventgroup_id     Eventgroup ID of SD Message
 * - major_version     Major version of SD Message
 * - minor_version     Minor version of SD Message
 * - opt_type          Option type of SD Message
 * - entry_msg_type    Entry type of SD Message
 *
 */
INSTANTIATE_TEST_SUITE_P(FindServiceEntryCase,
                         SDValidateMsgTest,
                         ::testing::Values(
                             // Test EmptyServicesMap
                             std::make_tuple(0,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::UNKNOWN,
                                             entry_type::FIND_SERVICE,
                                             false),
                             // Test InvalidServiceIdValue
                             std::make_tuple(1,
                                             INVALID_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::FIND_SERVICE,
                                             false),
                             // Test InvalidInstanceIdValue
                             std::make_tuple(2,
                                             SERVICE_ID,
                                             INVALID_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::FIND_SERVICE,
                                             false),
                             // Test InvalidMajorVersionValue
                             std::make_tuple(3,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             INVALID_VERSION,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::FIND_SERVICE,
                                             false),
                             // Test InvalidMinorVersionValue
                             std::make_tuple(4,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             INVALID_VERSION,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::FIND_SERVICE,
                                             false),
                             // Test ValidEntryValues
                             std::make_tuple(5,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::FIND_SERVICE,
                                             true),
                             // Test ValidEntryANYValues
                             std::make_tuple(6,
                                             SERVICE_ID,
                                             ANY_INSTANCE,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             ANY_MINOR,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::FIND_SERVICE,
                                             true),
                             // Test InValidEntryImplType
                             std::make_tuple(7,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::FIND_SERVICE,
                                             false)),
                         [](const ::testing::TestParamInfo<SDValidateMsgTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyServicesMap");
                             testcase_str.push_back("InvalidServiceIdValue");
                             testcase_str.push_back("InvalidInstanceIdValue");
                             testcase_str.push_back("InvalidMajorVersionValue");
                             testcase_str.push_back("InvalidMinorVersionValue");
                             testcase_str.push_back("ValidEntryValues");
                             testcase_str.push_back("ValidEntryANYValues");
                             testcase_str.push_back("InValidEntryImplType");
                             return testcase_str[std::get<0>(info.param)];
                         });

/**
 * \test Tests the behavior of sd_validator::is_sd_message_valid() and related fns, for OFFER_SERVICE entry type when:
 *
 * 0. Required service map from config is empty
 * 1. Provided Service ID is invalid
 * 2. Provided Instance ID is invalid
 * 3. Provided Major version is invalid
 * 4. Provided Minor version is invalid
 * 5. Provided parameter values are valid
 * 6. Provided parameter values are valid with ANY_INSTANCE, ANY_MAJOR and ANY_MINOR
 * 7. Provided type of entry_impl is invalid
 *
 * Test parameters:
 * - test_index        Test index to determine test name
 * - service_id        Service ID of SD Messafe
 * - eventgroup_id     Eventgroup ID of SD Message
 * - major_version     Major version of SD Message
 * - minor_version     Minor version of SD Message
 * - opt_type          Option type of SD Message
 * - entry_msg_type    Entry type of SD Message
 *
 */
INSTANTIATE_TEST_SUITE_P(OfferServiceEntryCase,
                         SDValidateMsgTest,
                         ::testing::Values(
                             // Test EmptyRequiredServicesMap
                             std::make_tuple(0,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::UNKNOWN,
                                             entry_type::OFFER_SERVICE,
                                             false),
                             // Test InvalidServiceIdValue
                             std::make_tuple(1,
                                             INVALID_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::OFFER_SERVICE,
                                             false),
                             // Test InvalidInstanceIdValue
                             std::make_tuple(2,
                                             SERVICE_ID,
                                             INVALID_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::OFFER_SERVICE,
                                             false),
                             // Test InvalidMajorVersionValue
                             std::make_tuple(3,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             INVALID_VERSION,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::OFFER_SERVICE,
                                             false),
                             // Test ValidEntryValues
                             std::make_tuple(4,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::OFFER_SERVICE,
                                             true),
                             // Test ValidEntryANYValues
                             std::make_tuple(5,
                                             SERVICE_ID,
                                             ANY_INSTANCE,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             ANY_MINOR,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::OFFER_SERVICE,
                                             true)),
                         [](const ::testing::TestParamInfo<SDValidateMsgTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyRequiredServicesMap");
                             testcase_str.push_back("InvalidServiceIdValue");
                             testcase_str.push_back("InvalidInstanceIdValue");
                             testcase_str.push_back("InvalidMajorVersionValue");
                             testcase_str.push_back("InvalidMinorVersionValue");
                             testcase_str.push_back("ValidEntryValues");
                             testcase_str.push_back("ValidEntryANYValues");
                             return testcase_str[std::get<0>(info.param)];
                         });

/**
 * \test Tests the behavior of sd_validator::is_sd_message_valid() and related fns, for SUBS_EVENT_GRP entry type when:
 *
 * 0. Service map from config is empty
 * 1. Provided Service ID is invalid
 * 2. Provided Instance ID is invalid
 * 3. Provided Major version is invalid
 * 4. Provided Minor version is invalid
 * 5. Provided parameter values are valid
 * 6. Provided parameter values are valid with ANY_INSTANCE, ANY_MAJOR and ANY_MINOR
 *
 * Test parameters:
 * - test_index        Test index to determine test name
 * - service_id        Service ID of SD Messafe
 * - eventgroup_id     Eventgroup ID of SD Message
 * - major_version     Major version of SD Message
 * - minor_version     Minor version of SD Message
 * - opt_type          Option type of SD Message
 * - entry_msg_type    Entry type of SD Message
 *
 */
INSTANTIATE_TEST_SUITE_P(SubscribeEntryCase,
                         SDValidateMsgTest,
                         ::testing::Values(
                             // Test EmptyServicesMap
                             std::make_tuple(0,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::UNKNOWN,
                                             entry_type::SUBS_EVENT_GRP,
                                             false),
                             // Test InvalidServiceIdValue
                             std::make_tuple(1,
                                             INVALID_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::SUBS_EVENT_GRP,
                                             false),
                             // Test InvalidInstanceIdValue
                             std::make_tuple(2,
                                             SERVICE_ID,
                                             INVALID_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::SUBS_EVENT_GRP,
                                             false),
                             // Test InvalidMajorVersionValue
                             std::make_tuple(3,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             INVALID_VERSION,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::SUBS_EVENT_GRP,
                                             false),
                             // Test InvalidEventgroupIdValue
                             std::make_tuple(4,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             INVALID_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::SUBS_EVENT_GRP,
                                             false),
                             // Test ValidEntryValues
                             std::make_tuple(5,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::SUBS_EVENT_GRP,
                                             true),
                             // Test ValidEntryANYValues
                             std::make_tuple(6,
                                             SERVICE_ID,
                                             ANY_INSTANCE,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             ANY_MINOR,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::SUBS_EVENT_GRP,
                                             true),
                             // Test InValidEntryImplType
                             std::make_tuple(7,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_ENDPOINT,
                                             entry_type::SUBS_EVENT_GRP,
                                             false)),
                         [](const ::testing::TestParamInfo<SDValidateMsgTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyServicesMap");
                             testcase_str.push_back("InvalidServiceIdValue");
                             testcase_str.push_back("InvalidInstanceIdValue");
                             testcase_str.push_back("InvalidMajorVersionValue");
                             testcase_str.push_back("InvalidEventgroupIdValue");
                             testcase_str.push_back("ValidEntryValues");
                             testcase_str.push_back("ValidEntryANYValues");
                             testcase_str.push_back("InValidEntryImplType");
                             return testcase_str[std::get<0>(info.param)];
                         });

/**
 * \test Tests the behavior of sd_validator::is_sd_message_valid() and related fns, for SUBS_EVENT_GRP_ACK entry type when:
 *
 * 0. Required service map from config is empty
 * 1. Provided Service ID is invalid
 * 2. Provided Instance ID is invalid
 * 3. Provided Major version is invalid
 * 4. Provided Minor version is invalid
 * 5. Provided parameter values are valid
 * 6. Provided parameter values are valid with ANY_INSTANCE, ANY_MAJOR and ANY_MINOR
 *
 * Test parameters:
 * - test_index        Test index to determine test name
 * - service_id        Service ID of SD Messafe
 * - eventgroup_id     Eventgroup ID of SD Message
 * - major_version     Major version of SD Message
 * - minor_version     Minor version of SD Message
 * - opt_type          Option type of SD Message
 * - entry_msg_type    Entry type of SD Message
 *
 */
INSTANTIATE_TEST_SUITE_P(SubscribeAckEntryCase,
                         SDValidateMsgTest,
                         ::testing::Values(
                             // Test EmptyRequiredServicesMap
                             std::make_tuple(0,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::UNKNOWN,
                                             entry_type::SUBS_EVENT_GRP_ACK,
                                             false),
                             // Test InvalidServiceIdValue
                             std::make_tuple(1,
                                             INVALID_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_MULTICAST,
                                             entry_type::SUBS_EVENT_GRP_ACK,
                                             false),
                             // Test InvalidInstanceIdValue
                             std::make_tuple(2,
                                             SERVICE_ID,
                                             INVALID_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_MULTICAST,
                                             entry_type::SUBS_EVENT_GRP_ACK,
                                             false),
                             // Test InvalidMajorVersionValue
                             std::make_tuple(3,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             INVALID_VERSION,
                                             MINOR_VER,
                                             option_type::IPv4_MULTICAST,
                                             entry_type::SUBS_EVENT_GRP_ACK,
                                             false),
                             // Test InvalidEventgroupIdValue
                             std::make_tuple(4,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             INVALID_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_MULTICAST,
                                             entry_type::SUBS_EVENT_GRP_ACK,
                                             false),
                             // Test ValidEntryValues
                             std::make_tuple(5,
                                             SERVICE_ID,
                                             INSTANCE_ID,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             MINOR_VER,
                                             option_type::IPv4_MULTICAST,
                                             entry_type::SUBS_EVENT_GRP_ACK,
                                             true),
                             // Test ValidEntryANYValues
                             std::make_tuple(6,
                                             SERVICE_ID,
                                             ANY_INSTANCE,
                                             EVENTGRP_ID,
                                             MAJOR_VER,
                                             ANY_MINOR,
                                             option_type::IPv4_MULTICAST,
                                             entry_type::SUBS_EVENT_GRP_ACK,
                                             true)),
                         [](const ::testing::TestParamInfo<SDValidateMsgTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyRequiredServicesMap");
                             testcase_str.push_back("InvalidServiceIdValue");
                             testcase_str.push_back("InvalidInstanceIdValue");
                             testcase_str.push_back("InvalidMajorVersionValue");
                             testcase_str.push_back("InvalidEventgroupIdValue");
                             testcase_str.push_back("ValidEntryValues");
                             testcase_str.push_back("ValidEntryANYValues");
                             return testcase_str[std::get<0>(info.param)];
                         });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara