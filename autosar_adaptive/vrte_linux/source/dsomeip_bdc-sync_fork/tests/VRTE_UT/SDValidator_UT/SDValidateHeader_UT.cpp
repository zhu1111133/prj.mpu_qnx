#include "gtest/gtest.h"

#include "ara/core/vector.h"
#include "sd_validator.h"

#define INVALID_ID 0x0000
#define SESSION_ID 0x0001
#define INVALID_CLIENT 0x0001
#define INVALID_PROTOCOL 0x02
#define INVALID_INTERFACE 0x02
#define INVALID_TYPE 0x00
#define INVALID_RETURN 0x01

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SDValidateHeaderTest
    : public ::testing::TestWithParam<std::tuple<int, int, service_id_t, method_id_t, client_id_t, session_id_t, 
        protocol_ver_t, interface_ver_t, message_type_t, return_code_t, bool>>
{
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

/**
 * \test Tests the behavior of is_valid_sd_someip_header()
 * 
 * Expected:
 * - Return value is correct
 */
TEST_P(SDValidateHeaderTest, ValidateHeader)
{
    const int one_byte = 8;
    const uint16_t first_byte = 0x100;

    // Declare parameters for getting the passed parameters
    int test_index;
    int buffer_size;
    service_id_t service_id;
    method_id_t method_id;
    client_id_t client_id;
    session_id_t session_id;
    protocol_ver_t protocol_ver;
    interface_ver_t interface_ver;
    message_type_t message_type;
    return_code_t return_code;
    bool expected_return;
    std::tie(test_index, buffer_size, service_id, method_id, client_id, session_id, 
        protocol_ver, interface_ver, message_type, return_code, expected_return) = GetParam();

    ara::core::Vector<uint8_t> buffer(buffer_size, 0x0);
    buffer[IDX_SERVICE_ID] = static_cast<uint8_t>(service_id / first_byte);
    buffer[IDX_SERVICE_ID + 1] = static_cast<uint8_t>((service_id << one_byte) / first_byte);
    buffer[IDX_METHOD_ID] = static_cast<uint8_t>(method_id / first_byte);
    buffer[IDX_METHOD_ID + 1] = static_cast<uint8_t>((method_id << one_byte) / first_byte);
    buffer[IDX_CLIENT_ID] = static_cast<uint8_t>(client_id / first_byte);
    buffer[IDX_CLIENT_ID + 1] = static_cast<uint8_t>((client_id << one_byte) / first_byte);
    buffer[IDX_SESSION_ID] = static_cast<uint8_t>(session_id / first_byte);
    buffer[IDX_SESSION_ID + 1] = static_cast<uint8_t>((session_id << one_byte) / first_byte);
    buffer[IDX_PROTOCOL_VER] = protocol_ver;
    buffer[IDX_INTERFACE_VER] = interface_ver;
    buffer[IDX_MESSAGE_TYPE] = message_type;
    buffer[IDX_RETURN_CODE] = return_code;

    EXPECT_EQ(expected_return, sd_validator::is_valid_sd_someip_header(buffer));
}

/**
 * \test Tests the behavior of sd_validator::is_valid_sd_someip_header() when:
 *
 * 0. Provided SOMEIP header is valid
 * 1. Provided SOMEIP header is greater than SOMEIP header in bytes
 * 2. Provided SOMEIP header is less than SOMEIP header in bytes
 * 3. Provided Service ID of SOMEIP header is invalid
 * 4. Provided Method ID of SOMEIP header is invalid
 * 5. Provided Client ID of SOMEIP header is invalid
 * 6. Provided Session ID of SOMEIP header is invalid
 * 7. Provided Protocol Version of SOMEIP header is invalid
 * 8. Provided Interface Version of SOMEIP header is invalid
 * 9. Provided Message Type of SOMEIP header is invalid
 * 10. Provided Return Code of SOMEIP header is invalid
 *
 * Test parameters:
 * - test_index       Test index to determine test name
 * - buffer_size      Size of Message Vector
 * - service_id       Service ID of Message Header
 * - method_id        Method ID of Message Header
 * - client_id        Client ID of Message Header
 * - session_id       Session ID of Message Header
 * - protocol_ver     Protocol version of Message Header
 * - interface_ver    Interface Version of Message Header
 * - message_type     Message Type of Message Header
 * - return_code      Return code of Message Header
 * - expected_return  Expected Return of Message Header
 * 
 */
INSTANTIATE_TEST_SUITE_P(
    HeaderValidation,
    SDValidateHeaderTest,
    ::testing::Values(
        // Test ValidHeader
        std::make_tuple(0, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, true),
        // Test GreaterThanMsgHeaderBytes
        std::make_tuple(1, SOMEIP_MSG_HEADER_BYTES + 1, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, true),
        // Test LessThanMsgHeaderBytes
        std::make_tuple(2, SOMEIP_MSG_HEADER_BYTES - 1, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, false),
        // Test InvalidService
        std::make_tuple(3, SOMEIP_MSG_HEADER_BYTES, INVALID_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, false),
        // Test InvalidMethod
        std::make_tuple(4, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, INVALID_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, false),
        // Test InvalidClient
        std::make_tuple(5, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, SD_METHOD_ID, INVALID_CLIENT, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, false),
        // Test InvalidSession
        std::make_tuple(6, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, INVALID_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, false),
        // Test InvalidProtocol
        std::make_tuple(7, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            INVALID_PROTOCOL, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, SD_RETURN_CODE, false),
        // Test InvalidInterface
        std::make_tuple(8, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, INVALID_INTERFACE, SD_MESSAGE_TYPE, SD_RETURN_CODE, false),
        // Test InvalidMessageType
        std::make_tuple(9, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, INVALID_TYPE, SD_RETURN_CODE, false),
        // Test InvalidReturnCode
        std::make_tuple(10, SOMEIP_MSG_HEADER_BYTES, SD_SERVICE_ID, SD_METHOD_ID, SD_CLIENT_ID, SESSION_ID, 
            SD_PROTOCOL_VERSION, SD_INTERFACE_VERSION, SD_MESSAGE_TYPE, INVALID_RETURN, false)
  ),
    [](const ::testing::TestParamInfo<SDValidateHeaderTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("ValidHeader");
        testcase_str.push_back("GreaterThanMsgHeaderBytes");
        testcase_str.push_back("LessThanMsgHeaderBytes");
        testcase_str.push_back("InvalidService");
        testcase_str.push_back("InvalidMethod");
        testcase_str.push_back("InvalidClient");
        testcase_str.push_back("InvalidSession");
        testcase_str.push_back("InvalidProtocol");
        testcase_str.push_back("InvalidInterface");
        testcase_str.push_back("InvalidMessageType");
        testcase_str.push_back("InvalidReturnCode");
        return testcase_str[std::get<0>(info.param)];
    });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
