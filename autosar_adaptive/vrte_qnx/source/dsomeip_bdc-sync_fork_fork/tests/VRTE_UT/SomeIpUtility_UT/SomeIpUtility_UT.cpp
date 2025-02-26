#include "gtest/gtest.h"
#include <cstdlib>
#include <ctime>

#include "someip_utility.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{

///
/// @brief Tests that the return value is correct if IPv4 Address is invalid
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntInvalid)
{
    ara::core::String addr_str = "0.0.0.";
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str);

    EXPECT_EQ(0, addr_int);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address is an empty string
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntEmpty)
{
    ara::core::String addr_str = "";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address is incomplete
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntIncompleteOctet)
{
    ara::core::String addr_str = "0.0.0";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address has an extra octet
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntExcessOctet)
{
    ara::core::String addr_str = "0.0.0.0.0";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address is set to the minimum value
///
/// Expected:
/// - 32-bit integer value is returned for valid IPv4 address
/// - error_code is set to E_Error_Code::E_OK
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntMin)
{
    ara::core::String addr_str = "0.0.0.0";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_OK, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address is set to the maximum value
///
/// Expected:
/// - 32-bit integer value is returned for valid IPv4 address
/// - error_code is set to E_Error_Code::E_OK
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntMax)
{
    ara::core::String addr_str = "255.255.255.255";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(4294967295, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_OK, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address is set to a value between the minimum and maximum
///
/// Expected:
/// - 32-bit integer value is returned for valid IPv4 address
/// - error_code is set to E_Error_Code::E_OK
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntMid)
{
    ara::core::String addr_str = "127.100.10.1";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(2137262593, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_OK, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if first octet of the IPv4 Address is in hex
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntOctet1Hex)
{
    ara::core::String addr_str = "A.1.1.1";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if second octet of the IPv4 Address is an alphabetic character
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntOctet2Alphabet)
{
    ara::core::String addr_str = "1.H.1.1";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if third octet of the IPv4 Address is greater than max value
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntOctet3GTMax)
{
    ara::core::String addr_str = "1.1.256.1";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if fourth octet of the IPv4 Address is an invalid character
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntOctet4InvalidChar)
{
    ara::core::String addr_str = "1.1.1.+";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address has an invalid length
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntInvalidLength)
{
    ara::core::String addr_str = "127.127.127.1234";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address has an invalid delimiter
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntInvalidDelimiter)
{
    ara::core::String addr_str = "127.127.127,123";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address has an octet with value less than the minimum
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntOctetLTMin)
{
    ara::core::String addr_str = "127.-2.127.123";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value and the output parameter are correct
///       if IPv4 Address has an empty octet
///
/// Expected:
/// - 0 is returned for invalid IPv4 address
/// - error_code is set to E_Error_Code::E_INVALID_VALUE
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToIntEmptyOctet)
{
    ara::core::String addr_str = "127..127.123";
    ara::com::someip::E_Error_Code error_code{ara::com::someip::E_Error_Code::E_INVALID_VALUE};
    auto addr_int = someip_utility::convert_ipv4_address_from_string(addr_str, error_code);

    EXPECT_EQ(0, addr_int);
    EXPECT_EQ(ara::com::someip::E_Error_Code::E_INVALID_VALUE, error_code);
}

///
/// @brief Tests that the return value is correct
///       if the 32-bit integer is the minimum value of an IPv4 address
///
/// Expected:
/// - IPv4 Address in dot notation is returned
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToStringMin)
{
    auto ret = ara::com::someip::someip_utility::convert_ipv4_addr_to_string(0);

    EXPECT_STREQ("0.0.0.0", ret.c_str());
}

///
/// @brief Tests that the return value is correct
///       if the 32-bit integer is the maximum value of an IPv4 address
///
/// Expected:
/// - IPv4 Address in dot notation is returned
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToStringMax)
{
    auto ret = ara::com::someip::someip_utility::convert_ipv4_addr_to_string(4294967295);

    EXPECT_STREQ("255.255.255.255", ret.c_str());
}

///
/// @brief Tests that the return value is correct
///       if the 32-bit integer is within the range of an IPv4 address
///
/// Expected:
/// - IPv4 Address in dot notation is returned
///
TEST(SomeIpUtilityTest, ConvertIPv4AddressToStringWithinRange)
{
    auto ret = ara::com::someip::someip_utility::convert_ipv4_addr_to_string(3232235796);

    EXPECT_STREQ("192.168.1.20", ret.c_str());
}

///
/// @brief Tests that the return value is correct
///       if minimum and maximum are both set to 0
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetRandomValueUInt32Min)
{
    uint32_t min{0};
    uint32_t max{0};
    auto ret = ara::com::someip::someip_utility::get_random_num(min, max);

    EXPECT_EQ(0, ret);
}

///
/// @brief Tests that the return value is correct
///       if minimum and maximum are both set to 4294967295
///
/// Expected:
/// - 4294967295 is returned
///
TEST(SomeIpUtilityTest, GetRandomValueUInt32Max)
{
    uint32_t min{4294967295};
    uint32_t max{4294967295};
    auto ret = ara::com::someip::someip_utility::get_random_num(min, max);

    EXPECT_EQ(4294967295, ret);
}

///
/// @brief Tests that the return value is correct
///       if range is set to the range of 32-bit integer
///
/// Expected:
/// - returned value is between the specified range
///
TEST(SomeIpUtilityTest, GetRandomValueUInt32Range)
{
    uint32_t min{0};
    uint32_t max{4294967295};
    auto ret = ara::com::someip::someip_utility::get_random_num(min, max);

    EXPECT_GE(ret, min);
    EXPECT_LE(ret, max);
}

///
/// @brief Tests that the return value is correct
///       if minimum is greater than maximum
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetRandomValueMinGTMax)
{
    uint32_t min{4321};
    uint32_t max{1234};
    auto ret = ara::com::someip::someip_utility::get_random_num(min, max);

    EXPECT_EQ(0, ret);
}

///
/// @brief Tests that the return value is correct
///       if parameter is empty
///
/// Expected:
/// - false is returned
///
TEST(SomeIpUtilityTest, IsUnsignedIntegerEmpty)
{
    ara::core::String in_str = "";
    ara::com::someip::someip_utility someip_util;
    auto ret = someip_util.is_unsigned_integer(in_str);

    EXPECT_FALSE(ret);
}

///
/// @brief Tests that the return value is correct
///       if parameter is zero
///
/// Expected:
/// - true is returned
///
TEST(SomeIpUtilityTest, IsUnsignedIntegerZero)
{
    ara::core::String in_str = "0";
    ara::com::someip::someip_utility someip_util;
    auto ret = someip_util.is_unsigned_integer(in_str);

    EXPECT_TRUE(ret);
}

///
/// @brief Tests that the return value is correct
///       if parameter is 32-bit maximum value
///
/// Expected:
/// - true is returned
///
TEST(SomeIpUtilityTest, IsUnsignedIntegerUint32Max)
{
    ara::core::String in_str = "4294967295";
    ara::com::someip::someip_utility someip_util;
    auto ret = someip_util.is_unsigned_integer(in_str);

    EXPECT_TRUE(ret);
}

///
/// @brief Tests that the return value is correct
///       if parameter is a hex string
///
/// Expected:
/// - false is returned
///
TEST(SomeIpUtilityTest, IsUnsignedIntegerHex)
{
    ara::core::String in_str = "0xA1";
    ara::com::someip::someip_utility someip_util;
    auto ret = someip_util.is_unsigned_integer(in_str);

    EXPECT_FALSE(ret);
}

///
/// @brief Tests that the return value is correct
///       if parameter is a decimal value
///
/// Expected:
/// - false is returned
///
TEST(SomeIpUtilityTest, IsUnsignedIntegerDecimal)
{
    ara::core::String in_str = "10.1";
    ara::com::someip::someip_utility someip_util;
    auto ret = someip_util.is_unsigned_integer(in_str);

    EXPECT_FALSE(ret);
}

///
/// @brief Tests that the return value is correct
///       if parameter is a negative value
///
/// Expected:
/// - false is returned
///
TEST(SomeIpUtilityTest, IsUnsignedIntegerNegativeValue)
{
    ara::core::String in_str = "-10";
    ara::com::someip::someip_utility someip_util;
    auto ret = someip_util.is_unsigned_integer(in_str);

    EXPECT_FALSE(ret);
}

///
/// @brief Tests that the return value is correct
///       if parameter is a positive value
///
/// Expected:
/// - false is returned
///
TEST(SomeIpUtilityTest, IsUnsignedIntegerPositiveValue)
{
    ara::core::String in_str = "+10";
    ara::com::someip::someip_utility someip_util;
    auto ret = someip_util.is_unsigned_integer(in_str);

    EXPECT_FALSE(ret);
}

///
/// @brief Tests that the return value is correct
///       if buffer is empty
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueEmptyBuffer)
{
    ara::core::Vector<uint8_t> buffer{};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 3);

    EXPECT_EQ(0, ret);
}

///
/// @brief Tests that the return value is correct
///       if start index is outside the buffer length
///
/// Expected:
/// - 32-bit integer is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueStartIndexIsZero)
{
    ara::core::Vector<uint8_t> buffer{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 0);

    EXPECT_EQ(0x01020304, ret);
}

///
/// @brief Tests that the return value is correct
///       if start index is outside the buffer length
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueStartIndexOutsideRange)
{
    ara::core::Vector<uint8_t> buffer{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 7);

    EXPECT_EQ(0, ret);
}

///
/// @brief Tests that the return value is correct
///       if end index is outside the buffer length
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueEndIndexOutsideRange)
{
    ara::core::Vector<uint8_t> buffer{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 5);

    EXPECT_EQ(0, ret);
}

///
/// @brief Tests that the return value is correct
///       if start and end index is within the buffer length
///
/// Expected:
/// - 32-bit integer is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueWithinRange)
{
    ara::core::Vector<uint8_t> buffer{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 3);

    EXPECT_EQ(0x04050607, ret);
}

///
/// @brief Tests that the return value is correct
///       if start index is set to the max value of 32-bit integer
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueStartIndexIsMaxIndex)
{
    ara::core::Vector<uint8_t> buffer{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 4294967295);

    EXPECT_EQ(0, ret);
}

///
/// @brief Tests that the return value is correct
///       if start index is set to the max value of 32-bit integer minus 3 (4294967292)
///       so that the limit will be set to max value of 32-bit integer
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueMaxLimit)
{
    ara::core::Vector<uint8_t> buffer{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 4294967292);

    EXPECT_EQ(0, ret);
}

///
/// @brief Tests that the return value is correct
///       if start index is set to the max value of 32-bit integer minus 1 (4294967294)
///
/// Expected:
/// - 0 is returned
///
TEST(SomeIpUtilityTest, GetUint32ValueStartIndexIsMaxMinusOne)
{
    ara::core::Vector<uint8_t> buffer{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    auto ret = ara::com::someip::someip_utility::get_uint32_value(buffer, 4294967294);

    EXPECT_EQ(0, ret);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
