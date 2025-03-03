#include "config_reader.h"
#include "config_validator.h"
#include "someip_utility.h"

#include "gtest/gtest.h"
#include <cstdlib>
#include <ctime>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
using options_t        = config_param_s<uint8_t>;
using options_vector_t = ara::core::Vector<options_t>;

///
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator
///
///         .. doxygengroup:: ConfigValidator_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class ConfigValidatorTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

    ara::com::someip::someip_config_s aa_config_local;
    ara::com::someip::someip_config_s sd_config_local;
    ara::com::someip::config_reader config_reader = ara::com::someip::config_reader(aa_config_local, sd_config_local);
};

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidNumValidHexFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the num string value is in hex format
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if num string is valid
///     - e_config_id_type::E_HEX is returned if num string is in hex format
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidNumValidHexFormat)
{
    ara::core::String num_str{"0x1a"};
    e_config_id_type ret_p_num_format      = e_config_id_type::E_UNDEFINED;
    e_config_id_type expected_p_num_format = e_config_id_type::E_HEX;
    E_Error_Code ret                       = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected                  = E_Error_Code::E_OK;

    ret = config_validator::is_valid_num(num_str, ret_p_num_format);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(expected_p_num_format, ret_p_num_format);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidNumValidIntFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the num string value is in uint format
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if num string is valid
///     - e_config_id_type::E_INT is returned if num string is in uint format
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidNumValidIntFormat)
{
    ara::core::String num_str{"12"};
    e_config_id_type ret_p_num_format      = e_config_id_type::E_UNDEFINED;
    e_config_id_type expected_p_num_format = e_config_id_type::E_INT;
    E_Error_Code ret                       = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected                  = E_Error_Code::E_OK;

    ret = config_validator::is_valid_num(num_str, ret_p_num_format);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(expected_p_num_format, ret_p_num_format);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidNumInvalidFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the num string value is in an invalid format
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if num string is invalid
///     - e_config_id_type::E_UNDEFINED is returned if num string is neither a hex nor a uint
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidNumInvalidFormat)
{
    ara::core::String num_str{"0x1g"};
    e_config_id_type ret_p_num_format      = e_config_id_type::E_UNDEFINED;
    e_config_id_type expected_p_num_format = e_config_id_type::E_UNDEFINED;
    E_Error_Code ret                       = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected                  = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_num(num_str, ret_p_num_format);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(expected_p_num_format, ret_p_num_format);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidNumLessThanMinimumUInt32
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the num string value is less than the minimum value for UInt32
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if num string is invalid
///     - e_config_id_type::E_UNDEFINED is returned if num string is neither a hex nor a uint
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidNumLessThanMinimumUInt32)
{
    ara::core::String num_str{"-1"};
    e_config_id_type ret_p_num_format      = e_config_id_type::E_UNDEFINED;
    e_config_id_type expected_p_num_format = e_config_id_type::E_UNDEFINED;
    E_Error_Code ret                       = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected                  = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_num(num_str, ret_p_num_format);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(expected_p_num_format, ret_p_num_format);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidNumGreaterThanMaximumUInt32
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the num string value is greater than the maximum value for UInt32
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if num string is valid
///     - e_config_id_type::E_INT is returned if num string is in uint format
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidNumGreaterThanMaximumUInt32)
{
    ara::core::String num_str{"4924967296"};
    e_config_id_type ret_p_num_format      = e_config_id_type::E_UNDEFINED;
    e_config_id_type expected_p_num_format = e_config_id_type::E_INT;
    E_Error_Code ret                       = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected                  = E_Error_Code::E_OK;

    ret = config_validator::is_valid_num(num_str, ret_p_num_format);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(expected_p_num_format, ret_p_num_format);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidHexValidLowerCaseFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the hex format is valid and in lowercase
///
///     **Expected Result:**
///
///     - true is returned if hex string is valid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidHexValidLowerCaseFormat)
{
    ara::core::String hex_str{"0x1a"};
    bool ret      = false;
    bool expected = true;

    ret = config_validator::is_valid_hex(hex_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidHexValidUpperCaseFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the hex format is valid and in uppercase
///
///     **Expected Result:**
///
///     - true is returned if hex string is valid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidHexValidUpperCaseFormat)
{
    ara::core::String hex_str{"0X1A"};
    bool ret      = false;
    bool expected = true;

    ret = config_validator::is_valid_hex(hex_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidHexNoPrefix
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the hex format does not include the 0x prefix
///
///     **Expected Result:**
///
///     - false is returned if hex string does not have a prefix
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidHexNoPrefix)
{
    ara::core::String hex_str{"1a"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_valid_hex(hex_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidHexInvalidFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the hex string value is not valid
///
///     **Expected Result:**
///
///     - false is returned if hex string is invalid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidHexInvalidFormat)
{
    ara::core::String hex_str{"0x1g"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_valid_hex(hex_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidHexStringLengthLessThanTwo
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the hex string length is less than two
///
///     **Expected Result:**
///
///     - false is returned if hex string length is less than two
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidHexStringLengthLessThanTwo)
{
    ara::core::String hex_str{"x"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_valid_hex(hex_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidBoolValidTrue
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the bool string value is set to true
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if bool string is valid
///     - true is returned if bool string is set to true
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidBoolValidTrue)
{
    ara::core::String bool_str{"true"};
    bool ret_p_bool       = false;
    bool expected_p_bool  = true;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_bool(bool_str, ret_p_bool);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(ret_p_bool, expected_p_bool);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidBoolValidFalse
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the bool string value is set to false
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if bool string is valid
///     - false is returned if bool string is set to false
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidBoolValidFalse)
{
    ara::core::String bool_str{"false"};
    bool ret_p_bool       = false;
    bool expected_p_bool  = false;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_bool(bool_str, ret_p_bool);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(ret_p_bool, expected_p_bool);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidBoolValidOne
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the bool string value is set to 1
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if bool string is valid
///     - true is returned if bool string is set to 1
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidBoolValidOne)
{
    ara::core::String bool_str{"1"};
    bool ret_p_bool       = false;
    bool expected_p_bool  = true;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_bool(bool_str, ret_p_bool);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(ret_p_bool, expected_p_bool);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidBoolValidZero
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the bool string value is set to 0
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if bool string is valid
///     - false is returned if bool string is set to 0
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidBoolValidZero)
{
    ara::core::String bool_str{"0"};
    bool ret_p_bool       = false;
    bool expected_p_bool  = false;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_bool(bool_str, ret_p_bool);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(ret_p_bool, expected_p_bool);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidBoolUpperCase
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the bool string value is in upper case
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if bool string is invalid
///     - false is returned if bool string is in uppercase
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidBoolUpperCase)
{
    ara::core::String bool_str{"TRUE"};
    bool ret_p_bool       = false;
    bool expected_p_bool  = false;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_bool(bool_str, ret_p_bool);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(ret_p_bool, expected_p_bool);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidBoolEmptyInput
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the bool string value is empty
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if bool string is invalid
///     - false is returned if bool string is empty
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidBoolEmptyInput)
{
    ara::core::String bool_str{""};
    bool ret_p_bool       = false;
    bool expected_p_bool  = false;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_NOT_SET;

    ret = config_validator::is_valid_bool(bool_str, ret_p_bool);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(ret_p_bool, expected_p_bool);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidBoolInvalidInput
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the bool string value is not a valid input
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if bool string is invalid
///     - false is returned if bool string is not recognized
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidBoolInvalidInput)
{
    ara::core::String bool_str{"string"};
    bool ret_p_bool       = false;
    bool expected_p_bool  = false;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_bool(bool_str, ret_p_bool);
    EXPECT_EQ(expected, ret);
    EXPECT_EQ(ret_p_bool, expected_p_bool);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsFloatValidFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the float string value is in float format
///
///     **Expected Result:**
///
///     - true is returned if flaot string is valid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsFloatValidFormat)
{
    ara::core::String float_str{"10.01"};
    bool ret      = false;
    bool expected = true;

    ret = config_validator::is_float(float_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsFloatIntegerFormat
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the float string value is in integer format
///
///     **Expected Result:**
///
///     - true is returned if float string is an integer
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsFloatIntegerFormat)
{
    ara::core::String float_str{"10"};
    bool ret      = false;
    bool expected = true;

    ret = config_validator::is_float(float_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsFloatString
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the float string value is not a valid input
///
///     **Expected Result:**
///
///     - false is returned if float string is not recognized
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsFloatString)
{
    ara::core::String float_str{"string"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_float(float_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsFloatInvalidDecimal
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the float string value has many decimal points
///
///     **Expected Result:**
///
///     - false is returned if float string is invalid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsFloatInvalidDecimal)
{
    ara::core::String float_str{"10.0.1"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_float(float_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsFloatLessThanMinimumUInt32
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the float string value is less than the minimum uint32_t value
///
///     **Expected Result:**
///
///     - true is returned if float string is less than the minimum uint32_t value
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsFloatLessThanMinimumUInt32)
{
    ara::core::String float_str{"-1.0"};
    bool ret      = false;
    bool expected = true;

    ret = config_validator::is_float(float_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsFloatGreaterThanMaximumUInt32
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the float string value is greater than the maximum uint32_t value
///
///     **Expected Result:**
///
///     - true is returned if float string is greater than the maximum uint32_t value
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsFloatGreaterThanMaximumUInt32)
{
    ara::core::String float_str{"4924967296.0"};
    bool ret      = false;
    bool expected = true;

    ret = config_validator::is_float(float_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidProtocolTCP
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the protocol string value is set to tcp
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if protocol string is valid
///     - protocol_type::TCP is returned if protocol string is set to tcp
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidProtocolTCP)
{
    ara::core::String protocol_str{"tcp"};
    protocol_type ret_p_type      = protocol_type::INIT;
    protocol_type expected_p_type = protocol_type::TCP;
    E_Error_Code ret              = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected         = E_Error_Code::E_OK;

    ret = config_validator::is_valid_protocol(protocol_str, ret_p_type);
    EXPECT_EQ(expected_p_type, ret_p_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidProtocolUDP
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the protocol string value is set to udp
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if protocol string is valid
///     - protocol_type::UDP is returned if protocol string is set to udp
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidProtocolUDP)
{
    ara::core::String protocol_str{"udp"};
    protocol_type ret_p_type      = protocol_type::INIT;
    protocol_type expected_p_type = protocol_type::UDP;
    E_Error_Code ret              = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected         = E_Error_Code::E_OK;

    ret = config_validator::is_valid_protocol(protocol_str, ret_p_type);
    EXPECT_EQ(expected_p_type, ret_p_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidProtocolUpperCase
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the protocol string value is in upper case
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if protocol string is invalid
///     - Protocol type is not changed if protocol string is invalid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidProtocolUpperCase)
{
    ara::core::String protocol_str{"UDP"};
    protocol_type ret_p_type      = protocol_type::INIT;
    protocol_type expected_p_type = protocol_type::INIT;
    E_Error_Code ret              = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected         = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_protocol(protocol_str, ret_p_type);
    EXPECT_EQ(expected_p_type, ret_p_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidProtocolEmptyString
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the protocol string value is empty
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if protocol string is invalid
///     - Protocol type is not changed if protocol string is invalid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidProtocolEmptyString)
{
    ara::core::String protocol_str{""};
    protocol_type ret_p_type      = protocol_type::INIT;
    protocol_type expected_p_type = protocol_type::INIT;
    E_Error_Code ret              = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected         = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_protocol(protocol_str, ret_p_type);
    EXPECT_EQ(expected_p_type, ret_p_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidProtocolInvalidString
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the protocol string value is not valid
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if protocol string is invalid
///     - Protocol type is not changed if protocol string is invalid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidProtocolInvalidString)
{
    ara::core::String protocol_str{"abcd1234"};
    protocol_type ret_p_type      = protocol_type::INIT;
    protocol_type expected_p_type = protocol_type::INIT;
    E_Error_Code ret              = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected         = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_protocol(protocol_str, ret_p_type);
    EXPECT_EQ(expected_p_type, ret_p_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressUnicastAddress
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is a valid unicast address
///
///     **Expected Result:**
///
///     - E_OK is returned if the ip string is a valid unicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressUnicastAddress)
{
    ara::core::String ip_str{"192.168.1.1"};
    e_config_ipv4 ip_type = e_config_ipv4::E_UNICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressMulticastAddress
///     :status: accepted
///     :tests: TPS_MANI_03005
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is a valid multicast address
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if the ip string is a valid multicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressMulticastAddress)
{
    ara::core::String ip_str{"224.244.224.245"};
    e_config_ipv4 ip_type = e_config_ipv4::E_MULTICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressMulticastMinimumAddress
///     :status: accepted
///     :tests: TPS_MANI_03005
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is a valid multicast minimum address
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if the ip string is a valid multicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressMulticastMinimumAddress)
{
    ara::core::String ip_str{"224.0.0.0"};
    e_config_ipv4 ip_type = e_config_ipv4::E_MULTICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressMulticastMaximumAddress
///     :status: accepted
///     :tests: TPS_MANI_03005
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is a valid multicast maximum address
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if the ip string is a valid multicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressMulticastMaximumAddress)
{
    ara::core::String ip_str{"239.255.255.255"};
    e_config_ipv4 ip_type = e_config_ipv4::E_MULTICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressNetmaskAddress
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is a valid netmask address
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OK is returned if the ip string is a valid netmask address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressNetmaskAddress)
{
    ara::core::String ip_str{"255.255.255.0"};
    e_config_ipv4 ip_type = e_config_ipv4::E_NETMASK;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OK;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressInvalidUnicast
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is not a unicast address
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OUT_OF_RANGE is returned if the ip string is an invalid unicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressInvalidUnicast)
{
    ara::core::String ip_str{"224.244.224.245"};
    e_config_ipv4 ip_type = e_config_ipv4::E_UNICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OUT_OF_RANGE;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressInvalidMulticastLessThanMinimum
///     :status: accepted
///     :tests: TPS_MANI_03005
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is less than the minimum valid multicast adddress
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OUT_OF_RANGE is returned if the ip string is an invalid multicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressInvalidMulticastLessThanMinimum)
{
    ara::core::String ip_str{"192.168.1.1"};
    e_config_ipv4 ip_type = e_config_ipv4::E_MULTICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OUT_OF_RANGE;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressInvalidMulticastGreaterThanMaximum
///     :status: accepted
///     :tests: TPS_MANI_03005
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is greater than the maximum valid multicast adddress
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OUT_OF_RANGE is returned if the ip string is an invalid multicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressInvalidMulticastGreaterThanMaximum)
{
    ara::core::String ip_str{"255.255.255.0"};
    e_config_ipv4 ip_type = e_config_ipv4::E_MULTICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OUT_OF_RANGE;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressInvalidMulticastOneLessThanMinimum
///     :status: accepted
///     :tests: TPS_MANI_03005
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is one less than the minimum valid multicast adddress
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OUT_OF_RANGE is returned if the ip string is an invalid multicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressInvalidMulticastOneLessThanMinimum)
{
    ara::core::String ip_str{"223.255.255.255"};
    e_config_ipv4 ip_type = e_config_ipv4::E_MULTICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OUT_OF_RANGE;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressInvalidMulticastOneGreaterThanMaximum
///     :status: accepted
///     :tests: TPS_MANI_03005
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is one greater than the maximum valid multicast adddress
///
///     **Expected Result:**
///
///     - E_Error_Code::E_OUT_OF_RANGE is returned if the ip string is an invalid multicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressInvalidMulticastOneGreaterThanMaximum)
{
    ara::core::String ip_str{"240.0.0.0"};
    e_config_ipv4 ip_type = e_config_ipv4::E_MULTICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_OUT_OF_RANGE;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressInvalidNetmask
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is an invalid netmask address
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if the ip string is an invalid netmask address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressInvalidNetmask)
{
    ara::core::String ip_str{"invalid"};
    e_config_ipv4 ip_type = e_config_ipv4::E_NETMASK;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsValidIPv4AddressEmpty
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the ip string value is an empty address
///
///     **Expected Result:**
///
///     - E_Error_Code::E_INVALID_VALUE is returned if the ip string is an empty address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsValidIPv4AddressEmpty)
{
    ara::core::String ip_str{""};
    e_config_ipv4 ip_type = e_config_ipv4::E_UNICAST;
    E_Error_Code ret      = E_Error_Code::E_NOT_DEFINED;
    E_Error_Code expected = E_Error_Code::E_INVALID_VALUE;

    ret = config_validator::is_valid_ipv4_address(ip_str, ip_type);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsIPv4NetmaskValidNetmask
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the netmask string value is valid
///
///     **Expected Result:**
///
///     - true is returned if netmask string is valid
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsIPv4NetmaskValidNetmask)
{
    ara::core::String netmask_str{"255.255.255.0"};
    bool ret      = false;
    bool expected = true;

    ret = config_validator::is_ipv4_netmask(netmask_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsIPv4NetmaskNoHosts
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the netmask string value has no host addresses
///
///     **Expected Result:**
///
///     - false is returned if netmask string is valid but contains no host addresses
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsIPv4NetmaskNoHosts)
{
    ara::core::String netmask_str{"255.255.255.255"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_ipv4_netmask(netmask_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsIPv4NetmaskInvalidNetmask
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the netmask string value has an invalid format
///
///     **Expected Result:**
///
///     - false is returned if netmask string has an invalid format
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsIPv4NetmaskInvalidNetmask)
{
    ara::core::String netmask_str{"255.255.255.1"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_ipv4_netmask(netmask_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsIPv4NetmaskInvalidAddress
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the netmask string value is another type of address
///
///     **Expected Result:**
///
///     - false is returned if netmask string is a unicast address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsIPv4NetmaskInvalidAddress)
{
    ara::core::String netmask_str{"192.168.1.1"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_ipv4_netmask(netmask_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsIPv4NetmaskEmptyValue
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the netmask string value is an empty address
///
///     **Expected Result:**
///
///     - false is returned if netmask string is empty
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsIPv4NetmaskEmptyValue)
{
    ara::core::String netmask_str{""};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_ipv4_netmask(netmask_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsIPv4NetmaskZeroAddress
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the netmask string value is set to 0
///
///     **Expected Result:**
///
///     - false is returned if netmask string is 0
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsIPv4NetmaskZeroAddress)
{
    ara::core::String netmask_str{"0.0.0.0"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_ipv4_netmask(netmask_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_IsIPv4NetmaskInvalidValue
///     :status: accepted
///     :tests: 
///
///     **Test Case:**
///
///     Tests that return value is correct when the netmask string value is an invalid address
///
///     **Expected Result:**
///
///     - false is returned if netmask string is an invalid address
///
/// @endverbatim
TEST_F(ConfigValidatorTest, IsIPv4NetmaskInvalidValue)
{
    ara::core::String netmask_str{"invalid"};
    bool ret      = false;
    bool expected = false;

    ret = config_validator::is_ipv4_netmask(netmask_str);
    EXPECT_EQ(expected, ret);
}

/// @addtogroup ConfigValidator_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorTest
///     :id: TS_UT_ConfigValidator_ValidateVlanPriorityNullptrOption
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests the behavior of config_validator::validate_vlan_priority when options is nullptr
///
///     **Expected Result:**
///
///     - no exception is thrown when validate_vlan_priority() is invoked
///     - actual_priority is not set
///     - acutal_priority.value is equal to 0
///
/// @endverbatim
TEST_F(ConfigValidatorTest, ValidateVlanPriorityNullptrOption)
{
    // Initialize variables
    bool is_reliable = true;
    config_param_s<uint8_t> actual_priority;

    // Execute Test and Assertion
    EXPECT_NO_THROW(actual_priority = config_validator::validate_vlan_priority(nullptr, is_reliable));
    EXPECT_FALSE(actual_priority.is_set);
    EXPECT_EQ(actual_priority.value, 0);
}

///
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorVlanTest
///     :id: TS_UT_ConfigValidatorVlan
///
///         .. doxygengroup:: ConfigValidatorVlan_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class ConfigValidatorVlanTest : public ::testing::TestWithParam<std::tuple<int, options_vector_t, options_t, bool>>
{
protected:
    virtual void SetUp() override
    {
        options = std::make_shared<socket_options>();
    }

    virtual void TearDown() override
    {
        options.reset();
    }
    std::shared_ptr<socket_options> options;
};

/// @addtogroup ConfigValidatorVlan_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigValidatorVlanTest
///     :id: TS_UT_ConfigValidatorVlan_PriorityCombination
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests the behavior of config_validator::validate_vlan_priority when using different priority combinations
///     retrieved from the config
///
///     **Expected Result:**
///
///     - actual_priority.is_set is equal to expected_priority.is_set
///     - actual_priority.value is equal to expected_priority.value
///
/// @endverbatim
TEST_P(ConfigValidatorVlanTest, PriorityCombination)
{
    // Initialize variables
    bool is_reliable;
    int test_idx;
    config_param_s<uint8_t> actual_priority, expected_priority;
    std::shared_ptr<service_instance_config_s> srv_cfg{};
    srv_cfg = std::make_shared<service_instance_config_s>();
    ara::com::someip::vlans_element_s vlan_element;
    srv_cfg->vlans.push_back(vlan_element);
    options->service_instance_config = srv_cfg;
    options_vector_t options_list;
    std::tie(test_idx, options_list, expected_priority, is_reliable) = GetParam();

    options->service_instance_priority          = options_list[0];
    srv_cfg->vlans[0].src_ipv4_address_priority = options_list[2];

    if (is_reliable)
    {
        srv_cfg->vlans[0].src_reliable_port_priority = options_list[1];
    }
    else
    {
        srv_cfg->vlans[0].src_unreliable_port_priority = options_list[1];
    }

    // Execute Test
    actual_priority = config_validator::validate_vlan_priority(options, is_reliable);

    // Assertion
    EXPECT_EQ(actual_priority.is_set, expected_priority.is_set);
    EXPECT_EQ(actual_priority.value, expected_priority.value);
}

/// @addtogroup ConfigValidatorVlan_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// Legend:
///  A = service_instance_priority
///  B = src_unreliable_port_priority
///  C = src_reliable_port_priority
///  D = src_ipv4_address_priority
///
/// | 1. A is set, B and D are not set, (UDP)
/// | 2. B is set, A and D are not set, (UDP)
/// | 3. D is set, A and B are not set, (UDP)
/// | 4. all parameters are set, (UDP)
/// | 5. A and B are set, D is not set, (UDP)
/// | 6. A and D are set, B is not set, (UDP)
/// | 7. B and D are set, A is not set, (UDP)
/// | 8. all parameters are not set, (UDP)
/// | 9. A is set, C and D are not set, (TCP)
/// | 10. C is set, A and D are not set, (TCP)
/// | 11. D is set, A and C are not set, (TCP)
/// | 12. all parameters is set, (TCP)
/// | 13. A and C are set, D is not set, (TCP)
/// | 14. A and D are set, C is not set, (TCP)
/// | 15. C and D are set, A is not set, (TCP)
/// | 16. all parameters are not set, (TCP)
///
/// @endverbatim
INSTANTIATE_TEST_SUITE_P(
    ValidateVlanPriority,
    ConfigValidatorVlanTest,
    ::testing::Values(std::make_tuple(0,
                                      options_vector_t{options_t{1, true}, options_t{0, false}, options_t{0, false}},
                                      options_t{1, true},
                                      false),
                      std::make_tuple(1,
                                      options_vector_t{options_t{0, false}, options_t{2, true}, options_t{0, false}},
                                      options_t{2, true},
                                      false),
                      std::make_tuple(2,
                                      options_vector_t{options_t{0, false}, options_t{0, false}, options_t{3, true}},
                                      options_t{3, true},
                                      false),
                      std::make_tuple(3,
                                      options_vector_t{options_t{1, true}, options_t{2, true}, options_t{3, true}},
                                      options_t{1, true},
                                      false),
                      std::make_tuple(4,
                                      options_vector_t{options_t{1, true}, options_t{2, true}, options_t{0, false}},
                                      options_t{1, true},
                                      false),
                      std::make_tuple(5,
                                      options_vector_t{options_t{1, true}, options_t{0, false}, options_t{3, true}},
                                      options_t{1, true},
                                      false),
                      std::make_tuple(6,
                                      options_vector_t{options_t{0, false}, options_t{2, true}, options_t{3, true}},
                                      options_t{2, true},
                                      false),
                      std::make_tuple(7,
                                      options_vector_t{options_t{0, false}, options_t{0, false}, options_t{0, false}},
                                      options_t{0, false},
                                      false),
                      std::make_tuple(8,
                                      options_vector_t{options_t{1, true}, options_t{0, false}, options_t{0, false}},
                                      options_t{1, true},
                                      true),
                      std::make_tuple(9,
                                      options_vector_t{options_t{0, false}, options_t{2, true}, options_t{0, false}},
                                      options_t{2, true},
                                      true),
                      std::make_tuple(10,
                                      options_vector_t{options_t{0, false}, options_t{0, false}, options_t{3, true}},
                                      options_t{3, true},
                                      true),
                      std::make_tuple(11,
                                      options_vector_t{options_t{1, true}, options_t{2, true}, options_t{3, true}},
                                      options_t{1, true},
                                      true),
                      std::make_tuple(12,
                                      options_vector_t{options_t{1, true}, options_t{2, true}, options_t{0, false}},
                                      options_t{1, true},
                                      true),
                      std::make_tuple(13,
                                      options_vector_t{options_t{1, true}, options_t{0, false}, options_t{3, true}},
                                      options_t{1, true},
                                      true),
                      std::make_tuple(14,
                                      options_vector_t{options_t{0, false}, options_t{2, true}, options_t{3, true}},
                                      options_t{2, true},
                                      true),
                      std::make_tuple(15,
                                      options_vector_t{options_t{0, false}, options_t{0, false}, options_t{0, false}},
                                      options_t{0, false},
                                      true)),
    [](const ::testing::TestParamInfo<ConfigValidatorVlanTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("OnlyServiceInstanceIsSetUDP");
        testcase_str.push_back("OnlyUnreliablePortIsSetUDP");
        testcase_str.push_back("OnlyIpv4AddrIsSetUDP");
        testcase_str.push_back("AllParamsAreSetUDP");
        testcase_str.push_back("BothServiceInstanceAndUnreliablePortIsSetUDP");
        testcase_str.push_back("BothServiceInstanceAndIpv4AddrIsSetUDP");
        testcase_str.push_back("BothUnreliablePortAndIpv4AddrIsSetUDP");
        testcase_str.push_back("AllParamsAreNotSetUDP");
        testcase_str.push_back("OnlyServiceInstanceIsSetTCP");
        testcase_str.push_back("OnlyReliablePortIsSetTCP");
        testcase_str.push_back("OnlyIpv4AddrIsSetTCP");
        testcase_str.push_back("AllParamsAreSetTCP");
        testcase_str.push_back("BothServiceInstanceAndReliablePortIsSetTCP");
        testcase_str.push_back("BothServiceInstanceAndIpv4AddrIsSetTCP");
        testcase_str.push_back("BothReliablePortAndIpv4AddrIsSetTCP");
        testcase_str.push_back("AllParamsAreNotSetTCP");
        return testcase_str[std::get<0>(info.param)];
    });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
