#include "gtest/gtest.h"

#include "ara/core/vector.h"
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
class SDValidateIpAddrsTest
    : public ::testing::TestWithParam<std::tuple<int, ara::core::Vector<uint8_t>, uint32_t, uint32_t, bool, bool>>
{
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

/**
 * \test Tests the behavior of is_valid_ipv4_address()
 * 
 * Expected:
 * - The return value is correct
 */
TEST_P(SDValidateIpAddrsTest, ValidateIpAddress)
{
    // Declare parameters for getting the passed parameters
    ara::core::Vector<uint8_t> octets;
    uint32_t sd_addr;
    uint32_t netmask;
    bool multicast;

    bool expected_return;
    int test_index;

    std::tie(test_index, octets, sd_addr, netmask, multicast, expected_return) = GetParam();

    EXPECT_EQ(expected_return, sd_validator::is_valid_ipv4_address(octets, multicast));
}

/**
 * \test Tests the behavior of sd_validator::is_valid_ipv4_address() and related fns, for Multicast address when:
 *
 * 0. Provided IP octets are less than 4
 * 1. Provided IP octets are more than 4
 * 2. Provided IP is out of lowest address range
 * 3. Provided IP is out of highest address range
 * 4. Provided IP is valid
 *
 * Test parameters:
 * - test_index    Test index to determine test name
 * - octets        IP Octets vector
 * - sd_addr       IP Address
 * - netmask       Netmask
 * - multicast     Flag to determine whether IP Address is multicast or not
 *
 */
INSTANTIATE_TEST_SUITE_P(
    MulticastAddrs,
    SDValidateIpAddrsTest,
    ::testing::Values(
        // Test InvalidThreeOctets
        std::make_tuple(0, ara::core::Vector<uint8_t>({225, 225, 225}), 0xFFC00000, 0xDFC00000, true, false),
        // Test InvalidFiveOctets
        std::make_tuple(1, ara::core::Vector<uint8_t>({225, 225, 225, 225, 225}), 0xFFC00000, 0xDFC00000, true, false),
        // Test OutOfLowestRangeLimitOctets
        std::make_tuple(2, ara::core::Vector<uint8_t>({220, 0, 0, 0}), 0xFFC00000, 0xDFC00000, true, false),
        // Test OutOfHighestRangeLimitOctets
        std::make_tuple(3, ara::core::Vector<uint8_t>({255, 255, 255, 255}), 0xFFC00000, 0xDFC00000, true, false),
        // Test ValidOctetValues
        std::make_tuple(4, ara::core::Vector<uint8_t>({224, 244, 224, 245}), 0xFFC00000, 0xDFC00000, true, true)
  ),
    [](const ::testing::TestParamInfo<SDValidateIpAddrsTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("InvalidThreeOctets");
        testcase_str.push_back("InvalidFiveOctets");
        testcase_str.push_back("OutOfLowestAddrRangeLimitOctets");
        testcase_str.push_back("OutOfHighestAddrRangeLimitOctets");
        testcase_str.push_back("ValidOctetValues");
        return testcase_str[std::get<0>(info.param)];
    });

/**
 * \test Tests the behavior of sd_validator::is_valid_ipv4_address() and related fns, for Unicast address when:
 *
 * 0. Provided IP octets are less than 4
 * 1. Provided IP octets are more than 4
 * 2. Provided IP is set to lowest address range
 * 3. Provided IP is out of highest address range
 * 4. Provided IP is out of lowest address within subnet range
 * 5. Provided IP is out of highest address within subnet range
 * 6. Provided IP is valid
 *
 * Test parameters:
 * - test_index    Test index to determine test name
 * - octets        IP Octets vector
 * - sd_addr       IP Address
 * - netmask       Netmask
 * - multicast     Flag to determine whether IP Address is multicast or not
 *
 */
INSTANTIATE_TEST_SUITE_P(
    UnicastAddrs,
    SDValidateIpAddrsTest,
    ::testing::Values(
        // Test InvalidThreeOctets
        std::make_tuple(0, ara::core::Vector<uint8_t>({225, 225, 225}), 0xFFC00000, 0xDFC00000, false, false),
        // Test InvalidFiveOctets
        std::make_tuple(1, ara::core::Vector<uint8_t>({225, 225, 225, 225, 225}), 0xFFC00000, 0xDFC00000, false, false),
        // Test LowestRangeLimitOctets
        std::make_tuple(2, ara::core::Vector<uint8_t>({0, 0, 0, 0}), 0xFFC00000, 0xDFC00000, false, true),
        // Test OutOfHighestRangeLimitOctets
        std::make_tuple(3, ara::core::Vector<uint8_t>({255, 255, 255, 255}), 0xFFC00000, 0xDFC00000, false, false),
        // Test OutOfLowestSubnetAddrRangeLimitOctets
        std::make_tuple(4, ara::core::Vector<uint8_t>({223, 192, 0, 0}), 0xFFC00000, 0xDFC00000, false, true),
        // Test OutOfHighestSubnetAddrRangeLimitOctets
        std::make_tuple(5, ara::core::Vector<uint8_t>({255, 255, 255, 255}), 0xFFC00000, 0xDFC00000, false, false),
        // Test ValidOctetValues
        std::make_tuple(6, ara::core::Vector<uint8_t>({223, 192, 0, 1}), 0xFFC00000, 0xDFC00000, false, true)
  ),
    [](const ::testing::TestParamInfo<SDValidateIpAddrsTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("InvalidThreeOctets");
        testcase_str.push_back("InvalidFiveOctets");
        testcase_str.push_back("LowestAddrRangeLimitOctets");
        testcase_str.push_back("OutOfHighestAddrRangeLimitOctets");
        testcase_str.push_back("OutOfLowestSubnetAddrRangeLimitOctets");
        testcase_str.push_back("OutOfHighestSubnetAddrRangeLimitOctets");
        testcase_str.push_back("ValidOctetValues");
        return testcase_str[std::get<0>(info.param)];
    });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara